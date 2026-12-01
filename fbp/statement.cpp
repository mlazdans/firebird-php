#include <cfloat>
#include <cinttypes>
#include <cstdint>
#include <string>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./database.hpp"
#include "./statement.hpp"
#include "../firebird_php.hpp"
#include "../firebird_utils.h"

extern "C" {
#include "php_globals.h"
#include "zend_smart_str.h"
#include "ext/date/php_date.h"
}

using namespace Firebird;

namespace FBP {

Statement::Statement(Database &dba)
    : dba{dba}
{
    FBDEBUG("new Statement(dba=%p)=%p", PTR(dba), PTR(*this));
}

void Statement::prepare(size_t trh, unsigned int len_sql, const char *sql)
{
    if (stmt) {
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce,
            "BUG: statement already prepared or internal structure corrupted");
    }

    auto &tra = *dba.get_transaction(trh);
    if (!tra.is_active()) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
    }

    // Owned from here on: if anything below throws, ~Statement frees it
    stmt = dba.get()->prepare(&st, tra.get(), len_sql, sql, SQL_DIALECT_CURRENT,
        IStatement::PREPARE_PREFETCH_METADATA);
    IStatement *tmp = stmt;

    info.statement_type = tmp->getType(&st);
    has_cursor = tmp->getFlags(&st) & IStatement::FLAG_HAS_CURSOR;

    input_metadata = tmp->getInputMetadata(&st);
    info.in_vars_count = input_metadata->getCount(&st);
    in_buffer_size = input_metadata->getMessageLength(&st);
    in_buffer = static_cast<unsigned char *>(calloc(in_buffer_size ? in_buffer_size : 1, 1));

    output_metadata = tmp->getOutputMetadata(&st);
    info.out_vars_count = output_metadata->getCount(&st);
    out_buffer_size = output_metadata->getMessageLength(&st);
    out_buffer = static_cast<unsigned char *>(calloc(out_buffer_size ? out_buffer_size : 1, 1));

    if (!in_buffer || !out_buffer) throw std::bad_alloc();

    info.sql = estrndup(sql, len_sql);
    info.sql_len = len_sql;

    in_vars.resize(info.in_vars_count);
    out_vars.resize(info.out_vars_count);

    for (unsigned int index = 0; index < info.in_vars_count; index++) {
        in_vars[index] = firebird_var {
            input_metadata->getField(&st, index),
            input_metadata->getAlias(&st, index),
            input_metadata->getRelation(&st, index),
            input_metadata->getType(&st, index),
            input_metadata->getSubType(&st, index),
            input_metadata->getLength(&st, index),
            input_metadata->getScale(&st, index),
            (int)input_metadata->isNullable(&st, index),
            input_metadata->getOffset(&st, index),
            input_metadata->getNullOffset(&st, index),
        };
    }

    for (unsigned int index = 0; index < info.out_vars_count; index++) {
        out_vars[index] = firebird_var {
            output_metadata->getField(&st, index),
            output_metadata->getAlias(&st, index),
            output_metadata->getRelation(&st, index),
            output_metadata->getType(&st, index),
            output_metadata->getSubType(&st, index),
            output_metadata->getLength(&st, index),
            output_metadata->getScale(&st, index),
            (int)output_metadata->isNullable(&st, index),
            output_metadata->getOffset(&st, index),
            output_metadata->getNullOffset(&st, index),
        };
    }
}

namespace {

template <typename... Args>
std::string fmt(const char *format, Args... args)
{
    char buf[512];
    snprintf(buf, sizeof(buf), format, args...);
    return std::string(buf);
}

// Holds a temporary string produced while converting one bind argument.
struct StrGuard {
    zend_string *s = nullptr;
    ~StrGuard() { if (s) zend_string_release(s); }
};

// Doubles are formatted with serialize_precision (default -1: the shortest text that
// reads back as the identical double), like var_export() and json_encode(). The
// `precision` ini used by string casts keeps only 14 digits.
zend_string *double_to_string(double d)
{
    smart_str str = {};
    smart_str_append_double(&str, d, (int)PG(serialize_precision), false);
    return smart_str_extract(&str);
}

bool is_stringable(const zval *v)
{
    switch (Z_TYPE_P(v)) {
        case IS_STRING:
        case IS_LONG:
        case IS_DOUBLE:
        case IS_TRUE:
        case IS_FALSE:
            return true;
        case IS_OBJECT:
            return Z_OBJCE_P(v)->__tostring != nullptr;
        default:
            return false;
    }
}

// Returns the string form of a scalar or Stringable. Only call after is_stringable().
const zend_string *as_string(zval *v, StrGuard &guard)
{
    if (Z_TYPE_P(v) == IS_STRING) return Z_STR_P(v);
    guard.s = Z_TYPE_P(v) == IS_DOUBLE ? double_to_string(Z_DVAL_P(v)) : zval_get_string(v);
    return guard.s;
}

bool scale_int64(int64_t v, int scale, int64_t *out)
{
    for (int k = scale; k < 0; k++) {
        if (v > INT64_MAX / 10 || v < INT64_MIN / 10) return false;
        v *= 10;
    }
    *out = v;
    return true;
}

// Firebird zone name for a timelib time: region id, or "+HH:MM" for offsets/abbreviations
const char *zone_name(const timelib_time *t, char *buf, size_t buf_size)
{
    timelib_sll offset;

    switch (t->zone_type) {
        case TIMELIB_ZONETYPE_ID:
            if (t->tz_info) return t->tz_info->name;
            offset = 0;
            break;
        case TIMELIB_ZONETYPE_OFFSET:
            offset = t->z;
            break;
        case TIMELIB_ZONETYPE_ABBR:
            offset = t->z + t->dst * 3600;
            break;
        default:
            offset = 0;
    }

    timelib_sll a = offset < 0 ? -offset : offset;
    snprintf(buf, buf_size, "%c%02d:%02d", offset < 0 ? '-' : '+', (int)(a / 3600), (int)((a % 3600) / 60));

    return buf;
}

} // anonymous namespace

