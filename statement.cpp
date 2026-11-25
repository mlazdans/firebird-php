#include "firebird_php.hpp"
#include "fbp/statement.hpp"
#include "fbp/batch.hpp"
#include "firebird_utils.h"

extern "C" {

#include <ibase.h>

#include "php.h"
#include "zend_exceptions.h"
#include "zend_attributes.h"
#include "ext/spl/spl_exceptions.h"

fbp_object_accessor(firebird_stmt);
static zend_object_handlers FireBird_Statement_object_handlers;

int FireBird_Statement___construct(zval *self, zval *database)
{
    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);
    firebird_db *db = get_firebird_db_from_zval(database);

    size_t sth;

    if (fbu_statement_init(db->dbh, &sth)) {
        return FAILURE;
    }

    stmt->sth = sth;
    stmt->dbh = db->dbh;

    PROP_SET(Z_OBJCE_P(self), self, "database", database);

    return SUCCESS;
}

// Handles index the statement's own database, so a transaction of another one
// would resolve to an unrelated (or no) transaction
static firebird_trans *get_stmt_trans(firebird_stmt *stmt, zval *transaction)
{
    firebird_trans *tr = get_firebird_trans_from_zval(transaction);

    if (tr->dbh != stmt->dbh) {
        FBU_THROW(FireBird_Fb_Logic_Exception_ce, "Transaction belongs to a different database than the statement");
        return NULL;
    }

    return tr;
}

PHP_METHOD(FireBird_Statement, __construct)
{
}

static void _FireBird_Statement_fetch(INTERNAL_FUNCTION_PARAMETERS, fbp_row_shape shape)
{
    ZEND_PARSE_PARAMETERS_NONE();

    FireBird_Statement_fetch(ZEND_THIS, shape, return_value);
}

// Shared by Statement and Scrollable_Cursor
static void _FireBird_Statement_set_fetch_flags(INTERNAL_FUNCTION_PARAMETERS)
{
    zend_long flags;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(flags)
    ZEND_PARSE_PARAMETERS_END();

    if (flags & ~(zend_long)FBP_FETCH_PUBLIC) {
        const char *space;
        const char *class_name = get_active_class_name(&space);
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "%s%s%s(): Argument #1 ($flags) contains unknown flags",
            class_name, space, get_active_function_name());
        RETURN_THROWS();
    }

    get_firebird_stmt_from_zval(ZEND_THIS)->fetch_flags = (int)flags;

    RETURN_COPY(ZEND_THIS);
}

PHP_METHOD(FireBird_Statement, set_fetch_flags)
{
    _FireBird_Statement_set_fetch_flags(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

PHP_METHOD(FireBird_Statement, fetch_row)
{
    _FireBird_Statement_fetch(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_ROW_INDEXED);
}

PHP_METHOD(FireBird_Statement, fetch_array)
{
    _FireBird_Statement_fetch(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_ROW_HASHED);
}

PHP_METHOD(FireBird_Statement, fetch_object)
{
    _FireBird_Statement_fetch(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_ROW_HASHED);

    if (Z_TYPE_P(return_value) == IS_ARRAY) {
        convert_to_object(return_value);
    }
}

PHP_METHOD(FireBird_Statement, close_cursor)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    if (fbu_statement_close_cursor(stmt->dbh, stmt->sth)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, free)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    if (fbu_statement_free(stmt->dbh, stmt->sth)) {
        RETURN_THROWS();
    }

    stmt->sth = 0;
}

int FireBird_Statement_execute(zval *self, zval *transaction, zval *bind_args, uint32_t num_bind_args)
{
    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);
    firebird_trans *tr = get_stmt_trans(stmt, transaction);

    if (!tr) {
        return FAILURE;
    }

    if (fbu_statement_bind(stmt->dbh, stmt->sth, tr->trh, bind_args, num_bind_args)) {
        return FAILURE;
    }

    if (fbu_statement_execute(stmt->dbh, stmt->sth, tr->trh)) {
        return FAILURE;
    }

    // Rows fetched from now on belong to this transaction: keep it alive
    zend_object *old = stmt->executed_tra;
    stmt->executed_tra = Z_OBJ_P(transaction);
    GC_ADDREF(stmt->executed_tra);
    if (old) {
        OBJ_RELEASE(old);
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Statement, execute)
{
    zval *transaction;
    zval *bind_args;
    uint32_t num_bind_args;

    ZEND_PARSE_PARAMETERS_START(1, -1)
        Z_PARAM_OBJECT_OF_CLASS(transaction, FireBird_Statementable_ce)
        Z_PARAM_OPTIONAL
        Z_PARAM_VARIADIC('+', bind_args, num_bind_args)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Statement_execute(ZEND_THIS, transaction, bind_args, num_bind_args)) {
        RETURN_THROWS();
    }
}

