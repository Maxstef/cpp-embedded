# 04.3 — Swap two readings

## Build and run

Run either block from the repository root.

### Debug build

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 04-pointers-and-references/exercises/03-parameter-passing/main.cpp -o build/swap-debug
./build/swap-debug
```

### AddressSanitizer and UndefinedBehaviorSanitizer

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined 04-pointers-and-references/exercises/03-parameter-passing/main.cpp -o build/swap-readings
./build/swap-readings
```

## Verified results

| Step | a | b |
| --- | ---: | ---: |
| Initial | 21 | 8 |
| Pointer swap | 8 | 21 |
| Reference swap | 21 | 8 |
| Null first argument | 21 | 8 |
| Same variable twice by reference | 21 | 8 |

A separate build with a null second argument also preserved (21, 8).

## What changes in the caller?

- The pointer parameters hold local copies of the addresses. Exchanging those copies would only redirect the local pointers. Writing through them updates the original readings.
- The null check runs before either dereference. One null argument is enough to skip the swap.
- Reference parameters name the original integers. When both parameters name the same integer, both assignments write its original value back.