namespace {

// Blob arguments of execute(): strings become blobs in the transaction
struct Tra_Blob_Binder: Blob_Binder {
    Transaction &tra;
    explicit Tra_Blob_Binder(Transaction &tra): tra(tra) {}
    ISC_QUAD from_id(const ISC_QUAD &id) override { return id; }
    ISC_QUAD from_string(zend_string *s) override { return tra.create_blob_from_string(s); }
};

} // anonymous namespace

void Statement::bind(size_t trh, zval *b_vars, unsigned int num_bind_args)
{
    FBDEBUG("%s(in_buffer=%p)", __func__, in_buffer);
    Tra_Blob_Binder blobs(*dba.get_transaction(trh));
    bind_row(in_buffer, b_vars, num_bind_args, blobs);
}

// Fills buf, laid out as the input message, from PHP values
void Statement::bind_row(unsigned char *buf, zval *b_vars, unsigned int num_bind_args, Blob_Binder &blobs)
{
    auto util = master->getUtilInterface();

    char type_buf[64];

    if (num_bind_args != info.in_vars_count) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
            fmt("Statement expects %u arguments, %u given", info.in_vars_count, num_bind_args));
    }

    for (unsigned int i = 0; i < info.in_vars_count; ++i) {
        zval *b_var = &b_vars[i];
        ZVAL_DEREF(b_var);

        const unsigned argn = i + 1;
        const auto &var = in_vars[i];
        auto sqlind = reinterpret_cast<short*>(buf + var.null_offset);

        if (Z_TYPE_P(b_var) == IS_NULL) {
            *sqlind = -1;
            continue;
        }

        *sqlind = 0;

        auto sqldata = buf + var.offset;
        const auto sqltype = var.type;
        const auto scale = var.scale;
        const auto type_named = fbu_get_sql_type_name(&in_vars[i], type_buf, sizeof(type_buf));
        StrGuard tmp;

        FBDEBUG("sqltype: %s, sql buflen: %d, phptype: %s",
            type_named, var.length, zend_zval_type_name(b_var));

        auto wrong_type = [&]() {
            return Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                fmt("Argument %u: type mismatch '%s' to SQL type '%s'",
                    argn, zend_zval_type_name(b_var), type_named));
        };

        switch (sqltype) {
            case SQL_NULL:
                // `? IS NULL`: only the indicator matters
                break;

            case SQL_SHORT:
            case SQL_LONG:
            case SQL_INT64: {
                const int64_t lmin = sqltype == SQL_SHORT ? INT16_MIN : sqltype == SQL_LONG ? INT32_MIN : INT64_MIN;
                const int64_t lmax = sqltype == SQL_SHORT ? INT16_MAX : sqltype == SQL_LONG ? INT32_MAX : INT64_MAX;
                int64_t v;
                bool fits;

                if (Z_TYPE_P(b_var) == IS_LONG) {
                    fits = scale_int64(Z_LVAL_P(b_var), scale, &v);
                } else if (Z_TYPE_P(b_var) == IS_DOUBLE || Z_TYPE_P(b_var) == IS_STRING) {
                    if (Z_TYPE_P(b_var) == IS_DOUBLE && !zend_finite(Z_DVAL_P(b_var))) {
                        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                            fmt("Argument %u: cannot bind INF or NAN to %s", argn, type_named));
                    }
                    // Firebird's own parser: rounds to the column scale, accepts exponents
                    FB_I128 v128;
                    util->getInt128(&st)->fromString(&st, scale, ZSTR_VAL(as_string(b_var, tmp)), &v128);
                    v = static_cast<int64_t>(v128.fb_data[0]);
                    fits = static_cast<int64_t>(v128.fb_data[1]) == (v < 0 ? -1 : 0);
                } else {
                    throw wrong_type();
                }

                if (!fits || v < lmin || v > lmax) {
                    const zend_string *str = as_string(b_var, tmp);
                    throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                        fmt("Argument %u: value %s is out of range for %s", argn, ZSTR_VAL(str), type_named));
                }

                if (sqltype == SQL_SHORT) {
                    *reinterpret_cast<int16_t*>(sqldata) = static_cast<int16_t>(v);
                } else if (sqltype == SQL_LONG) {
                    *reinterpret_cast<int32_t*>(sqldata) = static_cast<int32_t>(v);
                } else {
                    *reinterpret_cast<int64_t*>(sqldata) = v;
                }
            } break;

            case SQL_FLOAT:
            case SQL_DOUBLE: {
                double d;

                if (Z_TYPE_P(b_var) == IS_DOUBLE) {
                    d = Z_DVAL_P(b_var);
                } else if (Z_TYPE_P(b_var) == IS_LONG) {
                    d = static_cast<double>(Z_LVAL_P(b_var));
                } else if (Z_TYPE_P(b_var) == IS_STRING) {
                    zend_long lval;
                    auto t = is_numeric_string(Z_STRVAL_P(b_var), Z_STRLEN_P(b_var), &lval, &d, false);
                    if (!t) {
                        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                            fmt("Argument %u: '%s' is not numeric", argn, Z_STRVAL_P(b_var)));
                    }
                    if (t == IS_LONG) d = static_cast<double>(lval);
                } else {
                    throw wrong_type();
                }

                if (!zend_finite(d)) {
                    throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                        fmt("Argument %u: cannot bind INF or NAN to %s", argn, type_named));
                }

                if (sqltype == SQL_FLOAT) {
                    if (d > FLT_MAX || d < -FLT_MAX) {
                        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                            fmt("Argument %u: value %g is out of range for FLOAT", argn, d));
                    }
                    *reinterpret_cast<float*>(sqldata) = static_cast<float>(d);
                } else {
                    *reinterpret_cast<double*>(sqldata) = d;
                }
            } break;

            case SQL_INT128:
            case SQL_DEC16:
            case SQL_DEC34: {
                if (Z_TYPE_P(b_var) != IS_STRING && Z_TYPE_P(b_var) != IS_LONG && Z_TYPE_P(b_var) != IS_DOUBLE) {
                    throw wrong_type();
                }
                if (Z_TYPE_P(b_var) == IS_DOUBLE && !zend_finite(Z_DVAL_P(b_var))) {
                    throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                        fmt("Argument %u: cannot bind INF or NAN to %s", argn, type_named));
                }

                const char *str = ZSTR_VAL(as_string(b_var, tmp));

                if (sqltype == SQL_INT128) {
                    util->getInt128(&st)->fromString(&st, scale, str, reinterpret_cast<FB_I128*>(sqldata));
                } else if (sqltype == SQL_DEC16) {
                    util->getDecFloat16(&st)->fromString(&st, str, reinterpret_cast<FB_DEC16*>(sqldata));
                } else {
                    util->getDecFloat34(&st)->fromString(&st, str, reinterpret_cast<FB_DEC34*>(sqldata));
                }
            } break;

            case SQL_TYPE_DATE:
            case SQL_TYPE_TIME:
            case SQL_TIME_TZ:
            case SQL_TIMESTAMP:
            case SQL_TIMESTAMP_TZ:
                bind_datetime(b_var, argn, var, sqldata, type_named);
                break;

            case SQL_BOOLEAN:
                if (Z_TYPE_P(b_var) == IS_FALSE) {
                    *reinterpret_cast<FB_BOOLEAN*>(sqldata) = FB_FALSE;
                } else if (Z_TYPE_P(b_var) == IS_TRUE) {
                    *reinterpret_cast<FB_BOOLEAN*>(sqldata) = FB_TRUE;
                } else {
                    throw wrong_type();
                }
                break;

            case SQL_BLOB: {
                ISC_QUAD bl_id;
                if (Z_TYPE_P(b_var) == IS_OBJECT && Z_OBJCE_P(b_var) == FireBird_Blob_Id_ce) {
                    bl_id = blobs.from_id(get_firebird_blob_id_from_zval(b_var)->bl_id);
                } else if (Z_TYPE_P(b_var) == IS_OBJECT && Z_OBJCE_P(b_var) == FireBird_Blob_ce) {
                    auto blob = get_firebird_blob_from_zval(b_var);
                    if (fbu_get_database(blob->dbh) != &dba) {
                        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
                            fmt("Argument %u: Blob belongs to a different or closed database", argn));
                    }
                    bl_id = blobs.from_id(dba.get_blob(blob->blh)->get_info()->id);
                } else if (is_stringable(b_var)) {
                    // The cast operates on a const view only: blob binders do not modify the string
                    bl_id = blobs.from_string(const_cast<zend_string*>(as_string(b_var, tmp)));
                } else {
                    throw wrong_type();
                }
                *reinterpret_cast<ISC_QUAD*>(sqldata) = bl_id;
            } break;

            case SQL_TEXT:
            case SQL_VARYING: {
                if (!is_stringable(b_var)) {
                    throw wrong_type();
                }

                const zend_string *str = as_string(b_var, tmp);

                if (ZSTR_LEN(str) > var.length) {
                    throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                        fmt("Argument %u: string of size %zu does not fit buffer of size %u",
                            argn, ZSTR_LEN(str), var.length));
                }

                if (sqltype == SQL_VARYING) {
                    auto buf = reinterpret_cast<firebird_vary*>(sqldata);
                    buf->vary_length = static_cast<unsigned short>(ZSTR_LEN(str));
                    memcpy(buf->vary_string, ZSTR_VAL(str), ZSTR_LEN(str));
                } else {
                    memcpy(sqldata, ZSTR_VAL(str), ZSTR_LEN(str));
                    memset(&sqldata[ZSTR_LEN(str)], ' ', var.length - ZSTR_LEN(str));
                }
            } break;

            case SQL_ARRAY:
                throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                    fmt("Argument %u: ARRAY type is not supported", argn));

            default:
                throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                    fmt("Argument %u: binding SQL type %s (%u) is not supported", argn, type_named, sqltype));
        }
    }
} // bind_row

