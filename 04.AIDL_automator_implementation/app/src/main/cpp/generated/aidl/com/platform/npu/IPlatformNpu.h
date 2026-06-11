/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: /Users/namtaeu/Library/Android/sdk/build-tools/36.0.0/aidl --lang=ndk -I /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl -o /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated -h /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl/com/platform/npu/IPlatformNpu.aidl
 *
 * DO NOT CHECK THIS FILE INTO A CODE TREE (e.g. git, etc..).
 * ALWAYS GENERATE THIS FILE FROM UPDATED AIDL COMPILER
 * AS A BUILD INTERMEDIATE ONLY. THIS IS NOT SOURCE CODE.
 */
#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <android/binder_interface_utils.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace com {
namespace platform {
namespace npu {
class IPlatformNpuDelegator;

class IPlatformNpu : public ::ndk::ICInterface {
public:
  typedef IPlatformNpuDelegator DefaultDelegator;
  static const char* descriptor;
  IPlatformNpu();
  virtual ~IPlatformNpu();

  static constexpr uint32_t TRANSACTION_setPowerMode = FIRST_CALL_TRANSACTION + 0;
  static constexpr uint32_t TRANSACTION_getChipSerial = FIRST_CALL_TRANSACTION + 1;
  static constexpr uint32_t TRANSACTION_predict = FIRST_CALL_TRANSACTION + 2;

  static std::shared_ptr<IPlatformNpu> fromBinder(const ::ndk::SpAIBinder& binder);
  static binder_status_t writeToParcel(AParcel* parcel, const std::shared_ptr<IPlatformNpu>& instance);
  static binder_status_t readFromParcel(const AParcel* parcel, std::shared_ptr<IPlatformNpu>* instance);
  static bool setDefaultImpl(const std::shared_ptr<IPlatformNpu>& impl);
  static const std::shared_ptr<IPlatformNpu>& getDefaultImpl();
  virtual ::ndk::ScopedAStatus setPowerMode(int32_t in_mode) = 0;
  virtual ::ndk::ScopedAStatus getChipSerial(std::vector<std::string>* out_serialContainer) = 0;
  virtual ::ndk::ScopedAStatus predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) = 0;
private:
  static std::shared_ptr<IPlatformNpu> default_impl;
};
class IPlatformNpuDefault : public IPlatformNpu {
public:
  ::ndk::ScopedAStatus setPowerMode(int32_t in_mode) override;
  ::ndk::ScopedAStatus getChipSerial(std::vector<std::string>* out_serialContainer) override;
  ::ndk::ScopedAStatus predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) override;
  ::ndk::SpAIBinder asBinder() override;
  bool isRemote() override;
};
}  // namespace npu
}  // namespace platform
}  // namespace com
}  // namespace aidl
