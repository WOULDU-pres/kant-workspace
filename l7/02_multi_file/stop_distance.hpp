#pragma once  // 같은 헤더가 중복으로 포함되는 것을 방지

// 함수 선언: 함수의 이름, 입력 타입, 반환 타입을 알려 준다.
// speed: 속도(m/s), decel: 감속도의 크기(m/s^2, 양수)
double computeStopDistance(double speed, double decel);
