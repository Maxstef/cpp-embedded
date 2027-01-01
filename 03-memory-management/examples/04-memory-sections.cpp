#include <cstdio>

// Writable configuration. A typical MCU copies the initial value from Flash.
int threshold = 25;

// Static storage duration guarantees zero initialization before main.
// The executable can describe this storage without storing all the zero bytes.
int alarmCount;

// The array is read-only. Passing it to printf lets us inspect its symbol.
const char label[] = "Alarms";

// The instructions for this function are separate from the data it modifies.
void checkReading(int reading) {
    if (reading > threshold) {
        ++alarmCount;
    }
}

int main() {
    checkReading(26);
    threshold = 30; // Changes the working value for the next call.
    checkReading(26);
    std::printf("%s: %d\n", label, alarmCount);
}

// RUN:
// mkdir -p build
// clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 03-memory-management/examples/04-memory-sections.cpp -o build/sections
// ./build/sections
// ./build/sections
// nm -m build/sections | grep -E 'threshold|alarmCount|label|checkReading'
// size -m build/sections

// RESULT:
// Alarms: 1
// Alarms: 1
// 00000001000005d0 (__TEXT,__text) external __Z12checkReadingi
// 0000000100000684 (__TEXT,__const) non-external __ZL5label
// 0000000100008004 (__DATA,__common) external _alarmCount
// 0000000100008000 (__DATA,__data) external _threshold
// Segment __PAGEZERO: 4294967296 (zero fill)
// Segment __TEXT: 16384
//         Section __text: 160
//         Section __stubs: 12
//         Section __cstring: 8
//         Section __const: 7
//         Section __unwind_info: 96
//         total 283
// Segment __DATA_CONST: 16384
//         Section __got: 8
//         total 8
// Segment __DATA: 16384
//         Section __data: 4
//         Section __common: 4 (zerofill)
//         total 8
// Segment __LINKEDIT: 16384
// total 4295032832