// Binds ticks (int), a string (any format strtotime() understands, including
// fractions and zones) or a DateTimeInterface.
void Statement::bind_datetime(zval *b_var, unsigned argn, const firebird_var &var,
    unsigned char *sqldata, const char *type_named)
{
    auto util = master->getUtilInterface();
    const auto sqltype = var.type;
    const bool has_date = sqltype == SQL_TYPE_DATE || sqltype == SQL_TIMESTAMP || sqltype == SQL_TIMESTAMP_TZ;

    // Ticks, as fetched with FBP_FETCH_DATETIME_TICKS. WITH TIME ZONE types take UTC ticks.
    if (Z_TYPE_P(b_var) == IS_LONG) {
        const zend_long ticks = Z_LVAL_P(b_var);
        const zend_long max = has_date
            ? (zend_long)(FBP_TICKS_MAX_DATE - FBP_TICKS_MIN_DATE + 1) * FBP_TICKS_PER_DAY
            : FBP_TICKS_PER_DAY;

        if (ticks < 0 || ticks >= max) {
            throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                fmt("Argument %u: ticks " ZEND_LONG_FMT " out of range for %s", argn, ticks, type_named));
        }

        // DATE drops the time part, like CAST(TIMESTAMP AS DATE)
        const ISC_DATE date = (ISC_DATE)(ticks / FBP_TICKS_PER_DAY) + FBP_TICKS_MIN_DATE;
        const ISC_TIME time = (ISC_TIME)(ticks % FBP_TICKS_PER_DAY);

        switch (sqltype) {
            case SQL_TYPE_DATE:
                *reinterpret_cast<ISC_DATE*>(sqldata) = date;
                break;
            case SQL_TYPE_TIME:
                *reinterpret_cast<ISC_TIME*>(sqldata) = time;
                break;
            case SQL_TIME_TZ: {
                auto tz = reinterpret_cast<ISC_TIME_TZ*>(sqldata);
                tz->utc_time = time;
                tz->time_zone = FBP_ZONE_OFFSET_0;
            } break;
            case SQL_TIMESTAMP: {
                auto ts = reinterpret_cast<ISC_TIMESTAMP*>(sqldata);
                ts->timestamp_date = date;
                ts->timestamp_time = time;
            } break;
            case SQL_TIMESTAMP_TZ: {
                auto tz = reinterpret_cast<ISC_TIMESTAMP_TZ*>(sqldata);
                tz->utc_timestamp.timestamp_date = date;
                tz->utc_timestamp.timestamp_time = time;
                tz->time_zone = FBP_ZONE_OFFSET_0;
            } break;
            default:
                break;
        }
        return;
    }

    zval dateo;
    ZVAL_UNDEF(&dateo);
    const timelib_time *t = nullptr;

    if (Z_TYPE_P(b_var) == IS_OBJECT && instanceof_function(Z_OBJCE_P(b_var), php_date_get_interface_ce())) {
        t = Z_PHPDATE_P(b_var)->time;
        if (!t) {
            throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                fmt("Argument %u: DateTime object is not initialized", argn));
        }
    } else if (Z_TYPE_P(b_var) == IS_STRING) {
        // Zone-less types parse in UTC, so a wall-clock time that date.timezone skips
        // (DST gap) is not moved. A zone written in the string still wins.
        const bool zoneless = sqltype == SQL_TYPE_DATE || sqltype == SQL_TYPE_TIME || sqltype == SQL_TIMESTAMP;
        php_date_instantiate(php_date_get_date_ce(), &dateo);
        if (!php_date_initialize(Z_PHPDATE_P(&dateo), Z_STRVAL_P(b_var), Z_STRLEN_P(b_var), NULL,
                zoneless ? get_utc_tz() : nullptr, 0)) {
            zval_ptr_dtor(&dateo);
            throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                fmt("Argument %u: could not parse '%s' as %s", argn, Z_STRVAL_P(b_var), type_named));
        }
        t = Z_PHPDATE_P(&dateo)->time;
    } else {
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
            fmt("Argument %u: type mismatch '%s' to SQL type '%s'", argn, zend_zval_type_name(b_var), type_named));
    }

    // Copy what is needed before the temporary object goes away
    const timelib_sll y = t->y, m = t->m, d = t->d;
    const unsigned h = (unsigned)t->h, mi = (unsigned)t->i, sec = (unsigned)t->s;
    const unsigned fractions = FB_USEC_TO_FRACTIONS(t->us);
    char zone_buf[16];
    std::string zone = zone_name(t, zone_buf, sizeof(zone_buf));

    if (Z_TYPE(dateo) != IS_UNDEF) zval_ptr_dtor(&dateo);

    if (has_date && (y < 1 || y > 9999)) {
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
            fmt("Argument %u: year %lld is out of range for %s", argn, (long long)y, type_named));
    }

    switch (sqltype) {
        case SQL_TYPE_DATE:
            *reinterpret_cast<ISC_DATE*>(sqldata) = util->encodeDate((unsigned)y, (unsigned)m, (unsigned)d);
            break;
        case SQL_TYPE_TIME:
            *reinterpret_cast<ISC_TIME*>(sqldata) = util->encodeTime(h, mi, sec, fractions);
            break;
        case SQL_TIME_TZ:
            util->encodeTimeTz(&st, reinterpret_cast<ISC_TIME_TZ*>(sqldata), h, mi, sec, fractions, zone.c_str());
            break;
        case SQL_TIMESTAMP: {
            auto ts = reinterpret_cast<ISC_TIMESTAMP*>(sqldata);
            ts->timestamp_date = util->encodeDate((unsigned)y, (unsigned)m, (unsigned)d);
            ts->timestamp_time = util->encodeTime(h, mi, sec, fractions);
        } break;
        case SQL_TIMESTAMP_TZ:
            util->encodeTimeStampTz(&st, reinterpret_cast<ISC_TIMESTAMP_TZ*>(sqldata),
                (unsigned)y, (unsigned)m, (unsigned)d, h, mi, sec, fractions, zone.c_str());
            break;
        default:
            break;
    }
}

