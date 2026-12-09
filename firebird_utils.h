#pragma once

#include "fbp/base.hpp"
#include "fbp/blob.hpp"
#include "fbp/statement.hpp"

// Firebird ISC_TIME sub-second unit is 1/10000 s (0..9999); PHP DateTime counts microseconds
#define FB_FRACTIONS_TO_USEC(f) ((unsigned)(f) * 100)
#define FB_USEC_TO_FRACTIONS(u) ((unsigned)(u) / 100)

namespace FBP { class Database; class Dtc; }
FBP::Database *fbu_get_database(size_t dbh);
const char *fbu_read_required_string_prop(zend_class_entry *ce, zval *obj, const char *name);
void fbu_xpb_insert_object(Firebird::IXpbBuilder* xpb, zval *obj, zend_class_entry *ce,
    const firebird_xpb_zmap *xpb_zmap);
void fbu_server_exception_from_status(zval *ex, Firebird::IStatus *status, const char *file, size_t line);

extern "C" {

void fbu_handle_exception(const char *file, size_t line);
// Throws ce (Fb_Exception or a subclass) from PHP glue code
void fbu_throw(zend_class_entry *ce, const char *file, size_t line, const char *format, ...)
    ZEND_ATTRIBUTE_FORMAT(printf, 4, 5);
#define FBU_THROW(ce, ...) fbu_throw(ce, __FILE__, __LINE__, __VA_ARGS__)
void fbu_report_exception_as_warning(const char *file, size_t line);

#include <ibase.h>

unsigned fbu_get_client_version(void);

const char* fbu_get_sql_type_name(firebird_var *var, char *buf, size_t buf_size);

bool fbu_is_enum_case(zend_object *e, const char *name);

int fbu_is_valid_dbh(size_t dbh);
int fbu_is_valid_svh(size_t svh);
int fbu_is_valid_trh(size_t dbh, size_t trh);
int fbu_is_valid_sth(size_t dbh, size_t sth);
int fbu_is_valid_blh(size_t dbh, size_t blh);
int fbu_is_valid_bah(size_t dbh, size_t bah);
int fbu_is_valid_evh(size_t dbh, size_t evh);

int fbu_database_init(size_t *dbh);
int fbu_database_free(size_t dbh);
void fbu_database_free_all(void);
int fbu_database_pconnect(size_t *dbh, zval *args);
bool fbu_database_is_persistent(size_t dbh);
int fbu_database_drop(size_t dbh);
int fbu_database_disconnect(size_t dbh);
int fbu_database_ping(size_t dbh, bool *alive);
int fbu_database_connect(size_t dbh, zval *args);
int fbu_database_create(size_t dbh, zval *args);
int fbu_database_execute_create(size_t dbh, unsigned int len_sql, const char *sql);
int fbu_database_get_info(size_t dbh, zval *db_info);

int fbu_transaction_init(size_t dbh, size_t *trh);
int fbu_transaction_reconnect(size_t dbh, ISC_ULONG id, size_t *trh);
int fbu_transaction_get_limbo(size_t dbh, zval *tr_arr, zend_long max_count);
int fbu_transaction_get_info(size_t dbh, size_t trh, zval *tr_info);
int fbu_transaction_start(size_t dbh, size_t trh, const firebird_tbuilder *builder);
int fbu_transaction_free(size_t dbh, size_t trh);
int fbu_transaction_finalize(size_t dbh, size_t trh, int mode);
int fbu_transaction_execute(size_t dbh, size_t trh, size_t len_sql, const char *sql);
int fbu_transaction_prepare(size_t dbh, size_t trh);

int fbu_dtc_init(FBP::Dtc **dtc);
void fbu_dtc_free(FBP::Dtc *dtc);
int fbu_dtc_add(FBP::Dtc *dtc, size_t dbh, size_t trh, const firebird_tbuilder *builder);
int fbu_dtc_start(FBP::Dtc *dtc);
int fbu_dtc_finalize(FBP::Dtc *dtc, int mode);
int fbu_dtc_prepare(FBP::Dtc *dtc);

int fbu_statement_init(size_t dbh, size_t *sth);
int fbu_statement_get_info(size_t dbh, size_t sth, const firebird_stmt_info **info);
int fbu_statement_free(size_t dbh, size_t sth);
int fbu_statement_prepare(size_t dbh, size_t sth, size_t trh, unsigned len_sql, const char *sql);
int fbu_statement_bind(size_t dbh, size_t sth, size_t trh, zval *b_vars, unsigned int num_bind_args);
int fbu_statement_fetch_next(size_t dbh, size_t sth, int *istatus);
int fbu_statement_output_buffer_to_array(size_t dbh, size_t sth, fbp_row_shape shape, int flags, HashTable **ht);
int fbu_statement_execute(size_t dbh, size_t sth, size_t trh);
int fbu_statement_close_cursor(size_t dbh, size_t sth);
int fbu_statement_set_scrollable(size_t dbh, size_t sth);
int fbu_statement_fetch_scroll(size_t dbh, size_t sth, fbp_scroll_direction direction, int position, int *istatus);
int fbu_statement_is_bof(size_t dbh, size_t sth, bool *result);
int fbu_statement_is_eof(size_t dbh, size_t sth, bool *result);
int fbu_statement_record_count(size_t dbh, size_t sth, ISC_INT64 *count);
int fbu_statement_get_statistics(size_t dbh, size_t sth, zval *stats);
int fbu_statement_get_plan(size_t dbh, size_t sth, bool detailed, zval *plan);
int fbu_statement_set_timeout(size_t dbh, size_t sth, unsigned ms);
int fbu_statement_set_name(size_t dbh, size_t sth, const char *name);
int fbu_statement_get_timeout(size_t dbh, size_t sth, unsigned *ms);
int fbu_statement_get_var_info(size_t dbh, size_t sth, int in, zend_long index, zval *var_info);

int fbu_batch_init(size_t dbh, size_t sth, zval *args, size_t *bah);
int fbu_batch_free(size_t dbh, size_t bah);
int fbu_batch_add(size_t dbh, size_t bah, zval *rows, unsigned int num_rows);
int fbu_batch_get_stats(size_t dbh, size_t bah, uint64_t *pending, uint64_t *total, uint64_t *blob_count, uint64_t *blob_bytes);
int fbu_batch_execute(size_t dbh, size_t bah, size_t trh, zval *result);
int fbu_batch_cancel(size_t dbh, size_t bah);

int fbu_event_init(size_t dbh, zend_string *name, zend_object *obj, size_t *evh);
int fbu_event_free(size_t dbh, size_t evh);
ISC_ULONG fbu_event_take(size_t dbh, size_t evh);
int fbu_events_poll(size_t dbh, zval *hits);
int fbu_events_wait(size_t dbh, zend_long timeout_ms, int *has_events);

int fbu_blob_init(size_t dbh, size_t trh, size_t *blh);
int fbu_blob_get_info(size_t dbh, size_t blh, const firebird_blob_info **info);
int fbu_blob_free(size_t dbh, size_t blh);
int fbu_blob_open(size_t dbh, size_t blh, ISC_QUAD *bl_id);
int fbu_blob_create(size_t dbh, size_t blh);
int fbu_blob_close(size_t dbh, size_t blh);
int fbu_blob_cancel(size_t dbh, size_t blh);
int fbu_blob_get(size_t dbh, size_t blh, int64_t max_len, zend_string **buf);
int fbu_blob_put(size_t dbh, size_t blh, size_t buf_size, const char *buf);
int fbu_blob_seek(size_t dbh, size_t blh, int mode, int offset, int *new_offset);

int fbu_service_init(size_t *svh);
int fbu_service_get_db_info(size_t svh, zval *server_db_info);
int fbu_service_free(size_t svh);
int fbu_service_disconnect(size_t svh);
int fbu_service_connect(size_t svh, zval *args);
int fbu_service_get_server_info(size_t svh, zval *Server_Info);
int fbu_service_backup(size_t svh, zend_string *dbname, zend_string *bkp_file, php_stream *out,
    zend_long options, zend_fcall_info *fci, zend_fcall_info_cache *fcc);
int fbu_service_restore(size_t svh, zend_string *bkp_file, php_stream *in, zend_string *dbname,
    zend_long options, zend_fcall_info *fci, zend_fcall_info_cache *fcc);
int fbu_service_shutdown(size_t svh, zend_string *dbname, zend_object *method, zend_object *mode, zend_long timeout);
int fbu_service_online(size_t svh, zend_string *dbname, zend_object *mode);
int fbu_service_set_page_buffers(size_t svh, zend_string *dbname, zend_long buffers);
int fbu_service_set_sweep_interval(size_t svh, zend_string *dbname, zend_long interval);
int fbu_service_set_write_mode(size_t svh, zend_string *dbname, zend_object *mode);
int fbu_service_set_access_mode(size_t svh, zend_string *dbname, zend_object *mode);
int fbu_service_sweep(size_t svh, zend_string *dbname);
int fbu_service_get_server_log(size_t svh, php_stream *out, zend_fcall_info *fci, zend_fcall_info_cache *fcc);

}
