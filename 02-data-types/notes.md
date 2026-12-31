# 02 · Data types and number representation

[All chapters](../README.md) · [Memory →](../03-memory-management/notes.md)

**How many values can a sensor report?** With N bits there are 2ᴺ distinct patterns. An unsigned 12-bit sample ranges from 0 to 4095. The sample width, the storage type and the wire format are separate choices.

[Example — Inspect one reading](examples/01-storage.cpp) · [Practice 02.1 — Integer sizes and ranges](exercises/01-integer-ranges/README.md)

## 1. One value, three ways to write it

```text
bit weight    128  64  32  16   8   4   2   1
bit             0   0   0   0   1   1   0   1
hex digit       └──── 0 ────┘   └──── D ────┘
```

`0b00001101`, `0x0D` and `13` all mean 8 + 4 + 1. Each hex digit represents four bits. Leading zeros in a binary literal do not set the storage width.

A **bit** has two states. A C++ **byte** is the size of a `char`. `sizeof(char)` is always 1. Check `CHAR_BIT` in `<climits>` for bits per byte, typically 8.

### Convert one nibble at a time

A **nibble** holds four bits. Since 2⁴ = 16, one hexadecimal digit covers exactly one nibble. Group binary digits from the right and pad the left with zeros if needed. Within **each** group, the weights restart at 8, 4, 2, 1.

| Hex | Bits | Decimal | Hex | Bits | Decimal |
| --- | --- | ---: | --- | --- | ---: |
| 0 | 0000 | 0 | 8 | 1000 | 8 |
| 1 | 0001 | 1 | 9 | 1001 | 9 |
| 2 | 0010 | 2 | A | 1010 | 10 |
| 3 | 0011 | 3 | B | 1011 | 11 |
| 4 | 0100 | 4 | C | 1100 | 12 |
| 5 | 0101 | 5 | D | 1101 | 13 |
| 6 | 0110 | 6 | E | 1110 | 14 |
| 7 | 0111 | 7 | F | 1111 | 15 |

For two hex digits, multiply the high digit by 16 and add the low digit. Cross-check with the bit weights above.

<details>
<summary>Worked conversions from practice 02.2</summary>

| Starting value | High nibble | Low nibble | Cross-check |
| --- | --- | --- | --- |
| `0xB6` | `1011` = B | `0110` = 6 | 11 × 16 + 6 = 182 |
| `0100 0001` (binary) | `0100` = 4 | `0001` = 1 | `0x41` = 4 × 16 + 1 = 65 |
| 15 (decimal) | `0000` = 0 | `1111` = F | `0x0F` = 8 + 4 + 2 + 1 |

Compare nearby values. `1100 0110` is `0xC6` (198), `0x81` is 129 and `0x0E` is 14.

</details>

### Literal syntax vs stream formatting

The compiler reads a literal once. Later, the output stream decides how to display the resulting value.

- In C++17, `42`, `0b0010'1010` and `0x2A` have the same value. The apostrophe separates digits for readability.
- **Watch the leading zero.** In source code, `01111` is octal (585 decimal). Use `0b0000'1111` for binary 15. In a diagram, leading zeros simply pad the display.
- `static_assert(0b0010'1010 == 0x2A);` checks a constant expression during compilation.
- `std::bitset<8>(value)` from `<bitset>` displays eight binary digits, including leading zeros. For wider unsigned inputs it keeps only the low eight bits.

```cpp
#include <iostream>

int main() {
    const int value = 42;
    std::cout << std::dec << value << '\n'; // 42
    std::cout << std::hex << value << '\n'; // 2a
    std::cout << 16 << '\n';                // 10
    std::cout << std::dec << 16 << '\n';    // 16
}
```

`std::hex` persists across newlines on the same stream. The third line displays decimal 16 as one group of sixteen and zero units. The variable and its storage size stay unchanged.

By default, `std::hex` prints lowercase digits without a prefix. The [sensor example](examples/02-number-bases.cpp) writes `"0x"` explicitly. Alternatively, `std::showbase` adds a prefix for nonzero hex values and `std::uppercase` selects uppercase letters. Restore the defaults with `std::dec`, `std::noshowbase` and `std::nouppercase`.

