#include <vector>
#include <memory>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./database.hpp"
#include "./blob.hpp"
#include "../firebird_php.hpp"

#include "../firebird_utils.h"

extern "C" {
#include "zend_exceptions.h"
}

using namespace Firebird;

namespace FBP {

Transaction::Transaction(Database &dba): dba{dba}
{
    FBDEBUG("new Transaction(dba=%p)=%p", PTR(dba), PTR(*this));
}

void Transaction::start(const firebird_tbuilder *builder)
{
    if (tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Transaction already started");
    }

    XpbBuilderPtr tpb(build_tpb(builder));

    if (tpb) {
        tra = dba.get()->startTransaction(&st, tpb->getBufferLength(&st), tpb->getBuffer(&st));
    } else {
        tra = dba.get()->startTransaction(&st, 0, NULL);
    }
}

void Transaction::get_info(zval *tr_info)
{
    // Only what changes with the transaction: isolation, access and lock timeout are the TPB
    const unsigned char req[] = {
        isc_info_tra_id,
        isc_info_tra_oldest_interesting,
        isc_info_tra_oldest_snapshot,
        isc_info_tra_oldest_active,
        fb_info_tra_snapshot_number,
    };
    unsigned char resp[128];

    // Dtc: this database's sub-transaction, else tra itself
    ITransaction *own = get()->validate(&st, dba.get());
    (own ? own : get())->getInfo(&st, sizeof(req), req, sizeof(resp), resp);

    auto util = master->getUtilInterface();
    XpbBuilderPtr b(util->getXpbBuilder(&st, IXpbBuilder::INFO_RESPONSE, resp, sizeof(resp)));
    for (b->rewind(&st); !b->isEof(&st); b->moveNext(&st)) {
        const char *name;
        switch (b->getTag(&st)) {
            case isc_info_tra_id:                 name = "id"; break;
            case isc_info_tra_oldest_interesting: name = "oldest_interesting"; break;
            case isc_info_tra_oldest_snapshot:    name = "oldest_snapshot"; break;
            case isc_info_tra_oldest_active:      name = "oldest_active"; break;
            case fb_info_tra_snapshot_number:     name = "snapshot_number"; break;
            default: continue;
        }
        zend_update_property_long(FireBird_Transaction_Info_ce, Z_OBJ_P(tr_info),
            name, strlen(name), b->getBigInt(&st));
    }
}

IXpbBuilder *Transaction::build_tpb(const firebird_tbuilder *builder)
{
    FBDEBUG("Creating transaction start buffer");

    if (!builder) return nullptr;

    auto util = master->getUtilInterface();
    XpbBuilderPtr tpb(util->getXpbBuilder(&st, IXpbBuilder::TPB, NULL, 0));

    tpb->insertTag(&st, builder->read_only ? isc_tpb_read : isc_tpb_write);

    if (builder->ignore_limbo) tpb->insertTag(&st, isc_tpb_ignore_limbo);
    if (builder->auto_commit) tpb->insertTag(&st, isc_tpb_autocommit);
    if (builder->no_auto_undo) tpb->insertTag(&st, isc_tpb_no_auto_undo);

    switch (builder->isolation_mode) {
    case FBP_ISOLATION_CONSISTENCY:
        FBDEBUG_NOFL("  isolation_mode = isc_tpb_consistency");
        tpb->insertTag(&st, isc_tpb_consistency);
        break;
    case FBP_ISOLATION_CONCURRENCY:
        tpb->insertTag(&st, isc_tpb_concurrency);
        if (builder->snapshot_at_number) {
            tpb->insertBigInt(&st, isc_tpb_at_snapshot_number, builder->snapshot_at_number);
            // *p++ = isc_tpb_at_snapshot_number;
            // *p++ = sizeof(builder->snapshot_at_number);
            // fbp_store_portable_integer(p, builder->snapshot_at_number, sizeof(builder->snapshot_at_number));
            // p += sizeof(builder->snapshot_at_number);
            FBDEBUG_NOFL("  isolation_mode = isc_tpb_concurrency");
            FBDEBUG_NOFL("                   isc_tpb_at_snapshot_number = %lld", (long long)builder->snapshot_at_number);
        } else {
            FBDEBUG_NOFL("  isolation_mode = isc_tpb_concurrency");
        }
        break;
    case FBP_ISOLATION_RC_REC_VERSION:
        tpb->insertTag(&st, isc_tpb_read_committed);
        tpb->insertTag(&st, isc_tpb_rec_version);
        FBDEBUG_NOFL("  isolation_mode = isc_tpb_read_committed");
        FBDEBUG_NOFL("                   isc_tpb_rec_version");
        break;
    case FBP_ISOLATION_RC_NO_REC_VERSION:
        tpb->insertTag(&st, isc_tpb_read_committed);
        tpb->insertTag(&st, isc_tpb_no_rec_version);
        FBDEBUG_NOFL("  isolation_mode = isc_tpb_read_committed");
        FBDEBUG_NOFL("                   isc_tpb_no_rec_version");
        break;
    case FBP_ISOLATION_RC_READ_CONSISTENCY:
        tpb->insertTag(&st, isc_tpb_read_committed);
        tpb->insertTag(&st, isc_tpb_read_consistency);
        FBDEBUG_NOFL("  isolation_mode = isc_tpb_read_committed");
        FBDEBUG_NOFL("                   isc_tpb_read_consistency");
        break;
    }

    if (builder->lock_timeout == 0) {
        tpb->insertTag(&st, isc_tpb_nowait);
        FBDEBUG_NOFL("  isc_tpb_nowait");
    } else if (builder->lock_timeout == -1) {
        tpb->insertTag(&st, isc_tpb_wait);
        FBDEBUG_NOFL("  isc_tpb_wait");
    } else {
        ZEND_ASSERT(builder->lock_timeout > 0);
        tpb->insertTag(&st, isc_tpb_wait);
        tpb->insertInt(&st, isc_tpb_lock_timeout, builder->lock_timeout);
        FBDEBUG_NOFL("  isc_tpb_wait");
        FBDEBUG_NOFL("    isc_tpb_lock_timeout = %d", builder->lock_timeout);
    }

    if (builder->reserving) {
        zend_string *table;
        zval *mode;
        ZEND_HASH_FOREACH_STR_KEY_VAL(builder->reserving, table, mode) {
            const zend_long m = Z_LVAL_P(mode);
            const bool write = m == FBP_RESERVE_SHARED_WRITE || m == FBP_RESERVE_PROTECTED_WRITE;
            const bool prot = m == FBP_RESERVE_PROTECTED_READ || m == FBP_RESERVE_PROTECTED_WRITE;
            tpb->insertString(&st, write ? isc_tpb_lock_write : isc_tpb_lock_read, ZSTR_VAL(table));
            tpb->insertTag(&st, prot ? isc_tpb_protected : isc_tpb_shared);
            FBDEBUG_NOFL("  reserving %s %s %s", ZSTR_VAL(table),
                prot ? "protected" : "shared", write ? "write" : "read");
        } ZEND_HASH_FOREACH_END();
    }

    return tpb.release();
}

Transaction::~Transaction()
{
    FBDEBUG("~Transaction(this=%p)", this);

    if (tra && is_prepared) {
        // Prepared for two-phase commit: leave it in limbo. Releasing the interface
        // while still attached would let the client resolve it, so the database keeps
        // it until after detach.
        dba.keep_in_limbo(tra, dtc_atts);
        tra = nullptr;
    }

    try
    {
        if (tra) {
            tra->rollback(&st);
            tra = nullptr;
        }
    }
    catch (...)
    {
        fbu_report_exception_as_warning(__FILE__, __LINE__);
    }

    if (tra) {
        tra->release();
        tra = nullptr;
    }

}

void Transaction::commit()
{
    get()->commit(&st);
    tra = nullptr;
    is_prepared = false;
}

void Transaction::commit_ret()
{
    get()->commitRetaining(&st);
}

void Transaction::rollback()
{
    get()->rollback(&st);
    tra = nullptr;
    is_prepared = false;
}

void Transaction::rollback_ret()
{
    get()->rollbackRetaining(&st);
}

zend_string* Transaction::get_blob_contents(ISC_QUAD *blob_id)
{
    Blob blob(*this);
    blob.open(blob_id);

    zend_string *ret;
    blob.get_contents(0, &ret);

    try {
        blob.close();
    } catch (...) {
        zend_string_release(ret);
        throw;
    }

    return ret;
}

ISC_QUAD Transaction::create_blob_from_string(zend_string *data)
{
    Blob blob(*this);
    auto id = blob.create();

    try {
        blob.put_contents(ZSTR_LEN(data), ZSTR_VAL(data));
        blob.close();
    } catch (...) {
        // Do not leave a half-written blob to be committed by ~Blob's close()
        if (blob.has_blob()) {
            try { blob.cancel(); } catch (...) {}
        }
        throw;
    }

    return id;
}

ITransaction *Transaction::execute(unsigned len_sql, const char *sql)
{
    // FBDEBUG("Transaction::execute(dba=%p)", dba);

    if (in_dtc) {
        // Prepared first to see the statement type: COMMIT and the like are refused
        IStatement *statement = dba.get()->prepare(&st, get(), len_sql, sql, SQL_DIALECT_CURRENT, 0);
        try {
            execute_statement(statement, NULL, NULL, NULL, NULL);
        } catch (...) {
            statement->release();
            throw;
        }
        statement->free(&st);
        return tra;
    }

    // On a change Firebird has released the old interface already
    auto new_tra = dba.get()->execute(&st, tra, len_sql, sql, SQL_DIALECT_CURRENT, NULL, NULL, NULL, NULL);

    tra = new_tra;

    return tra;
}

IBlob *Transaction::open_blob(ISC_QUAD *blob_id)
{
    const unsigned char bpb[] = {
        isc_bpb_version1,
        isc_bpb_type, 1, isc_bpb_type_stream
    };

    return dba.get()->openBlob(&st, tra, blob_id, sizeof(bpb), bpb);
}

IBlob *Transaction::create_blob(ISC_QUAD *blob_id)
{
    const unsigned char bpb[] = {
        isc_bpb_version1,
        isc_bpb_type, 1, isc_bpb_type_stream
    };

    return dba.get()->createBlob(&st, tra, blob_id, sizeof(bpb), bpb);
}

void Transaction::execute_statement(IStatement *statement,
    IMessageMetadata* input_metadata, void* in_buffer,
    IMessageMetadata* output_metadata, void* out_buffer)
{
    if (in_dtc) check_dtc_statement(statement);

    auto new_tra = statement->execute(&st, tra, input_metadata, in_buffer, output_metadata, out_buffer);

    tra = new_tra;
}

IResultSet *Transaction::open_cursor(IStatement *statement,
    IMessageMetadata* input_metadata, void* in_buffer,
    IMessageMetadata* output_metadata, unsigned flags)
{
    return statement->openCursor(&st, tra, input_metadata, in_buffer, output_metadata, flags);
}

ITransaction *Transaction::get()
{
    FBDEBUG("Transaction::get()=%p", tra);
    if (tra) {
        return tra;
    }
    throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
}

void Transaction::set(ITransaction *new_tra)
{
    if (tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Transaction already started");
    }

    tra = new_tra;
}

void Transaction::finalize(int mode)
{
    if (mode == FBP_TR_COMMIT) {
        commit();
    } else if (mode == (FBP_TR_ROLLBACK | FBP_TR_RETAIN)) {
        rollback_ret();
    } else if (mode == (FBP_TR_COMMIT | FBP_TR_RETAIN)) {
        commit_ret();
    } else {
        rollback();
    }
}

void Transaction::prepare()
{
    get()->prepare(&st, 0, nullptr);
    is_prepared = true;
}

// Ending or restarting one database's part from SQL would commit it outside two-phase
// commit and leave the Dtc with a dead part
void Transaction::check_dtc_statement(IStatement *statement)
{
    switch (statement->getType(&st)) {
        default: break;
        case isc_info_sql_stmt_start_trans:
        case isc_info_sql_stmt_commit:
        case isc_info_sql_stmt_rollback:
            throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
                "SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods");
    }
}