// Closes the cursor, if any. The interface is released even when close() fails, and
// the member is cleared first so a throw never leaves it dangling.
void Statement::free_cursor()
{
    if (!cursor) return;

    auto c = cursor;
    cursor = nullptr;

    try {
        c->close(&st);
    } catch (...) {
        c->release();
        throw;
    }
}

// Opens a fresh cursor over the currently bound input, replacing any previous one.
void Statement::open_cursor(Transaction &tra)
{
    free_cursor();
    cursor_exhausted = false;
    scroll_fetched = false;
    cursor = tra.open_cursor(get(), input_metadata, in_buffer, output_metadata,
        scrollable ? IStatement::CURSOR_TYPE_SCROLLABLE : 0);
}

Transaction &Statement::get_executed_transaction()
{
    if (!executed_trh) {
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "BUG: statement expected to be executed before reading blob contents");
    }
    return *dba.get_transaction(executed_trh);
}

void Statement::close_cursor()
{
    if (!cursor) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_dsql_cursor_close_err);
    }
    cursor_exhausted = true;
    free_cursor();
}

int Statement::fetch_next()
{
    FBDEBUG("Statement::fetch_next(this=%p, out_buffer=%p)", this, out_buffer);

    // As in Firebird: rows come from what execute returns (the IResultSet of
    // openCursor(), or the output message of IStatement::execute()). A statement
    // that was only prepared has nothing to fetch.
    if (!is_executed) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_dsql_cursor_not_open);
    }

    if (!has_cursor) {
        // Non-cursor statements expose their output message (RETURNING,
        // EXECUTE PROCEDURE) as exactly one row, once per execute.
        if (cursor_exhausted) return IStatus::RESULT_NO_DATA;
        cursor_exhausted = true;
        return IStatus::RESULT_OK;
    }

    // Exhausted, or closed with close_cursor()
    if (cursor_exhausted || !cursor) return IStatus::RESULT_NO_DATA;

    auto fetch_res = cursor->fetchNext(&st, out_buffer);
    if (fetch_res != IStatus::RESULT_OK) {
        cursor_exhausted = true;
        free_cursor();
    }
    return fetch_res;
}

