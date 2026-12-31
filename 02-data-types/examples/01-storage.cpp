// From the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 02-data-types/examples/01-storage.cpp -o build/storage
// ./build/storage
//
// Predict which numbers will change if you replace 65 with 66.

#include <climits>  // CHAR_BIT gives the number of bits in one C++ byte.
#include <cstdint>  // Exact-width integer types, when the target provides them.
#include <iostream> // std::cout writes to standard output.
#include <limits>   // std::numeric_limits describes a type's range.

int main() {
    // Both objects hold the same number. Their declared types determine
    // how many bytes sizeof reports, regardless of the literal's spelling.
    const int reading = 65;
    const std::uint8_t packetByte = 65;

    // sizeof returns a count of bytes. Multiply by CHAR_BIT to count
    // all bits in the object representation, including any padding.
    std::cout << "Bits per byte: " << CHAR_BIT << '\n';
    std::cout << "int: " << sizeof(reading) << " bytes, "
              << sizeof(reading) * CHAR_BIT << " bits\n";
    std::cout << "uint8_t: " << sizeof(packetByte) << " byte, "
              << sizeof(packetByte) * CHAR_BIT << " bits\n";

    // On this Mac, uint8_t is an alias for unsigned char. The stream
    // prints it as a character. Converting to int selects numeric output.
    // The cast creates an integer value and leaves packetByte unchanged.
    std::cout << "Direct: " << packetByte << '\n';
    std::cout << "As int: " << static_cast<int>(packetByte) << '\n';

    // min() and max() return values of the requested type. Convert both
    // before printing so even the zero byte appears as a readable number.
    std::cout << "Range: "
              << static_cast<int>(std::numeric_limits<std::uint8_t>::min())
              << " to "
              << static_cast<int>(std::numeric_limits<std::uint8_t>::max())
              << '\n';
}



// RESULTS:
// Bits per byte: 8
// int: 4 bytes, 32 bits
// uint8_t: 1 byte, 8 bits
// Direct: A
// As int: 65
// Range: 0 to 255

// with 66:
// Bits per byte: 8
// int: 4 bytes, 32 bits
// uint8_t: 1 byte, 8 bits
// Direct: B
// As int: 66
// Range: 0 to 255