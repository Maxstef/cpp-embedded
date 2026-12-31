# 02.4 · When should a counter wrap?

[Commented example](../../examples/04-counter.cpp) · [Notes](../../notes.md#when-should-a-counter-wrap)

## 1. Trace a packet number

Predict the four lines printed by the example, then run the commands in its opening comment. Which step changes 256 into 0?

<details>
<summary>Compare your prediction with the output</summary>

```text
Before: 255, sum: 256
Stored: 0
Difference: -1
Stored: 255
```

The arithmetic takes place in `int`. Each conversion back to `std::uint8_t` keeps the value modulo 256. Cycling is intentional for this packet number.

</details>

## 2. Protect a receive buffer

Create `main.cpp` here. A simulated buffer holds at most 255 packets. Store the number of occupied slots in a `std::uint8_t`. No array or hardware is needed.

- Receiving a packet adds one occupied slot. Sending a packet frees one.
- Reject a receive when full or a send when empty. Leave the count unchanged on rejection.
- Check capacity before updating. Use `std::numeric_limits` for the upper bound.
- Print the old count, action, accepted or rejected status, and new count. Print bytes numerically.

Run these independent tests. Reset the count to the starting value before each row.

| Start | Action | Expected status | End |
| ---: | --- | --- | ---: |
| 254 | Receive | Accepted | 255 |
| 255 | Receive | Rejected | 255 |
| 1 | Send | Accepted | 0 |
| 0 | Send | Rejected | 0 |

Build from the repository root with C++17 and warnings enabled. Save the program as `build/buffer_count`. Share the command and output for review.

**Safety check:** Explain why testing a signed `int` for overflow after incrementing it past its maximum is too late. Reason about it without running an overflowing expression.
