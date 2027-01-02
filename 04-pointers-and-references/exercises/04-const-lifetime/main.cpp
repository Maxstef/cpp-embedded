#include <iostream>

void printThreshold(const int& value) {
    std::cout << "Threshold value: " << value << "\n";
}

void adjustThreshold(int& value, int delta) {
    value += delta;
}

int main () {

    int day_threshold = 25;
    int night_threshold = 18;

    const int* selected = &day_threshold;
    int* const day_threshold_fixed_ptr = &day_threshold;
    const int* const readonly_day_threshold_fixed_ptr = &day_threshold;

    std::cout << "Selected (day)   | ";
    printThreshold(*selected);
    adjustThreshold(*day_threshold_fixed_ptr, 3);

    std::cout << "Adjusted day     | ";
    printThreshold(*readonly_day_threshold_fixed_ptr);

    selected = &night_threshold;
    std::cout << "Selected (night) | ";
    printThreshold(*selected);
    std::cout << "Fixed day        | ";
    printThreshold(*readonly_day_threshold_fixed_ptr);

    return 0;
}