[Practice 02.2 — One reading, three number bases](exercises/02-number-bases/README.md)

## 2. How wide is a type?

| Type | C++17 rule or typical use |
| --- | --- |
| `char` | One byte. Plain char signedness depends on the implementation. |
| `short`, `int` | At least 16 bits each. An int may be 16 bits on an MCU and 32 on a desktop. |
| `long`, `long long` | At least 32 and 64 bits respectively. |
| `float`, `double` | Floating point, commonly 4 and 8 bytes. Check your target. |

`sizeof(T)` counts bytes. `std::numeric_limits<T>` from `<limits>` reports range and precision. For floating point, `min()` gives the smallest positive normal value. Use `lowest()` for the most negative finite value.

### Same value, different storage

```cpp
int x = 0xFF;
std::uint8_t y = 255;
std::uint16_t z = 0b11111111;
```

All three literals have type `int` and value 255. Each declaration chooses the destination type. On this Apple Silicon Mac the sizes are:

| Object | Bytes | Bits | Value in binary, most significant bit first |
| --- | ---: | ---: | --- |
| `x` | 4 | 32 | `00000000 00000000 00000000 11111111` |
| `y` | 1 | 8 | `11111111` |
| `z` | 2 | 16 | `00000000 11111111` |

Two hex digits can describe eight bits. Writing `0xFF` does not request one byte of storage. Use `sizeof(x) * CHAR_BIT` to count all bits in the object representation, including any padding.

## 3. Signedness and exact widths

The optional exact-width types in `<cstdint>` specify the bit count when available.

| Type | Range |
| --- | --- |
| `std::uint8_t` | 0 … 255 |
| `std::int8_t` | −128 … 127 |
| `std::uint16_t` | 0 … 65,535 |
| `std::int16_t` | −32,768 … 32,767 |

In two’s complement, the bit pattern `11111111` represents −1 as a signed 8-bit value and 255 as an unsigned one. C++17 does not require two’s complement for every signed integer type.

## 4. Arithmetic and conversion

Predict the two values before reading the explanation.

```cpp
std::uint8_t level = 250;
int sum = level + 10;
std::uint8_t stored = static_cast<std::uint8_t>(sum);
```

The byte promotes to `int`. The literal `10` already has type `int`. The sum is **260**. Conversion to an unsigned 8-bit type reduces it modulo 256, giving **4**. Signed `int` overflow is undefined behavior. Never rely on it wrapping.

A stream may treat an 8-bit integer as a character. Use `static_cast<int>(stored)` to print its numeric value.

### Does the destination change the addition?

```cpp
std::uint8_t a = 250;
std::uint8_t b = 20;

auto x = a + b;
std::uint8_t y = a + b;
std::uint16_t z = a + b;
```

1. **Promote.** Both operands become `int` because `int` can represent every value from 0 to 255.
2. **Add.** All three expressions produce the same `int` value, 270.
3. **Initialize.** `auto` deduces a fixed type at compile time. An explicit destination type may require a conversion.

| Object | Type | Value | Why |
| --- | --- | ---: | --- |
| `x` | `int` | 270 | Deduced from the addition |
| `y` | `std::uint8_t` | 14 | 270 % 256 = 14 |
| `z` | `std::uint16_t` | 270 | The value fits |

Try 200 and 100 instead. The sum becomes 300 and the 8-bit unsigned result becomes 44. The modulus is **256**, the number of distinct values, even though the largest value is **255**.

### Check the expression type directly

In the [promotion example](examples/03-integer-promotion.cpp), `std::is_same_v<decltype(first + second), int>` checks the exact type of the sum. Include `<type_traits>`. Equal sizes alone cannot distinguish `int` from `unsigned int`.

- **Promotion** depends on the full range of the operand type. Even two small `std::uint8_t` values promote to `int` before addition or subtraction.
- **Storage** can introduce a separate conversion after arithmetic. Choose a result type that preserves the information you need.

### Why can a negative number compare greater than 1?

**Ask which type both operands have at the moment of comparison.** C++ first promotes narrow integers, then selects a common type if the types still differ. These steps are part of the *usual arithmetic conversions*.

