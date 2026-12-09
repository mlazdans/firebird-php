#include <algorithm>
#include <cstring>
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

// Detaching is the only way to stop a running service action
void Service::terminate_connection()
{
    if (!srv) return;

    try {
        ScopedStatus s;
        srv->detach(&s);
    } catch (...) {
        srv->release();
    }
    srv = nullptr;
}

namespace {

// isc_portable_integer() sign extends, lengths >= 32768 would go negative
uint32_t read_le(const unsigned char *p, size_t len)
{
    uint32_t v = 0;
    for (size_t i = len; i-- > 0; ) v = (v << 8) | p[i];
    return v;
}

// Calls progress with one line of service output
void call_progress(zend_fcall_info *fci, zend_fcall_info_cache *fcc, const char *line, size_t len)
{
    zval arg, retval;
    ZVAL_STRINGL(&arg, line, len);
    ZVAL_UNDEF(&retval);

    fci->params = &arg;
    fci->param_count = 1;
    fci->retval = &retval;
    zend_call_function(fci, fcc);
    fci->params = nullptr;
    fci->param_count = 0;

    zval_ptr_dtor(&arg);
    zval_ptr_dtor(&retval);

    if (EG(exception)) throw Php_Exception_Pending();
}

} // anonymous namespace

// Runs the action until finished. Output goes to out (backup data) or, as lines, to
// progress. in feeds stdin (restore data). out_error is the message for a failed write
// to out. Any error terminates the connection: the server keeps a failed action's
// status and would repeat it on the next query.
void Service::run(IXpbBuilder *spb, php_stream *out, php_stream *in,
    zend_fcall_info *fci, zend_fcall_info_cache *fcc, const char *out_error)
{
    // query2() takes USHORT buffer lengths
    constexpr size_t BUF_SIZE = 0xFFFF;
    const unsigned char timeout[] = { isc_info_svc_timeout, 4, 0, 1, 0, 0, 0 };
    // minus timeout, isc_info_svc_line header, isc_info_end
    constexpr size_t MAX_STDIN_CHUNK = BUF_SIZE - sizeof(timeout) - 3 - 1;

    const bool verbose = fci && ZEND_FCI_INITIALIZED(*fci);
    const unsigned char recv_out[] = { isc_info_svc_to_eof };
    const unsigned char recv_out_in[] = { isc_info_svc_to_eof, isc_info_svc_stdin };
    const unsigned char *recv = in ? recv_out_in : recv_out;
    const unsigned recv_len = in ? sizeof(recv_out_in) : sizeof(recv_out);

    std::vector<unsigned char> send(BUF_SIZE), resp(BUF_SIZE);
    std::string partial_line;
    ISC_ULONG stdin_request = 0;

    IService *svc = get();

    try {
        // gbak errors can come from start() already
        svc->start(&st, spb->getBufferLength(&st), spb->getBuffer(&st));

        for (;;) {
            memcpy(send.data(), timeout, sizeof(timeout));
            size_t send_len = sizeof(timeout);

            if (stdin_request) {
                size_t want = std::min<size_t>(stdin_request, MAX_STDIN_CHUNK);
                unsigned char *data = send.data() + send_len + 3;
                size_t got = 0;
                while (got < want) {
                    ssize_t n = php_stream_read(in, reinterpret_cast<char *>(data + got), want - got);
                    if (n < 0) {
                        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Could not read backup data from stream");
                    }
                    if (n == 0) break; // EOF, an empty chunk ends gbak's input
                    got += n;
                }
                send[send_len++] = isc_info_svc_line;
                send[send_len++] = got & 0xFF;
                send[send_len++] = (got >> 8) & 0xFF;
                send_len += got;
                stdin_request = 0;
            }
            send[send_len++] = isc_info_end;

            svc->query(&st, send_len, send.data(), recv_len, recv, resp.size(), resp.data());

            bool more = false;
            const unsigned char *p = resp.data(), *end = p + resp.size();
            while (p < end && *p != isc_info_end) {
                const unsigned char tag = *p++;
                switch (tag) {
                    case isc_info_svc_stdin: // no length prefix
                        if (end - p < 4) throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Malformed service response");
                        stdin_request = read_le(p, 4);
                        p += 4;
                        break;
                    case isc_info_svc_to_eof:
                    case isc_info_length: {
                        if (end - p < 2) throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Malformed service response");
                        const size_t len = read_le(p, 2);
                        p += 2;
                        if (static_cast<size_t>(end - p) < len) throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, "Malformed service response");

                        if (tag == isc_info_svc_to_eof && len) {
                            more = true;
                            if (out) {
                                if (php_stream_write(out, reinterpret_cast<const char *>(p), len) != static_cast<ssize_t>(len)) {
                                    throw Php_Firebird_Exception(FireBird_Fb_Exception_ce, out_error);
                                }
                            } else if (verbose) {
                                partial_line.append(reinterpret_cast<const char *>(p), len);
                                size_t start = 0, nl;
                                while ((nl = partial_line.find('\n', start)) != std::string::npos) {
                                    call_progress(fci, fcc, partial_line.data() + start, nl - start);
                                    start = nl + 1;
                                }
                                partial_line.erase(0, start);
                            }
                        }
                        p += len;
                    } break;
                    case isc_info_truncated:
                    case isc_info_svc_timeout:
                    case isc_info_data_not_ready:
                        more = true;
                        break;
                    default:
                        throw Php_Firebird_Exception(FireBird_Fb_Exception_ce,
                            "Unexpected service response item " + std::to_string(tag));
                }
            }

            if (!more && !stdin_request) break;
        }

        if (verbose && !partial_line.empty()) {
            call_progress(fci, fcc, partial_line.data(), partial_line.size());
        }
    } catch (...) {
        terminate_connection();
        throw;
    }
}

