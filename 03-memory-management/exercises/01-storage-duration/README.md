# 03.1 · Which values survive a function return?

[Notes](../../notes.md#1-scope-storage-duration-and-lifetime) · [Commented example](../../examples/01-storage-duration.cpp)

## Observe one change

Predict the three values of `previous` in the example. Build and run it using the commands at the top of the file. Then remove only `static`, predict again and rebuild. Restore the keyword afterward.

<details>
<summary>Compare your results</summary>

With addresses omitted, the original program prints:

```text
Threshold: 30
Current: 28 | Previous: 0  | Alarm: OFF
Current: 31 | Previous: 28 | Alarm: ON
Current: 29 | Previous: 31 | Alarm: OFF
```

Without `static`, each call initializes a fresh `previous` to zero. Even if the same address appears three times, each automatic object's lifetime ends when its call returns.

</details>

## Build a packet counter

Create `main.cpp` in this folder. Simulate three packets by calling a single function named `onPacket()` three times in one run.

- Declare one global counter, one automatic local counter and one static local counter. Initialize each to zero where it is declared.
- Increment all three once per call. Print each counter's value and address after the increments.
- After the last call, print the global count from `main`. Which of the other two objects still exists at that point? Can `main` refer to it by its local name?

Compile from the repository root with C++17, warnings and debug information. Save the executable as `build/packet_counter`. Share the output and one sentence about any repeated addresses. No separate report is needed before review.
