// From the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/examples/01-storage-duration.cpp -o build/storage_duration
// ./build/storage_duration
//
// Predict the value of previous at the start of each call.

#include <iostream>

// Namespace scope, static storage duration. Both main and sample can
// refer to this name. The object survives all three calls.
int threshold = 30;

void sample(int reading) {
    // A new automatic object is initialized on each call.
    int current = reading;

    // This local name is visible only inside the function. Its object
    // keeps the last reading between calls. Zero is the initial value.
    static int previous = 0;

    // & gives the address of a live object. Compare addresses within
    // one run. The compiler may reuse a location for a later local.
    std::cout << "Current: " << current << " at " << &current
              << " | Previous: " << previous << " at " << &previous
              << " | Alarm: " << (current >= threshold ? "ON" : "OFF") << '\n';

    // Break here to see the old and new readings together. Step over
    // the assignment, then continue to the next call.
    previous = current;
}

int main() {
    std::cout << "Threshold: " << threshold << " at " << &threshold << '\n';
    sample(28);
    sample(31);
    sample(29);
}
