#include "device/nx/dev_pad_nx.h"
#include "mtl/mem_release.h"

#include <string.h>
#include <type_traits>

#include "ml/critical_section.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm_math/mm_math.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "nn/hid.h"
#include "nn/os.h"
#include "nn/time_span.h"

namespace ml {

namespace pad_detail {

// Inferred role: shared vibration lock; original name unknown. All three specializations use 0x71014b9d20.
static CriticalSection &unknown005() {
  static CriticalSection sect;
  return sect;
}

bool g_IsQuitRequired;
nn::os::ThreadType g_thread;
nn::os::TimerEventType g_TimerEvent;
alignas(0x1000) u8 g_ThreadStack1[0x2000];

void VibrationNodeThreadFunction(void *argument) {
  while (!g_IsQuitRequired) {
    nn::os::WaitTimerEvent(&g_TimerEvent);
    {
      CS lock(unknown005());
      nn::hid::VibrationNode::Update();
    }
  }
  nn::os::StopTimerEvent(&g_TimerEvent);
}

void initializeVidThread() {
  g_IsQuitRequired = false;
  nn::os::InitializeTimerEvent(&g_TimerEvent, nn::os::EventClearMode_AutoClear);
  nn::os::CreateThread(&g_thread, VibrationNodeThreadFunction, nullptr, g_ThreadStack1, sizeof(g_ThreadStack1), nn::os::DefaultThreadPriority);
  nn::os::StartThread(&g_thread);
  nn::os::StartPeriodicTimerEvent(&g_TimerEvent, nn::hid::VibrationNode::DefaultVibrationSampleInterval, nn::hid::VibrationNode::DefaultVibrationSampleInterval);
}

void finalizeVidThread() {
  g_IsQuitRequired = true;
  nn::os::WaitThread(&g_thread);
  nn::os::DestroyThread(&g_thread);
  nn::os::FinalizeTimerEvent(&g_TimerEvent);
}

template <typename Set, typename Button> static inline void unknown006(u32 &btn, const Set &buttons, Button button, u32 flag) {
  if (buttons.Test(static_cast<int>(button))) {
    btn |= flag;
  }
}

} // namespace pad_detail

inline DevPadNx::Impl::Impl() : unknown4538(0), unknown453c(0), unknown4540(-1), unknown4544(-1), unknown4548(-1), unknown454c(0), unknown4550(0) {
  for (auto &pad : unknown3638) {
    pad.unknown004();
  }
  for (auto &pad : unknown3c38) {
    pad.unknown004();
  }
  unknown4538 = 0;
  unknown20 = 0;
  unknown0000.bind(this, &Impl::stateInitialize);
}

void DevPadNx::Impl::stateInitialize(f32 time) {
  nn::hid::InitializeNpad();
  initPad();
  pad_detail::initializeVidThread();
  unknown20 = 2;
  unknown0000.bind(this, &Impl::stateUpdate);
}

void DevPadNx::Impl::stateFinalize(f32 time) {
  pad_detail::finalizeVidThread();
  for (int i = 0; i < unknown453c; i++) {
    stopVibration(i < 4 ? unknown3638[i] : unknown43b8);
  }
  for (auto &entry : unknown38) {
    if (entry.unknown00 != nullptr) {
      entry.unknown18.Stop();
      MTL_SAFE_FREE(entry.unknown00);
    }
    entry.unknown08 = 0;
    entry.unknown10 = -1;
  }
  unknown0000 = {};
}

void DevPadNx::Impl::release() {
  unknown20 = 4;
  unknown0000.bind(this, &Impl::stateFinalize);
  // Written out as in Impl::Impl and initPad: as a member helper called three times it is not inlined (release 9 instructions against 184).
  for (auto &pad : unknown3638) {
    pad.unknown004();
  }
  for (auto &pad : unknown3c38) {
    pad.unknown004();
  }
}

void DevPadNx::Impl::initPad() {
  // Supported Npad ids at 0x7100f66f80.
  const u32 ids[] = {0, 1, 2, 0x20};
  memcpy(unknown24, ids, sizeof(ids));
  unknown4540 = -1;
  nn::hid::NpadStyleSet styles = {};
  styles.Set(static_cast<int>(nn::hid::NpadStyleTag::NpadStyleFullKey));
  styles.Set(static_cast<int>(nn::hid::NpadStyleTag::NpadStyleHandheld));
  nn::hid::SetSupportedNpadStyleSet(styles);
  nn::hid::SetSupportedNpadIdType(unknown24, 4);
  nn::hid::SetNpadJoyHoldType(nn::hid::NpadJoyHoldType::Horizontal);
  unknown453c = 4;
  for (auto &pad : unknown3638) {
    pad.unknown004();
  }
  for (auto &pad : unknown3c38) {
    pad.unknown004();
  }
}

void DevPadNx::Impl::stateUpdate(f32 time) {
  if (unknown20 == 2) {
    updateNpad();
  }
}

void DevPadNx::Impl::updatePad(f32 time) { updateNpad(); }

void DevPadNx::Impl::stopVibration(PadData &data) {
  if (data.m_localConnect && data.unknown7c && (data.m_localStyle == 1 || data.m_localStyle == 3)) {
    u32 id = data.m_padVibrationInfo.unknown00;
    if (id != 0) {
      nn::hid::VibrationPlayer *player = getVibPlayer(id);
      if (player != nullptr && player->IsLoaded()) {
        player->Stop();
        data.unknown110.Disconnect();
        data.unknown148.Disconnect();
        data.m_padVibrationInfo.unknown001();
        data.unknown78 = 0.0f;
        data.unknown7c = false;
        data.unknown7d = false;
      }
    }
  }
}

// Inferred role: stops the vibration of a pad and clears its input; original name unknown.
inline void DevPadNx::Impl::unknown007(PadData &data) {
  stopVibration(data);
  data.m_padVibrationInfo.unknown001();
  data.unknown78 = 0.0f;
  data.unknown7c = false;
  data.unknown7d = false;
  data.m_localStyle = 0;
  data.m_localBtn = 0;
  data.m_localALX = 0.0f;
  data.m_localALY = 0.0f;
  data.m_localARX = 0.0f;
  data.m_localARY = 0.0f;
  data.m_localConnect = false;
}

void DevPadNx::Impl::updateNpad() {
  using nn::hid::NpadStyleTag;
  unknown454c = 0;
  unknown4540 = -1;
  for (int i = 0; i < unknown453c; i++) {
    u32 id = unknown24[i];
    PadData &data = unknown3638[i];
    nn::hid::NpadStyleSet styles = nn::hid::GetNpadStyleSet(id);
    if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleFullKey))) {
      if (!data.m_localConnect) {
        initializeVibration<PadFullKeyState>(id, data);
      } else if (data.m_localStyle != 1) {
        unknown007(data);
        initializeVibration<PadHandheldState>(id, data);
      }
      unknown454c++;
    } else if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleJoyDual))) {
      if (!data.m_localConnect) {
        initializeVibration<PadJoyDualState>(id, data);
      } else if (data.m_localStyle != 2) {
        unknown007(data);
        initializeVibration<PadHandheldState>(id, data);
      }
      unknown454c++;
    } else if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleHandheld))) {
      if (!data.m_localConnect) {
        initializeVibration<PadHandheldState>(id, data);
      } else if (data.m_localStyle != 3) {
        unknown007(data);
        initializeVibration<PadHandheldState>(id, data);
      }
      unknown454c++;
    } else if (data.m_localConnect) {
      unknown007(data);
    }
  }

  for (int i = 0; i < unknown453c; i++) {
    u32 id = unknown24[i];
    nn::hid::NpadStyleSet styles = nn::hid::GetNpadStyleSet(id);
    PadData &data = unknown3638[i];
    if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleFullKey))) {
      nn::hid::NpadFullKeyState state;
      nn::hid::GetNpadState(&state, id);
      updateTpad(data, state);
      data.m_localStyle = 1;
    } else if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleJoyDual))) {
      nn::hid::NpadJoyDualState state;
      nn::hid::GetNpadState(&state, id);
      updateTpad(data, state);
      data.m_localStyle = 2;
    } else if (styles.Test(static_cast<int>(NpadStyleTag::NpadStyleHandheld))) {
      unknown4540 = i;
      nn::hid::NpadHandheldState state;
      nn::hid::GetNpadState(&state, id);
      updateTpad(data, state);
      data.m_localStyle = 3;
    }
  }
}

