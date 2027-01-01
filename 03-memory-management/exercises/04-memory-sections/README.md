# 03.4 — Inspect a Mach-O executable

## Predict, run, inspect

Read [the alarm example](../../examples/04-memory-sections.cpp). Predict the
final count and the initial threshold on a second run. Which writable global
needs nonzero initial bytes?

Run from the repository root on macOS.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/examples/04-memory-sections.cpp -o build/sections
./build/sections
./build/sections
nm -m build/sections | grep -E 'threshold|alarmCount|label|checkReading'
size -m build/sections
```

Read the `(segment,section)` beside each symbol in `nm -m`. Use `size -m`
to check the size and zero-fill status of the whole section. Other symbols
and alignment can contribute to that size.

<details>
<summary>Expected output and observed sections</summary>

Both runs print `Alarms: 1`. Each process starts with threshold 25 and count 0.
Only the first reading exceeds the current threshold.

| Symbol | Observed Mach-O location | Typical MCU ELF counterpart |
| --- | --- | --- |
| checkReading | __TEXT,__text | .text |
| label | __TEXT,__const | .rodata |
| threshold | __DATA,__data | .data |
| alarmCount | __DATA,__common (zerofill) | .bss |

The exact sections depend on the compiler and linker. The label occupies seven
bytes including its terminating zero.

</details>

## Your turn — change one initial value

Create `main.cpp` here. Define a writable global `int retryCount = 0;`.
In `main`, increment the counter once and print it. Predict its section.

```sh
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/exercises/04-memory-sections/main.cpp -o build/retries
./build/retries
nm -m build/retries | grep retryCount
size -m build/retries | grep -E 'Section (__data|__common|__bss):'
```

Change only the initializer to 3. Predict the new output and section, then
repeat all four commands. Record both outputs and both symbol locations.
On a typical MCU, which version needs initial counter bytes in Flash?
Does the amount of RAM needed for the counter change?
