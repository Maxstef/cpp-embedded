#include <iostream>
#include <cstdint>


int main() {
    constexpr std::uint8_t numReadings = 5;
    std::uint16_t* adcReadings = new std::uint16_t[numReadings]{0, 512, 1024, 2048, 4095}; // Dynamically allocate an array of 5 uint16_t values

    std::cout << "pointer address: " << &adcReadings << std::endl; // Address of the pointer itself
    std::cout << "first reading address: " << &adcReadings[0] << std::endl; // Address of the first array element
    std::cout << "stored address: " << adcReadings << std::endl; // Address stored in the pointer

    std::cout << "first reading value: " << adcReadings[0] << std::endl;
    std::cout << "last reading value: " << adcReadings[numReadings - 1] << std::endl;
    std::cout << "total size of readings pointer: " << sizeof(adcReadings) << std::endl;
    std::cout << "total size of readings array: " << sizeof(*adcReadings) * numReadings << std::endl;

    delete[] adcReadings;

    adcReadings = nullptr;
    std::cout << "Pointer cleared: " << std::boolalpha << (adcReadings == nullptr) << '\n';
}