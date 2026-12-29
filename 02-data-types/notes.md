# 02 · Data types and number representation

[All chapters](../README.md) · [Memory →](../03-memory-management/notes.md)

**How many values can a sensor report?** With N bits there are 2ᴺ distinct patterns. An unsigned 12-bit sample ranges from 0 to 4095. The sample width, the storage type and the wire format are separate choices.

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

## 5. Floating point and units

Binary floating point represents fractions like 0.5 exactly. Values like 0.1 usually need rounding. Common IEEE 754 float and double formats provide roughly 7 and 16 significant decimal digits respectively.

For readings in steps of 1 mV, the integer 3300 can encode 3.300 V exactly. Document the unit and check the range of intermediate calculations.

## Check yourself

1. Does writing `0x0D` reserve one byte?
2. Why did 260 become 4 only when stored?
3. What information about a target do you need before interpreting `sizeof(int) == 2` as 16 bits?
