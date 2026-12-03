# pico-mqtt

MQTT transport library for Raspberry Pi Pico W, using paho.mqtt.embedded-c.

## Features

- TCP transport over CYW43 WiFi (lwIP)
- Timer abstraction for MQTT client
- Uses paho.mqtt.embedded-c for MQTT protocol handling

## Usage

```cmake
add_subdirectory(libs/pico-mqtt)
target_link_libraries(your_target pico_mqtt)
```

```cpp
#include <pico_mqtt/IPStack.h>
#include <pico_mqtt/Countdown.h>
#include <MQTTClient.h>

IPStack transport("ssid", "password");
MQTT::Client<IPStack, Countdown> client(transport);
```

## Dependencies

- Pico SDK with CYW43 WiFi support
- [paho.mqtt.embedded-c](https://github.com/eclipse-paho/paho.mqtt.embedded-c) (included as git submodule)
