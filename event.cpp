#include "firebird_php.hpp"
#include "fbp/database.hpp"
#include "fbp/event.hpp"
#include "firebird_utils.h"

extern "C" {

#include "php.h"
#include "zend_exceptions.h"

fbp_object_accessor(firebird_event);
static zend_object_handlers FireBird_Event_object_handlers;

int FireBird_Event_create(zval *self, zval *database, zend_string *name, zval *callback)
{
    firebird_event *ev = get_firebird_event_from_zval(self);
    firebird_db *db = get_firebird_db_from_zval(database);
    try {
        ev->evh = fbu_db(db->dbh).event_init(name, Z_OBJ_P(self));
    } FBU_CATCH(return FAILURE)

    ev->dbh = db->dbh;
    ZVAL_COPY(&ev->callback, callback);

    PROP_SET(FireBird_Event_ce, self, "database", database);
    zend_update_property_str(FireBird_Event_ce, Z_OBJ_P(self), "name", sizeof("name") - 1, name);

    return SUCCESS;
}

PHP_METHOD(FireBird_Event, __construct)
{
}

PHP_METHOD(FireBird_Event, cancel)
{
    ZEND_PARSE_PARAMETERS_NONE();

    firebird_event *ev = get_firebird_event_from_zval(ZEND_THIS);

    // Already gone (cancelled, or the database disconnected): nothing to do
    if (fbu_is_valid_evh(ev->dbh, ev->evh)) {
        try {
            fbu_db(ev->dbh).event_free(ev->evh);
        } FBU_CATCH(RETURN_THROWS())
    }

    ev->evh = 0;
}

static zend_object *FireBird_Event_create_object(zend_class_entry *ce)
{
    firebird_event *ev = (firebird_event *)zend_object_alloc(sizeof(firebird_event), ce);

    ev->dbh = 0;
    ev->evh = 0;
    ZVAL_UNDEF(&ev->callback);

    zend_object_std_init(&ev->std, ce);
    object_properties_init(&ev->std, ce);

    return &ev->std;
}

static void FireBird_Event_free_obj(zend_object *obj)
{
    firebird_event *ev = get_firebird_event_from_obj(obj);

    FBDEBUG("~%s(evh=%zu)", __func__, ev->evh);

    if (fbu_is_valid_evh(ev->dbh, ev->evh)) {
        try {
            fbu_db(ev->dbh).event_free(ev->evh);
        } FBU_CATCH((void)0)
    }
    zval_ptr_dtor(&ev->callback);

    zend_object_std_dtor(&ev->std);
}

// The callback may hold the event itself or its database: let GC see it
static HashTable *FireBird_Event_get_gc(zend_object *obj, zval **table, int *n)
{
    firebird_event *ev = get_firebird_event_from_obj(obj);

    *table = &ev->callback;
    *n = 1;

    return zend_std_get_properties(obj);
}

void register_FireBird_Event_object_handlers()
{
    FireBird_Event_ce->default_object_handlers = &FireBird_Event_object_handlers;
    FireBird_Event_ce->create_object = FireBird_Event_create_object;

    memcpy(&FireBird_Event_object_handlers, &std_object_handlers, sizeof(zend_object_handlers));

    FireBird_Event_object_handlers.offset = offsetof(firebird_event, std);
    FireBird_Event_object_handlers.free_obj = FireBird_Event_free_obj;
    FireBird_Event_object_handlers.get_gc = FireBird_Event_get_gc;
    FireBird_Event_object_handlers.clone_obj = NULL;
}

}
