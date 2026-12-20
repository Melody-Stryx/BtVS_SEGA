/* Buffy the Vampire Slayer - Sega Master System
 * Opening sequence begins with Buffy's subjective nightmare.
 * Target: 8bitworkshop / sms-sms-libcv (SDCC + LibCV).
 */
#include <cv.h>
#include <cvu.h>
#include "common.h"
#include "dream_art.h"
//#link "common.c"

#define DREAM_BEAT_COUNT 6
#define DREAM_BEAT_FRAMES 18
#define DREAM_GAP_FRAMES 4
#define DREAM_END_FRAMES 20

static byte dream_beat = 0;
static byte dream_timer = 0;
static byte dream_gap = 0;
static byte dream_finished = 0;
static volatile byte frame_ready = 0;

/* LibCV calls this once per video frame. Keep the handler minimal. */
void vint_handler(void) {
  frame_ready = 1;
}

static void wait_frame(void) {
  frame_ready = 0;
  while (!frame_ready) { }
}

static void setup_dream_video(void) {
  cv_set_screen_active(false);
  cvu_vmemset(0, 0, 0x4000);
  cv_set_screen_mode(CV_SCREENMODE_BITMAP);
  /* Graphics II requires the full 8 KB pattern and color address masks.
   * Without them, the VDP repeats the tables and the montage becomes corrupt. */
  cv_set_character_pattern_t(PATTERN | 0x1fff);
  cv_set_color_table(COLOR | 0x1fff);
  cv_set_image_table(IMAGE);
  cvu_memtovmemcpy(IMAGE, DREAM_IMAGE, 768);
  cv_set_screen_active(true);
}

static void show_dream_frame(byte frame) {
  byte page;
  cv_set_screen_active(false);
  /* Graphics II has three vertically banked 2 KB pattern/color pages.
   * Each montage frame stores the 64 tiles used by each screen band. */
  for (page = 0; page < 3; page++) {
    cvu_memtovmemcpy(PATTERN + page * 0x0800,
                     DREAM_PATTERN[frame] + page * 512, 512);
    cvu_memtovmemcpy(COLOR + page * 0x0800,
                     DREAM_COLOR[frame] + page * 512, 512);
  }
  cv_set_screen_active(true);
}

static void show_dream_black(void) {
  byte page;
  cv_set_screen_active(false);
  for (page = 0; page < 3; page++) {
    cvu_vmemset(PATTERN + page * 0x0800, 0, 512);
    cvu_vmemset(COLOR + page * 0x0800, 0x11, 512);
  }
  cv_set_screen_active(true);
}

static void update_dream(void) {
  if (dream_finished) return;

  dream_timer++;
  if (!dream_gap && dream_timer >= DREAM_BEAT_FRAMES) {
    show_dream_black();
    dream_gap = 1;
    dream_timer = 0;
    return;
  }

  if (dream_gap &&
      dream_timer >= (dream_beat == DREAM_BEAT_COUNT - 1
                      ? DREAM_END_FRAMES : DREAM_GAP_FRAMES)) {
    if (dream_beat == DREAM_BEAT_COUNT - 1) {
      dream_finished = 1;
      show_dream_black();
    } else {
      dream_gap = 0;
      dream_timer = 0;
      dream_beat++;
      show_dream_frame(dream_beat);
    }
  }
}

void main(void) {
  setup_dream_video();
  show_dream_frame(0);
  cv_set_vint_handler(vint_handler);
  for (;;) {
    wait_frame();
    update_dream();
  }
}
