#include <chrono>

#include "firebird_php.hpp"
#include "fbp/event.hpp"
#include "firebird_utils.h"

extern "C"
{
#include "php.h"
#include "zend_exceptions.h"
#include "zend_attributes.h"
#include "ext/spl/spl_exceptions.h"

fbp_object_accessor(firebird_db);
static zend_object_handlers FireBird_Database_object_handlers;

// Flags used by createDatabase() jrd/jrd.cpp
// ✅ dpb_sweep_interval
// dpb_length
// dpb_auth_block
// ✅ dpb_sql_dialect
// dpb_org_filename
// dpb_utf8_filename
// dpb_owner
// dpb_remote_address
// dpb_working_directory
// dpb_sec_attach
// dpb_map_attach
// dpb_gbak_attach
// dpb_no_db_triggers
// dpb_interp
// ✅ dpb_page_size
// ✅ dpb_overwrite
// ✅ dpb_set_page_buffers
// dpb_set_no_reserve
// ✅ dpb_set_db_charset
// dpb_online
// dpb_shutdown
// dpb_activate_shadow
// dpb_parallel_workers
// dpb_set_db_readonly
// dpb_set_db_replica
// dpb_replica_mode
// dpb_session_tz
// dpb_set_force_write
// ✅ dpb_force_write

constexpr uint8_t fbp_database_tags[] {
    isc_dpb_user_name, isc_dpb_password, isc_dpb_set_db_charset, isc_dpb_sweep_interval,
    isc_dpb_set_page_buffers, isc_dpb_page_size, isc_dpb_force_write, isc_dpb_overwrite,
    isc_dpb_connect_timeout
};
constexpr const char *fbp_database_names[] {
    "user_name", "password", "set_db_charset", "sweep_interval",
    "set_page_buffers", "page_size", "force_write", "overwrite",
    "timeout"
};
constexpr uint32_t fbp_database_ztypes[] {
    MAY_BE_STRING, MAY_BE_STRING, MAY_BE_STRING, MAY_BE_LONG,
    MAY_BE_LONG, MAY_BE_LONG, MAY_BE_BOOL, MAY_BE_BOOL,
    MAY_BE_LONG
};
firebird_xpb_zmap fbp_database_create_zmap XPB_ZMAP_INIT(
    fbp_database_tags,
    fbp_database_names,
    fbp_database_ztypes
);

constexpr uint8_t fbp_database_connect_tags[] {
    isc_dpb_user_name, isc_dpb_password, isc_dpb_lc_ctype, isc_dpb_sql_role_name, isc_dpb_num_buffers, isc_dpb_connect_timeout,
    isc_dpb_process_name
};
constexpr const char *fbp_database_connect_names[] {
    "user_name", "password", "charset", "role_name", "num_buffers", "timeout",
    "process_name"
};
constexpr uint32_t fbp_database_connect_ztypes[] {
    MAY_BE_STRING, MAY_BE_STRING, MAY_BE_STRING, MAY_BE_STRING, MAY_BE_LONG, MAY_BE_LONG,
    MAY_BE_STRING
};
firebird_xpb_zmap fbp_database_connect_zmap XPB_ZMAP_INIT(
    fbp_database_connect_tags,
    fbp_database_connect_names,
    fbp_database_connect_ztypes
);

PHP_METHOD(FireBird_Database, connect)
{
    zval *Connect_Args;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(Connect_Args, FireBird_Connect_Args_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Database_ce);
    firebird_db *db = get_firebird_db_from_zval(return_value);

    if (fbu_database_init(&db->dbh)) {
        RETURN_THROWS();
    }

    if (fbu_database_connect(db->dbh, Connect_Args)) {
        RETURN_THROWS();
    }

    PROP_SET_CLONE(FireBird_Database_ce, return_value, "args", Connect_Args);
}

PHP_METHOD(FireBird_Database, pconnect)
{
    zval *Connect_Args;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(Connect_Args, FireBird_Connect_Args_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Database_ce);
    firebird_db *db = get_firebird_db_from_zval(return_value);

    if (fbu_database_pconnect(&db->dbh, Connect_Args)) {
        RETURN_THROWS();
    }

    PROP_SET_CLONE(FireBird_Database_ce, return_value, "args", Connect_Args);
}

PHP_METHOD(FireBird_Database, create)
{
    zval *Create_Args = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(Create_Args, FireBird_Create_Args_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Database_ce);
    firebird_db *db = get_firebird_db_from_zval(return_value);

    if (fbu_database_init(&db->dbh)) {
        RETURN_THROWS();
    }

    if (fbu_database_create(db->dbh, Create_Args)) {
        RETURN_THROWS();
    }

    PROP_SET_CLONE(FireBird_Database_ce, return_value, "args", Create_Args);
}

PHP_METHOD(FireBird_Database, execute_create)
{
     zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Database_ce);
    firebird_db *db = get_firebird_db_from_zval(return_value);

    if (fbu_database_init(&db->dbh)) {
        RETURN_THROWS();
    }

    if (fbu_database_execute_create(db->dbh, ZSTR_LEN(sql), ZSTR_VAL(sql))) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, drop)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    if (fbu_database_drop(db->dbh)) {
        RETURN_THROWS();
    }

    db->dbh = 0;
}

