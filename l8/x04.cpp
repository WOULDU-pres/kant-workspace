// X04 프레임 누수: new와 unique_ptr
// 목표: 창고 순찰 지점을 차례로 돌며, 지점마다 제자리에서 45도씩 돌면서 카메라 프레임 8장을 찍습니다.
//       최근 3장만 보관하고, 지점마다 그 3장의 평균 밝기를 kant::record("brightness", ...)로 남깁니다.
// 쓸 API: bot.capture()   카메라 프레임 한 장(kant::Frame, 640 × 480 × 3 바이트, 약 0.9 MB)
//         frame.pixels()  픽셀 바이트 목록, frame.bytes() 바이트 수
//         bot.go_to(x, y), bot.turn(도), kant::record(이름, 값)
// 고칠 곳: TODO 한 곳. 지금은 프레임을 지우지 않아 메모리 한도(20 MB)를 넘고 프로그램이 순찰 중간에 강제로 끝납니다.
// 저장한 뒤 노트북에서 lab.cpp("X04")를 실행하세요.
#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>

#include "kant/robot.hpp"

// 프레임 한 장의 평균 밝기(0~255)
double mean_brightness(const kant::Frame& frame) {
    double sum = 0.0;
    for (std::uint8_t v : frame.pixels()) {
        sum += v;
    }
    return sum / frame.bytes();
}

int main() {
    kant::Robot bot;
    std::vector<kant::Point> checkpoints = bot.task().points("checkpoints");   // 순찰 지점

    // TODO: 아래 recent는 new로 만든 프레임의 주소(kant::Frame*)를 보관합니다. 3장이 넘으면 가장 오래된 주소를
    //       목록에서 빼기만 하고 그 프레임은 지우지 않아서, 프레임이 힙에 계속 쌓입니다.
    //       누수가 없게 고치세요. 프로그램이 끝날 때 남은 프레임도 0장이어야 합니다.
    std::vector<kant::Frame*> recent;                       // 최근 프레임(최대 3장)

    for (const kant::Point& p : checkpoints) {
        bot.go_to(p.x, p.y);
        for (int shot = 0; shot < 8; shot++) {              // 45도씩 8장이면 한 바퀴
            kant::Frame* frame = new kant::Frame(bot.capture());   // 힙에 프레임을 만든다
            recent.push_back(frame);
            if (recent.size() > 3) {
                recent.erase(recent.begin());               // 가장 오래된 주소를 목록에서 뺀다
            }
            bot.turn(45);
        }
        double sum = 0.0;
        for (kant::Frame* frame : recent) {
            sum += mean_brightness(*frame);
        }
        double brightness = sum / recent.size();             // 최근 3장의 평균 밝기
        kant::record("brightness", brightness);
        std::cout << "지점 (" << p.x << ", " << p.y << ") 밝기 " << brightness << std::endl;
    }
    return 0;
}
