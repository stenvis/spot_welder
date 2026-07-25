#!/bin/bash

set -e

MCU="atmega8"
PROGRAMMER="usbasp"
SRCS="blink.c soft_i2c.c oled.c oled_text.c adc.c"

echo "🔧 Compiling..."

avr-gcc -mmcu=$MCU -DF_CPU=1000000UL -Os -o blink.elf $SRCS

echo "🔄 Converting to HEX..."

avr-objcopy -O ihex blink.elf blink.hex

echo "🚀 Flashing..."

avrdude -c $PROGRAMMER -p m8 -B 10 -U flash:w:blink.hex:i

echo "✅ Done!"
