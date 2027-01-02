# C++ for Embedded Development

C++17 study notes and small console programs. Each chapter ends with questions to answer from memory.

| Chapter | Look up |
| --- | --- |
| [01 · Structure and compilation](01-compilation/notes.md) | Headers, declarations, definitions, namespaces, build stages, linker errors |
| [02 · Data types](02-data-types/notes.md) | Bits and bytes, hex, integer ranges, conversions, floating point |
| [03 · Memory](03-memory-management/notes.md) | Flash, RAM, stack frames, heap, storage duration, startup |
| [04 · Pointers and references](04-pointers-and-references/notes.md) | Addresses, array bounds, parameter passing, const, dangling pointers |
| [05 · Custom types](05-struct-union-enum-class/notes.md) | Structs, member access, enum vs enum class, device states and switch |

## Working with the examples

Run commands from the repository root. Build each program with its own `main()` separately.
Start with [hello.cpp](01-compilation/examples/hello.cpp) and the [first build exercise](01-compilation/exercises/01-build.md).
Finish Chapter 01 with the [temperature alarm mini-project](01-compilation/exercises/05-temperature-alarm/README.md).
Finish Chapter 02 with the [ADC voltage monitor](02-data-types/exercises/06-adc-monitor/README.md).

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 01-compilation/examples/hello.cpp -o build/hello
./build/hello
```

Expected output: `Hello, Embedded C++!`

## Debugging on macOS

The local VS Code setup uses **LLVM LLDB DAP** (`llvm-vs-code-extensions.lldb-dap`). Open the repository folder, save the active source file and select **C++: Debug active file (LLDB DAP)**. F5 builds that one file into `build/` before launching it. For a program with multiple source files, supply all required translation units in the build command.

In [debug.cpp](01-compilation/examples/debug.cpp), set a breakpoint on `*pointer = 100;`. Press F5 and select `main` in Call Stack. Inspect `value` in Variables and `*pointer` in Watch. The highlighted assignment is about to execute. F10 steps over it, changing both readings from 42 to 100. F5 continues and prints `100`.