void Statement::output_buffer_to_array(fbp_row_shape shape, int flags, HashTable **hash)
{
    zval *result;

    switch (shape) {
        case FBP_ROW_HASHED:
            if (!ht_aliases) alloc_ht_aliases();
            *hash = zend_array_dup(ht_aliases);
            break;
        case FBP_ROW_INDEXED:
            if (!ht_ind) alloc_ht_ind();
            *hash = zend_array_dup(ht_ind);
            break;
    }

    try {
        for (unsigned int index = 0; index < info.out_vars_count; index++) {
            result = zend_hash_get_current_data(*hash);
            var_zval(result, index, flags);
            zend_hash_move_forward(*hash);
        }
    } catch (...) {
        zend_array_destroy(*hash);
        *hash = nullptr;
        throw;
    }

    zend_hash_internal_pointer_reset(*hash);
}

namespace {

// UNIX time straight from the wire: ISC_DATE counts days from 1858-11-17, so day
// 40587 is 1970-01-01, and ISC_TIME counts 1/10000 s
int64_t fb_to_epoch(ISC_DATE date, ISC_TIME time)
{
    return (static_cast<int64_t>(date) - 40587) * 86400 + time / ISC_TIME_SECONDS_PRECISION;
}

} // anonymous namespace

// Builds a DateTimeZone object from a zone name
static void make_tz_obj(zval *tzo, const char *zone)
{
    zval arg;
    ZVAL_STRING(&arg, zone);
    zend_result res = object_init_with_constructor(tzo, php_date_get_timezone_ce(), 1, &arg, nullptr);
    zval_ptr_dtor(&arg);
    if (res == FAILURE || EG(exception)) {
        if (EG(exception)) zend_clear_exception();
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
            std::string("Time zone '") + zone + "' is not known to PHP");
    }
}

zval *Statement::get_utc_tz()
{
    if (Z_TYPE(utc_tz) != IS_OBJECT) make_tz_obj(&utc_tz, "UTC");
    return &utc_tz;
}

// Returns the scratch DateTime for a zone (ZONE_UTC for zone-less types),
// building it on first use from the zone name. Built once per zone: this is the only place a DateTimeZone is
// constructed or "now" is parsed.
zend_object *Statement::date_scratch_for(int32_t zone_id, const char *zone)
{
    auto it = date_scratch.find(zone_id);
    if (it != date_scratch.end()) return it->second;

    zval tzo, dateo;
    make_tz_obj(&tzo, zone_id == ZONE_UTC ? "UTC" : zone);

    php_date_instantiate(php_date_get_date_ce(), &dateo);
    bool ok = php_date_initialize(Z_PHPDATE_P(&dateo), "", 0, NULL, &tzo, 0);
    zval_ptr_dtor(&tzo);

    if (!ok) {
        zval_ptr_dtor(&dateo);
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Could not create DateTime");
    }

    date_scratch.emplace(zone_id, Z_OBJ(dateo));
    return Z_OBJ(dateo);
}

// Calls a DateTime method on obj and discards the result
static void date_call(zend_object *obj, const char *name, uint32_t argc, zval *argv)
{
    auto fn = static_cast<zend_function *>(
        zend_hash_str_find_ptr(&php_date_get_date_ce()->function_table, name, strlen(name)));
    zval rv;
    ZVAL_UNDEF(&rv);

    zend_call_known_instance_method(fn, obj, &rv, argc, argv);
    zval_ptr_dtor(&rv);

    if (EG(exception)) {
        zend_clear_exception();
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, std::string("DateTime::") + name + "() failed");
    }
}

// Sets a DateTime value for a decoded date/time cell. The scratch object is updated
// through DateTime's own methods, so PHP recomputes the offset and DST for that
// date (setting the fields directly would keep the offset of "now"), then cloned.
void Statement::make_date_obj(zval *val, unsigned type, unsigned y, unsigned mo, unsigned d,
    unsigned h, unsigned mi, unsigned sec, unsigned frac, int32_t zone_id, const char *zone, int64_t epoch)
{
    zend_object *scratch = date_scratch_for(zone_id, zone);
    php_date_obj *obj = php_date_obj_from_obj(scratch);
    const unsigned usec = FB_FRACTIONS_TO_USEC(frac);

    if (type == SQL_TIMESTAMP_TZ) {
        // Exact instant: avoids guessing in the hour repeated when DST ends
        zval arg;
        ZVAL_LONG(&arg, epoch);
        date_call(scratch, "settimestamp", 1, &arg);
        obj->time->us = usec; // setTimestamp() clears it; the offset does not depend on it
    } else {
        // Wall-clock fields; TIME types get today's date (in the scratch zone, UTC for TIME)
        if (type == SQL_TYPE_DATE || type == SQL_TIMESTAMP) {
            obj->time->y = y;
            obj->time->m = mo;
            obj->time->d = d;
        } else {
            zval now;
            ZVAL_LONG(&now, time(nullptr));
            date_call(scratch, "settimestamp", 1, &now);
        }

        zval args[4];
        ZVAL_LONG(&args[0], h);
        ZVAL_LONG(&args[1], mi);
        ZVAL_LONG(&args[2], sec);
        ZVAL_LONG(&args[3], usec);
        date_call(scratch, "settime", 4, args);
    }

    ZVAL_OBJ(val, scratch->handlers->clone_obj(scratch));
}