```cpp
#include <cstdint>
#include <iostream>

int main() {
    int a = -1;
    std::uint8_t small = 1;
    unsigned int wide = 1;

    std::cout << std::boolalpha;
    std::cout << (a < small) << '\n';  // true
    std::cout << (a < wide) << '\n';   // false, intentional warning
    std::cout << +static_cast<std::uint8_t>(a) << '\n';  // 255
}
```

| Right operand | Common type on this Mac | Actual comparison | Result |
| --- | --- | --- | --- |
| `std::uint8_t small` | `int` | −1 < 1 | `true` |
| `unsigned int wide` | `unsigned int` | 4,294,967,295 < 1 | `false` |

- **First comparison:** every value from 0 through 255 fits in `int`, so `small` promotes to `int`. The negative operand stays signed.
- **Second comparison:** `int` and `unsigned int` have equal rank. The signed operand converts to the unsigned type. The original variable `a` still holds −1 afterward.

**Where does 255 come from?** Converting −1 to an unsigned type with N value bits gives 2ᴺ − 1. The last line explicitly asks for 8 bits. Unary `+` then promotes the byte for numeric output.

| Destination for −1 | Result |
| --- | ---: |
| `std::uint8_t` | 255 |
| `std::uint16_t` | 65,535 |
| `std::uint32_t` | 4,294,967,295 |
| `std::uint64_t` | 18,446,744,073,709,551,615 |

**Portability trap:** `std::uint16_t` promotes to `int` on this Mac. On a target with a 16-bit `int`, the full range 0…65,535 cannot fit, so the comparison with `int` can become unsigned.

#### Sensor example: check the error before the threshold

Suppose a sensor reports only nonnegative readings and reserves −1 for a failed read. With `int reading = -1;` and `unsigned int threshold = 30;`, the expression `reading > threshold` is true. Clang flags this comparison with `-Wsign-compare`.

```cpp
constexpr int threshold = 30;
if (reading == -1) {
    // Report a sensor fault. Skip the temperature comparison.
} else if (reading >= threshold) {
    // The reading reached the alarm threshold.
}
```

Use compatible types for readings and thresholds. If negative temperatures are valid, report sensor errors separately so −1 °C remains a valid measurement.

[Practice 02.3 — Measure a falling sensor reading](exercises/03-integer-promotion/README.md)

### Why widen before multiplying?

In the [ADC monitor](exercises/06-adc-monitor/solution.md), the final voltage fits in 16 bits. The intermediate product needs 24 bits.

```cpp
// Assume a validated 12-bit code and a 16-bit unsigned scale factor.
const auto product = static_cast<std::uint32_t>(code) * scaleMv;
```

Casting just one operand changes the arithmetic type before multiplication. On a target where both operands would otherwise multiply as 16-bit unsigned integers, 4095 × 3300 would wrap to 13,084. Dividing that by 4095 yields 3 mV instead of 3300 mV. A wider destination cannot recover lost bits.

### When should a counter wrap?

A packet sequence number can repeat after 255. A buffer with 255 occupied slots must never appear empty just because another packet arrived. Decide what crossing the boundary means before choosing the update rule.

| Operation | What C++17 does |
| --- | --- |
| A `std::uint8_t` holding 255 plus `1` | Promotes the byte to `int`. The sum is 256. |
| Convert 256 or −1 to `std::uint8_t` | Reduces modulo 256, producing 0 or 255 respectively. |
| Add `1u` to the maximum `unsigned int` | The arithmetic itself wraps to 0 modulo 2ᴺ, where N is the number of value bits. |
| Increase a maximum `int` by one or decrease a minimum `int` by one | Signed arithmetic overflow has undefined behavior in either direction. |

The lower-bound case is often called integer *underflow*. For a one-step signed update, check the current value against `std::numeric_limits<int>::max()` or `lowest()` **before** doing arithmetic. Assigning an already overflowing expression to a wider type is too late.

[Example — Packet sequence](examples/04-counter.cpp) · [Practice 02.4 — Protect a receive buffer](exercises/04-overflow/README.md)

## 5. Floating point and units

### IEEE 754 and the extra decimal digits

**Why does the first visible difference move?** Floating-point precision is measured in significant digits. The position of the decimal point and the distance to the nearest representable value both affect which printed digit changes first.

