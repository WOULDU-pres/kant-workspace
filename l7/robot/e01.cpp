// E01 첫 직진

#include <iostream>
#include "kant/robot.hpp"

int main() {
    kant::Robot bot;

    double distance = 0.4;  // TODO: 이동 거리를 1m로 바꾸세요.

    std::cout << "이동 거리: " << distance << " m\n";

    bot.forward(distance, 0.20);

    return 0;
}
