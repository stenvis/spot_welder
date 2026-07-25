#ifndef OLED_H
#define OLED_H

#include <stdint.h>

/* 7-bit I2C address shifted left (SSD1306 SA0 = 0 → 0x78) */
#define OLED_ADDR 0x78

void oled_cmd(uint8_t cmd);
void oled_data(uint8_t data);
void oled_init(void);
void oled_set_cursor(uint8_t page, uint8_t col);
void oled_clear(void);

#endif
