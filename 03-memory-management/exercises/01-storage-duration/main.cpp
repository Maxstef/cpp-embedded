#include <iostream>

int globalCounter = 0; // Global variable with static storage duration

void onPacket() {
    int localCounter = 0; // Local variable with automatic storage duration
    static int staticCounter = 0; // Local variable with static storage duration
    localCounter++;
    staticCounter++;
    globalCounter++;

    std::cout << "Local Counter: " << localCounter << ", "
              << "Address of Local Counter: " << &localCounter << ", "
              << "Static Counter: " << staticCounter << ", "
              << "Address of Static Counter: " << &staticCounter << ", "
              << "Global Counter: " << globalCounter << ", "
              << "Address of Global Counter: " << &globalCounter << '\n';
}

int main() {
    onPacket();
    onPacket();
    onPacket();

    std::cout << "Final Global Counter: " << globalCounter << ", "
              << "Address of Global Counter: " << &globalCounter << '\n';
    return 0;
}