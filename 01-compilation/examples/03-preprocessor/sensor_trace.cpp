// Run from the repository root. Predict which lines each build will print.
// mkdir -p build
// src=01-compilation/examples/03-preprocessor/sensor_trace.cpp
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/sensor_quiet
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DSENSOR_TRACE=1 "$src" -o build/sensor_trace
// ./build/sensor_quiet
// ./build/sensor_trace

#include "config.h"
#include "config.h"  // Deliberate repeat to test the include guard.
#include <iostream>

int main() {
    // The preprocessor evaluates this condition before C++ type checking.
    // With SENSOR_TRACE set to 0, the compiler never sees the next statement.
#if SENSOR_TRACE
    std::cout << "Trace: channel " << sensorChannel << '\n';
#endif

    // Both builds perform the same simulated sensor read.
    const int sample = 42;
    std::cout << "Sample: " << sample << '\n';
    return 0;
}


// RESULTS:
// cpp-embedded % mkdir -p build
// cpp-embedded % src=01-compilation/examples/03-preprocessor/sensor_trace.cpp
// cpp-embedded % clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/sensor_quiet
// cpp-embedded % clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DSENSOR_TRACE=1 "$src" -o build/sensor_trace
// cpp-embedded % ./build/sensor_quiet
// Sample: 42
// cpp-embedded % ./build/sensor_trace
// Trace: channel 2
// Sample: 42


// Inspect preprocessed code Experiment
// cpp-embedded % src=01-compilation/examples/03-preprocessor/sensor_trace.cpp
// cpp-embedded % clang++ -std=c++17 -E -P "$src" | sed -n '/^int main()/,$p'
// int main() {
//     const int sample = 42;
//     std::cout << "Sample: " << sample << '\n';
//     return 0;
// }
// cpp-embedded % clang++ -std=c++17 -E -P -DSENSOR_TRACE=1 "$src" | sed -n '/^int main()/,$p'
// int main() {
//     std::cout << "Trace: channel " << sensorChannel << '\n';
//     const int sample = 42;
//     std::cout << "Sample: " << sample << '\n';
//     return 0;
// }
