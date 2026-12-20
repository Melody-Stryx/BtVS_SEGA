#ifndef EPISODE_DATA_H
#define EPISODE_DATA_H

/*
 * Episode metadata is kept separate from the engine.
 * Dialogue and scene descriptions will be original text aligned to canon.
 */

typedef struct {
  unsigned char season;
  unsigned char episode;
  const char *title;
} EpisodeInfo;

#define EPISODE_COUNT 1

static const EpisodeInfo EPISODES[EPISODE_COUNT] = {
  { 1, 1, "Welcome to the Hellmouth" }
};

#endif
