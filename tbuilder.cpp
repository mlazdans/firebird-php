#include "firebird_php.hpp"
#include "fbp/transaction.hpp"
#include "firebird_utils.h"

extern "C" {
#include <ibase.h>

#include "php.h"
#include "zend_exceptions.h"
#include "zend_attributes.h"

static zend_object_handlers FireBird_Transaction_Builder_object_handlers;

#define tbuilder_update_flag(name) do {             \
    zend_bool enable = true;                        \
    ZEND_PARSE_PARAMETERS_START(0, 1)               \
        Z_PARAM_OPTIONAL                            \
        Z_PARAM_BOOL(enable)                        \
    ZEND_PARSE_PARAMETERS_END();                    \
    firebird_tbuilder *builder =                    \
        get_firebird_tbuilder_from_zval(ZEND_THIS); \
    builder->name = (bool)enable;                   \
    RETVAL_OBJ_COPY(Z_OBJ_P(ZEND_THIS));            \
} while(0)

#define tbuilder_update_isolation_mode(mode)        \
    firebird_tbuilder *builder =                    \
        get_firebird_tbuilder_from_zval(ZEND_THIS); \
    builder->isolation_mode = mode;                 \
    builder->snapshot_at_number = 0;                \
    RETVAL_OBJ_COPY(Z_OBJ_P(ZEND_THIS))

PHP_METHOD(FireBird_Transaction_Builder, __construct)
{
    ZEND_PARSE_PARAMETERS_NONE();

    tbuilder_update_isolation_mode(FBP_ISOLATION_CONCURRENCY);
    builder->lock_timeout = -1;
}

PHP_METHOD(FireBird_Transaction_Builder, read_only)
{
    tbuilder_update_flag(read_only);
}

PHP_METHOD(FireBird_Transaction_Builder, ignore_limbo)
{
    tbuilder_update_flag(ignore_limbo);
}

PHP_METHOD(FireBird_Transaction_Builder, auto_commit)
{
    tbuilder_update_flag(auto_commit);
}

PHP_METHOD(FireBird_Transaction_Builder, no_auto_undo)
{
    tbuilder_update_flag(no_auto_undo);
}

PHP_METHOD(FireBird_Transaction_Builder, wait)
{
    zend_long lock_timeout = -1;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(lock_timeout)
    ZEND_PARSE_PARAMETERS_END();

    if (lock_timeout < -1 || lock_timeout > 0x7FFF) {
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "lock_timeout argument must be between -1 and %d", 0x7FFF);
        RETURN_THROWS();
    }

    firebird_tbuilder *builder = get_firebird_tbuilder_from_zval(ZEND_THIS);
    builder->lock_timeout = (ISC_SHORT)lock_timeout;

    RETVAL_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
}

PHP_METHOD(FireBird_Transaction_Builder, isolation_snapshot_table_stability)
{
    ZEND_PARSE_PARAMETERS_NONE();
    tbuilder_update_isolation_mode(FBP_ISOLATION_CONSISTENCY);
}

PHP_METHOD(FireBird_Transaction_Builder, isolation_snapshot)
{
    zend_long snapshot_at_number = 0;
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(snapshot_at_number)
    ZEND_PARSE_PARAMETERS_END();

    if (snapshot_at_number < 0) {
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "snapshot_at_number argument must be >= 0");
        RETURN_THROWS();
    }

    tbuilder_update_isolation_mode(FBP_ISOLATION_CONCURRENCY);
    builder->snapshot_at_number = snapshot_at_number;
}

PHP_METHOD(FireBird_Transaction_Builder, isolation_read_committed_record_version)
{
    ZEND_PARSE_PARAMETERS_NONE();
    tbuilder_update_isolation_mode(FBP_ISOLATION_RC_REC_VERSION);
}

PHP_METHOD(FireBird_Transaction_Builder, isolation_read_committed_no_record_version)
{
    ZEND_PARSE_PARAMETERS_NONE();
    tbuilder_update_isolation_mode(FBP_ISOLATION_RC_NO_REC_VERSION);
}

PHP_METHOD(FireBird_Transaction_Builder, isolation_read_committed_read_consistency)
{
    ZEND_PARSE_PARAMETERS_NONE();
    tbuilder_update_isolation_mode(FBP_ISOLATION_RC_READ_CONSISTENCY);
}

