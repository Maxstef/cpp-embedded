# 02.5 · Detecting low supply voltage

[Exercise](README.md) · [Source](main.cpp) · [IEEE 754 notes](../../notes.md#ieee-754-and-the-extra-decimal-digits) · [Precision example](../../examples/05-precision.cpp)

**At 3300 mV the supply is OK.** The program compares whole millivolts and converts the reading to volts for display. Both floating-point results round to 3.300 V on screen, but they differ internally.

## Build and run

Run from the repository root. The current source uses 3300 mV.

```bash
mkdir -p build
src=02-data-types/exercises/05-floating-point/main.cpp
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/voltage
./build/voltage
```

```text
Sensor reading: 3300 mV
Voltage: 3.300 V
Voltage: 3.300 V
STATUS OK
float:           3.299999952316284180
double:          3.299999999999999822
```

## Test the boundary

The following results were verified with Apple Clang on arm64 macOS. Only the input changed. The threshold stayed at 3300 mV.

| Input | Both at 3 places | Float at 18 places | Double at 18 places | Status |
| ---: | ---: | ---: | ---: | :--- |
| 3299 mV | 3.299 V | 3.299000024795532227 | 3.298999999999999932 | LOW |
| 3300 mV | 3.300 V | 3.299999952316284180 | 3.299999999999999822 | OK |
| 3301 mV | 3.301 V | 3.301000118255615234 | 3.301000000000000156 | OK |

<details>
<summary>Repeat all three runs without editing main.cpp</summary>

Run this block after the setup above. It changes only the reading in a temporary copy under `build/`.

```bash
for mv in 3299 3300 3301; do
    sed "s/voltage = 3300;/voltage = $mv;/" "$src" > build/voltage_case.cpp
    clang++ -std=c++17 -Wall -Wextra -Wpedantic build/voltage_case.cpp -o build/voltage_case &&
        ./build/voltage_case
done
```

</details>

## Why the two conversions differ

```cpp
float voltageFloat = voltage / 1000.0f;
double voltageDouble = voltage / 1000.0;
```

The readings and the divisor 1000 are exactly representable in both formats. Rounding occurs when division produces a fraction such as 3.3. The suffix on the divisor selects the arithmetic type.

| Expression at 3300 mV | Arithmetic | Result |
| --- | --- | --- |
| `voltage / 1000` | Integer | 3, fractional part discarded |
| `voltage / 1000.0f` | Float | Approximately 3.2999999523 |
| `voltage / 1000.0` | Double | Approximately 3.2999999999999998 |

Both calculations start from the original reading. Assigning `voltageFloat` to a double instead would preserve its earlier rounding error.

## Why compare in millivolts?

At the boundary, `3300 >= 3300` is true. Comparing `3.3f >= 3.3` on this Mac gives false because the float is slightly smaller than the double. Identical formatted text can hide that difference.

The 3299 mV row shows rounding in opposite directions. The float lies just above 3.299 and the double just below it. Those extra digits describe the representation. The smallest change the sensor can report remains **1 mV**.
