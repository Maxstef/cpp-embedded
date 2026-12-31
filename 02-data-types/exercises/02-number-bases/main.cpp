#include <bitset>
#include <cstdint>
#include <iostream>

void printReading(std::uint8_t reading) {
    // Unary plus promotes the byte to int for numeric stream output.
    std::cout << "Decimal: " << std::dec << +reading << '\n';
    std::cout << "Binary:  " << std::bitset<8>(reading) << '\n';
    std::cout << "Hex:     0x" << std::hex << +reading << '\n';

    // Hex formatting persists across newlines until we reset the stream.
    std::cout << "Decimal again: " << std::dec << +reading << '\n';
}

int main() {
    constexpr std::uint8_t first = 0xB6;
    constexpr std::uint8_t second = 0b0100'0001;
    constexpr std::uint8_t third = 15;

    static_assert(first == 0b1011'0110 && first == 182, "Check the hex reading");
    static_assert(second == 65 && second == 0x41, "Check the binary reading");
    static_assert(third == 0b0000'1111 && third == 0x0F, "Check the decimal reading");

    printReading(first);
    std::cout << '\n';
    printReading(second);
    std::cout << "Direct byte: " << second << "\n\n";
    printReading(third);
}
