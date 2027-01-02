#include <iostream>

int main() {
    int a = 10;
    int b = 20;
    int* p = &a;
    int* q = p; // Copy the address. Each pointer has its own storage.

    *p += 5; // Break here. Step over one assignment at a time.
    p = &b;  // Change the address stored in p. Watch q as well.
    *p = *q + 2; // Read through q, then write through p.

    // Print addresses separately from the values at those addresses.
    std::cout << "&a = " << &a << ", &b = " << &b << '\n';
    std::cout << "&p = " << &p << ", p = " << p << ", *p = " << *p << '\n';
    std::cout << "&q = " << &q << ", q = " << q << ", *q = " << *q << '\n';

    p = nullptr; // Stop pointing at an object. Do not dereference p now.
    std::cout << std::boolalpha << "p is null: " << (p == nullptr) << '\n';
    std::cout << "a = " << a << ", b = " << b << '\n';
}



// | Step               | `a` | `b` | `*p`| `*q`| `p == q` |
// |--------------------|---: |---: |---: |---: |---       |
// | Initial            | 10  | 20  | 10  | 10  | true     |
// | `*p += 5;`         | 15  | 20  | 15  | 15  | true     |
// | `p = &b;`          | 15  | 20  | 20  | 15  | false    |
// | `*p = *q + 2;`     | 15  | 17  | 17  | 15  | false    |