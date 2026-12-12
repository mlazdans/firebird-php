#pragma once

#include <string>
#include <vector>
#include <memory>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./handle_list.hpp"
#include "./transaction.hpp"
#include "../firebird_php.hpp"

using namespace Firebird;

namespace FBP {

class Transaction;
class Statement;
class Blob;
class Batch;
class Event;
struct Event_Signal;
class Dtc_Attachments;
using Dtc_Attachments_Ptr = std::shared_ptr<Dtc_Attachments>;

class Database: Base {
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
private:
    IAttachment *att = nullptr;
    Handle_List<Transaction> tr_list;
    Handle_List<Statement> st_list;
    Handle_List<Blob> bl_list;
    Handle_List<Batch> ba_list;
    Handle_List<Event> ev_list;
    std::shared_ptr<Event_Signal> ev_sig;
    std::vector<std::pair<ITransaction*, Dtc_Attachments_Ptr>> limbo_list;
    std::string pool_key; // Non-empty for persistent connections
    void free_handles();
    void check_no_active_transactions(const char *action);
    void release_limbo();
public:
    void keep_in_limbo(ITransaction *tra, const Dtc_Attachments_Ptr &dtc_atts);
    std::unique_ptr<Transaction> &get_transaction(size_t trh);
    std::unique_ptr<Statement> &get_statement(size_t sth);
    std::unique_ptr<Blob> &get_blob(size_t blh);
    std::unique_ptr<Batch> &get_batch(size_t bah);
    bool has_statement(size_t sth);
    bool has_transaction(size_t trh) { return tr_list.is_valid(trh); }
    bool has_blob(size_t blh) { return bl_list.is_valid(blh); }
    bool has_batch(size_t bah) { return ba_list.is_valid(bah); }
    Database();
    ~Database();
    IAttachment *get();
    void connect(zval *args);
    static std::string make_pool_key(zval *args);
    void set_pool_key(std::string key) { pool_key = std::move(key); }
    const std::string &get_pool_key() const { return pool_key; }
    bool is_persistent() const { return !pool_key.empty(); }
    bool reset();
    void abandon();
    void create(zval *args);
    void disconnect();
    bool ping();
    void drop();
    void execute_create(unsigned int len_sql, const char *sql);

    size_t transaction_init();
    size_t transaction_reconnect(ISC_ULONG tr_id);
    size_t statement_init();
    size_t blob_init(size_t trh);
    size_t batch_init(size_t sth, zval *args);
    void transaction_free(size_t trh);
    void statement_free(size_t sth);
    void blob_free(size_t blh);
    void batch_free(size_t bah);

    size_t event_init(zend_string *name, zend_object *obj);
    std::unique_ptr<Event> &get_event(size_t evh);
    bool has_event(size_t evh);
    void event_free(size_t evh);
    std::vector<size_t> events_poll();
    bool events_wait(zend_long timeout_ms);

    void get_info(zval *db_info);
    void get_limbo_transactions(zval *tr_arr, zend_long max_count);
};

} // namespace

extern "C" {

extern firebird_xpb_zmap fbp_database_create_zmap;
extern firebird_xpb_zmap fbp_database_connect_zmap;

typedef struct firebird_db {
    size_t dbh;

    zend_object std;
} firebird_db;

fbp_declare_object_accessor(firebird_db);

void register_FireBird_Database_object_handlers();
void FireBird_Database_free_all();

}