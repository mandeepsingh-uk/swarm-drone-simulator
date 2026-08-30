#include "drone.hpp"
#include <iostream>

int main() {
    Drone fleet(5);

    fleet.setdata_all(0, 0, 100);
    fleet.setdata_individual(0, 10, 5, 100);
    fleet.setdata_individual(1, 15, 8, 100);
    fleet.setdata_individual(2, 5, 12, 100);
    fleet.setdata_individual(3, 20, 10, 100);
    fleet.setdata_individual(4, 8, 18, 100);

    std::cout << "=== Swarm Drone Simulator ===\n\n";
    std::cout << "Initial positions:\n";
    fleet.see_all();

    std::cout << "Moving all drones to target (50, 50)...\n";
    fleet.move_all_to(50, 50, 2.0);

    std::cout << "\nPositions after movement:\n";
    fleet.see_all();

    std::cout << "Returning all drones to original positions...\n";
    fleet.move_all_back(2.0);

    std::cout << "\nFinal positions:\n";
    fleet.see_all();

    std::cout << "Simulation complete.\n";
    return 0;
}
