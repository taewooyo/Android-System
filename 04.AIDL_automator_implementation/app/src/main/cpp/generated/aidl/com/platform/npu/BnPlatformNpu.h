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
#include <cassert>

#ifndef __BIONIC__
#ifndef __assert2
#define __assert2(a,b,c,d) ((void)0)
#endif
#endif

namespace aidl {
namespace com {
namespace platform {
namespace npu {
class BnPlatformNpu : public ::ndk::BnCInterface<IPlatformNpu> {
public:
  BnPlatformNpu();
  virtual ~BnPlatformNpu();
protected:
  ::ndk::SpAIBinder createBinder() override;
private:
};
class IPlatformNpuDelegator : public BnPlatformNpu {
public:
  explicit IPlatformNpuDelegator(const std::shared_ptr<IPlatformNpu> &impl) : _impl(impl) {
  }

  ::ndk::ScopedAStatus setPowerMode(int32_t in_mode) override {
    return _impl->setPowerMode(in_mode);
  }
  ::ndk::ScopedAStatus getChipSerial(std::vector<std::string>* out_serialContainer) override {
    return _impl->getChipSerial(out_serialContainer);
  }
  ::ndk::ScopedAStatus predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) override {
    return _impl->predict(in_tensorData, _aidl_return);
  }
protected:
private:
  std::shared_ptr<IPlatformNpu> _impl;
};

}  // namespace npu
}  // namespace platform
}  // namespace com
}  // namespace aidl
