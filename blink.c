#ifndef F_CPU
#define F_CPU 1000000UL // 1 МГц
#endif

#include <avr/io.h>
#include <util/delay.h>

#define SDA_PIN PC4
#define SCL_PIN PC5

// --- Програмний I2C (Bit-Bang) ---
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

void oled_cmd(uint8_t addr, uint8_t cmd) {
    soft_i2c_start();
    soft_i2c_write(addr);
    soft_i2c_write(0x00); // 0x00 = Команда
    soft_i2c_write(cmd);
    soft_i2c_stop();
}

void oled_data(uint8_t addr, uint8_t data) {
    soft_i2c_start();
    soft_i2c_write(addr);
    soft_i2c_write(0x40); // 0x40 = Дані
    soft_i2c_write(data);
    soft_i2c_stop();
}

void oled_init_addr(uint8_t addr) {
    uint8_t cmds[] = {
        0xAE,       // Display OFF
        0xD5, 0x80, // Clock Divide Ratio
        0xA8, 0x1F, // Multiplex Ratio (128x32)
        0xD3, 0x00, // Display Offset
        0x40,       // Start Line 0
        0x8D, 0x14, // Charge Pump ON
        0x20, 0x02, // Page Addressing Mode (НАДІЙНИЙ РЕЖИМ)
        0xA1,       // Flip Horizontal
        0xC8,       // Flip Vertical
        0xDA, 0x02, // COM Pins Config
        0x81, 0x8F, // Contrast
        0xD9, 0xF1, // Pre-charge
        0xDB, 0x40, // VCOMH Deselect
        0xA4,       // Output follows RAM
        0xA6,       // Normal display
        0xAF        // Display ON
    };

    for (uint8_t i = 0; i < sizeof(cmds); i++) {
        oled_cmd(addr, cmds[i]);
    }
}

// Встановлення курсора: page (0..3), col (0..127)
void oled_set_cursor(uint8_t addr, uint8_t page, uint8_t col) {
    oled_cmd(addr, 0xB0 + (page & 0x07));             // Вказуємо сторінку (0-3)
    oled_cmd(addr, 0x00 + (col & 0x0F));        // Молодша адреса колонки
    oled_cmd(addr, 0x10 + ((col >> 4) & 0x0F)); // Старша адреса колонки
}

// Очистка екрана по сторінках
void oled_clear(uint8_t addr) {
    for (uint8_t page = 0; page < 4; page++) {
        oled_set_cursor(addr, page, 0);
        for (uint8_t col = 0; col < 128; col++) {
            oled_data(addr, 0x00);
        }
    }
}

// Прості символи 8x8 (Page 1)
const uint8_t bmp_O[]     = { 0x3C, 0x42, 0x81, 0x81, 0x81, 0x81, 0x42, 0x3C };
const uint8_t bmp_K[]     = { 0xFF, 0x18, 0x24, 0x42, 0x81, 0x00, 0x00, 0x00 };
const uint8_t bmp_EXCL[]  = { 0x00, 0x00, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00 };
const uint8_t bmp_HEART[] = { 0x0C, 0x1E, 0x3E, 0x7C, 0x7C, 0x3E, 0x1E, 0x0C };

void draw_glyph(uint8_t addr, const uint8_t *glyph) {
    for (uint8_t i = 0; i < 8; i++) {
        oled_data(addr, glyph[i]);
    }
}

int main(void) {
    DDRB |= (1 << PB0); // Світлодіод на PB0 (Pin 14)

    _delay_ms(200);

    // Ініціалізація
    oled_init_addr(0x78);
    oled_init_addr(0x7C);

    _delay_ms(50);

    // 1. Очищаємо екран повністю
    oled_clear(0x78);
    oled_clear(0x7C);

    // 2. Ставимо курсор на 1-шу сторінку (центр екрана по вертикалі) і 10-ту колонку
    oled_set_cursor(0x78, 1, 10);
    oled_set_cursor(0x7C, 1, 10);

    // Малюємо "O K ! ♥"
    draw_glyph(0x78, bmp_O);     draw_glyph(0x7C, bmp_O);
    draw_glyph(0x78, bmp_K);     draw_glyph(0x7C, bmp_K);
    draw_glyph(0x78, bmp_EXCL);  draw_glyph(0x7C, bmp_EXCL);
    draw_glyph(0x78, bmp_HEART); draw_glyph(0x7C, bmp_HEART);

    // 3. Малюємо суцільну лінію на 3-й сторінці (знизу)
    oled_set_cursor(0x78, 3, 0);
    oled_set_cursor(0x7C, 3, 0);
    for (uint8_t i = 0; i < 128; i++) {
        oled_data(0x78, 0x80); // Нижній піксель у рядку
        oled_data(0x7C, 0x80);
    }

    while (1) {
        PORTB ^= (1 << PB0); // Індикатор роботи МК
        _delay_ms(500);
    }
}