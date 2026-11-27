#include <algorithm>
#include <chrono>
#include <string>
#include <vector>
#include <memory>
#include <firebird/Interface.h>
#include <stdint.h>

#include "./base.hpp"
#include "./database.hpp"
#include "./transaction.hpp"
#include "./batch.hpp"
#include "./event.hpp"
#include "../firebird_utils.h"

extern "C" {
#include "zend_exceptions.h"
}

using namespace Firebird;

namespace FBP {

Database::Database(): ev_sig(std::make_shared<Event_Signal>())
{
}

static XpbBuilderPtr connect_dpb(ThrowStatusWrapper *st, zval *args)
{
    auto util = fb_get_master_interface()->getUtilInterface();
    XpbBuilderPtr dpb(util->getXpbBuilder(st, IXpbBuilder::DPB, NULL, 0));
    fbu_xpb_insert_object(dpb.get(), args, FireBird_Connect_Args_ce, &fbp_database_connect_zmap);
    return dpb;
}

void Database::connect(zval *args)
{
    ReleasePtr<IProvider> prov(master->getDispatcher());

    const char *database = fbu_read_required_string_prop(FireBird_Connect_Args_ce, args, "database");
    XpbBuilderPtr dpb = connect_dpb(&st, args);

    att = prov->attachDatabase(&st, database,
        dpb->getBufferLength(&st), dpb->getBuffer(&st));
}

// Same args, same key: the database plus the DPB built from the rest
std::string Database::make_pool_key(zval *args)
{
    ScopedStatus st;
    const char *database = fbu_read_required_string_prop(FireBird_Connect_Args_ce, args, "database");
    XpbBuilderPtr dpb = connect_dpb(&st, args);

    std::string key(database);
    key.push_back('\0');
    key.append(reinterpret_cast<const char *>(dpb->getBuffer(&st)), dpb->getBufferLength(&st));
    return key;
}

// Makes a persistent connection reusable by the next request: rolls back, frees
// everything the request left and resets the session. False if it can't be reused.
bool Database::reset()
{
    free_handles();
    tr_list.clear();
    ev_sig = std::make_shared<Event_Signal>();

    // Prepared transactions must stay attached until resolved
    if (!att || !limbo_list.empty()) return false;

    try {
        att->execute(&st, nullptr, 0, "ALTER SESSION RESET", SQL_DIALECT_CURRENT,
            nullptr, nullptr, nullptr, nullptr);
    } catch (const FbException &) {
        return false;
    }

    return true;
}

// Closes without reporting errors: the connection is lost or no longer wanted
void Database::abandon()
{
    free_handles();
    tr_list.clear();

    if (att) {
        try {
            att->detach(&st);
            att = nullptr;
        } catch (const FbException &) {
        }
    }

    if (att) {
        att->release();
        att = nullptr;
    }

    release_limbo();
}

void Database::create(zval *args)
{
    auto util = master->getUtilInterface();
    ReleasePtr<IProvider> prov(master->getDispatcher());

    const char *database = fbu_read_required_string_prop(FireBird_Create_Args_ce, args, "database");
    XpbBuilderPtr dpb(util->getXpbBuilder(&st, IXpbBuilder::DPB, NULL, 0));
    fbu_xpb_insert_object(dpb.get(), args, FireBird_Create_Args_ce, &fbp_database_create_zmap);

    dpb->insertInt(&st, isc_dpb_sql_dialect, SQL_DIALECT_CURRENT);
    // fbp_dump_buffer(dpb->getBufferLength(&st), dpb->getBuffer(&st));

    att = prov->createDatabase(&st, database,
        dpb->getBufferLength(&st), dpb->getBuffer(&st));
}

void Database::keep_in_limbo(ITransaction *tra, const Dtc_Attachments_Ptr &dtc_atts)
{
    limbo_list.emplace_back(tra, dtc_atts);
}

// Transactions first: a distributed one needs its attachments until released
void Database::release_limbo()
{
    for (auto &l: limbo_list) l.first->release();
    limbo_list.clear();
}

// Events, blobs, batches and statements are closed before the attachment goes away;
// their destructors need it. Batches before their statements.
void Database::free_handles()
{
    ev_list.clear();
    bl_list.clear();
    ba_list.clear();
    st_list.clear();
}

// Refuses while a transaction is active instead of letting Firebird refuse: a detach
// that fails with "open transactions" still shuts the connection down, leaving the
// transaction impossible to commit or roll back. Prepared (2PC) transactions are meant
// to be left in limbo and do not count.
void Database::check_no_active_transactions(const char *action)
{
    size_t active = 0;
    tr_list.for_each([&](Transaction &tr) {
        if (tr.is_active()) active++;
    });

    if (active) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, std::string("Cannot ") + action + " with " +
            std::to_string(active) + " active transaction(s): commit or roll back first");
    }
}

