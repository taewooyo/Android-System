#pragma once

#include "PlatformNpuService.h"
#include <android/log.h> // 안드로이드 순정 리눅스 로그
#include <android/binder_auto_utils.h>

// 시스템 로그캣(Logcat)에 로그 태그 붙이기
#define LOG_TAG "PlatformNPU"
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

// 1. NPU 전력 소비 모드 설정
::ndk::ScopedAStatus PlatformNpuService::setPowerMode(int32_t in_mode) {
    ALOGD("[NPU 서비스] 리모컨 신호 수신! 하드웨어 전력 모드를 %d 번으로 변경합니다.", in_mode);

    // 원래는 여기서 리눅스 커널에 매핑된 NPU 드라이버 파일인
    // /dev/npu 장치를 열고, ioctl(fd, SET_POWER_CMD, &in_mode) 같은 커널 명령을 날리는 자리입니다!

    return ::ndk::ScopedAStatus::ok(); // ✉️ 클라이언트 리모컨에게 "에러 없이 통신 성공!" 영수증 반환
}

// 2. 하드웨어 고유 시리얼 넘버 조회
::ndk::ScopedAStatus PlatformNpuService::getChipSerial(std::vector<std::string>* out_serialContainer) {
    ALOGD("[NPU 서비스] 리모컨이 던진 빈 캐리어 상자에 시리얼 넘버를 채웁니다.");

    // 안전하게 상자 안을 한번 싹 비워줍니다.
    out_serialContainer->clear();

    // NPU 칩셋의 물리 시리얼 넘버 문자열을 캐리어 상자에 담습니다.
    out_serialContainer->push_back("NDK-4TH-GEN-2026");

    return ::ndk::ScopedAStatus::ok(); // ✉️ 영수증 반환
}

// 3. AI 텐서 데이터 추론 실행
::ndk::ScopedAStatus PlatformNpuService::predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) {
    ALOGD("[NPU 서비스] 클라이언트로부터 %zu 크기의 입력 텐서 배열 수신 완료!", in_tensorData.size());
    ALOGD("[NPU 서비스] NPU 가속 칩셋 레지스터 가동, 고속 행렬 연산 시작!! 🚀");

    // 이 자리가 전방 카메라 이미지 버퍼를 NPU SRAM으로 고속 복사하고
    // AI 연산 가속 엔진 하드웨어를 지배하는 아키텍처의 핵심부입니다.

    // 💾 연산 결과 코드 리턴 상자에 기록 (0: 성공 코드)
    *_aidl_return = 0;

    return ::ndk::ScopedAStatus::ok(); // ✉️ 영수증 반환
}