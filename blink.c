#ifndef F_CPU
#define F_CPU 1000000UL /* 1 MHz */
#endif

#include <avr/io.h>
#include <util/delay.h>

#include "adc.h"
#include "oled.h"
#include "oled_text.h"

/* Potentiometer on ADC0/PC0 (pin 23) → LED blink delay 0..1000 ms */
#define PULSE_MS_MAX 1000U

/* Ignore ADC noise smaller than this (counts). ~2 ms at 0..1000 scale. */
#define ADC_HYST 2U

/* "XXXX MS" = 7 glyphs * 8 px = 56 px → center at col 36 */
#define VALUE_PAGE 1
#define VALUE_COL  36

static uint16_t adc_to_ms(uint16_t raw) {
    /* Map 0..1023 → 0..1000 */
    return (uint16_t)(((uint32_t)raw * PULSE_MS_MAX) / 1023U);
}

static uint16_t adc_abs_diff(uint16_t a, uint16_t b) {
    return (a > b) ? (uint16_t)(a - b) : (uint16_t)(b - a);
}

/* Fixed-width "XXXX MS" so redraws do not leave stale digits. */
static void format_ms(uint16_t ms, char *buf) {
    buf[0] = (char)('0' + (ms / 1000));
    buf[1] = (char)('0' + ((ms / 100) % 10));
    buf[2] = (char)('0' + ((ms / 10) % 10));
    buf[3] = (char)('0' + (ms % 10));
    buf[4] = ' ';
    buf[5] = 'M';
    buf[6] = 'S';
    buf[7] = '\0';
}

/* Runtime-friendly delay; _delay_ms() needs a compile-time constant. */
static void delay_ms_var(uint16_t ms) {
    while (ms--) {
        _delay_ms(1);
    }
}

int main(void) {
    char line[8];
    uint16_t last_raw = 0xFFFF;
    uint16_t ms = 0;

    DDRB |= (1 << PB0); /* LED on PB0 (pin 14) */
    PORTB &= ~(1 << PB0);

    _delay_ms(200);

    adc_init();
    oled_init();
    _delay_ms(50);

    oled_clear();
    oled_draw_text(0, 40, "PULSE");

    while (1) {
        uint16_t raw = adc_read_smooth();

        /* Update ms only when smoothed ADC moves past the dead zone. */
        if (last_raw == 0xFFFF || adc_abs_diff(raw, last_raw) > ADC_HYST) {
            last_raw = raw;
            ms = adc_to_ms(raw);
            format_ms(ms, line);
            oled_draw_text(VALUE_PAGE, VALUE_COL, line);
        }

        if (ms == 0) {
            PORTB &= ~(1 << PB0); /* off at 0 ms */
            _delay_ms(20);        /* still sample the pot */
        } else {
            PORTB ^= (1 << PB0);  /* toggle every `ms` */
            delay_ms_var(ms);
        }
    }
}
