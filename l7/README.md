# 7강. 컴파일 vs 인터프리터, C++ 빌드 시스템 (g++·CMake)

이번 실습에서는 5강에서 배운 정지거리 계산을 C++로 실행합니다.
시뮬레이터나 ROS2는 사용하지 않습니다.

## 학습 목표

- g++로 C++ 소스 파일을 빌드하고 실행한다.
- 헤더(.hpp), 소스(.cpp), 목적파일(.o), 실행파일의 역할을 이해한다.
- 컴파일 에러와 링크 에러를 구분하고 해결한다.
- CMake로 같은 프로젝트를 빌드하고 실행한다.

## 0. 실습 준비

실습 저장소를 VS Code로 열고 터미널을 실행합니다.
Windows 사용자는 PowerShell이 아닌 WSL Ubuntu 터미널을 사용합니다.
Mac 사용자는 Mac 터미널을 사용합니다.

### 0-1. 가상환경 활성화 및 도구 확인

반드시 실습 저장소의 최상위 폴더(.venv와 l7이 있는 위치)에서 실행합니다.

```bash
pwd
ls -a
source .venv/bin/activate
g++ --version
cmake --version
command -v cmake
make --version
```

확인할 것:

- WSL Ubuntu: g++는 GCC입니다.
- Mac: 기본 g++는 Apple Clang입니다.
- CMake는 3.16 이상이어야 합니다.
- `command -v cmake`의 결과가 저장소의 `.venv/bin/cmake`인지 확인합니다.
- 기본 빌드 도구인 make가 실행되는지 확인합니다.
- 가상환경은 터미널마다 활성화해야 합니다. 새 터미널을 열었다면 다시 활성화합니다.

이 가상환경은 저장소에 미리 설치해 둔 CMake를 사용하기 위한 것입니다.
C++ 컴파일러는 가상환경이 아닌 운영체제에 설치된 도구를 사용합니다.

> 아래 명령은 위에서부터 순서대로 실행합니다. 빌드에 실패했다면 기존 실행파일을 실행하지 말고 원인을 해결한 뒤 다시 빌드합니다.

## 실습 1. 단일 파일 빌드 (2부)

### 1-1. 실습 폴더로 이동하고 코드 확인

저장소 최상위에서 실행합니다.

```bash
cd l7/01_single_file
ls
```

VS Code에서 `stop_distance.cpp`를 열어 계산 함수와 `main()`을 확인합니다.

### 1-2. 빌드하고 실행하기

```bash
g++ -Wall -std=c++17 stop_distance.cpp -o stop_distance
```

빌드에 성공하면 보통 별다른 메시지가 나오지 않습니다.

```bash
ls
./stop_distance
```

예상 결과:

```text
정지거리: 0.48 m
```

- `-Wall`: 일반적인 컴파일 경고 표시
- `-std=c++17`: C++17 표준 사용
- `-o stop_distance`: 출력할 실행파일 이름 지정
- `./stop_distance`: 현재 폴더의 실행파일 실행

### 1-3. 코드 수정과 재빌드

VS Code에서 `stop_distance.cpp`의 `double speed = 1.2;`를 아래처럼 수정하고 저장합니다.

```cpp
double speed = 2.4;
```

아직 다시 빌드하지 않은 상태에서 기존 실행파일을 실행합니다.

```bash
./stop_distance
```

예상 결과: `정지거리: 0.48 m` (이전 결과 그대로)

이번에는 다시 빌드한 뒤 실행합니다.

```bash
g++ -Wall -std=c++17 stop_distance.cpp -o stop_distance && ./stop_distance
```

예상 결과:

```text
정지거리: 1.92 m
```

소스 파일을 변경해도 기존 실행파일은 자동으로 바뀌지 않습니다.
`&&`는 앞의 명령이 성공했을 때만 뒤의 명령을 실행한다는 뜻입니다.

### 1-4. 컴파일 에러 체험 및 복구

방금 수정한 줄의 세미콜론을 지우고 저장합니다.

```cpp
double speed = 2.4
```

다시 빌드합니다.

```bash
g++ -Wall -std=c++17 stop_distance.cpp -o stop_distance
```

이번에는 실패하는 것이 정상입니다.

- GCC(WSL) 예시: `error: expected ',' or ';' before ...`
- Apple Clang(Mac) 예시: `error: expected ';' at end of declaration`

메시지의 파일 이름, 줄 번호, 첫 번째 `error:`를 확인합니다.
세미콜론 누락은 실제 문제가 있는 줄의 다음 줄에 표시될 수도 있습니다.

`double speed = 1.2;`로 원래 상태를 복구하고 저장한 뒤 실행합니다.

