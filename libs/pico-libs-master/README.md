# pico-libs

A collection of reusable C/C++ libraries for the Raspberry Pi Pico family (RP2040 / RP2350), designed for use as git submodules.

## Quick Start

### 1. Add the submodule

```bash
mkdir my-project && cd my-project
git init
git submodule add https://gitlab.metropolia.fi/josephh/pico-libs.git libs/pico-libs
```

### Updating the library

If `pico-libs` is already included as a Git submodule, update it
and its nested submodules to the latest commits on their configured
remote branches:

```bash
git submodule update --init --recursive --remote
```

### 2. Create `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w CACHE STRING "Pico board type")

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(my_project C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

# Display sub-options (set before adding pico-display)
set(PICO_DISPLAY_SSD1306 ON CACHE BOOL "" FORCE)
set(PICO_DISPLAY_EPD154 OFF CACHE BOOL "" FORCE)
set(PICO_DISPLAY_ST7789 OFF CACHE BOOL "" FORCE)

# Add only the libraries you need
add_subdirectory(libs/pico-libs/pico-i2c)
add_subdirectory(libs/pico-libs/pico-display)

add_executable(my_app src/main.cpp)
target_link_libraries(my_app pico_stdlib pico_i2c pico_display)
pico_add_extra_outputs(my_app)
```

### 3. Create `src/main.cpp`

```cpp
#include <pico/stdlib.h>
#include <pico_display/ssd1306.h>
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>

int main() {
    stdio_init_all();
    auto bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000);
    auto dev = std::make_shared<PicoI2CDevice>(bus, 0x3C);
    ssd1306 display(dev, 128, 64);
    display.fill(0);
    display.text("Hello!", 40, 28, 1);
    display.show();
    while (true) sleep_ms(1000);
}
```

### 4. Build and flash

```bash
cmake -B build
cmake --build build -j$(nproc)
openocd -s /usr/share/openocd/scripts -f interface/cmsis-dap.cfg \
    -f target/rp2350.cfg -c "adapter speed 5000" -c "init" -c "reset halt" \
    -c "program build/my_app.elf verify" -c "reset run" -c "shutdown"
```

Each library is self-contained — just `add_subdirectory()` the ones you need.

### 3. Use the namespaced headers

```cpp
#include <pico/stdlib.h>
#include <pico_display/ssd1306.h>
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>
```

### 4. Build

```bash
cmake -B build
cmake --build build -j$(nproc)
```

---

## Available Libraries

| Library | CMake Target | Description |
|---------|-------------|-------------|
| [pico-i2c](#pico-i2c) | `pico_i2c` | I2C bus and device abstraction |
| [pico-spi](#pico-spi) | `pico_spi` | SPI bus and device abstraction |
| [pico-uart](#pico-uart) | `pico_uart` | IRQ-driven UART with ring buffers |
| [pico-display](#pico-display) | `pico_display` | Framebuffer and display drivers |
| [pico-mqtt](#pico-mqtt) | `pico_mqtt` | MQTT client for Pico W (lwIP) |
| [pico-modbus-lib](#pico-modbus-lib) | `pico_modbus_lib` | Modbus RTU client over UART |

---

## Display Sub-options

The display library accepts these options. Set them **before** adding `pico-display`:

| Option | Default | Description | Requires |
|--------|---------|-------------|----------|
| `PICO_DISPLAY_SSD1306` | `ON` | SSD1306 OLED driver (128x64, I2C) | `pico_i2c` |
| `PICO_DISPLAY_EPD154` | `ON` | EPD 1.54" v2 e-paper driver (200x200, SPI) | `pico_spi` |
| `PICO_DISPLAY_ST7789` | `ON` | ST7789 TFT driver (240x240, SPI) | `pico_spi` |

Disable drivers you don't need to avoid pulling in unnecessary dependencies.

---

## Dependency Graph

```
pico-i2c ─────────────────────────────────┐
                                           ├──> pico-display (SSD1306)
pico-spi ─────────────────────────────────┘──> pico-display (EPD154, ST7789)

pico-uart ────────────────────────────────┬──> pico-modbus-lib
                                           │
