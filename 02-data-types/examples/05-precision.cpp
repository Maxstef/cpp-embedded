// Run from the repository root:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 02-data-types/examples/05-precision.cpp -o build/precision
// ./build/precision
//
// Predict which two of the last three readings will match.

#include <iomanip>  // std::setprecision controls how many digits we display.
#include <iostream>

int main() {
    // The f suffix makes the literal a float. Without it, 0.1 is a double.
    const float single = 0.1f;
    const double direct = 0.1;
    const double widened = single;

    // Default formatting can hide differences between stored values.
    std::cout << "Default: " << single << " | " << direct << '\n';

    // With fixed, precision counts digits AFTER the decimal point.
    // Changing the stream settings leaves all three objects untouched.
    std::cout << std::fixed << std::setprecision(18);
    std::cout << "float:           " << single << '\n';
    std::cout << "double:          " << direct << '\n';
    std::cout << "float to double: " << widened << '\n';
}


// RESULTS:
// Default: 0.1 | 0.1
// float:           0.100000001490116119
// double:          0.100000000000000006
// float to double: 0.100000001490116119