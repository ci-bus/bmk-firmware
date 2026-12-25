#include "keyboard.h"

const uint16_t pin_cols[MATRIX_COLS] = {
    PRO_MICRO_D1,
    PRO_MICRO_D0,
    PRO_MICRO_D2,
    PRO_MICRO_D8,
    PRO_MICRO_D9,
    PRO_MICRO_D20,
    PRO_MICRO_D10,
    PRO_MICRO_D21,
};

const uint16_t pin_rows[MATRIX_ROWS] = {
    PRO_MICRO_D4,
    PRO_MICRO_D5,
    PRO_MICRO_D7,
    PRO_MICRO_D6,
    PRO_MICRO_D18,
    PRO_MICRO_D19,
    PRO_MICRO_D15,
    PRO_MICRO_D14,
    PRO_MICRO_D16,
};

const uint16_t pin_power_ext = BOARD_POWER_EXT_PIN;

const uint16_t pin_rgb = PRO_MICRO_D3;
