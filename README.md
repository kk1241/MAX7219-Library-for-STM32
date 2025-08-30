# MAX7219 Library for STM32

Library for controlling a 32x8 LED matrix using **MAX7219** via SPI on STM32F1 microcontrollers.

---

## Features

* Supports multiple MAX7219 chips.
* Control brightness and decode mode.
* Simple API: `init`, `transmit`, `clear`.

---

## Structure

```
max7219/
│
├─ Core/Inc/
│    └─ max7219.h       # Library headers
│
├─ Core/Src/
│    └─ max7219.c       # Library source
│
├─ README.md            # This file
├─ LICENSE              # MIT or Apache license
└─ .gitignore           # Ignore build files
```

---

## Wiring / Connections

```
STM32F103         MAX7219
---------------------------------
PA5  (SPI1_SCK) → CLK
PA7  (SPI1_MOSI) → DIN
PA4  (CS)        → CS
GND              → GND
3.3V / 5V        → VCC
```

Notes:

* Configure CS pin in CubeMX (example: PA4 → CS).
* SPI1 must be initialized in **master mode**, 16-bit data size.

---

## Installation

1. Copy `max7219.h` and `max7219.c` into your STM32 project.
2. Include HAL: `#include "stm32f1xx_hal.h"`.
3. Configure SPI and CS pin in CubeMX (e.g., PA4 → CS).

---

## Usage

### Initialize

```c
max7219_init(); // initialize all chips, set brightness, clear display
```

### Send data to one chip

```c
max7219_transmit(MAX7219_DIGIT0, 0x0F, 0); // set first row
```

### Clear display

```c
max7219_clear();
```

---

## Example

```c
#include "max7219.h"

int main(void) {
    HAL_Init();
    MX_GPIO_Init();
    MX_SPI1_Init();

    max7219_init();

    while (1) {
        max7219_transmit(MAX7219_DIGIT0, 0xFF, 0); // turn on first row
        HAL_Delay(500);
        max7219_clear();
        HAL_Delay(500);
    }
}
```

---

## License

MIT License © 2025 Kostya Kolganov
