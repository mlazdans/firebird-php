#include "firebird_php.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_enum.h"
// #include "php_firebird_includes.h"

fbp_object_accessor(firebird_blob);
fbp_object_accessor(firebird_blob_id);
static zend_object_handlers FireBird_Blob_object_handlers, FireBird_Blob_Id_object_handlers;

int FireBird_Blob___construct(zval *self, zval *Transaction)
{
    firebird_trans *tr = get_firebird_trans_from_zval(Transaction);
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    size_t blh;

    if (fbu_blob_init(tr->dbh, tr->trh, &blh)) {
        return FAILURE;
    }

    blob->blh = blh;
    blob->dbh = tr->dbh;
    blob->trh = tr->trh;

    PROP_SET(FireBird_Blob_ce, self, "transaction", Transaction);

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, __construct)
{
    zval *Transaction;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(Transaction, FireBird_Statementable_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Blob___construct(ZEND_THIS, Transaction)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_close(zval *self)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    if (fbu_blob_close(blob->dbh, blob->blh)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, close)
{
    if (FireBird_Blob_close(ZEND_THIS)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_cancel(zval *self)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    if (fbu_blob_cancel(blob->dbh, blob->blh)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, cancel)
{
    if (FireBird_Blob_cancel(ZEND_THIS)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_get(zval *self, zval *return_value, zend_long max_len)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);
    zend_string *data;

    if (fbu_blob_get(blob->dbh, blob->blh, max_len, &data)) {
        return FAILURE;
    }

    ZVAL_STR(return_value, data);

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, get)
{
    zend_long max_len = 0;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(max_len)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Blob_get(ZEND_THIS, return_value, max_len)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_put(zval *self, const char *buf, size_t buf_size)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    if (fbu_blob_put(blob->dbh, blob->blh, buf_size, buf)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, put)
{
    char *data;
    size_t data_len;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(data, data_len)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Blob_put(ZEND_THIS, data, data_len)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_open(zval *self, zval *Blob_Id)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);
    firebird_blob_id *id = get_firebird_blob_id_from_zval(Blob_Id);

    if (fbu_blob_open(blob->dbh, blob->blh, &id->bl_id)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, open)
{
    zval *blob_id;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(blob_id, FireBird_Blob_Id_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (FireBird_Blob_open(ZEND_THIS, blob_id)) {
        RETURN_THROWS();
    }
}

int FireBird_Blob_create(zval *self)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    if (fbu_blob_create(blob->dbh, blob->blh)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, create)
{
    if (FireBird_Blob_create(ZEND_THIS)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Blob, id)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_blob *blob = get_firebird_blob_from_zval(ZEND_THIS);
    const firebird_blob_info *info;

    if (fbu_blob_get_info(blob->dbh, blob->blh, &info)) {
        RETURN_THROWS();
    }

    object_init_ex(return_value, FireBird_Blob_Id_ce);
    get_firebird_blob_id_from_zval(return_value)->bl_id = info->id;
}

int FireBird_Blob_seek(zval *self, int mode, int offset, int *new_offset)
{
    firebird_blob *blob = get_firebird_blob_from_zval(self);

    if (fbu_blob_seek(blob->dbh, blob->blh, mode, offset, new_offset)) {
        return FAILURE;
    }

    return SUCCESS;
}

PHP_METHOD(FireBird_Blob, seek)
{
    zend_long offset;
    zend_object *mode_obj;
    int new_offset = 0;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_LONG(offset)
        Z_PARAM_OBJ_OF_CLASS(mode_obj, FireBird_Blob_Seek_ce)
    ZEND_PARSE_PARAMETERS_END();

    int mode = fbu_is_enum_case(mode_obj, "Start") ? FBP_BLOB_SEEK_START
             : fbu_is_enum_case(mode_obj, "Current") ? FBP_BLOB_SEEK_CURRENT
             : FBP_BLOB_SEEK_END;

    if (offset < INT_MIN || offset > INT_MAX) {
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "offset argument must be between %d and %d", INT_MIN, INT_MAX);
        RETURN_THROWS();
    }

    if (FireBird_Blob_seek(ZEND_THIS, mode, (int)offset, &new_offset)) {
        RETURN_THROWS();
    }

    RETURN_LONG(new_offset);
}

static zend_object *FireBird_Blob_create_object(zend_class_entry *ce)
{
    firebird_blob *blob = (firebird_blob *)zend_object_alloc(sizeof(firebird_blob), ce);

    FBDEBUG("%s(blob=%p)", __func__, blob);

    zend_object_std_init(&blob->std, ce);
    object_properties_init(&blob->std, ce);

    return &blob->std;
}

static void FireBird_Blob_free_obj(zend_object *obj)
{
    firebird_blob *blob = get_firebird_blob_from_obj(obj);

    FBDEBUG("~%s(blob=%p)", __func__, blob);

    if (fbu_is_valid_blh(blob->dbh, blob->blh)) {
        fbu_blob_free(blob->dbh, blob->blh);
    }

    blob->blh = 0;

    zend_object_std_dtor(&blob->std);
}

static zend_object *FireBird_Blob_Id_create_object(zend_class_entry *ce)
{
    FBDEBUG("++ %s", __func__);

    firebird_blob_id *s = (firebird_blob_id *)zend_object_alloc(sizeof(firebird_blob_id), ce);

    zend_object_std_init(&s->std, ce);
    object_properties_init(&s->std, ce);

    return &s->std;
}

static void FireBird_Blob_Id_free_obj(zend_object *obj)
{
    firebird_blob_id *blob_id = get_firebird_blob_id_from_obj(obj);

    FBDEBUG("~%s(blob_id=%p)", __func__, blob_id);

    zend_object_std_dtor(&blob_id->std);
}

void FireBird_Blob_Id___construct(zval *self, ISC_QUAD bl_id)
{
    firebird_blob_id *blob_id = get_firebird_blob_id_from_zval(self);
    blob_id->bl_id = bl_id;
}

PHP_METHOD(FireBird_Blob_Id, __construct)
{
}

PHP_METHOD(FireBird_Blob_Id, __toString)
{
    ZEND_PARSE_PARAMETERS_NONE();

    char buf[BLOB_ID_LEN+1];
    firebird_blob_id *blob_id = get_firebird_blob_id_from_zval(ZEND_THIS);

    int size = fbp_blob_id_to_string(blob_id->bl_id, sizeof(buf), buf);

    RETURN_STRINGL(buf, size);
}

PHP_METHOD(FireBird_Blob_Id, from_str)
{
    char *id;
    size_t id_len;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(id, id_len)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Blob_Id_ce);
    firebird_blob_id *blob_id = get_firebird_blob_id_from_zval(return_value);

    if (fbp_blob_id_to_quad(id_len, id, &blob_id->bl_id)) {
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "BLOB ID conversion failed");
        RETURN_THROWS();
    }
}

static zval* FireBird_Blob_read_property(zend_object *obj, zend_string *name, int type,
    void **cache_slot, zval *rv)
{
    bool is_virtual =
        zend_string_equals_literal(name, "num_segments") ||
        zend_string_equals_literal(name, "max_segment") ||
        zend_string_equals_literal(name, "total_length") ||
        zend_string_equals_literal(name, "type") ||
        zend_string_equals_literal(name, "position") ||
        zend_string_equals_literal(name, "is_writable");

    if (!is_virtual) {
        return zend_std_read_property(obj, name, type, cache_slot, rv);
    }

    // Looked up on every read, see FireBird_Statement_read_property()
    firebird_blob *blob = get_firebird_blob_from_obj(obj);
    const firebird_blob_info *info;

    if (fbu_blob_get_info(blob->dbh, blob->blh, &info)) {
        return &EG(uninitialized_zval);
    }

    if (zend_string_equals_literal(name, "num_segments")) {
        ZVAL_LONG(rv, info->num_segments);
    } else if (zend_string_equals_literal(name, "max_segment")) {
        ZVAL_LONG(rv, info->max_segment);
    } else if (zend_string_equals_literal(name, "total_length")) {
        ZVAL_LONG(rv, info->total_length);
    } else if (zend_string_equals_literal(name, "type")) {
        ZVAL_OBJ_COPY(rv, zend_enum_get_case_cstr(FireBird_Blob_Type_ce,
            info->type == FBP_BLOB_TYPE_STREAMED ? "Streamed" : "Segmented"));
    } else if (zend_string_equals_literal(name, "position")) {
        ZVAL_LONG(rv, info->position);
    } else {
        ZVAL_BOOL(rv, info->is_writable);
    }

    return rv;
}

void register_FireBird_Blob_object_handlers()
{
    FireBird_Blob_ce->create_object = FireBird_Blob_create_object;
    FireBird_Blob_ce->default_object_handlers = &FireBird_Blob_object_handlers;

    memcpy(&FireBird_Blob_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Blob_object_handlers.offset = offsetof(firebird_blob, std);
    FireBird_Blob_object_handlers.free_obj = FireBird_Blob_free_obj;
    FireBird_Blob_object_handlers.read_property = FireBird_Blob_read_property;
}

void register_FireBird_Blob_Id_object_handlers()
{
    FireBird_Blob_Id_ce->create_object = FireBird_Blob_Id_create_object;
    FireBird_Blob_Id_ce->default_object_handlers = &FireBird_Blob_Id_object_handlers;

    memcpy(&FireBird_Blob_Id_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Blob_Id_object_handlers.offset = offsetof(firebird_blob_id, std);
    FireBird_Blob_Id_object_handlers.free_obj = FireBird_Blob_Id_free_obj;
}

// Blob ids print as the quad's 8 bytes read as one 64-bit integer (the historical
// format). memcpy instead of a pointer cast: the cast breaks strict aliasing at -O2.
int fbp_blob_id_to_string(ISC_QUAD const qd, size_t buf_len, char *buf)
{
    static_assert(sizeof(ISC_QUAD) == sizeof(ISC_UINT64), "ISC_QUAD must be 8 bytes");
    ISC_UINT64 res;
    memcpy(&res, &qd, sizeof(res));
    return slprintf(buf, buf_len, "0x%0*" LL_MASK "x", 16, res);
}

int fbp_blob_id_to_quad(size_t id_len, char const *id, ISC_QUAD *qd)
{
    ISC_UINT64 res;
    if (sscanf(id, BLOB_ID_MASK, &res) > 0) {
        memcpy(qd, &res, sizeof(res));
        return SUCCESS;
    }
    return FAILURE;
}

}
