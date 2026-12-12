#include <vector>

#include "firebird_php.hpp"
#include "fbp/batch.hpp"
#include "fbp/database.hpp"
#include "fbp/statement.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_exceptions.h"

fbp_object_accessor(firebird_batch);
static zend_object_handlers FireBird_Batch_object_handlers;

// Throws when the batch was freed or its database disconnected
static FBP::Batch &get_batch(firebird_batch *batch)
{
    return *fbu_db(batch->dbh).get_batch(batch->bah);
}

static FBP::Batch &get_batch_z(zval *self)
{
    return get_batch(get_firebird_batch_from_zval(self));
}

int FireBird_Batch_create(zval *self, zval *statement, zval *args)
{
    firebird_batch *batch = get_firebird_batch_from_zval(self);
    firebird_stmt *stmt = get_firebird_stmt_from_zval(statement);
    try {
        batch->bah = fbu_db(stmt->dbh).batch_init(stmt->sth, args);
    } FBU_CATCH(return FAILURE)

    batch->dbh = stmt->dbh;

    // Keeps the statement object alive: the batch fails without its statement
    PROP_SET(FireBird_Batch_ce, self, "statement", statement);

    return SUCCESS;
}

PHP_METHOD(FireBird_Batch, __construct)
{
}

PHP_METHOD(FireBird_Batch, add)
{
    zval *bind_args;
    uint32_t num_bind_args;

    ZEND_PARSE_PARAMETERS_START(0, -1)
        Z_PARAM_VARIADIC('*', bind_args, num_bind_args)
    ZEND_PARSE_PARAMETERS_END();

    zval row;
    array_init_size(&row, num_bind_args);
    for (uint32_t i = 0; i < num_bind_args; i++) {
        Z_TRY_ADDREF(bind_args[i]);
        add_next_index_zval(&row, &bind_args[i]);
    }

    bool ok = true;
    try {
        get_batch_z(ZEND_THIS).add(&row, 1);
    } FBU_CATCH(ok = false)
    zval_ptr_dtor(&row);

    if (!ok) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Batch, add_array)
{
    HashTable *rows;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ARRAY_HT(rows)
    ZEND_PARSE_PARAMETERS_END();

    // The array outlives the call: plain copies, no references taken
    std::vector<zval> list;
    list.reserve(zend_hash_num_elements(rows));
    zval *row;
    ZEND_HASH_FOREACH_VAL(rows, row) {
        list.push_back(*row);
    } ZEND_HASH_FOREACH_END();

    try {
        get_batch_z(ZEND_THIS).add(list.data(), (unsigned)list.size());
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Batch, execute)
{
    zval *transaction;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(transaction, FireBird_Queryable_ce)
    ZEND_PARSE_PARAMETERS_END();

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);
    firebird_trans *tr = get_firebird_trans_from_zval(transaction);

    if (tr->dbh != batch->dbh) {
        FBU_THROW(FireBird_Fb_Logic_Exception_ce, "Transaction belongs to a different database than the batch");
        RETURN_THROWS();
    }

    object_init_ex(return_value, FireBird_Batch_Result_ce);
    try {
        get_batch(batch).execute(tr->trh, return_value);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Batch, cancel)
{
    ZEND_PARSE_PARAMETERS_NONE();

    try {
        get_batch_z(ZEND_THIS).cancel();
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Batch, free)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);

    try {
        fbu_db(batch->dbh).batch_free(batch->bah);
    } FBU_CATCH(RETURN_THROWS())

    batch->bah = 0;
}

static zval* FireBird_Batch_read_property(zend_object *obj, zend_string *name, int type,
    void **cache_slot, zval *rv)
{
    uint64_t v[4];
    const char *names[] = {"pending_bytes", "total_bytes", "blob_count", "blob_bytes"};
    int i = 0;

    while (i < 4 && !zend_string_equals_cstr(name, names[i], strlen(names[i]))) i++;

    if (i == 4) {
        return zend_std_read_property(obj, name, type, cache_slot, rv);
    }

    try {
        auto &ba = get_batch(get_firebird_batch_from_obj(obj));
        v[0] = ba.get_pending_bytes();
        v[1] = ba.get_total_bytes();
        v[2] = ba.get_blob_stats().count;
        v[3] = ba.get_blob_stats().bytes;
    } FBU_CATCH(return &EG(uninitialized_zval))

    ZVAL_LONG(rv, (zend_long)v[i]);

    return rv;
}

static zend_object *FireBird_Batch_create_object(zend_class_entry *ce)
{
    firebird_batch *b = (firebird_batch *)zend_object_alloc(sizeof(firebird_batch), ce);

    zend_object_std_init(&b->std, ce);
    object_properties_init(&b->std, ce);

    return &b->std;
}

static void FireBird_Batch_free_obj(zend_object *obj)
{
    firebird_batch *batch = get_firebird_batch_from_obj(obj);

    FBDEBUG("~%s(bah=%zu)", __func__, batch->bah);

    if (fbu_is_valid_bah(batch->dbh, batch->bah)) {
        try {
            fbu_db(batch->dbh).batch_free(batch->bah);
        } FBU_CATCH((void)0)
    }

    zend_object_std_dtor(&batch->std);
}

void register_FireBird_Batch_object_handlers()
{
    FireBird_Batch_ce->default_object_handlers = &FireBird_Batch_object_handlers;
    FireBird_Batch_ce->create_object = FireBird_Batch_create_object;

    memcpy(&FireBird_Batch_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Batch_object_handlers.offset = offsetof(firebird_batch, std);
    FireBird_Batch_object_handlers.free_obj = FireBird_Batch_free_obj;
    FireBird_Batch_object_handlers.read_property = FireBird_Batch_read_property;
}

}
