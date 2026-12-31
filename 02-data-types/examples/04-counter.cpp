// Run from the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 02-data-types/examples/04-counter.cpp -o build/counter
// ./build/counter
//
// Predict the intermediate results and the bytes stored at both boundaries.

#include <cstdint>
#include <iostream>
#include <limits>

int main() {
    // A packet sequence number cycles through all 256 possible byte values.
    std::uint8_t sequence = std::numeric_limits<std::uint8_t>::max();

    // The byte promotes to int. The addition fits in int.
    const int next = sequence + 1;
    std::cout << "Before: " << +sequence << ", sum: " << next << '\n';

    // Conversion to uint8_t reduces the result modulo 256.
    sequence = static_cast<std::uint8_t>(next);
    std::cout << "Stored: " << +sequence << '\n';

    // Step back one packet. The intermediate int can be negative.
    const int previous = sequence - 1;
    std::cout << "Difference: " << previous << '\n';
    sequence = static_cast<std::uint8_t>(previous);
    std::cout << "Stored: " << +sequence << '\n';
}


// RESULTS:
// Before: 255, sum: 256
// Stored: 0
// Difference: -1
// Stored: 255