#include <vector>
#include <memory>
#include <firebird/Interface.h>
#include <stdint.h>
#include <string>

#include "./base.hpp"
#include "./service.hpp"
#include "../firebird_utils.h"

using namespace Firebird;

namespace FBP {

Service::Service()
{
}

void Service::connect(zval *args)
{
    auto util = master->getUtilInterface();
    ReleasePtr<IProvider> prov(master->getDispatcher());

    const char *service_name = fbu_read_required_string_prop(FireBird_Service_Connect_Args_ce, args, "service_name");
    XpbBuilderPtr dpb(util->getXpbBuilder(&st, IXpbBuilder::SPB_ATTACH, NULL, 0));
    fbu_xpb_insert_object(dpb.get(), args, FireBird_Service_Connect_Args_ce, &fbp_service_connect_zmap);

    srv = prov->attachServiceManager(&st, service_name,
        dpb->getBufferLength(&st), dpb->getBuffer(&st));
}

IService *Service::get()
{
    if (srv) return srv;
    throw Php_Firebird_Exception(FireBird_Fb_Logic_Exception_ce, "Service is not connected");
}

void Service::disconnect()
{
    get()->detach(&st);
    srv = nullptr;
}

Service::~Service()
{
    FBDEBUG("~Service(this=%p)", this);

    try
    {
        // trans_list.clear();
        if (srv) disconnect();
    }
    catch (...)
    {
        fbu_report_exception_as_warning(__FILE__, __LINE__);
    }

    if (srv) {
        srv->release();
        srv = nullptr;
    }

}

#define READ_SI_STRING(name)                                \
    case isc_info_svc_##name: {                             \
        zend_update_property_string(                        \
            FireBird_Server_Info_ce, Z_OBJ_P(server_info),  \
            #name, sizeof(#name) - 1, spb->getString(&st)); \
    } break

void Service::get_info(zval *server_info)
{
    // TODO: separate only SYSDBA accessible information
    const unsigned char info_req[] = {
        isc_info_svc_server_version,
        isc_info_svc_implementation,
        isc_info_svc_get_env,
        isc_info_svc_get_env_lock,
        isc_info_svc_get_env_msg,
        isc_info_svc_user_dbpath,
    };

    unsigned char info_resp[1024] = { 0 };

    // static char spb[] = { isc_info_svc_timeout, 10, 0, 0, 0 };
    // static char action[] = { isc_action_svc_display_user_adm };

    // query(StatusType* status, unsigned sendLength, const unsigned char* sendItems,
    // unsigned receiveLength, const unsigned char* receiveItems, unsigned bufferLength, unsigned char* buffer)
    get()->query(&st, 0, NULL, sizeof(info_req), info_req, sizeof(info_resp), info_resp);

    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(
        &st, IXpbBuilder::SPB_RESPONSE, info_resp, sizeof(info_resp)));

    for (spb->rewind(&st); !spb->isEof(&st); spb->moveNext(&st)) {
        auto tag = spb->getTag(&st);

        if (tag == isc_info_end) {
            break;
        }

        switch(tag)
        {
            READ_SI_STRING(server_version);
            READ_SI_STRING(implementation);
            READ_SI_STRING(get_env);
            READ_SI_STRING(get_env_lock);
            READ_SI_STRING(get_env_msg);
            READ_SI_STRING(user_dbpath);
            default:
                FBDEBUG("Unhandled isc_info_svc tag: %d", tag); // newer server: ignore
                break;
        }
    }
}

void Service::get_db_info(zval *server_db_info)
{
    // TODO: separate only SYSDBA accessible information
    const unsigned char info_req[] = { isc_info_svc_svr_db_info };
    unsigned char info_resp[1024] = { 0 };

    get()->query(&st, 0, NULL, sizeof(info_req), info_req, sizeof(info_resp), info_resp);

    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_RESPONSE, info_resp, sizeof(info_resp)));

    zval databases;
    array_init(&databases);
    for (spb->rewind(&st); !spb->isEof(&st); spb->moveNext(&st)) {
        auto tag = spb->getTag(&st);

        if (tag == isc_info_end) {
            break;
        }

        switch(tag)
        {
            case isc_info_flag_end:
            case isc_info_svc_svr_db_info:
                break;
            case isc_spb_num_att:
                PROP_SET_LONG(FireBird_Server_Db_Info_ce, server_db_info, "num_att", spb->getBigInt(&st));
                break;
            case isc_spb_num_db:
                PROP_SET_LONG(FireBird_Server_Db_Info_ce, server_db_info, "num_db", spb->getBigInt(&st));
                break;
            case isc_spb_dbname:
                add_next_index_stringl(&databases, (char *)spb->getBytes(&st), spb->getLength(&st));
                break;
            default:
                FBDEBUG("Unhandled isc_info_svc tag: %d", tag); // newer server: ignore
                break;
        }
    }

    zend_update_property(FireBird_Server_Db_Info_ce, Z_OBJ_P(server_db_info), "databases", sizeof("databases") - 1, &databases);
    zval_ptr_dtor(&databases);

    return;
}


} // namespace
