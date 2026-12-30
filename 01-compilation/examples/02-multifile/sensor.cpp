// Include our own header so the compiler sees the public declaration
// when it checks this definition.
#include "sensor.h"

// This body provides the code the linker needs for isReady(int).
// In our simulated sensor protocol, status 1 means ready.
// == compares two values and produces a bool.
bool isReady(int status) {
    return status == 1;
}
