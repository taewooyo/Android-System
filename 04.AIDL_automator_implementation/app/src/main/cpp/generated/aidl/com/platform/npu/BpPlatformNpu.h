/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: /Users/namtaeu/Library/Android/sdk/build-tools/36.0.0/aidl --lang=ndk -I /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl -o /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated -h /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl/com/platform/npu/IPlatformNpu.aidl
 *
 * DO NOT CHECK THIS FILE INTO A CODE TREE (e.g. git, etc..).
 * ALWAYS GENERATE THIS FILE FROM UPDATED AIDL COMPILER
 * AS A BUILD INTERMEDIATE ONLY. THIS IS NOT SOURCE CODE.
 */
#pragma once

#include "aidl/com/platform/npu/IPlatformNpu.h"

#include <android/binder_ibinder.h>

namespace aidl {
namespace com {
namespace platform {
namespace npu {
class BpPlatformNpu : public ::ndk::BpCInterface<IPlatformNpu> {
public:
  explicit BpPlatformNpu(const ::ndk::SpAIBinder& binder);
  virtual ~BpPlatformNpu();

  ::ndk::ScopedAStatus setPowerMode(int32_t in_mode) override;
  ::ndk::ScopedAStatus getChipSerial(std::vector<std::string>* out_serialContainer) override;
  ::ndk::ScopedAStatus predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) override;
};
}  // namespace npu
}  // namespace platform
}  // namespace com
}  // namespace aidl
