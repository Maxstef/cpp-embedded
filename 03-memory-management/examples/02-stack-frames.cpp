#include <iostream>

int readSensor(int reading) {
    // Break here. Inspect reading in each of the three active calls.
    // This parameter is a copy, so changing it leaves poll's local intact.
    reading += 2;
    return reading;
}

int poll() {
    // Simulate a raw sensor sample. This local stays alive during readSensor.
    int reading = 40;
    int corrected = readSensor(reading);
    // Inspect both values here, after the nested call has returned.
    return corrected;
}

int main() {
    // Keep the previous sample until poll returns a new one.
    int reading = 10;
    reading = poll(); // Start stepping here.
    std::cout << "Sample: " << reading << '\n';
    return 0;
}
