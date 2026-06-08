#include "calculator_01.h"

int add(int a, int b) {
    return a + b;
}

std::unique_ptr<CalcResult> createCalcResult(int a, int b) {
    auto result = std::make_unique<CalcResult>();

    result->inputA = a;
    result->inputB = b;
    result->sum = a + b;

    return result; // 함수가 끝나면서 소유권이 JNI 레이어로 넘어감.
}