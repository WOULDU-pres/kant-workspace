#include <iostream>           // 화면 출력
#include "stop_distance.hpp"  // 정지거리 계산 함수의 선언

// 프로그램의 시작점
int main() {
    double speed = 1.2;  // 로봇의 속도(m/s)
    double decel = 1.5;  // 감속도의 크기(m/s^2)

    // 실제 계산은 stop_distance.cpp에 정의된 함수가 수행한다.
    double distance = computeStopDistance(speed, decel);

    std::cout << "정지거리: " << distance << " m" << std::endl;

    return 0;  // 정상 종료
}