int Statement::var_zval(zval *val, unsigned int index, int flags)
{
    FBDEBUG("%s(index=%u)", __func__, index);
    IUtil* util = master->getUtilInterface();

    static const uint64_t scales[] = { 1, 10, 100, 1000, 10000, 100000, 1000000,
        10000000, 100000000, 1000000000, 10000000000ULL, 100000000000ULL,
        1000000000000ULL, 10000000000000ULL, 100000000000000ULL,
        1000000000000000ULL, 10000000000000000ULL, 100000000000000000ULL,
        1000000000000000000ULL
    };

    const auto &var = out_vars[index];
    auto nullind = *(int16_t*)(out_buffer + var.null_offset);

    if (nullind) {
        ZVAL_NULL(val);
        return SUCCESS;
    }

    auto type = var.type;
    auto len = var.length;
    auto scale = var.scale;
    auto data = out_buffer + var.offset;

    char str_buf[255];
    int64_t long_val;

    // Date/time columns: DateTime objects
    unsigned y = 0, mo = 0, d = 0, h = 0, mi = 0, sec = 0, frac = 0;
    char zone[40] = {0};
    int32_t zone_id = ZONE_UTC;
    int64_t epoch = 0;

    switch (type)
    {
        case SQL_VARYING:
            len = ((firebird_vary *) data)->vary_length;
            data = ((firebird_vary *) data)->vary_string;
            // fall through
        case SQL_TEXT:
            ZVAL_STRINGL(val, (char*)data, len);
            return SUCCESS;
        case SQL_BOOLEAN:
            ZVAL_BOOL(val, *(FB_BOOLEAN *) data);
            return SUCCESS;
        case SQL_INT128:
            util->getInt128(&st)->toString(&st, (FB_I128 *)data, scale, sizeof(str_buf), str_buf);
            ZVAL_STRING(val, str_buf);
            return SUCCESS;
        case SQL_DEC16:
            util->getDecFloat16(&st)->toString(&st, (FB_DEC16 *)data, sizeof(str_buf), str_buf);
            ZVAL_STRING(val, str_buf);
            return SUCCESS;
        case SQL_DEC34:
            util->getDecFloat34(&st)->toString(&st, (FB_DEC34 *)data, sizeof(str_buf), str_buf);
            ZVAL_STRING(val, str_buf);
            return SUCCESS;
        case SQL_FLOAT:
            ZVAL_DOUBLE(val, *(float *) data);
            return SUCCESS;
        case SQL_DOUBLE:
            ZVAL_DOUBLE(val, *(double *) data);
            return SUCCESS;
        case SQL_BLOB:
            if (flags & FBP_FETCH_BLOB_TEXT) {
                ZVAL_STR(val, get_executed_transaction().get_blob_contents((ISC_QUAD *)data));
            } else {
                object_init_ex(val, FireBird_Blob_Id_ce);
                FireBird_Blob_Id___construct(val, *(ISC_QUAD *)data);
            }
            return SUCCESS;

        case SQL_SHORT:
            long_val = *(int16_t*) data;
            goto _sql_long;
        case SQL_LONG:
            long_val = *(int32_t*) data;
            goto _sql_long;
        case SQL_INT64:
            long_val = *(int64_t*) data;
_sql_long:
            if (scale == 0) {
                ZVAL_LONG(val, long_val);
            } else {
                // Unsigned magnitude: -INT64_MIN does not fit int64_t
                const uint64_t f = scales[-scale];
                const uint64_t mag = long_val < 0 ? 0 - static_cast<uint64_t>(long_val) : static_cast<uint64_t>(long_val);
                int str_len = snprintf(str_buf, sizeof(str_buf), "%s%" PRIu64 ".%0*" PRIu64,
                    long_val < 0 ? "-" : "", mag / f, -scale, mag % f);
                ZVAL_STRINGL(val, str_buf, str_len);
            }
            return SUCCESS;

        case SQL_TYPE_DATE:
            if (flags & FBP_FETCH_DATETIME_TICKS) {
                ZVAL_LONG(val, (zend_long)(*(ISC_DATE *)data - FBP_TICKS_MIN_DATE) * FBP_TICKS_PER_DAY);
                return SUCCESS;
            }
            util->decodeDate(*(ISC_DATE *)data, &y, &mo, &d);
            break;
        case SQL_TYPE_TIME:
            if (flags & FBP_FETCH_DATETIME_TICKS) {
                ZVAL_LONG(val, *(ISC_TIME *)data);
                return SUCCESS;
            }
            util->decodeTime(*(ISC_TIME *)data, &h, &mi, &sec, &frac);
            break;
        case SQL_TIME_TZ:
            if (flags & FBP_FETCH_DATETIME_TICKS) {
                ZVAL_LONG(val, ((ISC_TIME_TZ *)data)->utc_time);
                return SUCCESS;
            }
            util->decodeTimeTz(&st, (ISC_TIME_TZ *)data, &h, &mi, &sec, &frac, sizeof(zone), zone);
            zone_id = ((ISC_TIME_TZ *)data)->time_zone;
            break;
        case SQL_TIMESTAMP: {
            ISC_TIMESTAMP *ts = (ISC_TIMESTAMP *) data;
            if (flags & FBP_FETCH_DATETIME_TICKS) {
                ZVAL_LONG(val, (zend_long)(ts->timestamp_date - FBP_TICKS_MIN_DATE) * FBP_TICKS_PER_DAY + ts->timestamp_time);
                return SUCCESS;
            }
            util->decodeDate(ts->timestamp_date, &y, &mo, &d);
            util->decodeTime(ts->timestamp_time, &h, &mi, &sec, &frac);
        } break;
        case SQL_TIMESTAMP_TZ: {
            ISC_TIMESTAMP_TZ *ts = (ISC_TIMESTAMP_TZ *) data;
            if (flags & FBP_FETCH_DATETIME_TICKS) {
                ZVAL_LONG(val, (zend_long)(ts->utc_timestamp.timestamp_date - FBP_TICKS_MIN_DATE) * FBP_TICKS_PER_DAY
                    + ts->utc_timestamp.timestamp_time);
                return SUCCESS;
            }
            // The stored instant is UTC already; the decoded fields are zone-local
            epoch = fb_to_epoch(ts->utc_timestamp.timestamp_date, ts->utc_timestamp.timestamp_time);
            util->decodeTimeStampTz(&st, ts, &y, &mo, &d, &h, &mi, &sec, &frac, sizeof(zone), zone);
            zone_id = ts->time_zone;
        } break;

        default:
            throw Php_Firebird_Exception(FireBird_Fb_Exception_ce,
                fmt("Fetching SQL type %u (field %s) is not supported", type, out_vars[index].alias));
    }

    make_date_obj(val, type, y, mo, d, h, mi, sec, frac, zone_id, zone, epoch);

    return SUCCESS;
}

