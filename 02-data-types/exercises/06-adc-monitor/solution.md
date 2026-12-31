# 02.6 · ADC voltage monitor

[Exercise](README.md) · [Source](main.cpp) · [Chapter notes](../../notes.md#why-widen-before-multiplying)

**The alarm boundary lies between codes 3722 and 3723.** The first produces 2999 mV (LOW). The next reaches 3000 mV (OK). The comparison uses whole millivolts, so rounding the voltage for display cannot change the status.

## Build and run

From the repository root:

```bash
mkdir -p build
src=02-data-types/exercises/06-adc-monitor/main.cpp
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/adc_monitor
./build/adc_monitor
```

## Observed output

The first line is an extra sample. The remaining seven cover the exercise cases, including both invalid inputs.

```text
ADC: 4000 | 0xfa0 | 111110100000 | 3223 mV | 3.223 V | OK
ADC: -1 | INVALID
ADC: 0 | 0x0 | 000000000000 | 0 mV | 0.000 V | LOW
ADC: 4095 | 0xfff | 111111111111 | 3300 mV | 3.300 V | OK
ADC: 3722 | 0xe8a | 111010001010 | 2999 mV | 2.999 V | LOW
ADC: 3723 | 0xe8b | 111010001011 | 3000 mV | 3.000 V | OK
ADC: 2048 | 0x800 | 100000000000 | 1650 mV | 1.650 V | LOW
ADC: 4096 | INVALID
```

## Follow a single reading

For code 2048, the simulated 12-bit converter maps the endpoints 0 and 4095 to 0 and 3300 mV.

1. **Validate.** The signed `std::int16_t` input preserves the error code −1. Values outside 0–4095 return early from `processReading`, so the next sample still runs.
2. **Scale.** Multiply 2048 by 3300 to get 6,758,400. Integer division by 4095 discards the fractional millivolt, giving 1650 mV. Dividing the code by 4095 first would give zero.
3. **Decide.** Compare 1650 with the 3000 mV threshold. The result is LOW.
4. **Display.** The same code appears as `2048`, `0x800` and `100000000000`. Restore `std::dec` after hexadecimal output. Dividing the millivolts by `1000.0f` and printing three decimal places gives `1.650 V`.

## Why the cast belongs inside the product

```cpp
const std::uint32_t voltageMv =
    (static_cast<std::uint32_t>(adcReading) * nominalVoltageMv) / maxAdcValue;
```

The largest product is **4095 × 3300 = 13,513,500**. It requires 24 unsigned value bits. Widening one validated operand before multiplication gives the expression enough range even when `int` has only 16 bits. Casting the product afterward would be too late.

## Verification

Apple Clang on arm64 macOS compiled the program without warnings. A separate temporary test called `processReading` for all 4096 valid codes plus −1 and 4096. All 4098 lines matched an integer reference calculation, including the base conversions, voltage formatting and status. The 16-bit case was checked by reasoning about the type ranges.
