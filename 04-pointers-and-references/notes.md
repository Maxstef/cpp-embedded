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

### Clear one pointer

Continue from the last row. After `p = nullptr;`, the state is:

```text
p [nullptr]          b [20]
q [address of a] ──► a [100]
```

Both integers live until their scope ends. Clearing a pointer only replaces its stored address. Never delete a pointer to either local integer. For a dynamically allocated array, clearing the only pointer before `delete[]` loses the address needed to release the allocation.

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

### Trace the two increments

```cpp
int samples[] = {10, 20, 30};
int* p = samples;
p++;
(*p)++;
```

| After | Position | Array | `*p` |
| --- | --- | --- | ---: |
| Initialization | `&samples[0]` | 10, 20, 30 | 10 |
| `p++;` | `&samples[1]` | 10, 20, 30 | 20 |
| `(*p)++;` | `&samples[1]` | 10, 21, 30 | 21 |

Read each expression from the final row. None changes the array.

| Expression | Result | How to read it |
| --- | --- | --- |
| `p + 1` or `&p[1]` | `&samples[2]` | Address of the next element |
| `*p + 1` | 22 | Read 21, then add one |
| `*(p + 1)` or `p[1]` | 30 | Step forward, then read |
| `p[-1]` | 10 | Read the preceding element |
| `p - samples` | 1 | Distance from the start in elements |

### Relative indices

```cpp
int arr[] = {5, 10, 15, 20, 25};
int* p = arr;
p += 2;
*p = 100;
```

```text
arr index      0      1      2      3      4
value          5     10    100     20     25
                             ↑
                             p
p offset      -2     -1      0     +1     +2
```

`p[2]` reads 25. The address of that element is `p + 2`. Here `p[-1]` is valid because it selects `arr[1]`. A negative index is relative to the current pointer, unlike Python's indexing from the end of a sequence.

### Count each step once

In the ADC exercise, advancing both `p` and `i` while reading `*(p + i)` applies the offset twice.

| Iteration | Position of p | i | Combined index |
| ---: | ---: | ---: | --- |
| 1 | 0 | 0 | 0 |
| 2 | 1 | 1 | 2 |
| 3 | 2 | 2 | 4 |
| 4 | 3 | 3 | 6 — forming this pointer already exceeds the allowed range |

Choose one moving part. With a fixed base, read `*(base + i)`. With a moving pointer, read `*p`.

```cpp
int readings[] = {0, 512, 1024, 2048, 4095};
int* p = readings;
int* const end = readings + 5;
int sum = 0;
while (p != end) {
    sum += *p;
    ++p;
}
```

On exit, `p - readings` gives 5 and `sum` is 7679. Reading `*p` would be undefined behavior. In `sizeof(*p)`, the operand is unevaluated, so the result is `sizeof(int)` without a memory read.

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

### A local can expire before its pointer

```cpp
const int* view = nullptr;
{
    int temporary = 30;
    view = &temporary;
} // The integer dies here. The pointer survives.
view = nullptr; // Overwrite it without reading through it.
```

The closing brace ends the lifetime of `temporary`. Adding `const` to the pointer's target type gives read-only access while the integer lives. It cannot keep the integer alive.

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

[04.3 · Swap two readings](exercises/03-parameter-passing/README.md) · [Runnable example](examples/03-parameter-passing.cpp)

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

### Compare three calls

Each row starts with a fresh `int count = 10;`. The diagrams show the state just after the increment inside each function.

```text
Parameter    Caller                 Inside the function
int x        count [10]             x [11] after ++x
int* p       count [11] ◄────────── p [&count] after ++(*p)
int& x       count [11] ◄────────── x names count after ++x
```

In LLDB, compare `&count` in the caller with `&x` in the two functions. Only the reference parameter gives the same address. For the pointer parameter, compare `p` with `&count` and `&p` with the address of the caller's pointer.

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

### Change the caller's pointer

```cpp
void clearOriginal(int*& p) {
    p = nullptr;
}

int main() {
    int value = 42;
    int* ptr = &value;
    clearOriginal(ptr); // ptr is now null. value is still 42.
}
```

