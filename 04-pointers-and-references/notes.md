# 04 · Pointers and references

[All chapters](../README.md) · [← Memory](../03-memory-management/notes.md)

**Which object changes when you assign a value?** Trace the left side of the assignment. A pointer is an object with its own address. A reference gives an existing object another name.

## 1. Read a pointer expression

[04.1 · Debug two pointers](exercises/01-pointer-fundamentals/README.md) · [Runnable example](examples/01-pointer-fundamentals.cpp)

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

### Copy an address or copy a value?

In the diagram, `pointer == &value` and `*pointer == value`. To trace an assignment, first identify the object on the left. **Assigning to `q` changes where it points. Assigning to `*q` changes the integer at that location.**

Start each experiment from the same state.

```cpp
int a = 5;
int b = 10;
int* p = &a;
int* q = &b;
*p = 20;
```

| Step | Copy the address | Copy the integer |
| --- | --- | --- |
| Starting state | `p → a (20)`, `q → b (10)` | `p → a (20)`, `q → b (10)` |
| Assignment | `q = p;` | `*q = *p;` |
| Immediately after | Both point to a. b stays 10. | a and b both hold 20. |
| Final write | `*q = 30;` | `*p = 30;` |
| Final values | `a = 30`, `b = 10` | `a = 30`, `b = 20` |
| Final reads of `*p`, `*q` | 30, 30 | 30, 20 |
| `p == q` | true | false |

```text
Copy address                Copy integer
p ──┐                       p ───► a [30]
    ├──► a [30]
q ──┘    b [10]             q ───► b [20]
```

Even when `p == q`, the pointer objects occupy different locations, so `&p != &q`. Dereferencing reads the current value. A pointer keeps no history of earlier writes.

### What if p moves after q copies it?

```cpp
int a = 10;
int b = 20;
int* p = &a;
int* q = p;
*p = 50;
p = &b;
*q = 100;
```

| After | p points to | q points to | a | b |
| --- | --- | --- | ---: | ---: |
| `int* q = p;` | a | a | 10 | 20 |
| `*p = 50;` | a | a | 50 | 20 |
| `p = &b;` | b | a | 50 | 20 |
| `*q = 100;` | b | a | 100 | 20 |

Reassigning p leaves q alone. The final reads give `*p == 20` and `*q == 100`.

## 2. Why does a pointer have a type?

The element type determines what dereferencing accesses and how far one step moves within an array.

```text
int samples[3] = {10, 20, 30};     assuming sizeof(int) == 4

address    0x1000     0x1004     0x1008     0x100C
element      10         20         30       one past
pointer      p          p+1        p+2        p+3
```

For `p = &samples[0]`, the expression `p[i]` means `*(p + i)`. You may form `p + 3` as the end marker. Dereferencing it or forming `p + 4` is undefined behavior. An array often converts to a pointer to its first element, but `sizeof(samples)` measures the whole array.

### Move the pointer or change the element?

[04.2 · Walk an ADC buffer](exercises/02-pointer-arithmetic/README.md) · [Runnable example](examples/02-pointer-arithmetic.cpp)

| Statement | Effect |
| --- | --- |
| `p++;` | Advance the pointer by one element. |
| `(*p)++;` | Increment the current integer. The pointer stays in place. |
| `int next = *(p + 1);` | Read the next element without moving the pointer. |

Indexing starts at the current pointer. If `p == &samples[1]`, then `p[0]` selects `samples[1]` and `p[1]` selects `samples[2]`. Subtracting two pointers into the same array gives their distance in elements. The one-past pointer is valid for this subtraction too.

## 3. Null and dangling pointers

- **Null** — `int* p = nullptr;` explicitly points to no object. Check for null when a parameter is optional.
- **Dangling** — the target's lifetime has ended, for example after `delete` or after returning from a function that owned an automatic local. A dangling pointer can still look non-null.
- References can dangle too. Never return a pointer or reference to an automatic local that dies on return.

```cpp
int* p = new int{42};
[[maybe_unused]] int* alias = p;
delete p;
p = nullptr;
```

The integer's lifetime ends at `delete p;`. Clearing p leaves alias dangling. A null check cannot establish that the original object is still alive.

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

### Passing a pointer by value

```cpp
void update(int* p) {
    *p = 100;       // Requires a live, writable integer.
    p = nullptr;    // Changes the local copy.
}

int main() {
    int value = 42;
    int* ptr = &value;
    update(ptr);
    return 0;
}
```

After the call, `ptr == &value` and `value == 100`. The function received a copy of the address. Both pointers reached the same integer until the local pointer was cleared.

## Check yourself

<details>
<summary>1. Which expression gives the address stored in <code>pointer</code>? Which gives the address of the pointer itself?</summary>

`pointer` holds `&value`. The address of the pointer itself is `&pointer`.

</details>

<details>
<summary>2. Why can a non-null pointer still be unsafe to dereference?</summary>

The target’s lifetime may have ended. A dangling pointer can still be non-null.

</details>

<details>
<summary>3. If a function takes <code>int* p</code> and assigns <code>p = nullptr;</code>, what happens to the caller’s pointer?</summary>

The caller’s pointer stays unchanged. Assigning to `p` changes only the local copy. Writing through `*p` would modify the pointed-to integer.

</details>