void Statement::execute(size_t trh)
{
    auto &tra = *dba.get_transaction(trh);

    // As isc_dsql_execute() does. FLAG_HAS_CURSOR covers SELECT, multi-row DML
    // RETURNING and EXECUTE BLOCK with outputs; the DML is applied when the cursor opens.
    if (has_cursor) {
        open_cursor(tra);
    } else {
        // Any output (single-row INSERT ... RETURNING, EXECUTE PROCEDURE) lands in
        // out_buffer and is fetched once. SET TRANSACTION is adopted by Transaction.
        free_cursor();
        tra.execute_statement(get(), input_metadata, in_buffer, output_metadata, out_buffer);
        cursor_exhausted = false;
    }

    is_executed = true;
    executed_trh = trh;
}

Statement::~Statement()
{
    FBDEBUG("~Statement(this=%p)", this);

    try
    {
        free_cursor();
        if (stmt) {
            stmt->free(&st);
            stmt = nullptr;
        }
    }
    catch (...)
    {
        fbu_report_exception_as_warning(__FILE__, __LINE__);
    }

    if (cursor) {
        cursor->release();
        cursor = nullptr;
    }

    if (stmt) {
        stmt->release();
        stmt = nullptr;
    }

    if (input_metadata) {
        input_metadata->release();
        input_metadata = nullptr;
    }

    if (output_metadata) {
        output_metadata->release();
        output_metadata = nullptr;
    }

    if (in_buffer) {
        free(in_buffer);
        in_buffer = nullptr;
    }

    if (out_buffer) {
        free(out_buffer);
        out_buffer = nullptr;
    }

    if (ht_aliases) {
        zend_array_destroy(ht_aliases);
        ht_aliases = nullptr;
    }

    if (ht_ind) {
        zend_array_destroy(ht_ind);
        ht_ind = nullptr;
    }

    for (auto &it: date_scratch) OBJ_RELEASE(it.second);
    date_scratch.clear();
    zval_ptr_dtor(&utc_tz);
    ZVAL_UNDEF(&utc_tz);

    if (info.sql) {
        efree((void *)info.sql);
        info.sql = nullptr;
    }

    if (info.name) {
        efree((void *)info.name);
        info.name = nullptr;
    }
}

// Adds a unique key for a column: the alias itself, or ALIAS_01, ALIAS_02, ... for
// duplicates, FIELD_01, ... for empty aliases.
void Statement::insert_alias(const char *alias)
{
    std::string key = alias;
    const std::string base = *alias ? alias : "FIELD";

    for (unsigned i = 1; key.empty() || zend_hash_str_exists(ht_aliases, key.data(), key.size()); i++) {
        char suffix[16];
        snprintf(suffix, sizeof(suffix), "_%02u", i);
        key = base + suffix;
    }

    zval t2;
    ZVAL_NULL(&t2);
    zend_hash_str_add_new(ht_aliases, key.data(), key.size(), &t2);
}

void Statement::alloc_ht_aliases()
{
    ALLOC_HASHTABLE(ht_aliases);
    zend_hash_init(ht_aliases, info.out_vars_count, NULL, ZVAL_PTR_DTOR, 0);

    for (unsigned int index = 0; index < info.out_vars_count; index++) {
        insert_alias(output_metadata->getAlias(&st, index));
    }
}

void Statement::alloc_ht_ind()
{
    ALLOC_HASHTABLE(ht_ind);
    zend_hash_init(ht_ind, info.out_vars_count, NULL, ZVAL_PTR_DTOR, 0);

    zval t2;
    ZVAL_NULL(&t2);

    for (unsigned int index = 0; index < info.out_vars_count; index++) {
        zend_hash_index_add(ht_ind, index, &t2);
    }
}

void Statement::get_statistics(zval *stats)
{
    unsigned char req[] = { isc_info_sql_records };
    unsigned char resp[64] = { 0 };
    ISC_UINT64 insert_count = 0, update_count = 0, delete_count = 0, select_count = 0;

    get()->getInfo(&st, sizeof(req), req, sizeof(resp), resp);

    // isc_info_sql_records, 2-byte length, then { item, 2-byte length, value } entries
    if (resp[0] != isc_info_sql_records) {
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "BUG: isc_info_sql_records missing in statement info");
    }

    const ISC_UCHAR *p = resp + 3;
    const ISC_UCHAR *end = resp + std::min<size_t>(3 + isc_portable_integer(resp + 1, 2), sizeof(resp));

    while (p + 3 <= end && *p != isc_info_end) {
        const ISC_UCHAR item = *p++;
        const unsigned len = static_cast<unsigned>(isc_portable_integer(p, 2)); p += 2;
        if (len > 8 || p + len > end) break;
        const ISC_UINT64 count = static_cast<ISC_UINT64>(isc_portable_integer(p, static_cast<short>(len))); p += len;

        switch (item) {
            case isc_info_req_insert_count: insert_count += count; break;
            case isc_info_req_update_count: update_count += count; break;
            case isc_info_req_delete_count: delete_count += count; break;
            case isc_info_req_select_count: select_count += count; break;
            default:
                // Not sent by Firebird 5, which only reports the four counts above.
                // Each item carries its length, so an unknown one is skipped safely.
                break;
        }
    }

    FBDEBUG("%s: insert_count=%llu, update_count=%llu, delete_count=%llu, select_count=%llu", __func__,
        (unsigned long long)insert_count, (unsigned long long)update_count,
        (unsigned long long)delete_count, (unsigned long long)select_count);

    auto obj = Z_OBJ_P(stats);
    auto ce = FireBird_Statement_Statistics_ce;
    zend_update_property_long(ce, obj, "insert_count", sizeof("insert_count") - 1, (zend_long)insert_count);
    zend_update_property_long(ce, obj, "update_count", sizeof("update_count") - 1, (zend_long)update_count);
    zend_update_property_long(ce, obj, "delete_count", sizeof("delete_count") - 1, (zend_long)delete_count);
    zend_update_property_long(ce, obj, "select_count", sizeof("select_count") - 1, (zend_long)select_count);
    zend_update_property_long(ce, obj, "affected_count", sizeof("affected_count") - 1,
        (zend_long)(insert_count + update_count + delete_count));
}