int FireBird_Statement_prepare(zval *self, zval *transaction, zend_string *sql)
{
    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);
    firebird_trans *tr = get_stmt_trans(stmt, transaction);

    if (!tr) {
        return FAILURE;
    }

    if (fbu_statement_prepare(stmt->dbh, stmt->sth, tr->trh, ZSTR_LEN(sql), ZSTR_VAL(sql))) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Statement, get_statistics)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Statement_Statistics_ce);
    if (fbu_statement_get_statistics(stmt->dbh, stmt->sth, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, get_plan)
{
    bool detailed = true;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_BOOL(detailed)
    ZEND_PARSE_PARAMETERS_END();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    if (fbu_statement_get_plan(stmt->dbh, stmt->sth, detailed, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, create_batch)
{
    zval *args = NULL;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJECT_OF_CLASS_OR_NULL(args, FireBird_Batch_Args_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Batch_ce);
    if (FireBird_Batch_create(return_value, ZEND_THIS, args)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, set_timeout)
{
    zend_long ms;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(ms)
    ZEND_PARSE_PARAMETERS_END();

    if (ms < 0 || ms > UINT_MAX) {
        const char *space;
        const char *class_name = get_active_class_name(&space);
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "%s%s%s(): Argument #1 ($ms) must be between 0 and %u",
            class_name, space, get_active_function_name(), UINT_MAX);
        RETURN_THROWS();
    }

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    if (fbu_statement_set_timeout(stmt->dbh, stmt->sth, (unsigned)ms)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, get_timeout)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);
    unsigned ms;

    if (fbu_statement_get_timeout(stmt->dbh, stmt->sth, &ms)) {
        RETURN_THROWS();
    }

    RETURN_LONG(ms);
}

PHP_METHOD(FireBird_Statement, get_var_info_in)
{
    zend_long index;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(index)
    ZEND_PARSE_PARAMETERS_END();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Var_Info_ce);
    if (fbu_statement_get_var_info(stmt->dbh, stmt->sth, 1, index, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, get_var_info_out)
{
    zend_long index;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(index)
    ZEND_PARSE_PARAMETERS_END();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Var_Info_ce);
    if (fbu_statement_get_var_info(stmt->dbh, stmt->sth, 0, index, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statement, set_name)
{
    TODO("PHP_METHOD(FireBird_Statement, set_name)");
#if 0
    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);
    char *name;
    size_t name_len;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(name, name_len)
    ZEND_PARSE_PARAMETERS_END();

    if (isc_dsql_set_cursor_name(FBG(status), &stmt->stmt_handle, name, 0)) {
        update_err_props(FBG(status), FireBird_Statement_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    stmt->name = name;

    zend_update_property_string(FireBird_Statement_ce, Z_OBJ_P(ZEND_THIS), "name", sizeof("name") - 1, name);

    RETURN_TRUE;
#endif
}

static zend_object *FireBird_Statement_create_object(zend_class_entry *ce)
{
    firebird_stmt *s = (firebird_stmt *)zend_object_alloc(sizeof(firebird_stmt), ce);

    FBDEBUG("+%s(stmt=%p)", __func__, s);

    zend_object_std_init(&s->std, ce);
    object_properties_init(&s->std, ce);

    return &s->std;
}

static void FireBird_Statement_free_obj(zend_object *obj)
{
    firebird_stmt *stmt = get_firebird_stmt_from_obj(obj);

    FBDEBUG("~%s(sth=%zu)", __func__, stmt->sth);

    if (fbu_is_valid_sth(stmt->dbh, stmt->sth)) {
        fbu_statement_free(stmt->dbh, stmt->sth);
    }

    // After the statement: its cursor is closed while the transaction still exists
    if (stmt->executed_tra) {
        OBJ_RELEASE(stmt->executed_tra);
        stmt->executed_tra = NULL;
    }

    zend_object_std_dtor(&stmt->std);
}

static HashTable *FireBird_Statement_get_gc(zend_object *obj, zval **table, int *n)
{
    firebird_stmt *stmt = get_firebird_stmt_from_obj(obj);

    if (!stmt->executed_tra) {
        return zend_std_get_gc(obj, table, n);
    }

    zend_get_gc_buffer *buf = zend_get_gc_buffer_create();
    zend_get_gc_buffer_add_obj(buf, stmt->executed_tra);
    zend_get_gc_buffer_use(buf, table, n);

    return zend_std_get_properties(obj);
}

static zval* FireBird_Statement_read_property(zend_object *obj, zend_string *name, int type,
    void **cache_slot, zval *rv)
{
    bool is_virtual =
        zend_string_equals_literal(name, "name") ||
        zend_string_equals_literal(name, "in_vars_count") ||
        zend_string_equals_literal(name, "out_vars_count");

    if (!is_virtual) {
        return zend_std_read_property(obj, name, type, cache_slot, rv);
    }

    // Looked up on every read: the C++ object is gone once the statement is freed or
    // its database disconnected, and get_info() then throws instead of reading freed memory
    firebird_stmt *stmt = get_firebird_stmt_from_obj(obj);
    const firebird_stmt_info *info;

    if (fbu_statement_get_info(stmt->dbh, stmt->sth, &info)) {
        return &EG(uninitialized_zval);
    }

    if (zend_string_equals_literal(name, "name")) {
        ZVAL_STRING(rv, info->name ? info->name : "");
    } else if (zend_string_equals_literal(name, "in_vars_count")) {
        ZVAL_LONG(rv, info->in_vars_count);
    } else {
        ZVAL_LONG(rv, info->out_vars_count);
    }

    return rv;
}

void register_FireBird_Statement_object_handlers()
{
    FireBird_Statement_ce->default_object_handlers = &FireBird_Statement_object_handlers;
    FireBird_Statement_ce->create_object = FireBird_Statement_create_object;

    memcpy(&FireBird_Statement_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Statement_object_handlers.offset = offsetof(firebird_stmt, std);
    FireBird_Statement_object_handlers.free_obj = FireBird_Statement_free_obj;
    FireBird_Statement_object_handlers.read_property = FireBird_Statement_read_property;
    FireBird_Statement_object_handlers.get_gc = FireBird_Statement_get_gc;
}

// Scrollable_Cursor: same firebird_stmt object and FBP::Statement underneath

static zend_object_handlers FireBird_Scrollable_Cursor_object_handlers;

int FireBird_Scrollable_Cursor_prepare(zval *self, zval *database, zval *transaction, zend_string *sql)
{
    if (
        FireBird_Statement___construct(self, database) ||
        FireBird_Statement_prepare(self, transaction, sql)
    ) {
        return FAILURE;
    }

    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);

    if (fbu_statement_set_scrollable(stmt->dbh, stmt->sth)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Scrollable_Cursor, __construct)
{
}

PHP_METHOD(FireBird_Scrollable_Cursor, execute)
{
    zval *transaction;
    zval *bind_args;
    uint32_t num_bind_args;

    ZEND_PARSE_PARAMETERS_START(1, -1)
        Z_PARAM_OBJECT_OF_CLASS(transaction, FireBird_Statementable_ce)
        Z_PARAM_OPTIONAL
        Z_PARAM_VARIADIC('+', bind_args, num_bind_args)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Statement_execute(ZEND_THIS, transaction, bind_args, num_bind_args)) {
        RETURN_THROWS();
    }
}

static void _FireBird_Scrollable_Cursor_fetch(zval *self, fbp_scroll_direction direction, zend_long position, zval *return_value)
{
    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);
    HashTable *ht = NULL;
    int istatus;

    if (position < INT_MIN || position > INT_MAX) {
        const char *space;
        const char *class_name = get_active_class_name(&space);
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "%s%s%s(): Argument #1 ($position) must be between %d and %d",
            class_name, space, get_active_function_name(), INT_MIN, INT_MAX);
        RETURN_THROWS();
    }

    if (fbu_statement_fetch_scroll(stmt->dbh, stmt->sth, direction, (int)position, &istatus)) {
        RETURN_THROWS();
    }

    if (istatus != IStatus::RESULT_OK) {
        RETURN_NULL();
    }

    if (fbu_statement_output_buffer_to_array(stmt->dbh, stmt->sth, FBP_ROW_HASHED, stmt->fetch_flags, &ht)) {
        RETURN_THROWS();
    }

    RETVAL_ARR(ht);
    convert_to_object(return_value);
}

static void _FireBird_Scrollable_Cursor_fetch_dir(INTERNAL_FUNCTION_PARAMETERS, fbp_scroll_direction direction)
{
    ZEND_PARSE_PARAMETERS_NONE();

    _FireBird_Scrollable_Cursor_fetch(ZEND_THIS, direction, 0, return_value);
}

static void _FireBird_Scrollable_Cursor_fetch_pos(INTERNAL_FUNCTION_PARAMETERS, fbp_scroll_direction direction)
{
    zend_long position;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(position)
    ZEND_PARSE_PARAMETERS_END();

    _FireBird_Scrollable_Cursor_fetch(ZEND_THIS, direction, position, return_value);
}

PHP_METHOD(FireBird_Scrollable_Cursor, set_fetch_flags)
{
    _FireBird_Statement_set_fetch_flags(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_next)
{
    _FireBird_Scrollable_Cursor_fetch_dir(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_NEXT);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_prior)
{
    _FireBird_Scrollable_Cursor_fetch_dir(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_PRIOR);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_first)
{
    _FireBird_Scrollable_Cursor_fetch_dir(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_FIRST);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_last)
{
    _FireBird_Scrollable_Cursor_fetch_dir(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_LAST);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_absolute)
{
    _FireBird_Scrollable_Cursor_fetch_pos(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_ABSOLUTE);
}

PHP_METHOD(FireBird_Scrollable_Cursor, fetch_relative)
{
    _FireBird_Scrollable_Cursor_fetch_pos(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_SCROLL_RELATIVE);
}

PHP_METHOD(FireBird_Scrollable_Cursor, is_bof)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);
    bool result;

    if (fbu_statement_is_bof(stmt->dbh, stmt->sth, &result)) {
        RETURN_THROWS();
    }

    RETURN_BOOL(result);
}

PHP_METHOD(FireBird_Scrollable_Cursor, is_eof)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);
    bool result;

    if (fbu_statement_is_eof(stmt->dbh, stmt->sth, &result)) {
        RETURN_THROWS();
    }

    RETURN_BOOL(result);
}

