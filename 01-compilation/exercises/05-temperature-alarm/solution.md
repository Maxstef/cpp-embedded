# 01.5 · Temperature alarm — build report

[Exercise](README.md) · [Application](main.cpp) · [Sensor](sensor.cpp) · [LED](led.cpp) · [Board configuration](board.h)

**Five object files produce four firmware variants.** Each binary uses the same application object, one LED implementation and one sensor implementation. The alarm turns on at **30 °C**, regardless of board revision.

| Executable | Board | LED pin | Trace | Reading | LED |
| --- | ---: | ---: | --- | ---: | --- |
| `alarm_default` | 1 | 13 | Off | 32 °C | ON |
| `alarm_1_trace` | 1 | 13 | On | 32 °C | ON |
| `alarm_2` | 2 | 5 | Off | 32 °C | ON |
| `alarm_2_trace` | 2 | 5 | On | 32 °C | ON |

## 1. Build the default configuration

Run the shell blocks in order from the repository root in the same terminal. The commands use Bash or Zsh arrays to keep the compiler flags consistent.

```bash
mkdir -p build
src=01-compilation/exercises/05-temperature-alarm
flags=(-std=c++17 -Wall -Wextra -Wpedantic -g -O0)

clang++ "${flags[@]}" -c "$src/led.cpp" -o build/alarm_led.o
clang++ "${flags[@]}" -c "$src/sensor.cpp" -o build/alarm_sensor.o
clang++ "${flags[@]}" -c "$src/main.cpp" -o build/alarm_main.o

clang++ build/alarm_main.o build/alarm_led.o build/alarm_sensor.o -o build/alarm_default
./build/alarm_default
```

```text
LED ready on pin 13
Sensor ready
Temperature: 32 C
LED: ON
```

This implementation initializes the LED first and names the default executable `alarm_default`. The exercise shows the sensor first and calls the executable `alarm`. Here `main` requests the temperature display through `sensor::readCelsius(true)`. It reads once and passes the result of the threshold comparison to `led::set`.

### Inspect the two initialization functions

```bash
nm -C build/alarm_default | grep -F '::init()'
```

The two symbols are `led::init()` and `sensor::init()`. The namespace identifies the module even though both functions have the same name and parameter list.

## 2. Switch to revision 2 and enable tracing

Only [led.cpp](led.cpp) includes `board.h`. Only [sensor.cpp](sensor.cpp) checks `SENSOR_TRACE`. Recompile those two files with their respective flags and reuse `alarm_main.o`.

```bash
clang++ "${flags[@]}" -DBOARD_REV=2 -c "$src/led.cpp" -o build/alarm_led_2.o
clang++ "${flags[@]}" -DSENSOR_TRACE=1 -c "$src/sensor.cpp" -o build/alarm_sensor_trace.o

clang++ build/alarm_main.o build/alarm_led_2.o build/alarm_sensor_trace.o -o build/alarm_2_trace
./build/alarm_2_trace
```

```text
LED ready on pin 5
Sensor ready
Trace: reading sensor
Temperature: 32 C
LED: ON
```

The build flag controls whether the trace statement exists in the compiled function. The `verbose` argument independently controls whether the function prints the reading at runtime.

## 3. Link the two remaining variants

The required objects already exist. Swap just the sensor object to enable tracing on revision 1, or just the LED object to switch the default build to revision 2.

```bash
clang++ build/alarm_main.o build/alarm_led.o build/alarm_sensor_trace.o -o build/alarm_1_trace
./build/alarm_1_trace

clang++ build/alarm_main.o build/alarm_led_2.o build/alarm_sensor.o -o build/alarm_2
./build/alarm_2
```

**Incremental build rule:** starting with only the default objects, a board revision change requires recompiling `led.cpp` and relinking. Once the matching LED object exists, relinking alone is enough. If `sensor.cpp` changes, refresh both sensor variants before reusing them.

## 4. Check the threshold

The original experiments used separate sensor objects for 29 °C and 30 °C. These commands reproduce them using temporary source copies under `build/`. The `-I` option lets the copies find the original `sensor.h`.

```bash
for t in 29 30; do
    sed "s/const int temperature = 32;/const int temperature = $t;/" "$src/sensor.cpp" > "build/alarm_sensor_$t.cpp"
    clang++ "${flags[@]}" -I"$src" -c "build/alarm_sensor_$t.cpp" -o "build/alarm_sensor_$t.o"
    clang++ build/alarm_main.o build/alarm_led.o "build/alarm_sensor_$t.o" -o "build/alarm_$t"
    "./build/alarm_$t"
done
```

| Reading | Comparison | Observed |
| --- | --- | --- |
| 29 °C | `29 >= 30` is false | `LED: OFF` |
| 30 °C | `30 >= 30` is true | `LED: ON` |
| 32 °C (default) | `32 >= 30` is true | `LED: ON` |

The 30 °C case catches an accidental change from `>=` to `>`.

## 5. Validate the build flags

An explicit zero should behave like the default. This revision 2 build prints the reading and no trace line.

```bash
clang++ "${flags[@]}" -DSENSOR_TRACE=0 -c "$src/sensor.cpp" -o build/alarm_sensor_quiet.o
clang++ build/alarm_main.o build/alarm_led_2.o build/alarm_sensor_quiet.o -o build/alarm_2_quiet
./build/alarm_2_quiet
```

The final check **intentionally fails**. Checking the LED translation unit is enough to exercise the guard in `board.h`.

```bash
clang++ "${flags[@]}" -DBOARD_REV=3 -fsyntax-only "$src/led.cpp"
```

```text
error: "Unsupported board revision"
```

The preprocessor rejects the board before linking. The placeholder pin keeps later diagnostics focused on the unsupported revision.