void Database::disconnect()
{
    get();
    check_no_active_transactions("disconnect");
    free_handles();
    att->detach(&st);
    att = nullptr;
    release_limbo();
}

// False if not connected or the connection is lost
bool Database::ping()
{
    if (!att) return false;
    try {
        att->ping(&st);
    } catch (const FbException &) {
        return false;
    }
    return true;
}

void Database::drop()
{
    get();
    check_no_active_transactions("drop database");
    free_handles();
    att->dropDatabase(&st);
    att = nullptr;
    release_limbo();
}

Database::~Database()
{
    FBDEBUG("~Database(this=%p)", this);

    // Children first: their destructors still need the attachment. Prepared
    // transactions move to limbo_list, released after detach.
    free_handles();
    tr_list.clear();

    try
    {
        if (att) disconnect();
    }
    catch (...)
    {
        fbu_report_exception_as_warning(__FILE__, __LINE__);
    }

    if (att) {
        att->release();
        att = nullptr;
    }

    release_limbo();

}

size_t Database::transaction_init()
{
    return tr_list.add(std::make_unique<Transaction>(*this));
}

size_t Database::transaction_reconnect(ISC_ULONG tr_id)
{
    auto tr = std::make_unique<Transaction>(*this);
    tr->set(att->reconnectTransaction(&st, sizeof(tr_id), (const unsigned char*)&tr_id));
    tr->query_info();

    return tr_list.add(std::move(tr));
}

void Database::transaction_free(size_t trh)
{
    get_transaction(trh);
    tr_list.free(trh);
}

std::unique_ptr<Transaction> &Database::get_transaction(size_t trh)
{
    FBDEBUG("Database::get_transaction(trh=%zu)", trh);
    if (!tr_list.is_valid(trh)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
    }

    return tr_list.get(trh);
}

size_t Database::statement_init()
{
    return st_list.add(std::make_unique<Statement>(*this));
}

size_t Database::blob_init(size_t trh)
{
    return bl_list.add(std::make_unique<Blob>(*get_transaction(trh)));
}

void Database::statement_free(size_t sth)
{
    get_statement(sth);
    st_list.free(sth);
}

std::unique_ptr<Statement> &Database::get_statement(size_t sth)
{
    if (!st_list.is_valid(sth)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_stmt_handle);
    }

    return st_list.get(sth);
}

bool Database::has_statement(size_t sth)
{
    return st_list.is_valid(sth);
}

size_t Database::batch_init(size_t sth, zval *args)
{
    bool has_batch = false;
    ba_list.for_each([&](Batch &ba) {
        if (ba.get_sth() == sth) has_batch = true;
    });
    if (has_batch) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Statement already has a batch: free it first");
    }

    auto ba = std::make_unique<Batch>(*this, sth);
    ba->create(args);
    return ba_list.add(std::move(ba));
}

std::unique_ptr<Batch> &Database::get_batch(size_t bah)
{
    if (!ba_list.is_valid(bah)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Batch has been freed");
    }
    return ba_list.get(bah);
}

void Database::batch_free(size_t bah)
{
    get_batch(bah);
    ba_list.free(bah);
}

