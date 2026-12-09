# manual: 7강 요약본 덱 16쪽(빌드 파이프라인), 18쪽(컴파일 에러와 링크 에러) 따라 하기

덱 화면과 같은 파일입니다. `l7/manual` 폴더에서 차례로 실행합니다.

```bash
ls
g++ -c motor.cpp -o motor.o
g++ -c lidar.cpp -o lidar.o
g++ -c main.cpp  -o main.o
g++ motor.o lidar.o main.o -o robot
ls
./robot
```

결과: `앞 장애물 거리: 1.5 m`

링크 에러(18쪽): `motor.o`를 빼고 링크하면 `Motor::setSpeed(double)`의 정의를 찾지 못해 실패합니다.

```bash
rm robot
g++ lidar.o main.o -o robot
```
