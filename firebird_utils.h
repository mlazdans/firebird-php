#pragma once

#include "fbp/base.hpp"
#include "fbp/blob.hpp"
#include "fbp/statement.hpp"

// Firebird ISC_TIME sub-second unit is 1/10000 s (0..9999); PHP DateTime counts microseconds
#define FB_FRACTIONS_TO_USEC(f) ((unsigned)(f) * 100)
#define FB_USEC_TO_FRACTIONS(u) ((unsigned)(u) / 100)

namespace FBP { class Database; class Dtc; }
FBP::Database *fbu_get_database(size_t dbh);
// Throws when dbh is not a connected database
FBP::Database &fbu_db(size_t dbh);

// Ends a try block: turns the C++ exception into a pending PHP exception, then runs on_fail
#define FBU_CATCH(on_fail) \
    catch (...) { fbu_handle_exception(__FILE__, __LINE__); on_fail; }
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

}
