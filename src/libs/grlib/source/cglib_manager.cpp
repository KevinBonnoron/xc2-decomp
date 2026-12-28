#include "grlib/cglib_manager.h"

#include "grlib/cglib_display.h"
#include "grlib/cglib_gpu_time_stamp.h"
#include "grlib/cglib_mem_handle.h"
#include "grlib/cglib_system_context.h"
#include "mtl/alloc_handle.h"

namespace grlib {

CGLibManager::CGLibManager() : unknown5028(nullptr) { s_nReleaseOk = false; }

CGLibManager::~CGLibManager() {
  if (unknown5028 != nullptr) {
    delete unknown5028;
    unknown5028 = nullptr;
  }
  s_nReleaseOk = true;
}

bool CGLibManager::deviceInit() {
  if (unknown5028 != nullptr) {
    return true;
  }
  CGLibMemHandle::ArgMemInfo info;
  // Matches the game's store schedule; offset order gives 71 instructions and first differs at 0x7100790c10.
  info.unknown08 = 0x2800000;
  info.unknown0c = 0x1a00000;
  info.unknown10 = 0x200000;
  info.unknown14 = 0x40000;
  info.unknown1c = 0x80000;
  info.unknown20 = context::CGLibSystemContext::ETCBUFFER_128_SIZE;
  info.unknown24 = context::CGLibSystemContext::ETCBUFFER_256_SIZE;
  info.unknown28 = context::CGLibSystemContext::ETCBUFFER_512_SIZE;
  info.unknown2c = context::CGLibSystemContext::ETCBUFFER_768_SIZE;
  info.unknown30 = context::CGLibSystemContext::ETCBUFFER_1024_SIZE;
  info.unknown18 = 0x200000;
  info.unknown00 = 0x2800000;
  info.unknown04 = 0x15600000;
  CGLibMemHandle::setup(info);
  bool result = CGLibDeviceObj::init();
  if (unknown5028 == nullptr) {
    unknown5028 = new (CGLibMemHandle::s_hMemHandle) context::CGLibSystemContext();
  }
  unknown5028->setup();
  return result;
}

void CGLibManager::begin() {
  unknown5028->unknown1110.updateSignaled();
  context::CGLibSystemContext *context = unknown5028;
  if (context->unknown1110.unknownfcb) {
    int index = s_nDblNowIdx;
    s_nDblNowIdx = index == 0;
    s_nStkNowIdx = index != 0;
    if (s_nTriNowIdx >= 2) {
      s_nTriNowIdx = 0;
    } else {
      s_nTriNowIdx = s_nTriNowIdx + 1;
    }
  }
  context->begin();
}

bool CGLibManager::deviceRelease() {
  bool result = true;
  if (unknown5028 != nullptr) {
    result = unknown5028->cleanup();
    if (unknown5028 != nullptr) {
      delete unknown5028;
      unknown5028 = nullptr;
    }
    CGLibDeviceObj::release();
    CGLibMemHandle::release();
  }
  s_nReleaseOk = true;
  return result;
}

bool CGLibManager::isRelease() { return unknown5028 != nullptr && unknown5028->isRelease(); }

bool CGLibManager::isReleaseOk() { return s_nReleaseOk; }

void CGLibManager::end() { unknown5028->end(); }

void CGLibManager::swap() { swapChain(); }

void CGLibManager::tail() {}

s64 CGLibManager::getGpuTimeStamp() const { return unknown5028->unknown24d8.unknown00; }

} // namespace grlib
