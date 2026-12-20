#include "common.h"
#include <string.h>
/* 8bitworkshop's SMS LibCV target exposes the BIOS font bitmap at 0x006c. */
uintptr_t __at(0x6c) font_bitmap_0;
void set_default_palette(void) { cv_set_colors(CV_COLOR_WHITE, CV_COLOR_BLACK); }
void vdp_setup(void) {
  cv_set_screen_active(false);
  cvu_vmemset(0, 0, 0x4000);
  cv_set_screen_mode(CV_SCREENMODE_STANDARD);
  cv_set_character_pattern_t(PATTERN);
  cv_set_color_table(COLOR);
  cv_set_image_table(IMAGE);
  cvu_memtovmemcpy(PATTERN, (void *)(font_bitmap_0 - '0' * 8), 2048);
  set_default_palette();
  cvu_vmemset(IMAGE, ' ', 32 * 24);
  cv_set_screen_active(true);
}
void clrscr(void) { cvu_vmemset(IMAGE, ' ', 32 * 24); }
void putstringxy(byte x, byte y, const char *s) {
  cvu_memtovmemcpy(IMAGE + (word)y * 32 + x, s, strlen(s));
}
