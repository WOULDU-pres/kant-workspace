// Y02 좌표 기반 후진 주차
// y02.hpp와 y02_math.cpp의 TODO를 완성한 뒤,
// 노트북에서 lab.cpp("Y02")를 실행하세요.
// 이 파일은 고치지 않습니다.

#include <iostream>

#include "kant/robot.hpp"
#include "y02.hpp"


int main() {
    kant::Robot bot;

    // 게임의 입력값을 읽는다.
    // const와 &의 자세한 문법은 8강에서 배운다.
    const kant::Task& task = bot.task();

    double start_x = task.num("start_x_cm");
    double start_y = task.num("start_y_cm");
    double corner_x = task.num("corner_x_cm");
    double dock_y = task.num("dock_y_cm");

    double initial_yaw = task.num("initial_yaw_deg");
    double reverse_yaw = task.num("reverse_yaw_deg");
    double dock_yaw = task.num("dock_yaw_deg");

    double move_mps = task.num("move_mps");
    double turn_dps = task.num("turn_dps");


    // 1. 이동 거리와 회전 각도를 계산한다.

    // S -> B : 동쪽으로 직진
    double dx_m = axis_move_m(start_x, corner_x);

    // B -> D : 북쪽을 바라본 상태에서 후진
    // S와 B의 y 좌표는 같으므로 start_y를 사용한다.
    double dy_m = axis_move_m(start_y, dock_y);

    // 동쪽 -> 북쪽
    double turn1_deg =
        turn_delta_deg(initial_yaw, reverse_yaw);

    // 북쪽 -> 동쪽
    double turn2_deg =
        turn_delta_deg(reverse_yaw, dock_yaw);


    // 2. 계산 결과를 판정에 전달한다.
    kant::record("dx_m", dx_m);
    kant::record("dy_m", dy_m);
    kant::record("turn1_deg", turn1_deg);
    kant::record("turn2_deg", turn2_deg);


    // 3. 잘못된 계산으로 지나치게 멀리 이동하거나
    // 과도하게 회전하는 것을 방지한다.
    //
    // if (조건) { ... } : 조건이 참일 때 실행
    // && : 모든 조건이 참이어야 함(Python의 and)
    // !  : 참과 거짓을 반대로 바꿈(Python의 not)

    if (!(dx_m > 0.0 && dx_m <= 2.0 &&
          dy_m < 0.0 && dy_m >= -1.5)) {

        std::cout << "이동 거리를 확인하세요."
                  << std::endl;

        std::cout << "cm를 m로 변환했나요?"
                  << std::endl;

        return 0;
    }

    if (!(turn1_deg > 0.0 && turn1_deg <= 180.0 &&
          turn2_deg < 0.0 && turn2_deg >= -180.0)) {

        std::cout << "회전 각도의 부호를 확인하세요."
                  << std::endl;

        return 0;
    }


    // 4. 계산 결과를 출력한다.
    std::cout << "전진 거리: "
              << dx_m << " m" << std::endl;

    std::cout << "첫 번째 회전: "
              << turn1_deg << "도" << std::endl;

    std::cout << "후진 거리: "
              << dy_m << " m" << std::endl;

    std::cout << "두 번째 회전: "
              << turn2_deg << "도" << std::endl;


    // 5. 실제 로봇을 움직인다.
    // auto는 자료형을 자동으로 정한다.
    auto start = bot.odometry();

    std::cout << "1. B 지점으로 전진"
              << std::endl;

    bot.forward(dx_m, move_mps);
    auto b = bot.odometry();


    std::cout << "2. 첫 번째 회전"
              << std::endl;

    bot.turn(turn1_deg, turn_dps);
    auto b_turn = bot.odometry();


    std::cout << "3. D 지점으로 후진"
              << std::endl;

    bot.forward(dy_m, move_mps);
    auto d = bot.odometry();


    std::cout << "4. 주차 방향 맞추기"
              << std::endl;

    bot.turn(turn2_deg, turn_dps);
    bot.stop();

    auto end = bot.odometry();


    // 6. 각 동작이 끝난 뒤의 위치와 방향을 기록한다.
    // 아래 코드는 판정용이므로 수정하지 않는다.

    kant::record("b_dx", b.x - start.x);
    kant::record("b_dy", b.y - start.y);
    kant::record("b_yaw", b.yaw - start.yaw);

    kant::record("b_turn_dx", b_turn.x - start.x);
    kant::record("b_turn_dy", b_turn.y - start.y);
    kant::record("b_turn_yaw", b_turn.yaw - start.yaw);

    kant::record("d_dx", d.x - start.x);
    kant::record("d_dy", d.y - start.y);
    kant::record("d_yaw", d.yaw - start.yaw);

    kant::record("end_dx", end.x - start.x);
    kant::record("end_dy", end.y - start.y);
    kant::record("end_yaw", end.yaw - start.yaw);

    std::cout << "주차 완료!" << std::endl;

    return 0;
}
