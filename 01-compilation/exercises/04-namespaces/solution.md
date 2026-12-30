# 01.4 · Two peripherals, one function name

[Exercise](README.md) · [Source](main.cpp) · [Name mangling](../../notes.md#name-mangling)

## Build and run

Run these commands from the repository root in the same terminal.

```bash
mkdir -p build
src=01-compilation/exercises/04-namespaces/main.cpp
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/peripherals
./build/peripherals
```

```text
Timer started
UART started
```

The prefixes in `timer::start()` and `uart::start()` tell the compiler exactly where to look. Each call selects one function.

## Experiment 1 · No visible declaration

Replace `timer::start();` with `start();` in `main`. Leave both using directives commented out. Check the source without generating a new executable.

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -fsyntax-only "$src"
```

```text
error: use of undeclared identifier 'start'
```

Neither declaration is visible to unqualified lookup in `main`. Both functions exist, but the compiler has no candidate for this call.

## Experiment 2 · Two equally good candidates

Keep the unqualified call and enable both directives above it.

```cpp
using namespace timer;
using namespace uart;
```

Repeat the syntax check. Clang reports the following diagnostic, abbreviated here.

```text
error: call to 'start' is ambiguous
note: candidate function
    void start() {
note: candidate function
    void start() {
```

Both functions accept zero arguments. The compiler cannot prefer either one. Both experiments fail before linking.

Restore the qualified calls, disable the directives and [build again](#build-and-run).

## Inspect the symbols

```bash
nm -C build/peripherals | grep -F 'start()'
nm build/peripherals | grep start
```

Observed on Apple Silicon with Apple Clang. Addresses may change between builds.

```text
0000000100000554 T uart::start()
00000001000004e8 T timer::start()

0000000100000554 T __ZN4uart5startEv
00000001000004e8 T __ZN5timer5startEv
```

Match the rows by address within this executable. Each pair describes the same symbol. The `-C` flag displays the readable C++ name. The raw names encode different namespaces, so the linker can distinguish the symbols before assigning final addresses.
