#include "bband.h"
#include "config_pin.h"
#include "T_ILI9341.h"
#include "glcdfont.h"
#include "stm32f1xx_hal.h"

#define pgm_read_byte(addr) (*(const unsigned char *)(addr))

#ifndef abs
 #define abs(a) ((a) < 0 ? -(a) : (a))
#endif

#ifndef _swap_int16_t
 #define _swap_int16_t(a, b) { int16_t t = a; a = b; b = t; }
#endif





