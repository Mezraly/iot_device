cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico_w CACHE STRING "Target board")
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(iot_device C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

# TODO A: Configure pico-display to build SSD1306 only.
set(PICO_DISPLAY_SSD1306 ON CACHE BOOL "Enable SSD1306 driver" FORCE)
set(PICO_DISPLAY_EPD154 OFF CACHE BOOL "Disable EPD154 driver" FORCE)
set(PICO_DISPLAY_ST7789 OFF CACHE BOOL "Disable ST7789 driver" FORCE)
#           Set its options BEFORE add_subdirectory(pico-display).

# TODO B: Add pico-i2c and pico-display from libs/pico-libs/.
add_subdirectory(libs/pico-libs/pico-i2c)
add_subdirectory(libs/pico-libs/pico-display)

# TODO C: Add your own lib/alarm_logic library directory.
add_subdirectory(lib/alarm_logic)

# TODO D: Link pico_i2c, pico_display, and alarm_logic to iot_device.
add_executable(iot_device src/main.cpp)
target_link_libraries(iot_device PRIVATE
        pico_stdlib
        pico_i2c
        pico_display
        alarm_logic
)

pico_enable_stdio_usb(iot_device 0)
pico_enable_stdio_uart(iot_device 1)

# We use the ELF file with the Pico Debug Probe.
