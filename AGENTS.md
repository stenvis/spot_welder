# AGENTS.md

## Cursor Cloud specific instructions

This repo is **bare-metal AVR firmware** for an ATmega8 spot-welder controller
(single source file `blink.c`). There is no package manager, server, or web UI —
the "build" is cross-compiling C to an Intel HEX image, and the "run" target is a
physical chip. Standard build/flash commands live in `README.md`.

### Build (the core dev workflow)
Compile + convert to HEX directly (do not run `./program.sh` for build-only, see below):

```bash
avr-gcc -mmcu=atmega8 -DF_CPU=1000000UL -Os -o blink.elf blink.c
avr-objcopy -O ihex blink.elf blink.hex
```

`F_CPU` is 1 MHz; `blink.elf`/`blink.hex` are gitignored build artifacts.

### Flashing — NOT possible in the cloud VM
`./program.sh` compiles *and* flashes via `avrdude -c usbasp` (USBasp programmer).
The flash step **requires physical hardware and will fail in the cloud VM** with a
programmer/USB error. Because the script uses `set -e`, running it as-is aborts at
the `avrdude` step. For headless verification, run the two build commands above
instead of the full script.

### Running / testing without hardware — use simavr
There is no OLED/LED hardware in the VM. To prove the firmware actually executes,
simulate it with `simavr` (installed by the update script). A quick smoke run:

```bash
simavr -m atmega8 -f 1000000 blink.elf   # runs firmware (loops forever; Ctrl-C to stop)
```

For richer evidence (LED blink timing + I2C init), a small `libsimavr` harness that
registers IRQ callbacks on `PB0` (LED) and `PC4/PC5` (soft-I2C) works well. Note:
the I2C is **open-drain bit-bang via DDRC toggling**, so simavr's pin-value IRQ
under-reports SDA/SCL edges — the ~2.77 s of simulated boot time before the first
main-loop LED toggle is the reliable signal that the dual-OLED I2C init + screen
clear + glyph draw ran. After init the LED (`PB0`) toggles every 500 ms, matching
`_delay_ms(500)`.

### Lint
No linter is configured. Compiling with `-Wall -Wextra` is the practical lint step:

```bash
avr-gcc -Wall -Wextra -mmcu=atmega8 -DF_CPU=1000000UL -Os -c blink.c -o /dev/null
```
