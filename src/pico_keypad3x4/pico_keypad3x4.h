/* 
    Originally created by hhoswaldo. I modified his code to suit my needs. 
    Repo source https://github.com/hhoswaldo/pico-keypad4x4
*/

#ifndef PICO_KEYPAD3X4_H
#define PICO_KEYPAD3X4_H

#include "pico/stdlib.h"
#include "hardware/timer.h"

void pico_keypad_init(uint columns[3], uint rows[4], char matrix_val[12]);

char pico_keypad_get_key(void);

void pico_keypad_irl_enable(bool enable, gpio_irq_callback_t callback);

#endif