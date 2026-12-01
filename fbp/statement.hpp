#pragma once

#include <map>
#include <string>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./database.hpp"
#include "./transaction.hpp"
#include "../firebird_php.hpp"

// Fetch flags, set from PHP via set_fetch_flags()
#define FBP_FETCH_BLOB_TEXT      (1<<0)
#define FBP_FETCH_DATETIME_TICKS (1<<1)
#define FBP_FETCH_PUBLIC         (FBP_FETCH_BLOB_TEXT | FBP_FETCH_DATETIME_TICKS)

// Firebird's own ticks (NoThrowTimeStamp::timeStampToTicks): 1/10000 s since 0001-01-01
#define FBP_TICKS_PER_SECOND ISC_TIME_SECONDS_PRECISION
#define FBP_TICKS_PER_DAY    (86400LL * FBP_TICKS_PER_SECOND)
#define FBP_TICKS_MIN_DATE   (-678575) // 0001-01-01 as ISC_DATE
#define FBP_TICKS_MAX_DATE   2973483   // 9999-12-31 as ISC_DATE
#define FBP_ZONE_OFFSET_0    1439      // +00:00: Firebird stores offset zones as minutes + 1439

// Row shape, chosen by the fetch method
enum fbp_row_shape {
    FBP_ROW_INDEXED,
    FBP_ROW_HASHED,
};

// Scrollable_Cursor fetch directions
enum fbp_scroll_direction {
    FBP_SCROLL_NEXT,
    FBP_SCROLL_PRIOR,
    FBP_SCROLL_FIRST,
    FBP_SCROLL_LAST,
    FBP_SCROLL_ABSOLUTE,
    FBP_SCROLL_RELATIVE,
};

extern "C" {
typedef struct firebird_var {
    const char *field;
    const char *alias;
    const char *relation;
    unsigned int type;
    int subtype;
    unsigned int length;
    int scale;
    int is_nullable;
    unsigned int offset;
    unsigned int null_offset;
} firebird_var;

typedef struct firebird_stmt_info {
    unsigned char statement_type;
    const char *sql;
    unsigned int sql_len;

    const char *name;

    unsigned int in_vars_count, out_vars_count;
} firebird_stmt_info;

typedef struct firebird_stmt {
    size_t dbh;
    size_t sth;
    zend_object *executed_tra;
    int fetch_flags;
    zend_object std;
} firebird_stmt;

fbp_declare_object_accessor(firebird_stmt);

typedef struct firebird_vary {
    unsigned short vary_length;
    unsigned char vary_string[1];
} firebird_vary;

int FireBird_Statement___construct(zval *self, zval *database);
int FireBird_Statement_prepare(zval *self, zval *transaction, zend_string *sql);
int FireBird_Statement_execute(zval *self, zval *transaction, zval *bind_args, uint32_t num_bind_args);
void FireBird_Statement_fetch(zval *self, fbp_row_shape shape, zval *return_value);
void register_FireBird_Statement_object_handlers();
int FireBird_Scrollable_Cursor_prepare(zval *self, zval *database, zval *transaction, zend_string *sql);
void register_FireBird_Scrollable_Cursor_object_handlers();

}

using namespace Firebird;

namespace FBP {

class Database;
class Transaction;

// Where blob arguments go: execute() writes them in a transaction, a batch adds them to itself
struct Blob_Binder {
    virtual ~Blob_Binder() = default;
    virtual ISC_QUAD from_id(const ISC_QUAD &id) = 0;
    virtual ISC_QUAD from_string(zend_string *s) = 0;
};

class Statement: Base
{
    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;
private:
    Database &dba;
    size_t executed_trh = 0;
    IStatement *stmt = nullptr;
    IResultSet *cursor = nullptr;
    IMessageMetadata *input_metadata = nullptr, *output_metadata = nullptr;
    unsigned char *in_buffer = nullptr, *out_buffer = nullptr;
    HashTable *ht_aliases = nullptr, *ht_ind = nullptr;
    firebird_stmt_info info = {};
    std::vector<firebird_var> in_vars;
    std::vector<firebird_var> out_vars;

    void insert_alias(const char *alias);
    void alloc_ht_aliases();
    void alloc_ht_ind();
    bool is_executed = false, cursor_exhausted = false, scrollable = false, scroll_fetched = false;
    bool has_cursor = false;

    void bind_datetime(zval *b_var, unsigned argn, const firebird_var &var,
        unsigned char *sqldata, const char *type_named);

    // One DateTime per zone, updated for each date/time cell and cloned for the
    // value returned. Keyed by Firebird zone id (0..65535); negative keys are ours.
    static constexpr int32_t ZONE_UTC = -1; // zone-less types are always UTC, never date.timezone
    std::map<int32_t, zend_object*> date_scratch;
    // UTC DateTimeZone for parsing strings bound to zone-less types; built on first use
    zval utc_tz = {};
    zval *get_utc_tz();
    zend_object *date_scratch_for(int32_t zone_id, const char *zone);
    void make_date_obj(zval *val, unsigned type, unsigned y, unsigned mo, unsigned d,
        unsigned h, unsigned mi, unsigned sec, unsigned frac, int32_t zone_id, const char *zone, int64_t epoch);

    void open_cursor(Transaction &tra);
    void free_cursor();
    Transaction &get_executed_transaction();
public:
    unsigned int in_buffer_size = 0, out_buffer_size = 0;

    Statement(Database &dba);
    ~Statement();
    void prepare(size_t trh, unsigned int len_sql, const char *sql);
    void bind(size_t trh, zval *b_vars, unsigned int num_bind_args);
    void bind_row(unsigned char *buf, zval *b_vars, unsigned int num_bind_args, Blob_Binder &blobs);
    IMessageMetadata *get_input_metadata();
    bool has_blob_input();
    void close_cursor();
    int fetch_next();
    void output_buffer_to_array(fbp_row_shape shape, int flags, HashTable **hash);
    int var_zval(zval *val, unsigned int index, int flags);
    void execute(size_t trh);
    const firebird_stmt_info *get_info();
    IStatement *get();
    IResultSet *get_open_cursor();

    void set_scrollable();
    int fetch_scroll(fbp_scroll_direction direction, int position);
    bool is_bof();
    bool is_eof();
    ISC_INT64 record_count();
    void get_statistics(zval *stats);
    void get_plan(bool detailed, zval *plan);
    void set_timeout(unsigned ms);
    void set_name(const char *name);
    unsigned get_timeout();
    void get_var_info(int in, zend_long index, zval *var_info);
};

}
