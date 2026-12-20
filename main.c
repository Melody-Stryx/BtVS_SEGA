/* Buffy the Vampire Slayer - Sega Master System
 * Opening: teaser, title card, automatic visual nightmare montage, morning.
 * Target: 8bitworkshop / sms-sms-libcv (SDCC + LibCV).
 */
#include <cv.h>
#include <cvu.h>
#include <cv_input.h>
#include "common.h"
#include "episode_data.h"
#include "dream_art.h"
//#link "common.c"

/* Keep timing and VRAM addresses local to this translation unit so the
 * 8bitworkshop single-file compiler cannot lose header-only constants. */
#ifndef COLOR
#define COLOR ((const cv_vmemp)0x2000)
#endif
#define DREAM_BEAT_COUNT 6
#define DREAM_BEAT_FRAMES 18
#define DREAM_GAP_FRAMES 4
#define DREAM_END_FRAMES 20

#define SCREEN_TITLE 0
#define SCREEN_TEASER 1
#define SCREEN_CREDITS 2
#define SCREEN_DREAM 3
#define SCREEN_MORNING 4

static byte current_screen = SCREEN_TITLE;
static byte previous_buttons = 0;
static byte teaser_beat = 0;
static byte dream_beat = 0;
static byte dream_timer = 0;
static byte dream_gap = 0;
static byte dream_finished = 0;
static volatile byte frame_ready = 0;

static void draw_morning(void);

/* LibCV calls this once per video frame. Keep the handler minimal. */
void vint_handler(void) { frame_ready = 1; }

static void wait_frame_ready(void) {
  frame_ready = 0;
  while (!frame_ready) { }
}

static void draw_title(void) {
  vdp_setup();
  clrscr();
  putstringxy(5, 5, "BUFFY THE VAMPIRE");
  putstringxy(10, 7, "SLAYER");
  putstringxy(6, 12, "SEGA MASTER SYSTEM");
  putstringxy(8, 18, "PRESS BUTTON 1");
  putstringxy(9, 20, "TO BEGIN");
}
static void draw_teaser(void) {
  vdp_setup();
  clrscr();
  putstringxy(7, 2, "SUNNYDALE HIGH");
  putstringxy(9, 4, "AFTER DARK");
  if (teaser_beat == 0) {
    putstringxy(2, 10, "TWO FIGURES ENTER");
    putstringxy(2, 12, "THE EMPTY SCHOOL.");
    putstringxy(2, 15, "A GIRL. A BOY.");
    putstringxy(2, 17, "A VERY BAD IDEA.");
  } else if (teaser_beat == 1) {
    putstringxy(2, 10, "THEY WALK ALONE");
    putstringxy(2, 12, "THROUGH DARK HALLS.");
    putstringxy(2, 15, "SHE HEARS SOMETHING.");
    putstringxy(2, 17, "HE HEARS NOTHING.");
  } else {
    putstringxy(2, 10, "THE GIRL IS NOT");
    putstringxy(2, 12, "WHAT SHE SEEMS.");
    putstringxy(2, 15, "A VAMPIRE STRIKES.");
    putstringxy(2, 17, "CUT TO BLACK.");
  }
  putstringxy(4, 22, "BUTTON 1: CONTINUE");
}
static void draw_credits(void) {
  vdp_setup();
  clrscr();
  putstringxy(6, 5, "BUFFY THE VAMPIRE");
  putstringxy(10, 7, "SLAYER");
  putstringxy(7, 13, "WELCOME TO THE");
  putstringxy(9, 15, "HELLMOUTH");
  putstringxy(4, 22, "BUTTON 1: CONTINUE");
}
static void setup_dream_video(void) {
  cv_set_screen_active(false);
  cvu_vmemset(0, 0, 0x4000);
  cv_set_screen_mode(CV_SCREENMODE_BITMAP);
  cv_set_character_pattern_t(PATTERN);
  cv_set_color_table(COLOR);
  cv_set_image_table(IMAGE);
  cvu_memtovmemcpy(IMAGE, DREAM_IMAGE, 768);
  cv_set_screen_active(true);
}
static void show_dream_frame(byte frame) {
  byte page;
  cv_set_screen_active(false);
  /* Graphics II has three vertically banked 2 KB pattern/color pages.
   * Each montage frame stores 64 used tiles per page (512 bytes). */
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
static void start_dream(void) {
  current_screen = SCREEN_DREAM;
  dream_beat = 0;
  dream_timer = 0;
  dream_gap = 0;
  dream_finished = 0;
  setup_dream_video();
  show_dream_frame(0);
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
      current_screen = SCREEN_MORNING;
      draw_morning();
    } else {
      dream_gap = 0;
      dream_timer = 0;
      dream_beat++;
      show_dream_frame(dream_beat);
    }
  }
}
static void draw_morning(void) {
  vdp_setup();
  clrscr();
  putstringxy(8, 3, "SUNNYDALE");
  putstringxy(8, 5, "MORNING");
  putstringxy(2, 10, "BUFFY WAKES WITH");
  putstringxy(2, 12, "THE NIGHTMARE FADING.");
  putstringxy(2, 15, "TODAY IS HER FIRST");
  putstringxy(2, 17, "DAY AT SUNNYDALE HIGH.");
  putstringxy(4, 22, "THE STORY BEGINS...");
}
static void update_input(void) {
  struct cv_controller_state controller;
  byte buttons, pressed;
  cv_get_controller_state(&controller, 0);
  buttons = controller.joystick & (CV_FIRE_0 | CV_FIRE_1);
  pressed = buttons & (byte)~previous_buttons;
  previous_buttons = buttons;
  if (!(pressed & CV_FIRE_0)) return;
  switch (current_screen) {
    case SCREEN_TITLE:
      current_screen = SCREEN_TEASER; teaser_beat = 0; draw_teaser(); break;
    case SCREEN_TEASER:
      if (++teaser_beat >= 3) { current_screen = SCREEN_CREDITS; draw_credits(); }
      else draw_teaser();
      break;
    case SCREEN_CREDITS: start_dream(); break;
    case SCREEN_DREAM: /* The montage runs on its own; Button 1 skips to morning. */
      current_screen = SCREEN_MORNING; dream_finished = 1; draw_morning(); break;
    case SCREEN_MORNING: break;
  }
}
void main(void) {
  vdp_setup();
  draw_title();
  /* Register after the initial VDP setup, then explicitly enable display. */
  cv_set_vint_handler(&vint_handler);
  cv_set_screen_active(true);
  while (1) {
    wait_frame_ready();
    if (current_screen == SCREEN_DREAM) {
      update_input();
      if (current_screen == SCREEN_DREAM) update_dream();
    } else {
      update_input();
    }
  }
}
