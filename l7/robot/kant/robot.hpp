#pragma once
// kant/robot.hpp · KANT 8강 C++ 실습 로봇 헤더
//
// 노트북 셀 lab.cpp("X01")가 x01.cpp를 빌드하고 실행하면, 이 헤더가 3D 화면의 TurtleBot과 연결합니다.
// 터미널에서 ./build/x01을 직접 실행하면 안내 한 줄만 출력하고 끝납니다.
//
//   kant::Robot bot;                         // 로봇과 연결. main의 }에서 소멸하며 바퀴를 멈춘다
//   const kant::Task& task = bot.task();     // 이번 게임의 입력값
//   bot.drive(0.15, 0.15, 2.0);              // 왼쪽, 오른쪽 바퀴 0.15 m/s로 2초 가고 선다
//   kant::Scan scan = bot.lidar();           // LiDAR 거리 360개
//   std::unique_ptr<kant::Box> box = bot.pick();
//   bot.drop(std::move(box));                // 상자의 소유권을 넘기고 내려놓는다
//
// 단위: 거리 m, 속도 m/s, 시간 초(0.1초 단위), 각도 도(degree, 반시계 방향이 +)
// 시뮬레이터는 Scan, Frame, Box, Port의 생성, 복사, 이동, 소멸을 세어 3D 화면과 판정에 보입니다.
// C++17 표준 라이브러리와 POSIX(unistd.h)만 씁니다.

#include <cerrno>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <unistd.h>

namespace kant {

constexpr int PROTOCOL = 2;   // 시뮬레이터와 주고받는 약속의 판. kantlab과 다르면 update.sh로 업데이트한다

// ---------- 오류 ----------
// 시뮬레이터가 거절한 명령: 시간이 0.1초 단위가 아님, 집을 상자가 없음, 시간 한도 등
class SimError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// 센서가 응답하지 않음(게임에 따라 정해진 시각부터 센서가 멈춘다)
class SensorError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// ---------- 값 ----------
struct Pose  { double x, y, yaw; };                                   // 위치(m)와 방향(도)
struct Point { double x, y; };                                        // 좌표(m)
struct Tag   { std::string id, kind; double distance, bearing; };     // 카메라 표식: 거리(m), 방향(도, 왼쪽이 +)
struct Imu   { double yaw, gyro_z; };                                 // 방향(도), 회전 속도(도/초)

namespace detail { struct Link; struct Reply; }

// ---------- 게임 입력 ----------
class Task {
public:
    double num(const std::string& key) const;                         // 숫자 하나
    int integer(const std::string& key) const;                        // 정수 하나
    std::vector<double> nums(const std::string& key) const;           // 숫자 목록
    std::string str(const std::string& key) const;                   // 글자 하나(ID, 이름)
    std::vector<std::string> strs(const std::string& key) const;     // 글자 목록
    Point point(const std::string& key) const;                        // 좌표 하나
    std::vector<Point> points(const std::string& key) const;          // 좌표 목록
    std::vector<std::map<std::string, std::string>> rows(const std::string& key) const;   // 표: 행마다 {열 이름: 값}
    bool has(const std::string& key) const;                           // 그 키가 있으면 true

private:
    friend struct detail::Link;
    const std::vector<std::string>& get(const std::string& key, const std::string& kind) const;
    std::map<std::string, std::pair<std::string, std::vector<std::string>>> items_;   // 키 → (형식, 값)
    std::map<std::string, std::vector<std::map<std::string, std::string>>> rows_;
};

// ---------- LiDAR 스캔 ----------
// scan[i]는 정면에서 반시계로 i도 방향의 거리(m). 아무것도 닿지 않으면 inf.
// 복사하면 360개(2880바이트)를 통째로 복사합니다. 시뮬레이터가 복사 횟수를 셉니다.
class Scan {
public:
    Scan();                                          // 빈 스캔(0개). 나중에 bot.lidar()를 대입한다
    std::size_t size() const { return ranges_.size(); }
    double operator[](std::size_t i) const;          // i가 범위 밖이면 std::out_of_range
    const std::vector<double>& ranges() const { return ranges_; }
    double front() const;                            // 정면 ±5도 안에서 가장 가까운 거리

