# 01 · Structure and compilation

[All chapters](../README.md) · [Data types →](../02-data-types/notes.md)

**Why does an edited program still print the old message?** Saving changes the source file. Running `./build/hello` loads the executable created by the last successful build. VS Code can combine building and running through `preLaunchTask`.

## 1. From source to executable

Start with [hello.cpp](examples/hello.cpp) to compare printed output with exit status. Then open [build_stages.cpp](examples/build_stages.cpp) to inspect each intermediate file. Both examples include commands in their comments. Run them from the repository root.

```text
main.cpp + included headers                 sensor.cpp + included headers
            ↓ preprocessing                           ↓ preprocessing
     translation unit A                        translation unit B
            ↓ compilation + assembly                  ↓ compilation + assembly
          main.o                                    sensor.o
              └──────────── linker + libraries ─────────┘
                                     ↓
                                 executable
```

A **translation unit** is the source the compiler sees after preprocessing one source file. Each unit is checked independently. The linker resolves references between the resulting object files and libraries.

| Stage | Work | Clang option to stop here |
| --- | --- | --- |
| Preprocessor | Expands includes and macros, selects conditional code | `-E` |
| Compiler | Checks types and generates target code | `-S` for assembly |
| Assembler | Encodes instructions in a relocatable object file | `-c` |
| Linker | Combines objects and resolves external symbols | Default final step |

