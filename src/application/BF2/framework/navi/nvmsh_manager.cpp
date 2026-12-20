#include "navi/nvmsh_manager.h"

#include "ml/critical_section.h"
#include "ml/work_cpu.h"
#include "mtl/mem_manager.h"
#include "navi/nvmsh_ac_man.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"

namespace navi {

bool NvmshManager::setupResource(const void *data, const char *name) { return unknown50->setupResource(static_cast<const u8 *>(data), name); }

void NvmshManager::releaseResource() { unknown50->releaseResource(); }

void NvmshManager::releaseObj(NvmshAcObj *object) { unknown58->releaseObj(static_cast<NvmshAcObjBase *>(object)); }

void NvmshManager::pause(bool value) {
  if (value) {
    unknown68 |= 1;
  } else {
    unknown68 &= ~1u;
  }
}

void NvmshManager::setAddNavigation(bool value) {
  if (value) {
    unknown68 |= 2;
  } else {
    unknown68 &= ~2u;
  }
}

void NvmshManager::pauseHLv(bool pause, bool highLevel) {
  if (pause) {
    unknown68 |= 4;
    if (highLevel) {
      unknown68 |= 8;
    } else {
      unknown68 &= ~8u;
    }
  } else {
    unknown68 &= ~0xcu;
  }
}

u32 NvmshManager::jobUpdate(void *param1, void *param2) {
  static_cast<NvmshManager *>(param1)->update();
  return 0;
}

NvmshManager::NvmshManager(ml::Scn *scn, mtl::ALLOC_HANDLE handle) : unknown10(scn), unknown50(nullptr), unknown60(), unknown64(0), unknown68(0), unknown6c(0) {
  unknown60 = mtl::MemManager::create(handle, 0xc20000, "NAVI WORK", false);
  unknown50 = new (unknown60) NvmshResMan(unknown60, 0x900000, 0x300000);
  unknown58 = new (unknown60) NvmshAcMan(this, unknown50, unknown60);
  unknown70 = ml::WorkCpu::createGroupHandle(1);
  ml::WorkCpu::entryJobThread(unknown70, jobUpdate, 4, this, nullptr, ml::WorkCpu::getSubWorkCPUID(), true, false);
  ml::WorkCpu::entryAutoExecGrp(unknown70, ml::WorkCpu::getSubWorkCPUID(), 4);
  unknown20[0] = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown20[1] = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown40 = mm::Vec3(0.0f, 0.0f, 0.0f);
}

NvmshManager::~NvmshManager() {
  ml::WorkCpu::sync(unknown70, ml::WKCPU_SYNC_UNKNOWN_0, ml::CPUID_UNKNOWN_0);
  ml::WorkCpu::removeAutoExecGrp(unknown70);
  ml::WorkCpu::releaseGroupHandle(unknown70);
  if (unknown50 != nullptr) {
    delete unknown50;
    unknown50 = nullptr;
  }

  if (unknown58 != nullptr) {
    delete unknown58;
    unknown58 = nullptr;
  }

  if (unknown60.isValid()) {
    mtl::MemManager::erase(unknown60);
    unknown60 = mtl::ALLOC_HANDLE();
  }
}

NvmshAcObj *NvmshManager::createObj() {
  ml::CS lock(getCriticalSection());
  return unknown58->createObj(unknown60, unknown50);
}

ml::CriticalSection &NvmshManager::getCriticalSection() {
  // The game has a function-local ml::CriticalSection here, but no symbol names it; the original name is unknown.
  static ml::CriticalSection unknown001;
  return unknown001;
}

void NvmshManager::memMoveUpdate() {
  unknown68 |= 0x10000;
  u32 index = !unknown64;
  bool isMove = (unknown68 & 2) != 0;
  const mm::Vec3 &position = unknown20[index];
  unknown50->updateMemMove(position, isMove, unknown40, unknown6c);
  unknown68 &= ~0x10000u;
}

void NvmshManager::tail() {
  memMoveUpdate();
  unknown68 |= 0x8000;
  unknown64 = (unknown64 == 0);
  unknown50->tail();
  unknown58->tail();
  unknown68 &= ~0x8000u;
}

void NvmshManager::update() {
  unknown68 |= 0x20000;
  u32 pauseMask = (unknown68 & 4) == 0 ? 1 : 8;
  if ((unknown68 & pauseMask) == 0) {
    unknown50->update();
    unknown58->update(unknown50);
  }
  unknown68 &= ~0x20000u;
}

void NvmshManager::setDebugDisp(bool param1, bool param2, bool param3, bool param4, int index) {}

void NvmshManager::setDebugObjAllDisp(bool value) {}

void NvmshManager::openDebugWindow(ml::WinProc *window) {}

} // namespace navi
