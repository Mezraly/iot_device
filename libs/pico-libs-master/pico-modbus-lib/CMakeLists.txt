cmake_minimum_required(VERSION 3.13)
project(pico_modbus_lib LANGUAGES C CXX)

add_library(pico_modbus_lib STATIC
    src/nanomodbus.c
    src/ModbusClient.cpp
    src/ModbusRegister.cpp
)

target_include_directories(pico_modbus_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_include_directories(pico_modbus_lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pico_modbus
)

target_compile_features(pico_modbus_lib PUBLIC cxx_std_17 c_std_11)

target_link_libraries(pico_modbus_lib PUBLIC pico_uart pico_stdlib)
