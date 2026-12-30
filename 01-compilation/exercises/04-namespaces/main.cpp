#include <iostream>

namespace timer {
    void start() {
        std::cout << "Timer started\n";
    }
}

namespace uart {
    void start() {
        std::cout << "UART started\n";
    }
}

int main() {
    // using namespace timer;
    // using namespace uart;
    timer::start();
    uart::start();
    // start();
    return 0;
}
