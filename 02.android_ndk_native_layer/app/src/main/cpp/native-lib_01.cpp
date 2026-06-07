#include <jni.h>
#include <string>
#include "calculator_01.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_stringFromJNI(
        JNIEnv* env,
        jobject /* this */) {
    std::string hello = "Hello from C++ (AOSP Masterclass)";
    return env->NewStringUTF(hello.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_addNumbers(
        JNIEnv* env,
        jobject /* this */,
        jint a,  // Kotlin의 Int가 C++로 넘어오면 jint 타입이 됩니다.
        jint b) {

    // 2. 1~4주차에 완성한 calculator_01.h 내부의 add() 함수를 다이렉트로 호출!
    int result = add(a, b);

    // 3. 연산 결과를 다시 jint 타입으로 변환해서 Kotlin 레이어로 반환
    return (jint)result;
}
