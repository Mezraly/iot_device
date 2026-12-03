# pico-modbus-lib

Modbus RTU client library for Raspberry Pi Pico, wrapping nanoMODBUS.

## Features

- Full Modbus RTU client (all standard function codes)
- C++ wrapper with RAII semantics
- High-level `ModbusRegister` abstraction for individual registers
- Interrupt-driven UART transport

## Usage

```cmake
add_subdirectory(libs/pico-modbus-lib)
target_link_libraries(your_target pico_modbus_lib)
```

```cpp
#include <pico_modbus/ModbusClient.h>
#include <pico_modbus/ModbusRegister.h>

auto uart = std::make_shared<PicoUart>(1, 4, 5, 9600);
auto client = std::make_shared<ModbusClient>(uart);
ModbusRegister rh(client, 241, 256);
uint16_t value = rh.read();
```

## Dependencies

- `pico-uart` (linked automatically via CMake)
