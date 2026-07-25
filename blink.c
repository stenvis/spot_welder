#ifndef F_CPU
#define F_CPU 1000000UL /* 1 MHz */
#endif

#include <avr/io.h>
#include <util/delay.h>

#include "oled.h"
#include "oled_text.h"

#define OLED_ADDR_A 0x78
#define OLED_ADDR_B 0x7C

int main(void) {
    DDRB |= (1 << PB0); /* LED on PB0 (pin 14) */

    _delay_ms(200);

    oled_init(OLED_ADDR_A);
    oled_init(OLED_ADDR_B);

    _delay_ms(50);

    oled_clear(OLED_ADDR_A);
    oled_clear(OLED_ADDR_B);

    /* "OK!" + heart on both displays */
    oled_draw_text(OLED_ADDR_A, 1, 10, "OK!");
    oled_draw_text(OLED_ADDR_B, 1, 10, "OK!");
    oled_draw_heart(OLED_ADDR_A);
    oled_draw_heart(OLED_ADDR_B);

    /* Bottom line on page 3 */
    oled_set_cursor(OLED_ADDR_A, 3, 0);
    oled_set_cursor(OLED_ADDR_B, 3, 0);
    for (uint8_t i = 0; i < 128; i++) {
        oled_data(OLED_ADDR_A, 0x80);
        oled_data(OLED_ADDR_B, 0x80);
    }

    while (1) {
        PORTB ^= (1 << PB0); /* MCU activity indicator */
        _delay_ms(500);
    }
}
