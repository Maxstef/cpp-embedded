# 02.5 · How precise is a voltage reading?

[Example](../../examples/05-precision.cpp) · [Notes](../../notes.md#5-floating-point-and-units)

## 1. Predict and inspect

Read the three initializers in the example. Which two values will still look identical at 18 decimal places? Run the commands at the top of the file.

<details>
<summary>Observed output on Apple Silicon</summary>

```text
Default: 0.1 | 0.1
float:           0.100000001490116119
double:          0.100000000000000006
float to double: 0.100000001490116119
```

The last line preserves the rounded float value. The middle line starts from a double literal and rounds directly to double precision.

</details>

Replace both literals with `0.5f` and `0.5`, predict the difference and rerun. Restore the original literals afterward.

## 2. Detect a low supply voltage

Create `main.cpp` here. A sensor reports whole millivolts. Flag the supply as LOW when the reading is strictly below 3300 mV.

1. Store the reading and threshold as `std::uint16_t`. Make the decision in millivolts.
2. Convert the same reading to volts twice, once using `float` arithmetic and once using `double` arithmetic. Start both calculations from the original integer.
3. Print the input, status and both voltage values. Compare 3 and 18 decimal places.

| Input | Display at 3 decimal places | Status |
| ---: | ---: | --- |
| 3299 mV | 3.299 V | LOW |
| 3300 mV | 3.300 V | OK |
| 3301 mV | 3.301 V | OK |

Build with C++17 and warnings enabled. Save the executable as `build/voltage`. For review, share your command and output. Does printing 18 decimal places improve the sensor's resolution?

<details>
<summary>Hint if all readings show 3.000 V</summary>

Check the types of both operands at the moment of division. Assigning an integer quotient to a double cannot recover the discarded fraction. Compare the literal types of `1000`, `1000.0f` and `1000.0`.

</details>
