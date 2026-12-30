#include "board.h"
#include <iostream>

int main() {

#if BOARD_REV == 1
    constexpr int pin = 13;
#elif BOARD_REV == 2
    constexpr int pin = 5;
#else
#error "Unsupported board revision"
    constexpr int pin = -1;
#endif

    std::cout << "LED pin: " << pin << '\n';
    return 0;
}