Clang can perform intermediate stages in memory. Use [the build command](../README.md#working-with-the-examples) to run the complete pipeline.

### Why does clang++ appear at every stage?

`clang++` is a **compiler driver**. It chooses the tools to run from the input files and flags. Read the input suffix first, then look for a stopping flag.

| Inputs and flags | Work requested |
| --- | --- |
| `main.cpp sensor.cpp` | Compile each source independently, assemble and link |
| `-c main.cpp` | Preprocess, compile and assemble one source into an object |
| `-c stages.s` | Assemble existing assembly text into an object |
| `sensor_main.o sensor.o` | Link two objects that already contain machine code |

In this build, `.s` is human-readable assembly and `.o` is a binary object with machine code, symbols and relocation records. Use `file` to identify the format and `nm -C` to list symbols with readable C++ names.

## 2. Declaration vs definition

```cpp
bool isReady(int status);                // declaration
bool isReady(int status) {               // definition
    return status == 1;
}
```

The declaration gives callers the function name, parameter type and return type. The definition supplies the body. A definition is also a declaration.

| Symptom | Where to look |
| --- | --- |
| Compiler reports `use of undeclared identifier` | Is the declaration visible before the call? Check includes, spelling and namespace. |
| Linker reports `Undefined symbols` | Did you link the matching definition? Check parameter types and source files. |
| Linker reports `duplicate symbol` | Did you define an ordinary external function twice or link two programs with `main`? |

### Why can compilation succeed and linking fail?

Follow one call across three files. Read [sensor.h](examples/02-multifile/sensor.h) for the declaration, [main.cpp](examples/02-multifile/main.cpp) for the call and [sensor.cpp](examples/02-multifile/sensor.cpp) for the definition.

The header tells the compiler that `isReady` accepts an `int` and returns a `bool`. That is enough to check the call inside `if`. Which step needs the function body?

### What does each translation unit see?

After preprocessing, the relevant lines look like this. The standard library and output code are omitted for clarity.

```cpp
// main.cpp after preprocessing (excerpt)
bool isReady(int status);       // from sensor.h
int main() {
    const int status = 1;
    if (isReady(status)) { /* ... */ }
}
```

```cpp
// sensor.cpp after preprocessing
bool isReady(int status);       // from the same header
bool isReady(int status) {
    return status == 1;
}
```

A JavaScript `import` names a module to load. Here `#include "sensor.h"` inserts the header contents into each translation unit. The compiler processing `main.cpp` has no need to locate `sensor.cpp`. The declaration tells it how to pass the argument and interpret the result according to the platform’s calling convention.

### Follow the symbol through the build

Run each block separately from the repository root in the same terminal. The current VS Code F5 task builds only the active file.

**1. Compile the caller.** Predict whether this succeeds before running it.

```sh
mkdir -p build
src=01-compilation/examples/02-multifile
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -c "$src/main.cpp" -o build/sensor_main.o
nm -C build/sensor_main.o | grep isReady
```

The object file exists. `U isReady(int)` means this object refers to a symbol that another object must supply.

**2. Link the caller alone.** This command intentionally fails.

```sh
clang++ build/sensor_main.o -o build/sensor_demo
```

Look for `Undefined symbols` and `isReady(int)` on macOS. The linker received the caller but no definition of that function.

**3. Compile the implementation and link both objects.**

```sh
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -c "$src/sensor.cpp" -o build/sensor.o
nm -C build/sensor.o | grep isReady
clang++ build/sensor_main.o build/sensor.o -o build/sensor_demo
./build/sensor_demo
```

Now `T isReady(int)` marks the definition in the code section. The executable prints `Ready`. The original caller object works unchanged.

```text
sensor_main.o                         sensor.o
U isReady(int) ─── needs ──────────► T isReady(int)
T main                                 implementation
```

**Declaration vs reference.** A declaration alone tells the compiler a name and type. If you include the header but never use the function, the object normally has no `U` entry for it. Here the call creates the reference. In this `nm` output, uppercase `T` marks a global code symbol and lowercase `t` marks a local one.

**Symbol resolution** matches the reference to its definition. **Relocation** adjusts the machine code or data for the final layout. Think of the call as a branch whose destination can be filled in later. The linker can use the existing `sensor.o` even if `sensor.cpp` is no longer available.

### Which files need rebuilding?

Assume both objects and the executable are up to date before each separate edit. Both sources include `sensor.h`.

| Edit | Recompile main.cpp | Recompile sensor.cpp | Relink |
| --- | --- | --- | --- |
| Change the printed message in `main.cpp` | Yes | No | Yes |
| Change only the test inside `isReady` in `sensor.cpp` | No | Yes | Yes |
| Change the shared declaration in `sensor.h` | Yes | Yes | Yes |

This is **incremental building**. Reuse objects whose inputs are unchanged. If you rebuild an object but skip linking, running the existing executable still runs the previous code.

[Practice 01.2 — Build your own multi-file program](exercises/02-multifile/README.md)

## 3. Headers and directives

A header shares declarations between translation units. Include it in both the caller and implementation so the compiler can check their agreement.

**Why include the header in the implementation?** A function definition also declares the function, so this small implementation could compile on its own. Including the header lets the compiler compare both declarations in one translation unit.

```cpp
bool isReady(int status);  // from sensor.h
int isReady(int status) {  // intentional error: conflicting return type
    return status == 1;
}
```

C++ cannot distinguish overloads by return type alone. Without the shared header, the conflicting declarations may compile separately and the linker may miss the mismatch.

### Preprocessor directives

- `#include "sensor.h"` inserts a project header. `#include <iostream>` uses the configured system include search.
- `#define LIMIT 100` defines a macro. The preprocessor substitutes tokens before type checking. For a typed constant, prefer `constexpr int limit = 100;`.

### Include guards and pragma once

Both techniques prevent a header from being processed twice in one translation unit.

| Example | How it works | Portability |
| --- | --- | --- |
| [sensor.h](exercises/05-temperature-alarm/sensor.h) | `#ifndef SENSOR_H` checks a macro. The first inclusion defines it with `#define`, so later inclusions skip the block through `#endif`. | Standard C++17 directives |
| [led.h](exercises/05-temperature-alarm/led.h) | `#pragma once` tells the preprocessor to remember the file itself. | Widely supported extension. Check the target compiler. |

If two unrelated headers use `SENSOR_H`, the first can silently hide the second. A project-specific name such as `TEMPERATURE_ALARM_SENSOR_H` reduces that risk. Mixing the two techniques across files works on Clang.

A guard still lets two different translation units include the same header. Keep ordinary non-inline function bodies in a single implementation file.

For example, suppose `utils.h` contains `#pragma once` followed by `int getValue() { return 42; }`.

```text
main.cpp   → includes utils.h once → main.o   defines getValue()
sensor.cpp → includes utils.h once → sensor.o defines getValue()
                                     ↓
                             duplicate symbol
```

The guard worked independently in each translation unit. The problem appears when the linker combines the two definitions.

### Conditional compilation

In [sensor_trace.cpp](examples/03-preprocessor/sensor_trace.cpp), one source file produces two programs. The preprocessor selects statements before the compiler checks their types. A regular C++ `if` requires both branches to be valid C++ even when an optimizer can remove one.

| Directive | Question |
| --- | --- |
| `#ifdef FLAG` | Has FLAG been defined? |
| `#ifndef FLAG` | Is the definition missing? |
| `#if FLAG` | Does the expanded integer expression evaluate to a nonzero value? |
| `#elif FLAG == 2` | If no earlier branch matched, does this condition hold? |
| `#else` | What should remain if no condition matched? |
| `#endif` | Where does this conditional group end? |

Clang processes `-DSENSOR_TRACE=1` before reading the source. In [config.h](examples/03-preprocessor/config.h), the outer guard prevents repeated definitions in one translation unit. The inner `#ifndef` provides a default without overwriting the command-line value.

**Build flags are inputs too.** Changing a macro requires recompiling each affected translation unit. Passing `-D` only when linking existing object files cannot restore a statement removed earlier. The `-g` option adds debug information independently of this flag.

### Same file size, different machine code

Build both variants using the commands in [sensor_trace.cpp](examples/03-preprocessor/sensor_trace.cpp). Predict which sections grow when tracing is enabled. Run these commands from the repository root on macOS.

```sh
size build/sensor_quiet build/sensor_trace
size -m build/sensor_quiet build/sensor_trace
stat -f '%N %z' build/sensor_quiet build/sensor_trace
strings build/sensor_quiet | grep -F 'Trace: channel'
strings build/sensor_trace | grep -F 'Trace: channel'
```

The default `size` summary was identical for both builds. The detailed `size -m` report breaks each Mach-O **segment** into **sections**. The `stat` command reports the file length in bytes.

| Measurement (bytes) | Quiet | Trace | Change |
| --- | ---: | ---: | ---: |
| `__text` (machine instructions) | 2,644 | 2,684 | +40 |
| `__cstring` (string literals) | 9 | 25 | +16 |
| Sum of all sections in `__TEXT` | 3,181 | 3,237 | +56 |
| Entire `__TEXT` segment | 16,384 | 16,384 | 0 |
| File length | 41,120 | 41,120 | 0 |

Only the trace build prints a match for `Trace: channel`. The literal `"Trace: channel "` contains 15 characters including the trailing space. Its terminating `\0` accounts for the sixteenth byte.

**Where did the extra 56 bytes go?** The linker aligns segment boundaries. The extra code and data fit inside the existing 16 KiB segment, leaving less room for padding. Both files kept the same length. Other builds may cross an alignment boundary and grow.

**Why does `size` report over 4 GiB?** Its total includes `__PAGEZERO`, a 4 GiB inaccessible range of virtual addresses in these builds. Reserving that range requires neither 4 GiB of file contents nor 4 GiB of physical RAM.

These measurements are specific to this Apple Silicon build. For MCU firmware, use the target's linker map to see which sections consume Flash and RAM.

[Practice 01.3 — Inspect both builds and select a board revision](exercises/03-preprocessor/README.md)

## 4. Namespaces

In `std::cout`, the scope resolution operator `::` selects `cout` from namespace `std`. Similarly, `radio::start()` and `timer::start()` can name different functions. Avoid `using namespace std;` in headers because it affects every file that includes them.

### Where does the compiler look?

A namespace groups related names in a scope. In [channels.cpp](examples/04-namespaces/channels.cpp), two peripherals each have a constant called `channel`.

| Expression | Location | Result |
| --- | --- | --- |
| `channel` | Inside `radio::printChannel` | Finds `radio::channel` |
| `sensor::channel` | Inside `main` | Selects the sensor constant |
| `channel` | Inside `main` as written | No visible declaration |

You can reopen a namespace in a later block or a different file. Each translation unit still needs a visible declaration before it can use a name.

A local `using sensor::channel;` makes one name available for unqualified lookup. A `using namespace sensor;` directive lets lookup consider names from the entire namespace. If two equally good candidates are visible, a call can become ambiguous.

[Practice 01.4 — Start two peripherals](exercises/04-namespaces/README.md)

### Name mangling

How can the linker distinguish two functions called `start()` before it knows their final addresses?

1. **Name lookup** lets the compiler select the function named by each qualified call.
2. **Name mangling** encodes the namespace, function name and parameter types in a symbol name.
3. **Symbol resolution** lets the linker match references to definitions by symbol name. Relocations let it adjust references for the final layout.

Compare the [peripheral example](exercises/04-namespaces/solution.md#inspect-the-symbols) before and after linking. These values come from one Apple Clang build on arm64 macOS.

| C++ name | Raw symbol | Offset in the object’s code section | Linked address |
| --- | --- | --- | --- |
| `timer::start()` | `__ZN5timer5startEv` | `0x00` | `0x1000004e8` |
| `uart::start()` | `__ZN4uart5startEv` | `0x6c` | `0x100000554` |

Read `4uart` as a four-character name and `5start` as a five-character name. Here the trailing `v` denotes an empty parameter list. The exact encoding depends on the platform ABI. Use `nm` for raw names and `nm -C` for **demangling**.

Two functions in separate object files could each start at offset zero. Their distinct names still identify them. Parameter types also distinguish overloads such as `send(int)` and `send(double)`.

## 5. Build flags

`-std=c++17` selects the language version. `-Wall -Wextra -Wpedantic` enable warning groups. `-g` adds debug information. `-O0` disables most optimizations for easier stepping. `-o` names the output.

## Check yourself

<details>
<summary>1. How can a call compile successfully and still fail at link time?</summary>

A declaration lets the compiler check the call. Linking fails if no linked file provides a matching definition.

</details>

<details>
<summary>2. Why can a guarded header still cause duplicate symbols?</summary>

A guard prevents repeated inclusion within one translation unit. Two translation units can still define the same external, non-inline function.

</details>

<details>
<summary>3. Which file does the operating system load when you run <code>./build/hello</code>?</summary>

The OS loads the executable at `./build/hello`. Saving the source alone leaves that executable unchanged.

</details>

<details>
<summary>4. Does a declaration alone create a U entry in the symbol table?</summary>

Usually no. In the sensor example, the compiled call creates the unresolved reference.

</details>

<details>
<summary>5. If only the body of isReady changes, which steps must you repeat?</summary>

Recompile sensor.cpp and relink both objects. Reuse the existing caller object because its inputs are unchanged.

</details>

<details>
<summary>6. If FLAG is defined as 0, which test succeeds?</summary>

`#ifdef FLAG` succeeds because the macro exists. `#if FLAG` evaluates to zero and skips its first branch.

</details>

<details>
<summary>7. Can two executables have equal file lengths but different amounts of machine code?</summary>

Yes. Extra instructions can fit within an aligned segment by using space previously occupied by padding. Compare the `__text` sections with `size -m` on macOS.

</details>

<details>
<summary>8. Can two namespaces in one file each define a function with the same name and parameters?</summary>

Yes. The functions have different qualified names. Use the namespace prefix and <code>::</code> to select one.

</details>

<details>
<summary>9. Why can two functions at offset zero in different object files link successfully?</summary>

Each offset is relative to its own section. Distinct symbol names let the linker match each reference to the intended definition.

</details>
