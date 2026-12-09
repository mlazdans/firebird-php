#include <climits>
#include <string>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./batch.hpp"
#include "./database.hpp"
#include "./statement.hpp"
#include "../firebird_php.hpp"
#include "../firebird_utils.h"

using namespace Firebird;

constexpr uint8_t fbp_batch_tags[] {
    IBatch::TAG_MULTIERROR, IBatch::TAG_RECORD_COUNTS, IBatch::TAG_BUFFER_BYTES_SIZE, IBatch::TAG_DETAILED_ERRORS
};
constexpr const char *fbp_batch_names[] {
    "multi_error", "record_counts", "buffer_bytes_size", "detailed_errors"
};
constexpr uint32_t fbp_batch_ztypes[] {
    MAY_BE_BOOL, MAY_BE_BOOL, MAY_BE_LONG, MAY_BE_LONG
};
firebird_xpb_zmap fbp_batch_zmap XPB_ZMAP_INIT(
    fbp_batch_tags,
    fbp_batch_names,
    fbp_batch_ztypes
);

namespace FBP {

namespace {

// Blob arguments of a batch row get their batch blob IDs while binding, but reach the
// batch only in send(), after every row is bound: a bad row leaves nothing behind
struct Batch_Blob_Binder: Blob_Binder {
    struct Pending {
        ISC_QUAD id;
        zend_string *str;       // Added as data, or
        ISC_QUAD existing;      // registered when str is null
    };

    IBatch *batch;
    ThrowStatusWrapper &st;
    Batch_Blob_Stats &stats;
    std::vector<Pending> pending;

    Batch_Blob_Binder(IBatch *batch, ThrowStatusWrapper &st, Batch_Blob_Stats &stats)
        : batch(batch), st(st), stats(stats) {}

    ~Batch_Blob_Binder()
    {
        for (auto &p: pending) {
            if (p.str) zend_string_release(p.str);
        }
    }

    // Unique until the batch is executed or cancelled; 0 would mean no blob
    ISC_QUAD next_id()
    {
        ISC_QUAD id;
        stats.last_id++;
        id.gds_quad_high = static_cast<ISC_LONG>(stats.last_id >> 32);
        id.gds_quad_low = static_cast<ISC_ULONG>(stats.last_id);
        return id;
    }

    ISC_QUAD from_id(const ISC_QUAD &existing) override
    {
        pending.push_back({next_id(), nullptr, existing});
        return pending.back().id;
    }

    ISC_QUAD from_string(zend_string *s) override
    {
        if (ZSTR_LEN(s) > UINT_MAX) {
            throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce, "Blob too large for a batch");
        }
        pending.push_back({next_id(), nullptr, {}});
        pending.back().str = zend_string_copy(s);
        return pending.back().id;
    }

    void send()
    {
        for (auto &p: pending) {
            if (!p.str) {
                batch->registerBlob(&st, &p.existing, &p.id);
                continue;
            }

            batch->addBlob(&st, static_cast<unsigned>(ZSTR_LEN(p.str)), ZSTR_VAL(p.str), &p.id, 0, nullptr);

            // As stored in the batch blob buffer: id, length and BPB length header, then data,
            // padded to the alignment (known to the client after the first addBlob)
            if (!stats.align) stats.align = batch->getBlobAlignment(&st);
            const uint64_t size = sizeof(ISC_QUAD) + 2 * sizeof(uint32_t) + ZSTR_LEN(p.str);
            stats.count++;
            stats.bytes += (size + stats.align - 1) / stats.align * stats.align;
        }
    }
};

} // anonymous namespace

Batch::Batch(Database &dba, size_t sth)
    : dba{dba}, sth{sth}
{
}

Statement &Batch::get_statement()
{
    if (!dba.has_statement(sth)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Statement of this batch has been freed");
    }
    return *dba.get_statement(sth);
}

IBatch *Batch::get()
{
    if (batch) return batch;
    throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Batch has been freed");
}

void Batch::create(zval *args)
{
    auto &stmt = get_statement();
    auto meta = stmt.get_input_metadata();

    XpbBuilderPtr pb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::BATCH, nullptr, 0));
    if (args) {
        fbu_xpb_insert_object(pb.get(), args, FireBird_Batch_Args_ce, &fbp_batch_zmap);
    }
    // Blob arguments are added with addBlob()/registerBlob() under IDs we choose,
    // so they can be sent after all rows of an add() are bound
    if (stmt.has_blob_input()) {
        pb->insertInt(&st, IBatch::TAG_BLOB_POLICY, IBatch::BLOB_ID_USER);
    }

    msg_len = meta->getMessageLength(&st);
    aligned_len = meta->getAlignedLength(&st);

    batch = stmt.get()->createBatch(&st, meta, pb->getBufferLength(&st), pb->getBuffer(&st));
}