const firebird_stmt_info *Statement::get_info()
{
    return &info;
}

IMessageMetadata *Statement::get_input_metadata()
{
    get();
    return input_metadata;
}

bool Statement::has_blob_input()
{
    for (const auto &var: in_vars) {
        if (var.type == SQL_BLOB) return true;
    }
    return false;
}

void Statement::get_plan(bool detailed, zval *plan)
{
    const char *text = get()->getPlan(&st, detailed);

    if (!text) {
        ZVAL_EMPTY_STRING(plan);
        return;
    }

    // Firebird starts the plan with a newline
    while (*text == '\n') text++;

    ZVAL_STRING(plan, text);
}

void Statement::set_name(const char *name)
{
    get()->setCursorName(&st, name);

    if (info.name) efree((void *)info.name);
    info.name = estrdup(name);
}

void Statement::set_timeout(unsigned ms)
{
    get()->setTimeout(&st, ms);
}

unsigned Statement::get_timeout()
{
    return get()->getTimeout(&st);
}

IStatement *Statement::get()
{
    FBDEBUG("Statement::get()=%p", stmt);
    if (stmt) {
        return stmt;
    }
    throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_stmt_handle);
}

// Only cursor statements can scroll. Called after prepare(), before the first execute().
void Statement::set_scrollable()
{
    if (!has_cursor) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_no_cursor);
    }
    scrollable = true;
}

// Not executed or closed cursor reported the way Firebird does
IResultSet *Statement::get_open_cursor()
{
    if (!cursor) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_dsql_cursor_not_open);
    }
    return cursor;
}

// The cursor stays open past either end, so the caller can scroll back
int Statement::fetch_scroll(fbp_scroll_direction direction, int position)
{
    auto c = get_open_cursor();
    scroll_fetched = true;

    switch (direction) {
        case FBP_SCROLL_NEXT:     return c->fetchNext(&st, out_buffer);
        case FBP_SCROLL_PRIOR:    return c->fetchPrior(&st, out_buffer);
        case FBP_SCROLL_FIRST:    return c->fetchFirst(&st, out_buffer);
        case FBP_SCROLL_LAST:     return c->fetchLast(&st, out_buffer);
        case FBP_SCROLL_ABSOLUTE: return c->fetchAbsolute(&st, position, out_buffer);
        case FBP_SCROLL_RELATIVE: return c->fetchRelative(&st, position, out_buffer);
    }

    ZEND_UNREACHABLE();
}

bool Statement::is_bof()
{
    return get_open_cursor()->isBof(&st);
}

bool Statement::is_eof()
{
    return get_open_cursor()->isEof(&st);
}

// The server reads the rest of the result into its scrollable cursor cache to count it
ISC_INT64 Statement::record_count()
{
    const unsigned char req[] = { IResultSet::INF_RECORD_COUNT, isc_info_end };
    unsigned char resp[32] = { 0 };

    auto c = get_open_cursor();

    // Firebird 5.0.3 remote server bug: the output format arrives with the first fetch,
    // and rows cached by INF_RECORD_COUNT before that fail with "Data type unknown".
    // Deliver it with a fetch, then go back before the first row.
    if (!scroll_fetched) {
        c->fetchFirst(&st, out_buffer);
        c->fetchAbsolute(&st, 0, out_buffer);
        scroll_fetched = true;
    }

    c->getInfo(&st, sizeof(req), req, sizeof(resp), resp);

    // INF_RECORD_COUNT, 2-byte length, value
    if (resp[0] != IResultSet::INF_RECORD_COUNT) {
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Unexpected response to INF_RECORD_COUNT");
    }

    const unsigned len = static_cast<unsigned>(isc_portable_integer(resp + 1, 2));
    if (len > 8 || 3 + len > sizeof(resp)) {
        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Unexpected response to INF_RECORD_COUNT");
    }

    return isc_portable_integer(resp + 3, static_cast<short>(len));
}

void Statement::get_var_info(int in, zend_long index, zval *var_info)
{
    std::vector<firebird_var> *vars;

    if (in) {
        vars = &in_vars;
    } else {
        vars = &out_vars;
    }

    if (index < 0 || (size_t)index >= (*vars).size()) {
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce, "Invalid var index");
    }

    char type_buf[64];
    auto var = &(*vars)[index];

    zend_update_property_string(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "field", sizeof("field") - 1, var->field);

    zend_update_property_string(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "alias", sizeof("alias") - 1, var->alias);

    zend_update_property_string(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "relation", sizeof("relation") - 1, var->relation);

    zend_update_property_string(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "type_str", sizeof("type_str") - 1,
        fbu_get_sql_type_name(var, type_buf, sizeof(type_buf)));

    zend_update_property_long(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "type", sizeof("type") - 1, var->type);

    zend_update_property_long(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "subtype", sizeof("subtype") - 1, var->subtype);

    zend_update_property_long(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "length", sizeof("length") - 1, var->length);

    zend_update_property_long(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "scale", sizeof("scale") - 1, var->scale);

    zend_update_property_bool(FireBird_Var_Info_ce, Z_OBJ_P(var_info),
        "is_nullable", sizeof("is_nullable") - 1, var->is_nullable);
}

} // namespace
