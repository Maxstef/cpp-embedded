# 02.3 · What type does arithmetic produce?

[Example](../../examples/03-integer-promotion.cpp) · [Notes](../../notes.md#4-arithmetic-and-conversion)

## 1. Inspect the sum

Predict the output, then use the commands in the example. Change one input so the sum fits in a byte. Does the type check change? Restore the original values.

<details>
<summary>Expected output for 200 and 100</summary>

```text
Sum is int: true
Sum: 300
Stored byte: 44
Original sum: 300
```

The operands' types determine the promotion. Only the conversion to a byte reduces 300 modulo 256.

</details>

## 2. Measure a falling sensor reading

Create `main.cpp` in this folder. A sensor reports two unsigned 8-bit samples. The previous reading was 25 and the current reading is 20.

1. Predict the result of current minus previous. Can the result be negative even though both readings are unsigned?
2. Store the difference in an `auto` variable. Print its value and use `std::is_same_v` with `decltype` to check whether the expression has type `int`.
3. Explicitly convert the difference to `std::uint8_t` in a separate variable and print it numerically.
4. Swap the two readings and repeat. Which variable would you use to tell whether the reading fell?

Build with C++17 and warnings enabled. Save the executable as `build/sensor_delta`. Share the command and both runs for review.

<details>
<summary>Hint about type checks</summary>

If you declare a variable as `const auto delta`, then `decltype(delta)` includes `const`. Inspect the subtraction expression directly to test the arithmetic type.

</details>

## 3. Optional comparison

Compare a signed `int` equal to −1 with a limit of 1 using `<`. Try the limit first as `std::uint8_t`, then as `unsigned int`. Keep the signed value in a variable. Predict both results and read any `-Wsign-compare` diagnostic. Explain which operand changes type in each case.
