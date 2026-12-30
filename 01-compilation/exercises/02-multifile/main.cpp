#include <iostream>  // Declares std::cout for terminal output.
#include "math.h"  // Declares add(int, int) so this file can call it.

int main() {
    // Simulate two integers to add.
    const int a = 2;
    const int b = 3;

    // The compiler knows how to call add from the header.
    // The linker connects this call to the definition in math.o.
    // At runtime, the returned int is printed to the terminal.
    std::cout << "Sum: " << add(a, b) << "\n";

    // Zero reports a successful program run.
    return 0;
}
