#include "ml/device.h"

#include "device/nx/dev_file_nx_th.h"
#include "device/nx/device_nx.h"
#include "ml/dev_base.h"
#include "ml/language_info.h"
#include "ml/lib_main.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "ml/work_control.h"
#include "ml/work_cpu.h"
#include "ml/work_system.h"
#include "ml/work_util.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"

namespace ml {

namespace {

// Inferred role: name of the last child device that isAllReady found not ready; original name unknown.
mm::mtl::FixStr<64> unknown114;

// Inferred role: name of the last child device that isColdStartReady found not ready; original name unknown.
mm::mtl::FixStr<64> unknown115;

} // namespace

Device::Device(const char *name, WorkObj *parent) : WorkObj(name, parent, 0x20), unknown1b0(-1), m_languageInfo(nullptr) {}

void Device::initializeSDK(const InitParam &param) { DeviceNx::initializeSDK(param); }

void DeviceNx::finalizeSDK() { DevFileNxTh::finalizeSDK(); }

void Device::finalizeSDK() { DeviceNx::finalizeSDK(); }

void Device::createPort(const char *name) {
  Device *device = get();
  if (device != nullptr && !device->wkIsShutdown()) {
    device->createDevicePort(name);
  }
}

bool Device::isAllReady() {
  Device *device = get();
  if (!device->wkIsWaitException() && device->wkIsActive()) {
    bool result = true;
    for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
      WorkObj *child = node->value;
      bool isReady = !child->wkIsWaitException() && child->wkIsActive();
      if (!isReady) {
        // The game loads the node's value again for the name (isAllReady, 0x710070e034): `child->unknown08` gives 139 instructions against 140.
        unknown114 = node->value->unknown08;
      }
      result &= isReady;
    }
    return result;
  }
  return false;
}

bool Device::isColdStartReady() {
  Device *device = get();
  if (!device->wkIsWaitException() && device->wkIsActive()) {
    bool result = true;
    for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
      WorkObj *child = node->value;
      if (static_cast<DevBase *>(child)->_1a8 & 1) {
        bool isReady = !child->wkIsWaitException() && child->wkIsActive();
        if (!isReady) {
          // The game reloads the node's value here too (isColdStartReady, 0x710070e264): `child->unknown08` gives 138 instructions against 139.
          unknown115 = node->value->unknown08;
        }
        result &= isReady;
      }
    }
    return result;
  }
  return false;
}

bool Device::isHotStartDestructed() {
  Device *device = get();
  if (!device->wkIsWaitException() && device->wkIsActive()) {
    bool result = true;
    for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
      result &= static_cast<DevBase *>(node->value)->_1a8 & 1;
    }
    return result;
  }
  return false;
}

u32 Device::jobUpdate(void *argument, void *userData) {
  Device *device = get();
  if (device != nullptr) {
    for (mm::mtl::FixedList<SCU, 16>::iterator it = device->unknown1b8.begin(); it != device->unknown1b8.end(); ++it) {
      it->unknown00(it->unknown08);
    }
  }
  return 0;
}

// Local work class: the game has no symbol for it (internal vtable, instance pointer at 0x71014b9d78). Its name is the work name string "DeviceException";
// the overrides are read from its vtable at 0x71011ae1f8 (destructors and wkStandbyLogout at 0x710073c1b4).
namespace {
class DeviceException : public WorkObj, public mm::mtl::PtrSingleton<DeviceException> {
public:
  DeviceException(const char *name, WorkObj *parent) : WorkObj(name, parent, 0x40) {}

  bool wkStandbyLogout() override {
    if (unknown60.size() != 0) {
      return false;
    }
    return WorkObj::wkStandbyLogout();
  }
};
} // namespace

WorkObj *Device::getException() { return DeviceException::get(); }

