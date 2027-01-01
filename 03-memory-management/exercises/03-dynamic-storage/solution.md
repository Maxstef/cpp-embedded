# 03.3 — ADC snapshot

## Why the first run printed 8

The [program](main.cpp) originally printed `sizeof(adcReadings)`. The compiler uses the type of the expression to determine its size. The type `std::uint16_t*` contains no element count.

| What is measured | Size on this Mac |
| --- | ---: |
| Pointer variable, `sizeof(adcReadings)` | 8 bytes |
| One reading, `sizeof(adcReadings[0])` | 2 bytes |
| Five readings, excluding allocator overhead | 10 bytes |

A 12-bit ADC value fits in a 16-bit unsigned integer. Each reading occupies two 8-bit bytes here, even when its value is zero. Keep the element count alongside the pointer and use it for both allocation and size calculation.

## Addresses and lifetime

- `&adcReadings` gives the address of the pointer variable.
- `adcReadings` and `&adcReadings[0]` give the same address while the array is alive.
- `delete[] adcReadings;` releases the array. Assigning `nullptr` afterward clears the local pointer.

## Verified result

The updated program uses `numReadings` for the allocation, the last index (`numReadings - 1`) and the byte count (`sizeof(std::uint16_t) * numReadings`).

```text
first reading value: 0
last reading value: 4095
total size of readings pointer: 8
total size of readings array: 10
Pointer cleared: true
```

The [AddressSanitizer run](README.md#your-turn--adc-snapshot) reported no memory access errors. The original size calculation was a logic error, so it produced no sanitizer diagnostic.
