#ifndef F_CPU
#define F_CPU 1000000UL /* 1 MHz */
#endif

#include <avr/io.h>
#include <util/delay.h>

#include "oled.h"
#include "oled_text.h"

#define OLED_ADDR_A 0x78
#define OLED_ADDR_B 0x7C

/* "HELLO WORLD!" = 12 glyphs * 8 px = 96 px → center at col 16 on 128 px */
#define HELLO_TEXT "HELLO WORLD!"
#define HELLO_PAGE 1
#define HELLO_COL  16

int main(void) {
    DDRB |= (1 << PB0); /* LED on PB0 (pin 14) */

    _delay_ms(200);

    oled_init(OLED_ADDR_A);
    oled_init(OLED_ADDR_B);

    _delay_ms(50);

    oled_clear(OLED_ADDR_A);
    oled_clear(OLED_ADDR_B);

    oled_draw_text(OLED_ADDR_A, HELLO_PAGE, HELLO_COL, HELLO_TEXT);
    oled_draw_text(OLED_ADDR_B, HELLO_PAGE, HELLO_COL, HELLO_TEXT);

    while (1) {
        PORTB ^= (1 << PB0); /* MCU activity indicator */
        _delay_ms(500);
    }
}
