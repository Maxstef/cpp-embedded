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

The operands are promoted to `int` for this addition. The sum is **260**. Conversion to an unsigned 8-bit type reduces it modulo 256, giving **4**. Signed `int` overflow is undefined behavior. Never rely on it wrapping.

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

## 5. Floating point and units

Binary floating point represents fractions like 0.5 exactly. Values like 0.1 usually need rounding. Common IEEE 754 float and double formats provide roughly 7 and 16 significant decimal digits respectively.

For readings in steps of 1 mV, the integer 3300 can encode 3.300 V exactly. Document the unit and check the range of intermediate calculations.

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
