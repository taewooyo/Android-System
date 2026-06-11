/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: /Users/namtaeu/Library/Android/sdk/build-tools/36.0.0/aidl --lang=ndk -I /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl -o /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated -h /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/generated /Users/namtaeu/Desktop/c++/04.AIDL_automator_implementation/app/src/main/cpp/../aidl/com/platform/npu/IPlatformNpu.aidl
 *
 * DO NOT CHECK THIS FILE INTO A CODE TREE (e.g. git, etc..).
 * ALWAYS GENERATE THIS FILE FROM UPDATED AIDL COMPILER
 * AS A BUILD INTERMEDIATE ONLY. THIS IS NOT SOURCE CODE.
 */
#include "aidl/com/platform/npu/IPlatformNpu.h"

#include <android/binder_parcel_utils.h>
#include <aidl/com/platform/npu/BnPlatformNpu.h>
#include <aidl/com/platform/npu/BpPlatformNpu.h>

namespace aidl {
namespace com {
namespace platform {
namespace npu {
static binder_status_t _aidl_com_platform_npu_IPlatformNpu_onTransact(AIBinder* _aidl_binder, transaction_code_t _aidl_code, const AParcel* _aidl_in, AParcel* _aidl_out) {
  (void)_aidl_in;
  (void)_aidl_out;
  binder_status_t _aidl_ret_status = STATUS_UNKNOWN_TRANSACTION;
  std::shared_ptr<BnPlatformNpu> _aidl_impl = std::static_pointer_cast<BnPlatformNpu>(::ndk::ICInterface::asInterface(_aidl_binder));
  switch (_aidl_code) {
    case (FIRST_CALL_TRANSACTION + 0 /*setPowerMode*/): {
      int32_t in_mode;

      _aidl_ret_status = ::ndk::AParcel_readData(_aidl_in, &in_mode);
      if (_aidl_ret_status != STATUS_OK) break;

      ::ndk::ScopedAStatus _aidl_status = _aidl_impl->setPowerMode(in_mode);
      _aidl_ret_status = AParcel_writeStatusHeader(_aidl_out, _aidl_status.get());
      if (_aidl_ret_status != STATUS_OK) break;

      if (!AStatus_isOk(_aidl_status.get())) break;

      break;
    }
    case (FIRST_CALL_TRANSACTION + 1 /*getChipSerial*/): {
      std::vector<std::string> out_serialContainer;

      _aidl_ret_status = ::ndk::AParcel_resizeVector(_aidl_in, &out_serialContainer);
      if (_aidl_ret_status != STATUS_OK) break;

      ::ndk::ScopedAStatus _aidl_status = _aidl_impl->getChipSerial(&out_serialContainer);
      _aidl_ret_status = AParcel_writeStatusHeader(_aidl_out, _aidl_status.get());
      if (_aidl_ret_status != STATUS_OK) break;

      if (!AStatus_isOk(_aidl_status.get())) break;

      _aidl_ret_status = ::ndk::AParcel_writeData(_aidl_out, out_serialContainer);
      if (_aidl_ret_status != STATUS_OK) break;

      break;
    }
    case (FIRST_CALL_TRANSACTION + 2 /*predict*/): {
      std::vector<int32_t> in_tensorData;
      int32_t _aidl_return;

      _aidl_ret_status = ::ndk::AParcel_readData(_aidl_in, &in_tensorData);
      if (_aidl_ret_status != STATUS_OK) break;

      ::ndk::ScopedAStatus _aidl_status = _aidl_impl->predict(in_tensorData, &_aidl_return);
      _aidl_ret_status = AParcel_writeStatusHeader(_aidl_out, _aidl_status.get());
      if (_aidl_ret_status != STATUS_OK) break;

      if (!AStatus_isOk(_aidl_status.get())) break;

      _aidl_ret_status = ::ndk::AParcel_writeData(_aidl_out, _aidl_return);
      if (_aidl_ret_status != STATUS_OK) break;

      break;
    }
  }
  return _aidl_ret_status;
}

static const char* _g_aidl_com_platform_npu_IPlatformNpu_clazz_code_to_function[] = { };
static AIBinder_Class* _g_aidl_com_platform_npu_IPlatformNpu_clazz = ::ndk::ICInterface::defineClass(IPlatformNpu::descriptor, _aidl_com_platform_npu_IPlatformNpu_onTransact, _g_aidl_com_platform_npu_IPlatformNpu_clazz_code_to_function, 0);

BpPlatformNpu::BpPlatformNpu(const ::ndk::SpAIBinder& binder) : BpCInterface(binder) {}
BpPlatformNpu::~BpPlatformNpu() {}

::ndk::ScopedAStatus BpPlatformNpu::setPowerMode(int32_t in_mode) {
  binder_status_t _aidl_ret_status = STATUS_OK;
  ::ndk::ScopedAStatus _aidl_status;
  ::ndk::ScopedAParcel _aidl_in;
  ::ndk::ScopedAParcel _aidl_out;

  _aidl_ret_status = AIBinder_prepareTransaction(asBinderReference().get(), _aidl_in.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = ::ndk::AParcel_writeData(_aidl_in.get(), in_mode);
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AIBinder_transact(
    asBinderReference().get(),
    (FIRST_CALL_TRANSACTION + 0 /*setPowerMode*/),
    _aidl_in.getR(),
    _aidl_out.getR(),
    0
    #ifdef BINDER_STABILITY_SUPPORT
    | static_cast<int>(FLAG_PRIVATE_LOCAL)
    #endif  // BINDER_STABILITY_SUPPORT
    );
  if (_aidl_ret_status == STATUS_UNKNOWN_TRANSACTION && IPlatformNpu::getDefaultImpl()) {
    _aidl_status = IPlatformNpu::getDefaultImpl()->setPowerMode(in_mode);
    goto _aidl_status_return;
  }
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AParcel_readStatusHeader(_aidl_out.get(), _aidl_status.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  if (!AStatus_isOk(_aidl_status.get())) goto _aidl_status_return;
  _aidl_error:
  _aidl_status.set(AStatus_fromStatus(_aidl_ret_status));
  _aidl_status_return:
  return _aidl_status;
}
::ndk::ScopedAStatus BpPlatformNpu::getChipSerial(std::vector<std::string>* out_serialContainer) {
  binder_status_t _aidl_ret_status = STATUS_OK;
  ::ndk::ScopedAStatus _aidl_status;
  ::ndk::ScopedAParcel _aidl_in;
  ::ndk::ScopedAParcel _aidl_out;

  _aidl_ret_status = AIBinder_prepareTransaction(asBinderReference().get(), _aidl_in.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = ::ndk::AParcel_writeVectorSize(_aidl_in.get(), *out_serialContainer);
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AIBinder_transact(
    asBinderReference().get(),
    (FIRST_CALL_TRANSACTION + 1 /*getChipSerial*/),
    _aidl_in.getR(),
    _aidl_out.getR(),
    0
    #ifdef BINDER_STABILITY_SUPPORT
    | static_cast<int>(FLAG_PRIVATE_LOCAL)
    #endif  // BINDER_STABILITY_SUPPORT
    );
  if (_aidl_ret_status == STATUS_UNKNOWN_TRANSACTION && IPlatformNpu::getDefaultImpl()) {
    _aidl_status = IPlatformNpu::getDefaultImpl()->getChipSerial(out_serialContainer);
    goto _aidl_status_return;
  }
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AParcel_readStatusHeader(_aidl_out.get(), _aidl_status.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  if (!AStatus_isOk(_aidl_status.get())) goto _aidl_status_return;
  _aidl_ret_status = ::ndk::AParcel_readData(_aidl_out.get(), out_serialContainer);
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_error:
  _aidl_status.set(AStatus_fromStatus(_aidl_ret_status));
  _aidl_status_return:
  return _aidl_status;
}
::ndk::ScopedAStatus BpPlatformNpu::predict(const std::vector<int32_t>& in_tensorData, int32_t* _aidl_return) {
  binder_status_t _aidl_ret_status = STATUS_OK;
  ::ndk::ScopedAStatus _aidl_status;
  ::ndk::ScopedAParcel _aidl_in;
  ::ndk::ScopedAParcel _aidl_out;

  _aidl_ret_status = AIBinder_prepareTransaction(asBinderReference().get(), _aidl_in.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = ::ndk::AParcel_writeData(_aidl_in.get(), in_tensorData);
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AIBinder_transact(
    asBinderReference().get(),
    (FIRST_CALL_TRANSACTION + 2 /*predict*/),
    _aidl_in.getR(),
    _aidl_out.getR(),
    0
    #ifdef BINDER_STABILITY_SUPPORT
    | static_cast<int>(FLAG_PRIVATE_LOCAL)
    #endif  // BINDER_STABILITY_SUPPORT
    );
  if (_aidl_ret_status == STATUS_UNKNOWN_TRANSACTION && IPlatformNpu::getDefaultImpl()) {
    _aidl_status = IPlatformNpu::getDefaultImpl()->predict(in_tensorData, _aidl_return);
    goto _aidl_status_return;
  }
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_ret_status = AParcel_readStatusHeader(_aidl_out.get(), _aidl_status.getR());
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  if (!AStatus_isOk(_aidl_status.get())) goto _aidl_status_return;
  _aidl_ret_status = ::ndk::AParcel_readData(_aidl_out.get(), _aidl_return);
  if (_aidl_ret_status != STATUS_OK) goto _aidl_error;

  _aidl_error:
  _aidl_status.set(AStatus_fromStatus(_aidl_ret_status));
  _aidl_status_return:
  return _aidl_status;
}
// Source for BnPlatformNpu
BnPlatformNpu::BnPlatformNpu() {}
BnPlatformNpu::~BnPlatformNpu() {}
::ndk::SpAIBinder BnPlatformNpu::createBinder() {
  AIBinder* binder = AIBinder_new(_g_aidl_com_platform_npu_IPlatformNpu_clazz, static_cast<void*>(this));
  #ifdef BINDER_STABILITY_SUPPORT
  AIBinder_markCompilationUnitStability(binder);
  #endif  // BINDER_STABILITY_SUPPORT
  return ::ndk::SpAIBinder(binder);
}
// Source for IPlatformNpu
const char* IPlatformNpu::descriptor = "com.platform.npu.IPlatformNpu";
IPlatformNpu::IPlatformNpu() {}
IPlatformNpu::~IPlatformNpu() {}


std::shared_ptr<IPlatformNpu> IPlatformNpu::fromBinder(const ::ndk::SpAIBinder& binder) {
  if (!AIBinder_associateClass(binder.get(), _g_aidl_com_platform_npu_IPlatformNpu_clazz)) {
    #if __ANDROID_API__ >= 31
    const AIBinder_Class* originalClass = AIBinder_getClass(binder.get());
    if (originalClass == nullptr) return nullptr;
    if (0 == strcmp(AIBinder_Class_getDescriptor(originalClass), descriptor)) {
      return ::ndk::SharedRefBase::make<BpPlatformNpu>(binder);
    }
    #endif
    return nullptr;
  }
  std::shared_ptr<::ndk::ICInterface> interface = ::ndk::ICInterface::asInterface(binder.get());
  if (interface) {
    return std::static_pointer_cast<IPlatformNpu>(interface);
  }
  return ::ndk::SharedRefBase::make<BpPlatformNpu>(binder);
}

binder_status_t IPlatformNpu::writeToParcel(AParcel* parcel, const std::shared_ptr<IPlatformNpu>& instance) {
  return AParcel_writeStrongBinder(parcel, instance ? instance->asBinder().get() : nullptr);
}
binder_status_t IPlatformNpu::readFromParcel(const AParcel* parcel, std::shared_ptr<IPlatformNpu>* instance) {
  ::ndk::SpAIBinder binder;
  binder_status_t status = AParcel_readStrongBinder(parcel, binder.getR());
  if (status != STATUS_OK) return status;
  *instance = IPlatformNpu::fromBinder(binder);
  return STATUS_OK;
}
bool IPlatformNpu::setDefaultImpl(const std::shared_ptr<IPlatformNpu>& impl) {
  // Only one user of this interface can use this function
  // at a time. This is a heuristic to detect if two different
  // users in the same process use this function.
  assert(!IPlatformNpu::default_impl);
  if (impl) {
    IPlatformNpu::default_impl = impl;
    return true;
  }
  return false;
}
const std::shared_ptr<IPlatformNpu>& IPlatformNpu::getDefaultImpl() {
  return IPlatformNpu::default_impl;
}
std::shared_ptr<IPlatformNpu> IPlatformNpu::default_impl = nullptr;
::ndk::ScopedAStatus IPlatformNpuDefault::setPowerMode(int32_t /*in_mode*/) {
  ::ndk::ScopedAStatus _aidl_status;
  _aidl_status.set(AStatus_fromStatus(STATUS_UNKNOWN_TRANSACTION));
  return _aidl_status;
}
::ndk::ScopedAStatus IPlatformNpuDefault::getChipSerial(std::vector<std::string>* /*out_serialContainer*/) {
  ::ndk::ScopedAStatus _aidl_status;
  _aidl_status.set(AStatus_fromStatus(STATUS_UNKNOWN_TRANSACTION));
  return _aidl_status;
}
::ndk::ScopedAStatus IPlatformNpuDefault::predict(const std::vector<int32_t>& /*in_tensorData*/, int32_t* /*_aidl_return*/) {
  ::ndk::ScopedAStatus _aidl_status;
  _aidl_status.set(AStatus_fromStatus(STATUS_UNKNOWN_TRANSACTION));
  return _aidl_status;
}
::ndk::SpAIBinder IPlatformNpuDefault::asBinder() {
  return ::ndk::SpAIBinder();
}
bool IPlatformNpuDefault::isRemote() {
  return false;
}
}  // namespace npu
}  // namespace platform
}  // namespace com
}  // namespace aidl
