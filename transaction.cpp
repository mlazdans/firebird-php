#include "firebird_php.hpp"
#include "firebird_utils.h"

extern "C" {

#include <ibase.h>

#include "php.h"
#include "zend_exceptions.h"
#include "zend_attributes.h"

fbp_object_accessor(firebird_trans);
fbp_object_accessor(firebird_tbuilder);
static zend_object_handlers FireBird_Transaction_object_handlers;

// Statementable declares the readonly $database: the only scope allowed to initialize it
static int transaction_init(zval *self, zval *database)
{
    PROP_SET(FireBird_Statementable_ce, self, "database", database);

    firebird_trans *tr = get_firebird_trans_from_zval(self);
    firebird_db *db = get_firebird_db_from_zval(database);

    size_t trh;

    if (fbu_transaction_init(db->dbh, &trh)) {
        return FAILURE;
    }

    tr->trh = trh;
    tr->dbh = db->dbh;

    return SUCCESS;
}

int FireBird_Transaction___construct(zval *self, zval *database)
{
    return transaction_init(self, database);
}

PHP_METHOD(FireBird_Transaction, __construct)
{
    zval *database;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(database, FireBird_Database_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Transaction___construct(ZEND_THIS, database)) {
        RETURN_THROWS();
    }
}

int FireBird_Transaction_start(zval *self, zval *builder)
{
    firebird_trans *tr = get_firebird_trans_from_zval(self);
    firebird_tbuilder *tb = get_firebird_tbuilder_from_zval(builder);

    FBDEBUG("FireBird_Transaction_start(tr=%p, tr->trh=%lu, tb=%p)", tr, tr->trh, tb);

    return fbu_transaction_start(tr->dbh, tr->trh, tb);
}

PHP_METHOD(FireBird_Transaction, start)
{
    zval *builder = NULL;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJECT_OF_CLASS(builder, FireBird_Transaction_Builder_ce)
    ZEND_PARSE_PARAMETERS_END();

    FBDEBUG("%s(builder=%p)", __func__, builder);

    if (FireBird_Transaction_start(ZEND_THIS, builder)) {
        RETURN_THROWS();
    }
}

static void FireBird_Transaction_finalize(INTERNAL_FUNCTION_PARAMETERS, int mode)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_trans *tr = get_firebird_trans_from_zval(ZEND_THIS);

    FBDEBUG("%s(tr=%p, mode=%d)", __func__, tr, mode);

    if (fbu_transaction_finalize(tr->dbh, tr->trh, mode)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Transaction, commit) {
    FireBird_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT);
}

PHP_METHOD(FireBird_Transaction, commit_ret) {
    FireBird_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Transaction, rollback) {
    FireBird_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK);
}

PHP_METHOD(FireBird_Transaction, rollback_ret) {
    FireBird_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Statementable, prepare)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Statementable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Statement_ce);

    if (
        FireBird_Statement___construct(return_value, database) ||
        FireBird_Statement_prepare(return_value, ZEND_THIS, sql)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, query)
{
    zval *bind_args;
    uint32_t num_bind_args;
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, -1)
        Z_PARAM_STR(sql)
        Z_PARAM_OPTIONAL
        Z_PARAM_VARIADIC('+', bind_args, num_bind_args)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Statementable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Statement_ce);

    if (
        FireBird_Statement___construct(return_value, database) ||
        FireBird_Statement_prepare(return_value, ZEND_THIS, sql) ||
        FireBird_Statement_execute(return_value, ZEND_THIS, bind_args, num_bind_args)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, prepare_scrollable_cursor)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Statementable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Scrollable_Cursor_ce);

    if (FireBird_Scrollable_Cursor_prepare(return_value, database, ZEND_THIS, sql)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, open_scrollable_cursor)
{
    zval *bind_args;
    uint32_t num_bind_args;
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, -1)
        Z_PARAM_STR(sql)
        Z_PARAM_OPTIONAL
        Z_PARAM_VARIADIC('+', bind_args, num_bind_args)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Statementable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Scrollable_Cursor_ce);

    if (
        FireBird_Scrollable_Cursor_prepare(return_value, database, ZEND_THIS, sql) ||
        FireBird_Statement_execute(return_value, ZEND_THIS, bind_args, num_bind_args)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, execute)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    firebird_trans *tr = get_firebird_trans_from_zval(ZEND_THIS);

    if (fbu_transaction_execute(tr->dbh, tr->trh, ZSTR_LEN(sql), ZSTR_VAL(sql))) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, open_blob)
{
    zval *Blob_Id;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(Blob_Id, FireBird_Blob_Id_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Blob_ce);
    if (FireBird_Blob___construct(return_value, ZEND_THIS) || FireBird_Blob_open(return_value, Blob_Id)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Statementable, create_blob)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Blob_ce);
    if (FireBird_Blob___construct(return_value, ZEND_THIS) || FireBird_Blob_create(return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Transaction, prepare_2pc)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_trans *tr = get_firebird_trans_from_zval(ZEND_THIS);

    if (fbu_transaction_prepare(tr->dbh, tr->trh)) {
        RETURN_THROWS();
    }
}