pico-mqtt (standalone, Pico W only) ──────┘
```

---

## Library Details

### pico-i2c

I2C bus and device abstraction over `hardware_i2c`.

**Headers:**

| Header | Class | Description |
|--------|-------|-------------|
| `<pico_i2c/i2c_device.h>` | `i2c_device` | Abstract interface for I2C devices |
| `<pico_i2c/PicoI2CBus.h>` | `PicoI2CBus` | Concrete I2C bus driver |
| `<pico_i2c/PicoI2CDevice.h>` | `PicoI2CDevice` | Concrete device on an I2C bus |

**Usage:**

```cpp
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>

auto bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000); // I2C1, SDA=14, SCL=15
auto dev = std::make_shared<PicoI2CDevice>(bus, 0x3C);

// Abstract interface
std::shared_ptr<i2c_device> device = dev;
device->write(buffer, length);
device->read(buffer, length);
```

---

### pico-spi

SPI bus and device abstraction over `hardware_spi`.

**Headers:**

| Header | Class/Struct | Description |
|--------|-------------|-------------|
| `<pico_spi/spi_device.h>` | `spi_device` | Abstract interface for SPI devices |
| `<pico_spi/PicoSPIBus.h>` | `PicoSPIBus`, `SPI_config` | Concrete SPI bus driver with configurable CPOL/CPHA/bit-order |
| `<pico_spi/PicoSPIDevice.h>` | `PicoSPIDevice` | Concrete device on an SPI bus |

**Usage:**

```cpp
#include <pico_spi/PicoSPIBus.h>
#include <pico_spi/PicoSPIDevice.h>

SPI_config config;
config.sck = 10;
config.tx = 11;
config.rx = 12;
config.baudrate = 10000000;

auto bus = std::make_shared<PicoSPIBus>(config);
auto dev = std::make_shared<PicoSPIDevice>(bus, 13); // CS = GPIO13
```

---

### pico-uart

IRQ-driven UART driver with TX/RX ring buffers.

**Headers:**

| Header | Class | Description |
|--------|-------|-------------|
| `<pico_uart/RingBuffer.h>` | `RingBuffer` | Lock-free ring buffer |
| `<pico_uart/PicoUart.h>` | `PicoUart` | IRQ-driven UART with ring buffers |

**Usage:**

```cpp
#include <pico_uart/PicoUart.h>

PicoUart uart(0, 0, 1, 115200); // UART0, TX=0, RX=1
uart.write((uint8_t*)"Hello\n", 6);
```

---

### pico-display

Framebuffer abstraction and display drivers with built-in fonts.

**Headers:**

| Header | Class | Description |
|--------|-------|-------------|
| `<pico_display/framebuf.h>` | `framebuf` | Abstract framebuffer base class |
| `<pico_display/mono_vlsb.h>` | `mono_vlsb` | Monochrome vertical-LSB format |
| `<pico_display/mono_horiz.h>` | `mono_horiz` | Monochrome horizontal format |
| `<pico_display/rgb_palette.h>` | `rgb_palette` | Palette-based RGB format |
| `<pico_display/ssd1306.h>` | `ssd1306` | SSD1306 OLED driver (I2C) |
| `<pico_display/epd154.h>` | `epd154` | EPD 1.54" v2 e-paper driver (SPI) |
| `<pico_display/st7789nobuf.h>` | `st7789nobuf` | ST7789 TFT driver (SPI, no buffer) |

**Drawing primitives** (on `framebuf`):

- `fill(color)` — fill entire buffer
- `line(x1, y1, x2, y2, color)` — draw line
- `hline(x, y, w, color)` / `vline(x, y, h, color)` — horizontal/vertical lines
- `rect(x, y, w, h, color, fill)` — rectangle, optionally filled
- `text(str, x, y, color)` — draw text using current font
- `setfont(font)` — switch font (nullptr for default 8x8)
- `blit(fb, x, y, ...)` — blit from another framebuffer
- `scroll(xstep, ystep)` — scroll buffer contents

**Fonts:**

| Header | Font |
|--------|------|
| `fonts/font_petme128_8x8.h` | Built-in 8x8 PETSCII (default) |
| `fonts/FreeMono12pt7b.h` | FreeMono 12pt |
| `fonts/gfxfont.h` | Adafruit GFX font structures |

**Usage:**

```cpp
#include <pico_display/ssd1306.h>
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>

auto bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000);
auto dev = std::make_shared<PicoI2CDevice>(bus, 0x3C);
ssd1306 display(dev, 128, 64);

