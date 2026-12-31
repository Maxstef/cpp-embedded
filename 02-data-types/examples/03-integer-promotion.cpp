// Run from the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 02-data-types/examples/03-integer-promotion.cpp -o build/promotion
// ./build/promotion
//
// Predict the sum and the stored byte before running.

#include <cstdint>     // std::uint8_t
#include <iostream>    // std::cout and std::boolalpha
#include <type_traits> // std::is_same_v compares two types at compile time.

int main() {
    constexpr std::uint8_t first = 200;
    constexpr std::uint8_t second = 100;

    // Both operands promote to int because int covers the full range 0..255.
    // auto deduces the type of the expression after those promotions.
    auto sum = first + second;

    // decltype inspects a type without evaluating the expression again.
    // This assertion would fail at compile time if the result were not int.
    static_assert(std::is_same_v<decltype(first + second), int>);

    // Narrowing happens here. Converting to an unsigned 8-bit type
    // keeps the remainder modulo 256. The original sum stays intact.
    const auto stored = static_cast<std::uint8_t>(sum);

    // boolalpha prints true/false. Unary + promotes the stored byte
    // for numeric output, just as in the previous exercise.
    std::cout << std::boolalpha;
    std::cout << "Sum is int: " << std::is_same_v<decltype(sum), int> << '\n';
    std::cout << "Sum: " << sum << '\n';
    std::cout << "Stored byte: " << +stored << '\n';
    std::cout << "Original sum: " << sum << '\n';
}

// RESULTS:
// Sum is int: true
// Sum: 300
// Stored byte: 44
// Original sum: 300