# Spot Welder

Firmware for a spot welder controller based on **ATmega8**.

The repository currently contains a test firmware: software I2C, initialization of two OLED SSD1306 displays (128×32), and a status LED on `PB0`.

---

## Hardware

| Parameter | Value |
|---|---|
| MCU | ATmega8 |
| Clock | 1 MHz (`F_CPU`) |
| Programmer | USBasp |
| Displays | 2× OLED SSD1306 128×32 (I2C) |
| Indicator | LED on `PB0` (pin 14) |

### I2C pinout

| Signal | MCU pin |
|---|---|
| SDA | `PC4` |
| SCL | `PC5` |

Display addresses in firmware: `0x78` and `0x7C`.

---

## Features

- Software (bit-bang) I2C
- OLED SSD1306 init in Page Addressing Mode
- Screen clear, cursor, simple 8×8 glyphs
- Blinking LED as MCU activity indicator

Planned: **Pin Change Interrupt (PCINT)** and Idle / Power-down sleep modes.

---

## Requirements

- [avr-gcc](https://gcc.gnu.org/wiki/avr-gcc)
- avr-libc
- avrdude
- USBasp programmer

On Debian / Ubuntu:

```bash
sudo apt install gcc-avr avr-libc avrdude
```

---

## Build and flash

Quick way — use the script:

```bash
./program.sh
```

It compiles, converts to HEX, and flashes via USBasp.

Or manually:

```bash
avr-gcc -mmcu=atmega8 -DF_CPU=1000000UL -Os -o blink.elf \
  blink.c soft_i2c.c oled.c oled_text.c
avr-objcopy -O ihex blink.elf blink.hex
avrdude -c usbasp -p m8 -B 10 -U flash:w:blink.hex:i
```

---

## Repository layout

```
.
├── blink.c          # app entry (LED + demo screen)
├── soft_i2c.c/.h    # software I2C
├── oled.c/.h        # SSD1306 primitives
├── oled_text.c/.h   # 8x8 font and text drawing
├── program.sh       # build and flash
├── .gitignore
└── README.md
```

Build artifacts (`blink.elf`, `blink.hex`) are gitignored.
