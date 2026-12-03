# pico-display

Display drivers for Raspberry Pi Pico (RP2040/RP2350).

Supports SSD1306 (I2C OLED), EPD154 (SPI e-paper), and ST7789 (SPI TFT) displays.
Includes a MicroPython-based framebuf library with drawing primitives and font support.

## Features

- Abstract `framebuf` base class with drawing primitives (line, rect, text, blit, scroll)
- Mono framebuffers: `mono_vlsb` (page-oriented), `mono_horiz` (row-oriented)
- Adafruit GFX font support
- 16-color palette for blitting mono content to color displays
- Conditional driver compilation via CMake options

## CMake Options

```cmake
option(PICO_DISPLAY_SSD1306 "Build SSD1306 driver" ON)
option(PICO_DISPLAY_EPD154 "Build EPD154 driver" ON)
option(PICO_DISPLAY_ST7789 "Build ST7789 driver" ON)
```

## Usage

```cmake
add_subdirectory(libs/pico-display)
target_link_libraries(your_target pico_display)
```

```cpp
#include <pico_display/ssd1306.h>
#include <pico_display/st7789nobuf.h>
#include <pico_display/fonts/FreeMono12pt7b.h>
```