template <typename T> void DevPadNx::Impl::updateTpad(PadData &data, const T &state) {
  data.m_localBtn = 0;
  data.m_localALX = 0.0f;
  data.m_localALY = 0.0f;
  data.m_localARX = 0.0f;
  data.m_localARY = 0.0f;
  data.m_localConnect = true;
  using nn::hid::NpadButton;
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::A, UNKNOWN001_UNKNOWN_2);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::B, UNKNOWN001_UNKNOWN_1);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::X, UNKNOWN001_UNKNOWN_3);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Y, UNKNOWN001_UNKNOWN_0);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::L, UNKNOWN001_UNKNOWN_4);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::R, UNKNOWN001_UNKNOWN_5);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::ZL, UNKNOWN001_UNKNOWN_6);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::ZR, UNKNOWN001_UNKNOWN_7);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Right, UNKNOWN001_UNKNOWN_13);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Left, UNKNOWN001_UNKNOWN_15);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Up, UNKNOWN001_UNKNOWN_12);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Down, UNKNOWN001_UNKNOWN_14);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickL, UNKNOWN001_UNKNOWN_10);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickR, UNKNOWN001_UNKNOWN_11);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Plus, UNKNOWN001_UNKNOWN_9);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::Minus, UNKNOWN001_UNKNOWN_8);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::LeftSL, UNKNOWN001_UNKNOWN_19);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::LeftSR, UNKNOWN001_UNKNOWN_20);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::RightSL, UNKNOWN001_UNKNOWN_21);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::RightSR, UNKNOWN001_UNKNOWN_22);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickLRight, UNKNOWN001_UNKNOWN_24);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickLUp, UNKNOWN001_UNKNOWN_23);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickLLeft, UNKNOWN001_UNKNOWN_26);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickLDown, UNKNOWN001_UNKNOWN_25);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickRRight, UNKNOWN001_UNKNOWN_28);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickRUp, UNKNOWN001_UNKNOWN_27);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickRLeft, UNKNOWN001_UNKNOWN_30);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, NpadButton::StickRDown, UNKNOWN001_UNKNOWN_29);
  data.m_localALX = state.mAnalogStickL.mX * (1.0f / 32767.0f);
  data.m_localALY = state.mAnalogStickL.mY * (1.0f / 32767.0f);
  data.m_localARX = state.mAnalogStickR.mX * (1.0f / 32767.0f);
  data.m_localARY = state.mAnalogStickR.mY * (1.0f / 32767.0f);
  data.m_localALX = mm::clamp(-1.0f, data.m_localALX, 1.0f);
  data.m_localALY = mm::clamp(-1.0f, data.m_localALY, 1.0f);
  data.m_localARX = mm::clamp(-1.0f, data.m_localARX, 1.0f);
  data.m_localARY = mm::clamp(-1.0f, data.m_localARY, 1.0f);
}

