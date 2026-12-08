// X08 센서 묶음: 순수 가상 함수와 가상 소멸자
//
// 목표: 정리 로봇이 그림책을 들고 task의 경로점(route)을 차례로 지나, 마지막 경로점인 장난감 상자에 내려놓습니다.
//   복도에 사람이 나와 있습니다. 0.1초마다 센서 묶음(LiDAR, 카메라)으로 위험을 확인하고,
//   위험하면 그 자리에서 기다렸다가 위험이 사라지면 다시 갑니다.
// 쓸 API: bot.lidar().front(), bot.camera()(tag.kind, tag.distance, tag.bearing), bot.wait(0.1), kant::Port
//
// 지금 그대로 실행하면 카메라가 사람을 보지 못하고, 위험을 알아도 멈추지 않아 사람과 부딪힙니다.
// 프로그램이 끝날 때 센서 연결(kant::Port)도 닫히지 않습니다.
// TODO 1~3을 채우고 저장한 뒤, 노트북에서 lab.cpp("X08")를 실행하세요.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "kant/robot.hpp"

// ---------- 부모 클래스: 센서 하나 ----------
// = 0이 붙은 함수(순수 가상 함수)가 있으면 추상 클래스입니다. Sensor 객체는 직접 만들 수 없고,
// 자식 클래스가 = 0인 함수를 모두 정의해야 그 자식 객체를 만들 수 있습니다.
class Sensor {
public:
    // TODO 3: 이 소멸자 앞에 virtual을 붙이세요.
    //   virtual이 없으면 부모 포인터(std::unique_ptr<Sensor>)로 지울 때 이 부모 소멸자만 불리고 자식 소멸자는 불리지 않아,
    //   자식의 멤버 port_(장치 연결)가 닫히지 않습니다. 정의되지 않은 동작이라 컴파일러마다 다르게 드러납니다.
    //   g++(WSL)는 경고 없이 빌드되고 프로그램이 끝날 때 연결만 열린 채 남습니다.
    //   Mac(clang)은 빌드 칸에 non-virtual destructor 경고를 내고, 프로그램이 끝날 때 크래시(SIGTRAP)로 멈출 수 있습니다.
    ~Sensor() {}
    virtual bool danger(kant::Robot& bot) = 0;     // 위험하면 true
    virtual std::string name() const = 0;          // 센서 이름(출력용)
};

// LiDAR: 정면 ±5도 안에 0.25 m보다 가까운 것이 있으면 위험
class LidarSensor : public Sensor {
public:
    LidarSensor() : port_("lidar") {}              // 만들 때 LiDAR 연결을 엽니다. port_가 소멸하면 닫힙니다
    bool danger(kant::Robot& bot) override {
        return bot.lidar().front() < 0.25;         // front(): 정면 ±5도 안에서 가장 가까운 거리(m)
    }
    std::string name() const override { return "LiDAR"; }

private:
    kant::Port port_;
};

// 카메라: 사람이 가까이, 정면 쪽에 보이면 위험
class CameraSensor : public Sensor {
public:
    CameraSensor() : port_("camera") {}
    bool danger(kant::Robot& bot) override {
        // TODO 1: bot.camera()가 돌려준 표식(kant::Tag)마다 확인해서, 하나라도
        //         kind가 "person"이고 distance가 1.0 m보다 작고 bearing이 -30~30도 안이면 true를 돌려주세요.
        //         예: for (const kant::Tag& tag : bot.camera()) { ... }
        return false;
    }
    std::string name() const override { return "카메라"; }

private:
    kant::Port port_;
};

// ---------- 주행(다 써 있음) ----------
const double SPEED = 0.15;       // 직진 속도(m/s). 바퀴 한도는 0.22
const double PI = 3.14159265358979;

// target 쪽으로 0.1초만 움직입니다. 이미 5 cm 안이면 움직이지 않고 true를 돌려줍니다.
// 움직이라고 했는데 로봇이 그대로면(부딪혀 멈춤) kant::SimError를 던집니다.
bool step_toward(kant::Robot& bot, kant::Point target) {
    kant::Pose p = bot.odometry();
    double dx = target.x - p.x, dy = target.y - p.y;
    double dist = std::hypot(dx, dy);
    if (dist < 0.05) return true;
    double err = std::atan2(dy, dx) * 180.0 / PI - p.yaw;     // 목표 방향과 지금 방향의 차(도)
    while (err > 180) err -= 360;
    while (err < -180) err += 360;
    if (std::abs(err) > 10) {                                  // 많이 틀어졌으면 제자리에서 돈다
        double s = err > 0 ? 0.1 : -0.1;
        bot.drive(-s, s, 0.1);
    } else {                                                   // 거의 맞으면 조금씩 고치며 앞으로
        double v = std::min(SPEED, dist / 0.3);
        double k = err * 0.004;
        double left = std::max(-0.22, std::min(0.22, v - k));   // 바퀴 한도 ±0.22 m/s 안으로
        double right = std::max(-0.22, std::min(0.22, v + k));
        bot.drive(left, right, 0.1);
    }
    kant::Pose q = bot.odometry();
    if (std::abs(q.x - p.x) + std::abs(q.y - p.y) < 1e-4 && std::abs(q.yaw - p.yaw) < 0.01)
        throw kant::SimError("로봇이 움직이지 않습니다. 벽이나 사람과 부딪혔습니다.");
    return false;
}

int main() {
    kant::Robot bot;
    const kant::Task& task = bot.task();
    std::vector<kant::Point> route = task.points("route");

    // 센서 묶음: 서로 다른 자식 객체를 부모 포인터 목록 하나에 담습니다
    std::vector<std::unique_ptr<Sensor>> sensors;
    sensors.push_back(std::make_unique<LidarSensor>());
    sensors.push_back(std::make_unique<CameraSensor>());

    std::unique_ptr<kant::Box> book = bot.pick();             // 출발 자리의 그림책
    std::cout << book->id() << " 그림책을 들고 출발합니다" << std::endl;

    bool waiting = false;                                       // 지금 기다리는 중인가(출력용)
    for (const kant::Point& target : route) {
        bool arrived = false;
        while (!arrived) {
            // 1) 센서마다 위험을 확인합니다. s->danger(bot)는 가상 함수라서 자식(LiDAR, 카메라)의 함수가 불립니다
            std::string who;                                    // 위험을 알린 센서 이름
            for (const auto& s : sensors) {
                if (s->danger(bot)) who = s->name();
            }
            bool danger = !who.empty();
            if (danger != waiting) {
                std::cout << (danger ? "위험: " + who : std::string("위험 없음")) << std::endl;
                waiting = danger;
            }

            // TODO 2: danger가 true면 bot.wait(0.1)로 0.1초 기다리고 continue로 while 처음으로 돌아가세요.
            //         기다리는 동안 사람이 비키면 다음 확인에서 danger가 false가 되어 다시 갑니다.

            // 2) 위험이 없으면 목표 쪽으로 0.1초 갑니다
            arrived = step_toward(bot, target);
        }
    }
    std::string zone = bot.drop(std::move(book));
    std::cout << zone << "에 내려놓았습니다" << std::endl;
    return 0;
}   // sensors가 소멸하며 센서 객체마다 소멸자가 불립니다
