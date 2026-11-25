#include <cstring>
#include <utility>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "./event.hpp"
#include "../firebird_php.hpp"

using namespace Firebird;

namespace FBP {

namespace {

// Event parameter block: version, then per name: length, name, 4-byte count
constexpr unsigned char EPB_VERSION1 = 1;

ISC_ULONG epb_count(const unsigned char *p)
{
    return (ISC_ULONG)p[0] | (ISC_ULONG)p[1] << 8 | (ISC_ULONG)p[2] << 16 | (ISC_ULONG)p[3] << 24;
}

} // anonymous namespace

void Event_Callback::eventCallbackFunction(unsigned int len, const ISC_UCHAR *data)
{
    try {
        std::lock_guard<std::mutex> g(sig->mtx);
        if (arrived && !len) return;
        if (len > result.size()) len = 0;
        memcpy(result.data(), data, len);
        length = len;
        arrived = true;
        sig->posted = true;
        sig->cv.notify_all();
    } catch (...) {
    }
}

int Event_Callback::release()
{
    if (--refs == 0) {
        delete this;
        return 0;
    }
    return 1;
}

Event::Event(IAttachment *att, std::shared_ptr<Event_Signal> sig, zend_string *name, zend_object *obj)
    : att{att}, sig{std::move(sig)}, obj{obj}
{
    size_t len = ZSTR_LEN(name);
    if (!len || len > 255) {
        throw Php_Firebird_Exception(FireBird_Fb_Value_Exception_ce, "Event name must be 1 to 255 bytes long");
    }

    epb.reserve(len + 6);
    epb.push_back(EPB_VERSION1);
    epb.push_back(static_cast<unsigned char>(len));
    epb.insert(epb.end(), ZSTR_VAL(name), ZSTR_VAL(name) + len);
    epb.insert(epb.end(), 4, 0);

    queue();
}

void Event::queue()
{
    auto c = new Event_Callback(sig, epb.size());
    try {
        events = att->queEvents(&st, c, static_cast<unsigned>(epb.size()), epb.data());
    } catch (...) {
        c->release();
        throw;
    }
    cb = c;
}

// On the PHP thread: picks up a delivery and registers again. True if counts
// wait to be reported.
bool Event::poll()
{
    if (!events) return unreported > 0;

    std::vector<unsigned char> res;
    {
        std::lock_guard<std::mutex> g(sig->mtx);
        if (!cb->arrived) return unreported > 0;
        res.assign(cb->result.begin(), cb->result.begin() + cb->length);
    }

    // A registration fires once, then it is done
    events->release();
    events = nullptr;
    cb->release();
    cb = nullptr;

    if (res.size() == epb.size()) {
        size_t pos = epb.size() - 4;
        ISC_ULONG delta = epb_count(&res[pos]) - epb_count(&epb[pos]);
        // The first delivery only reports the starting counts
        if (!first) unreported += delta;
        first = false;
        memcpy(epb.data(), res.data(), epb.size());
    }

    // Throws if the connection is lost; the event stays inactive then
    queue();

    return unreported > 0;
}

// Counts since the last take()
ISC_ULONG Event::take()
{
    ISC_ULONG n = unreported;
    unreported = 0;
    return n;
}

Event::~Event()
{
    FBDEBUG("~Event(this=%p)", this);

    // cancel() may call the callback on this thread: no lock held here
    if (events) {
        try {
            events->cancel(&st);
        } catch (...) {
            events->release();
        }
        events = nullptr;
    }
    if (cb) cb->release();
}

}
