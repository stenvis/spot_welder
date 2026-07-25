#ifndef OLED_H
#define OLED_H

#include <stdint.h>

void oled_cmd(uint8_t addr, uint8_t cmd);
void oled_data(uint8_t addr, uint8_t data);
void oled_init(uint8_t addr);
void oled_set_cursor(uint8_t addr, uint8_t page, uint8_t col);
void oled_clear(uint8_t addr);

#endif
