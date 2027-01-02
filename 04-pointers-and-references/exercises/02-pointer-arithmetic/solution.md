# 04.2 — Walk an ADC buffer

## Build and run

From the repository root, run either block.

### Debug build

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 04-pointers-and-references/exercises/02-pointer-arithmetic/main.cpp -o build/adc-walk-debug
./build/adc-walk-debug
```

### AddressSanitizer and UndefinedBehaviorSanitizer

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04-pointers-and-references/exercises/02-pointer-arithmetic/main.cpp -o build/adc-walk
./build/adc-walk
```

## Verified traversal

| Index | Value | Byte offset on this Mac |
| ---: | ---: | ---: |
| 0 | 0 | 0 |
| 1 | 512 | 2 |
| 2 | 1024 | 4 |
| 3 | 2048 | 6 |
| 4 | 4095 | 8 |

Each increment advances by one element. Here a 16-bit reading occupies two bytes, while the earlier int example used four bytes per element.

## Why the loop works

- Keep the start fixed and move only `p`. Adding a growing index to a moving pointer would count each step twice.
- Prefer `readings + size` for the end marker. This directly expresses the one-past position and avoids subscripting.
- The loop checks `p != end` before reading `*p`. On exit, `p - readings` is 5 elements.
- At the end, `sizeof(*p)` still yields 2. Its operand is unevaluated, so it reads no memory. The array occupies 10 bytes.
