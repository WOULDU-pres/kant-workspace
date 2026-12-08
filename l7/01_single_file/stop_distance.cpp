#include <iostream>  // 화면에 결과를 출력하기 위한 표준 라이브러리

// 정지거리(m)를 계산하는 함수
// speed: 속도(m/s), decel: 감속도의 크기(m/s^2, 양수)
double computeStopDistance(double speed, double decel) {
    return speed * speed / (2.0 * decel);
}

// 프로그램의 시작점
int main() {
    double speed = 1.2;  // 로봇의 속도(m/s)
    double decel = 1.5;  // 감속도의 크기(m/s^2)

    double distance = computeStopDistance(speed, decel);

    std::cout << "정지거리: " << distance << " m" << std::endl;

    return 0;  // 정상 종료
}
