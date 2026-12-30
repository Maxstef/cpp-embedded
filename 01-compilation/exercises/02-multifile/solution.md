# 01.2 · Multi-file build and diagnostics

[Exercise](README.md) · [Caller](main.cpp) · [Declaration](math.h) · [Definition](math.cpp)

The compiler checks the call using the declaration in `math.h`. The linker then matches the reference in `math_main.o` to the definition in `math.o`.

## Build and inspect the program

Run the commands from the repository root in the same terminal. The output below comes from Apple Clang on macOS (arm64).

```bash
mkdir -p build
src=01-compilation/exercises/02-multifile

clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -c "$src/main.cpp" -o build/math_main.o
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -c "$src/math.cpp" -o build/math.o

nm -C build/math_main.o | grep -F 'add(int, int)'
nm -C build/math.o | grep -F 'add(int, int)'
```

```text
                 U add(int, int)
0000000000000000 T add(int, int)
```

- **U** — The caller needs a definition of `add(int, int)`. This is normal before linking.
- **T** — The implementation provides that symbol in its code section.

The `-C` flag displays readable C++ names. Filtering by the full signature avoids unrelated matches such as `__to_address`.

### Link and run

```bash
clang++ build/math_main.o build/math.o -o build/math_demo && ./build/math_demo
```

```text
Sum: 5
```

The shell runs the executable only if linking succeeds. Repeat this step after each experiment to verify that the program works again.

## Experiment 1 · Missing declaration

Temporarily comment out `#include "math.h"` in `main.cpp`. Compile only the caller.

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -c "$src/main.cpp" -o build/math_main.o
```

```text
01-compilation/exercises/02-multifile/main.cpp:12:29: error: use of undeclared identifier 'add'
   12 |     std::cout << "Sum: " << add(a, b) << "\n";
      |                             ^~~
1 error generated.
```

**Compilation failed.** The compiler could not find a declaration for `add` at the call site. Compiling `math.cpp` separately cannot make names visible inside `main.cpp`.

**Restore** the include, rerun the compilation command above, then [link and run](#link-and-run).

## Experiment 2 · Missing definition

Leave the source files unchanged and omit `math.o` from the link command.

```bash
clang++ build/math_main.o -o build/math_demo
```

```text
Undefined symbols for architecture arm64:
  "add(int, int)", referenced from:
      _main in math_main.o
ld: symbol(s) not found for architecture arm64
```

**Linking failed.** The caller still contains the unresolved reference shown by `U`. The linker received no object providing the matching definition. Having `math.o` on disk is insufficient.

**Restore** the missing object in the command and [link and run](#link-and-run). Both object files are reusable.

## Experiment 3 · Duplicate symbol

Pass the same implementation object twice. The paths in the diagnostic are abbreviated.

```bash
clang++ build/math_main.o build/math.o build/math.o -o build/math_demo
```

```text
duplicate symbol 'add(int, int)' in:
    .../build/math.o
    .../build/math.o
ld: 1 duplicate symbols
```

**Linking failed.** The linker received two definitions of the same ordinary, non-inline function. The repeated path identifies the duplicate input. Header guards only affect preprocessing within each translation unit.

**Restore** the working command by passing each object once. [Link and run](#link-and-run) to confirm the output is `Sum: 5`.

## What happened to the previous executable?

On this Mac, both failed link attempts left no file at `build/math_demo`, even after a successful build at the same path. Other toolchains may behave differently. Check the link result before running the program.
