// X05 비상 정지: RAII와 소멸자
// 목표: 주방 조리대 사이 통로를 왕복 순찰합니다. 순찰이 어떻게 끝나든(끝까지 돌기, 중간 return, 예외)
//       바퀴가 0.2초 안에 멈춰야 합니다. 실행할 때마다 LiDAR 고장, 통로에 들어온 요리사,
//       순찰 시간 끝 가운데 하나가 일어납니다.
// 쓸 API: bot.wheels(왼쪽, 오른쪽)  바퀴 속도를 정한다. bot.stop()을 부를 때까지 그 속도로 계속 돈다
//         bot.wait(0.1), bot.stop(), bot.time()
//         bot.lidar()  LiDAR가 고장 나면 kant::SensorError 예외를 던진다
// 고칠 곳: TODO 1(MotorGuard 소멸자), TODO 2(patrol 맨 위)
// 저장한 뒤 노트북에서 lab.cpp("X05")를 실행하세요.
#include <iostream>

#include "kant/robot.hpp"

// 바퀴 안전장치(RAII). 만들 때 로봇의 주소를 기억하고, 소멸할 때 바퀴를 멈춘다.
// 함수의 지역 변수로 만들면 그 함수가 어떻게 끝나든(return, 예외) 소멸자가 불린다.
class MotorGuard {
public:
    MotorGuard(kant::Robot& bot) {
        robot = &bot;                                      // 로봇의 주소만 기억한다(로봇은 복사할 수 없다)
    }
    ~MotorGuard() {
        // TODO 1: 바퀴를 멈춘다
        std::cout << "MotorGuard 소멸" << std::endl;
    }
    kant::Robot* robot;                                    // 멈출 로봇
};

// 조리대 사이 통로를 legs번 지나간다. 0.1초마다 LiDAR로 앞을 확인한다
void patrol(kant::Robot& bot, int legs, double end_time) {
    // TODO 2: MotorGuard를 만들어 이 함수가 끝날 때 바퀴가 멈추게 한다
    for (int leg = 0; leg < legs; leg++) {
        std::cout << leg + 1 << "번째 구간 출발" << std::endl;
        for (int step = 0; step < 130; step++) {           // 0.2 m/s로 13초
            kant::Scan scan = bot.lidar();                  // LiDAR가 고장 나면 여기서 예외가 난다
            if (scan.front() < 0.30) {
                std::cout << "앞이 막혔습니다. 순찰을 멈춥니다" << std::endl;
                return;                                     // 중간 return 1
            }
            if (bot.time() >= end_time) {
                std::cout << "순찰 시간이 끝났습니다" << std::endl;
                return;                                     // 중간 return 2
            }
            bot.wheels(0.2, 0.2);
            bot.wait(0.1);
        }
        bot.turn(180);                                      // 통로 끝에서 돌아선다
    }
    bot.stop();                                             // 끝까지 돌았을 때만 여기 온다
}

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();
    try {
        patrol(bot, task.integer("legs"), task.num("end_s"));
    } catch (const kant::SensorError& e) {
        std::cout << "센서 오류: " << e.what() << std::endl;
    }
    std::cout << "순찰을 마쳤습니다. 3초 동안 대기합니다" << std::endl;
    bot.wait(3.0);
    return 0;
}
