#include <stdlib.h>
#include <pico/stdlib.h>
#include "lcd1602_i2c/lcd1602_i2c.h"
#include "pico_keypad3x4/pico_keypad3x4.h"

#define SDA 16
#define SCL 17
#define LED 14

int main() {
    stdio_init_all();
    gpio_init(LED);
    gpio_set_dir(LED, GPIO_OUT);
    LCD my_lcd;
    lcd_init(&my_lcd, 0x27, SDA, SCL, i2c0);
    char n1[20];

    for(int n = 10; n > 0; n--) {
        lcd_clear(&my_lcd);
        lcd_set_cursor_pos(&my_lcd, 1, 0);
        itoa(n, n1, 10);
        lcd_string(&my_lcd, n1);
        gpio_put(LED, 1);
        sleep_ms(200);
        gpio_put(LED, 0);
        sleep_ms(800);
    }

    lcd_set_backlight(&my_lcd, 0);
    lcd_set_display(&my_lcd, 0);

    while(true) 
        sleep_ms(1000);

    return 0;
}