cmake_minimum_required(VERSION 3.13)
project(pico_i2c LANGUAGES C CXX)

add_library(pico_i2c STATIC
    src/PicoI2CBus.cpp
    src/PicoI2CDevice.cpp
)

target_include_directories(pico_i2c PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(pico_i2c PUBLIC cxx_std_17 c_std_11)

target_link_libraries(pico_i2c PUBLIC pico_stdlib hardware_i2c)
