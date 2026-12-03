cmake_minimum_required(VERSION 3.13)
project(pico_spi LANGUAGES C CXX)

add_library(pico_spi STATIC
    src/PicoSPIBus.cpp
    src/PicoSPIDevice.cpp
)

target_include_directories(pico_spi PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(pico_spi PUBLIC cxx_std_17 c_std_11)

target_link_libraries(pico_spi PUBLIC pico_stdlib hardware_spi hardware_gpio)
