# 03.5 — Sensor Data Logger

[Implementation](main.cpp) · [Build and run](README.md#run-from-the-repository-root)

## Verified results

The six-input program and three temporary input variants compiled without warnings.
All four exited with code 0 and produced no AddressSanitizer diagnostics.

| Inputs | Stored / dropped | Used / reserved | Min / max / mean |
| --- | --- | --- | --- |
| All six | 5 / 1 | 10 / 10 B | 0 / 4095 / 1535.8 |
| First two | 2 / 0 | 4 / 10 B | 512 / 1024 / 768 |
| One zero | 1 / 0 | 2 / 10 B | 0 / 0 / 0 |
| None | 0 / 0 | 0 / 10 B | No readings to report. |

## Why the edge cases work

- **Full buffer.** `addReading` checks capacity before writing. The sixth call increments only `rejectedCount`. A dropped sample is expected, so `main` still returns 0.
- **Partial buffer.** The reference parameter updates the count in `main`. Only the first `count` slots contribute to the statistics. With two samples, three unused slots remain.
- **Zero versus empty.** A stored zero participates in the minimum and average. When the count is zero, the report returns before reading the first slot or dividing by the count. It still prints memory usage.

## Memory and lifetime

`main` owns the allocation. Each report function receives its own copy of the pointer and can only read samples through it. Returning destroys the local pointer copy. The array stays alive until `main` calls `delete[]`, including after an empty report.

On this Mac, each sample occupies two bytes. The five slots reserve ten bytes regardless of count. The report excludes the pointer and allocator overhead.

On a typical MCU, the zero-initialized global `rejectedCount` goes in `.bss`. As a 16-bit unsigned counter, it wraps to zero on the 65,536th rejection if it starts at zero.