PHP_METHOD(FireBird_Database, get_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Db_Info_ce);
    if (fbu_database_get_info(db->dbh, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, on_event)
{
    zend_string *name;
    zend_fcall_info fci;
    zend_fcall_info_cache fcc;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(name)
        Z_PARAM_FUNC(fci, fcc)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Event_ce);
    if (FireBird_Event_create(return_value, ZEND_THIS, name, &fci.function_name)) {
        RETURN_THROWS();
    }
}

// Calls handlers of the events in hits. Number called, -1 if one threw.
static zend_long run_event_handlers(zval *hits)
{
    zend_long called = 0;
    zval *zev;

    ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(hits), zev) {
        firebird_event *ev = get_firebird_event_from_zval(zev);
        // An earlier handler may have cancelled it
        ISC_ULONG count = fbu_event_take(ev->dbh, ev->evh);
        if (!count) continue;

        zval args[2], retval;
        ZVAL_LONG(&args[0], count);
        ZVAL_COPY_VALUE(&args[1], zev);

        call_user_function(NULL, NULL, &ev->callback, &retval, 2, args);
        zval_ptr_dtor(&retval);

        if (EG(exception)) return -1;
        called++;
    } ZEND_HASH_FOREACH_END();

    return called;
}

PHP_METHOD(FireBird_Database, consume_events)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);
    zval hits;

    if (fbu_events_poll(db->dbh, &hits)) {
        RETURN_THROWS();
    }

    zend_long called = run_event_handlers(&hits);
    zval_ptr_dtor(&hits);

    if (called < 0) {
        RETURN_THROWS();
    }
    RETURN_LONG(called);
}

PHP_METHOD(FireBird_Database, wait_events)
{
    using clock = std::chrono::steady_clock;
    zend_long timeout_ms = -1;
    bool timeout_null = true;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG_OR_NULL(timeout_ms, timeout_null)
    ZEND_PARSE_PARAMETERS_END();

    if (timeout_null) {
        timeout_ms = -1;
    } else if (timeout_ms < 0) {
        zend_argument_value_error(1, "must be greater than or equal to 0");
        RETURN_THROWS();
    }

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);
    auto start = clock::now();

    for (;;) {
        zval hits;
        if (fbu_events_poll(db->dbh, &hits)) {
            RETURN_THROWS();
        }
        zend_long called = run_event_handlers(&hits);
        zval_ptr_dtor(&hits);

        if (called < 0) {
            RETURN_THROWS();
        }
        if (called) {
            RETURN_LONG(called);
        }

        zend_long left = -1;
        if (timeout_ms >= 0) {
            left = timeout_ms - std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start).count();
            if (left <= 0) RETURN_LONG(0);
        }

        int has_events;
        if (fbu_events_wait(db->dbh, left, &has_events)) {
            RETURN_THROWS();
        }
        // No events, or let PHP handle max_execution_time or a signal
        if (!has_events || zend_atomic_bool_load(&EG(vm_interrupt))) {
            RETURN_LONG(0);
        }
    }
}

