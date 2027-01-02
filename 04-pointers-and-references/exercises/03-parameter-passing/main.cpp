#include <iostream>

void swapByPointer(int* a, int* b) {
    if (a == nullptr || b == nullptr) {
        return; // At least one pointer is null.
    }
    int temp = *a;
    *a = *b;
    *b = temp;
}


void swapByReference(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main () {

    int a = 21;
    int b = 8;

    std::cout << "Initial values: a = " << a << ", b = " << b << '\n';

    swapByPointer(&a, &b);
    std::cout << "After swapByPointer: a = " << a << ", b = " << b << '\n';

    swapByReference(a, b);
    std::cout << "After swapByReference: a = " << a << ", b = " << b << '\n';

    swapByPointer(nullptr, &b); // Test with a null pointer
    std::cout << "After swapByPointer with nullptr: a = " << a << ", b = " << b << '\n';

    swapByReference(a, a);
    std::cout << "After swapByReference with same variable: a = " << a << ", b = " << b << '\n';


    return 0;
}