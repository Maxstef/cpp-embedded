#include <iostream>

int main() {
    int value = 42;
    int* pointer = &value;

    *pointer = 100;

    std::cout << value << "\n";

    return 0;
}