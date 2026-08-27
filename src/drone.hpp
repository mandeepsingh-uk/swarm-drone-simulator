#ifndef DRONE_HPP
#define DRONE_HPP

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>

struct Dronedata {
    int id;
    double battery;
    double x;
    double y;
    double x_original;
    double y_original;

    Dronedata(int droneid = 0, double dronebattery = 100.0, double xpos = 0.0, double ypos = 0.0)
        : id(droneid), battery(dronebattery), x(xpos), y(ypos), x_original(xpos), y_original(ypos) {}
};

class Drone {
private:
    int number_of_drone;
    Dronedata* data;
    double drainrate = 2.0;
    double battery_safe_limit = 20.0;

    void battery_low_return(int index, double step) {
        move_one_back(index, step);
    }

public:
    Drone(int size)
        : number_of_drone(size < 0 ? throw std::invalid_argument("Size must be positive") : size),
          data(new Dronedata[size]) {
        for (int i = 0; i < number_of_drone; i++) {
            data[i].id = i;
        }
    }

    Drone(const Drone& other) : number_of_drone(other.number_of_drone) {
        data = new Dronedata[number_of_drone];
        for (int i = 0; i < number_of_drone; i++) {
            data[i] = other.data[i];
        }
    }

    Drone(Drone&& other) noexcept
        : number_of_drone(other.number_of_drone), data(other.data) {
        other.number_of_drone = 0;
        other.data = nullptr;
    }

    Drone& operator=(const Drone& other) {
        if (this == &other) return *this;
        delete[] data;
        number_of_drone = other.number_of_drone;
        data = new Dronedata[number_of_drone];
        for (int i = 0; i < number_of_drone; i++) {
            data[i] = other.data[i];
        }
        return *this;
    }

    Drone& operator=(Drone&& other) noexcept {
        if (this == &other) return *this;
        delete[] data;
        number_of_drone = other.number_of_drone;
        data = other.data;
        other.number_of_drone = 0;
        other.data = nullptr;
        return *this;
    }

    ~Drone() { delete[] data; }

    // Configuration
    void setdata_individual(int index, double x, double y, double battery) {
        if (index >= 0 && index < number_of_drone) {
            data[index].x = x;
            data[index].y = y;
            data[index].x_original = x;
            data[index].y_original = y;
            data[index].battery = battery;
        } else {
            std::cerr << "Error: Index out of bounds\n";
        }
    }

    void setdata_all(double x, double y, double battery) {
        for (int i = 0; i < number_of_drone; i++) {
            data[i].x = x;
            data[i].y = y;
            data[i].x_original = x;
            data[i].y_original = y;
            data[i].battery = battery;
        }
    }

    // Accessors
    const Dronedata& operator[](int index) const {
        assert(index >= 0 && index < number_of_drone && "Index out of bounds");
        return data[index];
    }

    void see_one(int index) const {
        if (index >= 0 && index < number_of_drone) {
            std::cout << "Drone " << data[index].id << "\n"
                      << "  x: " << data[index].x << "\n"
                      << "  y: " << data[index].y << "\n"
                      << "  original: (" << data[index].x_original << ", " << data[index].y_original << ")\n"
                      << "  battery: " << data[index].battery << "\n\n";
        } else {
            std::cerr << "Error: Index out of bounds\n";
        }
    }

    void see_all() const {
        for (int i = 0; i < number_of_drone; i++) {
            see_one(i);
        }
    }

    // Movement
    void move_one_to(int i, double xtarget, double ytarget, double step) {
        double xdist = xtarget - data[i].x;
        double ydist = ytarget - data[i].y;
        double dist = std::sqrt(xdist * xdist + ydist * ydist);

        while (dist > 0.1) {
            xdist = xtarget - data[i].x;
            ydist = ytarget - data[i].y;
            dist = std::sqrt(xdist * xdist + ydist * ydist);

            if (dist <= step) {
                data[i].x = xtarget;
                data[i].y = ytarget;
                data[i].battery -= drainrate * step;
                break;
            }
            
            double dirx = xdist / dist;
            double diry = ydist / dist;

            data[i].x += dirx * step;
            data[i].y += diry * step;
            data[i].battery -= drainrate * step;

            if (data[i].battery <= battery_safe_limit) {
                battery_low_return(i, step);
                break;
            }
        }
    }

    void move_one_back(int index, double step) {
        move_one_to(index, data[index].x_original, data[index].y_original, step);
    }

    void move_all_to(double xtarget, double ytarget, double step) {
        std::vector<std::thread> threads;
        double radius = 5.0;
        for (int i = 0; i < number_of_drone; i++) {
            double angle = (2 * M_PI * i) / number_of_drone;
            double offsetx = xtarget + radius * std::cos(angle);
            double offsety = ytarget + radius * std::sin(angle);
            threads.emplace_back(&Drone::move_one_to, this, i, offsetx, offsety, step);
        }
        for (auto& t : threads) {
            t.join();
        }
    }

    void move_all_back(double step) {
        std::vector<std::thread> threads;
        for (int i = 0; i < number_of_drone; i++) {
            threads.emplace_back(&Drone::move_one_to, this, i, data[i].x_original, data[i].y_original, step);
        }
        for (auto& t : threads) {
            t.join();
        }
    }

    // Safety
    void minimum_distance(int i, int j) {
        double safedist = 2.0;
        double dx = data[i].x - data[j].x;
        double dy = data[i].y - data[j].y;
        double distance_between = std::sqrt(dx * dx + dy * dy);
        
        if (distance_between < safedist) {
            move_one_to(i, data[i].x + safedist, data[i].y + safedist, 2.0);
            move_one_to(j, data[j].x - safedist, data[j].y - safedist, 2.0);
        }
    }
};

#endif
