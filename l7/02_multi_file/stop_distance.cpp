#include "stop_distance.hpp"  // 함수 선언을 가져온다.

// 함수 정의: 정지거리를 계산하는 실제 구현
double computeStopDistance(double speed, double decel) {
    return speed * speed / (2.0 * decel);
}
