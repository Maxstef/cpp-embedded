# 01.3 · Conditional compilation

**Goal** — Inspect the C++ that reaches the compiler, then use a build flag to select a board configuration.

## 1. Predict and inspect

Open [sensor_trace.cpp](../../examples/03-preprocessor/sensor_trace.cpp) and [config.h](../../examples/03-preprocessor/config.h). Before running the commands at the top of the source file, predict which lines each executable prints.

Use the same terminal and the same `src` variable to see what survives preprocessing. The filter hides the standard library and keeps the body of `main`.

```bash
clang++ -std=c++17 -E -P "$src" | sed -n '/^int main()/,$p'
clang++ -std=c++17 -E -P -DSENSOR_TRACE=1 "$src" | sed -n '/^int main()/,$p'
```

1. Which statement disappears? Does either version of `main` still contain a condition?
2. Predict what would happen in the default build if you replaced `#if SENSOR_TRACE` with `#ifdef SENSOR_TRACE`. Try it, then restore the original line.
3. Why can the example include `config.h` twice? Identify the guard macro and the configuration macro.

<details>
<summary>Compare the original program output with your predictions</summary>

Default build:

```text
Sample: 42
```

With `-DSENSOR_TRACE=1`:

```text
Trace: channel 2
Sample: 42
```

</details>

## 2. Build two board variants

Create your own `board.h` and `main.cpp` in this exercise folder. Use a traditional include guard in the header. Choose a numeric build flag named `BOARD_REV` and provide a default when the caller omits it.

| Build option | Required output |
| --- | --- |
| No flag | `LED pin: 13` |
| `-DBOARD_REV=1` | `LED pin: 13` |
| `-DBOARD_REV=2` | `LED pin: 5` |

Use conditional compilation to select a typed pin constant. Keep one output statement in `main.cpp`. Simulate the board by printing the pin number. No hardware is required.

Build from the repository root, keeping executables in `build/`. Change only the build command between runs. For review, share your predictions, commands and observed output. Leave your source files here.
