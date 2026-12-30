# 01.4 · Namespaces and name lookup

**Goal** — Use the same function name for two peripherals and select each function explicitly.

## 1. Predict what the compiler sees

Read [channels.cpp](../../examples/04-namespaces/channels.cpp) up to the end of main. Predict the output, then run the commands at the top of the file.

- Why can the function inside `radio` use `channel` without a prefix?
- In `main`, what happens if you replace `sensor::channel` with `channel`? Predict the diagnostic, test it and restore the example.
- What changes if you use `radio::channel` instead?

## 2. Start two peripherals

Create `main.cpp` in this folder. Define two namespaces, `timer` and `uart`. Give each a function named `start` with no parameters and a `void` return type. Each function should print its own line.

Call both functions from the global `main` using qualified names. Build from the repository root with C++17 and warnings enabled. Save the executable as `build/peripherals`.

Expected output:

```text
Timer started
UART started
```

## 3. Compare two diagnostics

Temporarily remove the namespace prefix from one call. Predict the result, then compile. Keep that call unqualified and add these two lines inside `main` before the call:

```cpp
using namespace timer;
using namespace uart;
```

Predict again and recompile. How many matching functions can the compiler find in each experiment? Restore both qualified calls and remove the directives. Verify the output again.

For review, share your build command and the first error from each experiment. Leave the working source in this folder.
