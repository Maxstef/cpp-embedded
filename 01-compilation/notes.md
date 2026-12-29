# 01 · Structure and compilation

[All chapters](../README.md) · [Data types →](../02-data-types/notes.md)

**Why does an edited program still print the old message?** Saving changes the source file. Running `./build/hello` loads the executable created by the last successful build. VS Code can combine building and running through `preLaunchTask`.

## 1. From source to executable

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

## 3. Headers and directives

A header shares declarations between translation units. Include it in both the caller and implementation so the compiler can check their agreement.

- `#include "sensor.h"` inserts a project header. `#include <iostream>` uses the configured system include search.
- `#define LIMIT 100` defines a macro. The preprocessor substitutes tokens before type checking. For a typed constant, prefer `constexpr int limit = 100;`.
- An **include guard** wraps the header in `#ifndef SENSOR_H`, `#define SENSOR_H` and `#endif`. The first inclusion defines the macro. Later inclusions in that translation unit skip the contents.
- `#pragma once` is a widely supported alternative outside the C++17 standard.

A guard still lets two different translation units include the same header. Keep ordinary non-inline function bodies in a single implementation file.

## 4. Namespaces

In `std::cout`, the scope resolution operator `::` selects `cout` from namespace `std`. Similarly, `radio::start()` and `timer::start()` can name different functions. Avoid `using namespace std;` in headers because it affects every file that includes them.

## 5. Build flags

`-std=c++17` selects the language version. `-Wall -Wextra -Wpedantic` enable warning groups. `-g` adds debug information. `-O0` disables most optimizations for easier stepping. `-o` names the output.

## Check yourself

1. How can a call compile successfully and still fail at link time?
2. Why can a guarded header still cause duplicate symbols?
3. Which file does the operating system load when you run `./build/hello`?
