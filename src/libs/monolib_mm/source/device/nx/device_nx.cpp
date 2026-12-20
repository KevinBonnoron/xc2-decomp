#include "device/nx/device_nx.h"

#include <stddef.h>
#include <stdlib.h>

#include "device/nx/dev_clock_nx.h"
#include "device/nx/dev_file_nx_th.h"
#include "device/nx/dev_font_nx.h"
#include "device/nx/dev_graph_nx.h"
#include "device/nx/dev_pad_nx.h"
#include "device/nx/dev_perf_nx.h"
#include "device/nx/dev_setting_nx.h"
#include "device/nx/dev_touch_nx.h"
#include "device/nx/th_dev_file_nx.h"
#include "ml/dev_clock.h"
#include "ml/dev_file_th.h"
#include "ml/dev_font.h"
#include "ml/dev_graph.h"
#include "ml/dev_pad.h"
#include "ml/dev_perf.h"
#include "ml/dev_setting.h"
#include "ml/dev_touch.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "nn/hid.h"
#include "nn/result.h" // IWYU pragma: keep

// The imports of ml::DeviceNx::initializeSDK (0x710070de6c) and ml::DeviceNx::~DeviceNx (0x7100728d58) that include/nn does not declare, from their mangled
// names (nn::oe::Initialize(), nn::fs::SetAllocator(void *(*)(unsigned long), void (*)(void *, unsigned long)), nn::account::Initialize(),
// nn::time::Initialize(), nn::time::Finalize(), nn::hid::InitializeMouse()); the names and signatures follow open-ead/nnheaders.
namespace nn {
namespace oe {
void Initialize();
} // namespace oe
namespace fs {
void SetAllocator(void *(*allocate)(size_t size), void (*deallocate)(void *pointer, size_t size));
} // namespace fs
namespace account {
void Initialize();
} // namespace account
namespace time {
Result Initialize();
Result Finalize();
} // namespace time
namespace hid {
void InitializeMouse();
} // namespace hid
} // namespace nn

namespace ml {

bool DeviceNx::m_onceInitialize;

void DeviceNx::initializeSDK(const InitParam &param) {
  if (!m_onceInitialize) {
    nn::oe::Initialize();
    size_t size = param.unknown18;
    size_t alignment = param.unknown20;
    size_t address = reinterpret_cast<size_t>(malloc(alignment + size));
    device_detail::hMemFile = mtl::MemManager::create(reinterpret_cast<void *>((alignment + address - 1) & -alignment), size, "sdkFileMem", true);
    nn::fs::SetAllocator(device_detail::allocateFile, device_detail::deallocateFile);
    DevFileNxTh::initializeSDK(param);
    nn::account::Initialize();
    nn::time::Initialize();
    nn::hid::InitializeMouse();
    nn::hid::InitializeKeyboard();
    DevFileNxTh::initializeSave();
    m_onceInitialize = true;
  }
}

DeviceNx::~DeviceNx() {
  if (m_onceInitialize) {
    delete DevPerf::get();
    DevSetting::finalize();
    delete DevSetting::get();
    nn::time::Finalize();
    m_onceInitialize = false;
  }
}

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Game address of its user: DeviceNx::createDevice, 0x7100728f44. Forms tried without the two helpers (270 instructions in the game):
// `mem` declared and passed to each `new` directly (271 instructions: the game loads the handle once before each `if` and keeps it in a register over the
// calls, the direct form reloads it before every `new`), and `mem` assigned from getWorkMem (270, but with the handle in x23 instead of the game's x21).
// The handle taken by value is what puts the load before the `if`, as it does in the game.
void createDevPerf(WorkObj *parent, mtl::ALLOC_HANDLE mem) {
  if (DevPerf::get() == nullptr) {
    DevPerf *perf = WorkUtil::createWork<DevPerf>("DevPerfNx", parent, false);
    perf->unknown1b0 = new (mem, nullptr, 0, alignof(DevPerfNx)) DevPerfNx();
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Game address of its user: DeviceNx::createDevice, 0x7100728f44. The forms tried are those of createDevPerf.
void createDevSetting(mtl::ALLOC_HANDLE mem) {
  if (DevSetting::get() == nullptr) {
    DevSetting *setting = new (mem, nullptr, 0, alignof(DevSetting)) DevSetting();
    setting->unknown08 = new (mem, nullptr, 0, alignof(DevSettingNx)) DevSettingNx();
  }
}

} // namespace

void DeviceNx::createDevice() {
  mtl::ALLOC_HANDLE mem = WorkRootState::getWorkMem();
  createDevPerf(this, mem);
  createDevSetting(mem);
  DevSetting::initialize();
  if (DevClock::get() == nullptr) {
    WorkUtil::createWork<DevClockNx>("DevClock", this, false);
  }
  if (DevFileTh::get() == nullptr) {
    WorkUtil::createWork<DevFileTh>("DevFile", this, false);
  }
  if (DevGraph::get() == nullptr && !dg::s_bIgnore) {
    WorkUtil::createWork<DevGraphNx>("DevGraphNx", this, false);
  }
  if (DevFont::get() == nullptr) {
    WorkUtil::createWork<DevFontNx>("DevFontNx", this, false);
  }
  if (DevPad::get() == nullptr) {
    WorkUtil::createWork<DevPadNx>("DevPadNx", this, false);
  }
  if (DevTouch::get() == nullptr) {
    WorkUtil::createWork<DevTouchNx>("DevTouchNx", this, false);
  }
}

void DeviceNx::createDevicePort(const char *name) {}

} // namespace ml
