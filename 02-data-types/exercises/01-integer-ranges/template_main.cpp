#include <iostream>
#include <limits>
#include <cstdint>
#include <climits>
#include <string_view>

template <typename T>
void printTypeInfo(std::string_view typeName) {
    std::cout << typeName << ": " << sizeof(T) << " bytes, "
              << sizeof(T) * CHAR_BIT << " bits\n"
              << "Range " << typeName << ": "
              << +std::numeric_limits<T>::lowest()
              << " to "
              << +std::numeric_limits<T>::max()
              << '\n'
              << '\n';
}


int main() {
    std::cout << "\nBits per byte: " << CHAR_BIT << '\n' << '\n';

    printTypeInfo<std::int8_t>("int8_t");
    printTypeInfo<std::uint8_t>("uint8_t");
    printTypeInfo<std::int16_t>("int16_t");
    printTypeInfo<std::uint16_t>("uint16_t");
    printTypeInfo<std::int32_t>("int32_t");
    printTypeInfo<std::uint32_t>("uint32_t");
    printTypeInfo<std::int64_t>("int64_t");
    printTypeInfo<std::uint64_t>("uint64_t");
    printTypeInfo<char>("char");
    printTypeInfo<short>("short");
    printTypeInfo<long>("long");
    printTypeInfo<int>("int");
    printTypeInfo<unsigned int>("unsigned int");
    printTypeInfo<unsigned long>("unsigned long");
    printTypeInfo<unsigned short>("unsigned short");
    printTypeInfo<unsigned char>("unsigned char");
    printTypeInfo<bool>("bool");
    printTypeInfo<float>("float");
    printTypeInfo<double>("double");
    printTypeInfo<long double>("long double");

    return 0;
}