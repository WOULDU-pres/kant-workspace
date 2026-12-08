// X07 행동 클래스: 상속, virtual, override
//
// 목표: task의 계획표(plan)를 한 줄씩 행동 객체로 만들고, 차례로 실행해 가방을 객실 문 앞에 내려놓습니다.
//   계획표 한 줄이 행동 하나입니다. op가
//     forward → 앞으로 value m      turn → 제자리에서 value도 회전(반시계가 +)
//     goto    → 좌표 (x, y)로 이동   pick → 가방 집기      drop → 가방 내려놓기
//   계획표는 실행할 때마다 바뀝니다. 노트북 문제 카드와 아래 출력으로 이번 계획표를 확인하세요.
// 쓸 API: bot.forward(m), bot.turn(도), bot.go_to(x, y), bot.pick(), bot.drop(std::move(상자))
//
// 지금 그대로 실행하면 로봇이 움직이지 않습니다. 모든 행동이 부모 Step의 run으로 가기 때문입니다.
// TODO 1~3을 채우고 저장한 뒤, 노트북에서 lab.cpp("X07")를 실행하세요.
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "kant/robot.hpp"

// 집은 가방을 담아 두는 손. Pick이 넣고 Drop이 꺼내 갑니다.
struct Hand {
    std::unique_ptr<kant::Box> box;
};

// ---------- 부모 클래스: 행동 하나 ----------
class Step {
public:
    virtual ~Step() = default;   // 가상 소멸자: 부모 포인터로 자식 객체를 지울 때 자식 소멸자까지 불립니다(X08에서 다룹니다)

    // TODO 1: 이 함수 앞에 virtual을 붙이세요.
    //   virtual이 없으면 부모 포인터로 부른 s->run(...)이 늘 이 부모 함수로 옵니다(자식 함수로 가지 않습니다).
    //   매개변수 이름을 비워 둔 것은 쓰지 않는 매개변수 경고를 막으려는 것입니다.
    void run(kant::Robot&, Hand&) {
        std::cout << "(Step) 아무것도 하지 않습니다" << std::endl;
    }
};

// ---------- 자식 클래스: 다 써 있는 예 ----------
// Forward: 앞으로 meters만큼 갑니다(음수면 뒤로).
class Forward : public Step {
public:
    explicit Forward(double meters) : meters_(meters) {}   // 만들 때 거리를 받아 멤버에 저장합니다

    // 부모의 run을 자식에 맞게 다시 정의합니다(재정의). 이름, 매개변수가 부모와 똑같아야 합니다.
    // TODO 1: 부모에 virtual을 붙였으면 이 줄 끝 { 앞에 override를 붙이세요. 부모와 다르면 컴파일러가 빌드 오류로 알려 줍니다.
    void run(kant::Robot& bot, Hand&) {
        bot.forward(meters_);
    }

private:
    double meters_;
};

// Pick: 0.25 m 안의 가방을 집어 손(hand)에 담습니다.
class Pick : public Step {
public:
    void run(kant::Robot& bot, Hand& hand) {   // TODO 1: override
        hand.box = bot.pick();
        std::cout << hand.box->id() << " 가방을 집었습니다" << std::endl;
    }
};

// ---------- 자식 클래스: TODO 2 ----------
// Turn: 제자리에서 degrees도 돕니다(반시계가 +, 시계 방향이 -).
class Turn : public Step {
public:
    explicit Turn(double degrees) : degrees_(degrees) {}

    void run(kant::Robot& bot, Hand&) {        // TODO 1: override
        // TODO 2: bot.turn으로 degrees_도 돕니다.
    }

private:
    double degrees_;
};

// GoTo: 벽을 피하는 길을 찾아 (x, y)까지 갑니다.
class GoTo : public Step {
public:
    GoTo(double x, double y) : x_(x), y_(y) {}

    void run(kant::Robot& bot, Hand&) {        // TODO 1: override
        // TODO 2: bot.go_to로 (x_, y_)까지 갑니다.
    }

private:
    double x_, y_;
};

// Drop: 손에 든 가방을 내려놓습니다. 가방의 소유권을 bot.drop에 넘깁니다.
class Drop : public Step {
public:
    void run(kant::Robot& bot, Hand& hand) {   // TODO 1: override
        // TODO 2: bot.drop(std::move(hand.box))로 내려놓고, 돌려받은 배송지 ID를 출력합니다.
    }
};

// ---------- 계획표 한 줄 → 행동 객체 ----------
// row 예: {"op": "forward", "value": "0.9"}, {"op": "goto", "x": "6", "y": "3.8"}, {"op": "pick"}
// 돌려주는 타입은 부모 포인터(std::unique_ptr<Step>)이고, 그 안에 자식 객체가 들어 있습니다.
std::unique_ptr<Step> make_step(const std::map<std::string, std::string>& row) {
    const std::string& op = row.at("op");
    if (op == "forward") {
        return std::make_unique<Forward>(std::stod(row.at("value")));   // std::stod: 문자열 "0.9" → 숫자 0.9
    }
    if (op == "pick") {
        return std::make_unique<Pick>();
    }
    // TODO 3: op가 "turn", "goto", "drop"일 때 알맞은 자식 객체를 만들어 돌려주세요.
    //         turn은 row.at("value"), goto는 row.at("x")와 row.at("y")를 숫자로 바꿔 넘깁니다.
    std::cout << "아직 만들지 않은 행동: " << op << std::endl;
    return std::make_unique<Step>();           // 부모 객체(아무것도 하지 않는 행동)
}

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();

    // 1) 계획표를 행동 객체 목록으로 만듭니다. 목록 하나에 서로 다른 자식 객체가 함께 들어갑니다.
    std::vector<std::unique_ptr<Step>> steps;
    for (const auto& row : task.rows("plan")) {
        steps.push_back(make_step(row));
    }
    std::cout << "행동 " << steps.size() << "개, 가방 " << task.str("bag_id") << " → 객실 " << task.str("room_id")
              << std::endl;

    // 2) 차례로 실행합니다. s는 부모 포인터라서, 부모 run에 virtual이 있어야 자식의 run이 불립니다.
    Hand hand;
    for (auto& s : steps) {
        s->run(bot, hand);
    }
    return 0;
}   // hand, steps, bot 순서로 소멸합니다(만든 순서의 반대)
