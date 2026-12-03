cmake_minimum_required(VERSION 3.13)
project(pico_uart LANGUAGES C CXX)

add_library(pico_uart STATIC
    src/PicoUart.cpp
    src/RingBuffer.cpp
)

target_include_directories(pico_uart PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(pico_uart PUBLIC cxx_std_17 c_std_11)

target_link_libraries(pico_uart PUBLIC pico_stdlib hardware_uart hardware_gpio)
