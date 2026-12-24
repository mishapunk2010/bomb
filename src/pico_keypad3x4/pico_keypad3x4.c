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

char pico_keypad_get_key(void) {
    int row;
    uint32_t cols;
    bool pressed = false;

    cols = gpio_get_all();
    cols = cols & all_columns_mask;

    if(cols == 0x0)
        return 0;

    for(int i = 0; i < 4; i++)
        gpio_put(_rows[i], 0);

    for(row = 0; row < 4; row++) {
        gpio_put(_rows[row], 1);
        busy_wait_us(10000);
        cols = gpio_get_all();
        gpio_put(_rows[row], 0);
        cols = cols & all_columns_mask;
        if(cols != 0x0)
            break;
    }
    for(int i = 0; i < 4; i++) 
        gpio_put(_rows[i], 1);
    
    if(cols == column_mask[0]) 
        return (char)_matrix_values[row * 4 + 0];
    else if(cols == column_mask[1])
        return (char)_matrix_values[row * 4 + 1];
    else if(cols == column_mask[2])
        return (char)_matrix_values[row * 4 + 2];
    else if(cols == column_mask[3])
        return (char)_matrix_values[row * 4 + 3];
    else
        return 0;

}
void pico_keypad_irq_enable(bool enable, gpio_irq_callback_t callback) {
    for(int i = 0; i < 4; i++)
        gpio_set_irq_enabled_with_callback(_columns[i], 0x0, enable, callback);
}
    


