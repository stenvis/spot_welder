#ifndef SOFT_I2C_H
#define SOFT_I2C_H

#include <stdint.h>

void soft_i2c_start(void);
void soft_i2c_stop(void);
void soft_i2c_write(uint8_t b);

#endif
