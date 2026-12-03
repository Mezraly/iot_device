cmake_minimum_required(VERSION 3.13)
project(pico_display LANGUAGES C CXX)

option(PICO_DISPLAY_SSD1306 "Build SSD1306 driver" ON)
option(PICO_DISPLAY_EPD154 "Build EPD154 driver" ON)
option(PICO_DISPLAY_ST7789 "Build ST7789 driver" ON)

set(DISPLAY_SOURCES
    src/framebuf.cpp
    src/mono_vlsb.cpp
    src/mono_horiz.cpp
    src/rgb_palette.cpp
)

if(PICO_DISPLAY_SSD1306)
    list(APPEND DISPLAY_SOURCES src/ssd1306.cpp)
endif()
if(PICO_DISPLAY_EPD154)
    list(APPEND DISPLAY_SOURCES src/epd154.cpp)
endif()
if(PICO_DISPLAY_ST7789)
    list(APPEND DISPLAY_SOURCES src/st7789nobuf.cpp)
endif()

add_library(pico_display STATIC ${DISPLAY_SOURCES})

target_include_directories(pico_display PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(pico_display PUBLIC cxx_std_17 c_std_11)

target_link_libraries(pico_display PUBLIC pico_stdlib)

if(PICO_DISPLAY_SSD1306)
    target_link_libraries(pico_display PUBLIC pico_i2c)
    target_compile_definitions(pico_display PUBLIC PICO_DISPLAY_SSD1306=1)
endif()

if(PICO_DISPLAY_EPD154)
    target_link_libraries(pico_display PUBLIC pico_spi)
    target_compile_definitions(pico_display PUBLIC PICO_DISPLAY_EPD154=1)
endif()

if(PICO_DISPLAY_ST7789)
    target_link_libraries(pico_display PUBLIC pico_spi)
    target_compile_definitions(pico_display PUBLIC PICO_DISPLAY_ST7789=1)
endif()
