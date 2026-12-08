// X11 속도 제한: 템플릿
//
// 목표: 동쪽 벽의 충전소를 향해 곧게 다가가, LiDAR 정면 거리가 stop_m(약 0.2 m, 로봇 앞 가장자리에서 약 0.1 m)이 되는
//   자리에 ±0.02 m 안으로 정확히 섭니다. 출발 거리는 실행할 때마다 바뀝니다. 이 게임에서는 bot.go_to를 쓸 수 없습니다.
//   - LiDAR 거리에는 잡음(±몇 cm)이 섞여 있습니다. 한 번 읽은 값만 믿으면 엉뚱한 자리에 섭니다.
//   - 바퀴 속도가 max_speed(0.22 m/s)를 넘으면 motor driver가 명령을 거절합니다(kant::SimError).
//
// 꼭 할 것
//   1) 함수 템플릿 두 개를 완성합니다(TODO 1, 2). 타입 T 하나로 double에도 int에도 씁니다.
//   2) 0.1초마다: 정면(0도) 거리 d를 읽고(bot.lidar()[0]), 최근 5개 거리의 평균으로 속도를 정해
//      bot.drive(v, v, 0.1)로 갑니다. 속도 = gain × (평균 거리 − stop_m)을 clamp<double>로 -max_speed~max_speed 안에.
//   3) 0.1초마다 충전 표시등 밝기를 정수로 기록합니다. 밝기 = 255 − (d × 100을 int로 바꾼 값)을 clamp<int>로 0~255 안에:
//        kant::record("led", 밝기);
//   4) 충분히 가까워지면 멈추고, main이 0을 돌려주고 끝납니다.
// 별: 정지 오차 0.01 m 이하면 2개(멈춘 뒤 여러 번 읽은 평균으로 남은 거리를 bot.forward(남은 거리, 0.05)로 고쳐도 됩니다),
//     거기에 시간까지 짧으면 3개입니다.
// 템플릿 예:  template <typename T> T bigger(T a, T b) { return a > b ? a : b; }
//            bigger<double>(0.3, 0.5) → 0.5,   bigger<int>(3, 7) → 7,   bigger(1.8, 0)은 T가 double인지 int인지 몰라 컴파일 오류
#include <cmath>
#include <iostream>
#include <vector>

#include "kant/robot.hpp"

// TODO 1: v가 lo보다 작으면 lo, hi보다 크면 hi, 아니면 v를 돌려주세요.
template <typename T>
T clamp(T v, T lo, T hi) {
    return v;
}

// TODO 2: xs의 평균을 돌려주세요(xs는 비어 있지 않다고 봅니다). 합을 T로 모아 개수로 나눕니다.
template <typename T>
T average(const std::vector<T>& xs) {
    return xs.back();
}

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();
    double stop_m = task.num("stop_m");          // 정면 거리 목표(m)
    double max_speed = task.num("max_speed");    // 바퀴 한도(m/s)
    double gain = task.num("gain");              // 비례 이득: 1 m 멀면 gain m/s
    std::cout << "목표 거리 " << stop_m << " m, 지금 정면 " << bot.lidar()[0] << " m" << std::endl;

    // TODO 3: 0.1초마다 거리를 읽어 다가가는 반복문을 쓰세요(꼭 할 것 2~4).
    //   예시 뼈대:  std::vector<double> recent;
    //              for (int tick = 0; tick < 600; ++tick) { ... }

    std::cout << "max_speed " << max_speed << ", gain " << gain << std::endl;
    return 0;
}
