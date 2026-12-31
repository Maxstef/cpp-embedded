# 02.2 · One reading, three number bases

[Chapter notes](../../notes.md#1-one-value-three-ways-to-write-it) · [Commented example](../../examples/02-number-bases.cpp)

**Goal** — Read a value from a sensor datasheet in hex, check its bits and print a decimal reading without changing the stored value.

## 1. Predict the example

Read the example before running it. Predict the last two lines. Then run the commands in the opening comment from the repository root.

<details>
<summary>Compare your prediction with the output</summary>

```text
Decimal: 42
Binary:  00101010
Hex:     0x2a
Next integer: 10
After reset:  16
```

The high four bits are 0010 (2), the low four are 1010 (10, or A). In decimal, 2 × 16 + 10 = 42. Lowercase a and uppercase A represent the same digit.

The literal 16 is decimal in both statements. With hex formatting still active, the stream writes 10 because 16 = 1 × 16 + 0. Inserting `std::dec` restores decimal formatting.

</details>

**Experiment:** change only `0x2A` to `0x2B` in the assertion. Predict whether the program will build. Recompile, read the first diagnostic and restore the original literal. Run the executable only after a successful build.

## 2. Decode a sensor byte

Fill in the blanks by hand before writing your program. Group the bits into fours.

| Decimal | Binary (8 digits) | Hex |
| ---: | --- | --- |
| ? | ? | `0xB6` |
| ? | `0100 0001` | ? |
| 15 | ? | ? |

Create `main.cpp` in this folder. Start with the first row.

1. Write your three predictions as C++ integer literals. Check that they are equal using `static_assert`.
2. Store the reading in one `std::uint8_t`. Print it in all three bases from that single object. Show eight binary digits and a hex prefix. One hex digit is fine for small values.
3. Print the decimal value again to verify that hex formatting has been reset.
4. Repeat for the other rows. For the second row, also print the byte directly without unary plus. Explain the extra character you see on this Mac.

Compile with C++17 and warnings enabled. Save the executable as `build/sensor_bases`. For review, share your predictions, build command and output.

<details>
<summary>Hint if your decimal output looks like a character</summary>

On this target, `std::uint8_t` aliases `unsigned char`. Apply unary plus to the byte before inserting it into the stream. See [the previous exercise](../01-integer-ranges/solution.md#why-does-the-expression-start-with-a-plus-sign).

</details>
