#include "led.h"
#include "board.h"
#include <iostream>

namespace led {
    void init() {
        // Initialization code for the LED
        std::cout << "LED ready on pin " << ledPin << "\n";
    }

    void set(bool on) {
        // Code to turn the LED on or off
        if (on) {
            std::cout << "LED: ON\n";
        } else {
            std::cout << "LED: OFF\n";
        }
    }
}
