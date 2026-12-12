/*
  +----------------------------------------------------------------------+
  | Authors: Martins Lazdans <marrtins@dqdp.net>                         |
  +----------------------------------------------------------------------+
*/

#include <firebird/Interface.h>
// #include <execinfo.h>
#include <iostream>
#include <cstdlib>
#include <string>

#include "fbp/base.hpp"
#include "fbp/database.hpp"
#include "fbp/service.hpp"
#include "fbp/statement.hpp"
#include "fbp/blob.hpp"
#include "fbp/batch.hpp"
#include "fbp/event.hpp"
#include "firebird_php.hpp"
#include "firebird_utils.h"

extern "C" {
#include "ibase.h"
#include "php.h"
#include "zend_exceptions.h"
#include "zend_enum.h"
#include "ext/spl/spl_exceptions.h"
#include "ext/date/php_date.h"
}

using namespace Firebird;

// Destructors run from free_obj or during request shutdown, where throwing a PHP
// exception is unsafe (no stack frame at shutdown). Report the error as a warning.
void fbu_report_exception_as_warning(const char *file, size_t line)
{
    auto eptr = std::current_exception();
    if (!eptr) return;

    std::string error_msg;
    try {
        std::rethrow_exception(eptr);
    } catch (const FbException& e) {
        char msg[1024];
        fb_get_master_interface()->getUtilInterface()->formatStatus(msg, sizeof(msg), e.getStatus());
        error_msg = msg;
    } catch (const std::exception& e) {
        error_msg = e.what();
    } catch (...) {
        error_msg = "Unhandled exception";
    }

#ifdef PHP_DEBUG
    php_error_docref(NULL, E_WARNING, "%s (%s:%zu)", error_msg.c_str(), file, line);
#else
    (void)file; (void)line;
    php_error_docref(NULL, E_WARNING, "%s", error_msg.c_str());
#endif
}

static std::string fbu_fb_message(ISC_STATUS code)
{
    const ISC_STATUS err[] = { isc_arg_gds, code, isc_arg_end };
    const ISC_STATUS *vector = err;
    char msg[512];

    if (fb_interpret(msg, sizeof(msg), &vector)) {
        return msg;
    }

    return "Firebird error " + std::to_string(code);
}

Php_Firebird_Exception::Php_Firebird_Exception(zend_class_entry *ce, ISC_STATUS fb_code)
    : std::runtime_error(fbu_fb_message(fb_code)),
    ce(ce),
    fb_code(fb_code)
{
}

// Instance of ce (Fb_Exception or a subclass) with message, code and the extension
// source location set
static void fbu_init_exception(zval *ex, zend_class_entry *ce, const char *file, size_t line,
    const char *msg, size_t msg_len, zend_long code)
{
    if (!ce || !instanceof_function(ce, FireBird_Fb_Exception_ce)) {
        ce = FireBird_Fb_Exception_ce;
    }

    object_init_ex(ex, ce);
    zend_update_property_stringl(FireBird_Fb_Exception_ce, Z_OBJ_P(ex), "message", sizeof("message") - 1, msg, msg_len);
    zend_update_property_long(FireBird_Fb_Exception_ce, Z_OBJ_P(ex), "code", sizeof("code") - 1, code);
    zend_update_property_string(FireBird_Fb_Exception_ce, Z_OBJ_P(ex), "file_ext", sizeof("file_ext") - 1, file);
    zend_update_property_long(FireBird_Fb_Exception_ce, Z_OBJ_P(ex), "line_ext", sizeof("line_ext") - 1, (zend_long)line);
}

void fbu_throw(zend_class_entry *ce, const char *file, size_t line, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    zend_string *msg = zend_vstrpprintf(0, format, args);
    va_end(args);

    zval ex;
    fbu_init_exception(&ex, ce, file, line, ZSTR_VAL(msg), ZSTR_LEN(msg), 0);
    zend_string_release(msg);

    zend_throw_exception_object(&ex);
}

