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

extern "C" JNIEXPORT jobjectArray  JNICALL
Java_com_taewoo_androidbspndkbridge_MainActivity_getNpuDetections(
        JNIEnv *env, jobject
) {
// 1. C++ 영역의 shared_ptr 배열 함수 호출
    std::shared_ptr<std::vector<DetectionResult>> cppList = runNpuInference();

    // 2. 자바/코틀린의 Detection 클래스 찾기
    jclass targetClass = env->FindClass("com/taewoo/androidbspndkbridge/Detection");

    // 3. 자바 클래스의 생성자 ID 획득 (String, float, int, int 인자 규격: "(Ljava/lang/String;FII)V")
    jmethodID constructor = env->GetMethodID(targetClass, "<init>", "(Ljava/lang/String;FII)V");

    // 4. 자바 세상을 향한 진짜 '객체 배열(jobjectArray)' 생성
    jsize size = cppList->size(); // 배열 크기 (여기서는 2)
    jobjectArray javaObjectArray = env->NewObjectArray(size, targetClass, nullptr);

    // 5. 루프를 돌며 C++ vector의 데이터를 자바 객체로 변환하여 배열에 삽입
    for (int i = 0; i < size; i++) {
        DetectionResult cppData = cppList->at(i); // i번째 C++ 데이터

        // C++ std::string을 자바 jstring으로 변환
        jstring jLabel = env->NewStringUTF(cppData.label.c_str());

        // 개별 자바 Detection 객체 생성
        jobject javaObj = env->NewObject(targetClass, constructor,
                jLabel, cppData.score, cppData.x, cppData.y);

        // 자바 배열의 i번째 칸에 방금 만든 객체 쏙 넣기
        env->SetObjectArrayElement(javaObjectArray, i, javaObj);

        // 메모리 관리를 위해 로컬 참조 해제 (JNI 성능 최적화 현업 팁)
        env->DeleteLocalRef(jLabel);
        env->DeleteLocalRef(javaObj);
    }

    // 함수가 끝나면 cppList(shared_ptr)의 참조 카운트가 감소하며, 더 이상 쓰는 곳이 없으면 자동 소멸합니다!
    return javaObjectArray;
}