size_t Database::event_init(zend_string *name, zend_object *obj)
{
    return ev_list.add(std::make_unique<Event>(get(), ev_sig, name, obj));
}

std::unique_ptr<Event> &Database::get_event(size_t evh)
{
    if (!ev_list.is_valid(evh)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Event has been cancelled");
    }
    return ev_list.get(evh);
}

bool Database::has_event(size_t evh)
{
    return ev_list.is_valid(evh);
}

void Database::event_free(size_t evh)
{
    get_event(evh);
    ev_list.free(evh);
}

// Handles of events with counts to report
std::vector<size_t> Database::events_poll()
{
    {
        std::lock_guard<std::mutex> g(ev_sig->mtx);
        ev_sig->posted = false;
    }

    std::vector<size_t> hits;
    ev_list.for_each_handle([&](size_t evh, Event &ev) {
        if (ev.poll()) hits.push_back(evh);
    });
    return hits;
}

// Waits up to timeout_ms (negative: forever) for a delivery. Wakes up every
// 100 ms to let PHP handle max_execution_time and signals. False if no events.
bool Database::events_wait(zend_long timeout_ms)
{
    using clock = std::chrono::steady_clock;

    if (ev_list.empty()) return false;

    auto deadline = clock::now() + std::chrono::milliseconds(timeout_ms);
    std::unique_lock<std::mutex> lk(ev_sig->mtx);
    while (!ev_sig->posted && !zend_atomic_bool_load(&EG(vm_interrupt))) {
        auto slice = std::chrono::milliseconds(100);
        if (timeout_ms >= 0) {
            auto left = deadline - clock::now();
            if (left <= clock::duration::zero()) break;
            ev_sig->cv.wait_for(lk, std::min<clock::duration>(slice, left));
        } else {
            ev_sig->cv.wait_for(lk, slice);
        }
    }
    return true;
}

std::unique_ptr<Blob> &Database::get_blob(size_t blh)
{
    if (!bl_list.is_valid(blh)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_segstr_handle);
    }

    return bl_list.get(blh);
}

void Database::blob_free(size_t blh)
{
    get_blob(blh);
    bl_list.free(blh);
}

IAttachment *Database::get()
{
    FBDEBUG("Database::get()=%p", att);
    if (att) {
        return att;
    }
    throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_db_handle);
}

void Database::execute_create(unsigned int len_sql, const char *sql)
{
    if (att) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Database already initialized");
    }

    auto util = master->getUtilInterface();
    // executeCreateDatabase(StatusType* status, unsigned stmtLength, const char* creatDBstatement, unsigned dialect, FB_BOOLEAN* stmtIsCreateDb)
    att = util->executeCreateDatabase(&st, len_sql, sql, SQL_DIALECT_CURRENT, NULL);
}

#define READ_BIGINT(name)                      \
    zend_update_property_long(                 \
        FireBird_Db_Info_ce, Z_OBJ_P(db_info), \
        name, sizeof(name) - 1, b->getBigInt(&st))

#define READ_STRING(name)                      \
    zend_update_property_stringl(              \
        FireBird_Db_Info_ce, Z_OBJ_P(db_info), \
        name, sizeof(name) - 1, (const char *)b->getBytes(&st), len)

#define READ_STRING_ARRAY(name)                                 \
{                                                               \
    auto buf = b->getBytes(&st);                                \
    ISC_UCHAR count = *buf++;                                   \
    ISC_UCHAR str_len;                                          \
    zval str_arr;                                               \
    array_init(&str_arr);                                       \
    for (int i = 0; i < count; i++) {                           \
        str_len = *buf++;                                       \
        add_next_index_stringl(&str_arr, (char *)buf, str_len); \
        buf += str_len;                                         \
    }                                                           \
    zend_update_property(                                       \
        FireBird_Db_Info_ce, Z_OBJ_P(db_info),                  \
        name, sizeof(name) - 1, &str_arr);                      \
    zval_ptr_dtor(&str_arr);                                    \
}

