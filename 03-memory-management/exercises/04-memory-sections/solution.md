# 03.4 — One counter, two initial values

Both builds of [main.cpp](main.cpp) used the [same compiler flags and inspection commands](README.md#your-turn--change-one-initial-value). Only the initializer changed.

| Initial value | Output after increment | Symbol location (nm -m) | Section size (size -m) |
| ---: | --- | --- | --- |
| 0 | `Retry Count: 1, ` | `(__DATA,__common)` | 4 bytes (zerofill) |
| 3 | `Retry Count: 4, ` | `(__DATA,__data)` | 4 bytes |

The linker assigned the same address, `0x100008000`, in both executables. The section names reveal how the initial value is provided. Addresses may vary across builds.

## What changes on a typical MCU?

- **Initial value 0** — Startup code clears the counter in RAM as part of `.bss`. The firmware needs no stored copy of the four zero bytes.
- **Initial value 3** — Startup code copies the initial bytes for `.data` from Flash into RAM.

Both versions need `sizeof(int)` bytes of RAM for the counter (4 on this Mac). The increment changes the working value in RAM. It has no effect on the section chosen at link time.

The section sizes above are totals for these builds. Other objects and alignment can affect them, so a section size is not a general way to measure one variable.
