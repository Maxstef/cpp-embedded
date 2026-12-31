# 02.1 · Integer sizes and ranges

## Predict, then measure

Read [01-storage.cpp](../../examples/01-storage.cpp). Use the commands in its opening comment from the repository root. Before running it, predict the size of each object and what the two output lines for the same byte will show.

Change both initializers from 65 to 66. Predict which lines change, rebuild and compare. Restore 65 afterward.

<details>
<summary>Expected output for 65 on the Apple Silicon Mac</summary>

```text
Bits per byte: 8
int: 4 bytes, 32 bits
uint8_t: 1 byte, 8 bits
Direct: A
As int: 65
Range: 0 to 255
```

The direct output depends on the underlying type and character encoding. The size of int depends on the target.

</details>

## Your program

Create `main.cpp` in this folder. Print one row per type with its name, size in bytes, size in bits, minimum and maximum. Use the target's measurements instead of hard-coded numbers.

1. Start with `std::int8_t` and `std::uint8_t`. Print both limits as numbers.
2. Add `char`, `short`, `int`, `long` and `std::uint16_t`. For plain `char`, check the minimum to determine its signedness on this target.
3. Build with C++17 and warnings enabled. Save the executable as `build/integer_ranges`.

Plain output is enough. Repeating a few lines is fine. No templates or table formatting are required.

## Review

Share your build command and output. Which two types occupy the same space but have different ranges? Could the same pair of measurements for `int` and `long` be assumed on a microcontroller?
