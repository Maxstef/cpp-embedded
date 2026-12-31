#include <iostream>
#include <cstdint>
#include <type_traits>


int main() {
    const std::uint8_t previous = 25;
    const std::uint8_t current = 20;

    auto delta = current - previous;

    std::cout << "Delta: " << +delta << '\n';

    static_assert(std::is_same_v<decltype(current - previous), int>);

    const auto stored = static_cast<std::uint8_t>(delta);
    std::cout << "Stored byte: " << +stored << '\n';

    return 0;
}

// RESULTS:
// Delta: -5
// Stored byte: 251