Read `int*& p` from the name outward. The parameter is a reference to a pointer to an integer. Assigning to it updates the caller's pointer.

### What does a swap exchange?

For parameters `int* a, int* b` pointing to two live integers, compare these operations. The calls use `std::swap` from `<utility>` to isolate the difference.

| Inside the function | Objects exchanged | Caller starting with 21 and 8 |
| --- | --- | --- |
| `std::swap(a, b);` | Local pointer copies | 21 and 8 |
| `std::swap(*a, *b);` | The two integers | 8 and 21 |

With parameters `int& a, int& b`, the expression `std::swap(a, b)` exchanges the caller's integers directly.

## 6. Const correctness

[04.4 · Sensor thresholds](exercises/04-const-lifetime/README.md) · [Runnable example](examples/04-const-lifetime.cpp)

Start at the name and read outward. In `int* const p`, the first word to the left of `p` is `const`, so the pointer stays fixed. In `const int* p`, the star comes first, so `p` points to an integer accessed as const.

```text
const int* view         [movable address] ──► [read only]
int* const edit         [fixed address]   ──► [read/write]
const int* const fixed  [fixed address]   ──► [read only]
```

Assume each pointer starts at `&a` and both integers are writable. Consider each assignment independently.

| Declaration | `p = &b;` | `*p = 50;` |
| --- | --- | --- |
| `int* p = &a;` | OK | OK |
| `const int* p = &a;` | OK | Error |
| `int* const p = &a;` | Error | OK |
| `const int* const p = &a;` | Error | Error |

### Read-only access to changing data

```cpp
int indoor = 21;
int outdoor = 8;
const int* view = &indoor;
int* const edit = &indoor;
const int* const fixed = &indoor;
const int& alias = indoor;

*edit += 2;
view = &outdoor;
```

Now `*view` reads 8. The expressions `*edit`, `*fixed` and `alias` all read 23. The read-only paths observe the same live integer.

### Adding and removing const

```cpp
int a = 10;
int* writer = &a;
const int* reader = writer; // OK. Reading is allowed.
// writer = reader;         // Error. Would grant write access.
```

Both pointer variables can be reassigned. The conversion from `const int*` to `int*` is rejected even when the original integer is writable. Otherwise a function receiving a read-only pointer could silently turn it into a writable one.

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

<details>
<summary>4. What changes after <code>p++</code> versus <code>(*p)++</code>?</summary>

The first advances the pointer. The second increments the current integer.

</details>

<details>
<summary>5. If <code>p</code> points to 21 followed by 30, what do <code>*p + 1</code> and <code>*(p + 1)</code> yield?</summary>

22 and 30. The parentheses determine whether addition happens before dereferencing.

</details>

<details>
<summary>6. If <code>p = &amp;arr[2]</code>, which element is <code>p[-1]</code>?</summary>

It is `arr[1]`. The offset is relative to `p`.

</details>

<details>
<summary>7. Why does advancing both <code>p</code> and <code>i</code> skip readings in <code>p[i]</code>?</summary>

Each iteration adds two elements to the effective offset.

</details>

<details>
<summary>8. At the end of a five-element array, what does <code>end - begin</code> measure?</summary>

Five elements. The end marker is valid for subtraction but cannot be dereferenced.

</details>

<details>
<summary>9. Which parameter lets a function clear the caller’s pointer, <code>int*</code> or <code>int*&amp;</code>?</summary>

`int*&` binds directly to the caller’s pointer variable.

</details>

<details>
<summary>10. With two pointer parameters passed by value, why swap <code>*a</code> and <code>*b</code>?</summary>

They name the original integers. Swapping the pointers only exchanges local copies.

</details>

<details>
<summary>11. Can <code>int* const p</code> update a writable integer?</summary>

Yes. The address is fixed, and the integer can be changed through `*p`.

</details>

<details>
<summary>12. Can a <code>const int&amp;</code> observe an update made through another name?</summary>

Yes. It refers to the same object, so it sees the updated value.

</details>

<details>
<summary>13. Does a <code>const int*</code> keep a local integer alive after its scope ends?</summary>

No. The pointer becomes dangling when the local integer dies.

</details>
