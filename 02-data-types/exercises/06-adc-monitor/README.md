# 02.6 · ADC voltage monitor

[Chapter notes](../../notes.md) · [Number bases](../02-number-bases/README.md) · [Voltage exercise](../05-floating-point/README.md)

Build a C++17 console program that turns a simulated 12-bit analog-to-digital converter (ADC) reading into a supply voltage and reports whether the voltage is low. Use one `main.cpp` in this folder. No hardware, interactive input or additional libraries are needed.

## First run

Start with the reading `0x800`. A 12-bit ADC has 4096 codes, numbered 0 through 4095. For this simulator, map the endpoints to 0 and 3300 mV. A real device may specify a different transfer function.

```text
millivolts = floor(raw × 3300 / 4095)
```

Use integer arithmetic for this step. Discard the fractional millivolt only after multiplication. Report **LOW** below 3000 mV and **OK** at or above 3000 mV. Convert the resulting whole millivolts to volts for display only.

Expected output for the first run:

```text
ADC: 2048 | 0x800 | 100000000000 | 1650 mV | 1.650 V | LOW
```

## Complete the monitor

- Write a function that reports one sample. Call it from `main` with the test values below. Separate calls are fine.
- Accept a signed input so the simulated read error `-1` remains distinguishable. Reject any value outside 0–4095 **before** converting it to an unsigned type or doing arithmetic. Print `INVALID` for that sample and continue.
- Choose fixed-width types for the validated code and the intermediate product. Make sure multiplication is safe even on a target with a 16-bit `int`. Name the constants and include units in voltage names.
- Show the same valid code in decimal, hexadecimal with a prefix and 12 binary digits. Print millivolts as decimal and volts with three decimal places. Check the decimal formatting on the second call too.

## Test cases

Run all seven inputs in one execution. The two adjacent codes around the threshold are the most useful check.

| Input | Expected mV | Expected V | Status |
| --- | ---: | ---: | --- |
| `-1` | — | — | INVALID |
| `0` | 0 | 0.000 | LOW |
| `0x800` | 1650 | 1.650 | LOW |
| `3722` | 2999 | 2.999 | LOW |
| `3723` | 3000 | 3.000 | OK |
| `4095` | 3300 | 3.300 | OK |
| `4096` | — | — | INVALID |

<details>
<summary>Hint if the voltage is wrong near full scale</summary>

Calculate the largest possible product before division. Does it fit in the type in which the multiplication takes place? A wider destination cannot repair a result that overflowed earlier. See [arithmetic and conversion](../../notes.md#4-arithmetic-and-conversion).

</details>

## Build and review

Run from the repository root.

```bash
mkdir -p build
src=02-data-types/exercises/06-adc-monitor
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/main.cpp" -o build/adc_monitor
./build/adc_monitor
```

For review, leave the source here and share the output. Explain in one sentence why the type of the intermediate product is sufficient.
