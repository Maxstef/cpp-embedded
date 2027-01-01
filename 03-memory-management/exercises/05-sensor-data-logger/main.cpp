#include <cstdint>
#include <iostream>

constexpr std::uint8_t bufferSize = 5;
std::uint16_t rejectedCount = 0;


// count is passed by reference to keep track of the number of readings added to the buffer
// buffer is a pointer to the dynamically allocated array of sensor readings
void addReading(std::uint16_t reading, std::uint16_t* buffer, std::uint8_t& count) {
    if (count < bufferSize) {
        buffer[count] = reading;
        ++count;
    } else {
        ++rejectedCount;
    }
}

void printMemoryReport(const std::uint16_t* buffer, std::uint8_t count) {
    std::cout << "\nReserved memory: " << sizeof(*buffer) * bufferSize << " bytes\n";
    std::cout << "Used memory: " << sizeof(*buffer) * count << " bytes\n";
}

void printReport(const std::uint16_t* buffer, std::uint8_t count) {
    std::cout << "\nSensor Data Logger: \n";
    std::cout << "\nCapacity: " << static_cast<int>(bufferSize) << "\n";
    std::cout << "Stored readings: " << static_cast<int>(count) << "\n";
    std::cout << "Dropped readings: " << static_cast<int>(rejectedCount) << "\n";

    if (count == 0) {
        std::cout << "No readings to report.\n";
        printMemoryReport(buffer, count);
        return;
    }

    int minReading = buffer[0];
    int maxReading = buffer[0];
    int sum = buffer[0];
    for (std::uint8_t i = 1; i < count; ++i) {
        if (buffer[i] < minReading) {
            minReading = buffer[i];
        }
        if (buffer[i] > maxReading) {
            maxReading = buffer[i];
        }
        sum += buffer[i];
    }
    std::cout << "\nMinimum: " << minReading << "\n";
    std::cout << "Maximum: " << maxReading << "\n";
    std::cout << "Average: " << static_cast<double>(sum) / count << "\n";

    printMemoryReport(buffer, count);
}

int main() {
    std::uint16_t* sensorReadings = new std::uint16_t[bufferSize]();
    std::uint8_t count = 0;

    addReading(512, sensorReadings, count);
    addReading(1024, sensorReadings, count);
    addReading(2048, sensorReadings, count);
    addReading(4095, sensorReadings, count);
    addReading(0, sensorReadings, count);
    addReading(3000, sensorReadings, count);

    printReport(sensorReadings, count);

    // clear the buffer after processing the readings
    delete[] sensorReadings;
    sensorReadings = nullptr;

    return 0;
}