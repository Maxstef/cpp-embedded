#include <cstdint>
#include <iostream>
#include <limits>

namespace buffer {
    constexpr std::uint8_t maxValue = std::numeric_limits<std::uint8_t>::max();
    constexpr std::uint8_t minValue = std::numeric_limits<std::uint8_t>::min();

    std::uint8_t count = 0;

    bool send() {
        std::cout << "Send | Before: " << +count << " | ";

        if (count == minValue) {
            std::cout << "Rejected | After: " << +count << "\n";
            return false; // Indicate failure
        }

        count--; // Decrement the count
        std::cout << "Accepted | After: " << +count << "\n";
        return true; // Indicate success
    }

    bool receive() {
        std::cout << "Receive | Before: " << +count << " | ";

        if (count == maxValue) {
            std::cout << "Rejected | After: " << +count << "\n";
            return false; // Indicate failure
        }

        count++; // Increment the count
        std::cout << "Accepted | After: " << +count << "\n";
        return true; // Indicate success
    }
}

int main() {

    buffer::count = 254;
    std::cout << "\nInitial count: " << +buffer::count << '\n';
    buffer::receive();
    buffer::receive(); // This should be rejected

    buffer::count = 1;
    std::cout << "\nInitial count: " << +buffer::count << '\n';
    buffer::send();
    buffer::send(); // This should be rejected

    // if (!buffer::receive()) {
    //     // Handle rejected packet
    // }

    return 0;
}