PHP_METHOD(FireBird_Scrollable_Cursor, count)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);
    ISC_INT64 count;

    if (fbu_statement_record_count(stmt->dbh, stmt->sth, &count)) {
        RETURN_THROWS();
    }

    RETURN_LONG((zend_long)count);
}

PHP_METHOD(FireBird_Scrollable_Cursor, close)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_stmt *stmt = get_firebird_stmt_from_zval(ZEND_THIS);

    if (fbu_statement_close_cursor(stmt->dbh, stmt->sth)) {
        RETURN_THROWS();
    }
}

void register_FireBird_Scrollable_Cursor_object_handlers()
{
    FireBird_Scrollable_Cursor_ce->default_object_handlers = &FireBird_Scrollable_Cursor_object_handlers;
    FireBird_Scrollable_Cursor_ce->create_object = FireBird_Statement_create_object;

    memcpy(&FireBird_Scrollable_Cursor_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Scrollable_Cursor_object_handlers.offset = offsetof(firebird_stmt, std);
    FireBird_Scrollable_Cursor_object_handlers.free_obj = FireBird_Statement_free_obj;
    FireBird_Scrollable_Cursor_object_handlers.get_gc = FireBird_Statement_get_gc;
}

void FireBird_Statement_fetch(zval *self, fbp_row_shape shape, zval *return_value)
{
    HashTable *ht = NULL;
    firebird_stmt *stmt = get_firebird_stmt_from_zval(self);
    int istatus;

    FBDEBUG("%s(sth=%zu)", __func__,  stmt->sth);

    if (fbu_statement_fetch_next(stmt->dbh, stmt->sth, &istatus)) {
        RETURN_THROWS();
    }

    if (istatus != IStatus::RESULT_OK) {
        RETURN_NULL();
    }

    if (fbu_statement_output_buffer_to_array(stmt->dbh, stmt->sth, shape, stmt->fetch_flags, &ht)) {
        RETURN_THROWS();
    }

    RETURN_ARR(ht);
}

}
