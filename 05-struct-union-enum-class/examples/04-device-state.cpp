#include <cstdint>
#include <iostream>

enum class State : std::uint8_t { Idle, Running, Fault };

struct Device {
    State state;
    bool sensorOk;
};

void tick(Device& device) {
    // Evaluate the current state once per call.
    switch (device.state) {
        case State::Idle:
            if (device.sensorOk) {
                device.state = State::Running;
            }
            break; // Resume after the switch, even if the state changed.
        case State::Running:
            if (!device.sensorOk) {
                device.state = State::Fault;
            }
            break;
        case State::Fault:
            // Keep the fault latched until an explicit reset (outside this demo).
            break;
    }
}

const char* nameOf(State state) {
    switch (state) {
        case State::Idle:    return "Idle";
        case State::Running: return "Running";
        case State::Fault:   return "Fault";
    }
    return "Unknown";
}

int main() {
    Device device{State::Idle, true};
    std::cout << nameOf(device.state) << '\n';
    tick(device);
    std::cout << nameOf(device.state) << '\n';
    device.sensorOk = false;
    tick(device);
    std::cout << nameOf(device.state) << '\n';
    device.sensorOk = true;
    tick(device);
    std::cout << nameOf(device.state) << '\n';
}
