# Multi-Drone Movement Simulator

A C++ simulation for managing and coordinating multiple drones with concurrent movement operations.

## Features

- **Multi-drone management**: Create and manage fleets of drones
- **Concurrent operations**: Thread-safe parallel movement for all drones
- **Battery simulation**: Drones consume battery during movement
- **Position tracking**: Track current and original positions for return-to-base functionality

## Building

```bash
g++ -std=c++17 -pthread src/main.cpp -o drone_simulator
```

## Usage Example

```cpp
#include "drone.hpp"

int main() {
    Drone fleet(5);  // Create fleet of 5 drones
    
    fleet.setdata_all(0, 0, 100);  // Initialize all at origin with 100% battery
    fleet.setdata_individual(0, 10, 20, 100);  // Set drone 0 at (10, 20)
    
    fleet.move_all_to(100, 100, 1.0);  // Move all drones to target
    fleet.move_all_back(1.0);  // Return all drones to original positions
    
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
| `move_all_to(x, y, step)` | Move all drones to target (parallel) |
| `move_all_back(step)` | Return all drones to original positions (parallel) |

## License

MIT License
