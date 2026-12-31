#include <iostream>
#include <limits>
#include <cstdint>
#include <climits>



int main() {
    std::cout << "Bits per byte: " << CHAR_BIT << '\n';

    std::cout << "int8_t: " << sizeof(std::int8_t) << " bytes, "
              << sizeof(std::int8_t) * CHAR_BIT << " bits\n";
    std::cout << "Range int8_t: "
              << static_cast<int>(std::numeric_limits<std::int8_t>::min())
              << " to "
              << static_cast<int>(std::numeric_limits<std::int8_t>::max())
              << '\n';

    std::cout << "uint8_t: " << sizeof(std::uint8_t) << " bytes, "
              << sizeof(std::uint8_t) * CHAR_BIT << " bits\n";
    std::cout << "Range uint8_t: "
              << static_cast<int>(std::numeric_limits<std::uint8_t>::min())
              << " to "
              << static_cast<int>(std::numeric_limits<std::uint8_t>::max())
              << '\n';

    char char_min = std::numeric_limits<char>::min();
    char char_max = std::numeric_limits<char>::max();
    short short_min = std::numeric_limits<short>::min();
    short short_max = std::numeric_limits<short>::max();
    long long_min = std::numeric_limits<long>::min();
    long long_max = std::numeric_limits<long>::max();
    std::uint16_t uint16_min = std::numeric_limits<std::uint16_t>::min();
    std::uint16_t uint16_max = std::numeric_limits<std::uint16_t>::max();
    int int_min = std::numeric_limits<int>::min();
    int int_max = std::numeric_limits<int>::max();

    std::cout << "Range char: " << static_cast<int>(char_min) << " to "
              << static_cast<int>(char_max) << '\n';
    std::cout << "char: " << sizeof(char) << " bytes, "
              << sizeof(char) * CHAR_BIT << " bits\n";
    std::cout << "Range short: " << short_min << " to "
              << short_max << '\n';
    std::cout << "short: " << sizeof(short) << " bytes, "
              << sizeof(short) * CHAR_BIT << " bits\n";
    std::cout << "Range long: " << long_min << " to "
              << long_max << '\n';
    std::cout << "long: " << sizeof(long) << " bytes, "
              << sizeof(long) * CHAR_BIT << " bits\n";
    std::cout << "Range uint16_t: " << uint16_min << " to "
              << uint16_max << '\n';
    std::cout << "uint16_t: " << sizeof(uint16_min) << "bytes, "
              << sizeof(uint16_min) * CHAR_BIT << " bits\n";
    std::cout << "Range int: " << int_min << " to "
              << int_max << '\n';
    std::cout << "int: " << sizeof(int) << " bytes, "
              << sizeof(int) * CHAR_BIT << " bits\n";

    return 0;
}