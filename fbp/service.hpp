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

class Service: Base
{
    Service(const Service&) = delete;
    Service& operator=(const Service&) = delete;
private:
    IService *srv = nullptr;
    void terminate_connection();
    void run(IXpbBuilder *spb, php_stream *out, php_stream *in,
        zend_fcall_info *fci, zend_fcall_info_cache *fcc);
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
};

}
