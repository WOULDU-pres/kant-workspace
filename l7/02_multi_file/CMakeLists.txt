# 사용할 CMake의 최소 버전
cmake_minimum_required(VERSION 3.16)

# 프로젝트 이름과 사용할 언어(C++)
project(stop_distance_project LANGUAGES CXX)

# C++17 표준 사용
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 아래 두 소스 파일을 빌드하여 stop_distance 실행파일을 만든다.
add_executable(stop_distance
    main.cpp
    stop_distance.cpp
)

# 컴파일 경고 표시 (수동 빌드의 -Wall과 동일)
target_compile_options(stop_distance PRIVATE -Wall)
