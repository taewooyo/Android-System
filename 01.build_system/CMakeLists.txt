# CMake 최소 요구 버전 설정
cmake_minimum_required(VERSION 3.10)

# 프로젝트 이름과 버전 설정
project(AndroidBspLibrary VERSION 1.0)

# 최신 C++17 표준 사용 선언
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# [실행 파일 생성 규칙] 
# bsp_app 이라는 최종 실행 파일을 만들기 위해 main.cpp와 calculator.cpp를 사용한다.
add_executable(bsp_app main.cpp calculator.cpp)

# 핵심 컴파일러에게 헤더 파일을 include 폴더에 있다고 알려줌
target_include_directories(bsp_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)