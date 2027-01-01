# 03.5 — Sensor Data Logger

Build a console simulation of a 12-bit ADC logger. The device has room for
five readings. When the buffer fills, keep the earliest readings and count
any new ones as dropped. Use a single file, `main.cpp`, in this directory.

## Predict before coding

Walk through these incoming samples in order.

```text
512, 1024, 2048, 4095, 0, 3000
```

Which value gets dropped? Is zero a valid sample? How many bytes are reserved
for samples after the first two readings?

Keep two quantities separate. **Capacity** counts available slots.
**Count** tracks how many slots contain valid readings. Only indices from
zero through `count - 1` may be included in the statistics.

## Build one logger

1. Define a global `constexpr` capacity of 5 and a writable global dropped
   counter initialized to zero. In `main`, allocate one dynamic array of
   `std::uint16_t` with `new[]`. Keep the stored count local to `main`.
2. Feed the samples in order. Before each write, check that a slot is
   available. A rejected sample increments only the dropped counter.
3. Call `printReport` from `main`. Pass the buffer and stored count.
   If you need a starting point, the signature can be
   `void printReport(const std::uint16_t* samples, std::size_t count)`.
   The function can read the samples through this pointer. It does not own them.
4. Print the stored and dropped counts, minimum, maximum and mean.
   Preserve the fractional part of the mean. For an empty buffer, print
   `No readings` and skip all three statistics.
5. Print the bytes reserved for all slots and the bytes used by valid samples.
   Exclude the pointer and allocator overhead. After reporting, release the
   array exactly once in `main`, including on the empty run.

Use the dynamic array to practice lifetime management. A fixed-capacity
logger on a real MCU can often use a fixed array instead.

## Run from the repository root

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address -fno-omit-frame-pointer 03-memory-management/exercises/05-sensor-data-logger/main.cpp -o build/sensor-logger
./build/sensor-logger
```

Test three separate runs by changing how many incoming samples you process
and rebuilding. Keep capacity at five. For the empty run process zero samples
from the same input array. Restore the six-sample run at the end.

<details>
<summary>Check the results on a target with 8-bit bytes</summary>

| Inputs processed | Stored | Dropped | Min | Max | Mean | Used / reserved |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| All six | 5 | 1 | 0 | 4095 | 1535.8 | 10 / 10 B |
| First two | 2 | 0 | 512 | 1024 | 768 | 4 / 10 B |
| None | 0 | 0 | — | — | — | 0 / 10 B |

The sixth reading is dropped. The fifth reading is a valid zero.
The partial run catches a report that includes unused slots.

</details>

## Inspect once in VS Code

Break inside `printReport` and select both application frames in **Call Stack**.
Compare the pointer values in the two frames, then compare the addresses of
the pointer variables themselves. Step out to `main` before releasing the array.

For review, record the three runs and answer two questions.

- Why is the buffer still alive after `printReport` returns?
- Where would the zero-initialized dropped counter typically go in an MCU ELF image?