bool Device::wkStandbyLogin() {
  if (WorkCpu::isInitialized()) {
    return false;
  }
  m_languageInfo = new (MlMem::getProductMem()) LanguageInfo();
  LanguageInfo::initialize(MlMem::getProductMem());
  // 0x710070e5bc, 95 instructions: the stack slot of the inlined createWork temporary comes first in the frame, as the game has it.
  WorkUtil::createWork<DeviceException>("DeviceException", this, false);
  createDevice();
  wkSetEvent(static_cast<EVT>(9));
  unknown1b0 = WorkCpu::createGroupHandle(1);
  WorkCpu::entryJobThread(unknown1b0, jobUpdate, 0, this, nullptr, WorkCpu::getRenderCPUID(), true, false);
  return WorkObj::wkStandbyLogin();
}

bool Device::wkStandbyLogout() {
  if (unknown60.size() != 0 || WorkSystem::get() != nullptr || LibMain::get() != nullptr) {
    return false;
  }
  WorkCpu::releaseGroupHandle(unknown1b0);
  if (m_languageInfo != nullptr) {
    delete m_languageInfo;
    m_languageInfo = nullptr;
  }
  return WorkObj::wkStandbyLogout();
}

void Device::create() { WorkUtil::createWork<DeviceNx>("DeviceNx", WorkControl::get(), false); }

void Device::updateSubCpu() {
  Device *device = get();
  if (device != nullptr) {
    WorkCpu::wakeup(device->unknown1b0);
  }
}

void Device::addSubCpuUpdate(void (*update)(void *), void *argument) {
  Device *device = get();
  // The game walks the links of the list to its end without reading a value (0x710070e9e4 to 0x710070e9fc) before the push: a statement without
  // effect that the game really holds (ruling 5).
  for (mm::mtl::FixedList<SCU, 16>::iterator it = device->unknown1b8.begin(); it != device->unknown1b8.end(); ++it) {
  }
  SCU entry;
  entry.unknown00 = update;
  entry.unknown08 = argument;
  device->unknown1b8.push_back(entry);
}

void Device::removeSubCpuUpdate(void (*update)(void *)) {
  Device *device = get();
  for (mm::mtl::FixedList<SCU, 16>::iterator it = device->unknown1b8.begin(); it != device->unknown1b8.end(); ++it) {
    if (it->unknown00 == update) {
      device->unknown1b8.erase(it);
      return;
    }
  }
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::Device>::~PtrSingleton();

// Same order as in the game executable.
// clang-format off
#include "cache_draw.cpp"
#include "dev_clock.cpp"
#include "dev_file_job.cpp"
#include "dev_file_job_send_com.cpp"
#include "dev_file_parser.cpp"
#include "dev_font_layer.cpp"
#include "dev_graph.cpp"
#include "dev_graph_cb.cpp"
#include "dev_keyboard.cpp"
#include "dev_mouse.cpp"
#include "dev_pad.cpp"
#include "dev_pad_util.cpp"
#include "dev_touch.cpp"
#include "dev_perf.cpp"
#include "dev_setting.cpp"
#include "../scn/scn_deb_draw.cpp"
#include "dev_font.cpp"
#include "dev_file_job_read_dvd.cpp"
#include "wii_filer_common.cpp"
#include "nx/dev_clock_nx.cpp"
#include "nx/dev_font_nx.cpp"
#include "nx/dev_graph_nx.cpp"
#include "nx/dev_keyboard_nx.cpp"
#include "nx/dev_mouse_nx.cpp"
#include "nx/dev_pad_nx.cpp"
#include "nx/dev_perf_nx.cpp"
#include "nx/dev_touch_nx.cpp"
#include "nx/dev_setting_nx.cpp"
#include "nx/th_dev_file_nx.cpp"
#include "nx/dev_file_nx_th.cpp"
#include "nx/device_nx.cpp"
#include "rom_mount.cpp"
#include "nx/dev_file_util_nx.cpp"
#include "nx/file_loader.cpp"
#include "nx/dev_file_archive_nx.cpp"
#include "dev_file_th.cpp"
#include "file_handle_th.cpp"
#include "event_file_th.cpp"
#include "file_res_th.cpp"
#include "dev_file_archiver.cpp"
#include "dev_file_job_th.cpp"
#include "dev_file_accessor.cpp"
// clang-format on
