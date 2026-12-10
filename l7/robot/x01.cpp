// X01 첫 주행: 함수와 스택 변수
// TODO 한 곳(travel_time)을 채우고 저장한 뒤, 노트북에서 lab.cpp("X01")를 실행하세요.
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "kant/robot.hpp"

// 거리 meters(m)를 속도 speed(m/s)로 가는 데 걸리는 시간(초)을 돌려준다.
double travel_time(double meters, double speed) {
    // TODO: 시간 = 거리 ÷ 속도
    return 0.0;
}

int main() {
    kant::Robot bot;                                  // 스택 변수. main의 }에서 소멸하며 바퀴를 멈춘다
    const kant::Task& task = bot.task();
    std::vector<double> legs = task.nums("legs_m");   // 구간 길이(m): 0.6, 0.9, 0.6, 1.2
    int pick_after = task.integer("pick_after");      // 이 구간까지 간 뒤 상자를 집는다: 3
    double speed = 0.15;                              // 바퀴 속도(m/s). 0.22까지 올릴 수 있다

    // 구간마다 걸리는 시간을 먼저 계산한다
    std::vector<double> times;
    for (double meters : legs) {
        times.push_back(travel_time(meters, speed));
    }
    kant::record("leg_time", times);                  // 판정이 이 값과 실제 주행을 비교한다

    if (times[0] <= 0.0) {
        std::cout << "travel_time이 0초를 돌려줘서 출발하지 않습니다. TODO를 채우세요." << std::endl;
        return 0;
    }

    std::unique_ptr<kant::Box> box;                   // 집은 상자(아직 없음). 소유권은 8강에서 배운다
    int n = legs.size();
    for (int i = 0; i < n; i++) {
        std::cout << i + 1 << "번 구간 " << legs[i] << " m, " << times[i] << "초" << std::endl;
        bot.drive(speed, speed, times[i]);            // 두 바퀴를 같은 속도로 times[i]초 굴린 뒤 선다
        if (i + 1 == pick_after) {
            box = bot.pick();
            std::cout << box->id() << " 상자를 집었습니다" << std::endl;
        }
    }
    std::string zone = bot.drop(std::move(box));     // 상자를 넘겨주고 내려놓는다
    std::cout << zone << "에 배송했습니다" << std::endl;
    return 0;
}                                                     // 여기서 bot이 소멸한다