```bash
g++ -Wall -std=c++17 stop_distance.cpp -o stop_distance && ./stop_distance
```

예상 결과: `정지거리: 0.48 m`

## 실습 2. 다중 파일 빌드 (3부)

### 2-1. 실습 폴더 이동 및 파일 확인

`01_single_file` 폴더에서 실행합니다.

```bash
cd ../02_multi_file
ls
```

VS Code에서 파일 세 개를 열어 역할을 확인합니다.

| 파일 | 역할 |
| --- | --- |
| `main.cpp` | 프로그램 시작, 함수 호출, 결과 출력 |
| `stop_distance.hpp` | 함수 선언 |
| `stop_distance.cpp` | 함수 정의(실제 계산) |

헤더는 `#include`로 소스에 포함되므로 따로 컴파일하지 않습니다.

### 2-2. 각 소스 파일 컴파일

```bash
g++ -Wall -std=c++17 -c main.cpp -o main.o
g++ -Wall -std=c++17 -c stop_distance.cpp -o stop_distance.o
ls
```

생성된 목적파일 `main.o`, `stop_distance.o`를 확인합니다.
`-c` 옵션은 실행파일을 만들기 위한 링크를 하지 않고 목적파일까지만 생성합니다.

### 2-3. 링크하고 실행

```bash
g++ main.o stop_distance.o -o stop_distance && ./stop_distance
```

예상 결과:

```text
정지거리: 0.48 m
```

두 목적파일을 연결하여 하나의 실행파일을 만든 것입니다.

## 실습 3. 링크 에러 체험 (3부)

### 3-1. 필요한 목적파일을 빼고 링크

```bash
g++ main.o -o stop_distance
```

`stop_distance.o`를 빼고 링크했으므로 실패하는 것이 정상입니다.

- GCC(WSL) 예시: `undefined reference to 'computeStopDistance(double, double)'`
- Apple Clang(Mac) 예시: `Undefined symbols for architecture arm64` 또는 `x86_64` 아래에 `computeStopDistance(double, double)` 표시

함수 선언을 알고 있어서 `main.cpp`는 컴파일할 수 있었지만,
함수의 실제 정의를 가진 목적파일이 빠져 링크에 실패한 것입니다.

### 3-2. 링크 에러 해결

```bash
g++ main.o stop_distance.o -o stop_distance && ./stop_distance
```

예상 결과: `정지거리: 0.48 m`

| 컴파일 에러 | 링크 에러 |
| --- | --- |
| 세미콜론 누락 등 소스 코드 문제 | 필요한 함수 정의 또는 목적파일 누락 등 |
| 소스 코드를 수정한 뒤 다시 컴파일 | 이번 예제에서는 누락된 목적파일을 포함해 다시 링크 |

## 실습 4. CMake로 빌드 (4부)

### 4-1. CMake 설정 파일 확인

폴더를 이동하지 않고 `02_multi_file`에서 계속 진행합니다.
VS Code에서 `CMakeLists.txt`를 열어 다음을 확인합니다.

- 프로젝트 이름: `stop_distance_project`
- 사용할 C++ 표준: C++17
- 실행파일 이름: `stop_distance`
- 빌드할 소스: `main.cpp`, `stop_distance.cpp`

### 4-2. 빌드 설정 및 실행

```bash
cmake -S . -B build
```

- `-S .`: 현재 폴더에서 CMakeLists.txt를 읽습니다.
- `-B build`: 빌드에 필요한 파일을 build 폴더에 생성합니다.

설정이 성공했다면 실제 빌드를 진행합니다.

```bash
cmake --build build && ./build/stop_distance
```

예상 실행 결과:

```text
정지거리: 0.48 m
```

수동 빌드 실행파일은 현재 폴더에 있고,
CMake로 만든 실행파일은 `build/stop_distance`에 있습니다.

### 4-3. 소스 수정 및 재빌드

`main.cpp`의 `double speed = 1.2;`를 `double speed = 2.4;`로 변경하고 저장합니다.

```bash
cmake --build build && ./build/stop_distance
```

예상 실행 결과:

```text
정지거리: 1.92 m
```

빌드 출력에서 `main.cpp`가 다시 컴파일되고 실행파일이 다시 링크되는지 확인합니다.
변경하지 않은 `stop_distance.cpp`는 일반적으로 다시 컴파일하지 않습니다.
이를 증분 빌드라고 합니다. (빌드 출력의 형식은 환경마다 다를 수 있습니다.)

소스 내용만 바꿨다면 CMake 설정 명령을 매번 다시 입력할 필요는 없습니다.

마지막으로 속도를 `double speed = 1.2;`로 복구하고 저장한 뒤 실행합니다.

