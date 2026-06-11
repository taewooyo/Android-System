// -------------------------------------------------------------
// [1] 중복 방지 캡슐
// -------------------------------------------------------------
#pragma once

// -------------------------------------------------------------
// [2] 구글 비서가 구워놓은 안테나 기지(통역사) 설계도를 가져옵니다.
// -------------------------------------------------------------
#include <aidl/com/platform/npu/BnPlatformNpu.h>
#include <vector>
#include <string>

// -------------------------------------------------------------
// [3] 진짜 하드웨어 알맹이 클래스 선언 (상속의 마법)
// -------------------------------------------------------------
class PlatformNpuService : public aidl::com::platform::npu::BnPlatformNpu {
public:
    PlatformNpuService() = default;
    virtual ~PlatformNpuService() = default;

    // -------------------------------------------------------------
    // [4] 🔥 핵심: 구글 안테나가 강제한 3가지 구멍(가상함수) 채우기 선언
    // -------------------------------------------------------------
    ::ndk::ScopedAStatus setPowerMode(int32_t in_mode) override;
    ::ndk::ScopedAStatus getChipSerial(std::vector<std::string>* out_serialContainer) override;
    ::ndk::ScopedAStatus predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) override;
};