#include "oled.h"
#include "soft_i2c.h"

#include <avr/pgmspace.h>

void oled_cmd(uint8_t addr, uint8_t cmd) {
    soft_i2c_start();
    soft_i2c_write(addr);
    soft_i2c_write(0x00); /* command */
    soft_i2c_write(cmd);
    soft_i2c_stop();
}

void oled_data(uint8_t addr, uint8_t data) {
    soft_i2c_start();
    soft_i2c_write(addr);
    soft_i2c_write(0x40); /* data */
    soft_i2c_write(data);
    soft_i2c_stop();
}

void oled_init(uint8_t addr) {
    static const uint8_t cmds[] PROGMEM = {
        0xAE,       /* Display OFF */
        0xD5, 0x80, /* Clock Divide Ratio */
        0xA8, 0x1F, /* Multiplex Ratio (128x32) */
        0xD3, 0x00, /* Display Offset */
        0x40,       /* Start Line 0 */
        0x8D, 0x14, /* Charge Pump ON */
        0x20, 0x02, /* Page Addressing Mode */
        0xA1,       /* Flip Horizontal */
        0xC8,       /* Flip Vertical */
        0xDA, 0x02, /* COM Pins Config */
        0x81, 0x8F, /* Contrast */
        0xD9, 0xF1, /* Pre-charge */
        0xDB, 0x40, /* VCOMH Deselect */
        0xA4,       /* Output follows RAM */
        0xA6,       /* Normal display */
        0xAF        /* Display ON */
    };

    for (uint8_t i = 0; i < sizeof(cmds); i++) {
        oled_cmd(addr, pgm_read_byte(&cmds[i]));
    }
}

void oled_set_cursor(uint8_t addr, uint8_t page, uint8_t col) {
    oled_cmd(addr, 0xB0 + (page & 0x07));
    oled_cmd(addr, 0x00 + (col & 0x0F));
    oled_cmd(addr, 0x10 + ((col >> 4) & 0x0F));
}

void oled_clear(uint8_t addr) {
    for (uint8_t page = 0; page < 4; page++) {
        oled_set_cursor(addr, page, 0);
        for (uint8_t col = 0; col < 128; col++) {
            oled_data(addr, 0x00);
        }
    }
}
