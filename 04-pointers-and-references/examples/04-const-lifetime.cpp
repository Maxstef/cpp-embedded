#include <iostream>

int main() {
    int indoor = 21;
    int outdoor = 8;

    const int* view = &indoor;          // Can select another reading.
    int* const edit = &indoor;          // Always writes to indoor.
    const int* const fixed = &indoor;   // Read-only access to indoor.
    const int& alias = indoor;          // Another name for the live reading.

    *edit += 2; // Break here. Inspect *view, *fixed and alias after this step.
    view = &outdoor;
    std::cout << "Selected: " << *view << ", fixed: " << *fixed
              << ", alias: " << alias << '\n';

    // Try uncommenting one line at a time and read the compiler diagnostic.
    // *view = 0;
    // edit = &outdoor;
    // *fixed = 0;
    // alias = 0;

    {
        int temporary = 30;
        view = &temporary;
        std::cout << "Temporary: " << *view << '\n';
    } // temporary dies here. The pointer variable survives.

    // view is dangling. Overwrite it without reading its old value.
    view = nullptr;
    std::cout << "Cleared: " << std::boolalpha << (view == nullptr) << '\n';
}
