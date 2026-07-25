#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/* Init ADC0 (PC0) with AVCC reference. */
void adc_init(void);

/* Blocking single conversion on ADC0, returns 0..1023. */
uint16_t adc_read(void);

/* Average of 16 consecutive conversions (noise filter). */
uint16_t adc_read_smooth(void);

#endif
