#include <pico/stdlib.h>
#include <cstdio>
#include <memory>
#include "pico_i2c/PicoI2CBus.h"
#include "pico_i2c/PicoI2CDevice.h"
#include "pico_display/ssd1306.h"
#include "alarm_logic/alarm_logic.hpp"

// Exercise 4: complete the firmware application using the pico-libs interfaces.
void update_display(ssd1306 &display, float temp, float low, float high, alarm_logic::Status status) {
    char temp_str[32];
    char limit_str[32];
    char status_str[32];

    snprintf(temp_str, sizeof(temp_str), "Temp: %.1f C", temp);
    snprintf(limit_str, sizeof(limit_str), "Limits: %.0f-%.0f C", low, high);
    snprintf(status_str, sizeof(status_str), "Status: %s", alarm_logic::to_string(status));

    display.fill(0);
    display.text("IoT Temp Monitor", 0, 0, 1);
    display.text(temp_str, 0, 16, 1);
    display.text(limit_str, 0, 32, 1);
    display.text(status_str, 0, 48, 1);
    display.show();
}

int main() {
    stdio_init_all();
    auto i2c_bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000);
    auto oled_dev = std::make_shared<PicoI2CDevice>(i2c_bus, 0x3C);
    ssd1306 display(oled_dev, 128, 64);

    const float low_limit = 15.0f;
    const float high_limit = 30.0f;

    float test_temps[] = {23.4f, 15.0f, 10.0f, 30.0f, 32.0f};
    int count = 5;

    while (true) {
        for (int i = 0; i < count; i++) {
            float current_temp = test_temps[i];
            alarm_logic::Status status = alarm_logic::evaluate(current_temp, low_limit, high_limit);

            update_display(display, current_temp, low_limit, high_limit, status);

            sleep_ms(2000);
        }
    }

    return 0;
}
