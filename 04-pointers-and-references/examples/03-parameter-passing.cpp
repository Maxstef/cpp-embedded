#include <iostream>

void incrementValue(int x) {
    ++x; // Inspect &x here and compare it with &count in the caller.
    std::cout << "Inside incrementValue: " << x << '\n';
}

void incrementPointer(int* p) {
    if (p == nullptr) {
        return; // No counter was supplied.
    }
    ++(*p); // Follow the copied address to the caller's integer.
    p = nullptr; // Inspect ptr in main after this function returns.
}

void incrementReference(int& x) {
    ++x; // x is another name for the argument. Compare &x with &count.
}

int main() {
    int count = 10;
    int* ptr = &count;

    incrementValue(count);
    std::cout << "After value: " << count << '\n';
    incrementPointer(ptr);
    std::cout << "After pointer: " << count << '\n';
    std::cout << "ptr == &count: " << std::boolalpha << (ptr == &count) << '\n';
    incrementReference(count);
    std::cout << "After reference: " << count << '\n';
    incrementPointer(nullptr);
    std::cout << "After null: " << count << '\n';
}



// RESULTS:
// Inside incrementValue: 11
// After value: 10
// After pointer: 11
// ptr == &count: true
// After reference: 12
// After null: 12