display.fill(0);
display.text("Hello!", 40, 28, 1);
display.rect(10, 10, 50, 30, 1, true);
display.show();
```

---

### pico-mqtt

MQTT client for Pico W using lwIP and the Eclipse Paho MQTT library.

> **Note:** Requires Pico W or Pico 2 W (CYW43 WiFi).

**Headers:**

| Header | Class | Description |
|--------|-------|-------------|
| `<pico_mqtt/IPStack.h>` | `IPStack` | lwIP TCP stack wrapper |
| `<pico_mqtt/Countdown.h>` | `Countdown` | Timer utility using `pico/time.h` |

**Paho headers** (also available via this library):

- `<MQTTClient.h>` — high-level MQTT client
- `<MQTTPacket.h>` — low-level packet handling
- `<MQTTConnect.h>`, `<MQTTPublish.h>`, `<MQTTSubscribe.h>`, `<MQTTUnsubscribe.h>`

**Dependencies:**

- `pico_cyw43_arch_lwip_poll` (Pico SDK WiFi + lwIP)
- `paho.mqtt.embedded-c` (included as submodule)

---

### pico-modbus-lib

Modbus RTU client over UART, wrapping the [nanoMODBUS](https://github.com/debevv/nanoMODBUS) C library.

**Headers:**

| Header | Class/Functions | Description |
|--------|----------------|-------------|
| `<pico_modbus/nanomodbus.h>` | `nmbs_*` functions | Low-level Modbus RTU/TCP C library |
| `<pico_modbus/ModbusClient.h>` | `ModbusClient` | C++ wrapper over UART |
| `<pico_modbus/ModbusRegister.h>` | `ModbusRegister` | High-level single-register abstraction |

**Dependencies:**

- `pico_uart` — add `pico-uart` subdirectory before `pico-modbus-lib`

**Usage:**

```cpp
#include <pico_modbus/ModbusClient.h>
#include <pico_uart/PicoUart.h>

auto uart = std::make_shared<PicoUart>(1, 8, 9, 9600);
ModbusClient client(uart);

uint16_t value;
client.read_holding_registers(1, 0, 1, &value);
```

---
## PIO Quadrature Encoder (`pio_encoder`)

The `pio_encoder` library provides hardware-assisted quadrature encoder decoding for the Raspberry Pi Pico W (RP2040) and Pico 2 W (RP2350). It uses the Programmable I/O (PIO) peripheral to monitor rotary encoder signals and interrupts to transfer detected events into a ring buffer.

The library is suitable for rotary controls, menu navigation, and other applications requiring incremental position tracking.

### Features

- Supports Raspberry Pi Pico W and Pico 2 W.
- Uses PIO state machines to monitor encoder inputs.
- Supports multiple encoder instances across PIO0 and PIO1.
- Provides an interrupt-driven ring buffer for encoder events.
- Optional GPIO debug LED for monitoring encoder activity.
- Can operate alongside conventional GPIO interrupts.
- Provides a C++ interface through `QuadratureEncoder`.

### Hardware connections

The encoder requires two consecutive GPIO pins.

| Encoder signal | Example GPIO |
|---|---|
| Phase A | GPIO10 |
| Phase B | GPIO11 |
| Common | GND |

Use suitable pull-up resistors for mechanical rotary encoders. The current implementation configures the encoder GPIO pins as inputs but does not enable their internal pull-ups.

### CMake integration

Add the encoder library as a subdirectory in your application's `CMakeLists.txt`:

```cmake
add_subdirectory(pico-libs/pio_encoder)
```

Link the library to the application target:

```cmake
target_link_libraries(my_application
    PRIVATE
        pico_stdlib
        pio_encoder
)
```

The `pio_encoder` target automatically generates the required PIO program header and links the necessary Pico SDK dependencies.

### Example usage

```cpp
#include <cstdint>
#include <cstdio>

#include "pico/stdlib.h"
#include "QuadratureEncoder.h"

int main() {
    stdio_init_all();

    // PIO0, state machine 0, phase A on GPIO10
    // Phase B is automatically assigned to GPIO11.
    QuadratureEncoder encoder(pio0, 0, 10);

    encoder.init();

    int64_t position = 0;
    uint8_t step = 0;

    while (true) {
        while (encoder.buffer().pop(step)) {
            position += static_cast<int8_t>(step);

            printf("Encoder position: %lld\n",
                   static_cast<long long>(position));
        }

        sleep_ms(1);
    }
}
```

The encoder pushes direction events into its ring buffer. Each event represents a detected transition according to the library's PIO decoding logic. Applications consume the events and maintain their own position counter.

The counting direction depends on the encoder wiring.

### Optional debug LED

A GPIO can be assigned as a debug LED before initializing the encoder:

```cpp
QuadratureEncoder encoder(pio0, 0, 10);

