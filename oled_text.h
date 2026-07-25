#ifndef OLED_TEXT_H
#define OLED_TEXT_H

#include <stdint.h>

#define OLED_GLYPH_WIDTH 8

/* Draw one 8x8 glyph at the current cursor position. */
void oled_draw_glyph(uint8_t addr, const uint8_t *glyph);

/* Draw a null-terminated string of known glyphs at page/col.
 * Supported chars: A-Z, 0-9, space, !, heart as '\x03' or via oled_draw_heart().
 * Unknown characters are skipped as blank 8px gaps.
 */
void oled_draw_text(uint8_t addr, uint8_t page, uint8_t col, const char *text);

/* Convenience: draw a heart glyph at the current cursor. */
void oled_draw_heart(uint8_t addr);

#endif
