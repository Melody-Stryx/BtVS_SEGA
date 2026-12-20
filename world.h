#ifndef WORLD_H
#define WORLD_H

/* Persistent Sunnydale world-state interface.
 * Keep IDs and storage compact for the Sega Master System.
 */
#ifndef WORLD_MAX_CHARACTERS
#define WORLD_MAX_CHARACTERS 8
#endif
#ifndef WORLD_MAX_ENEMIES
#define WORLD_MAX_ENEMIES 12
#endif

typedef unsigned char WorldId;
typedef unsigned int WorldFlags;

enum {
  LOC_BUFFY_HOME = 0,
  LOC_SUNNYDALE_HIGH,
  LOC_LIBRARY,
  LOC_DOWNTOWN,
  LOC_BRONZE,
  LOC_CEMETERY,
  LOC_SEWERS,
  LOC_HELLMOUTH,
  LOCATION_COUNT
};

enum {
  CHAR_BUFFY = 0,
  CHAR_GILES,
  CHAR_WILLOW,
  CHAR_XANDER,
  CHAR_JOYCE,
  CHARACTER_COUNT
};

enum {
  ENEMY_NONE = 0,
  ENEMY_VAMPIRE,
  ENEMY_DEMON,
  ENEMY_ANIMAL
};

enum {
  ACTOR_HIDDEN = 0,
  ACTOR_PRESENT,
  ACTOR_DEFEATED,
  ACTOR_ESCAPED
};

typedef struct {
  WorldId location;
  unsigned char state;
  unsigned char schedule;
} WorldCharacter;

typedef struct {
  WorldId location;
  unsigned char type;
  unsigned char state;
  unsigned char respawn_rule;
} WorldEnemy;

typedef struct {
  WorldFlags flags;
  unsigned char day;
  unsigned char hour;
  unsigned char minute;
  WorldId player_location;
  WorldCharacter characters[WORLD_MAX_CHARACTERS];
  WorldEnemy enemies[WORLD_MAX_ENEMIES];
} WorldState;

extern WorldState world;

void world_init(void);
void world_set_flag(WorldFlags flag);
void world_clear_flag(WorldFlags flag);
unsigned char world_has_flag(WorldFlags flag);
void world_update_schedules(void);
void world_set_time(unsigned char hour, unsigned char minute);

#endif
