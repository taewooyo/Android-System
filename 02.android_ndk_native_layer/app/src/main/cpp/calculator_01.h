#ifndef CALCULATOR_01_H// [If Not Defined] 만약 CALCULATOR_01_H 라는 이름이 정의되어 있지 않다면?
#define CALCULATOR_01_H  // 지금 즉시 CALCULATOR_01_H 라는 이름을 정의해라!

#pragma once
#include <memory>
#include <vector>
#include <string>

using namespace std;

struct CalcResult {
    int inputA;
    int inputB;
    int sum;
};

int add(int a, int b); // 그리고 이 함수 선언 코드를 컴파일러에게 넘겨줘라.

// 2. 구조체를 생성하고 스마트 포인터에 담아서 반환하는 함수
std::unique_ptr<CalcResult> createCalcResult(int a, int b);

struct DetectionResult {
    string label;
    float score;
    int x, y;
};

// 여러 개의 탐지 결과를 shared_ptr 동적 배열로 반환하는 함수
shared_ptr<vector<DetectionResult>> runNpuInference();

#endif // [End If] 조건문 끝!
