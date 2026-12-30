#include "sensor.h"
#include <iostream>

#ifndef SENSOR_TRACE
#define SENSOR_TRACE 0
#endif // !defined(SENSOR_TRACE)

namespace sensor {
    void init() {
        // Initialization code for the sensor
        std::cout << "Sensor ready\n";
    }

    int readCelsius(bool verbose) {
        // Code to read temperature in Celsius

    #if SENSOR_TRACE
        std::cout << "Trace: reading sensor\n";
    #endif

        const int temperature = 32; // Simulated temperature value
        if (verbose) {
            std::cout << "Temperature: " << temperature << " C\n";
        }
        return temperature;
    }
}