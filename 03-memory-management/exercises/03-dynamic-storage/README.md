# 03.3 — Dynamic storage

## Predict before running

Read [the example](../../examples/03-dynamic-storage.cpp). Which two addresses
will match? What will `*samples` read after the update? What would happen if
you replaced the only pointer with `nullptr` before releasing the array?
Reason about the last question without changing the program.

Run from the repository root.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address -fno-omit-frame-pointer 03-memory-management/examples/03-dynamic-storage.cpp -o build/03-dynamic-storage
./build/03-dynamic-storage
```

AddressSanitizer checks executed accesses for errors such as out-of-bounds
access and use after free. Keeping frame pointers helps produce readable
stack traces. A clean run alone does not prove that all allocations were released.

<details>
<summary>Expected output and explanation</summary>

Actual addresses vary. A and B stand for distinct addresses.

```text
Pointer address: A
Stored address:  B
First address:   B
First sample:    12
Updated sample:  14
Pointer cleared: true
```

The pointer stores the first element's address. Writing through index zero
changes the value read through the pointer. Clearing the only pointer before
release would lose access to the allocation and leak it.

</details>

## Your turn — ADC snapshot

Create `main.cpp` here. Simulate five readings from a 12-bit ADC.

1. Use `new[]` to allocate five `std::uint16_t` elements initialized to 0, 512, 1024, 2048 and 4095. Include `<cstdint>`.
2. Print the pointer's own address, its stored address and the first element's address.
3. Print the first and last readings and the total size of the five elements in bytes. Exclude allocation overhead. Does `sizeof` on the pointer tell you that size?
4. Release the array exactly once, clear the pointer and print whether it is null.
5. Run the program with AddressSanitizer. Explain which line releases storage and which line changes the pointer.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address -fno-omit-frame-pointer 03-memory-management/exercises/03-dynamic-storage/main.cpp -o build/adc-snapshot
./build/adc-snapshot
```
