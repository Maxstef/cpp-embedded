# 04.2 — Pointer arithmetic

## Predict and inspect

Open [the example](../../examples/02-pointer-arithmetic.cpp). Predict the array
and the value of `*p` after each increment. Which element does `p[1]` select now?

Break on `p++;` and start **C++: Debug active file (LLDB DAP)** with F5.
Watch `p`, `*p`, `samples[1]`, `p[1]` and `p - &samples[0]`. Press F10 twice,
checking the values after each step.

Run from the repository root.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04-pointers-and-references/examples/02-pointer-arithmetic.cpp -o build/pointer-arithmetic
./build/pointer-arithmetic
```

<details>
<summary>Expected output on this Mac</summary>

Example addresses vary between runs.

```text
Element bytes: 4
Start: 0x1000
Now: 0x1004, value: 21
Next: 30 and 30
Index: 1
Array: 10 21 30
```

The pointer moves by one element. The integer at that position then increases
by one. Both lookups of the next element leave the pointer unchanged.
</details>

## Your turn — walk an ADC buffer

Create `main.cpp` here. Start with this local array.

```cpp
std::uint16_t readings[] = {0, 512, 1024, 2048, 4095};
```

1. Include `<cstdint>` and `<iterator>`. Use `std::size(readings)` for the element count.
2. Keep a pointer to the first element, a moving pointer and a one-past-the-end marker.
3. Visit each element once using pointer arithmetic. Use no subscripts for access.
   Print its index using pointer subtraction, its address and its value.
4. Stop before dereferencing the end marker. Print the number of elements
   visited and the total size of the array in bytes.

Predict the address step before running. Why does it differ from the example
even though both pointers advance by one element?

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04-pointers-and-references/exercises/02-pointer-arithmetic/main.cpp -o build/adc-walk
./build/adc-walk
```