encoder.enableDebugLed(20);
encoder.init();
```

The LED output toggles when the encoder processes events.

### Multiple encoders

Different PIO state machines can be used for multiple encoders:

```cpp
QuadratureEncoder encoder1(pio0, 0, 10);
QuadratureEncoder encoder2(pio0, 1, 14);

encoder1.init();
encoder2.init();
```

Each encoder maintains its own event buffer. State machines and GPIO pins must not conflict with other peripherals.

### Interrupt considerations

The encoder uses PIO interrupt vectors rather than the normal GPIO interrupt vector (`IO_IRQ_BANK0`).

Consequently, ordinary GPIO interrupts can be used for push buttons and other peripherals without inherently conflicting with the encoder.

Other PIO-based libraries must not independently claim or clear the same PIO interrupt flags without coordinating interrupt handling.

### Library structure

```text
pio_encoder/
├── CMakeLists.txt
├── include/
│   ├── EncoderRingBuffer.h
│   ├── GpioPin.h
│   ├── QuadratureEncoder.h
│   └── led.h
└── src/
    ├── EncoderRingBuffer.cpp
    ├── GpioPin.cpp
    ├── QuadratureEncoder.cpp
    ├── led.cpp
    └── quadrature_encoder.pio
```

**Original project:** https://github.com/vze3f372/pio_encoder

**License:** Beerware (see the original project's `LICENSE` file).

## Board Support

| Board | Chip | `PICO_BOARD` value | Notes |
|-------|------|---------------------|-------|
| Pico | RP2040 | `pico` | |
| Pico W | RP2040 + CYW43 | `pico_w` | WiFi (pico-mqtt) |
| Pico 2 | RP2350 | `pico2` | |
| Pico 2 W | RP2350 + CYW43 | `pico2_w` | WiFi (pico-mqtt) |

---

## Flashing

### Using OpenOCD (CMSIS-DAP)

```bash
openocd \
    -s /usr/share/openocd/scripts \
    -f interface/cmsis-dap.cfg \
    -f target/rp2350.cfg \
    -c "adapter speed 5000" \
    -c "init" \
    -c "reset halt" \
    -c "program build/my_app.elf verify" \
    -c "reset run" \
    -c "shutdown"
```

For RP2040, use `-f target/rp2040.cfg` instead.

### Using UF2

```bash
# Hold BOOTSEL, plug in USB, then:
picotool load build/my_app.uf2
```

Or drag-drop the `.uf2` file onto the mass storage device.

---

## Project Structure

```
pico-libs/
├── pico-i2c/
│   ├── CMakeLists.txt
│   ├── include/pico_i2c/
│   └── src/
├── pico-spi/
│   ├── CMakeLists.txt
│   ├── include/pico_spi/
│   └── src/
├── pico-uart/
│   ├── CMakeLists.txt
│   ├── include/pico_uart/
│   └── src/
├── pico-display/
│   ├── CMakeLists.txt
│   ├── include/pico_display/
│   ├── src/
│   └── test/
├── pico-mqtt/
│   ├── CMakeLists.txt
│   ├── include/pico_mqtt/
│   ├── src/
│   ├── lwipopts.h
│   └── paho.mqtt.embedded-c/
├── pico-modbus-lib/
│   ├── CMakeLists.txt
│   ├── include/pico_modbus/
│   └── src/
├── .gitignore
└── README.md
```

---

## Contributing

Each library follows the same structure:

```
pico-<name>/
├── CMakeLists.txt
├── include/pico_<name>/   # Public headers with namespaced includes
└── src/                    # Implementation files
```

When adding a new library:

1. Create the directory with the standard structure
2. Use `$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>` for include paths
3. Link Pico SDK targets with `PUBLIC` visibility so consumers inherit them
4. Keep the library self-contained — no dependencies on other pico-libs unless explicit

---

## License

Individual libraries may have their own licenses. See each library's `README.md` for details.

The nanoMODBUS library (`pico-modbus-lib`) is licensed under the MIT License.
The Eclipse Paho MQTT library (`pico-mqtt/paho.mqtt.embedded-c`) is licensed under the Eclipse Public License 2.0.
