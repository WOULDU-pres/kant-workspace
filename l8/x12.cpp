// X12 서빙 로봇: 종합
//
// 목표: 주문(orders)마다 주방 패스의 요리를 집어, 주문한 테이블의 서빙 자리에 내려놓습니다. 로봇은 한 번에 요리 하나만 듭니다.
//   tables 표  행마다 table(T1~T12), x, y(테이블 동쪽의 서빙 자리)
//   dishes 표  행마다 dish(요리 ID), x, y(주방 패스 위 자리)
//   orders 표  행마다 order(주문 번호), table, dish
//   표 내용은 실행할 때마다 바뀝니다.
//
// 꼭 알아 둘 것
//   - bot.go_to(x, y)는 도착하면 true, 길에 사람이 있어 멈추면 false를 돌려줍니다.
//   - 홀의 주방 쪽 통로를 직원이 오갑니다. 직원은 로봇이 자기 길에 서 있으면 기다립니다.
//     로봇도 기다리기만 하면 서로 기다리다 끝나지 않습니다. 한 걸음 물러서(bot.forward(-0.1)처럼) 길을 비켜 준 뒤 다시 가세요.
//   - std::unique_ptr<kant::Box> dish = bot.pick();   집은 요리의 소유권은 dish에 있습니다.
//     bot.drop(std::move(dish))로 넘기지 않고 dish가 소멸하면, 요리가 그 자리에 떨어지고 '잃어버린 요리'가 됩니다.
//
// 쓰면 좋은 것: 표를 '이름 → 좌표'로 바꾸는 std::unordered_map, 참조로 넘기는 kant::Robot&,
//   요리 소유권을 넘기는 std::move, 행동을 나누는 함수나 클래스, 같은 일을 여러 타입에 쓰는 템플릿.
// 별: 걸린 시간이 짧을수록 많고, 별 3개는 소스에 new가 없어야 합니다(std::make_unique, 값, 참조로).
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "kant/robot.hpp"

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();

    for (const auto& row : task.rows("orders")) {
        std::cout << "주문 " << row.at("order") << ": " << row.at("table") << "에 " << row.at("dish") << std::endl;
    }

    // TODO: 주문마다 요리를 집어 테이블에 서빙하세요.

    return 0;
}
