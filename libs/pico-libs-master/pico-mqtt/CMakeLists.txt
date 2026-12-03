cmake_minimum_required(VERSION 3.13)
project(pico_mqtt LANGUAGES C CXX)

add_library(pico_mqtt STATIC
    src/Countdown.cpp
    src/IPStack.cpp
)

target_include_directories(pico_mqtt PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/paho.mqtt.embedded-c/MQTTPacket/src
    ${CMAKE_CURRENT_SOURCE_DIR}/paho.mqtt.embedded-c/MQTTClient/src
)

target_compile_features(pico_mqtt PUBLIC cxx_std_17)

target_link_libraries(pico_mqtt PUBLIC
    pico_cyw43_arch_lwip_poll
    pico_stdlib
    hardware_gpio
)
