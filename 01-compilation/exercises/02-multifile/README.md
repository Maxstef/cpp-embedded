# 01.2 · Your first multi-file program

**Goal** — Trace how the compiler checks a call and how the linker finds the implementation in a separate object file.

Review the [sensor example](../../notes.md#why-can-compilation-succeed-and-linking-fail) first. Run commands in the terminal from the repository root. The current F5 task builds only the active file.

## Build the program

Create these three files in this folder.

| File | Responsibility |
| --- | --- |
| `math.h` | Declare `add` with two `int` parameters and an `int` return type. Use an include guard or `#pragma once`. |
| `math.cpp` | Include your header and define the function. |
| `main.cpp` | Include the header, call `add(2, 3)` and print the result. |

Compile each `.cpp` separately into its own `.o` under `build/`. Choose names distinct from the sensor example. Link both objects into `build/math_demo` and run it. Expected output: `5`.

## Diagnose three failures

Before each experiment, predict which build stage will fail and why. Change one thing at a time. After each attempt, restore the working build and verify its output.

1. Temporarily comment out the inclusion of `"math.h"` in `main.cpp` and recompile that file.
2. Omit the object file containing the definition of `add` from the link command.
3. Pass the object file containing the definition of `add` to the linker twice.

For review, share your commands, predictions and the first meaningful diagnostic from each attempt. Leave your source files in this folder.