// Each element of row_list is an array of one row's values. All rows are bound before
// any is added, so a bad value adds none of them.
void Batch::add(zval *row_list, unsigned int num_rows)
{
    auto &stmt = get_statement();
    auto b = get();

    if (!num_rows) return;

    rows.assign(static_cast<size_t>(aligned_len) * num_rows, 0);
    Batch_Blob_Binder blobs(b, st, blob_stats);
    std::vector<zval> values;

    for (unsigned int i = 0; i < num_rows; i++) {
        zval *row = &row_list[i];
        ZVAL_DEREF(row);

        if (Z_TYPE_P(row) != IS_ARRAY) {
            throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce,
                "Row " + std::to_string(i) + ": array expected, " + zend_zval_type_name(row) + " given");
        }

        values.clear();
        zval *val;
        ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(row), val) {
            values.push_back(*val);
        } ZEND_HASH_FOREACH_END();

        try {
            stmt.bind_row(rows.data() + static_cast<size_t>(aligned_len) * i,
                values.data(), static_cast<unsigned>(values.size()), blobs);
        } catch (const Php_Firebird_Exception &e) {
            if (num_rows == 1) throw;
            throw Php_Firebird_Exception(e.ce, "Row " + std::to_string(i) + ": " + e.what());
        }
    }

    blobs.send();
    b->add(&st, num_rows, rows.data());
    pending_bytes += rows.size();
    total_bytes += rows.size();
}

void Batch::execute(size_t trh, zval *result)
{
    auto &tra = *dba.get_transaction(trh);
    if (!tra.is_active()) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_trans_handle);
    }
    get_statement();

    // The batch is empty afterwards, also when execute fails: for some errors
    // (e.g. unknown blob ID) Firebird keeps the batch filled, so cancel it here
    pending_bytes = 0;
    blob_stats.count = blob_stats.bytes = 0;
    IBatchCompletionState *cs;
    try {
        cs = get()->execute(&st, tra.get());
    } catch (...) {
        try {
            get()->cancel(&st);
        } catch (...) {
        }
        throw;
    }
    zval counts, errors;
    array_init(&counts);
    array_init(&errors);

    try {
        unsigned size = cs->getSize(&st);
        for (unsigned i = 0; i < size; i++) {
            add_next_index_long(&counts, cs->getState(&st, i));
        }

        for (unsigned pos = cs->findError(&st, 0); pos != IBatchCompletionState::NO_MORE_ERRORS;
            pos = cs->findError(&st, pos + 1))
        {
            ScopedStatus row_status;
            cs->getStatus(&st, &row_status, pos);

            zval ex;
            fbu_server_exception_from_status(&ex, &row_status, __FILE__, __LINE__);
            add_index_zval(&errors, pos, &ex);
        }
    } catch (...) {
        cs->dispose();
        zval_ptr_dtor(&counts);
        zval_ptr_dtor(&errors);
        throw;
    }
    cs->dispose();

    auto ce = FireBird_Batch_Result_ce;
    zend_update_property(ce, Z_OBJ_P(result), "counts", sizeof("counts") - 1, &counts);
    zend_update_property(ce, Z_OBJ_P(result), "errors", sizeof("errors") - 1, &errors);
    zval_ptr_dtor(&counts);
    zval_ptr_dtor(&errors);
}

void Batch::cancel()
{
    get()->cancel(&st);
    pending_bytes = 0;
    blob_stats.count = blob_stats.bytes = 0;
}

Batch::~Batch()
{
    FBDEBUG("~Batch(this=%p)", this);

    if (!batch) return;

    // close() fails once the statement is gone; release() alone is fine then
    if (!dba.has_statement(sth)) {
        batch->release();
        batch = nullptr;
        return;
    }

    try {
        batch->close(&st);
        batch = nullptr;
    } catch (...) {
        fbu_report_exception_as_warning(__FILE__, __LINE__);
    }

    if (batch) {
        batch->release();
        batch = nullptr;
    }
}

} // namespace