void Transaction::dtc_set(ITransaction *dtc_tra, const Dtc_Attachments_Ptr &atts)
{
    in_dtc = true;
    dtc_atts = atts;
    set(dtc_tra);
    dtc_tra->addRef();
    is_prepared = false;
}

// Dtc committed or rolled back: drop our reference to the finished transaction
void Transaction::dtc_end()
{
    if (tra) {
        tra->release();
        tra = nullptr;
    }
    dtc_atts.reset();
    is_prepared = false;
}

Transaction *Dtc::find_member(const Member &m)
{
    Database *db = fbu_get_database(m.dbh);
    if (!db || !fbu_is_valid_trh(m.dbh, m.trh)) return nullptr;
    return db->get_transaction(m.trh).get();
}

Transaction &Dtc::get_member(const Member &m)
{
    Transaction *tr = find_member(m);
    if (!tr) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
            "Database of a distributed transaction is disconnected");
    }
    return *tr;
}

void Dtc::add(size_t dbh, size_t trh, const firebird_tbuilder *builder)
{
    if (tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Distributed transaction already started");
    }

    for (auto &m: members) {
        if (m.dbh == dbh) {
            throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
                "Database already has a transaction in this Dtc");
        }
    }

    zend_object *clone = nullptr;
    if (builder) {
        zend_object *obj = const_cast<zend_object *>(&builder->std);
        clone = obj->handlers->clone_obj(obj);
    }
    members.push_back({dbh, trh, clone});
}

