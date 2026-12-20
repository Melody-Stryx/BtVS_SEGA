/*
 * Buffy the Vampire Slayer - Sega Master System
 * Opening sequence prototype: teaser, title card, Buffy's nightmare, morning.
 *
 * Target: 8bitworkshop / sms-sms-libcv
 * Button 1 advances each cinematic beat.
 */

#include <cv.h>
#include <cvu.h>
#include <cv_input.h>

#include "common.h"
#include "episode_data.h"
#include "dream_data.h"
//#link "common.c"
//#link "chr_generic.c"

extern const unsigned char CHR_GENERIC[8192];

#define SCREEN_TITLE 0
#define SCREEN_TEASER 1
#define SCREEN_CREDITS 2
#define SCREEN_DREAM 3
#define SCREEN_MORNING 4

static byte current_screen = SCREEN_TITLE;
static byte previous_buttons = 0;
static byte teaser_beat = 0;
static byte dream_beat = 0;

static void setup_graphics(void) {
  cvu_memtovmemcpy(PATTERN, CHR_GENERIC, sizeof(CHR_GENERIC));
  set_default_palette();
  cv_set_colors(CV_COLOR_BLACK, CV_COLOR_BLACK);
}

static void draw_title(void) {
  clrscr();
  putstringxy(5, 5, "BUFFY THE VAMPIRE");
  putstringxy(10, 7, "SLAYER");
  putstringxy(6, 12, "SEGA MASTER SYSTEM");
  putstringxy(8, 18, "PRESS BUTTON 1");
  putstringxy(9, 20, "TO BEGIN");
}

static void draw_teaser(void) {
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
  clrscr();
  putstringxy(6, 5, "BUFFY THE VAMPIRE");
  putstringxy(10, 7, "SLAYER");
  putstringxy(7, 13, "WELCOME TO THE");
  putstringxy(9, 15, "HELLMOUTH");
  putstringxy(4, 22, "BUTTON 1: CONTINUE");
}

static void draw_dream(void) {
  clrscr();
  putstringxy(8, 2, "BUFFY'S DREAM");
  putstringxy(2, 9, DREAM_BEATS[dream_beat].line1);
  putstringxy(2, 11, DREAM_BEATS[dream_beat].line2);
  putstringxy(2, 13, DREAM_BEATS[dream_beat].line3);
  putstringxy(2, 15, DREAM_BEATS[dream_beat].line4);
  putstringxy(4, 22, "BUTTON 1: CONTINUE");
}

static void draw_morning(void) {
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
  byte buttons;
  byte pressed;

  cv_get_controller_state(&controller, 0);
  buttons = controller.joystick & (CV_FIRE_0 | CV_FIRE_1);
  pressed = buttons & (byte)~previous_buttons;
  previous_buttons = buttons;

  if (!(pressed & CV_FIRE_0)) return;

  switch (current_screen) {
    case SCREEN_TITLE:
      current_screen = SCREEN_TEASER;
      teaser_beat = 0;
      draw_teaser();
      break;
    case SCREEN_TEASER:
      if (++teaser_beat >= 3) {
        current_screen = SCREEN_CREDITS;
        draw_credits();
      } else {
        draw_teaser();
      }
      break;
    case SCREEN_CREDITS:
      current_screen = SCREEN_DREAM;
      dream_beat = 0;
      draw_dream();
      break;
    case SCREEN_DREAM:
      if (++dream_beat >= DREAM_BEAT_COUNT) {
        current_screen = SCREEN_MORNING;
        draw_morning();
      } else {
        draw_dream();
      }
      break;
    case SCREEN_MORNING:
      /* Next milestone: school arrival and the first explorable area. */
      break;
  }
}

void main(void) {
  vdp_setup();
  setup_graphics();
  cv_set_vint_handler(&vint_handler);
  cv_set_screen_active(true);

  draw_title();

  while (1) {
    wait_vsync();
    update_input();
  }
}
