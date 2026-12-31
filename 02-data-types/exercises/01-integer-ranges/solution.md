# 02.1 · Integer sizes and ranges

[Exercise](README.md) · [First implementation](main.cpp) · [Template implementation](template_main.cpp) · [Chapter notes](../../notes.md)

**One byte, two interpretations.** On this Mac, `std::int8_t` and `std::uint8_t` both occupy 8 bits. One represents −128 through 127, the other 0 through 255. Both have 256 possible values. The type determines how to interpret them.

## Build both versions

Each file defines its own `main()`. Run these commands from the repository root to build two separate programs.

```bash
mkdir -p build
src=02-data-types/exercises/01-integer-ranges

clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/main.cpp" -o build/integer_ranges
./build/integer_ranges

clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/template_main.cpp" -o build/integer_ranges_all
./build/integer_ranges_all
```

The first version repeats the output logic for seven types. The template version handles all seven plus thirteen more with one function body.

## Why does the expression start with a plus sign?

```cpp
std::cout << +std::numeric_limits<T>::max();
```

Read the expression from the inside out. For `T = std::uint8_t` on this Mac:

| Expression | Meaning | Result |
| --- | --- | --- |
| `std::numeric_limits<T>` | A class template specialized for T | A type |
| `std::numeric_limits<T>::max()` | Call its static member function | The value 255 of type `std::uint8_t` |
| `+std::numeric_limits<T>::max()` | Apply unary plus to the returned value | The value 255 of type `int` |
| `std::cout << ...` | Select the stream overload for the resulting type | The digits `255` |

The expression is equivalent to `+(std::numeric_limits<T>::max())`. **Unary** means the operator has one operand. It adds nothing. The useful effect here is **integer promotion** before the stream selects how to print the value.

### Try it with a printable byte

In the [storage example](../../examples/01-storage.cpp), compare these expressions inside `main`:

```cpp
const std::uint8_t byte = 65;
std::cout << byte << '\n';
std::cout << +byte << '\n';
std::cout << sizeof(byte) << ' ' << sizeof(+byte) << '\n';
```

Observed on this Mac:

```text
A
65
1 4
```

Here `std::uint8_t` is an alias of `unsigned char`, so the first line uses character output. The second line prints an `int`. The third line measures the original object and the promoted expression. The original byte still holds 65 and occupies one byte.

### Why not cast everything to one type?

| Approach | What happens |
| --- | --- |
| `static_cast<int>(byte)` | Works for an 8-bit reading. Larger integers may exceed the range of `int`. |
| `static_cast<long long>(value)` | The largest `uint64_t` exceeds the signed range on this Mac. The earlier version printed −1. This conversion is implementation-defined in C++17. |
| `+value` | Promotes narrow integers. Preserves the types of `long`, `uint64_t` and floating-point operands in this build. |

For ordinary narrow integers, promotion selects `int` when it covers the full range, otherwise `unsigned int`. For example, `+std::uint16_t{42}` produces an `int` on this Mac. On a target with a 16-bit `int`, the result can be `unsigned int` even though **42** fits in both types.

Converting an out-of-range floating-point value such as `std::numeric_limits<double>::max()` to `long long` has **undefined behavior**. Keep that limit in its floating-point type.

## How the template removes duplication

```cpp
template <typename T>
void printTypeInfo(std::string_view typeName) {
    std::cout << typeName << ": " << sizeof(T) << " bytes, "
              << sizeof(T) * CHAR_BIT << " bits\n"
              << "Range " << typeName << ": "
              << +std::numeric_limits<T>::lowest()
              << " to "
              << +std::numeric_limits<T>::max()
              << '\n' << '\n';
}
```

In `printTypeInfo<int>("int")`, the template argument `int` selects the type to measure at compile time. The function argument `"int"` supplies only the display label. A wrong label can therefore make a correct measurement misleading. `std::string_view` borrows the label's characters. The string literals used here live for the entire program.

- `sizeof(T)` counts C++ bytes. Multiply by `CHAR_BIT` from `<climits>` to count bits in the object representation, including any padding.
- `lowest()` gives the lowest finite value. For integers it equals `min()`. For floating-point types, `min()` is the smallest **positive normal** value.
- `max()` gives the largest finite value. For `float` here, `lowest()` is about −3.40 × 10³⁸ while `min()` is about 1.18 × 10⁻³⁸.

### Why do 20 calls produce 15 specializations?

```bash
nm -C build/integer_ranges_all | grep -F 'printTypeInfo<' | wc -l
```

This debug build contains **15 matching symbols**. Five pairs of names in the program denote the same underlying type on this platform:

| Fixed-width alias | Same type in this build |
| --- | --- |
| `std::uint8_t` | `unsigned char` |
| `std::int16_t` | `short` |
| `std::uint16_t` | `unsigned short` |
| `std::int32_t` | `int` |
| `std::uint32_t` | `unsigned int` |

An alias reuses the same specialization. Equal size alone is insufficient. For example, `char` and `unsigned char` are distinct types. Optimizations can also change which symbols appear in a binary.

## Measurements on Apple Silicon

Apple Clang 21, arm64 macOS, C++17. `CHAR_BIT` was 8. Floating-point limits are rounded by the default stream formatting.

| Type | Bytes | Bits | Lowest | Maximum |
| --- | ---: | ---: | ---: | ---: |
| `int8_t` | 1 | 8 | -128 | 127 |
| `uint8_t` | 1 | 8 | 0 | 255 |
| `int16_t` | 2 | 16 | -32768 | 32767 |
| `uint16_t` | 2 | 16 | 0 | 65535 |
| `int32_t` | 4 | 32 | -2147483648 | 2147483647 |
| `uint32_t` | 4 | 32 | 0 | 4294967295 |
| `int64_t` | 8 | 64 | -9223372036854775808 | 9223372036854775807 |
| `uint64_t` | 8 | 64 | 0 | 18446744073709551615 |
| `char` | 1 | 8 | -128 | 127 |
| `short` | 2 | 16 | -32768 | 32767 |
| `long` | 8 | 64 | -9223372036854775808 | 9223372036854775807 |
| `int` | 4 | 32 | -2147483648 | 2147483647 |
| `unsigned int` | 4 | 32 | 0 | 4294967295 |
| `unsigned long` | 8 | 64 | 0 | 18446744073709551615 |
| `unsigned short` | 2 | 16 | 0 | 65535 |
| `unsigned char` | 1 | 8 | 0 | 255 |
| `bool` | 1 | 8 | 0 | 1 |
| `float` | 4 | 32 | -3.40282e+38 | 3.40282e+38 |
| `double` | 8 | 64 | -1.79769e+308 | 1.79769e+308 |
| `long double` | 8 | 64 | -1.79769e+308 | 1.79769e+308 |

Plain `char` is signed here. `bool` occupies one byte and has two possible values. `double` and `long double` are distinct types with the same measured size and displayed limits here. Repeat the measurements for the target MCU before relying on the widths of `int` or `long`.

## Check yourself

<details>
<summary>Does unary plus make the original byte larger?</summary>

No. It produces a promoted value for this expression. The object's type and size stay the same.

</details>

<details>
<summary>Why would static_cast&lt;+std::numeric_limits&lt;T&gt;::max()&gt; fail?</summary>

The angle brackets of `static_cast` require a destination type. The expression inside them produces a value. Use unary plus directly on the returned number.

</details>
