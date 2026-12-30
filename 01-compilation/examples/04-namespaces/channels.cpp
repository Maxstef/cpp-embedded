// Run from the repository root. Predict both readings before running.
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 01-compilation/examples/04-namespaces/channels.cpp -o build/channels
// ./build/channels

#include <iostream>

// Each namespace introduces a scope. The two constants have different
// qualified names even though both declarations use the name channel.
namespace radio {
    constexpr int channel = 7;
}

namespace sensor {
    constexpr int channel = 2;
}

// Reopening radio adds a function to the same namespace.
// Inside radio, lookup finds radio::channel without an explicit prefix.
namespace radio {
    void printChannel() {
        std::cout << "Radio: " << channel << '\n';
    }
}

// main belongs to the global namespace. Each prefix below tells the
// compiler where to look for the name to the right of the :: operator.
int main() {
    radio::printChannel();
    std::cout << "Sensor: " << sensor::channel << '\n';
    return 0;
}

// Expected output:
// Radio: 7
// Sensor: 2