// One Fb_Status_Item per message in a status vector. Returns the messages joined
// with "\n" and the first item's code.
static std::string fbu_status_items(const ISC_STATUS *vector, zval *items, zend_long *first_code)
{
    std::string joined;
    char msg[1024];

    array_init(items);

    for (;;) {
        // The code fb_interpret() is about to format; it skips a leading SQLSTATE too
        if (vector[0] == isc_arg_sql_state) vector += 2;

        zend_long code = 0;
        if (vector[0] == isc_arg_gds && vector[1] == 0 && vector[2] == isc_arg_warning) {
            code = vector[3];
        } else if (vector[0] == isc_arg_gds || vector[0] == isc_arg_warning) {
            code = vector[1];
        }

        ISC_LONG len = fb_interpret(msg, sizeof(msg), &vector);
        if (!len) break;

        if (first_code && zend_hash_num_elements(Z_ARRVAL_P(items)) == 0) {
            *first_code = code;
        }

        zval item;
        object_init_ex(&item, FireBird_Fb_Status_Item_ce);
        zend_update_property_long(FireBird_Fb_Status_Item_ce, Z_OBJ(item), "code", sizeof("code") - 1, code);
        zend_update_property_stringl(FireBird_Fb_Status_Item_ce, Z_OBJ(item), "message", sizeof("message") - 1, msg, len);
        zend_hash_next_index_insert(Z_ARRVAL_P(items), &item);

        if (!joined.empty()) joined += "\n";
        joined.append(msg, len);
    }

    return joined;
}

// Fb_Server_Exception from a Firebird status, not thrown
void fbu_server_exception_from_status(zval *ex, IStatus *status, const char *file, size_t line)
{
    unsigned state = status->getState();
    zval items, warnings;
    FB_SQLSTATE_STRING sqlstate = {0};
    std::string error_msg;
    zend_long code = 0;

    fb_sqlstate(sqlstate, status->getErrors());

    if (state & IStatus::STATE_ERRORS) {
        error_msg = fbu_status_items(status->getErrors(), &items, &code);
    } else {
        array_init(&items);
    }

    if (state & IStatus::STATE_WARNINGS) {
        fbu_status_items(status->getWarnings(), &warnings, nullptr);
    } else {
        array_init(&warnings);
    }

    fbu_init_exception(ex, FireBird_Fb_Server_Exception_ce, file, line, error_msg.c_str(), error_msg.length(), code);
    zend_update_property_stringl(FireBird_Fb_Server_Exception_ce, Z_OBJ_P(ex), "sqlstate", sizeof("sqlstate") - 1,
        sqlstate, strnlen(sqlstate, sizeof(sqlstate)));
    zend_update_property(FireBird_Fb_Server_Exception_ce, Z_OBJ_P(ex), "status", sizeof("status") - 1, &items);
    zend_update_property(FireBird_Fb_Server_Exception_ce, Z_OBJ_P(ex), "warnings", sizeof("warnings") - 1, &warnings);
    zval_ptr_dtor(&items);
    zval_ptr_dtor(&warnings);
}

void fbu_handle_exception(const char *file, size_t line)
{
    auto eptr = std::current_exception();
    if (!eptr) return;

    zend_class_entry *ce = FireBird_Fb_Exception_ce;
    std::string error_msg;
    zend_long code = 0;
    zval ex;

    try {
        std::rethrow_exception(eptr);
    } catch (const FbException& e) {
        fbu_server_exception_from_status(&ex, e.getStatus(), file, line);
        zend_throw_exception_object(&ex);
        return;
    } catch (const Php_Exception_Pending&) {
        return;
    } catch (const Php_Firebird_Exception& error) {
        ce = error.ce;
        code = error.fb_code;
        error_msg = error.what();
    } catch (const std::bad_alloc&) {
        error_msg = "Out of memory";
    } catch (const std::exception& e) {
        error_msg = e.what();
    } catch (...) {
        error_msg = "Unhandled exception";
    }

    fbu_init_exception(&ex, ce, file, line, error_msg.c_str(), error_msg.length(), code);
    zend_throw_exception_object(&ex);
}

