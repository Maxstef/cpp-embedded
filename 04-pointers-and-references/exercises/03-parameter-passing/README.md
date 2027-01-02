# 04.3 — Pass by value, pointer and reference

## Predict and inspect

Read [the example](../../examples/03-parameter-passing.cpp). Predict the value of
`count` after each call. Does clearing `p` also clear `ptr`?

Break on the first call in main and start **C++: Debug active file (LLDB DAP)**.
Use F11 to enter a function and Shift+F11 to return. In **Call Stack**, select
main to inspect `&count` and `&ptr`. Switch back to the called function and compare
`&x` in each integer version, then `p` and `&p` in the pointer version.

Run from the repository root.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/examples/03-parameter-passing.cpp -o build/parameter-passing
./build/parameter-passing
```

<details>
<summary>Expected output and explanation</summary>

```text
Inside incrementValue: 11
After value: 10
After pointer: 11
ptr == &count: true
After reference: 12
After null: 12
```

The first function changes a local integer. The second copies an address and
writes through it. Clearing that copy leaves the caller's pointer intact.
The reference names the original counter. The null check skips the final write.
</details>

## Your turn — swap two readings

Create `main.cpp` here. Start with two local integers, 21 and 8.
Implement both functions yourself without using `std::swap`.

```cpp
void swapByPointer(int* a, int* b);
void swapByReference(int& a, int& b);
```

1. Exchange the readings through pointers. Print both values in main.
2. Use the reference version on the same variables to restore the original order.
3. Test a null pointer in each argument position separately. If either pointer is null, leave both readings unchanged.
4. Pass the same variable twice to the reference version. Verify its value stays unchanged.

Predict each pair before running. Explain why exchanging only the local pointer values would leave both readings unchanged.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/exercises/03-parameter-passing/main.cpp -o build/swap-readings
./build/swap-readings
```
