# Swarm Drone Simulator

A C++ simulation for managing and coordinating multiple drones with concurrent movement operations.

## Features

- **Multi-drone management**: Create and manage fleets of drones
- **Concurrent operations**: Thread-safe parallel movement using `std::thread`
- **Battery simulation**: Drones consume battery during movement with configurable drain rate
- **Position tracking**: Track current and original positions for return-to-base functionality
- **Collision avoidance**: Minimum distance checking between drones
- **Low battery handling**: Automatic return to original position when battery drops below safe limit

## Building

```bash
g++ -std=c++17 -pthread src/main.cpp -o drone_simulator
```

## Usage Example

```cpp
#include "drone.hpp"

int main() {
    Drone fleet(5);

    fleet.setdata_all(0, 0, 100);
    fleet.setdata_individual(0, 10, 5, 100);
    fleet.setdata_individual(1, 15, 8, 100);

    fleet.move_all_to(50, 50, 2.0);
    fleet.move_all_back(2.0);

    return 0;
}
```

## API Reference

| Method | Description |
|--------|-------------|
| `setdata_individual(index, x, y, battery)` | Set position and battery for a specific drone |
| `setdata_all(x, y, battery)` | Set position and battery for all drones |
| `move_one_to(index, x, y, step)` | Move single drone to target coordinates |
| `move_one_back(index, step)` | Return single drone to original position |
| `move_all_to(x, y, step)` | Move all drones to target in circular formation (parallel) |
| `move_all_back(step)` | Return all drones to original positions (parallel) |
| `minimum_distance(i, j)` | Check and maintain safe distance between two drones |
| `see_one(index)` | Display a single drone's status |
| `see_all()` | Display all drones' status |

## Key Features Explained

### Circular Formation
When using `move_all_to()`, drones arrange themselves in a circular pattern around the target point, preventing overlap.

### Battery Management
- Configurable drain rate (default: 2 per step)
- Safe limit threshold (default: 20)
- Automatic return when battery falls below safe limit

### Collision Avoidance
The `minimum_distance()` function ensures drones maintain a safe distance (default: 2 units) from each other.

## License

MIT License
