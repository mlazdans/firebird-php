#ifndef FIREBIRD_PHP_H
#define FIREBIRD_PHP_H

#include <cstddef>
#include <vector>
#include <memory>

#include "fbp/handle_list.hpp"

#define PHP_FIREBIRD_VER_MAJOR 0
#define PHP_FIREBIRD_VER_MINOR 2
#define PHP_FIREBIRD_VER_REV 0
#define PHP_FIREBIRD_VER_PRE "-alpha"

#define TO_STRING_(x) #x
#define TO_STRING(x) TO_STRING_(x)

// Keep two digit style similar to FB_API_VER
#define PHP_FIREBIRD_VER PHP_FIREBIRD_VER_MAJOR * 10 + PHP_FIREBIRD_VER_MINOR
#define PHP_FIREBIRD_VER_STR \
  TO_STRING(PHP_FIREBIRD_VER_MAJOR) "." \
  TO_STRING(PHP_FIREBIRD_VER_MINOR) "." \
  TO_STRING(PHP_FIREBIRD_VER_REV) \
  PHP_FIREBIRD_VER_PRE

#define METADATALENGTH 63*4
// #define TPB_MAX_SIZE (32)


namespace FBP {
    class Database;
    class Service;
}

extern "C" {

#include "php.h"

extern zend_module_entry firebird_module_entry;
#define phpext_firebird_ptr &firebird_module_entry


#ifdef PHP_WIN32
// Case switch, because of troubles on Windows and PHP 8.0
#if PHP_VERSION_ID < 80000
   #define LL_MASK "I64"
#else
   #define LL_MASK "ll"
#endif
#define LL_LIT(lit) lit ## I64
typedef void (__stdcall *info_func_t)(char*);
#else
#define LL_MASK "ll"
#define LL_LIT(lit) lit ## ll
typedef void (*info_func_t)(char*);
#endif

PHP_MINIT_FUNCTION(firebird);
PHP_RINIT_FUNCTION(firebird);
PHP_MSHUTDOWN_FUNCTION(firebird);
PHP_RSHUTDOWN_FUNCTION(firebird);
PHP_MINFO_FUNCTION(firebird);

ZEND_BEGIN_MODULE_GLOBALS(firebird)
    // ISC_STATUS_ARRAY status;
    bool debug;
    FBP::Handle_List<FBP::Database> db_list;
    FBP::Handle_List<FBP::Service> sv_list;
    std::vector<std::unique_ptr<FBP::Database>> db_pool; // Idle persistent, most recent last
    size_t db_persistent_count; // Idle and in use
    zend_long max_persistent;
    // int has_error_handler;
    // zend_fcall_info error_fci;
    // zend_fcall_info_cache error_fcc;
    unsigned int client_version;
    unsigned int client_major_version;
    unsigned int client_minor_version;
ZEND_END_MODULE_GLOBALS(firebird)

ZEND_EXTERN_MODULE_GLOBALS(firebird)

#define FBG(v) ZEND_MODULE_GLOBALS_ACCESSOR(firebird, v)

#if defined(ZTS) && defined(COMPILE_DL_FIREBIRD)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#define update_err_props(status, _nd1, _nd2)

#ifdef PHP_WIN32
#  define FBDEBUG_NOFL(format, ...) if(FBG(debug))php_printf(format "\n", ## __VA_ARGS__);
#  if PHP_DEBUG
#    define FBDEBUG(format, ...) if(FBG(debug))php_printf(format " (%s:%d)\n", ## __VA_ARGS__, __FILE__, __LINE__);
#  endif
#else
#  define FBDEBUG_NOFL(format, ...) if(FBG(debug))php_printf(format "\n" __VA_OPT__(,) __VA_ARGS__);
#  if PHP_DEBUG
#    define FBDEBUG(format, ...) if(FBG(debug))php_printf(format " (%s:%d)\n" __VA_OPT__(,) __VA_ARGS__, __FILE__, __LINE__);
#  endif
#endif
#ifndef FBDEBUG
#  define FBDEBUG FBDEBUG_NOFL
#endif

#define fbp_declare_object_accessor(strct)                    \
    strct *get_ ##strct## _from_obj(const zend_object *obj);  \
    strct *get_ ##strct## _from_zval(const zval *zv)

#define fbp_object_accessor(strct)                            \
    strct *get_ ##strct## _from_obj(const zend_object *obj) { \
        return obj ?                                          \
            (strct*)((char*)(obj) - offsetof(strct, std)) : \
            NULL;                                             \
    }                                                         \
    strct *get_ ##strct## _from_zval(const zval *zv) {        \
        return zv ?                                           \
            get_ ##strct## _from_obj(Z_OBJ_P(zv)) : NULL;     \
    }

#define PROP_GET(ce, zval_obj, prop) \
    zend_read_property(ce, Z_OBJ_P(zval_obj), prop, sizeof(prop) - 1, 0, &rv)
#define PROP_SET(ce, zval_obj, prop, val) \
    zend_update_property(ce, Z_OBJ_P(zval_obj), prop, sizeof(prop) - 1, val)
// Stores a shallow clone of object val, so later changes by the caller do not show up
#define PROP_SET_CLONE(ce, zval_obj, prop, val) do {                    \
        zval _clone;                                                    \
        ZVAL_OBJ(&_clone, zend_objects_clone_obj(Z_OBJ_P(val)));        \
        PROP_SET(ce, zval_obj, prop, &_clone);                          \
        zval_ptr_dtor(&_clone);                                         \
    } while (0)
