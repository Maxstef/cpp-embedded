#ifndef BOARD_H
#define BOARD_H

#ifndef BOARD_REV
#define BOARD_REV 1
#endif // !defined(BOARD_REV)

#if BOARD_REV == 1
    constexpr int ledPin = 13;
#elif BOARD_REV == 2
    constexpr int ledPin = 5;
#else
#error "Unsupported board revision"
    constexpr int ledPin = -1;
#endif

#endif // BOARD_H
