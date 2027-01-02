#include <iostream>

int main () {
    int indoor = 21;
    int outdoor = 8;

    int* active = &indoor;
    int* saved = active;

    *active += 2;
    active = &outdoor;
    *active -= 1;


    std::cout << "Indoor: " << indoor << ", Outdoor: " << outdoor << '\n';
    std::cout << "Active: " << active << ", Saved: " << saved << '\n';
    std::cout << "Indoor address: " << &indoor << ", Outdoor address: " << &outdoor << '\n';
    std::cout << "Active address: " << &active << ", Saved address: " << &saved << '\n';

    active = nullptr;

    std::cout << "Saved address: " << &saved
            << ", Saved value: " << saved
            << ", Value by Saved: " << *saved << '\n';

    return 0;
}