#define PROP_SET_LONG(ce, zval_obj, prop, val) \
    zend_update_property_long(ce, Z_OBJ_P(zval_obj), prop, sizeof(prop) - 1, val)
#define PROP_SET_BOOL(ce, zval_obj, prop, val) \
    zend_update_property_bool(ce, Z_OBJ_P(zval_obj), prop, sizeof(prop) - 1, val)

void fbp_error_ex(int level, const char *, ...)
    PHP_ATTRIBUTE_FORMAT(printf,2,3);

#ifdef PHP_WIN32
#define fbp_fatal(msg, ...)   fbp_error_ex(E_ERROR,   msg " (%s:%d)\n", ## __VA_ARGS__, __FILE__, __LINE__)
#define fbp_warning(msg, ...) fbp_error_ex(E_WARNING, msg " (%s:%d)\n", ## __VA_ARGS__, __FILE__, __LINE__)
#define fbp_notice(msg, ...)  fbp_error_ex(E_NOTICE,  msg " (%s:%d)\n", ## __VA_ARGS__, __FILE__, __LINE__)
#else
#define fbp_fatal(msg, ...)   fbp_error_ex(E_ERROR,   msg " (%s:%d)\n" __VA_OPT__(,) __VA_ARGS__, __FILE__, __LINE__)
#define fbp_warning(msg, ...) fbp_error_ex(E_WARNING, msg " (%s:%d)\n" __VA_OPT__(,) __VA_ARGS__, __FILE__, __LINE__)
#define fbp_notice(msg, ...)  fbp_error_ex(E_NOTICE,  msg " (%s:%d)\n" __VA_OPT__(,) __VA_ARGS__, __FILE__, __LINE__)
#endif

// For stubbed methods: throw instead of aborting the request with E_ERROR
#define TODO(msg) do {                                  \
    zend_throw_error(NULL, "Not implemented: %s", msg); \
    RETURN_THROWS();                                    \
} while (0)

typedef struct firebird_xpb_zmap {
    const uint8_t *tags;
    const char * const *names;
    const uint32_t *ztypes;
    const short count;
} firebird_xpb_zmap;

#define XPB_ZMAP_INIT(t, n, z) { t, n, z, ARRAY_SIZE(t) }; \
static_assert(                                             \
    ARRAY_SIZE(t) == ARRAY_SIZE(n) &&                      \
    ARRAY_SIZE(n) == ARRAY_SIZE(z),                        \
    "Array sizes do not match")

extern zend_class_entry *FireBird_Fb_Status_Item_ce;
extern zend_class_entry *FireBird_Var_Info_ce;
extern zend_class_entry *FireBird_Statement_Statistics_ce;
extern zend_class_entry *FireBird_Event_ce;
extern zend_class_entry *FireBird_Transaction_Builder_ce;
extern zend_class_entry *FireBird_Transaction_ce;
extern zend_class_entry *FireBird_Queryable_ce;
extern zend_class_entry *FireBird_Database_Transaction_ce;
extern zend_class_entry *FireBird_Dtc_ce;
extern zend_class_entry *FireBird_Distributed_Transaction_ce;
extern zend_class_entry *FireBird_Database_ce;
extern zend_class_entry *FireBird_Db_Info_ce;
extern zend_class_entry *FireBird_Transaction_Info_ce;
extern zend_class_entry *FireBird_Connect_Args_ce;
extern zend_class_entry *FireBird_Create_Args_ce;
extern zend_class_entry *FireBird_Statement_ce;
extern zend_class_entry *FireBird_Scrollable_ce;
extern zend_class_entry *FireBird_Batch_ce;
extern zend_class_entry *FireBird_Batch_Args_ce;
extern zend_class_entry *FireBird_Batch_Result_ce;
extern zend_class_entry *FireBird_Blob_ce;
extern zend_class_entry *FireBird_Blob_Id_ce;
extern zend_class_entry *FireBird_Fb_Exception_ce;
extern zend_class_entry *FireBird_Fb_Value_Exception_ce;
extern zend_class_entry *FireBird_Fb_Logic_Exception_ce;
extern zend_class_entry *FireBird_Fb_Server_Exception_ce;
extern zend_class_entry *FireBird_Service_ce;
extern zend_class_entry *FireBird_Db_Shutdown_Mode_ce;
extern zend_class_entry *FireBird_Db_Shutdown_Method_ce;
extern zend_class_entry *FireBird_Db_Online_Mode_ce;
extern zend_class_entry *FireBird_Db_Write_Mode_ce;
extern zend_class_entry *FireBird_Db_Access_Mode_ce;
extern zend_class_entry *FireBird_Table_Reserve_Mode_ce;
extern zend_class_entry *FireBird_Blob_Type_ce;
extern zend_class_entry *FireBird_Blob_Seek_ce;
extern zend_class_entry *FireBird_Service_Connect_Args_ce;
extern zend_class_entry *FireBird_Server_Info_ce;
extern zend_class_entry *FireBird_Server_Db_Info_ce;

void fbp_dump_buffer(int len, const unsigned char *buffer);
void fbp_dump_buffer_raw(int len, const unsigned char *buffer);
}

#endif // FIREBIRD_PHP_H
