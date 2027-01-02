# 04.1 — Pointer fundamentals and reassignment

## Predict and inspect

Open [the example](../../examples/01-pointer-fundamentals.cpp). Before running,
predict the values of `a`, `b`, `*p` and `*q` after each of the three assignments.
When does `p == q` change? What about `&p == &q`?

1. Break on `*p += 5;` and start **C++: Debug active file (LLDB DAP)** with F5.
2. Add `a`, `b`, `p`, `q`, `&p`, `&q`, `*p` and `*q` to **Watch**.
3. The highlighted statement is about to execute. Press F10 once per assignment.
4. Remove `*p` from Watch before clearing the pointer. Break on the line after
   `p = nullptr;` and press F5. Inspect both integers and the remaining pointer.

To run from the repository root without the debugger, use these commands.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 04-pointers-and-references/examples/01-pointer-fundamentals.cpp -o build/01-pointer-fundamentals
./build/01-pointer-fundamentals
```

<details>
<summary>Check the output and address relationships</summary>

A, B, P and Q stand for four distinct addresses. Their numeric values vary.

```text
&a = A, &b = B
&p = P, p = B, *p = 17
&q = Q, q = A, *q = 15
p is null: true
a = 15, b = 17
```

Initially both pointers store A. Assigning B to p leaves q holding A.
The addresses of the two pointer variables stay distinct throughout.

</details>

## Your turn — select a sensor

Create `main.cpp` here. Use two local integers, `indoor` (21) and `outdoor` (8).
Use the same debug configuration with your file active.

1. Point `active` at the indoor reading. Copy its address value into a second pointer named `saved`.
2. Increase the selected reading by 2 through `active`.
3. Redirect `active` to the outdoor reading and decrease that reading by 1 through the pointer.
4. Print both readings, both stored addresses and the addresses of the pointer variables.
5. Clear `active`. Guard any read through it with a null check. Print the reading through `saved` again.

Predict the final readings before running. In the debugger, find the first line
after which the pointers store different addresses. Explain why clearing
`active` leaves `saved` usable.
