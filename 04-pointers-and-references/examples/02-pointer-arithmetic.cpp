#include <iostream>

int main() {
    int samples[] = {10, 20, 30};
    int* p = samples; // The array converts to a pointer to its first element.
    std::cout << "Element bytes: " << sizeof(*p) << '\n';
    std::cout << "Start: " << p << '\n';

    p++;     // Break here. Step to the next element and watch the address.
    (*p)++;  // The parentheses select the integer to increment.
    std::cout << "Now: " << p << ", value: " << *p << '\n';

    // Both expressions use the current position as their starting point.
    std::cout << "Next: " << p[1] << " and " << *(p + 1) << '\n';
    std::cout << "Index: " << p - samples << '\n'; // Distance in elements.
    std::cout << "Array: " << samples[0] << ' ' << samples[1] << ' ' << samples[2] << '\n';
}



// RESULTS:
// Element bytes: 4
// Start: 0x16da7e380
// Now: 0x16da7e384, value: 21
// Next: 30 and 30
// Index: 1
// Array: 10 21 30