    Scan(const Scan& other);                         // 복사(셉니다)
    Scan& operator=(const Scan& other);
    Scan(Scan&& other) noexcept;                     // 이동(데이터를 옮기기만 한다)
    Scan& operator=(Scan&& other) noexcept;
    ~Scan();

private:
    friend class Robot;
    explicit Scan(std::vector<double> ranges);
    std::vector<double> ranges_;
    long serial_;
};

// ---------- 카메라 프레임 ----------
// 가로 × 세로 × 3(RGB) 바이트를 실제로 잡습니다. 640 × 480이면 약 0.9 MB.
// 픽셀은 찍은 순간 로봇 카메라에 보이는 장면입니다. pixels()[(y * width() + x) * 3 + c], c는 0 빨강, 1 초록, 2 파랑.
// new로 만들면 heap, 지역 변수면 auto로 기록합니다. delete하지 않은 프레임은 누수로 셉니다.
class Frame {
public:
    int width() const { return width_; }
    int height() const { return height_; }
    std::size_t bytes() const { return pixels_.size(); }
    const std::vector<std::uint8_t>& pixels() const { return pixels_; }

    Frame(const Frame& other);
    Frame& operator=(const Frame& other);
    Frame(Frame&& other) noexcept;
    Frame& operator=(Frame&& other) noexcept;
    ~Frame();
    static void* operator new(std::size_t size);     // new Frame(...)을 heap으로 기록하려고 둔다
    static void operator delete(void* p) noexcept;

private:
    friend class Robot;
    Frame(int width, int height, const detail::Reply& image);
    std::vector<std::uint8_t> pixels_;
    int width_ = 0, height_ = 0;
    long serial_;
    bool heap_;
};

// ---------- 집은 상자 ----------
// 실제 물건이라 복사할 수 없습니다(복사하면 컴파일 오류).
// drop으로 넘기지 않고 소멸하면(소유권을 잃으면) 상자가 그 자리에 떨어지고 판정에 남습니다.
class Box {
public:
    const std::string& id() const { return id_; }
    const std::string& color() const { return color_; }
    const std::string& destination() const { return to_; }   // 배송지 ID(정해지지 않았으면 "")
    double weight() const { return weight_; }                  // kg
    Box(const Box&) = delete;
    Box& operator=(const Box&) = delete;
    ~Box();

private:
    friend class Robot;
    Box(std::string id, std::string color, std::string to, double weight);
    std::string id_, color_, to_;
    double weight_;
    long serial_;
    bool dropped_ = false;
};

// ---------- 센서 연결 핸들(RAII) ----------
// 만들 때 장치를 열고, 소멸할 때 닫습니다. 센서 클래스의 멤버로 둡니다.
class Port {
public:
    explicit Port(const std::string& device);       // 예: kant::Port port("lidar");
    Port(const Port&) = delete;
    Port& operator=(const Port&) = delete;
    Port(Port&& other) noexcept;
    Port& operator=(Port&& other) noexcept;
    ~Port();
    const std::string& device() const { return device_; }
    bool is_open() const { return serial_ != 0; }

private:
    void close() noexcept;
    std::string device_;
    long serial_ = 0;
};

// ---------- 로봇 ----------
// 프로그램에 하나만 만듭니다. 복사할 수 없으니 함수에는 참조(kant::Robot&)로 넘깁니다.
class Robot {
public:
    Robot();                                          // 시뮬레이터와 연결하고 게임 입력을 받는다
    ~Robot();                                         // 소멸하면 바퀴를 멈춘다
    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;

    const Task& task() const;                         // 게임 입력

    // 움직이기
    void drive(double left, double right, double seconds);   // 두 바퀴 속도(m/s)로 seconds초. 끝나면 선다
    void wheels(double left, double right);           // 바퀴 속도만 정한다. 멈추라고 할 때까지 계속 돈다
    void wait(double seconds);                        // 시간을 흘린다(바퀴는 정한 속도대로 돈다)
    void stop();                                      // 두 바퀴를 멈춘다
    void forward(double meters, double speed = 0.15); // meters만큼 직진(음수면 후진)
    void turn(double degrees, double deg_per_sec = 90);   // 제자리 회전(반시계가 +)
    bool go_to(double x, double y);                   // 길을 찾아 (x, y)까지 간다. 도착하면 true

    // 읽기
    Pose odometry();                                  // encoder로 계산한 위치(x, y m, yaw 도)
    Scan lidar();                                     // LiDAR 360개
    std::vector<Tag> camera();                        // 카메라에 보이는 표식
    Imu imu();
    double time();                                    // 시뮬레이션 시각(초)
    Frame capture(int width = 640, int height = 480); // 카메라 프레임 한 장

