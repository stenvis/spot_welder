#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include "soft_i2c.h"

#include <avr/io.h>
#include <util/delay.h>

#define SDA_PIN PC4
#define SCL_PIN PC5

static inline void i2c_scl_hi(void) { DDRC &= ~(1 << SCL_PIN); }
static inline void i2c_scl_lo(void) { DDRC |= (1 << SCL_PIN); PORTC &= ~(1 << SCL_PIN); }

static inline void i2c_sda_hi(void) { DDRC &= ~(1 << SDA_PIN); }
static inline void i2c_sda_lo(void) { DDRC |= (1 << SDA_PIN); PORTC &= ~(1 << SDA_PIN); }

void soft_i2c_start(void) {
    i2c_sda_hi(); i2c_scl_hi(); _delay_us(10);
    i2c_sda_lo(); _delay_us(10);
    i2c_scl_lo(); _delay_us(10);
}

void soft_i2c_stop(void) {
    i2c_sda_lo(); i2c_scl_hi(); _delay_us(10);
    i2c_sda_hi(); _delay_us(10);
}

void soft_i2c_write(uint8_t b) {
    for (uint8_t i = 0; i < 8; i++) {
        if (b & 0x80) i2c_sda_hi();
        else          i2c_sda_lo();
        b <<= 1;
        _delay_us(5);
        i2c_scl_hi(); _delay_us(10);
        i2c_scl_lo(); _delay_us(5);
    }
    i2c_sda_hi();
    i2c_scl_hi(); _delay_us(10);
    i2c_scl_lo(); _delay_us(10);
}
