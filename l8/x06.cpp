// X06 상자 소유권: unique_ptr과 std::move
// 목표: 세탁실 선반 앞 상자를 하나씩 집어 상자 라벨에 적힌 배송지에 내려놓습니다. 로봇은 한 번에 하나만 듭니다.
// 쓸 API: std::unique_ptr<kant::Box> box = bot.pick();   상자를 집고 그 소유권을 box가 가진다(복사할 수 없다)
//         box->id(), box->destination()                 상자 ID, 배송지 ID(W, D, K, B, E)
//         bot.drop(std::move(box))                       소유권을 넘기며 내려놓는다. 넘긴 뒤 box는 nullptr
//         bot.task().point("W")                          배송지 W의 좌표
// 고칠 곳: TODO 1, TODO 2. 지금은 빌드가 되지 않습니다. 빌드 칸의 오류를 읽고 고치세요.
// 저장한 뒤 노트북에서 lab.cpp("X06")를 실행하세요.
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "kant/robot.hpp"

// 상자를 배송지로 옮겨 내려놓는다. 매개변수 box로 상자의 소유권을 넘겨받는다
void deliver(kant::Robot& bot, std::unique_ptr<kant::Box> box) {
    kant::Point to = bot.task().point(box->destination());   // 라벨에 적힌 배송지의 좌표
    bot.go_to(to.x, to.y);
    // TODO 2: 상자의 소유권을 bot.drop에 넘긴다(지금은 복사하려다 빌드 오류가 난다)
    std::string zone = bot.drop(box);
    std::cout << zone << "에 내려놓았습니다" << std::endl;
}

int main() {
    kant::Robot bot;
    std::vector<kant::Point> shelf = bot.task().points("boxes");   // 선반 앞 상자 자리

    for (const kant::Point& p : shelf) {
        bot.go_to(p.x, p.y);
        std::unique_ptr<kant::Box> box = bot.pick();                // 이제 이 상자의 주인은 box
        std::cout << box->id() << " 상자를 집었습니다. 배송지 " << box->destination() << std::endl;
        // TODO 1: 상자의 소유권을 deliver에 넘긴다(지금은 복사하려다 빌드 오류가 난다)
        deliver(bot, box);
    }
    return 0;
}
