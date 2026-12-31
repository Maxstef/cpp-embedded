#include <iomanip>  // std::setprecision controls how many digits we display.
#include <iostream>
#include <cstdint>

int main() {

    std::uint16_t voltage = 3300; // 3.3 V in millivolts 
    std::uint16_t threshold = 3300; // 3.3 V in millivolts

    float voltageFloat = voltage / 1000.0f; // Convert to volts as float
    double voltageDouble = voltage / 1000.0; // Convert to volts as double

    std::cout << "Sensor reading: " << voltage << " mV\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Voltage: " << voltageFloat << " V\n";
    std::cout << "Voltage: " << voltageDouble << " V\n";

    if (voltage >= threshold) {
        std::cout << "STATUS OK\n";
    } else {
        std::cout << "STATUS LOW.\n";
    }

    std::cout << std::fixed << std::setprecision(18);
    std::cout << "float:           " << voltageFloat << '\n';
    std::cout << "double:          " << voltageDouble << '\n';

    return 0;
}