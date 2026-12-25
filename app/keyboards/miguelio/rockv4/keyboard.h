#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "bmk.h"

#define MATRIX_COLS 8
#define MATRIX_ROWS 9
#define LAYERS 2
#define ENCODERS 0
#define POWER_EXT true
#define RGB true
#define RGB_LEDS 14
#define BATTERY true

extern const uint16_t layers[LAYERS][MATRIX_COLS * MATRIX_ROWS + ENCODERS * ENCODER_PINS];

#endif
