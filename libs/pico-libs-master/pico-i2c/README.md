# pico-i2c

Hardware I2C driver for Raspberry Pi Pico (RP2040/RP2350).

Provides both the low-level `PicoI2CBus` driver and the abstract `i2c_device` interface.

## Usage

```cmake
add_subdirectory(libs/pico-i2c)
target_link_libraries(your_target pico_i2c)
```

```cpp
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>

auto bus = std::make_shared<PicoI2CBus>(1, 14, 15);
auto dev = std::make_shared<PicoI2CDevice>(bus, 0x3C);
```
