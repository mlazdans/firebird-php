#include "fbp/service.hpp"
#include "firebird_php.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_enum.h"

fbp_object_accessor(firebird_service);
static zend_object_handlers FireBird_Service_object_handlers;

// Throws when the service was disconnected
static FBP::Service &get_sv(firebird_service *svc)
{
    if (!FBG(sv_list).is_valid(svc->svh)) {
        throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, isc_bad_svc_handle);
    }
    return *FBG(sv_list).get(svc->svh);
}

static FBP::Service &get_sv_z(zval *self)
{
    return get_sv(get_firebird_service_from_zval(self));
}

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

    try {
        svc->svh = FBG(sv_list).add(std::make_unique<FBP::Service>());
        get_sv(svc).connect(args);
    } FBU_CATCH(RETURN_THROWS())

    PROP_SET_CLONE(FireBird_Service_ce, return_value, "args", args);
}

PHP_METHOD(FireBird_Service, disconnect)
{
    ZEND_PARSE_PARAMETERS_NONE();

    try {
        firebird_service *svc = get_firebird_service_from_zval(ZEND_THIS);
        get_sv(svc).disconnect();
        FBG(sv_list).free(svc->svh);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, get_server_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Server_Info_ce);
    try {
        get_sv_z(ZEND_THIS).get_info(return_value);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, get_db_info)
{
    ZEND_PARSE_PARAMETERS_NONE();

    object_init_ex(return_value, FireBird_Server_Db_Info_ce);
    try {
        get_sv_z(ZEND_THIS).get_db_info(return_value);
    } FBU_CATCH(RETURN_THROWS())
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
    try {
        get_sv_z(ZEND_THIS).backup(dbname, NULL, stream, options, NULL, NULL);
    } FBU_CATCH(RETURN_THROWS())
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
    try {
        get_sv_z(ZEND_THIS).restore(NULL, stream, dbname, options, &fci, &fcc);
    } FBU_CATCH(RETURN_THROWS())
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

    try {
        get_sv_z(ZEND_THIS).backup(dbname, bkp_file, NULL, options, &fci, &fcc);
    } FBU_CATCH(RETURN_THROWS())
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

    try {
        get_sv_z(ZEND_THIS).restore(bkp_file, NULL, dbname, options, &fci, &fcc);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, shutdown)
{
    zend_string *dbname;
    zend_object *method, *mode = NULL;
    zend_long timeout;

    ZEND_PARSE_PARAMETERS_START(3, 4)
        Z_PARAM_STR(dbname)
        Z_PARAM_OBJ_OF_CLASS(method, FireBird_Db_Shutdown_Method_ce)
        Z_PARAM_LONG(timeout)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Db_Shutdown_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    // gfix limit
    if (timeout < 0 || timeout > 32767) {
        zend_argument_value_error(3, "must be between 0 and 32767");
        RETURN_THROWS();
    }
    if (!mode) mode = zend_enum_get_case_cstr(FireBird_Db_Shutdown_Mode_ce, "Multi");

    try {
        get_sv_z(ZEND_THIS).shutdown(dbname, FBP::to_shutdown_mode(mode), FBP::to_shutdown_method(method), timeout);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, online)
{
    zend_string *dbname;
    zend_object *mode = NULL;

    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_OPTIONAL
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Db_Online_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (!mode) mode = zend_enum_get_case_cstr(FireBird_Db_Online_Mode_ce, "Normal");

    try {
        get_sv_z(ZEND_THIS).online(dbname, FBP::to_online_mode(mode));
    } FBU_CATCH(RETURN_THROWS())
}

// Fits SPB int item
static bool check_spb_int(zend_long v, uint32_t arg)
{
    if (v < 0 || v > INT32_MAX) {
        zend_argument_value_error(arg, "must be between 0 and %d", INT32_MAX);
        return false;
    }
    return true;
}

PHP_METHOD(FireBird_Service, set_page_buffers)
{
    zend_string *dbname;
    zend_long buffers;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_LONG(buffers)
    ZEND_PARSE_PARAMETERS_END();

    if (!check_spb_int(buffers, 2)) RETURN_THROWS();

    try {
        get_sv_z(ZEND_THIS).set_page_buffers(dbname, buffers);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, set_sweep_interval)
{
    zend_string *dbname;
    zend_long interval;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_LONG(interval)
    ZEND_PARSE_PARAMETERS_END();

    if (!check_spb_int(interval, 2)) RETURN_THROWS();

    try {
        get_sv_z(ZEND_THIS).set_sweep_interval(dbname, interval);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, set_write_mode)
{
    zend_string *dbname;
    zend_object *mode;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Db_Write_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    try {
        get_sv_z(ZEND_THIS).set_write_mode(dbname, FBP::to_write_mode(mode));
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, set_access_mode)
{
    zend_string *dbname;
    zend_object *mode;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_STR(dbname)
        Z_PARAM_OBJ_OF_CLASS(mode, FireBird_Db_Access_Mode_ce)
    ZEND_PARSE_PARAMETERS_END();

    try {
        get_sv_z(ZEND_THIS).set_access_mode(dbname, FBP::to_access_mode(mode));
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, sweep)
{
    zend_string *dbname;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(dbname)
    ZEND_PARSE_PARAMETERS_END();

    try {
        get_sv_z(ZEND_THIS).sweep(dbname);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, get_server_log_lines)
{
    zend_fcall_info fci;
    zend_fcall_info_cache fcc;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_FUNC(fci, fcc)
    ZEND_PARSE_PARAMETERS_END();

    try {
        get_sv_z(ZEND_THIS).get_server_log(NULL, &fci, &fcc);
    } FBU_CATCH(RETURN_THROWS())
}

PHP_METHOD(FireBird_Service, get_server_log)
{
    zval *zstream;
    php_stream *stream;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_RESOURCE(zstream)
    ZEND_PARSE_PARAMETERS_END();

    php_stream_from_zval(stream, zstream);
    try {
        get_sv_z(ZEND_THIS).get_server_log(stream, NULL, NULL);
    } FBU_CATCH(RETURN_THROWS())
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
        FBG(sv_list).free(sv->svh);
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
