#ifndef EVENTS_H
#define EVENTS_H

#include "world.h"
#include "event_data.h"

unsigned char event_is_available(unsigned char event_id);
unsigned char event_trigger(unsigned char event_id);

#endif
