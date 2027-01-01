# 03.2 — Stack frames and LIFO

Each active call has its own context. The caller waits while the callee runs.
Selecting a frame in LLDB changes which variables you see without running any code.

## Predict and inspect

Open [the example](../../examples/02-stack-frames.cpp). Predict the value of
`reading` in each function just after `reading += 2;` and the final output.

1. Set a breakpoint on `reading = poll();`. Start **C++: Debug active file (LLDB DAP)** with F5.
2. Step Into (F11) to enter `poll`. Step Over (F10) until the highlighted line calls `readSensor`.
3. Step Into again. At `reading += 2;`, press F10 once to execute the addition.
4. In **Call Stack**, select each of the three application frames. Compare `reading` in **Variables**. Ignore runtime frames.
5. Select the top frame again. Step Out (Shift+F11). Which frame disappeared?
   Advance to `return corrected;` if needed and compare the two locals.
6. Step Out again. Inspect `reading` on the output line, then continue with F5.

To run from the repository root, use the following commands.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/examples/02-stack-frames.cpp -o build/02-stack-frames
./build/02-stack-frames
```

<details>
<summary>Expected output and explanation</summary>

```text
Sample: 42
```

After the addition, the parameter in readSensor is 42. The local in poll is
still 40 because the argument was passed by value. The local in main is still
10 until poll returns and the assignment completes.

</details>

## Your turn — packet processing

Create `main.cpp` in this exercise directory. Use the same debug configuration.

- In `main`, store a packet length of 12 bytes and pass it to `processPacket`.
- Have `processPacket` call `payloadSize` with the length. Both functions take an
  `int` by value. Assume every packet has at least two bytes.
- In `payloadSize`, subtract the two header bytes from its parameter and return it.
  Pass the result back through `processPacket`. Print the original and payload lengths in `main`.

Predict both lengths. Pause on the return line in `payloadSize` and record the
three frames from top to bottom with their length values. Step out twice.
Which frame disappears first, and why does the original length survive?
