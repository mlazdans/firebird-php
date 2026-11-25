#pragma once

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "../firebird_php.hpp"

extern "C" {

typedef struct firebird_event {
    size_t dbh;
    size_t evh;
    zval callback;
    zend_object std;
} firebird_event;

fbp_declare_object_accessor(firebird_event);

int FireBird_Event_create(zval *self, zval *database, zend_string *name, zval *callback);
void register_FireBird_Event_object_handlers();

}

using namespace Firebird;

namespace FBP {

class Database;

// Wakes the PHP thread when Firebird delivers any event of one attachment
struct Event_Signal {
    std::mutex mtx;
    std::condition_variable cv;
    bool posted = false;
};

// Runs on Firebird's own thread: only copies the counts, never calls PHP or Firebird.
// One per registration: Firebird may still call it after the registration is
// released (with length 0), and may hold it after the Event is gone.
class Event_Callback: public IEventCallbackImpl<Event_Callback, ThrowStatusWrapper>
{
    std::atomic<int> refs{1};
    std::shared_ptr<Event_Signal> sig;
public:
    // Guarded by sig->mtx. length 0: cancelled or the connection is gone
    std::vector<unsigned char> result;
    unsigned length = 0;
    bool arrived = false;

    Event_Callback(std::shared_ptr<Event_Signal> sig, size_t len): sig(std::move(sig)), result(len) {}

    void eventCallbackFunction(unsigned int length, const ISC_UCHAR *data);
    void addRef() { refs++; }
    int release();
};

// One registered event name (IAttachment::queEvents). Firebird fires once per
// registration, so it is registered again after each delivery: with the counts
// seen so far, posts in between fire at once and nothing is missed.
class Event: Base
{
    Event(const Event&) = delete;
    Event& operator=(const Event&) = delete;
private:
    IAttachment *att;
    std::shared_ptr<Event_Signal> sig;
    Event_Callback *cb = nullptr;
    IEvents *events = nullptr;
    std::vector<unsigned char> epb;
    bool first = true;
    ISC_ULONG unreported = 0;
    zend_object *obj;

    void queue();
public:
    Event(IAttachment *att, std::shared_ptr<Event_Signal> sig, zend_string *name, zend_object *obj);
    ~Event() noexcept;
    bool poll();
    ISC_ULONG take();
    zend_object *get_object() const { return obj; }
};

}
