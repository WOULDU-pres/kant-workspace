// Y01 정밀 감속 도킹
// TODO 두 곳을 채운 뒤 저장하고,
// 노트북에서 lab.cpp("Y01")을 실행하세요.

#include <iostream>

#include "kant/robot.hpp"


// 첫 번째 구간을 달리는 데 걸리는 시간(초)을 계산한다.
//
// total_m      : 전체 이동 거리(m)
// approach_m   : 마지막 저속 접근 구간의 길이(m)
// cruise_mps   : 첫 번째 구간의 속력(m/s)
double cruise_time(double total_m,
                   double approach_m,
                   double cruise_mps) {

    // TODO 1
    // 일반 주행 구간의 길이를 계산하고,
    // 그 구간을 달리는 데 걸리는 시간을 반환한다.

    return 0.0;
}


// 두 번째 구간에서 사용할 속력(m/s)을 계산한다.
//
// approach_m   : 남은 거리(m)
// target_s     : 전체 목표 주행 시간(초)
// used_s       : 첫 번째 구간에서 사용한 시간(초)
double approach_speed(double approach_m,
                      double target_s,
                      double used_s) {

    // TODO 2
    // 남은 시간을 계산하고,
    // 남은 거리를 그 시간 안에 가기 위한 속력을 반환한다.

    return 0.0;
}


int main() {
    kant::Robot bot;

    // 게임에서 제공한 입력값을 읽는다.
    // &가 포함된 문법은 8강에서 자세히 배운다.
    const kant::Task& task = bot.task();

    double total_m = task.num("total_m");
    double approach_m = task.num("approach_m");
    double cruise_mps = task.num("cruise_mps");
    double max_mps = task.num("approach_max_mps");
    double target_s = task.num("target_time_s");


    // 1. 일반 주행 시간 계산
    double fast_s =
        cruise_time(total_m, approach_m, cruise_mps);

    kant::record("fast_s", fast_s);

    // if (조건) { ... } : 조건이 참일 때 실행한다.
    // &&는 Python의 and, !는 Python의 not과 같다.
    // 잘못된 시간으로 로봇이 출발하는 것을 막는다.
    if (!(fast_s > 0.0 && fast_s < target_s)) {
        std::cout << "TODO 1의 주행 시간을 확인하세요."
                  << std::endl;
        return 0;
    }


    // 2. 저속 접근 시간과 속력 계산
    double slow_s = target_s - fast_s;

    // 첫 번째 함수의 반환값이 두 번째 함수에 전달된다.
    double slow_mps =
        approach_speed(approach_m, target_s, fast_s);

    kant::record("slow_s", slow_s);
    kant::record("slow_mps", slow_mps);

    // 저속 구간에서는 양의 속력과 제한 속력을 확인한다.
    // <=는 Python과 마찬가지로 '작거나 같다'는 뜻이다.
    if (!(slow_mps > 0.0 && slow_mps <= max_mps)) {
        std::cout << "TODO 2의 접근 속력을 확인하세요."
                  << std::endl;
        return 0;
    }


    // 3. 계산 결과 출력
    std::cout << "일반 주행 시간: "
              << fast_s << "초" << std::endl;

    std::cout << "저속 접근 시간: "
              << slow_s << "초" << std::endl;

    std::cout << "저속 접근 속력: "
              << slow_mps << " m/s" << std::endl;


    // 4. 실제 로봇 주행
    // 아래부터는 로봇을 움직이고 판정에 필요한 값을
    // 저장하는 코드이다. 수정하지 않아도 된다.

    // auto는 오른쪽 값에 맞춰 변수의 자료형을 정한다.
    auto start = bot.odometry();
    double start_s = bot.time();

    std::cout << "일반 주행 시작!" << std::endl;

    bot.drive(cruise_mps, cruise_mps, fast_s);

    auto p1 = bot.odometry();

    std::cout << "저속 접근 시작!" << std::endl;

    bot.drive(slow_mps, slow_mps, slow_s);

    double elapsed_s = bot.time() - start_s;
    auto dock = bot.odometry();

    // 시작 위치를 기준으로 실제 이동량을 기록한다.
    kant::record("p1_dx", p1.x - start.x);
    kant::record("p1_dy", p1.y - start.y);

    kant::record("dock_dx", dock.x - start.x);
    kant::record("dock_dy", dock.y - start.y);

    kant::record("elapsed_s", elapsed_s);

    std::cout << "정차 완료! 실제 주행 시간: "
              << elapsed_s << "초" << std::endl;

    return 0;
}
