#ifndef DREAM_DATA_H
#define DREAM_DATA_H

/* Original, compact descriptions of the pilot's opening nightmare imagery.
 * These are visual beats, not copied screenplay dialogue.
 */
typedef struct {
  const char *line1;
  const char *line2;
  const char *line3;
  const char *line4;
} DreamBeat;

#define DREAM_BEAT_COUNT 6

static const DreamBeat DREAM_BEATS[DREAM_BEAT_COUNT] = {
  {
    "A LONELY ALLEY.",
    "FOOTSTEPS ECHO.",
    "A MAN RUNS FROM",
    "SOMETHING UNSEEN."
  },
  {
    "A CANDLE FLICKERS.",
    "THE FLAME GOES OUT.",
    "CHILDREN'S VOICES",
    "WHISPER IN THE DARK."
  },
  {
    "A SHADOW APPROACHES",
    "A SLEEPING FIGURE.",
    "SOMETHING IS",
    "COMING CLOSER."
  },
  {
    "A POOL OF BLOOD.",
    "A FACE IN THE DARK.",
    "A DEMONIC SHAPE",
    "BREAKS THE SILENCE."
  },
  {
    "A CEMETERY.",
    "A CROWD OF VAMPIRES.",
    "THE MASTER'S LAIR",
    "FLASHES INTO VIEW."
  },
  {
    "IMAGES WITHOUT ORDER:",
    "CROSSES. GRAVES.",
    "MONSTERS. DARKNESS.",
    "THE NIGHTMARE ENDS."
  }
};

#endif