PHP_METHOD(FireBird_Database, new_transaction)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Database_Transaction_ce);

    if (FireBird_Database_Transaction___construct(return_value, ZEND_THIS)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, start_transaction)
{
    zval *builder = NULL;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJECT_OF_CLASS(builder, FireBird_Transaction_Builder_ce)
    ZEND_PARSE_PARAMETERS_END();

    FBDEBUG("%s(builder=%p)", __func__, builder);

    object_init_ex(return_value, FireBird_Database_Transaction_ce);

    if (FireBird_Database_Transaction___construct(return_value, ZEND_THIS) ||
        FireBird_Database_Transaction_start(return_value, builder)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, prepare)
{
    zval *transaction;
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_OBJECT_OF_CLASS(transaction, FireBird_Queryable_ce)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Statement_ce);

    if (FireBird_Statement___construct(return_value, ZEND_THIS) ||
        FireBird_Statement_prepare(return_value, transaction, sql)
    ) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, prepare_scrollable)
{
    zval *transaction;
    zend_string *sql;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_OBJECT_OF_CLASS(transaction, FireBird_Queryable_ce)
        Z_PARAM_STR(sql)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Scrollable_ce);

    if (FireBird_Scrollable_prepare(return_value, ZEND_THIS, transaction, sql)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, disconnect)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    if (fbu_database_disconnect(db->dbh)) {
        RETURN_THROWS();
    }

    db->dbh = 0;
}

PHP_METHOD(FireBird_Database, is_persistent)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    RETURN_BOOL(fbu_database_is_persistent(db->dbh));
}

PHP_METHOD(FireBird_Database, ping)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);
    bool alive;

    if (!db->dbh) {
        RETURN_FALSE;
    }

    if (fbu_database_ping(db->dbh, &alive)) {
        RETURN_THROWS();
    }

    RETURN_BOOL(alive);
}

PHP_METHOD(FireBird_Database, reconnect_transaction)
{
    zend_long id;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(id)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Database_Transaction_ce);
    if (FireBird_Database_Transaction___construct(return_value, ZEND_THIS)) {
        RETURN_THROWS();
    }

    firebird_trans *tr = get_firebird_trans_from_zval(return_value);
    if (fbu_transaction_reconnect(tr->dbh, id, &tr->trh)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, get_limbo_transactions)
{
    zend_long max_count;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_LONG(max_count)
    ZEND_PARSE_PARAMETERS_END();

    if (max_count < 1 || max_count > 0x7FFF) {
        FBU_THROW(FireBird_Fb_Value_Exception_ce, "Invalid max_count argument. Valid range 1 - %d", 0x7FFF);
        RETURN_THROWS();
    }

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    array_init(return_value);
    if (fbu_transaction_get_limbo(db->dbh, return_value, max_count)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Database, __construct)
{
}

static zend_object *FireBird_Database_create_object(zend_class_entry *ce)
{
    firebird_db *db = (firebird_db *)zend_object_alloc(sizeof(firebird_db), ce);

    FBDEBUG("+%s(db=%p)", __func__, db);

    zend_object_std_init(&db->std, ce);
    object_properties_init(&db->std, ce);

    return &db->std;
}

static void FireBird_Database_free_obj(zend_object *obj)
{
    firebird_db *db = get_firebird_db_from_obj(obj);

    if (fbu_is_valid_dbh(db->dbh)) {
        fbu_database_free(db->dbh);
        db->dbh = 0;
    }

    zend_object_std_dtor(&db->std);
}

void register_FireBird_Database_object_handlers() {
    FireBird_Database_ce->create_object = FireBird_Database_create_object;
    FireBird_Database_ce->default_object_handlers = &FireBird_Database_object_handlers;

    memcpy(&FireBird_Database_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Database_object_handlers.offset = offsetof(firebird_db, std);
    FireBird_Database_object_handlers.free_obj = FireBird_Database_free_obj;
}
}
