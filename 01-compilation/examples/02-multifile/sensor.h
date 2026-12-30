// Process this header at most once per translation unit.
// Both main.cpp and sensor.cpp still see the declaration independently.
#pragma once

// A declaration describes the interface. The caller supplies an integer
// status and receives a bool. The semicolon ends the declaration.
// The rule for interpreting the status lives in sensor.cpp.
bool isReady(int status);
