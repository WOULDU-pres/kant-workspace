// X02 스캔 복사: 값 전달과 const 참조
// 목표: 사무실 통로를 곧게 가다가 정면 휴지통 0.30 m 앞에서 멈춥니다.
//       0.1초마다 LiDAR를 읽고, 도우미 함수 세 개로 정면 거리를 봅니다.
// 쓸 API: bot.lidar()      거리 360개가 든 kant::Scan을 돌려준다
//         scan[i]          정면에서 반시계로 i도 방향의 거리(m). 0 정면, 90 왼쪽, 270 오른쪽
//         bot.wheels(왼쪽, 오른쪽), bot.wait(0.1), bot.stop()
// 고칠 곳: TODO 1(front_min 몸통), TODO 2(세 함수의 매개변수)
// 저장한 뒤 노트북에서 lab.cpp("X02")를 실행하세요.
#include <iostream>

#include "kant/robot.hpp"

// TODO 2: 아래 세 함수는 Scan을 값으로 받아서, 부를 때마다 거리 360개(2880바이트)를 통째로 복사합니다.
//         매개변수를 const kant::Scan& scan으로 바꿔 복사 없이 원본을 읽게 하세요.

// 정면 ±10도(인덱스 0~10, 350~359) 안에서 가장 가까운 거리(m)
double front_min(kant::Scan scan) {
    // TODO 1: k를 -10부터 10까지 돌리며 scan[(k + 360) % 360] 가운데 가장 작은 값을 돌려준다
    return 99.0;
}

// 정면 거리가 limit(m) 이하면 true
bool too_close(kant::Scan scan, double limit) {
    return front_min(scan) <= limit;
}

// 스캔 요약 한 줄: 정면, 왼쪽(90도), 오른쪽(270도) 거리
void print_scan(kant::Scan scan) {
    std::cout << "정면 " << front_min(scan) << " m, 왼쪽 " << scan[90] << " m, 오른쪽 " << scan[270] << " m"
              << std::endl;
}

int main() {
    kant::Robot bot;
    double stop_at = bot.task().num("stop_m");     // 이 거리(m) 앞에서 선다: 0.30
    double speed = 0.22;                            // 바퀴 속도(m/s). 0.22가 최고 속도

    for (int step = 0; step < 450; step++) {        // 0.1초씩, 최대 45초
        kant::Scan scan = bot.lidar();              // 새 스캔을 받는다(여기서는 복사가 생기지 않는다)
        if (step % 10 == 0) {
            print_scan(scan);                       // 1초에 한 번 출력
        }
        if (too_close(scan, stop_at)) {
            std::cout << "정면 " << front_min(scan) << " m에서 멈춥니다" << std::endl;
            break;
        }
        bot.wheels(speed, speed);                   // 두 바퀴를 같은 속도로. 멈추라고 할 때까지 돈다
        bot.wait(0.1);                              // 0.1초 기다린다
    }
    bot.stop();                                     // 바퀴를 멈추고
    bot.wait(0.5);                                  // 완전히 설 때까지 기다린다
    return 0;
}
