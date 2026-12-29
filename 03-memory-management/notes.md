# 03 · Memory and object lifetime

[All chapters](../README.md) · [Pointers and references →](../04-pointers-and-references/notes.md)

**What survives a function return?** Start with the lifetime of the object. Physical placement depends on the compiler, linker and hardware.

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

## 4. Flash, RAM and sections

A typical bare-metal firmware image uses nonvolatile Flash for code and initial values. RAM holds working state and usually loses its contents when power is removed.

| Common ELF section | Example | Typical placement |
| --- | --- | --- |
| `.text` | Machine instructions | Flash |
| `.rodata` | String literals, read-only tables | Flash |
| `.data` | Writable static objects with nonzero initial values | Initial bytes in Flash, working copy in RAM |
| `.bss` | Zero-initialized static objects | RAM cleared at startup |

The stack and heap also typically use RAM. The linker script controls placement. macOS uses Mach-O names such as `__TEXT,__text`. A desktop address does not predict an MCU address.

## 5. What happens before main?

```text
Reset → establish stack → copy .data → clear .bss
      → run required C++ initialization → main()
```

This is a common startup sequence. Hardware may set the initial stack pointer. A large zero-filled buffer can cost substantial RAM while adding very little to the stored firmware image.

## Check yourself

1. How can a name be local while its object survives a return?
2. Why does a writable initialized global often consume both Flash and RAM?
3. What happens to a dynamically allocated object when its only pointer goes out of scope?
