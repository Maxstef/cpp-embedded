#include "led.h"
#include "sensor.h"

int main() {
    // Initialize the sensor and LED
    led::init();
    sensor::init();

    // Read the temperature in Celsius
    int temperature = sensor::readCelsius(true);

    // Check if the temperature exceeds the threshold
    const int threshold = 30;
    bool alarmActive = temperature >= threshold;
    led::set(alarmActive);

    return 0;
}