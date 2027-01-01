#include <iostream>

int retryCount = 3;

int main() {
    retryCount++;
    std::cout << "Retry Count: " << retryCount << "\n";

    return 0;
}

// RUN to compile and execute the program:
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/exercises/04-memory-sections/main.cpp -o build/retries
// ./build/retries

// with value 0
// RUN:
// nm -m build/retries | grep retryCount
// RESULT:
// 0000000100008000 (__DATA,__common) external _retryCount

// RUN:
// size -m build/retries | grep -E 'Section (__data|__common|__bss):'
// RESULT:
// Section __common: 4 (zerofill)



// with value 3
// RUN:
// nm -m build/retries | grep retryCount
// RESULT:
// 0000000100008000 (__DATA,__data) external _retryCount