// +-----------+------------------------+---------------------+
// | Precision | Data type              | Dialect 3           |
// +-----------+------------------------+---------------------+
// | 1 - 4     | NUMERIC                | SMALLINT            |
// | 1 - 4     | DECIMAL                | INTEGER             |
// | 5 - 9     | NUMERIC or DECIMAL     | INTEGER             |
// | 10 - 18   | NUMERIC or DECIMAL     | BIGINT              |
// | 19 - 38   | NUMERIC or DECIMAL     | INT128              |
// +-----------+------------------------+---------------------+
const char* fbu_get_sql_type_name(firebird_var *var, char *buf, size_t buf_size)
{
    unsigned short precision = 0;

    if (var->scale < 0) {
        switch (var->type) {
            case SQL_SHORT  : precision = 4; break;
            case SQL_LONG   : precision = 9; break;
            case SQL_INT64  : precision = 18; break;
            case SQL_INT128 : precision = 38; break;
            case SQL_DOUBLE : precision = 15; break; // dialect 1 NUMERIC
            default: break;
        }

        if (precision) {
            slprintf(buf, buf_size, "NUMERIC(%d,%d)", precision, -var->scale);
            return buf;
        }
    }

    switch (var->type)
    {
        case SQL_TEXT:            return "CHAR";
        case SQL_VARYING:         return "VARCHAR";
        case SQL_SHORT:           return "SMALLINT";
        case SQL_LONG:            return "INTEGER";
        case SQL_INT64:           return "BIGINT";
        case SQL_FLOAT:           return "FLOAT";
        case SQL_DOUBLE:          return "DOUBLE PRECISION";
        case SQL_DEC16:           return "DECFLOAT(16)";
        case SQL_DEC34:           return "DECFLOAT(34)";
        case SQL_INT128:          return "INT128";
        case SQL_D_FLOAT:         return "D_FLOAT";
        case SQL_TIMESTAMP:       return "TIMESTAMP";
        case SQL_TIMESTAMP_TZ:    return "TIMESTAMP WITH TIME ZONE";
        case SQL_TIMESTAMP_TZ_EX: return "EXTENDED TIMESTAMP WITH TIME ZONE";
        case SQL_TYPE_DATE:       return "DATE";
        case SQL_TYPE_TIME:       return "TIME";
        case SQL_TIME_TZ:         return "TIME WITH TIME ZONE";
        case SQL_TIME_TZ_EX:      return "EXTENDED TIME WITH TIME ZONE";
        case SQL_BLOB:            return "BLOB";
        case SQL_ARRAY:           return "ARRAY";
        case SQL_QUAD:            return "QUAD";
        case SQL_BOOLEAN:         return "BOOLEAN";
        case SQL_NULL:            return "NULL";
        default:                  return "UNKNOWN";
    }
}

bool fbu_is_enum_case(zend_object *e, const char *name)
{
    return zend_string_equals_cstr(Z_STR_P(zend_enum_fetch_case_name(e)), name, strlen(name));
}

// Reads a property that must hold a non-empty string, e.g. Connect_Args::$database.
// Throws when it is unset or empty, instead of handing a NULL zval's garbage pointer
// to Firebird.
const char *fbu_read_required_string_prop(zend_class_entry *ce, zval *obj, const char *name)
{
    zval rv;
    zval *val = zend_read_property(ce, Z_OBJ_P(obj), name, strlen(name), 1, &rv);

    if (!val || Z_TYPE_P(val) != IS_STRING || !Z_STRLEN_P(val)) {
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
            std::string(ZSTR_VAL(ce->name)) + "::$" + name + " must be set");
    }

    return Z_STRVAL_P(val);
}

// The Database behind a handle, or nullptr when the handle is not (or no longer) valid
FBP::Database *fbu_get_database(size_t dbh)
{
    return fbu_is_valid_dbh(dbh) ? FBG(db_list).get(dbh).get() : nullptr;
}

