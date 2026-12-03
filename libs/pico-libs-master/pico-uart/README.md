# pico-uart

Interrupt-driven UART driver for Raspberry Pi Pico (RP2040/RP2350).

## Features

- Interrupt-driven TX and RX for UART0 and UART1
- Ring buffer for TX and RX
- Non-copyable (each instance is tied to a hardware peripheral)

## Usage

Add as a git submodule and use `add_subdirectory()` in CMake:

```cmake
add_subdirectory(libs/pico-uart)
target_link_libraries(your_target pico_uart)
```

```cpp
#include <pico_uart/PicoUart.h>

auto uart = std::make_shared<PicoUart>(1, 4, 5, 9600);
uart->send("Hello\n");
```
