#include "adc.h"

#include <avr/io.h>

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
