// X10 객실 배송: unordered_map, set, map
//
// 목표: 주문(orders)마다 물건을 집어 그 객실의 배달 자리에 내려놓습니다. 로봇은 한 번에 물건 하나만 듭니다.
//   rooms 표   행마다 room(방 번호), x, y(객실 안 배달 자리)
//   items 표   행마다 item(물건 ID), x, y(선반 자리. 린넨실이나 직원실)
//   orders 표  행마다 order(주문 번호), room, item. 같은 객실이 두 번 나올 수 있습니다.
//   표 내용은 실행할 때마다 바뀝니다.
//
// 꼭 할 것
//   1) 주문마다: 물건 자리로 bot.go_to → bot.pick() → 객실 배달 자리로 bot.go_to → bot.drop(std::move(물건))
//   2) 배송이 다 끝나면, 다녀간 객실을 방 번호 순으로 중복 없이 하나씩 기록합니다:  kant::record_text("visited", 방);
//   3) 이어서 보고서를 출력합니다. 첫 줄은 "보고서", 그다음 객실마다 한 줄 "방 번호 개수개"(방 번호 순)
//        보고서
//        701 1개
//        706 2개
// 쓸 것: std::unordered_map<std::string, kant::Point>(방 번호, 물건 ID → 좌표), std::set<std::string>(다녀간 방),
//        std::map<std::string, int>(방별 개수, 방 번호 순으로 정렬됨)
//   std::unordered_map<std::string, kant::Point> room_xy;
//   room_xy["701"] = {2.0, 2.6};                    // 넣기
//   kant::Point p = room_xy.at("701");              // 찾기(없는 키면 std::out_of_range)
//   std::set<std::string> seen;  seen.insert("706");  seen.insert("701");  seen.insert("706");   // {"701", "706"}
//   std::map<std::string, int> count;  count["706"] += 1;                // 없던 키는 0에서 시작
//   for (const auto& [room, n] : count) { ... }                          // 키 순서(방 번호 순)로 돈다
// 별: 걸린 시간이 짧을수록 많습니다. 주문 순서를 바꿔도 됩니다.
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "kant/robot.hpp"

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();

    // 표 읽기: rows는 행마다 {열 이름: 문자열}인 std::map의 목록입니다. 숫자는 std::stod로 바꿉니다
    for (const auto& row : task.rows("rooms")) {
        std::cout << "객실 " << row.at("room") << " (" << std::stod(row.at("x")) << ", " << std::stod(row.at("y")) << ")"
                  << std::endl;
    }
    for (const auto& row : task.rows("orders")) {
        std::cout << "주문 " << row.at("order") << ": " << row.at("room") << "호에 " << row.at("item") << std::endl;
    }

    // TODO: 방 번호와 물건 ID로 좌표를 찾는 unordered_map을 만들고, 주문을 배송한 뒤 visited 기록과 보고서를 내세요.

    return 0;
}
