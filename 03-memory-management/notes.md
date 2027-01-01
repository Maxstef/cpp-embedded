# 03 · Memory and object lifetime

[All chapters](../README.md) · [Pointers and references →](../04-pointers-and-references/notes.md)

**What survives a function return?** Start with the lifetime of the object. Physical placement depends on the compiler, linker and hardware.

## Practice plan

| Step | Focus | Experiment |
| --- | --- | --- |
| [03.1](exercises/01-storage-duration/README.md) | Addresses, scope and lifetime | Compare global, automatic and static local counters across calls |
| [03.2](exercises/02-stack-frames/README.md) | Stack frames and LIFO | Step through nested calls in LLDB |
| [03.3](exercises/03-dynamic-storage/README.md) | Dynamic storage | Compare pointer and object addresses, pair allocations with releases and run AddressSanitizer |
| [03.4](exercises/04-memory-sections/README.md) | Memory sections | Inspect a Mach-O binary and compare it with a typical MCU layout |
| [03.5](exercises/05-sensor-data-logger/README.md) | Sensor Data Logger | Collect readings in a bounded buffer and report statistics and memory use |

## 1. Scope, storage duration and lifetime

| Concept | Question |
| --- | --- |
| Scope | Where can code refer to this name? |
| Storage duration | How long is storage available? |
| Lifetime | When does a live object exist in that storage? |

```cpp
int mode = 1;

void poll() {
    int sample = 0;
    static bool initialized = false;
    // ...
}
```

- `mode` has namespace scope and static storage duration.
- `sample` has block scope and automatic storage duration. Each call creates a fresh object.
- `initialized` has block scope and static storage duration. Its value persists between calls even though its name is local.

A local variable may live in a register or disappear during optimization. A storage duration does not prescribe a physical address.

```cpp
int nextCount() {
    static int count = 0;
    return ++count;
}
```

Three successive calls return `1`, `2`, `3`. Only code inside the block can name `count`. The object survives each return. Remove `static` and the three calls return `1`, `1`, `1`.

### Can a new object have the same address?

Yes. In the [sampling example](examples/01-storage-duration.cpp), each call creates a fresh `current`. Once a call returns, that storage can be reused. The static local `previous` remains alive across calls. Compare the values before the assignment to see what persisted.

**Debugger shortcut:** put a breakpoint on `previous = current;` and add `current`, `previous`, `&current` and `&previous` to Watch. Press F10 to execute the assignment and F5 to reach the next call.

## 2. Call stack and LIFO

A typical call creates a **stack frame** with space for saved state and some local data. LIFO means *last in, first out*.

```text
Call sequence       main → poll → readSensor

While reading       After readSensor returns
┌────────────┐
│ readSensor │
├────────────┤      ┌────────────┐
│ poll       │      │ poll       │
├────────────┤      ├────────────┤
│ main       │      │ main       │
└────────────┘      └────────────┘
```

In a debugger, select a frame to inspect its locals. Deep recursion or large local arrays can exhaust a small stack. On an MCU, **stack overflow** can corrupt nearby memory if the hardware provides no protection.

## 3. Dynamic storage and the heap

```cpp
int* reading = new int{42};
// Use the object while it is alive.
delete reading;
```

Here the local pointer and the allocated integer are separate objects. Returning from the function destroys the automatic pointer. The allocated integer requires release through a matching delete expression.

| Allocation | Matching release |
| --- | --- |
| `new T` | `delete p` |
| `new T[n]` | `delete[] p` |

Losing the last way to release an allocation causes a **memory leak**. Repeated allocations can also fragment a heap. Both matter on long-running devices with limited RAM.

### Where is the pointer, and where does it point?

```cpp
int* samples = new int[3]{12, 15, 18};
// Inspect the expressions below while the array is alive.
delete[] samples;
```

`new[]` returns a pointer to the first element. The local variable `samples` stores that address and has an address of its own.

This diagram uses illustrative addresses and assumes `sizeof(int) == 4`.

```text
Local pointer             Dynamic array
&samples                  &samples[0]  &samples[1]  &samples[2]
0x1000                    0x2000       0x2004       0x2008
┌──────────┐              ┌────────────┬────────────┬────────────┐
│  0x2000  │─────────────►│     12     │     15     │     18     │
└──────────┘              └────────────┴────────────┴────────────┘
```

| Expression | Type | Value before release | Meaning |
| --- | --- | --- | --- |
| `&samples` | `int**` | `0x1000` | Address of the pointer variable |
| `samples` | `int*` | `0x2000` | Address stored in the pointer |
| `&samples[0]` | `int*` | `0x2000` | Address of the first element |
| `*samples` | `int` | `12` | First element accessed by dereferencing |
| `samples[0]` | `int` | `12` | Same element accessed by indexing |
| `&samples[1]` | `int*` | `0x2004` | Address of the second element |

Read `&samples[0]` as `&(samples[0])`. Indexing selects the first integer, then `&` takes its address. That is why **`samples == &samples[0]`**. In contrast, `&samples` takes the address of an `int*` variable, so the result has type `int**`.

Try the [runnable example](examples/03-dynamic-storage.cpp). After `samples[0] += 2;`, both `*samples` and `samples[0]` read `14`. The addresses stay the same.

## 4. Flash, RAM and sections

A typical bare-metal firmware image uses nonvolatile Flash for code and initial values. RAM holds working state and usually loses its contents when power is removed.

| Common ELF section | Example | Typical placement |
| --- | --- | --- |
| `.text` | Machine instructions | Flash |
| `.rodata` | String literals, read-only tables | Flash |
| `.data` | Writable static objects with nonzero initial values | Initial bytes in Flash, working copy in RAM |
| `.bss` | Zero-initialized static objects | RAM cleared at startup |

The stack and heap also typically use RAM. The linker script controls placement. macOS uses Mach-O names such as `__TEXT,__text`. A desktop address does not predict an MCU address.

Consider a writable global `int temperature = 25;` placed in `.data` on a typical MCU.

```text
Flash image      startup copy      RAM at startup     after temperature = 30
    25       ───────────────────►       25         ───────────► 30
```

The initial bytes in Flash still encode 25. A reset that runs the same startup code restores 25 in RAM.

### Reading Mach-O sections on macOS

In the [alarm example](examples/04-memory-sections.cpp), `nm -m` showed
`threshold` in `(__DATA,__data)` and `alarmCount` in `(__DATA,__common)`.
`size -m` reported `Section __common: 4 (zerofill)`. The loader provides
four zeroed bytes at runtime without a four-byte initializer in the file.
This serves the same purpose as a typical ELF `.bss` entry. Section names
can vary across builds. See the [inspection commands](exercises/04-memory-sections/README.md).

## 5. What happens before main?

```text
Reset → establish stack → copy .data → clear .bss
      → run required C++ initialization → main()
```

This is a common startup sequence. Hardware may set the initial stack pointer. A large zero-filled buffer can cost substantial RAM while adding very little to the stored firmware image.

## Check yourself

<details>
<summary>1. How can a name be local while its object survives a return?</summary>

A local `static` variable has block scope and static storage duration. The same object survives between calls.

</details>

<details>
<summary>2. Why does a writable initialized global often consume both Flash and RAM?</summary>

Flash holds the initial bytes. Startup code copies them into RAM, where the program can change the value.

</details>

<details>
<summary>3. What happens to a dynamically allocated object when its only pointer goes out of scope?</summary>

If the allocation is still live and unreachable, it leaks. The raw pointer going out of scope does not release it.

</details>