FBP::Database &fbu_db(size_t dbh)
{
    auto db = fbu_get_database(dbh);
    if (!db) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_db_handle);
    }
    return *db;
}

void fbu_xpb_insert_object(IXpbBuilder* xpb, zval *obj, zend_class_entry *ce,
    const firebird_xpb_zmap *xpb_zmap)
{
    FBP::ScopedStatus st;

    for (int i = 0; i < xpb_zmap->count; i++) {
        const char *name = xpb_zmap->names[i];
        auto prop_info = static_cast<zend_property_info *>(
            zend_hash_str_find_ptr(&ce->properties_info, name, strlen(name)));

        if (!prop_info || (prop_info->flags & ZEND_ACC_STATIC)) {
            throw Php_Firebird_Exception(FireBird_Fb_Exception_ce,
                std::string("BUG: property ") + ZSTR_VAL(ce->name) + "::$" + name +
                " does not exist. Verify xpb_zmap");
        }

        // Typed properties without a default stay UNDEF until assigned: skip them
        zval *val = OBJ_PROP(Z_OBJ_P(obj), prop_info->offset);
        ZVAL_DEREF(val);
        if (Z_ISUNDEF_P(val)) {
            FBDEBUG("property: %s is uninitialized", name);
            continue;
        }

        switch (Z_TYPE_P(val)) {
            case IS_STRING:
                FBDEBUG("property: %s is string: `%s`", name, Z_STRVAL_P(val));
                xpb->insertString(&st, xpb_zmap->tags[i], Z_STRVAL_P(val));
                break;
            case IS_LONG:
                FBDEBUG("property: %s is long: `" ZEND_LONG_FMT "`", name, Z_LVAL_P(val));
                if (Z_LVAL_P(val) < INT32_MIN || Z_LVAL_P(val) > INT32_MAX) {
                    throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                        std::string(ZSTR_VAL(ce->name)) + "::$" + name + " is out of range");
                }
                xpb->insertInt(&st, xpb_zmap->tags[i], (int)Z_LVAL_P(val));
                break;
            case IS_TRUE:
                FBDEBUG("property: %s is true", name);
                xpb->insertInt(&st, xpb_zmap->tags[i], 1);
                break;
            case IS_FALSE:
                FBDEBUG("property: %s is false", name);
                xpb->insertInt(&st, xpb_zmap->tags[i], 0);
                break;
            case IS_NULL:
                FBDEBUG("property: %s is null", name);
                break;
            default:
                throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                    std::string("Unsupported type ") + zend_get_type_by_const(Z_TYPE_P(val)) +
                    " for property " + ZSTR_VAL(ce->name) + "::$" + name);
        }
    }
}

extern "C" {

// Returns the client version. 0 bytes are minor version, 1 bytes are major version.
unsigned fbu_get_client_version(void)
{
    IUtil* util = fb_get_master_interface()->getUtilInterface();
    return util->getClientVersion();
}

using namespace FBP;

int fbu_is_valid_dbh(size_t dbh)
{
    return FBG(db_list).is_valid(dbh);
}

int fbu_is_valid_svh(size_t svh)
{
    return FBG(sv_list).is_valid(svh);
}

int fbu_is_valid_trh(size_t dbh, size_t trh)
{
    auto db = fbu_get_database(dbh);
    return db && db->has_transaction(trh);
}

int fbu_is_valid_blh(size_t dbh, size_t blh)
{
    auto db = fbu_get_database(dbh);
    return db && db->has_blob(blh);
}

int fbu_is_valid_bah(size_t dbh, size_t bah)
{
    auto db = fbu_get_database(dbh);
    return db && db->has_batch(bah);
}

int fbu_is_valid_evh(size_t dbh, size_t evh)
{
    auto db = fbu_get_database(dbh);
    return db && db->has_event(evh);
}

int fbu_is_valid_sth(size_t dbh, size_t sth)
{
    auto db = fbu_get_database(dbh);
    return db && db->has_statement(sth);
}

} // extern "C"