static zend_object *FireBird_Transaction_create_object(zend_class_entry *ce)
{
    firebird_trans *tr = (firebird_trans *)zend_object_alloc(sizeof(firebird_trans), ce);

    FBDEBUG("+%s(tr=%p, tr->trh=%lu)", __func__, tr, tr->trh);

    zend_object_std_init(&tr->std, ce);
    object_properties_init(&tr->std, ce);

    return &tr->std;
}

static void FireBird_Transaction_free_obj(zend_object *obj)
{
    firebird_trans *tr = get_firebird_trans_from_obj(obj);

    FBDEBUG("~%s(tr=%p, tr->trh=%zu)", __func__, tr, tr->trh);

    if (fbu_is_valid_trh(tr->dbh, tr->trh)) {
        fbu_transaction_free(tr->dbh, tr->trh);
        tr->trh = 0;
    }

    zend_object_std_dtor(&tr->std);
}

static zval* FireBird_Transaction_read_property(zend_object *obj, zend_string *name, int type,
    void **cache_slot, zval *rv)
{
    if (zend_string_equals_literal(name, "id")) {
        // Looked up on every read: the C++ object is gone once its database is
        // disconnected, and get_info() then throws instead of reading freed memory
        firebird_trans *tr = get_firebird_trans_from_obj(obj);
        const firebird_trans_info *info;
        if (fbu_transaction_get_info(tr->dbh, tr->trh, &info)) {
            return &EG(uninitialized_zval);
        }
        ZVAL_LONG(rv, info->id);
        return rv;
    }

    return zend_std_read_property(obj, name, type, cache_slot, rv);
}

void register_FireBird_Transaction_object_handlers()
{
    FireBird_Transaction_ce->default_object_handlers = &FireBird_Transaction_object_handlers;
    FireBird_Transaction_ce->create_object = FireBird_Transaction_create_object;

    memcpy(&FireBird_Transaction_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Transaction_object_handlers.offset = offsetof(firebird_trans, std);
    FireBird_Transaction_object_handlers.free_obj = FireBird_Transaction_free_obj;
    FireBird_Transaction_object_handlers.read_property = FireBird_Transaction_read_property;
}

// Dtc and Distributed_Transaction

typedef struct firebird_dtc {
    FBP::Dtc *dtc;
    // Distributed_Transaction objects: kept alive (with their databases) while the Dtc lives
    zval transactions;

    zend_object std;
} firebird_dtc;

fbp_object_accessor(firebird_dtc);
static zend_object_handlers FireBird_Dtc_object_handlers;
static zend_object_handlers FireBird_Distributed_Transaction_object_handlers;

PHP_METHOD(FireBird_Dtc, new_transaction)
{
    zval *database, *builder = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_OBJECT_OF_CLASS(database, FireBird_Database_ce)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJECT_OF_CLASS_OR_NULL(builder, FireBird_Transaction_Builder_ce)
    ZEND_PARSE_PARAMETERS_END();

    firebird_dtc *d = get_firebird_dtc_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Distributed_Transaction_ce);
    if (transaction_init(return_value, database)) {
        RETURN_THROWS();
    }

    firebird_trans *tr = get_firebird_trans_from_zval(return_value);
    if (fbu_dtc_add(d->dtc, tr->dbh, tr->trh, builder ? get_firebird_tbuilder_from_zval(builder) : NULL)) {
        RETURN_THROWS();
    }

    Z_ADDREF_P(return_value);
    add_next_index_zval(&d->transactions, return_value);
}

