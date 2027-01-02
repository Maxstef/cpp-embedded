# 04.4 — Const correctness and lifetime

## Predict and inspect

Read [the example](../../examples/04-const-lifetime.cpp). Predict the first
output line. Which statement changes the reading? Which changes the selection?
At which closing brace does the selected reading expire?

Break on `*edit += 2;`. Step over twice with F10 and compare `*view`,
`*fixed` and `alias` after each step. Remove `*view` from Watch before
leaving the inner block. Never dereference a dangling pointer.

Run from the repository root.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/examples/04-const-lifetime.cpp -o build/const-lifetime
./build/const-lifetime
```

For each commented assignment, predict what prevents the write. Uncomment
one at a time, check the diagnostic and restore the comment.

```sh
clang++ -std=c++17 -fsyntax-only 04-pointers-and-references/examples/04-const-lifetime.cpp
```

<details>
<summary>Check the output and lifetime</summary>

```text
Selected: 8, fixed: 23, alias: 23
Temporary: 30
Cleared: true
```

The fixed pointer and reference still read indoor after view moves to outdoor.
At the end of the inner block, temporary dies. Assigning nullptr to view
overwrites the dangling pointer without accessing the expired object.
</details>

## Your turn — sensor thresholds

Create `main.cpp` here. Use two local integers for day and night thresholds
(25 and 18). Keep both alive for the entire test.

1. Implement `void printThreshold(const int& value)` to display a threshold
   and `void adjustThreshold(int& value, int delta)` to apply a signed change.
2. Declare a movable read-only pointer to the day threshold, a fixed writable
   pointer to day and a fixed read-only pointer to day. Choose their types.
3. Print the selected threshold. Apply +3 through the fixed writable pointer.
   Print through the fixed read-only pointer. Redirect the selection to night
   and print both the selected value and the fixed day value.
4. Predict what would happen if the selected pointer instead referred to a
   local night threshold inside a block and you read it after the block ended.
   Explain why a null check would be insufficient. Keep this case on paper.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/exercises/04-const-lifetime/main.cpp -o build/thresholds
./build/thresholds
```
