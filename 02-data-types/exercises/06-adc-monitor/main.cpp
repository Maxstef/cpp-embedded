#include <iostream>
#include <cstdint>
#include <bitset>
#include <iomanip>

void processReading(std::int16_t adcReading) {
    constexpr std::uint16_t thresholdMv = 3000; // 3 V in millivolts
    constexpr std::uint16_t nominalVoltageMv = 3300; // 3.3 V in millivolts
    constexpr std::uint16_t maxAdcValue = 4095; // Maximum ADC value for 12 bit resolution

    if (adcReading < 0 || adcReading > maxAdcValue) {
        std::cout << "ADC: " << adcReading << " | INVALID\n";
        return;
    }

    // Widen before multiplying so the product fits even on a 16-bit target.
    const std::uint32_t voltageMv =
        (static_cast<std::uint32_t>(adcReading) * nominalVoltageMv) / maxAdcValue;

    const float voltageV = voltageMv / 1000.0f; // Convert to volts as float

    std::cout << "ADC: " << adcReading << " | "
              << "0x" << std::hex << adcReading << " | "
              << std::bitset<12>(adcReading) << " | "
              << std::dec << voltageMv << " mV | "
              << std::fixed << std::setprecision(3)
              << voltageV << " V | "
              << (voltageMv >= thresholdMv ? "OK" : "LOW")
              << "\n";
}

int main() {
    const std::int16_t adcReading = 4000; // Simulated ADC reading 12 bit resolution

    processReading(adcReading);
    processReading(-1);
    processReading(0);
    processReading(4095);
    processReading(3722);
    processReading(3723);
    processReading(2048);
    processReading(4096);

    return 0;
}
