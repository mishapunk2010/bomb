#include <pico/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <pico/stdlib.h>
#include "lcd1602_i2c/lcd1602_i2c.h"
#include "pico_keypad3x4/pico_keypad3x4.h"

#define SDA 16
#define SCL 17
#define LED 14

#define BUF_SIZE 17

uint rows[4] = { 13, 12, 11, 10 };
uint columns[3] = { 9, 8, 7 };
char matrix[12] = {
    '1', '2', '3',
    '4', '5', '6',
    '7', '8', '9',
    '*', '0', '#'
};

int main() {
    stdio_init_all();
    gpio_init(LED);
    gpio_set_dir(LED, GPIO_OUT);
    LCD my_lcd;
    lcd_init(&my_lcd, 0x27, SDA, SCL, i2c0);

    pico_keypad_init(columns, rows, matrix); 
    int password = 58345576;
    char buf[BUF_SIZE] = {0};
    size_t len = 0;
    char last = 0;

    lcd_clear(&my_lcd);

    while(true) {
        char key = pico_keypad_get_key();
        bool new_press = (key != 0 && key != last);
        last = key;

        if(new_press) {
            if(key == '#')
                break;

            if(key == '*') {
                if(len > 0)
                    buf[len--] = '\0';
            } 

            else if(len < BUF_SIZE - 1) {
                buf[len++] = key;
                buf[len] = '\0';    
            }

            lcd_clear(&my_lcd);
            lcd_string(&my_lcd, buf);
        }   
        sleep_ms(40);
    }

    char num[20];
    if(strtol(buf, NULL, 10) == password) {
        for(int n = 10; n > 0; n--) {
            lcd_set_cursor_pos(&my_lcd, 1, 0);
            snprintf(num, sizeof(num), "%2d", n);
            lcd_string(&my_lcd, num);
            gpio_put(LED, 1);
            sleep_ms(200);
            gpio_put(LED, 0);
            sleep_ms(800);
        }
        lcd_clear(&my_lcd);
        lcd_string(&my_lcd, "!Allahu Akbar!");
        sleep_ms(2000);
        lcd_set_backlight(&my_lcd, 0);
        lcd_set_display(&my_lcd, 0);
    }

    else {
        lcd_clear(&my_lcd);
        lcd_string(&my_lcd, "poshel nahuy");
        sleep_ms(2000);
        lcd_set_backlight(&my_lcd, 0);
        lcd_set_display(&my_lcd, 0);
    }

    while(true) 
        sleep_ms(1000);

    return 0;
}