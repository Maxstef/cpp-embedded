# 01.1 · Save, build and run

**Goal** — Explain why running a program from the terminal and pressing F5 can produce different output after the same source edit.

## Experiment

Run commands from the repository root. If you already have [message.cpp](message.cpp) and its executable, continue from step 2.

1. Use [hello.cpp](../examples/hello.cpp) as a model. Create `message.cpp` in this folder if needed. Adapt the [build command](../../README.md#working-with-the-examples) to compile `01-compilation/exercises/message.cpp` into `build/message`. Run it.
2. Change the greeting and save the file. If you already changed it since the last build, keep your edit.
3. **Predict the output** for all three rows before running anything. Then perform the actions in order.

| Action | Prediction | Actual output |
| --- | --- | --- |
| Run `./build/message` | | |
| Open `message.cpp` and press F5 with the LLDB DAP profile | | |
| Run `./build/message` again | | |

Which action updated the executable? What role did `preLaunchTask` play?

## Optional experiment

Skip this step if you already compared `stages.o` and `stages` in [build_stages.cpp](../examples/build_stages.cpp). Otherwise, add `-c` to your build command, change the output to `build/message.o` and compare the files with `file build/message.o build/message`. Which stage did you skip?

[Next — 01.2 · Your first multi-file program](02-multifile/README.md)