void Dtc::start()
{
    if (tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Distributed transaction already started");
    }
    if (members.empty()) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce,
            "Nothing to start: create transactions with Dtc::new_transaction() first");
    }

    // addWithTpb() keeps the pointer, not a copy: TPBs must live until start()
    std::vector<XpbBuilderPtr> tpbs;
    auto new_atts = std::make_shared<Dtc_Attachments>();
    IDtcStart *ds = master->getDtc()->startBuilder(&st);
    try {
        for (auto &m: members) {
            Transaction &tr = get_member(m);
            IAttachment *att = tr.get_database().get();
            new_atts->add(att);
            XpbBuilderPtr tpb(tr.build_tpb(m.builder ? get_firebird_tbuilder_from_obj(m.builder) : nullptr));
            if (tpb) {
                ds->addWithTpb(&st, att, tpb->getBufferLength(&st), tpb->getBuffer(&st));
                tpbs.push_back(std::move(tpb));
            } else {
                ds->addAttachment(&st, att);
            }
        }
        // Disposes ds on success
        tra = ds->start(&st);
    } catch (...) {
        ds->dispose();
        throw;
    }

    atts = std::move(new_atts);
    is_prepared = false;
    for (auto &m: members) get_member(m).dtc_set(tra, atts);
}

void Dtc::end_members()
{
    for (auto &m: members) {
        if (auto tr = find_member(m)) tr->dtc_end();
    }
}