    // 상자
    std::unique_ptr<Box> pick();                      // 0.25 m 안의 상자를 집는다. 없으면 SimError
    std::string drop(std::unique_ptr<Box> box);       // 상자를 넘겨받아 내려놓고 배송지 ID를 돌려준다("" = 배송지 밖)
};

// ---------- 계산 결과 남기기 ----------
// 판정이 이 값과 로봇의 실제 움직임을 비교합니다. 같은 이름으로 여러 번 부르면 차례로 쌓입니다.
void record(const std::string& name, double value);
void record(const std::string& name, const std::vector<double>& values);
void record_text(const std::string& name, const std::string& text);


// ===================================================================================
// 여기부터는 시뮬레이터와 주고받는 코드입니다. 실습에서는 읽지 않아도 됩니다.
// 요청 한 줄을 파이프(KANT_REQ_FD)에 쓰고 응답 한 줄(KANT_REP_FD)을 기다립니다.
// ===================================================================================
namespace detail {

struct Reply {
    std::string line;
    std::vector<std::string> w;                       // 공백으로 나눈 토큰. w[0]은 ok, pose, scan 같은 머리말
    double d(std::size_t i) const { return i < w.size() ? std::strtod(w[i].c_str(), nullptr) : 0.0; }
};

struct Link {
    int req = -1, rep = -1;
    bool open = false;
    std::string buf;
    Task task;
    int robots = 0;
    static void add(Task& t, const std::vector<std::string>& w) {
        if (w.size() >= 2) t.items_[w[1]] = {w[0], std::vector<std::string>(w.begin() + 2, w.end())};
    }
    static void add_row(Task& t, const std::string& key, const std::string& line) {
        std::map<std::string, std::string> row;
        std::size_t start = 0;
        while (start <= line.size()) {
            std::size_t comma = line.find(',', start);
            std::string cell = line.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
            std::size_t eq = cell.find('=');
            if (eq != std::string::npos) row[cell.substr(0, eq)] = cell.substr(eq + 1);
            if (comma == std::string::npos) break;
            start = comma + 1;
        }
        t.rows_[key].push_back(row);
    }
    static void add_table(Task& t, const std::string& key) { t.rows_[key]; }
};

inline Link& link() {
    static Link* l = new Link();      // 정적 객체가 모두 소멸한 뒤에도 bye를 보내야 해서 지우지 않는다
    return *l;
}

inline int alive = 0;                          // 살아 있는 Frame, Box, Port 수
inline thread_local void* new_place = nullptr; // Frame::operator new가 방금 내준 자리

inline long next_serial() noexcept {
    static long n = 0;
    return ++n;
}

inline std::string num(double v) {
    if (std::isnan(v)) return "nan";
    if (std::isinf(v)) return v > 0 ? "inf" : "-inf";
    char s[40];
    std::snprintf(s, sizeof s, "%.17g", v);
    return s;
}

inline std::string token(std::string s) {      // 요청 토큰에는 공백이 없어야 한다
    for (char& c : s)
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') c = '_';
    return s.empty() ? "-" : s;
}

inline std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && s[i] == ' ') ++i;
        std::size_t j = i;
        while (j < s.size() && s[j] != ' ') ++j;
        if (j > i) out.push_back(s.substr(i, j - i));
        i = j;
    }
    return out;
}

inline std::string task_name() {
    if (const char* t = std::getenv("KANT_TASK")) return t;
    const char* p = nullptr;
#if defined(__APPLE__)
    p = getprogname();
#elif defined(__GLIBC__)
    p = program_invocation_short_name;
#endif
    std::string name = p ? p : "X01";
    for (char& c : name)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return name;
}

inline void write_all(int fd, const std::string& s) {
    const char* p = s.data();
    std::size_t n = s.size();
    while (n > 0) {
        ssize_t k = ::write(fd, p, n);
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) std::_Exit(3);           // 시뮬레이터가 연결을 끊었다(노트북에서 멈춤)
        p += k;
        n -= static_cast<std::size_t>(k);
    }
}

