// E02 코너 돌아 도착

#include <iostream>
#include "kant/robot.hpp"

// 거리(m)와 속력(m/s)으로 이동 시간(초)을 계산한다.
double travel_time(double meters, double speed) {
    // TODO: 거리와 속력으로 이동 시간을 계산하세요.
    return 2.0;
}

int main() {
    kant::Robot bot;

    double distance = 1.2;
    double speed = 0.20;

    double seconds = travel_time(distance, speed);

    std::cout << "이동 시간: " << seconds << "초\n";

    bot.forward(1.0, 0.20);           // B까지 직진
    bot.turn(90.0, 45.0);             // 왼쪽으로 90도 회전
    bot.drive(speed, speed, seconds); // A까지 이동

    return 0;
}
