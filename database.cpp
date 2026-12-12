#include <chrono>
#include <string>
#include <vector>

#include "firebird_php.hpp"
#include "fbp/database.hpp"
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

// Persistent connection pool

// A persistent connection goes back to the pool, unless it can't be reused
static void release_db(size_t dbh)
{
    if (!FBG(db_list).get(dbh)->is_persistent()) {
        FBG(db_list).free(dbh);
        return;
    }

    auto db = FBG(db_list).take(dbh);
    if (db->reset()) {
        FBG(db_pool).push_back(std::move(db));
    } else {
        FBDEBUG("    persistent dbh=%zu not reusable, closing", dbh);
        db->abandon();
        FBG(db_persistent_count)--;
    }
}

// Request end: persistent connections go back to the pool, the rest are closed
void FireBird_Database_free_all()
{
    std::vector<size_t> persistent;
    FBG(db_list).for_each_handle([&](size_t dbh, FBP::Database &db) {
        if (db.is_persistent()) persistent.push_back(dbh);
    });

    for (size_t dbh: persistent) {
        try {
            release_db(dbh);
        } catch (...) {
            fbu_report_exception_as_warning(__FILE__, __LINE__);
        }
    }

    FBG(db_list).clear();
}

// Takes the most recently used idle connection with the same args, or attaches a
// new one. When the pool is full, the oldest idle connection makes room.
static size_t pconnect(zval *args)
{
    zend_long max = FBG(max_persistent);
    if (!max) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
            "Persistent connections are disabled, see firebird.max_persistent");
    }

    auto &pool = FBG(db_pool);
    std::string key = FBP::Database::make_pool_key(args);

    for (size_t i = pool.size(); i-- > 0;) {
        if (pool[i]->get_pool_key() != key) continue;

        auto db = std::move(pool[i]);
        pool.erase(pool.begin() + i);
        // MAYBE: skip ping when idle less than a few seconds (store last used time)
        if (db->ping()) {
            size_t dbh = FBG(db_list).add(std::move(db));
            FBDEBUG("    reused dbh=%zu", dbh);
            return dbh;
        }
        db->abandon();
        FBG(db_persistent_count)--;
    }

    if (FBG(db_persistent_count) >= (size_t)max) {
        if (pool.empty()) {
            throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
                "Too many persistent connections (firebird.max_persistent=" + std::to_string(max) + ")");
        }
        pool.front()->abandon();
        pool.erase(pool.begin());
        FBG(db_persistent_count)--;
    }

    auto db = std::make_unique<FBP::Database>();
    db->connect(args);
    db->set_pool_key(std::move(key));
    size_t dbh = FBG(db_list).add(std::move(db));
    FBG(db_persistent_count)++;
    FBDEBUG("    new dbh=%zu", dbh);

    return dbh;
}

// New, not yet attached, database in the request's list
static FBP::Database &new_db(firebird_db *db)
{
    db->dbh = FBG(db_list).add(std::make_unique<FBP::Database>());
    return fbu_db(db->dbh);
}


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

    try {
        new_db(db).connect(Connect_Args);
    } FBU_CATCH(RETURN_THROWS())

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

    try {
        db->dbh = pconnect(Connect_Args);
    } FBU_CATCH(RETURN_THROWS())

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

    try {
        new_db(db).create(Create_Args);
    } FBU_CATCH(RETURN_THROWS())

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

    try {
        new_db(db).execute_create(ZSTR_LEN(sql), ZSTR_VAL(sql));
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Database, drop)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    try {
        auto &dba = fbu_db(db->dbh);
        if (dba.is_persistent()) {
            throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Cannot drop database over a persistent connection");
        }
        dba.drop();
        FBG(db_list).free(db->dbh);
    } FBU_CATCH(RETURN_THROWS())

    db->dbh = 0;
}

PHP_METHOD(FireBird_Database, get_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Db_Info_ce);
    try {
        fbu_db(db->dbh).get_info(return_value);
    } FBU_CATCH(RETURN_THROWS())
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

// Counts since the last call; 0 if the event is gone
static ISC_ULONG event_take(firebird_event *ev)
{
    auto db = fbu_get_database(ev->dbh);
    return db && db->has_event(ev->evh) ? db->get_event(ev->evh)->take() : 0;
}

// hits: array of Event objects with counts to report
static int events_poll(firebird_db *db, zval *hits)
{
    try {
        auto &dba = fbu_db(db->dbh);
        auto list = dba.events_poll();
        array_init_size(hits, list.size());
        for (auto evh: list) {
            zend_object *obj = dba.get_event(evh)->get_object();
            GC_ADDREF(obj);
            zval z;
            ZVAL_OBJ(&z, obj);
            add_next_index_zval(hits, &z);
        }
    } FBU_CATCH(return FAILURE)

    return SUCCESS;
}

// Calls handlers of the events in hits. Number called, -1 if one threw.
static zend_long run_event_handlers(zval *hits)
{
    zend_long called = 0;
    zval *zev;

    ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(hits), zev) {
        firebird_event *ev = get_firebird_event_from_zval(zev);
        // An earlier handler may have cancelled it
        ISC_ULONG count = event_take(ev);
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

    if (events_poll(db, &hits)) {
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
        if (events_poll(db, &hits)) {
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

        bool has_events;
        try {
            has_events = fbu_db(db->dbh).events_wait(left);
        } FBU_CATCH(RETURN_THROWS())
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

    try {
        auto &dba = fbu_db(db->dbh);
        if (dba.is_persistent()) {
            throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Cannot disconnect a persistent connection");
        }
        dba.disconnect();
        FBG(db_list).free(db->dbh);
    } FBU_CATCH(RETURN_THROWS())

    db->dbh = 0;
}

PHP_METHOD(FireBird_Database, is_persistent)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);

    // False when not connected
    auto dba = fbu_get_database(db->dbh);
    RETURN_BOOL(dba && dba->is_persistent());
}

PHP_METHOD(FireBird_Database, ping)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_db *db = get_firebird_db_from_zval(ZEND_THIS);
    if (!db->dbh) {
        RETURN_FALSE;
    }

    try {
        RETURN_BOOL(fbu_db(db->dbh).ping());
    } FBU_CATCH(RETURN_THROWS())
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
    try {
        tr->trh = fbu_db(tr->dbh).transaction_reconnect(id);
    } FBU_CATCH(RETURN_THROWS())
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
    try {
        fbu_db(db->dbh).get_limbo_transactions(return_value, max_count);
    } FBU_CATCH(RETURN_THROWS())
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
        try {
            release_db(db->dbh);
        } FBU_CATCH((void)0)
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