inline std::string read_line() {
    Link& l = link();
    for (;;) {
        std::size_t nl = l.buf.find('\n');
        if (nl != std::string::npos) {
            std::string line = l.buf.substr(0, nl);
            l.buf.erase(0, nl + 1);
            return line;
        }
        char tmp[8192];
        ssize_t k = ::read(l.rep, tmp, sizeof tmp);
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) std::_Exit(3);
        l.buf.append(tmp, static_cast<std::size_t>(k));
    }
}

inline Reply raw(const std::string& line) {
    std::cout.flush();                        // 요청 전에 출력을 내보내야 노트북에 시각이 맞게 찍힌다
    std::cerr.flush();
    std::fflush(nullptr);
    write_all(link().req, line + "\n");
    Reply r;
    r.line = read_line();
    r.w = split(r.line);
    return r;
}

inline void connect() {
    Link& l = link();
    if (l.open) return;
    const char* a = std::getenv("KANT_REQ_FD");
    const char* b = std::getenv("KANT_REP_FD");
    if (!a || !b) {
        std::cout << "이 프로그램은 노트북에서 lab.cpp(\"" << task_name() << "\")로 실행합니다." << std::endl;
        std::_Exit(0);
    }
    l.req = std::atoi(a);
    l.rep = std::atoi(b);
    l.open = true;
    Reply r = raw("hello " + token(task_name()) + " " + std::to_string(PROTOCOL));
    if (r.w.empty() || r.w[0] != "task") {             // err <종류> <메시지>: 헤더 판이 다르다
        std::size_t at = r.line.find(' ', 4);
        std::cerr << (at == std::string::npos ? r.line : r.line.substr(at + 1)) << std::endl;
        std::_Exit(4);
    }
    int n = std::atoi(r.w.size() > 1 ? r.w[1].c_str() : "0");
    for (int i = 0; i < n; ++i) {
        std::vector<std::string> w = split(read_line());
        if (w.size() >= 3 && w[0] == "rows") {
            int k = std::atoi(w[2].c_str());
            Link::add_table(l.task, w[1]);
            for (int j = 0; j < k; ++j, ++i) Link::add_row(l.task, w[1], read_line());
        } else {
            Link::add(l.task, w);
        }
    }
}

inline Reply call(const std::string& line) {
    connect();
    Reply r = raw(line);
    if (!r.w.empty() && r.w[0] == "err") {
        std::string kind = r.w.size() > 1 ? r.w[1] : "SimError";
        std::size_t at = r.line.find(' ', 4);
        std::string msg = at == std::string::npos ? kind : r.line.substr(at + 1);
        if (kind == "SensorError") throw SensorError(msg);
        throw SimError(msg);
    }
    return r;
}

inline void quiet(const std::string& line) noexcept {     // 소멸자에서 부른다: 실패해도 예외를 내지 않는다
    try {
        call(line);
    } catch (...) {
    }
}

inline void mem(const char* op, const char* type, long serial, std::size_t bytes, bool heap, long from = 0) noexcept {
    try {
        std::string s = std::string("mem ") + op + " " + type + " " + std::to_string(serial) + " " +
                        std::to_string(bytes) + (heap ? " heap" : " auto");
        if (from) s += " " + std::to_string(from);
        call(s);
    } catch (...) {
    }
}

inline bool take_heap(const void* self) noexcept {
    bool heap = new_place == self;
    if (heap) new_place = nullptr;
    return heap;
}

struct AtEnd {                                    // main이 끝나고 정적 객체가 소멸할 때 bye를 보낸다
    ~AtEnd() {
        if (link().open) quiet("bye " + std::to_string(alive));
    }
};
inline AtEnd at_end;

}  // namespace detail