void Dtc::finalize(int mode)
{
    if (!tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
    }

    if (mode == (FBP_TR_COMMIT | FBP_TR_RETAIN)) {
        tra->commitRetaining(&st);
        return;
    }
    if (mode == (FBP_TR_ROLLBACK | FBP_TR_RETAIN)) {
        tra->rollbackRetaining(&st);
        return;
    }

    // Success releases our reference
    if (mode == FBP_TR_COMMIT) {
        tra->commit(&st);
    } else {
        tra->rollback(&st);
    }
    tra = nullptr;
    is_prepared = false;
    end_members();
}

void Dtc::prepare()
{
    if (!tra) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
    }

    // No message: Firebird writes the participants (host, databases, transaction ids)
    // to RDB$TRANSACTIONS, which gfix needs to resolve a limbo transaction
    tra->prepare(&st, 0, nullptr);
    is_prepared = true;

    for (auto &m: members) {
        if (auto tr = find_member(m)) tr->dtc_prepared();
    }
}

// Prepared: members keep their references, each moved to its database's limbo list
// and released after detach. Otherwise rolled back.
Dtc::~Dtc()
{
    FBDEBUG("~Dtc(this=%p)", this);

    for (auto &m: members) {
        if (m.builder) OBJ_RELEASE(m.builder);
    }

    if (tra && !is_prepared) {
        try {
            tra->rollback(&st);
            tra = nullptr;
        } catch (...) {
            fbu_report_exception_as_warning(__FILE__, __LINE__);
        }
    }

    if (tra) {
        tra->release();
        tra = nullptr;
    }

    if (!is_prepared) {
        try {
            end_members();
        } catch (...) {
            fbu_report_exception_as_warning(__FILE__, __LINE__);
        }
    }
}

}// namespace
