# 03.2 — Packet processing

Build and run [main.cpp](main.cpp) from the repository root.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/exercises/02-stack-frames/main.cpp -o build/packet-frames
./build/packet-frames
```

```text
Packet length: 12 bytes
Payload size: 10 bytes
```

## LLDB observations

At the breakpoint on `return packetLength - headerSize;`, LLDB showed these application frames.

| Frame | Function | packetLength |
| --- | --- | --- |
| #0 | payloadSize | 12 |
| #1 | processPacket | 12 |
| #2 | main | 12 |

Each call receives its own copy of the length. The subtraction computes 10 without assigning it to any copy. Even inside `payloadSize`, the parameter stays 12.

1. The first **Step Out** removes the newest frame, `payloadSize`. It returns 10 to `processPacket`.
2. The second **Step Out** removes `processPacket`, which forwards 10 to `main`.
3. Advance to the first output line to inspect the initialized `payload` (10) and the original `packetLength` (12).

This return order illustrates LIFO. Passing by value also means that changing the innermost parameter would leave both callers' lengths intact.
