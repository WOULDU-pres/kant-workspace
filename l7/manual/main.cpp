// main.cpp
#include <iostream>
#include "motor.hpp"
#include "lidar.hpp"

int main() {
    Motor motor;
    Lidar lidar;
    motor.setSpeed(0.5);
    std::cout << "앞 장애물 거리: " << lidar.readDistance() << " m" << std::endl;
    return 0;
}
