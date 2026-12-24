/* 
    Originally created by hhoswaldo. I modified his code to suit my needs. 
    Repo source https://github.com/hhoswaldo/pico-keypad4x4
*/

#include "pico_keypad3x4.h"

#define GPIO_INPUT false
#define GPIO_OUTPUT true

uint _columns[3];
uint _rows[4];
char _matrix_values[12];

uint all_columns_mask = 0x0;
uint column_mask[4];

void pico_keypad_init(uint columns[3], uint rows[4], char matrix_values[12]) {
    for(int i = 0; i < 12; i++) 
        _matrix_values[i] = matrix_values[i];

    for(int i = 0; i < 3; i++) {
        _columns[i] = columns[i];
        gpio_init(_columns[i]);
        gpio_set_dir(_columns[i], GPIO_INPUT);
        all_columns_mask = all_columns_mask + (1 << _columns[i]);
        column_mask[i] = 1 << _columns[i];
    }
    for(int i = 0; i < 4; i++) {
        _rows[i] = rows[i]; 
        gpio_init(_rows[i]);
        gpio_set_dir(_rows[i], GPIO_OUTPUT);
        gpio_put(_rows[i], 1);
    }
}

