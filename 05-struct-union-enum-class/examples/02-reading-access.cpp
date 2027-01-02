#include <cstdint>
#include <iostream>

struct Reading {
    std::uint16_t raw;
    bool valid;
};

void invalidate(Reading& sample) {
    sample.valid = false; // The reference names the caller's object.
}

void report(const Reading& sample) {
    // Read both members without copying or modifying the object.
    std::cout << sample.raw << ", valid: " << std::boolalpha << sample.valid << '\n';
}

int main() {
    Reading current{1024, true};
    Reading snapshot = current; // Preserve the original pair of values.
    Reading* selected = &current;

    selected->raw = 2048; // Equivalent to (*selected).raw = 2048.
    invalidate(current);

    std::cout << "Current: ";
    report(current);
    std::cout << "Snapshot: ";
    report(snapshot);
}


// RESULTS:
// Current: 2048, valid: false
// Snapshot: 1024, valid: true