template void DevPadNx::Impl::updateTpad(PadData &, const nn::hid::NpadFullKeyState &);
template void DevPadNx::Impl::updateTpad(PadData &, const nn::hid::NpadHandheldState &);
template void DevPadNx::Impl::updateTpad(PadData &, const nn::hid::NpadJoyDualState &);

void DevPadNx::Impl::updateDebugPad(PadData &data) {
  data.m_localBtn = 0;
  data.m_localALX = 0.0f;
  data.m_localALY = 0.0f;
  data.m_localARX = 0.0f;
  data.m_localARY = 0.0f;
  nn::hid::DebugPadState state;
  nn::hid::GetDebugPadState(&state);
  data.m_localConnect = (state.mAttributes & 1) != 0;
  data.m_localStyle = 4;
  using nn::hid::DebugPadButton;
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::A, UNKNOWN001_UNKNOWN_2);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::B, UNKNOWN001_UNKNOWN_1);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::X, UNKNOWN001_UNKNOWN_3);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Y, UNKNOWN001_UNKNOWN_0);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::L, UNKNOWN001_UNKNOWN_4);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::R, UNKNOWN001_UNKNOWN_5);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::ZL, UNKNOWN001_UNKNOWN_6);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::ZR, UNKNOWN001_UNKNOWN_7);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Right, UNKNOWN001_UNKNOWN_13);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Left, UNKNOWN001_UNKNOWN_15);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Up, UNKNOWN001_UNKNOWN_12);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Down, UNKNOWN001_UNKNOWN_14);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Start, UNKNOWN001_UNKNOWN_9);
  pad_detail::unknown006(data.m_localBtn, state.mButtons, DebugPadButton::Select, UNKNOWN001_UNKNOWN_8);
  data.m_localALX = state.mAnalogStickL.mX * (1.0f / 32767.0f);
  data.m_localALY = state.mAnalogStickL.mY * (1.0f / 32767.0f);
  data.m_localARX = state.mAnalogStickR.mX * (1.0f / 32767.0f);
  data.m_localARY = state.mAnalogStickR.mY * (1.0f / 32767.0f);
  // The game passes the lower limit as the value of mm::clamp and the stick as its minimum: the assertion mi <= ma
  // (line 819 of mm_math.h) tests the stick against 1.0f.
  data.m_localALX = mm::clamp(-1.0f, data.m_localALX, 1.0f);
  data.m_localALY = mm::clamp(-1.0f, data.m_localALY, 1.0f);
  data.m_localARX = mm::clamp(-1.0f, data.m_localARX, 1.0f);
  data.m_localARY = mm::clamp(-1.0f, data.m_localARY, 1.0f);
}

