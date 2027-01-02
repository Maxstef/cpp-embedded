#include <cstdint>
#include <iostream>

// An unscoped enum introduces its names into the surrounding scope.
enum LegacyState { Idle, Running };

// Scoped enums can reuse names without ambiguity.
enum class Motor : std::uint8_t { Idle = 0, Running = 1 };
enum class Pump : std::uint8_t { Idle = 0, Running = 1 };

int main() {
    int legacyCode = Running; // Implicit conversion to int.
    Motor motor = Motor::Running;
    Pump pump = Pump::Running;

    // int code = motor;    // No implicit conversion to int.
    // bool same = motor == pump; // Different enum types.
    std::cout << "Legacy code: " << legacyCode << '\n';
    std::cout << "Motor code: " << static_cast<int>(motor) << '\n';
    std::cout << "Pump code: " << static_cast<int>(pump) << '\n';
    std::cout << "Motor state bytes: " << sizeof(Motor) << '\n';
}
