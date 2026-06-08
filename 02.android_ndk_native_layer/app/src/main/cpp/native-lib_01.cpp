#include <jni.h>
#include <string>
#include <memory>
#include <vector>
#include "calculator_01.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_stringFromJNI(
        JNIEnv *env,
        jobject /* this */) {
    std::string hello = "Hello from C++ (AOSP Masterclass)";
    return env->NewStringUTF(hello.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_addNumbers(
        JNIEnv *env,
        jobject /* this */,
        jint a,  // Kotlin의 Int가 C++로 넘어오면 jint 타입이 됩니다.
        jint b) {

    // 2. 1~4주차에 완성한 calculator_01.h 내부의 add() 함수를 다이렉트로 호출!
    int result = add(a, b);

    // 3. 연산 결과를 다시 jint 타입으로 변환해서 Kotlin 레이어로 반환
    return (jint) result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_getCalcResultNative(
        JNIEnv *env, jobject /* this */, jint a, jint b
) {
    // 1. C++ 스마트 포인터로 구조체 획득
    std::unique_ptr<CalcResult> cResult = createCalcResult(a, b);

    // 2. 자바/코틀린 쪽에 만들어둔 'CalcHistory' 클래스를 JNI 단에서 찾음 (Reflection 방식)
    jclass resultClass = env->FindClass("com/taewoo/androidbspndkbridge/CalcHistory");

    // 3. 해당 클래스의 생성자 ID를 찾음 (int 3개를 인자로 받는 생성자 의미: "(III)V")
    jmethodID constructor = env->GetMethodID(resultClass, "<init>", "(III)V");

    // 4. JNI가 자바의 'CalcHistory' 객체를 메모리에 직접 생성(Instantiate)함!
    jobject javaObject = env->NewObject(resultClass, constructor,
            cResult->inputA,
            cResult->inputB,
            cResult->sum);

    // 이 함수가 끝나는 순간 스마트 포인터(cResult)는 C++ 메모리에서 완전히 자동 해제됩니다. (누수 0%)
    return javaObject;
}