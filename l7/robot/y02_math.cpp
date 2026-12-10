// Y02 계산 함수의 정의

#include "y02.hpp"


// 출발 좌표와 목표 좌표를 이용하여
// 이동해야 하는 거리를 m 단위로 계산한다.
//
// from_cm : 출발 좌표(cm)
// to_cm   : 목표 좌표(cm)
//
// 양수는 좌표가 증가하는 방향,
// 음수는 좌표가 감소하는 방향이다.
double axis_move_m(double from_cm, double to_cm) {

    // TODO 2
    // 두 좌표의 차이를 계산하고,
    // cm 단위를 m 단위로 바꿔 반환한다.

    return 0.0;
}


// 현재 로봇 방향에서 목표 방향까지
// 회전해야 할 각도(도)를 계산한다.
//
// current_deg : 현재 방향(도)
// target_deg  : 목표 방향(도)
//
// 양수는 반시계 방향,
// 음수는 시계 방향 회전이다.
double turn_delta_deg(double current_deg,
                      double target_deg) {

    // TODO 3
    // 목표 방향까지 회전해야 할 각도를 계산한다.

    return 0.0;
}
