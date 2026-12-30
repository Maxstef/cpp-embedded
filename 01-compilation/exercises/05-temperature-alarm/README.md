# 01.5 · Temperature alarm

Simulate one measurement cycle on a device with a temperature sensor and a warning LED. The same application runs on two board revisions. Everything happens in the terminal.

**Acceptance rule** — Turn the LED on at **30 °C or above**. Below 30 °C, report that it is off. The board revision changes the LED pin. It must never change the alarm threshold.

## 1. Start with a single working build

Create the files in this folder. Start with pin 13, one simulated reading of 32 °C and no trace output.

| File | Responsibility |
| --- | --- |
| `sensor.h`, `sensor.cpp` | Declare and define `sensor::init()` and `sensor::readCelsius()`. The latter returns an `int`. |
| `led.h`, `led.cpp` | Declare and define `led::init()` and `led::set(bool on)`. The LED module knows the pin and prints its state. |
| `board.h` | Hold the typed LED pin constant. Include this header only in `led.cpp`. |
| `main.cpp` | Initialize the sensor and LED, read once, print the reading and pass the alarm decision to the LED module. |

Use include guards. Each implementation should include its own interface header. Both `init()` functions return `void` and print one line each. Keep `main` in the global namespace.

From the repository root, compile the three translation units separately with C++17, warnings, debug information and optimization disabled. Link their object files into `build/alarm`. Keep all generated files under `build/`. The current VS Code F5 task builds only one source file.

Expected output:

```text
Sensor ready
LED ready on pin 13
Temperature: 32 C
LED: ON
```

**First checkpoint:** run the program and inspect the two `init()` symbols with `nm -C`. Which part of each name tells you which module supplied it?

## 2. Build two variants

Keep the application logic unchanged. Set both options from the compiler command line.

- In `board.h`, use `BOARD_REV` to select pin 13 for revision 1 (default) or pin 5 for revision 2. Reject any other revision with a clear `#error`.
- In `sensor.cpp`, use `SENSOR_TRACE` to include a diagnostic line inside `readCelsius()`. Default to 0. An explicit 0 must also disable the message.

With `-DBOARD_REV=2 -DSENSOR_TRACE=1`, expect:

```text
Sensor ready
LED ready on pin 5
Trace: reading sensor
Temperature: 32 C
LED: ON
```

## 3. Test the boundaries

Predict each result before building. Change the simulated reading in the sensor implementation for the temperature tests. Restore 32 °C afterward.

| Reading | Build options | Expected result |
| --- | --- | --- |
| 29 °C | Defaults | Pin 13, no trace, LED OFF |
| 30 °C | Defaults | Pin 13, no trace, LED ON |
| 32 °C | `-DBOARD_REV=2 -DSENSOR_TRACE=0` | Pin 5, no trace, LED ON |
| 32 °C | `-DBOARD_REV=3` | Build fails with the unsupported revision diagnostic |

**Incremental build challenge:** starting from a working default build, change only the board revision. Which object files can you reuse? Rebuild the minimum and verify the new pin.

## Review

Share your commands, observed results and reasoning about the incremental build in the chat or in a local `solution.md`. Leave your working source here for review.

References: [Multi-file build](../../notes.md#why-can-compilation-succeed-and-linking-fail) · [Conditional compilation](../../notes.md#conditional-compilation) · [Namespaces](../../notes.md#4-namespaces)
