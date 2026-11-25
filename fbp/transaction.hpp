#pragma once

#include <vector>
#include <memory>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./statement.hpp"
#include "../firebird_php.hpp"

#define TRANS_ID_SIZE 7

extern "C" {

// Same values as MON$TRANSACTIONS.MON$ISOLATION_MODE
enum fbp_isolation_mode {
    FBP_ISOLATION_CONSISTENCY = 0,          // consistency (snapshot table stability)
    FBP_ISOLATION_CONCURRENCY = 1,          // concurrency (snapshot)
    FBP_ISOLATION_RC_REC_VERSION = 2,       // read committed record version
    FBP_ISOLATION_RC_NO_REC_VERSION = 3,    // read committed no record version
    FBP_ISOLATION_RC_READ_CONSISTENCY = 4   // read committed read consistency
};

// RESERVING ... FOR [SHARED | PROTECTED] {READ | WRITE}
enum fbp_reserve_mode {
    FBP_RESERVE_SHARED_READ = 0,
    FBP_RESERVE_PROTECTED_READ = 1,
    FBP_RESERVE_SHARED_WRITE = 2,
    FBP_RESERVE_PROTECTED_WRITE = 3
};

typedef struct firebird_tbuilder {
    char read_only, ignore_limbo, auto_commit, no_auto_undo;

    fbp_isolation_mode isolation_mode;
    ISC_SHORT lock_timeout;
    ISC_INT64 snapshot_at_number;

    // Table name => fbp_reserve_mode, NULL when none
    HashTable *reserving;

    zend_object std;
} firebird_tbuilder;

typedef struct firebird_trans_info {
    ISC_INT64 id;
} firebird_trans_info;

}

using namespace Firebird;

#define FBP_TR_ROLLBACK 1
#define FBP_TR_COMMIT   2
#define FBP_TR_RETAIN   4

namespace FBP {

class Database;
class Statement;
class Blob;

// Firebird's distributed transaction points to its participants' attachments without
// holding them: releasing it after a participant detached touches freed memory. Every
// holder of a reference to it also holds this, and releases the transaction first.
class Dtc_Attachments
{
    Dtc_Attachments(const Dtc_Attachments&) = delete;
    Dtc_Attachments& operator=(const Dtc_Attachments&) = delete;
    std::vector<IAttachment*> atts;
public:
    Dtc_Attachments() = default;
    ~Dtc_Attachments() { for (auto att: atts) att->release(); }
    void add(IAttachment *att) { atts.push_back(att); att->addRef(); }
};
using Dtc_Attachments_Ptr = std::shared_ptr<Dtc_Attachments>;

class Transaction: Base
{
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;
private:
    Database &dba;
    ITransaction *tra = nullptr;
    firebird_trans_info info = {0};
    bool is_prepared = false;
    bool in_dtc = false;
    // Destroyed after the destructor body has released tra
    Dtc_Attachments_Ptr dtc_atts;
    void check_dtc_statement(IStatement *statement);
public:
    Transaction(Database &dba);
    ~Transaction();
    ITransaction *get();
    Database &get_database() { return dba; }
    // Started and not yet committed, rolled back or prepared for two-phase commit
    bool is_active() const { return tra && !is_prepared; }
    void set(ITransaction *tra);
    void start(const firebird_tbuilder *builder);
    void query_info();
    IXpbBuilder *build_tpb(const firebird_tbuilder *builder);
    void commit();
    void commit_ret();
    void rollback();
    void rollback_ret();
    const firebird_trans_info *get_info();

    ITransaction *execute(unsigned len_sql, const char *sql);
    IBlob *open_blob(ISC_QUAD *blob_id);
    IBlob *create_blob(ISC_QUAD *blob_id);
    ISC_QUAD create_blob_from_string(zend_string *data);
    zend_string *get_blob_contents(ISC_QUAD *blob_id);

    void execute_statement(IStatement *statement,
        IMessageMetadata* input_metadata, void* in_buffer,
        IMessageMetadata* output_metadata, void* out_buffer);
    IResultSet *open_cursor(IStatement *statement,
        IMessageMetadata* input_metadata, void* in_buffer,
        IMessageMetadata* output_metadata, unsigned flags = 0);

    void finalize(int mode);
    void prepare();

    // Part of a Dtc: tra is shared, Dtc commits, rolls back and prepares it
    void dtc_set(ITransaction *dtc_tra, const Dtc_Attachments_Ptr &atts);
    void dtc_prepared() { is_prepared = true; }
    void dtc_end();
};

// Distributed transaction coordinator. Members are Transactions in their databases'
// handle lists, looked up by handle: a member whose database is gone is skipped.
class Dtc: Base
{
    Dtc(const Dtc&) = delete;
    Dtc& operator=(const Dtc&) = delete;
private:
    struct Member {
        size_t dbh, trh;
        // Owned clone of the caller's Transaction_Builder, or NULL
        zend_object *builder;
    };
    std::vector<Member> members;
    // Destroyed after the destructor body has released tra
    Dtc_Attachments_Ptr atts;
    ITransaction *tra = nullptr;
    bool is_prepared = false;
    Transaction *find_member(const Member &m);
    Transaction &get_member(const Member &m);
    void end_members();
public:
    Dtc() = default;
    ~Dtc();
    void add(size_t dbh, size_t trh, const firebird_tbuilder *builder);
    void start();
    void finalize(int mode);
    void prepare();
};

} // namespace

extern "C"
{
#include "zend_exceptions.h"

typedef struct firebird_trans {
    size_t dbh;
    size_t trh;

    zend_object std;
} firebird_trans;

typedef struct firebird_teb {
    isc_db_handle *db_handle;
    int tpb_len;
    char *tpb;
} firebird_teb;

fbp_declare_object_accessor(firebird_tbuilder);
fbp_declare_object_accessor(firebird_trans);

int FireBird_Transaction___construct(zval *self, zval *database);
int FireBird_Transaction_start(zval *self, zval *builder);
void register_FireBird_Transaction_object_handlers();
void register_FireBird_Transaction_Builder_object_handlers();
void register_FireBird_Dtc_object_handlers();
void register_FireBird_Distributed_Transaction_object_handlers();

}
