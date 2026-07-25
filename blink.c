#ifndef F_CPU
#define F_CPU 1000000UL /* 1 MHz */
#endif

#include <avr/io.h>
#include <util/delay.h>

#include "adc.h"
#include "oled.h"
#include "oled_text.h"

/* Potentiometer on ADC0/PC0 (pin 23) → pulse width 0..100 ms */
#define PULSE_MS_MAX 100

/* "XXX MS" = 6 glyphs * 8 px = 48 px → center at col 40 */
#define VALUE_PAGE 1
#define VALUE_COL  40

static uint8_t adc_to_ms(uint16_t raw) {
    /* Map 0..1023 → 0..100 */
    return (uint8_t)(((uint32_t)raw * PULSE_MS_MAX) / 1023U);
}

/* Fixed-width "XXX MS" so redraws do not leave stale digits. */
static void format_ms(uint8_t ms, char *buf) {
    buf[0] = (char)('0' + (ms / 100));
    buf[1] = (char)('0' + ((ms / 10) % 10));
    buf[2] = (char)('0' + (ms % 10));
    buf[3] = ' ';
    buf[4] = 'M';
    buf[5] = 'S';
    buf[6] = '\0';
}

int main(void) {
    char line[7];
    uint8_t last_ms = 0xFF;

    DDRB |= (1 << PB0); /* LED on PB0 (pin 14) */

    _delay_ms(200);

    adc_init();
    oled_init();
    _delay_ms(50);

    oled_clear();
    oled_draw_text(0, 40, "PULSE");

    while (1) {
        uint8_t ms = adc_to_ms(adc_read());

        if (ms != last_ms) {
            format_ms(ms, line);
            oled_draw_text(VALUE_PAGE, VALUE_COL, line);
            last_ms = ms;
        }

        PORTB ^= (1 << PB0);
        _delay_ms(50);
    }
}
