// motor.hpp — 선언 (인터페이스)
#pragma once                      // 중복 include 방지

class Motor {
public:
    void setSpeed(double mps);    // "이런 기능이 있다"만 알림
private:
    double current_speed_ = 0.0;
};
