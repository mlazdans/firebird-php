#include "firebird_php.hpp"
#include "fbp/database.hpp"
#include "firebird_utils.h"

extern "C" {

#include <ibase.h>

#include "php.h"
#include "zend_exceptions.h"
#include "zend_attributes.h"

fbp_object_accessor(firebird_trans);
fbp_object_accessor(firebird_tbuilder);
static zend_object_handlers FireBird_Database_Transaction_object_handlers;

// Throws when the transaction was freed or its database disconnected
static FBP::Transaction &get_tra(firebird_trans *tr)
{
    return *fbu_db(tr->dbh).get_transaction(tr->trh);
}

static FBP::Transaction &get_tra_z(zval *self)
{
    return get_tra(get_firebird_trans_from_zval(self));
}

// Queryable declares the readonly $database: the only scope allowed to initialize it
static int transaction_init(zval *self, zval *database)
{
    PROP_SET(FireBird_Queryable_ce, self, "database", database);

    firebird_trans *tr = get_firebird_trans_from_zval(self);
    firebird_db *db = get_firebird_db_from_zval(database);

    try {
        tr->trh = fbu_db(db->dbh).transaction_init();
    } FBU_CATCH(return FAILURE)

    tr->dbh = db->dbh;

    return SUCCESS;
}

int FireBird_Database_Transaction___construct(zval *self, zval *database)
{
    return transaction_init(self, database);
}

PHP_METHOD(FireBird_Database_Transaction, __construct)
{
    ZEND_PARSE_PARAMETERS_NONE();
}

PHP_METHOD(FireBird_Distributed_Transaction, __construct)
{
    ZEND_PARSE_PARAMETERS_NONE();
}

int FireBird_Database_Transaction_start(zval *self, zval *builder)
{
    firebird_trans *tr = get_firebird_trans_from_zval(self);
    firebird_tbuilder *tb = get_firebird_tbuilder_from_zval(builder);

    FBDEBUG("FireBird_Database_Transaction_start(tr=%p, tr->trh=%lu, tb=%p)", tr, tr->trh, tb);

    try {
        get_tra(tr).start(tb);
    } FBU_CATCH(return FAILURE)

    return SUCCESS;
}

PHP_METHOD(FireBird_Database_Transaction, start)
{
    zval *builder = NULL;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJECT_OF_CLASS(builder, FireBird_Transaction_Builder_ce)
    ZEND_PARSE_PARAMETERS_END();

    FBDEBUG("%s(builder=%p)", __func__, builder);

    if (FireBird_Database_Transaction_start(ZEND_THIS, builder)) {
        RETURN_THROWS();
    }
}

static void FireBird_Database_Transaction_finalize(INTERNAL_FUNCTION_PARAMETERS, int mode)
{
    ZEND_PARSE_PARAMETERS_NONE();

    FBDEBUG("%s(mode=%d)", __func__, mode);

    try {
        get_tra_z(ZEND_THIS).finalize(mode);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Database_Transaction, commit) {
    FireBird_Database_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT);
}

PHP_METHOD(FireBird_Database_Transaction, commit_ret) {
    FireBird_Database_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_COMMIT | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Database_Transaction, rollback) {
    FireBird_Database_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK);
}

PHP_METHOD(FireBird_Database_Transaction, rollback_ret) {
    FireBird_Database_Transaction_finalize(INTERNAL_FUNCTION_PARAM_PASSTHRU, FBP_TR_ROLLBACK | FBP_TR_RETAIN);
}

PHP_METHOD(FireBird_Queryable, prepare)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Queryable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Statement_ce);

    if (
        FireBird_Statement___construct(return_value, database) ||
        FireBird_Statement_prepare(return_value, ZEND_THIS, sql)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Queryable, query)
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
    zval *database = PROP_GET(FireBird_Queryable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Statement_ce);

    if (
        FireBird_Statement___construct(return_value, database) ||
        FireBird_Statement_prepare(return_value, ZEND_THIS, sql) ||
        FireBird_Statement_execute(return_value, ZEND_THIS, bind_args, num_bind_args)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Queryable, prepare_scrollable)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    zval rv;
    zval *database = PROP_GET(FireBird_Queryable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Scrollable_ce);

    if (FireBird_Scrollable_prepare(return_value, database, ZEND_THIS, sql)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Queryable, open_scrollable)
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
    zval *database = PROP_GET(FireBird_Queryable_ce, ZEND_THIS, "database");

    object_init_ex(return_value, FireBird_Scrollable_ce);

    if (
        FireBird_Scrollable_prepare(return_value, database, ZEND_THIS, sql) ||
        FireBird_Statement_execute(return_value, ZEND_THIS, bind_args, num_bind_args)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Queryable, execute)
{
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    try {
        get_tra_z(ZEND_THIS).execute(ZSTR_LEN(sql), ZSTR_VAL(sql));
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Queryable, open_blob)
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

PHP_METHOD(FireBird_Queryable, create_blob)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Blob_ce);
    if (FireBird_Blob___construct(return_value, ZEND_THIS) || FireBird_Blob_create(return_value)) {
        RETURN_THROWS();
    }
}

