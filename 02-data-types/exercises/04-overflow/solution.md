# 02.4 · Protecting a buffer counter

[Exercise](README.md) · [Source](main.cpp) · [Packet counter example](../../examples/04-counter.cpp) · [Notes](../../notes.md#when-should-a-counter-wrap)

**A rejected operation must leave the count unchanged.** A packet sequence number can cycle from 255 to 0. For a buffer, the same transition would make a full buffer appear empty.

## Build and run

Run from the repository root.

```bash
mkdir -p build
src=02-data-types/exercises/04-overflow
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src/main.cpp" -o build/buffer_count
./build/buffer_count
```

## Observed output

```text
Initial count: 254
Receive | Before: 254 | Accepted | After: 255
Receive | Before: 255 | Rejected | After: 255

Initial count: 1
Send | Before: 1 | Accepted | After: 0
Send | Before: 0 | Rejected | After: 0
```

## How the guard clauses work

The shared `buffer::count` stores the number of occupied slots. Each function checks its boundary **before** changing the count. An early return skips the update on rejection.

| Operation | Starting count | Return value | Final count |
| --- | ---: | --- | ---: |
| Receive | 254 | `true` | 255 |
| Receive | 255 | `false` | 255 |
| Send | 1 | `true` | 0 |
| Send | 0 | `false` | 0 |

The return value tells the caller whether the operation succeeded. The final count alone cannot distinguish the two receive outcomes because both end at 255. The same applies to both send outcomes at 0.

The simulated capacity matches `std::numeric_limits<std::uint8_t>::max()`. A real buffer with fewer slots would need its actual capacity as the upper bound. Unary `+` promotes the byte to `int` for numeric output.

## Verification

The program demonstrates two sequences. Each accepted operation sets up the next rejection. A separate temporary test checked both functions independently, resetting the count before every call.

- **Receive:** all 256 starting counts passed. Only 255 was rejected.
- **Send:** all 256 starting counts passed. Only 0 was rejected.

All 512 cases checked both the returned Boolean and the resulting count.

## Why check before updating?

Without the guards, incrementing a `std::uint8_t` at 255 stores 0, and decrementing it at 0 stores 255. The arithmetic takes place in `int`, then conversion back to the byte reduces the result modulo 256. Both outcomes are defined in C++ and incorrect for this buffer.

For a signed `int` already at its maximum, incrementing it causes **undefined behavior**. A check afterward is too late because the invalid arithmetic has already occurred. Check the bound first.
