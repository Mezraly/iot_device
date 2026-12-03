#include <pico/stdlib.h>

// Exercise 4: complete the firmware application using the pico-libs interfaces.
// The Pico SDK and CLion toolchain are already configured for this course.

int main() {
    stdio_init_all();

    // TODO A: Include the required pico-i2c, pico-display and alarm_logic headers.
    // TODO B: Create an I2C bus (I2C1, GP14 SDA, GP15 SCL, 400 kHz).
    // TODO C: Create the I2C device (SSD1306 address 0x3C).
    // TODO D: Construct and initialize the 128x64 SSD1306 display.
    // TODO E: Define valid low/high alarm thresholds and test temperatures.
    // TODO F: Create a main loop that evaluates the alarm for each test value.
    // TODO G: Show the current value and alarm status on the OLED.
    // TODO H: Advance to the next test value periodically.
    // TODO I: Use a bounded, fixed-size formatting buffer if needed by the display API.

    while (true) {
        tight_loop_contents();
    }
}