// ---------- Task ----------
inline const std::vector<std::string>& Task::get(const std::string& key, const std::string& kind) const {
    auto it = items_.find(key);
    if (it == items_.end()) {
        std::string keys;
        for (const auto& kv : items_) keys += (keys.empty() ? "" : ", ") + kv.first;
        for (const auto& kv : rows_) keys += (keys.empty() ? "" : ", ") + kv.first;
        throw SimError("task에 \"" + key + "\"가 없습니다. 있는 키: " + keys);
    }
    if (it->second.first != kind) {
        static const std::map<std::string, std::string> how = {
            {"num", "num"}, {"nums", "nums"}, {"str", "str"}, {"strs", "strs"}, {"pt", "point"}, {"pts", "points"}};
        throw SimError("task의 \"" + key + "\"는 task." + how.at(it->second.first) + "(\"" + key + "\")로 읽습니다.");
    }
    return it->second.second;
}
inline bool Task::has(const std::string& key) const { return items_.count(key) || rows_.count(key); }
inline double Task::num(const std::string& key) const { return std::strtod(get(key, "num").at(0).c_str(), nullptr); }
inline int Task::integer(const std::string& key) const { return static_cast<int>(std::lround(num(key))); }
inline std::string Task::str(const std::string& key) const { return get(key, "str").at(0); }
inline std::vector<std::string> Task::strs(const std::string& key) const { return get(key, "strs"); }
inline std::vector<double> Task::nums(const std::string& key) const {
    std::vector<double> out;
    for (const std::string& s : get(key, "nums")) out.push_back(std::strtod(s.c_str(), nullptr));
    return out;
}
inline Point Task::point(const std::string& key) const {
    const auto& v = get(key, "pt");
    return {std::strtod(v.at(0).c_str(), nullptr), std::strtod(v.at(1).c_str(), nullptr)};
}
inline std::vector<Point> Task::points(const std::string& key) const {
    std::vector<Point> out;
    for (const std::string& s : get(key, "pts")) {
        std::size_t c = s.find(',');
        out.push_back({std::strtod(s.substr(0, c).c_str(), nullptr), std::strtod(s.substr(c + 1).c_str(), nullptr)});
    }
    return out;
}
inline std::vector<std::map<std::string, std::string>> Task::rows(const std::string& key) const {
    auto it = rows_.find(key);
    if (it == rows_.end()) throw SimError("task에 표 \"" + key + "\"가 없습니다.");
    return it->second;
}

// ---------- Scan ----------
inline Scan::Scan() : serial_(detail::next_serial()) { detail::mem("new", "Scan", serial_, 0, false); }
inline Scan::Scan(std::vector<double> ranges) : ranges_(std::move(ranges)), serial_(detail::next_serial()) {
    detail::mem("new", "Scan", serial_, ranges_.size() * sizeof(double), false);
}
inline Scan::Scan(const Scan& other) : ranges_(other.ranges_), serial_(detail::next_serial()) {
    detail::mem("copy", "Scan", serial_, ranges_.size() * sizeof(double), false, other.serial_);
}
inline Scan& Scan::operator=(const Scan& other) {
    if (this != &other) {
        ranges_ = other.ranges_;
        detail::mem("copy", "Scan", serial_, ranges_.size() * sizeof(double), false, other.serial_);
    }
    return *this;
}
inline Scan::Scan(Scan&& other) noexcept : ranges_(std::move(other.ranges_)), serial_(detail::next_serial()) {
    detail::mem("move", "Scan", serial_, ranges_.size() * sizeof(double), false, other.serial_);
}
inline Scan& Scan::operator=(Scan&& other) noexcept {
    if (this != &other) {
        ranges_ = std::move(other.ranges_);
        other.ranges_.clear();
        detail::mem("move", "Scan", serial_, ranges_.size() * sizeof(double), false, other.serial_);
    }
    return *this;
}
inline Scan::~Scan() { detail::mem("del", "Scan", serial_, ranges_.size() * sizeof(double), false); }
inline double Scan::operator[](std::size_t i) const {
    if (i >= ranges_.size())
        throw std::out_of_range("Scan 인덱스 " + std::to_string(i) + "는 범위(0~" + std::to_string(ranges_.size()) +
                                "-1) 밖입니다.");
    return ranges_[i];
}
inline double Scan::front() const {
    double best = INFINITY;
    const long n = static_cast<long>(ranges_.size());
    for (long k = -5; k <= 5 && n > 0; ++k) {
        double d = ranges_[static_cast<std::size_t>((k + n) % n)];
        if (std::isfinite(d) && d < best) best = d;
    }
    return best;
}

