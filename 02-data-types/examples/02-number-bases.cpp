// From the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 02-data-types/examples/02-number-bases.cpp -o build/number_bases
// ./build/number_bases
//
// Before running, predict the last two lines. Does the spelling of the
// literal or the state of the output stream determine the printed digits?

#include <bitset>   // std::bitset<N> displays exactly N binary digits.
#include <cstdint>  // std::uint8_t stores an unsigned 8-bit reading.
#include <iostream> // std::cout, std::dec and std::hex.

int main() {
    // The apostrophe separates groups of four bits for human readers.
    // Each group corresponds to one hexadecimal digit.
    constexpr std::uint8_t sample = 0b0010'1010;

    // The compiler checks this equality during the build. Try changing
    // just one digit in 0x2A to see which stage catches the mismatch.
    static_assert(sample == 42 && sample == 0x2A, "Check the conversion");

    // Unary plus promotes the byte to int so cout prints a number.
    // The bitset keeps leading zeros visible in the binary output.
    std::cout << "Decimal: " << std::dec << +sample << '\n';
    std::cout << "Binary:  " << std::bitset<8>(sample) << '\n';
    std::cout << "Hex:     0x" << std::hex << +sample << '\n';

    // A newline ends a line. It does not reset the stream's numeric base.
    std::cout << "Next integer: " << 16 << '\n';
    std::cout << "After reset:  " << std::dec << 16 << '\n';
}


// RESULTS:
// Decimal: 42
// Binary:  00101010
// Hex:     0x2a
// Next integer: 10
// After reset:  16