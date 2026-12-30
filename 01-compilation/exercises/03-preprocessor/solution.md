# 01.3 · One program, two board revisions

[Exercise](README.md) · [Configuration](board.h) · [Program](main.cpp)

## Build and run

Run these commands from the repository root in the same terminal.

```bash
mkdir -p build
src=01-compilation/exercises/03-preprocessor/main.cpp

clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 "$src" -o build/board_default && ./build/board_default
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DBOARD_REV=1 "$src" -o build/board_1 && ./build/board_1
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DBOARD_REV=2 "$src" -o build/board_2 && ./build/board_2
```

| Build flag | Observed output | Why |
| --- | --- | --- |
| None | `LED pin: 13` | The header supplies revision 1 by default. |
| `-DBOARD_REV=1` | `LED pin: 13` | The first branch selects pin 13. |
| `-DBOARD_REV=2` | `LED pin: 5` | The second branch selects pin 5. |

In `board.h`, the outer guard uses `BOARD_H` to prevent repeated inclusion. The inner `#ifndef BOARD_REV` preserves any revision supplied on the command line.

In `main.cpp`, the preprocessor selects one declaration of `pin`. The compiler then checks the same output statement in both variants.

## Unsupported revision

This build intentionally fails.

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DBOARD_REV=3 "$src" -o build/board_3
```

Apple Clang reported one error without any diagnostic limits.

```text
01-compilation/exercises/03-preprocessor/main.cpp:11:2: error: "Unsupported board revision"
1 error generated.
```

**Why declare `pin = -1` after `#error`?** Clang can continue checking the code after reporting the error. The placeholder keeps `pin` in scope for `std::cout`, avoiding a cascade of diagnostics about an undeclared name.

**Why skip the runtime check?** The build fails before a program with `pin = -1` can run. Every successful build selects either 13 or 5.
