# 04.1 — Select a sensor

## Build and run

Run either block from the repository root.

### Debug build

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 04-pointers-and-references/exercises/01-pointer-fundamentals/main.cpp -o build/select-sensor
./build/select-sensor
```

### AddressSanitizer and UndefinedBehaviorSanitizer

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04-pointers-and-references/exercises/01-pointer-fundamentals/main.cpp -o build/select-sensor-sanitized
./build/select-sensor-sanitized
```

Compare which addresses match within each run. Their numeric values can change between runs.

## Pointer trace

| After statement | indoor | outdoor | active | saved |
| --- | ---: | ---: | --- | --- |
| `int* saved = active;` | 21 | 8 | &indoor | &indoor |
| `*active += 2;` | 23 | 8 | &indoor | &indoor |
| `active = &outdoor;` | 23 | 8 | &outdoor | &indoor |
| `*active -= 1;` | 23 | 7 | &outdoor | &indoor |
| `active = nullptr;` | 23 | 7 | nullptr | &indoor |

The two pointers first diverge when active is reassigned. Each has its own
storage. The saved pointer still refers to the live indoor variable and
observes its updated value.

## Review

Both readings have automatic storage duration. Neither requires deletion.
Deleting a null pointer is safe but unnecessary here. Deleting a pointer
to either local integer would be undefined behavior.

Both builds printed `23` through `saved` after `active` was cleared.
