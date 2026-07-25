avr-gcc -mmcu=atmega8 -Os -o blink.elf blink.c
avr-objcopy -O ihex blink.elf blink.hex
avrdude -c usbasp -p m8 -B 10 -U flash:w:blink.hex:i


pin change interrupt (PCINT) + sleep mode Idle/Power-down.
