/* 
    Originally created by hhoswaldo. I modified his code to suit my needs. 
    Repo source https://github.com/hhoswaldo/pico-keypad4x4
*/

#include "pico_keypad3x4.h"
#include <hardware/gpio.h>
#include <hardware/timer.h>

#define GPIO_INPUT false
#define GPIO_OUTPUT true

uint _columns[3];
uint _rows[4];
char _matrix_values[12];

uint all_columns_mask = 0x0;
uint column_mask[3];

void pico_keypad_init(uint columns[3], uint rows[4], char matrix_values[12]) {
    for(int i = 0; i < 12; i++) 
        _matrix_values[i] = matrix_values[i];

    for(int i = 0; i < 3; i++) {
        _columns[i] = columns[i];
        gpio_init(_columns[i]);
        gpio_set_dir(_columns[i], GPIO_INPUT);
        gpio_pull_down(_columns[i]);
        column_mask[i] = 1u << _columns[i];
        all_columns_mask |= column_mask[i];
    }
    for(int i = 0; i < 4; i++) {
        _rows[i] = rows[i]; 
        gpio_init(_rows[i]);
        gpio_set_dir(_rows[i], GPIO_OUTPUT);
        gpio_put(_rows[i], 1);
    }
}

char pico_keypad_get_key(void) {
    int row;
    uint32_t cols = gpio_get_all() & all_columns_mask;

    if(cols == 0)
        return 0;

    bool pressed = false;

    cols = gpio_get_all();
    cols = cols & all_columns_mask;

    for(int i = 0; i < 4; i++)
        gpio_put(_rows[i], 0);

    for(row = 0; row < 4; row++) {
        gpio_put(_rows[row], 1);
        busy_wait_us(10);
        cols = gpio_get_all() & all_columns_mask;
        gpio_put(_rows[row], 0);
        if(cols != 0)
            break;
    }
    
    for(int i = 0; i < 4; i++) 
        gpio_put(_rows[i], 1);
    
    for(int col = 0; col < 3; col++) 
        if(cols == column_mask[col])
            return _matrix_values[row * 3 + col];

    return 0;
}

void pico_keypad_irq_enable(bool enable, gpio_irq_callback_t callback) {
    for(int i = 0; i < 4; i++)
        gpio_set_irq_enabled_with_callback(_columns[i], GPIO_IRQ_EDGE_RISE, enable, callback);
}
    


