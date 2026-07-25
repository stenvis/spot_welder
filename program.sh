#!/bin/bash

set -e  # зупиняє скрипт якщо є помилка

MCU="atmega8"
PROGRAMMER="usbasp"

echo "🔧 Компіляція..."

avr-gcc -mmcu=$MCU -DF_CPU=1000000UL -Os -o blink.elf blink.c

echo "🔄 Конвертація в HEX..."

avr-objcopy -O ihex blink.elf blink.hex

echo "🚀 Прошивка..."

avrdude -c $PROGRAMMER -p m8 -B 10 -U flash:w:blink.hex:i

echo "✅ Готово!"
