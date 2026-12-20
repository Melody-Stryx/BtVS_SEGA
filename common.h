#ifndef COMMON_H
#define COMMON_H
#include <cv.h>
#include <cvu.h>
#include <stdint.h>
typedef unsigned char byte;
typedef unsigned short word;
#define PATTERN ((const cv_vmemp)0x0000)
#define IMAGE   ((const cv_vmemp)0x1800)
#define COLOR   ((const cv_vmemp)0x2000)
void vdp_setup(void);
void set_default_palette(void);
void clrscr(void);
void putstringxy(byte x, byte y, const char *s);
#endif
