# pico-spi

Hardware SPI driver for Raspberry Pi Pico (RP2040/RP2350).

Provides both the low-level `PicoSPIBus` driver and the abstract `spi_device` interface with chip-select management.

## Usage

```cmake
add_subdirectory(libs/pico-spi)
target_link_libraries(your_target pico_spi)
```

```cpp
#include <pico_spi/PicoSPIBus.h>
#include <pico_spi/PicoSPIDevice.h>

auto spi = std::make_shared<PicoSPIBus>(0, 18, 19);
auto dev = std::make_shared<PicoSPIDevice>(spi, 17);
dev->set_cs(false);
dev->write(data, len);
dev->set_cs(true);
```