// ---------- Frame ----------
inline void* Frame::operator new(std::size_t size) {
    void* p = ::operator new(size);
    detail::new_place = p;
    return p;
}
inline void Frame::operator delete(void* p) noexcept { ::operator delete(p); }
inline Frame::Frame(int width, int height, const detail::Reply& image)
    : pixels_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 3), width_(width), height_(height),
      serial_(detail::next_serial()), heap_(detail::take_heap(this)) {
    ++detail::alive;
    detail::mem("new", "Frame", serial_, pixels_.size(), heap_);
    // 응답 frame <gw> <gh> <r g b ...>: 작은 격자를 가장 가까운 칸으로 늘려 채운다(행을 한 번 만들고 복사)
    const int gw = image.w.size() > 2 ? std::atoi(image.w[1].c_str()) : 0;
    const int gh = image.w.size() > 2 ? std::atoi(image.w[2].c_str()) : 0;
    if (gw <= 0 || gh <= 0 || image.w.size() < 3 + static_cast<std::size_t>(gw) * gh * 3) return;
    std::vector<std::uint8_t> grid(static_cast<std::size_t>(gw) * gh * 3);
    for (std::size_t i = 0; i < grid.size(); ++i) grid[i] = static_cast<std::uint8_t>(std::atoi(image.w[3 + i].c_str()));
    const std::size_t row_bytes = static_cast<std::size_t>(width) * 3;
    std::vector<std::uint8_t> row(row_bytes);
    long long made = -1;
    for (int y = 0; y < height; ++y) {
        const long long sy = static_cast<long long>(y) * gh / height;
        if (sy != made) {
            for (int x = 0; x < width; ++x) {
                const long long sx = static_cast<long long>(x) * gw / width;
                const std::uint8_t* src = &grid[static_cast<std::size_t>((sy * gw + sx) * 3)];
                row[static_cast<std::size_t>(x) * 3] = src[0];
                row[static_cast<std::size_t>(x) * 3 + 1] = src[1];
                row[static_cast<std::size_t>(x) * 3 + 2] = src[2];
            }
            made = sy;
        }
        std::memcpy(&pixels_[static_cast<std::size_t>(y) * row_bytes], row.data(), row_bytes);
    }
}
inline Frame::Frame(const Frame& other)
    : pixels_(other.pixels_), width_(other.width_), height_(other.height_), serial_(detail::next_serial()),
      heap_(detail::take_heap(this)) {
    ++detail::alive;
    detail::mem("copy", "Frame", serial_, pixels_.size(), heap_, other.serial_);
}
inline Frame& Frame::operator=(const Frame& other) {
    if (this != &other) {
        pixels_ = other.pixels_;
        width_ = other.width_;
        height_ = other.height_;
        detail::mem("copy", "Frame", serial_, pixels_.size(), heap_, other.serial_);
    }
    return *this;
}
inline Frame::Frame(Frame&& other) noexcept
    : pixels_(std::move(other.pixels_)), width_(other.width_), height_(other.height_), serial_(detail::next_serial()),
      heap_(detail::take_heap(this)) {
    ++detail::alive;
    detail::mem("move", "Frame", serial_, pixels_.size(), heap_, other.serial_);
}
inline Frame& Frame::operator=(Frame&& other) noexcept {
    if (this != &other) {
        pixels_ = std::move(other.pixels_);
        other.pixels_.clear();
        width_ = other.width_;
        height_ = other.height_;
        detail::mem("move", "Frame", serial_, pixels_.size(), heap_, other.serial_);
    }
    return *this;
}
inline Frame::~Frame() {
    --detail::alive;
    detail::mem("del", "Frame", serial_, pixels_.size(), heap_);
}

// ---------- Box ----------
inline Box::Box(std::string id, std::string color, std::string to, double weight)
    : id_(std::move(id)), color_(std::move(color)), to_(std::move(to)), weight_(weight), serial_(detail::next_serial()) {
    ++detail::alive;
    detail::mem("new", "Box", serial_, sizeof(Box), true);
}
inline Box::~Box() {
    if (!dropped_) detail::quiet("lost " + id_);
    --detail::alive;
    detail::mem("del", "Box", serial_, sizeof(Box), true);
}

// ---------- Port ----------
inline Port::Port(const std::string& device) : device_(detail::token(device)) {
    long serial = detail::next_serial();
    detail::call("res open " + device_ + " " + std::to_string(serial));
    serial_ = serial;
    ++detail::alive;
}
inline Port::Port(Port&& other) noexcept : device_(std::move(other.device_)), serial_(other.serial_) { other.serial_ = 0; }
inline Port& Port::operator=(Port&& other) noexcept {
    if (this != &other) {
        close();
        device_ = std::move(other.device_);
        serial_ = other.serial_;
        other.serial_ = 0;
    }
    return *this;
}
inline Port::~Port() { close(); }
inline void Port::close() noexcept {
    if (serial_ == 0) return;
    detail::quiet("res close " + device_ + " " + std::to_string(serial_));
    serial_ = 0;
    --detail::alive;
}