PHP_METHOD(FireBird_Dtc, start)
{
    ZEND_PARSE_PARAMETERS_NONE();

    if (fbu_dtc_start(get_firebird_dtc_from_zval(ZEND_THIS)->dtc)) {
        RETURN_THROWS();
    }
}

static void FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAMETERS, int mode)
{
    ZEND_PARSE_PARAMETERS_NONE();

    if (fbu_dtc_finalize(get_firebird_dtc_from_zval(ZEND_THIS)->dtc, mode)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Dtc, commit) {
    FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT);
}

PHP_METHOD(FireBird_Dtc, commit_ret) {
    FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Dtc, rollback) {
    FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK);
}

PHP_METHOD(FireBird_Dtc, rollback_ret) {
    FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Dtc, prepare_2pc)
{
    ZEND_PARSE_PARAMETERS_NONE();

    if (fbu_dtc_prepare(get_firebird_dtc_from_zval(ZEND_THIS)->dtc)) {
        RETURN_THROWS();
    }
}

static zend_object *FireBird_Dtc_create_object(zend_class_entry *ce)
{
    firebird_dtc *d = (firebird_dtc *)zend_object_alloc(sizeof(firebird_dtc), ce);

    zend_object_std_init(&d->std, ce);
    object_properties_init(&d->std, ce);

    // new of an empty class: only bad_alloc, which PHP treats as fatal anyway
    if (fbu_dtc_init(&d->dtc)) {
        d->dtc = nullptr;
    }
    array_init(&d->transactions);

    return &d->std;
}

static void FireBird_Dtc_free_obj(zend_object *obj)
{
    firebird_dtc *d = get_firebird_dtc_from_obj(obj);

    FBDEBUG("~%s(d=%p)", __func__, d);

    // Before the transactions: rollback (or limbo hand-off) needs them
    if (d->dtc) {
        fbu_dtc_free(d->dtc);
        d->dtc = nullptr;
    }
    zval_ptr_dtor(&d->transactions);

    zend_object_std_dtor(&d->std);
}

void register_FireBird_Dtc_object_handlers()
{
    FireBird_Dtc_ce->default_object_handlers = &FireBird_Dtc_object_handlers;
    FireBird_Dtc_ce->create_object = FireBird_Dtc_create_object;

    memcpy(&FireBird_Dtc_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Dtc_object_handlers.offset = offsetof(firebird_dtc, std);
    FireBird_Dtc_object_handlers.free_obj = FireBird_Dtc_free_obj;
    FireBird_Dtc_object_handlers.clone_obj = NULL;
}

PHP_METHOD(FireBird_Distributed_Transaction, __construct)
{
    ZEND_PARSE_PARAMETERS_NONE();
}

void register_FireBird_Distributed_Transaction_object_handlers()
{
    FireBird_Distributed_Transaction_ce->default_object_handlers = &FireBird_Distributed_Transaction_object_handlers;
    FireBird_Distributed_Transaction_ce->create_object = FireBird_Transaction_create_object;

    memcpy(&FireBird_Distributed_Transaction_object_handlers, &FireBird_Transaction_object_handlers,
        sizeof(zend_object_handlers));
    FireBird_Distributed_Transaction_object_handlers.clone_obj = NULL;
}


}