PHP_METHOD(FireBird_Transaction_Builder, reserving_table)
{
    zend_string *table;
    zend_object *mode_obj = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_STR(table)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJ_OF_CLASS(mode_obj, FireBird_Table_Reserve_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (!ZSTR_LEN(table)) {
        zend_argument_value_error(1, "cannot be empty");
        RETURN_THROWS();
    }

    zend_long mode = !mode_obj ? FBP_RESERVE_SHARED_READ
        : fbu_is_enum_case(mode_obj, "SharedRead") ? FBP_RESERVE_SHARED_READ
        : fbu_is_enum_case(mode_obj, "SharedWrite") ? FBP_RESERVE_SHARED_WRITE
        : fbu_is_enum_case(mode_obj, "ProtectedRead") ? FBP_RESERVE_PROTECTED_READ
        : FBP_RESERVE_PROTECTED_WRITE;

    firebird_tbuilder *builder = get_firebird_tbuilder_from_zval(ZEND_THIS);

    if (!builder->reserving) builder->reserving = zend_new_array(4);

    // Latest wins: the engine rejects a weaker repeat of the same table
    zval zmode;
    ZVAL_LONG(&zmode, mode);
    zend_hash_update(builder->reserving, table, &zmode);

    RETVAL_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
}

PHP_METHOD(FireBird_Transaction_Builder, dump_state)
{
    ZEND_PARSE_PARAMETERS_NONE();
    firebird_tbuilder *b = get_firebird_tbuilder_from_zval(ZEND_THIS);

    php_printf("Transaction_Builder::dump_state\n");
    php_printf("  read_only: %d\n", b->read_only);
    php_printf("  ignore_limbo: %d\n", b->ignore_limbo);
    php_printf("  auto_commit: %d\n", b->auto_commit);
    php_printf("  no_auto_undo: %d\n", b->no_auto_undo);
    php_printf("  isolation_mode: %d\n", b->isolation_mode);
    php_printf("  lock_timeout: %d\n", b->lock_timeout);
    php_printf("  snapshot_at_number: %lld\n", (long long)b->snapshot_at_number);
    if (b->reserving) {
        zend_string *table;
        zval *mode;
        ZEND_HASH_FOREACH_STR_KEY_VAL(b->reserving, table, mode) {
            php_printf("  reserving: %s %lld\n", ZSTR_VAL(table), (long long)Z_LVAL_P(mode));
        } ZEND_HASH_FOREACH_END();
    }
}

static zend_object *FireBird_Transaction_Builder_create_object(zend_class_entry *ce)
{
    firebird_tbuilder *builder = (firebird_tbuilder *)zend_object_alloc(sizeof(firebird_tbuilder), ce);

    FBDEBUG("+%s(builder=%p)", __func__, builder);

    zend_object_std_init(&builder->std, ce);
    object_properties_init(&builder->std, ce);

    return &builder->std;
}

static void FireBird_Transaction_Builder_free_obj(zend_object *obj)
{
    firebird_tbuilder *builder = get_firebird_tbuilder_from_obj(obj);

    FBDEBUG("~%s(builder=%p)", __func__, builder);

    if (builder->reserving) zend_array_destroy(builder->reserving);

    zend_object_std_dtor(&builder->std);
}

static zend_object *FireBird_Transaction_Builder_clone_obj(zend_object *obj)
{
    firebird_tbuilder *old = get_firebird_tbuilder_from_obj(obj);
    zend_object *new_obj = FireBird_Transaction_Builder_create_object(obj->ce);
    firebird_tbuilder *b = get_firebird_tbuilder_from_obj(new_obj);

    memcpy(b, old, offsetof(firebird_tbuilder, std));
    if (old->reserving) b->reserving = zend_array_dup(old->reserving);

    zend_objects_clone_members(new_obj, obj);

    return new_obj;
}

static zval *FireBird_Transaction_Builder_read_property(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
    firebird_tbuilder *b = get_firebird_tbuilder_from_obj(obj);

    if (zend_string_equals_literal(name, "is_read_only")) {
        ZVAL_BOOL(rv, b->read_only);
    } else if (zend_string_equals_literal(name, "is_ignore_limbo")) {
        ZVAL_BOOL(rv, b->ignore_limbo);
    } else if (zend_string_equals_literal(name, "is_auto_commit")) {
        ZVAL_BOOL(rv, b->auto_commit);
    } else if (zend_string_equals_literal(name, "is_no_auto_undo")) {
        ZVAL_BOOL(rv, b->no_auto_undo);
    } else if (zend_string_equals_literal(name, "isolation_mode")) {
        ZVAL_LONG(rv, b->isolation_mode);
    } else if (zend_string_equals_literal(name, "lock_timeout")) {
        ZVAL_LONG(rv, b->lock_timeout);
    } else if (zend_string_equals_literal(name, "snapshot_at_number")) {
        ZVAL_LONG(rv, b->snapshot_at_number);
    } else {
        return zend_std_read_property(obj, name, type, cache_slot, rv);
    }

    return rv;
}

void register_FireBird_Transaction_Builder_object_handlers()
{
    FireBird_Transaction_Builder_ce->default_object_handlers = &FireBird_Transaction_Builder_object_handlers;
    FireBird_Transaction_Builder_ce->create_object = FireBird_Transaction_Builder_create_object;

    memcpy(&FireBird_Transaction_Builder_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Transaction_Builder_object_handlers.offset = offsetof(firebird_tbuilder, std);
    FireBird_Transaction_Builder_object_handlers.free_obj = FireBird_Transaction_Builder_free_obj;
    FireBird_Transaction_Builder_object_handlers.clone_obj = FireBird_Transaction_Builder_clone_obj;
    FireBird_Transaction_Builder_object_handlers.read_property = FireBird_Transaction_Builder_read_property;
}

}