// Distributed_Transaction: for its part on this database
PHP_METHOD(FireBird_Queryable, get_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Transaction_Info_ce);
    try {
        get_tra_z(ZEND_THIS).get_info(return_value);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Database_Transaction, prepare_2pc)
{
    ZEND_PARSE_PARAMETERS_NONE();

    try {
        get_tra_z(ZEND_THIS).prepare();
    } FBU_CATCH(RETURN_THROWS())
}

static zend_object *FireBird_Database_Transaction_create_object(zend_class_entry *ce)
{
    firebird_trans *tr = (firebird_trans *)zend_object_alloc(sizeof(firebird_trans), ce);

    FBDEBUG("+%s(tr=%p, tr->trh=%lu)", __func__, tr, tr->trh);

    zend_object_std_init(&tr->std, ce);
    object_properties_init(&tr->std, ce);

    return &tr->std;
}

static void FireBird_Database_Transaction_free_obj(zend_object *obj)
{
    firebird_trans *tr = get_firebird_trans_from_obj(obj);

    FBDEBUG("~%s(tr=%p, tr->trh=%zu)", __func__, tr, tr->trh);

    if (fbu_is_valid_trh(tr->dbh, tr->trh)) {
        try {
            fbu_db(tr->dbh).transaction_free(tr->trh);
        } FBU_CATCH((void)0)
        tr->trh = 0;
    }

    zend_object_std_dtor(&tr->std);
}

void register_FireBird_Database_Transaction_object_handlers()
{
    FireBird_Database_Transaction_ce->default_object_handlers = &FireBird_Database_Transaction_object_handlers;
    FireBird_Database_Transaction_ce->create_object = FireBird_Database_Transaction_create_object;

    memcpy(&FireBird_Database_Transaction_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Database_Transaction_object_handlers.offset = offsetof(firebird_trans, std);
    FireBird_Database_Transaction_object_handlers.free_obj = FireBird_Database_Transaction_free_obj;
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
    try {
        d->dtc->add(tr->dbh, tr->trh, builder ? get_firebird_tbuilder_from_zval(builder) : NULL);
    } FBU_CATCH(RETURN_THROWS())

    Z_ADDREF_P(return_value);
    add_next_index_zval(&d->transactions, return_value);
}

PHP_METHOD(FireBird_Dtc, start)
{
    ZEND_PARSE_PARAMETERS_NONE();

    try {
        get_firebird_dtc_from_zval(ZEND_THIS)->dtc->start();
    } FBU_CATCH(RETURN_THROWS())
}

static void FireBird_Dtc_finalize(INTERNAL_FUNCTION_PARAMETERS, int mode)
{
    ZEND_PARSE_PARAMETERS_NONE();

    try {
        get_firebird_dtc_from_zval(ZEND_THIS)->dtc->finalize(mode);
    } FBU_CATCH(RETURN_THROWS())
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

    try {
        get_firebird_dtc_from_zval(ZEND_THIS)->dtc->prepare();
    } FBU_CATCH(RETURN_THROWS())
}

static zend_object *FireBird_Dtc_create_object(zend_class_entry *ce)
{
    firebird_dtc *d = (firebird_dtc *)zend_object_alloc(sizeof(firebird_dtc), ce);

    zend_object_std_init(&d->std, ce);
    object_properties_init(&d->std, ce);

    // new of an empty class: only bad_alloc, which PHP treats as fatal anyway
    try {
        d->dtc = new FBP::Dtc();
    } FBU_CATCH(d->dtc = nullptr)
    array_init(&d->transactions);

    return &d->std;
}

static void FireBird_Dtc_free_obj(zend_object *obj)
{
    firebird_dtc *d = get_firebird_dtc_from_obj(obj);

    FBDEBUG("~%s(d=%p)", __func__, d);

    // Before the transactions: rollback (or limbo hand-off) needs them.
    // The destructor reports its own errors as warnings.
    delete d->dtc;
    d->dtc = nullptr;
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

void register_FireBird_Distributed_Transaction_object_handlers()
{
    FireBird_Distributed_Transaction_ce->default_object_handlers = &FireBird_Distributed_Transaction_object_handlers;
    FireBird_Distributed_Transaction_ce->create_object = FireBird_Database_Transaction_create_object;

    memcpy(&FireBird_Distributed_Transaction_object_handlers, &FireBird_Database_Transaction_object_handlers,
        sizeof(zend_object_handlers));
    FireBird_Distributed_Transaction_object_handlers.clone_obj = NULL;
}


}