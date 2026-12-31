# 02.3 · Integer promotion and sensor readings

[Exercise](README.md) · [Sensor program](main.cpp) · [Addition example](../../examples/03-integer-promotion.cpp) · [Notes](../../notes.md#4-arithmetic-and-conversion)

**Keep the signed difference when the direction matters.** A drop of 5 and a rise of 251 both produce the same byte, 251. The original difference distinguishes them.

## Build and reproduce the current result

Run from the repository root with Apple Clang and C++17.

```bash
mkdir -p build
src=02-data-types/exercises/03-integer-promotion
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/main.cpp" -o build/sensor_delta
./build/sensor_delta
```

The corrected program uses `previous = 25`, `current = 20` and `current - previous`. It compiled without warnings and printed:

```text
Delta: -5
Stored byte: 251
```

## Check the direction first

The exercise defines change as **current minus previous**. With the original reversed operand order, a rising reading gives a negative result. The first two rows show why testing both directions matters.

| Previous → current | Observed with reversed subtraction | Expected delta | Expected stored byte |
| --- | ---: | ---: | ---: |
| 25 → 20 | +5 | −5 | 251 |
| 20 → 25 | −5 | +5 | 5 |
| 20 → 20 | 0 | 0 | 0 |
| 0 → 251 | −251 | +251 | 251 |

Both orders were tested in temporary builds. An unchanged reading alone cannot reveal a sign error. Neither can a type check, because both expressions produce an `int`.

## Trace a falling reading

```text
current (uint8_t)      previous (uint8_t)
        20                     25
         ↓ promotion            ↓ promotion
        int                    int
         └────── 20 − 25 ───────┘
                    ↓
             delta = −5 (int)
                    ↓ explicit conversion to uint8_t
             stored = 251
```

1. **Promote.** Both operands become `int` before subtraction. Every value from 0 to 255 fits in `int`.
2. **Subtract.** The result is −5. The declaration with `auto` preserves the expression's type, `int`.
3. **Convert.** Conversion to `std::uint8_t` selects the value in 0…255 congruent to −5 modulo 256. Adding 256 gives 251. The subtraction itself did not overflow.
4. **Print.** Unary `+` promotes `stored` to `int` for numeric output on this Mac. It prints 251 and cannot recover the lost sign. Unary `+` on `delta` is redundant because it is already an `int`.

## What does the assertion prove?

```cpp
static_assert(std::is_same_v<decltype(current - previous), int>);
```

`decltype` inspects the expression without evaluating it. The assertion checks the type at compile time. To check the meaning of the result, also verify that a known drop gives a negative delta.

## Cross-check with addition

The [addition example](../../examples/03-integer-promotion.cpp) uses the same operand types. Changing the values leaves the type unchanged.

| Inputs | Type of sum | Original sum | Stored byte |
| --- | --- | ---: | ---: |
| 200 + 100 | `int` | 300 | 44 |
| 100 + 100 | `int` | 200 | 200 |

<details>
<summary>Can you tell whether the temperature fell by checking the stored byte?</summary>

No. Compare the signed delta with zero before converting it. In the table above, both −5 and +251 become 251.

</details>
