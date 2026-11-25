#include "fbp/service.hpp"
#include "firebird_php.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_enum.h"

fbp_object_accessor(firebird_service);
static zend_object_handlers FireBird_Service_object_handlers;

constexpr uint8_t fbp_service_connect_tags[] {
    isc_spb_user_name, isc_spb_password
};
constexpr const char *fbp_service_connect_names[] {
    "user_name", "password"
};
constexpr uint32_t fbp_service_connect_ztypes[] {
    MAY_BE_STRING, MAY_BE_STRING
};
firebird_xpb_zmap fbp_service_connect_zmap XPB_ZMAP_INIT(
    fbp_service_connect_tags,
    fbp_service_connect_names,
    fbp_service_connect_ztypes
);

PHP_METHOD(FireBird_Service, __construct)
{
}

PHP_METHOD(FireBird_Service, connect)
{
    zval *args = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(args, FireBird_Service_Connect_Args_ce)
    ZEND_PARSE_PARAMETERS_END();

    object_init_ex(return_value, FireBird_Service_ce);
    firebird_service *svc = get_firebird_service_from_zval(return_value);

    if (fbu_service_init(&svc->svh)) {
        RETURN_THROWS();
    }

    if (fbu_service_connect(svc->svh, args)) {
        RETURN_THROWS();
    }

    PROP_SET_CLONE(FireBird_Service_ce, return_value, "args", args);
}

