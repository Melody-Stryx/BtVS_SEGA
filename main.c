/*
 * Buffy the Vampire Slayer - Sega Master System
 * First milestone: title screen and episode introduction.
 *
 * Target: 8bitworkshop / sms-sms-libcv
 * Controls: Button 1 advances the introduction.
 */

#include <cv.h>
#include <cvu.h>
#include <cv_input.h>

#include "common.h"
//#link "common.c"
//#link "chr_generic.c"

extern const unsigned char CHR_GENERIC[8192];

#define SCREEN_TITLE 0
#define SCREEN_INTRO 1

static byte current_screen = SCREEN_TITLE;
static byte previous_buttons = 0;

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

static void draw_intro(void) {
  clrscr();
  putstringxy(2, 2, "SEASON 1 - EPISODE 1");
  putstringxy(4, 4, "WELCOME TO THE");
  putstringxy(10, 5, "HELLMOUTH");

  putstringxy(2, 9, "SUNNYDALE, CALIFORNIA");
  putstringxy(2, 12, "A NEW SCHOOL. A NEW");
  putstringxy(2, 13, "BEGINNING. THE OLD");
  putstringxy(2, 14, "NIGHTMARES FOLLOW.");

  putstringxy(2, 20, "BUTTON 1: CONTINUE");
  putstringxy(2, 23, "PROTOTYPE BUILD 0.1");
}

static void update_input(void) {
  struct cv_controller_state controller;
  byte buttons;
  byte pressed;

  cv_get_controller_state(&controller, 0);
  buttons = controller.joystick & (CV_FIRE_0 | CV_FIRE_1);
  pressed = buttons & (byte)~previous_buttons;
  previous_buttons = buttons;

  if (pressed & CV_FIRE_0) {
    if (current_screen == SCREEN_TITLE) {
      current_screen = SCREEN_INTRO;
      draw_intro();
    }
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
