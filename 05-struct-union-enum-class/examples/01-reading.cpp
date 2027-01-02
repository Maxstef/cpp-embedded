#include <cstdint>
#include <iostream>

// Define a type. Each Reading object will hold its own pair of values.
struct Reading {
    std::uint16_t raw;
    bool valid;
}; // A type definition ends with a semicolon.

int main() {
    // C++17 aggregate initialization follows the declaration order.
    Reading first{1024, true};
    Reading second = first; // Copy both members into a separate object.

    // A disconnected sensor can leave an old raw value behind.
    second.valid = false;

    std::cout << std::boolalpha;
    std::cout << "First: " << first.raw << ", valid: " << first.valid << '\n';
    std::cout << "Second: " << second.raw << ", valid: " << second.valid << '\n';
    // Alignment may require padding beyond the sizes of the members.
    std::cout << "Member bytes: " << sizeof(first.raw) + sizeof(first.valid) << '\n';
    std::cout << "Object bytes: " << sizeof(Reading) << '\n';
}

// RESULTS:
// First: 1024, valid: true
// Second: 1024, valid: false
// Member bytes: 3
// Object bytes: 4