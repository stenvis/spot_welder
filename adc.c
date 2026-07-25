#include "adc.h"

#include <avr/io.h>

#define ADC_SMOOTH_SAMPLES 16U

void adc_init(void) {
    /* AVCC as reference, channel ADC0 (PC0). */
    ADMUX = (1 << REFS0);

    /*
     * Enable ADC. At F_CPU=1 MHz use prescaler 8 → 125 kHz
     * (within the recommended 50..200 kHz ADC clock range).
     */
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(void) {
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) {
        /* wait */
    }
    return ADC;
}

uint16_t adc_read_smooth(void) {
    uint32_t sum = 0;

    for (uint8_t i = 0; i < ADC_SMOOTH_SAMPLES; i++) {
        sum += adc_read();
    }

    return (uint16_t)(sum / ADC_SMOOTH_SAMPLES);
}