// bkp_file null: stream to out (Firebird allows no verbose output then)
void Service::backup(zend_string *dbname, zend_string *bkp_file, php_stream *out, zend_long options,
    zend_fcall_info *fci, zend_fcall_info_cache *fcc)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_backup);
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    if (bkp_file) {
        spb->insertBytes(&st, isc_spb_bkp_file, ZSTR_VAL(bkp_file), ZSTR_LEN(bkp_file));
    } else {
        spb->insertString(&st, isc_spb_bkp_file, "stdout");
    }
    if (options) spb->insertInt(&st, isc_spb_options, static_cast<int>(options));
    if (fci && ZEND_FCI_INITIALIZED(*fci)) spb->insertTag(&st, isc_spb_verbose);

    run(spb.get(), bkp_file ? nullptr : out, nullptr, fci, fcc, "Could not write backup data to stream");
}

// bkp_file null: read the backup from in
void Service::restore(zend_string *bkp_file, php_stream *in, zend_string *dbname, zend_long options,
    zend_fcall_info *fci, zend_fcall_info_cache *fcc)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_restore);
    if (bkp_file) {
        spb->insertBytes(&st, isc_spb_bkp_file, ZSTR_VAL(bkp_file), ZSTR_LEN(bkp_file));
    } else {
        spb->insertString(&st, isc_spb_bkp_file, "stdin");
    }
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    if (options) spb->insertInt(&st, isc_spb_options, static_cast<int>(options));
    if (fci && ZEND_FCI_INITIALIZED(*fci)) spb->insertTag(&st, isc_spb_verbose);

    run(spb.get(), nullptr, bkp_file ? nullptr : in, fci, fcc);
}

Db_Shutdown_Mode to_shutdown_mode(zend_object *e)
{
    if (fbu_is_enum_case(e, "Multi")) return Db_Shutdown_Mode::Multi;
    if (fbu_is_enum_case(e, "Single")) return Db_Shutdown_Mode::Single;
    return Db_Shutdown_Mode::Full;
}

