#include "world.h"

/* Event flags describe facts that have become true in the persistent world. */
WorldState world;

void world_init(void) {
  unsigned char i;
  world.flags = 0;
  world.day = 1;
  world.hour = 8;
  world.minute = 0;
  world.player_location = LOC_BUFFY_HOME;

  for (i = 0; i < WORLD_MAX_CHARACTERS; ++i) {
    world.characters[i].location = LOC_BUFFY_HOME;
    world.characters[i].state = ACTOR_HIDDEN;
    world.characters[i].schedule = 0;
  }

  for (i = 0; i < WORLD_MAX_ENEMIES; ++i) {
    world.enemies[i].location = LOC_CEMETERY;
    world.enemies[i].type = ENEMY_NONE;
    world.enemies[i].state = ACTOR_HIDDEN;
    world.enemies[i].respawn_rule = 0;
  }

  /* Core cast starts in the world; schedules place them as time advances. */
  world.characters[CHAR_BUFFY].location = LOC_BUFFY_HOME;
  world.characters[CHAR_BUFFY].state = ACTOR_PRESENT;
  world.characters[CHAR_GILES].location = LOC_LIBRARY;
  world.characters[CHAR_GILES].state = ACTOR_PRESENT;
  world.characters[CHAR_WILLOW].location = LOC_SUNNYDALE_HIGH;
  world.characters[CHAR_WILLOW].state = ACTOR_PRESENT;
  world.characters[CHAR_XANDER].location = LOC_SUNNYDALE_HIGH;
  world.characters[CHAR_XANDER].state = ACTOR_PRESENT;
  world.characters[CHAR_JOYCE].location = LOC_BUFFY_HOME;
  world.characters[CHAR_JOYCE].state = ACTOR_PRESENT;
}

void world_set_flag(WorldFlags flag) {
  world.flags |= flag;
}

void world_clear_flag(WorldFlags flag) {
  world.flags &= (WorldFlags)~flag;
}

unsigned char world_has_flag(WorldFlags flag) {
  return (world.flags & flag) == flag;
}

void world_set_time(unsigned char hour, unsigned char minute) {
  world.hour = hour;
  world.minute = minute;
}

/* Initial schedules are intentionally simple; event consequences can override
 * character locations later. The schedule system is separate from events.
 */
void world_update_schedules(void) {
  if (world.hour >= 8 && world.hour < 15) {
    if (world.characters[CHAR_WILLOW].state == ACTOR_PRESENT)
      world.characters[CHAR_WILLOW].location = LOC_SUNNYDALE_HIGH;
    if (world.characters[CHAR_XANDER].state == ACTOR_PRESENT)
      world.characters[CHAR_XANDER].location = LOC_SUNNYDALE_HIGH;
  } else if (world.hour >= 15 && world.hour < 18) {
    if (world.characters[CHAR_WILLOW].state == ACTOR_PRESENT)
      world.characters[CHAR_WILLOW].location = LOC_LIBRARY;
    if (world.characters[CHAR_XANDER].state == ACTOR_PRESENT)
      world.characters[CHAR_XANDER].location = LOC_DOWNTOWN;
  }
}