PHP_METHOD(FireBird_Service, disconnect)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);
    if (fbu_service_disconnect(svc->svh)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, get_server_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Server_Info_ce);
    if (fbu_service_get_server_info(svc->svh, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, get_db_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    object_init_ex(return_value, FireBird_Server_Db_Info_ce);
    if (fbu_service_get_db_info(svc->svh, return_value)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, backup)
{
    zend_string *dbname;
    zval *zstream;
    zend_long options = 0;
    php_stream *stream;

    ZEND_PARSE_PARAMETERS_START(2, 3)
        Z_PARAM_STR(dbname)
        Z_PARAM_RESOURCE(zstream)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(options)
    ZEND_PARSE_PARAMETERS_END();

    php_stream_from_zval(stream, zstream);
    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_backup(svc->svh, dbname, NULL, stream, options, NULL, NULL)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, restore)
{
    zval *zstream;
    zend_string *dbname;
    zend_long options = 0;
    zend_fcall_info fci = empty_fcall_info;
    zend_fcall_info_cache fcc = empty_fcall_info_cache;
    php_stream *stream;

    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_RESOURCE(zstream)
        Z_PARAM_STR(dbname)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(options)
        Z_PARAM_FUNC_OR_NULL(fci, fcc)
    ZEND_PARSE_PARAMETERS_END();

    php_stream_from_zval(stream, zstream);
    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_restore(svc->svh, NULL, stream, dbname, options, &fci, &fcc)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, backup_on_server)
{
    zend_string *dbname, *bkp_file;
    zend_long options = 0;
    zend_fcall_info fci = empty_fcall_info;
    zend_fcall_info_cache fcc = empty_fcall_info_cache;

    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_STR(dbname)
        Z_PARAM_STR(bkp_file)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(options)
        Z_PARAM_FUNC_OR_NULL(fci, fcc)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_backup(svc->svh, dbname, bkp_file, NULL, options, &fci, &fcc)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, restore_on_server)
{
    zend_string *bkp_file, *dbname;
    zend_long options = 0;
    zend_fcall_info fci = empty_fcall_info;
    zend_fcall_info_cache fcc = empty_fcall_info_cache;

    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_STR(bkp_file)
        Z_PARAM_STR(dbname)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(options)
        Z_PARAM_FUNC_OR_NULL(fci, fcc)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_restore(svc->svh, bkp_file, NULL, dbname, options, &fci, &fcc)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, shutdown)
{
    zend_string *dbname;
    zend_object *method, *mode = NULL;
    zend_long timeout;

    ZEND_PARSE_PARAMETERS_START(3, 4)
        Z_PARAM_STR(dbname)
        Z_PARAM_OBJ_OF_CLASS(method, FireBird_Shutdown_Method_ce)
        Z_PARAM_LONG(timeout)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Shutdown_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    // gfix limit
    if (timeout < 0 || timeout > 32767) {
        zend_argument_value_error(3, "must be between 0 and 32767");
        RETURN_THROWS();
    }
    if (!mode) mode = zend_enum_get_case_cstr(FireBird_Shutdown_Mode_ce, "Multi");

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_shutdown(svc->svh, dbname, method, mode, timeout)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, online)
{
    zend_string *dbname;
    zend_object *mode = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Online_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (!mode) mode = zend_enum_get_case_cstr(FireBird_Online_Mode_ce, "Normal");

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbu_service_online(svc->svh, dbname, mode)) {
        RETURN_THROWS();
    }
}

PHP_METHOD(FireBird_Service, set_page_buffers)
{
    TODO("PHP_METHOD(FireBird_Service, set_page_buffers)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long buffers;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STRING(dbname, dbname_len)
        Z_PARAM_LONG(buffers)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_page_buffers(svc, dbname_len, dbname, buffers)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_sweep_interval)
{
    TODO("PHP_METHOD(FireBird_Service, set_sweep_interval)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STRING(dbname, dbname_len)
        Z_PARAM_LONG(interval)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_sweep_interval(svc, dbname_len, dbname, interval)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, deny_new_attachments)
{
    TODO("PHP_METHOD(FireBird_Service, deny_new_attachments)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_deny_new_attachments(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, deny_new_transactions)
{
    TODO("PHP_METHOD(FireBird_Service, deny_new_transactions)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_deny_new_transactions(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_write_mode_async)
{
    TODO("PHP_METHOD(FireBird_Service, set_write_mode_async)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_write_mode_async(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_write_mode_sync)
{
    TODO("PHP_METHOD(FireBird_Service, set_write_mode_sync)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_write_mode_sync(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_access_mode_readonly)
{
    TODO("PHP_METHOD(FireBird_Service, set_access_mode_readonly)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_access_mode_readonly(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_access_mode_readwrite)
{
    TODO("PHP_METHOD(FireBird_Service, set_access_mode_readwrite)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_access_mode_readwrite(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, enable_reserve_space)
{
    TODO("PHP_METHOD(FireBird_Service, enable_reserve_space)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_enable_reserve_space(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, disable_reserve_space)
{
    TODO("PHP_METHOD(FireBird_Service, disable_reserve_space)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(dbname, dbname_len)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_disable_reserve_space(svc, dbname_len, dbname)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

PHP_METHOD(FireBird_Service, set_sql_dialect)
{
    TODO("PHP_METHOD(FireBird_Service, set_sql_dialect)");
#if 0
    char *dbname;
    size_t dbname_len;
    zend_long dialect;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STRING(dbname, dbname_len)
        Z_PARAM_LONG(dialect)
    ZEND_PARSE_PARAMETERS_END();

    firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);

    if (fbp_service_set_sql_dialect(svc, dbname_len, dbname, dialect)) {
        update_err_props(FBG(status), FireBird_Service_ce, ZEND_THIS);
        RETURN_FALSE;
    }

    RETURN_TRUE;
#endif
}

static zend_object *FireBird_Service_create_object(zend_class_entry *ce)
{
    FBDEBUG("FireBird_Service_create_object()");

    firebird_service *sv = (firebird_service *)zend_object_alloc(sizeof(firebird_service), ce);

    zend_object_std_init(&sv->std, ce);
    object_properties_init(&sv->std, ce);

    return &sv->std;
}

static void FireBird_Service_free_obj(zend_object *obj)
{
    firebird_service *sv = get_firebird_service_from_obj(obj);

    if (fbu_is_valid_svh(sv->svh)) {
        fbu_service_free(sv->svh);
        sv->svh = 0;
    }

    zend_object_std_dtor(&sv->std);
}

void register_FireBird_Service_object_handlers()
{
    FireBird_Service_ce->create_object = FireBird_Service_create_object;
    FireBird_Service_ce->default_object_handlers = &FireBird_Service_object_handlers;

    memcpy(&FireBird_Service_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Service_object_handlers.offset = offsetof(firebird_service, std);
    FireBird_Service_object_handlers.free_obj = FireBird_Service_free_obj;
}

}
