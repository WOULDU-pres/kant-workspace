// X03 표식 찾기: 포인터와 nullptr
// 목표: 관찰 지점을 차례로 가서 제자리에서 30도씩 돌며 카메라로 찾을 표식(task "target")을 찾고,
//       찾으면 표식 0.35 m 앞까지 다가가 멈춥니다. 표식이 있는 방은 실행할 때마다 바뀝니다.
// 쓸 API: bot.camera()   지금 보이는 표식 목록(std::vector<kant::Tag>)
//                        tag.id 표식 ID, tag.distance 거리(m), tag.bearing 방향(도, 왼쪽이 +)
//         bot.go_to(x, y), bot.turn(도), bot.forward(m)
// 고칠 곳: TODO 1(find_tag 몸통), TODO 2(표식이 안 보일 때)
// 저장한 뒤 노트북에서 lab.cpp("X03")를 실행하세요.
#include <iostream>
#include <string>
#include <vector>

#include "kant/robot.hpp"

// tags 가운데 ID가 id인 표식의 주소를 돌려준다. 없으면 nullptr을 돌려준다
const kant::Tag* find_tag(const std::vector<kant::Tag>& tags, const std::string& id) {
    // TODO 1: for (const kant::Tag& tag : tags)로 하나씩 보며 tag.id == id이면 그 주소 &tag를 돌려준다
    //         끝까지 없으면 nullptr을 돌려준다
    return nullptr;
}

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();
    std::string target = task.str("target");                  // 찾을 표식 ID
    std::vector<kant::Point> points = task.points("points");  // 관찰 지점 3곳

    for (const kant::Point& p : points) {
        bot.go_to(p.x, p.y);
        std::cout << "관찰 지점 (" << p.x << ", " << p.y << ")" << std::endl;
        for (int look = 0; look < 12; look++) {               // 30도씩 12번 보면 한 바퀴
            std::vector<kant::Tag> tags = bot.camera();
            const kant::Tag* t = find_tag(tags, target);      // 찾으면 표식의 주소, 없으면 nullptr
            // TODO 2: t가 nullptr이면 bot.turn(30)으로 30도 돌고 continue로 다시 본다
            std::cout << target << " 발견: " << t->distance << " m, " << t->bearing << "도" << std::endl;
            bot.turn(t->bearing);                              // 표식 쪽으로 돌고
            bot.forward(t->distance - 0.35);                   // 표식 0.35 m 앞까지 간다
            return 0;
        }
        std::cout << "이 지점에서는 보이지 않습니다" << std::endl;
    }
    std::cout << "세 지점에서 모두 찾지 못했습니다" << std::endl;
    return 0;
}
