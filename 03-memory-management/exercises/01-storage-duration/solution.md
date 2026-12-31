# 03.1 · Packet counter

[Exercise](README.md) · [Source](main.cpp) · [Scope and lifetime](../../notes.md#1-scope-storage-duration-and-lifetime)

**All three addresses repeated across calls, but only two counters kept their values.** An address alone cannot tell you whether the same object survived.

## Build and run

Run from the repository root. Start the executable twice to compare calls within one process with separate program runs.

```bash
mkdir -p build
src=03-memory-management/exercises/01-storage-duration/main.cpp
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/packet_counter
./build/packet_counter
./build/packet_counter
```

## Three calls in one run

Each row shows the values after the increments in `onPacket()`. Both runs produced the same sequence.

| Call | `localCounter` | `staticCounter` | `globalCounter` |
| ---: | ---: | ---: | ---: |
| 1 | 1 | 1 | 1 |
| 2 | 1 | 2 | 2 |
| 3 | 1 | 3 | 3 |

- **Automatic local:** each call creates a fresh object, initializes it to zero and increments it once. Its lifetime ends on return.
- **Static local:** the name has block scope. The same object survives across calls, so each increment starts from the previous count.
- **Global:** the name has namespace scope. The object also has static storage duration, and both functions can access it directly.

## Addresses observed on Apple Silicon

| Object | Run 1, all three calls | Run 2, all three calls |
| --- | --- | --- |
| Automatic local | `0x16cee668c` | `0x16f55a65c` |
| Static local | `0x102f20004` | `0x1008ac004` |
| Global | `0x102f20000` | `0x1008ac000` |

The implementation reused storage for successive automatic objects. C++ does not require this reuse. The two objects with static storage duration each kept their own address throughout one run. A new process starts with fresh objects and may use different addresses.

## Final check in main

The third call prints the global count while still inside `onPacket()`. The final exercise step is to print it directly from `main` after that call returns. Expect 3. At that point the static local is still alive, but its name is visible only inside `onPacket()`.
