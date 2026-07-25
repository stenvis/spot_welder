# Spot Welder

Прошивка контролера точкового зварювання на **ATmega8**.

Наразі в репозиторії — тестова прошивка: програмний I2C, ініціалізація двох OLED SSD1306 (128×32) і індикація роботи світлодіодом на `PB0`.

---

## Апаратна частина

| Параметр | Значення |
|---|---|
| МК | ATmega8 |
| Тактова частота | 1 МГц (`F_CPU`) |
| Програматор | USBasp |
| Дисплеї | 2× OLED SSD1306 128×32 (I2C) |
| Індикатор | LED на `PB0` (pin 14) |

### Розпіновка I2C

| Сигнал | Пін МК |
|---|---|
| SDA | `PC4` |
| SCL | `PC5` |

Адреси дисплеїв у прошивці: `0x78` та `0x7C`.

---

## Можливості

- програмний (bit-bang) I2C
- ініціалізація OLED SSD1306 у Page Addressing Mode
- очистка екрана, курсор, прості гліфи 8×8
- мигання LED як індикатор роботи МК

Планується: **Pin Change Interrupt (PCINT)** і режими сну Idle / Power-down.

---

## Вимоги

- [avr-gcc](https://gcc.gnu.org/wiki/avr-gcc)
- avr-libc
- avrdude
- програматор USBasp

На Debian / Ubuntu:

```bash
sudo apt install gcc-avr avr-libc avrdude
```

---

## Збірка та прошивка

Швидкий спосіб — скрипт:

```bash
./program.sh
```

Він виконує компіляцію, конвертацію в HEX і прошивку через USBasp.

Або вручну:

```bash
avr-gcc -mmcu=atmega8 -DF_CPU=1000000UL -Os -o blink.elf blink.c
avr-objcopy -O ihex blink.elf blink.hex
avrdude -c usbasp -p m8 -B 10 -U flash:w:blink.hex:i
```

---

## Структура репозиторію

```
.
├── blink.c        # прошивка (I2C + OLED + LED)
├── program.sh     # збірка та прошивка
├── .gitignore
└── README.md
```

Артефакти збірки (`blink.elf`, `blink.hex`) у git не потрапляють.

---

## Ліцензія

Див. репозиторій / домовленість автора.