template <typename T> void DevPadNx::Impl::initializeVibration(u32 id, PadData &data) {
  if (data.unknown7d) {
    return;
  }
  data.unknown7d = true;
  CS lock(pad_detail::unknown005());
  using namespace nn::hid;
  VibrationDeviceHandle handles[std::is_same<T, PadJoyDualState>::value ? 1 : 2];
  NpadStyleSet styles = {};
  if (std::is_same<T, PadFullKeyState>::value) {
    styles.Set(static_cast<int>(NpadStyleTag::NpadStyleFullKey));
  } else if (std::is_same<T, PadHandheldState>::value) {
    styles.Set(static_cast<int>(NpadStyleTag::NpadStyleHandheld));
  } else {
    styles.Set(static_cast<int>(NpadStyleTag::NpadStyleJoyDual));
  }
  data.unknown1c = GetVibrationDeviceHandles(handles, ARRAY_COUNT(handles), id, styles);
  for (int i = 0; i < data.unknown1c; ++i) {
    auto &device = data.unknown20[i];
    InitializeVibrationDevice(handles[i]);
    GetVibrationDeviceInfo(&device.unknown04, handles[i]);
    device.unknown00 = handles[i];
    device.unknown0c = 0;
    device.unknown10[0] = 0.0f;
    device.unknown10[1] = 160.0f;
    device.unknown10[2] = 0.0f;
    device.unknown10[3] = 320.0f;
    if (device.unknown04.mPosition == VibrationDevicePosition::Left) {
      data.unknown80.SetVibrationDeviceHandle(handles[i]);
    } else if (device.unknown04.mPosition == VibrationDevicePosition::Right) {
      data.unknownc8.SetVibrationDeviceHandle(handles[i]);
    }
  }
}

template void DevPadNx::Impl::initializeVibration<DevPadNx::Impl::PadFullKeyState>(u32, PadData &);
template void DevPadNx::Impl::initializeVibration<DevPadNx::Impl::PadHandheldState>(u32, PadData &);
template void DevPadNx::Impl::initializeVibration<DevPadNx::Impl::PadJoyDualState>(u32, PadData &);

