// X09 LiDAR 통계: vector, 알고리즘, 람다
//
// 목표: 전시관 서쪽 로비에서 출발해 체크포인트(checkpoints)를 차례로 들르고, 출구(exit) 구역에 섭니다.
//   전시관 바닥에 지도에 없는 조각상 받침대가 놓였고, 자리는 실행할 때마다 바뀝니다. 좌표를 적어 두는 풀이는 통하지 않습니다.
//   이 게임에서는 bot.go_to를 쓸 수 없습니다. LiDAR로 앞이 비었는지 보고 bot.drive로 직접 움직이세요.
//
// 꼭 할 것
//   1) 체크포인트마다 그 점에서 reach_m(0.3 m) 안에 서서 LiDAR를 한 번 읽고, 가장 가까운 물체의 각도와 거리를
//      바로 기록합니다(다른 LiDAR를 읽기 전에):  kant::record("nearest", {각도, 거리});
//      각도는 그 값의 인덱스입니다(0이 정면, 반시계로 1도씩, 0~359). 아무것도 닿지 않은 칸은 inf입니다.
//   2) 마지막에 출구에서 reach_m 안에 섭니다. 부딪히지 않고 main이 0을 돌려주고 끝나야 합니다.
//
// 쓸 것: std::vector<double>, <algorithm>의 std::min_element, std::max_element, std::count_if와 람다, std::distance
//   const std::vector<double>& r = scan.ranges();                  // 360개, r[i]는 i도 방향의 거리(m)
//   auto it = std::min_element(r.begin(), r.end());               // 가장 작은 값을 가리키는 반복자
//   double angle = std::distance(r.begin(), it);                   // 반복자 → 인덱스(각도)
//   int close = std::count_if(r.begin(), r.end(), [](double d) { return d < 0.5; });   // 0.5 m보다 가까운 칸 수
//   kant::record("nearest", {angle, *it});                         // 각도와 거리 두 값을 한 번에
//
// 움직이기: bot.odometry()로 지금 자리(x, y, 방향 yaw 도)를 읽고, bot.drive(왼쪽, 오른쪽, 0.1)로 0.1초씩 갑니다.
//   두 바퀴 속도는 -0.22~0.22 m/s, 두 바퀴 사이는 0.16 m입니다. 왼쪽보다 오른쪽이 빠르면 왼쪽(반시계)으로 돕니다.
//   std::atan2(dy, dx)는 라디안을 돌려줍니다(도 = 라디안 × 180 / 3.14159...).
// 풀이 순서와 함수는 직접 짭니다. 예: 목표 쪽으로 0.1초 가는 함수, 방향마다 빈 거리를 계산하는 함수.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include "kant/robot.hpp"

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();
    std::vector<kant::Point> checkpoints = task.points("checkpoints");
    kant::Point exit_point = task.point("exit");
    double reach = task.num("reach_m");

    std::cout << "체크포인트 " << checkpoints.size() << "개, 출구 (" << exit_point.x << ", " << exit_point.y
              << "), 도착 기준 " << reach << " m" << std::endl;

    kant::Scan scan = bot.lidar();                                // 지금 LiDAR 한 번
    const std::vector<double>& r = scan.ranges();
    std::cout << "LiDAR " << r.size() << "개, 정면 " << r[0] << " m" << std::endl;

    // TODO: 체크포인트를 차례로 들르며 최근접 기록을 남기고, 출구 구역에 서세요.

    return 0;
}
