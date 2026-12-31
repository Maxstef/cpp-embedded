# 02.2 · One reading, three number bases

[Exercise](README.md) · [Source](main.cpp) · [Chapter notes](../../notes.md#literal-syntax-vs-stream-formatting)

**One byte per reading.** Each row starts with a single `std::uint8_t`. The program checks that byte against the other two representations at compile time, then prints the same value in three bases.

## Check the conversions

| Given | Decimal | Binary | Hex | Check |
| --- | ---: | --- | --- | --- |
| `0xB6` | 182 | `1011 0110` | `0xB6` | 11 × 16 + 6 = 182 |
| `0b0100'0001` | 65 | `0100 0001` | `0x41` | 4 × 16 + 1 = 65 |
| `15` | 15 | `0000 1111` | `0x0F` | 8 + 4 + 2 + 1 = 15 |

For the first reading, the original assertion correctly checked 182, but the output used a separate byte initialized to `0xAF` (175). Both operations succeeded independently. Passing the checked reading to `printReading` keeps the assertion and display in sync.

```cpp
constexpr std::uint8_t first = 0xB6;
static_assert(first == 0b1011'0110 && first == 182, "Check the hex reading");
printReading(first);
```

## Build and run

From the repository root:

```bash
mkdir -p build
src=02-data-types/exercises/02-number-bases
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/main.cpp" -o build/sensor_bases
./build/sensor_bases
```

Verified on Apple Silicon with Apple Clang and C++17:

```text
Decimal: 182
Binary:  10110110
Hex:     0xb6
Decimal again: 182

Decimal: 65
Binary:  01000001
Hex:     0x41
Decimal again: 65
Direct byte: A

Decimal: 15
Binary:  00001111
Hex:     0xf
Decimal again: 15
```

## Read the output

- **Leading zeros.** `std::bitset<8>` displays exactly eight digits. Hex output uses lowercase digits by default. The program supplies the `0x` prefix, so `0xf` and `0x0F` represent the same value.
- **Stream state.** A newline leaves `std::hex` active. The final `std::dec` restores decimal formatting. In the [introductory example](../../examples/02-number-bases.cpp), the same literal `16` prints as `10` before the reset and `16` afterward.
- **Character vs number.** On this Mac, `std::uint8_t` aliases `unsigned char`. Streaming `second` directly prints `A`. Unary plus in `+reading` promotes the byte to `int`, so the stream prints `65` in decimal. The stored byte stays unchanged.

## What happens if a prediction is wrong?

Changing only `0x2A` to `0x2B` in the introductory example makes the compiler compare 42 with 43. Clang reports:

```text
error: static assertion failed due to requirement 'sample == 43': Check the conversion
```

The check runs during compilation. A failed build cannot produce a new executable. A successful assertion prints nothing at runtime.
