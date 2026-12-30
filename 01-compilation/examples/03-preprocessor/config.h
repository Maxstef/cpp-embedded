// Include guard: the first inclusion defines this name. A second inclusion
// in the same translation unit skips everything down to the matching #endif.
#ifndef SENSOR_DEMO_CONFIG_H
#define SENSOR_DEMO_CONFIG_H

// Supply a default only when the build command did not define SENSOR_TRACE.
// A command-line value of 0 still counts as a definition.
#ifndef SENSOR_TRACE
#define SENSOR_TRACE 0
#endif

// This is a typed C++ constant. The preprocessor leaves it for the compiler.
// Including this definition twice in one translation unit would be an error.
constexpr int sensorChannel = 2;

#endif // SENSOR_DEMO_CONFIG_H
