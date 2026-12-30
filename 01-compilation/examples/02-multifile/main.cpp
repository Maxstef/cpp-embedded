// From the repository root, create the output directory and build both files:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 01-compilation/examples/02-multifile/main.cpp 01-compilation/examples/02-multifile/sensor.cpp -o build/sensor_demo
// Run: ./build/sensor_demo
// Expected output: Ready

#include <iostream>  // Declares std::cout for terminal output.
#include "sensor.h"  // Declares isReady(int) so this file can call it.

int main() {
    // Simulate a status code read from a device. No hardware is required.
    const int status = 1;

    // The compiler knows how to call isReady from the header.
    // The linker connects this call to the definition in sensor.o.
    // At runtime, the returned bool selects exactly one branch.
    if (isReady(status)) {
        std::cout << "Ready\n";
    } else {
        std::cout << "Waiting\n";
    }

    // Both sensor states are valid. Zero reports a successful program run.
    return 0;
}