These are the formats used on this Apple Silicon Mac. Check the target compiler and ABI before assuming the same layout on an MCU.

| C++ type | IEEE 754 format | Sign | Exponent | Stored fraction | Precision for normal values |
| --- | --- | ---: | ---: | ---: | ---: |
| `float` | binary32 | 1 bit | 8 bits | 23 bits | 24 bits ≈ 7.2 decimal digits |
| `double` | binary64 | 1 bit | 11 bits | 52 bits | 53 bits ≈ 16 decimal digits |

A normal binary value has the form `±1.fraction × 2^exponent`. The leading 1 is implicit, giving one more bit of precision than the stored fraction. Multiplying the precision in bits by log₁₀(2) gives the approximate decimal figures above. In C++, `std::numeric_limits<T>::digits` reports 24 and 53 for these types.

```text
Decimal 0.5 → binary 0.1                      (exact)
Decimal 0.1 → binary 0.00011001100110011…     (repeats)
```

The finite representation rounds the repeating fraction. Printing more places reveals the decimal expansion of that rounded value. For example, these are the exact values stored on this Mac:

```text
0.1f   0.100000001490116119384765625
0.1    0.1000000000000000055511151231257827021181583404541015625
```

The digits are deterministic. A different input can round up, round down or be exact. As the magnitude grows, the spacing between adjacent normal values increases in steps. Within the interval from 2 up to 4, adjacent binary32 values are 2⁻²² apart, about 0.000000238 V for a voltage reading.

### Stored precision vs displayed precision

| Expression | What happens |
| --- | --- |
| `0.1f` | The literal is rounded to float precision. |
| `0.1` | The literal is rounded to double precision. |
| `static_cast<double>(0.1f)` | The double preserves the already rounded float value. |

`std::setprecision(n)` from `<iomanip>` controls significant digits in default formatting. With `std::fixed`, it selects digits after the decimal point. Extra printed digits reveal rounding but cannot improve the measurement.

### A threshold that looks equal

```cpp
const float measured = 3.3f;
const double threshold = 3.3;
const bool ok = measured >= threshold;  // false on this target
```

The comparison promotes `measured` to `double`. Widening preserves the original rounded value exactly. It cannot recover the precision lost when the float was created.

```text
3.3f → double   3.2999999523162841796875
3.3             3.29999999999999982236431605997495353221893310546875
```

Both print as `3.300` with three decimal places, but the first is smaller. The [voltage experiment](exercises/05-floating-point/solution.md) shows how this matters at the threshold.

For a sensor reporting whole millivolts, compare the integer reading and threshold in the same units. Convert to volts for display. With two integer operands, division discards the fractional part before assignment.

[Example — Inspect precision](examples/05-precision.cpp) · [Practice 02.5 — Supply voltage](exercises/05-floating-point/README.md)

[Mini-project 02.6 — ADC voltage monitor](exercises/06-adc-monitor/README.md)

## Check yourself

<details>
<summary>1. Does writing <code>0x0D</code> reserve one byte?</summary>

No. `0x0D` is an `int` literal with value 13. The destination type determines the object’s size.

</details>

<details>
<summary>2. Why did 260 become 4 only when stored?</summary>

The addition produces 260 as an `int`. Conversion to `std::uint8_t` gives `260 % 256 = 4`.

</details>

<details>
<summary>3. What information about a target do you need before interpreting <code>sizeof(int) == 2</code> as 16 bits?</summary>

Check `CHAR_BIT` in `<climits>`. Two bytes contain 16 bits if each byte has 8 bits.

</details>

<details>
<summary>4. Does a newline restore decimal output after std::hex?</summary>

No. Insert <code>std::dec</code> into the same stream to switch back.

</details>

<details>
<summary>5. Why does the high nibble contribute sixteen times its value?</summary>

There are four binary places to its right. Each place doubles the weight, giving a factor of 2⁴ = 16.

</details>

<details>
<summary>6. Can widening a float recover the digits lost when it was rounded?</summary>

No. The double holds the already rounded float value. To compute at double precision, start from the original measurement.

</details>

<details>
<summary>7. Why does a 1 mV sensor still have 1 mV resolution when you print 18 decimal places?</summary>

Formatting changes the text. The sensor still reports only whole millivolts.

</details>
