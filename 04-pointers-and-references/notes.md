# 04 · Pointers and references

[All chapters](../README.md) · [← Memory](../03-memory-management/notes.md)

**Which object changes when you assign a value?** Trace the left side of the assignment. A pointer is an object with its own address. A reference gives an existing object another name.

## 1. Read a pointer expression

From [debug.cpp](../01-compilation/examples/debug.cpp), just before the assignment:

```cpp
int value = 42;
int* pointer = &value;
```

```text
Illustrative addresses
0x2000                         0x1000
pointer                        value
┌──────────┐                   ┌──────┐
│  0x1000  │ ────────────────► │  42  │
└──────────┘                   └──────┘
```

| Expression | Type | Meaning in this example |
| --- | --- | --- |
| `value` | `int` | The integer containing 42 |
| `&value` | `int*` | Address 0x1000 |
| `pointer` | `int*` | Holds 0x1000 |
| `&pointer` | `int**` | Address 0x2000 of the pointer itself |
| `*pointer` | `int` lvalue | The same object as `value` |

In a declaration, `int* pointer` declares a pointer to int. In an expression, `*pointer = 100;` writes to the pointed-to integer. The pointer still holds the same address.

## 2. Why does a pointer have a type?

The element type determines what dereferencing accesses and how far one step moves within an array.

```text
int samples[3] = {10, 20, 30};     assuming sizeof(int) == 4

address    0x1000     0x1004     0x1008     0x100C
element      10         20         30       one past
pointer      p          p+1        p+2        p+3
```

For `p = &samples[0]`, the expression `p[i]` means `*(p + i)`. You may form `p + 3` as the end marker. Dereferencing it or forming `p + 4` is undefined behavior. An array often converts to a pointer to its first element, but `sizeof(samples)` measures the whole array.

## 3. Null and dangling pointers

- **Null** — `int* p = nullptr;` explicitly points to no object. Check for null when a parameter is optional.
- **Dangling** — the target's lifetime has ended, for example after `delete` or after returning from a function that owned an automatic local. A dangling pointer can still look non-null.
- References can dangle too. Never return a pointer or reference to an automatic local that dies on return.

## 4. Assignment through a reference

Predict the final values of a and b.

```cpp
int a = 10;
int b = 20;
int& ref = a;
ref = b;
b = 30;
```

**Result:** a is 20, b is 30. The assignment copies the current value of b into a. The reference stays bound to a. With a pointer, `p = &b;` redirects the pointer and `*p = b;` writes through it.

## 5. Function parameters and const

| Parameter | Meaning for the caller |
| --- | --- |
| `int x` | The function gets a copy of the integer. |
| `int* p` | The pointer is copied. The function can write through it if valid. |
| `int& x` | The function can modify the caller’s integer directly. |
| `const int& x` | The function reads through an alias. |
| `const int* p` | The function may redirect its local pointer, but cannot write through it. |
| `int* const p` | The local pointer stays fixed. The pointed-to integer can change. |
| `const int* const p` | Both restrictions apply. |

A read-only access path does not prevent changes through another mutable alias.

## Check yourself

1. Which two expressions in the diagram have the same address as their value?
2. Why can a non-null pointer still be unsafe to dereference?
3. If a function takes `int* p` and assigns `p = nullptr;`, what happens to the caller’s pointer?
