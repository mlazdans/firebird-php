#pragma once

#include <vector>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "../firebird_php.hpp"

extern "C" {

// #include <ibase.h>

typedef struct firebird_service {
    size_t svh;

    // isc_svc_handle svc_handle;
    // zval args;
    // char *hostname;
    // char *username;
    // zend_resource *res;

    // zval instance;
    zend_object std;
} firebird_service;

// typedef enum {
//     FBP_SM_NORMAL = isc_spb_prp_sm_normal,
//     FBP_SM_MULTI  = isc_spb_prp_sm_multi,
//     FBP_SM_SINGLE = isc_spb_prp_sm_single,
//     FBP_SM_FULL   = isc_spb_prp_sm_full,
// } firebird_shutdown_mode;

fbp_declare_object_accessor(firebird_service);

extern firebird_xpb_zmap fbp_service_connect_zmap;
extern firebird_xpb_zmap fbp_server_info_zmap;

void register_FireBird_Service_object_handlers();

}

using namespace Firebird;

namespace FBP {

enum class Db_Shutdown_Mode : unsigned char {
    Multi = isc_spb_prp_sm_multi,
    Single = isc_spb_prp_sm_single,
    Full = isc_spb_prp_sm_full,
};

enum class Db_Shutdown_Method : unsigned char {
    Force = isc_spb_prp_force_shutdown,
    Attachments = isc_spb_prp_attachments_shutdown,
    Transactions = isc_spb_prp_transactions_shutdown,
};

enum class Db_Online_Mode : unsigned char {
    Normal = isc_spb_prp_sm_normal,
    Multi = isc_spb_prp_sm_multi,
    Single = isc_spb_prp_sm_single,
};

enum class Db_Write_Mode : unsigned char {
    Sync = isc_spb_prp_wm_sync,
    Async = isc_spb_prp_wm_async,
};

enum class Db_Access_Mode : unsigned char {
    ReadWrite = isc_spb_prp_am_readwrite,
    ReadOnly = isc_spb_prp_am_readonly,
};

// PHP enum case -> C++ enum
Db_Shutdown_Mode to_shutdown_mode(zend_object *e);
Db_Shutdown_Method to_shutdown_method(zend_object *e);
Db_Online_Mode to_online_mode(zend_object *e);
Db_Write_Mode to_write_mode(zend_object *e);
Db_Access_Mode to_access_mode(zend_object *e);

class Service: Base
{
    Service(const Service&) = delete;
    Service& operator=(const Service&) = delete;
private:
    IService *srv = nullptr;
    void terminate_connection();
    void run(IXpbBuilder *spb, php_stream *out, php_stream *in,
        zend_fcall_info *fci, zend_fcall_info_cache *fcc, const char *out_error = nullptr);
    void set_property_int(zend_string *dbname, unsigned char tag, zend_long value);
    void set_property_byte(zend_string *dbname, unsigned char tag, unsigned char value);
public:
    Service();
    ~Service();
    IService *get();
    void connect(zval *args);
    void disconnect();
    void get_info(zval *server_info);
    void get_db_info(zval *server_db_info);
    void backup(zend_string *dbname, zend_string *bkp_file, php_stream *out, zend_long options,
        zend_fcall_info *fci, zend_fcall_info_cache *fcc);
    void restore(zend_string *bkp_file, php_stream *in, zend_string *dbname, zend_long options,
        zend_fcall_info *fci, zend_fcall_info_cache *fcc);
    void shutdown(zend_string *dbname, Db_Shutdown_Mode mode, Db_Shutdown_Method method, zend_long timeout);
    void online(zend_string *dbname, Db_Online_Mode mode);
    void set_page_buffers(zend_string *dbname, zend_long buffers);
    void set_sweep_interval(zend_string *dbname, zend_long interval);
    void set_write_mode(zend_string *dbname, Db_Write_Mode mode);
    void set_access_mode(zend_string *dbname, Db_Access_Mode mode);
    void sweep(zend_string *dbname);
    void get_server_log(php_stream *out, zend_fcall_info *fci, zend_fcall_info_cache *fcc);
};

}