void Database::get_info(zval *db_info)
{
    // firebird\src\jrd\inf.cpp
    const unsigned char req[] = {
        // isc_info_db_id              Not very useful. Path to DB, HOST, sizable byte array, needs parsing
        isc_info_reads,
        isc_info_writes,
        isc_info_fetches,
        isc_info_marks,

        // isc_info_implementation      // Bunch of codes from info_db_implementations, needs parsing
        isc_info_isc_version,

        // isc_info_base_level         This info item is so old it apparently uses an archaic format, not a standard vax integer format
        isc_info_page_size,
        isc_info_num_buffers,
        // isc_info_limbo,             Retreived via get_limbo_transactions
        isc_info_current_memory,
        isc_info_max_memory,
        // isc_info_window_turns       Unused
        // isc_info_license            Unused

        isc_info_allocation,
        isc_info_attachment_id,

        // These are per table?
        // No! Query via MON$TABLE_STATS
        // isc_info_read_seq_count,
        // isc_info_read_idx_count,
        // isc_info_insert_count,
        // isc_info_update_count,
        // isc_info_delete_count,
        // isc_info_backout_count,
        // isc_info_purge_count,
        // isc_info_expunge_count,

        isc_info_sweep_interval,
        isc_info_ods_version,
        isc_info_ods_minor_version,
        isc_info_no_reserve,

        // Some deprecated WAL and JOURNAL items was skipped here

        isc_info_forced_writes,
        // isc_info_user_names list of connected user. isql queries mon$attachments when major_ods >= ODS_VERSION12

        // Maybe in info class some day
        // isc_info_page_errors = 54,
        // isc_info_record_errors = 55,
        // isc_info_bpage_errors = 56,
        // isc_info_dpage_errors = 57,
        // isc_info_ipage_errors = 58,
        // isc_info_ppage_errors = 59,
        // isc_info_tpage_errors = 60,

        isc_info_set_page_buffers,
        isc_info_db_sql_dialect,
        isc_info_db_read_only,
        isc_info_db_size_in_pages,

        // frb_info_att_charset                 Charset ID?
        // isc_info_db_class                    Legacy. Returns isc_info_db_class_classic_access or isc_info_db_class_server_access
        isc_info_firebird_version,

        isc_info_oldest_transaction,
        isc_info_oldest_active,
        isc_info_oldest_snapshot,
        isc_info_next_transaction,

        // isc_info_db_provider                 Legacy. Returns just isc_info_db_code_firebird
        // isc_info_active_transactions         List of active transactions
        // isc_info_active_tran_count           Same loops isc_info_active_transactions but just retuns count

        fb_info_creation_timestamp_tz,
        isc_info_db_file_size,
        // fb_info_page_contents                Reads raw pages?

        // fb_info_implementation               Bunch of codes from info_db_implementations, needs parsing

        // Maybe in info class some day
        // fb_info_page_warns = 115,
        // fb_info_record_warns = 116,
        // fb_info_bpage_warns = 117,
        // fb_info_dpage_warns = 118,
        // fb_info_ipage_warns = 119,
        // fb_info_ppage_warns = 120,
        // fb_info_tpage_warns = 121,
        // fb_info_pip_errors = 122,
        // fb_info_pip_warns = 123,

        fb_info_pages_used,
        fb_info_pages_free,

        fb_info_ses_idle_timeout_db,
        fb_info_ses_idle_timeout_att,
        fb_info_ses_idle_timeout_run,
        fb_info_conn_flags,

        fb_info_crypt_key,
        fb_info_crypt_state,

        fb_info_statement_timeout_db,
        fb_info_statement_timeout_att,

        fb_info_protocol_version,
        fb_info_crypt_plugin,

        // fb_info_creation_timestamp_tz = 139,

        fb_info_wire_crypt,

        // fb_info_features                          Results of info_features. All features filled on FB5.0. Test on older versions

        fb_info_next_attachment,
        fb_info_next_statement,
        fb_info_db_guid,
        // fb_info_db_file_id,                       // some kind of sys file stat

        fb_info_replica_mode,                        // enum replica_mode

        fb_info_username,
        fb_info_sqlrole,

        fb_info_parallel_workers,

        // Wire stats, answered by the remote client itself; absent on embedded connections
        fb_info_wire_out_packets,
        fb_info_wire_in_packets,
        fb_info_wire_out_bytes,
        fb_info_wire_in_bytes,
        fb_info_wire_snd_packets,
        fb_info_wire_rcv_packets,
        fb_info_wire_snd_bytes,
        fb_info_wire_rcv_bytes,
        fb_info_wire_roundtrips,
    };

    unsigned char resp[1024] = { 0 };
    get()->getInfo(&st, sizeof(req), req, sizeof(resp), resp);
    XpbBuilderPtr b(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::INFO_RESPONSE, resp, sizeof(resp)));

    for (b->rewind(&st); !b->isEof(&st); b->moveNext(&st)) {
        auto tag = b->getTag(&st);
        auto len = b->getLength(&st);

        if (tag == isc_info_end) break;
        if (tag == isc_info_truncated) {
            throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "BUG: database info response truncated");
        }

        switch(tag) {
            case isc_info_isc_version     : READ_STRING_ARRAY("isc_version"); break;
            case isc_info_firebird_version: READ_STRING_ARRAY("firebird_version"); break;

            case fb_info_creation_timestamp_tz: {
                // UTC instant first: ISC_DATE counts days from 1858-11-17 (40587 days
                // before the epoch), ISC_TIME 1/10000 s. isc_info_creation_date is
                // server-local time and cannot be converted reliably on the client.
                ISC_TIMESTAMP_TZ ts;
                if (len < sizeof(ts.utc_timestamp)) break;
                memcpy(&ts.utc_timestamp, b->getBytes(&st), sizeof(ts.utc_timestamp));
                zend_long epoch = (static_cast<zend_long>(ts.utc_timestamp.timestamp_date) - 40587) * 86400 +
                    ts.utc_timestamp.timestamp_time / ISC_TIME_SECONDS_PRECISION;
                zend_update_property_long(FireBird_Db_Info_ce, Z_OBJ_P(db_info), "creation_date", sizeof("creation_date") - 1, epoch);
            } break;

            case isc_info_reads               : READ_BIGINT("reads"); break;
            case isc_info_writes              : READ_BIGINT("writes"); break;
            case isc_info_fetches             : READ_BIGINT("fetches"); break;
            case isc_info_marks               : READ_BIGINT("marks"); break;
            case isc_info_page_size           : READ_BIGINT("page_size"); break;
            case isc_info_num_buffers         : READ_BIGINT("num_buffers"); break;
            case isc_info_current_memory      : READ_BIGINT("current_memory"); break;
            case isc_info_max_memory          : READ_BIGINT("max_memory"); break;
            case isc_info_allocation          : READ_BIGINT("allocation"); break;
            case isc_info_attachment_id       : READ_BIGINT("attachment_id"); break;
            case isc_info_sweep_interval      : READ_BIGINT("sweep_interval"); break;
            case isc_info_ods_version         : READ_BIGINT("ods_version"); break;
            case isc_info_ods_minor_version   : READ_BIGINT("ods_minor_version"); break;
            case isc_info_no_reserve          : READ_BIGINT("no_reserve"); break;
            case isc_info_forced_writes       : READ_BIGINT("forced_writes"); break;
            case isc_info_set_page_buffers    : READ_BIGINT("set_page_buffers"); break;
            case isc_info_db_sql_dialect      : READ_BIGINT("db_sql_dialect"); break;
            case isc_info_db_read_only        : READ_BIGINT("db_read_only"); break;
            case isc_info_db_size_in_pages    : READ_BIGINT("db_size_in_pages"); break;
            case isc_info_oldest_transaction  : READ_BIGINT("oldest_transaction"); break;
            case isc_info_oldest_active       : READ_BIGINT("oldest_active"); break;
            case isc_info_oldest_snapshot     : READ_BIGINT("oldest_snapshot"); break;
            case isc_info_next_transaction    : READ_BIGINT("next_transaction"); break;
            case isc_info_db_file_size        : READ_BIGINT("db_file_size"); break; // 0 unless the database has secondary files
            case fb_info_pages_used           : READ_BIGINT("pages_used"); break;
            case fb_info_pages_free           : READ_BIGINT("pages_free"); break;
            case fb_info_ses_idle_timeout_db  : READ_BIGINT("ses_idle_timeout_db"); break;
            case fb_info_ses_idle_timeout_att : READ_BIGINT("ses_idle_timeout_att"); break;
            case fb_info_ses_idle_timeout_run : READ_BIGINT("ses_idle_timeout_run"); break;
            case fb_info_conn_flags           : READ_BIGINT("conn_flags"); break;
            case fb_info_crypt_state          : READ_BIGINT("crypt_state"); break;
            case fb_info_statement_timeout_db : READ_BIGINT("statement_timeout_db"); break;
            case fb_info_statement_timeout_att: READ_BIGINT("statement_timeout_att"); break;
            case fb_info_protocol_version     : READ_BIGINT("protocol_version"); break;
            case fb_info_crypt_key            : READ_STRING("crypt_key"); break;
            case fb_info_crypt_plugin         : READ_STRING("crypt_plugin"); break;
            case fb_info_wire_crypt           : READ_STRING("wire_crypt"); break;
            case fb_info_next_attachment      : READ_BIGINT("next_attachment"); break;
            case fb_info_next_statement       : READ_BIGINT("next_statement"); break;
            case fb_info_db_guid              : READ_STRING("db_guid"); break;
            case fb_info_replica_mode         : READ_BIGINT("replica_mode"); break;
            case fb_info_username             : READ_STRING("username"); break;
            case fb_info_sqlrole              : READ_STRING("sqlrole"); break;
            case fb_info_parallel_workers     : READ_BIGINT("parallel_workers"); break;
            case fb_info_wire_out_packets     : READ_BIGINT("wire_out_packets"); break;
            case fb_info_wire_in_packets      : READ_BIGINT("wire_in_packets"); break;
            case fb_info_wire_out_bytes       : READ_BIGINT("wire_out_bytes"); break;
            case fb_info_wire_in_bytes        : READ_BIGINT("wire_in_bytes"); break;
            case fb_info_wire_snd_packets     : READ_BIGINT("wire_snd_packets"); break;
            case fb_info_wire_rcv_packets     : READ_BIGINT("wire_rcv_packets"); break;
            case fb_info_wire_snd_bytes       : READ_BIGINT("wire_snd_bytes"); break;
            case fb_info_wire_rcv_bytes       : READ_BIGINT("wire_rcv_bytes"); break;
            case fb_info_wire_roundtrips      : READ_BIGINT("wire_roundtrips"); break;

            default:
                // Unknown to this build (e.g. a newer server): ignore
                FBDEBUG("Unhandled DB info tag: %d", tag);
                break;
        }
    }
}

void Database::get_limbo_transactions(zval *tr_arr, zend_long max_count)
{
    const unsigned char req[] = { isc_info_limbo };

    // Each id is tag + 2 length bytes + up to 8 bytes; one more byte for isc_info_end.
    // A truncated response simply yields the ids that fit.
    std::vector<unsigned char> resp(11 * static_cast<size_t>(max_count) + 1);

    get()->getInfo(&st, sizeof(req), req, resp.size(), resp.data());
    XpbBuilderPtr b(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::INFO_RESPONSE, resp.data(), resp.size()));

    short limbo_count = 0;
    for (b->rewind(&st); !b->isEof(&st) && limbo_count < max_count; b->moveNext(&st)) {
        auto tag = b->getTag(&st);

        if (tag != isc_info_limbo) break; // isc_info_end or isc_info_truncated

        add_next_index_long(tr_arr, b->getBigInt(&st));
        limbo_count++;
    }
}

} // namespace
