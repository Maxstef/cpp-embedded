# 04.4 — Sensor thresholds

## Build and run

Run either block from the repository root.

### Debug build

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 04-pointers-and-references/exercises/04-const-lifetime/main.cpp -o build/thresholds-debug
./build/thresholds-debug
```

### AddressSanitizer and UndefinedBehaviorSanitizer

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/exercises/04-const-lifetime/main.cpp -o build/thresholds
./build/thresholds
```

## Expected output

```text
Selected (day)   | Threshold value: 25
Adjusted day     | Threshold value: 28
Selected (night) | Threshold value: 18
Fixed day        | Threshold value: 28
```

## Follow the selection

| Pointer | Can redirect? | Can write through it? | Final target |
| --- | --- | --- | --- |
| `selected` | Yes | No | Night |
| `day_threshold_fixed_ptr` | No | Yes | Day |
| `readonly_day_threshold_fixed_ptr` | No | No | Day |

Dereferencing the writable pointer supplies the day integer to the reference parameter of `adjustThreshold`. The fixed read-only pointer sees the new value because both pointers refer to the same object.

In VS Code, break on `selected = &night_threshold;`. Watch `*selected` and `*readonly_day_threshold_fixed_ptr`. Press F10 once. Only the selected reading changes.

<details>
<summary>What if the night threshold lived only inside a nested block?</summary>

Leaving the block would end the integer's lifetime. The pointer would dangle even if it appeared non-null. Reading through it would be undefined behavior. In this program both integers live until main returns.

</details>