Db_Shutdown_Method to_shutdown_method(zend_object *e)
{
    if (fbu_is_enum_case(e, "Attachments")) return Db_Shutdown_Method::Attachments;
    if (fbu_is_enum_case(e, "Transactions")) return Db_Shutdown_Method::Transactions;
    return Db_Shutdown_Method::Force;
}

Db_Online_Mode to_online_mode(zend_object *e)
{
    if (fbu_is_enum_case(e, "Multi")) return Db_Online_Mode::Multi;
    if (fbu_is_enum_case(e, "Single")) return Db_Online_Mode::Single;
    return Db_Online_Mode::Normal;
}

Db_Write_Mode to_write_mode(zend_object *e)
{
    return fbu_is_enum_case(e, "Async") ? Db_Write_Mode::Async : Db_Write_Mode::Sync;
}

Db_Access_Mode to_access_mode(zend_object *e)
{
    return fbu_is_enum_case(e, "ReadOnly") ? Db_Access_Mode::ReadOnly : Db_Access_Mode::ReadWrite;
}

void Service::shutdown(zend_string *dbname, Db_Shutdown_Mode mode, Db_Shutdown_Method method, zend_long timeout)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));
    const unsigned char m = static_cast<unsigned char>(mode);

    spb->insertTag(&st, isc_action_svc_properties);
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    spb->insertBytes(&st, isc_spb_prp_shutdown_mode, &m, 1);
    spb->insertInt(&st, static_cast<unsigned char>(method), static_cast<int>(timeout));

    run(spb.get(), nullptr, nullptr, nullptr, nullptr);
}

// isc_action_svc_properties with one int item
void Service::set_property_int(zend_string *dbname, unsigned char tag, zend_long value)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_properties);
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    spb->insertInt(&st, tag, static_cast<int>(value));

    run(spb.get(), nullptr, nullptr, nullptr, nullptr);
}

// isc_action_svc_properties with one byte item
void Service::set_property_byte(zend_string *dbname, unsigned char tag, unsigned char value)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_properties);
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    spb->insertBytes(&st, tag, &value, 1);

    run(spb.get(), nullptr, nullptr, nullptr, nullptr);
}

void Service::online(zend_string *dbname, Db_Online_Mode mode)
{
    set_property_byte(dbname, isc_spb_prp_online_mode, static_cast<unsigned char>(mode));
}

void Service::set_page_buffers(zend_string *dbname, zend_long buffers)
{
    set_property_int(dbname, isc_spb_prp_page_buffers, buffers);
}

void Service::set_sweep_interval(zend_string *dbname, zend_long interval)
{
    set_property_int(dbname, isc_spb_prp_sweep_interval, interval);
}

void Service::set_write_mode(zend_string *dbname, Db_Write_Mode mode)
{
    set_property_byte(dbname, isc_spb_prp_write_mode, static_cast<unsigned char>(mode));
}

void Service::set_access_mode(zend_string *dbname, Db_Access_Mode mode)
{
    set_property_byte(dbname, isc_spb_prp_access_mode, static_cast<unsigned char>(mode));
}

void Service::sweep(zend_string *dbname)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_repair);
    spb->insertBytes(&st, isc_spb_dbname, ZSTR_VAL(dbname), ZSTR_LEN(dbname));
    spb->insertInt(&st, isc_spb_options, isc_spb_rpr_sweep_db);

    run(spb.get(), nullptr, nullptr, nullptr, nullptr);
}

// Output goes to out, or line by line to fci
void Service::get_server_log(php_stream *out, zend_fcall_info *fci, zend_fcall_info_cache *fcc)
{
    XpbBuilderPtr spb(master->getUtilInterface()->getXpbBuilder(&st, IXpbBuilder::SPB_START, NULL, 0));

    spb->insertTag(&st, isc_action_svc_get_fb_log);

    run(spb.get(), out, nullptr, fci, fcc, "Could not write server log to stream");
}

} // namespace
