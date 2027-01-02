#include <iostream>
#include <cstdint>
#include <iterator>

int main () {
    std::uint16_t readings[] = {0, 512, 1024, 2048, 4095};
    std::uint16_t* p = readings;
    const std::size_t size = std::size(readings);
    std::uint16_t* end = readings + size; // &p[size];

    while (p != end) {
        std::cout << "Index: " << p - readings
                    << ", Element: " << *p
                    << ", Address: " << p
                    << "\n";
        p++;
    }

    std::cout << "Total elements: " << p - readings
                << ", Total size: " << size * sizeof(*p);

    return 0;
}