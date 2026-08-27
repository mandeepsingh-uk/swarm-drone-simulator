#ifndef DRONE_HPP
#define DRONE_HPP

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

  Dronedata(int droneid = 0, double dronebattery = 100.0, double xpos = 0.0,
            double ypos = 0.0)
      : id(droneid), battery(dronebattery), x(xpos), y(ypos), x_original(xpos),
        y_original(ypos) {}
};

class Drone {
private:
  int number_of_drone;
  Dronedata *data;

public:
  Drone(int size) : number_of_drone(size), data(new Dronedata[size]) {
    if (size < 0) {
      throw std::invalid_argument("size must be positive");
    }
    for (int i = 0; i < number_of_drone; i++) {
      data[i].id = i;
    }
  }
  Drone(const Drone &other) : number_of_drone(other.number_of_drone) {
    data = new Dronedata[number_of_drone];
    for (int i = 0; i < number_of_drone; i++) {
      data[i] = other.data[i];
    }
  }
  Drone(Drone &&other)
      : number_of_drone(other.number_of_drone), data(other.data) {
    other.number_of_drone = 0;
    other.data = nullptr;
  }
  Drone &operator=(const Drone &other) {
    if (this == &other) {
      return *this;
    }
    delete[] data;
    number_of_drone = other.number_of_drone;
    data = new Dronedata[number_of_drone];
    for (int i = 0; i < number_of_drone; i++) {
      data[i] = other.data[i];
    }
    return *this;
  }
  Drone &operator=(Drone &&other) {
    if (this == &other) {
      return *this;
    }
    delete[] data;
    number_of_drone = other.number_of_drone;
    data = other.data;
    other.number_of_drone = 0;
    other.data = nullptr;
    return *this;
  }

  ~Drone() { delete[] data; }

  void setdata_individual(int index, double x, double y, double battery) {
    if (index >= 0 && index < number_of_drone) {

      data[index].x = x;
      data[index].y = y;
      data[index].x_original = x;
      data[index].y_original = y;
      data[index].battery = battery;
    } else {
      std::cerr << "Error:giving a index out of size";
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
  const Dronedata &operator[](int index) const {
    assert(index >= 0 && index < number_of_drone && "index out of bound");
    return data[index];
  }
  void see_one(int index) const {
    if (index >= 0 && index < number_of_drone) {

      std::cout << data[index].x;
      std::cout << data[index].y;
      std::cout << data[index].x_original;
      std::cout << data[index].y_original;
      std::cout << data[index].battery;
    } else {
      std::cerr << "Error:giving a index out of size";
    }
  }
  void see_all() const {
    for (int i = 0; i < number_of_drone; i++) {

      std::cout << data[i].x;
      std::cout << data[i].y;
      std::cout << data[i].x_original;
      std::cout << data[i].y_original;
      std::cout << data[i].battery;
    }
  }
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
        data[i].battery -= 0.5;
        break;
      }
      double dirx = xdist / dist;
      double diry = ydist / dist;

      data[i].x += dirx * step;
      data[i].y += diry * step;
      data[i].battery -= 0.5;

      if (data[i].battery <= 0) {
        data[i].battery = 0;
        break;
      }
    }
  }
  void move_one_back(int index, double step) {
    move_one_to(index, data[index].x_original, data[index].y_original, step);
  }
  void move_all_to(double xtarget, double ytarget, double step) {
    std::vector<std::thread> threads;
    for (int i = 0; i < number_of_drone; i++) {
      threads.emplace_back(&Drone::move_one_to, this, i, xtarget, ytarget,
                           step);
    }
    for (auto &t : threads) {
      t.join();
    }
  }
  void move_all_back(double step) {
    std::vector<std::thread> threads;
    for (int i = 0; i < number_of_drone; i++) {
      threads.emplace_back(&Drone::move_one_to, this, i, data[i].x_original,
                           data[i].y_original, step);
    }
    for (auto &t : threads) {
      t.join();
    }
  }
};

#endif