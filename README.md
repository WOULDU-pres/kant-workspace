# KANT Physical AI 실습 폴더

강마다 폴더 하나를 씁니다. 가상환경 `.venv`는 이 폴더 맨 위에 하나만 둡니다.

| 폴더 | 내용 |
|---|---|
| `l5/` | 5강 Python 게임 G01~G16 |
| `l6/` | 6강 NumPy 게임 N01~N04, N07, N17, 벡터화 실습 V01(for문을 배열 연산으로 바꾸기, 시뮬레이터 없음)과 V21~V23(같은 연습을 시뮬레이터 게임으로) |
| `l7/` | 7강 C++ 빌드 실습(g++, CMake). 순서는 `l7/README.md`. 덱 16·18쪽 시연은 `l7/manual/` |
| `oop/` | 5강 클래스와 객체지향 복습(12/10 오후). `01_class_examples.ipynb` 수업 예제와 실습 A, B, `02_distance_monitor.ipynb` 실습 C 1~3단계 |
| `wheels/` | 시뮬레이터 kantlab 설치 파일 |

## 받기와 업데이트

처음 받을 때와 새 판으로 바꿀 때 모두 터미널에서 이 한 줄을 실행합니다. Windows는 WSL Ubuntu 터미널, Mac은 터미널 앱입니다.

```bash
curl -fsSL https://kant-robot.vercel.app/lab/7/update.sh | bash
```

- 처음이면 홈 폴더에 `kant-workspace`를 받고 `.venv`를 만든 뒤 kantlab, numpy, matplotlib, ipykernel을 설치합니다.
- 이미 있으면 내가 고친 파일은 그대로 두고 나머지 파일과 kantlab을 새 판으로 바꿉니다.
- 7강부터는 C++ 컴파일러(g++)가 있는지 확인하고 cmake를 `.venv`에 설치합니다. WSL에서 g++가 없으면 설치하면서 Ubuntu 비밀번호를 묻습니다.
- 어제 쓰던 `kant-l5` 폴더는 지우지 않습니다. 5강에서 고친 파일은 그 폴더에 그대로 있습니다.

## 노트북 열기

VS Code로 `kant-workspace` 폴더를 열고(`code ~/kant-workspace`), 노트북(예: `l6/N01.ipynb`) 오른쪽 위 Select Kernel → Python Environments... → `.venv`를 고릅니다.
