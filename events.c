#include "events.h"

unsigned char event_is_available(unsigned char event_id) {
  const WorldEvent *event;
  if (event_id >= WORLD_EVENT_COUNT) return 0;
  event = &WORLD_EVENTS[event_id];

  if (event->requires_all && !world_has_flag(event->requires_all)) return 0;
  if (event->requires_none && world_has_flag(event->requires_none)) return 0;
  if (world.player_location != event->location) return 0;
  return 1;
}

unsigned char event_trigger(unsigned char event_id) {
  const WorldEvent *event;
  if (!event_is_available(event_id)) return 0;
  event = &WORLD_EVENTS[event_id];
  world_set_flag(event->sets);
  return 1;
}
