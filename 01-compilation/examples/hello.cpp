// Build from the repository root after running: mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 01-compilation/examples/hello.cpp -o build/hello
// Run: ./build/hello
// Expected output: Hello, Embedded C++!

// During preprocessing, #include brings in the standard stream declarations.
// This lets the compiler recognize std::cout and check how we use it.
#include <iostream>

// The runtime calls main when this console program starts.
// The empty parentheses mean no parameters. The result is an integer exit status.
int main() {
    // std:: selects a name from the standard library namespace.
    // cout is the standard output stream, usually connected to the terminal.
    // The first << writes the text and returns the stream, so we can chain
    // another <<. std::endl writes a newline and flushes the stream.
    std::cout << "Hello, Embedded C++!" << std::endl;

    // Return success to the operating system. This does not print a zero.
    // In zsh, run echo $? immediately after ./build/hello to see the status.
    return 0;
}