// ---------- Robot ----------
inline Robot::Robot() {
    detail::connect();
    if (detail::link().robots > 0)
        throw SimError("kant::Robot은 하나만 만듭니다. 다른 함수에서 쓰려면 참조(kant::Robot&)로 넘기세요.");
    ++detail::link().robots;
}
inline Robot::~Robot() {
    --detail::link().robots;
    detail::quiet("stop dtor");
}
inline const Task& Robot::task() const { return detail::link().task; }
inline void Robot::drive(double left, double right, double seconds) {
    detail::call("drive " + detail::num(left) + " " + detail::num(right) + " " + detail::num(seconds));
}
inline void Robot::wheels(double left, double right) { detail::call("wheels " + detail::num(left) + " " + detail::num(right)); }
inline void Robot::wait(double seconds) { detail::call("wait " + detail::num(seconds)); }
inline void Robot::stop() { detail::call("stop"); }
inline void Robot::forward(double meters, double speed) {
    detail::call("forward " + detail::num(meters) + " " + detail::num(speed));
}
inline void Robot::turn(double degrees, double deg_per_sec) {
    detail::call("turn " + detail::num(degrees) + " " + detail::num(deg_per_sec));
}
inline bool Robot::go_to(double x, double y) {
    detail::Reply r = detail::call("goto " + detail::num(x) + " " + detail::num(y));
    return r.w.size() > 2 && r.w[2] == "1";
}
inline Pose Robot::odometry() {
    detail::Reply r = detail::call("odom");
    return {r.d(1), r.d(2), r.d(3)};
}
inline Scan Robot::lidar() {
    detail::Reply r = detail::call("lidar");
    std::size_t n = static_cast<std::size_t>(r.d(1));
    std::vector<double> ranges;
    ranges.reserve(n);
    for (std::size_t i = 0; i < n; ++i) ranges.push_back(r.d(2 + i));
    return Scan(std::move(ranges));
}
inline std::vector<Tag> Robot::camera() {
    detail::Reply r = detail::call("camera");
    std::vector<Tag> tags;
    std::size_t n = static_cast<std::size_t>(r.d(1));
    for (std::size_t i = 0; i < n && 5 + 4 * i < r.w.size(); ++i)
        tags.push_back({r.w[2 + 4 * i], r.w[3 + 4 * i], r.d(4 + 4 * i), r.d(5 + 4 * i)});
    return tags;
}
inline Imu Robot::imu() {
    detail::Reply r = detail::call("imu");
    return {r.d(1), r.d(2)};
}
inline double Robot::time() { return detail::call("time").d(1); }
inline Frame Robot::capture(int width, int height) {
    if (width < 1 || height < 1 || width > 4096 || height > 4096)
        throw SimError("capture 크기는 가로, 세로 1~4096으로 씁니다.");
    detail::Reply image = detail::call("capture " + std::to_string(width) + " " + std::to_string(height));
    return Frame(width, height, image);
}
inline std::unique_ptr<Box> Robot::pick() {
    detail::Reply r = detail::call("pick");
    std::string to = r.w.size() > 3 && r.w[3] != "-" ? r.w[3] : "";
    return std::unique_ptr<Box>(new Box(r.w.at(1), r.w.at(2), to, r.d(4)));
}
inline std::string Robot::drop(std::unique_ptr<Box> box) {
    if (!box) throw SimError("drop에 빈 상자(nullptr)가 왔습니다. pick으로 받은 상자를 std::move로 넘기세요.");
    detail::Reply r = detail::call("drop " + box->id_);
    box->dropped_ = true;
    return r.w.size() > 2 && r.w[2] != "-" ? r.w[2] : "";
}

// ---------- record ----------
inline void record(const std::string& name, double value) {
    detail::call("rec " + detail::token(name) + " num " + detail::num(value));
}
inline void record(const std::string& name, const std::vector<double>& values) {
    std::string s = "rec " + detail::token(name) + " nums";
    for (double v : values) s += " " + detail::num(v);
    detail::call(s);
}
inline void record_text(const std::string& name, const std::string& text) {
    detail::call("rec " + detail::token(name) + " str " + detail::token(text));
}

}  // namespace kant
