#include <jni.h>
#include <string>
#include <android/log.h>
#include <android/binder_ibinder.h>
#include "PlatformNpuService.h"

#define LOG_TAG "PlatformNPU_JNI"
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

// 🎯 [★초강력 핵심★] 헤더 파일 없이 함수 실체를 링크 단에서 강제로 찾아 매핑하는 forward declaration!
extern "C" jobject AIBinder_toJavaBinder(JNIEnv* env, AIBinder* binder);

static std::shared_ptr<PlatformNpuService> g_npuService = nullptr;

extern "C" {

JNIEXPORT jobject JNICALL
Java_com_platform_npu_MainActivity_getNpuBinder(JNIEnv* env, jobject /* this */) {
    ALOGD("[JNI] 코틀린 레이어에서 NPU 바인더 주소 요청 수신!");

    if (g_npuService == nullptr) {
        g_npuService = ndk::SharedRefBase::make<PlatformNpuService>();
        ALOGD("[JNI] C++ Layer에 PlatformNpuService 인스턴스 생성 완료.");
    }

    ::ndk::SpAIBinder spBinder = g_npuService->asBinder();

    // 🎯 헤더가 없어도 링커가 알아서 실체를 매핑해 줍니다!
    jobject javaBinder = AIBinder_toJavaBinder(env, spBinder.get());

    ALOGD("[JNI] 🏆 성공적으로 C++ 바인더 주소를 자바로 전달합니다.");
    return javaBinder;
}

JNIEXPORT jstring JNICALL
Java_com_platform_npu_MainActivity_stringFromJNI(JNIEnv* env, jobject /* this */) {
    std::string hello = "NPU Native Core Engine Ready.";
    return env->NewStringUTF(hello.c_str());
}

} // extern "C"