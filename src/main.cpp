#include "drone.hpp"
#include <iostream>

int main() {
    Drone fleet(3);

    fleet.setdata_all(0, 0, 100);
    fleet.setdata_individual(0, 10, 5, 100);
    fleet.setdata_individual(1, 15, 8, 100);
    fleet.setdata_individual(2, 5, 12, 100);

    std::cout << "Moving all drones to (50, 50)...\n";
    fleet.move_all_to(50, 50, 2.0);

    std::cout << "\nReturning all drones to original positions...\n";
    fleet.move_all_back(2.0);

    std::cout << "\nSimulation complete.\n";
    return 0;
}
