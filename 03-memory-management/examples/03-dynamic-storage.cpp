#include <iostream>

int main() {
    // samples is a local pointer. The three integers have dynamic storage.
    // new[] returns the address of the first element.
    int* samples = new int[3]{12, 15, 18};

    // Taking the address of the pointer itself adds one level of indirection.
    std::cout << "Pointer address: " << &samples << '\n';
    std::cout << "Stored address:  " << samples << '\n';
    std::cout << "First address:   " << &samples[0] << '\n';

    // *samples and samples[0] refer to the same integer.
    std::cout << "First sample:    " << *samples << '\n';
    samples[0] += 2;
    std::cout << "Updated sample:  " << *samples << '\n';

    // Release the entire array once. The local pointer still exists.
    delete[] samples;
    // Clear this pointer before using it again. This assignment frees nothing.
    samples = nullptr;
    std::cout << "Pointer cleared: " << std::boolalpha << (samples == nullptr) << '\n';
}