```bash
cmake --build build && ./build/stop_distance
```

예상 결과: `정지거리: 0.48 m`

## 추가 실습. C++로 로봇 움직이기 (선택)

7강에서 배운 함수, 빌드, 헤더와 소스 나누기로 시뮬레이터 로봇을 움직입니다. 노트북에서 `lab.cpp("E01")` 같은 칸을 실행하면 g++ 빌드, 실행, 3D 화면의 주행, 판정이 차례로 나옵니다.

1. 위 0번의 업데이트 명령을 한 번 더 실행합니다. `l7/robot` 폴더와 새 kantlab을 받습니다.
2. VS Code에서 `l7/robot/E01.ipynb`를 열고 커널로 `.venv`를 고릅니다.
3. 노트북의 안내대로 `.cpp` 파일의 TODO를 고치고 저장한 뒤 `lab.cpp` 칸을 실행합니다.

| 번호 | 제목 | 고칠 곳 | 7강에서 쓰는 것 |
|---|---|---|---|
| E01 | 첫 직진 | `e01.cpp` 숫자 하나 | `double` 변수, 로봇 명령 한 줄 |
| E02 | 코너 돌아 도착 | `e02.cpp` 함수 본문 한 줄 | 함수와 `return` |
| Y01 | 정밀 감속 도킹 | `y01.cpp` 함수 두 개 | 함수 여러 개 조합, 빌드와 실행 |
| Y02 | 좌표 기반 후진 주차 | `y02.hpp` 선언, `y02_math.cpp` 함수 두 개 | 헤더와 소스 나누기, 여러 파일 빌드, 링크 에러 |

E01, E02부터 차례로 합니다. Y01, Y02는 심화 문제입니다. 노트북마다 주어진 것, 내가 만들 것, 쓰면 되는 C++ 문법과 로봇 함수, 힌트가 있습니다.

## 막힐 때 확인할 것

| 증상 | 확인할 것 |
| --- | --- |
| `.venv/bin/activate`를 찾을 수 없음 | `pwd`, `ls -a`로 저장소 최상위인지 확인. .venv가 없다면 강사에게 문의 |
| `g++: command not found` 또는 Xcode 관련 오류 | WSL의 GCC 또는 Mac의 Command Line Tools가 준비되었는지 확인 |
| `cmake: command not found` 또는 시스템 CMake가 실행됨 | 저장소 최상위에서 가상환경을 활성화하고 `command -v cmake` 확인 |
| CMake가 빌드 도구를 찾지 못함 | `make --version`으로 make가 설치되어 있는지 확인 |
| `.cpp` 파일 또는 CMakeLists.txt를 찾을 수 없음 | `pwd`, `ls`로 실습 폴더 위치 확인 |
| `error:`와 파일 이름, 줄 번호가 표시됨 | 컴파일 에러일 수 있음. 첫 번째 에러와 표시된 줄 주변 확인 |
| `undefined reference` 또는 `Undefined symbols` | 링크 에러. 필요한 목적파일이 포함되었는지 확인 |
| `./stop_distance`를 실행할 수 없음 | 수동 빌드 성공 여부와 현재 폴더 확인 |
| CMake 빌드 후 실행 결과가 예상과 다름 | `./stop_distance`가 아닌 `./build/stop_distance`를 실행했는지 확인 |
| 코드 수정이 결과에 반영되지 않음 | VS Code에서 파일을 저장했는지, 다시 빌드했는지 확인 |
| CMake 캐시 경로 또는 컴파일러 관련 오류 | 이전에 생성한 build 폴더가 다른 환경의 것일 수 있음. 강사와 확인 후 정리 및 재설정 |

에러 메시지가 예시와 정확히 같지 않아도 괜찮습니다. 해결되지 않으면 실행한 명령과 첫 번째 에러 메시지를 강사에게 보여 주세요.

## 5부. 실습 마무리

- [ ] 단일 파일 프로그램을 g++로 빌드하고 실행했다.
- [ ] 코드 수정 전후의 결과를 비교하고 컴파일 에러를 해결했다.
- [ ] 두 소스 파일을 목적파일로 만든 뒤 링크했다.
- [ ] 링크 에러를 발생시키고 해결했다.
- [ ] CMake로 빌드하고 실행했다.

오늘 배운 빌드 과정: C++ 소스 파일 → 컴파일 → 목적파일 → 링크 → 실행파일

CMake는 빌드 설정을 바탕으로 빌드 절차를 생성합니다.
이후 ROS2에서 배울 colcon은 여러 패키지의 빌드를 관리하며 CMake 기반 패키지의 빌드에도 사용됩니다.