void DevPadNx::Impl::playVibration(PadData &data, const PadVibrationInfo &info) {
  // The game tests the previous id but stops the incoming one (0x7100726aec).
  if (unknown4550 != 0) {
    if (nn::hid::VibrationPlayer *player = getVibPlayer(info.unknown00)) {
      player->Stop();
    }
    unknown4550 = 0;
  }
  if (!data.m_localConnect || !data.unknown1c || (data.m_localStyle | 2) != 3) {
    return;
  }
  nn::hid::VibrationPlayer *player = getVibPlayer(info.unknown00);
  if (!player || !player->IsLoaded()) {
    return;
  }
  if (player->IsPlaying()) {
    player->Stop();
  }
  data.unknown110.Disconnect();
  data.unknown148.Disconnect();
  data.unknown110.Connect(player, &data.unknown80);
  data.unknown148.Connect(player, &data.unknownc8);
  nn::hid::VibrationModulation modulation;
  modulation = {{info.unknown08, info.unknown0c, info.unknown10, info.unknown14}};
  nn::hid::VibrationModulation silent;
  silent.unknown00[0] = 0.0f;
  silent.unknown00[1] = 1.0f;
  silent.unknown00[2] = 0.0f;
  silent.unknown00[3] = 1.0f;
  player->Play();
  unknown4550 = info.unknown00;
  if (data.unknown1c == 2) {
    if (info.unknown04 & 1) {
      data.unknown110.SetModulation(modulation);
    } else {
      data.unknown110.SetModulation(silent);
    }
    if (info.unknown04 & 2) {
      data.unknown148.SetModulation(modulation);
    } else {
      data.unknown148.SetModulation(silent);
    }
  } else {
    data.unknown110.SetModulation(modulation);
    data.unknown148.SetModulation(modulation);
  }
  data.m_padVibrationInfo = info;
  data.unknown78 = 0.0f;
  data.unknown7c = true;
}

void DevPadNx::Impl::loadVibration(u32 id, void *data, unsigned long size) {
  VibPlayerData &entry = unknown38[id];
  if (entry.unknown00 == nullptr) {
    entry.unknown10 = id;
    entry.unknown00 = mtl::MemManager::allocate(WorkRoot::getMemTMP(), size, 32, false, "no name", 0);
    entry.unknown08 = size;
    memcpy(entry.unknown00, data, size);
    entry.unknown18.Load(entry.unknown00, size);
    entry.unknown18.SetLoop(false);
  }
}

nn::hid::VibrationPlayer *DevPadNx::Impl::getVibPlayer(u32 id) {
  if (id - 1 < 0x3f) {
    return &unknown38[id].unknown18;
  }
  return nullptr;
}

DevPadNx::DevPadNx(const char *name, WorkObj *parent) : DevPad(name, parent), unknown548(new (WorkUtil::getWorkMem(), nullptr, 0, alignof(Impl)) Impl) {}

DevPadNx::~DevPadNx() {}

bool DevPadNx::isLocalConnect(int padNo) const { return unknown548->unknown003(padNo).m_localConnect; }

u32 DevPadNx::getLocalStyle(int padNo) const { return unknown548->unknown003(padNo).m_localStyle; }

int DevPadNx::getLocalUserSelectPadID() const {
  const Impl *impl = unknown548.operator->();
  return impl->unknown4544 != impl->unknown4540 ? impl->unknown4544 : 4;
}

u32 DevPadNx::getLocalBtn(int padNo) const { return unknown548->unknown003(padNo).m_localBtn; }

f32 DevPadNx::getLocalALX(int padNo) const { return unknown548->unknown003(padNo).m_localALX; }

f32 DevPadNx::getLocalALY(int padNo) const { return unknown548->unknown003(padNo).m_localALY; }

f32 DevPadNx::getLocalARX(int padNo) const { return unknown548->unknown003(padNo).m_localARX; }

f32 DevPadNx::getLocalARY(int padNo) const { return unknown548->unknown003(padNo).m_localARY; }

void DevPadNx::playLocalVibration(int padNo, const PadVibrationInfo &info) { unknown548->playVibration(unknown548->unknown003(padNo), info); }

void DevPadNx::stopLocalVibration(int padNo) { unknown548->stopVibration(unknown548->unknown003(padNo)); }

void DevPadNx::loadLocalVibration(u32 id, void *data, unsigned long size) { unknown548->loadVibration(id, data, size); }

void DevPadNx::setUserSelectControllerID(u32 id) {
  DevPadNx *pad = static_cast<DevPadNx *>(get());
  if (pad == nullptr) {
    return;
  }
  Impl *impl = pad->unknown548.operator->();
  impl->unknown4544 = -1;
  for (int i = 0; i < 4; i++) {
    if (impl->unknown24[i] == id) {
      impl->unknown4544 = i;
      break;
    }
  }
}

void DevPadNx::updateDevice(f32 time) {
  Impl *impl = unknown548.operator->();
  if (impl->unknown0000.isValid()) {
    impl->unknown0000(time);
  }
}

bool DevPadNx::createDevice() { return true; }

void DevPadNx::releaseDevice() { unknown548->release(); }

} // namespace ml
