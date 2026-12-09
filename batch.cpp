#include <vector>

#include "firebird_php.hpp"
#include "fbp/batch.hpp"
#include "fbp/statement.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_exceptions.h"

fbp_object_accessor(firebird_batch);
static zend_object_handlers FireBird_Batch_object_handlers;

int FireBird_Batch_create(zval *self, zval *statement, zval *args)
{
    firebird_batch *batch = get_firebird_batch_from_zval(self);
    firebird_stmt *stmt = get_firebird_stmt_from_zval(statement);
    size_t bah;

    if (fbu_batch_init(stmt->dbh, stmt->sth, args, &bah)) {
        return FAILURE;
    }

    batch->dbh = stmt->dbh;
    batch->bah = bah;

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

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);

    zval row;
    array_init_size(&row, num_bind_args);
    for (uint32_t i = 0; i < num_bind_args; i++) {
        Z_TRY_ADDREF(bind_args[i]);
        add_next_index_zval(&row, &bind_args[i]);
    }

    int res = fbu_batch_add(batch->dbh, batch->bah, &row, 1);
    zval_ptr_dtor(&row);

    if (res) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Batch, add_array)
{
    HashTable *rows;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ARRAY_HT(rows)
    ZEND_PARSE_PARAMETERS_END();

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);

    // The array outlives the call: plain copies, no references taken
    std::vector<zval> list;
    list.reserve(zend_hash_num_elements(rows));
    zval *row;
    ZEND_HASH_FOREACH_VAL(rows, row) {
        list.push_back(*row);
    } ZEND_HASH_FOREACH_END();

    if (fbu_batch_add(batch->dbh, batch->bah, list.data(), (unsigned)list.size())) {
        RETURN_THROWS();
    }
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
    if (fbu_batch_execute(batch->dbh, batch->bah, tr->trh, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Batch, cancel)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);

    if (fbu_batch_cancel(batch->dbh, batch->bah)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Batch, free)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_batch *batch = get_firebird_batch_from_zval(ZEND_THIS);

    if (fbu_batch_free(batch->dbh, batch->bah)) {
        RETURN_THROWS();
    }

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

    firebird_batch *batch = get_firebird_batch_from_obj(obj);

    if (fbu_batch_get_stats(batch->dbh, batch->bah, &v[0], &v[1], &v[2], &v[3])) {
        return &EG(uninitialized_zval);
    }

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
        fbu_batch_free(batch->dbh, batch->bah);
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
