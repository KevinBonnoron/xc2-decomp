#include "device/nx/dev_pad_nx.h"

#include "mm_math/mm_math.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep
#include "nn/hid.h"

namespace ml {

void DevPadNx::Impl::stateUpdate(f32 time) {
  if (unknown20 == 2) {
    updateNpad();
  }
}

void DevPadNx::Impl::updatePad(f32 time) { updateNpad(); }

void DevPadNx::Impl::stopVibration(PadData &data) {
  if (data.unknown14 && data.unknown7c && (data.m_localStyle | 2) == 3) {
    u32 id = data.m_padVibrationInfo.unknown00;
    if (id != 0) {
      nn::hid::VibrationPlayer *player = getVibPlayer(id);
      if (player != nullptr && player->IsLoaded()) {
        player->Stop();
        data.unknown110.Disconnect();
        data.unknown148.Disconnect();
        data.m_padVibrationInfo = PadVibrationInfo(0);
        data.unknown78 = 0.0f;
        data.unknown7c = false;
        data.unknown7d = false;
      }
    }
  }
}

void DevPadNx::Impl::updateDebugPad(PadData &data) {
  data.m_localBtn = 0;
  data.m_localALX = 0.0f;
  data.m_localALY = 0.0f;
  data.m_localARX = 0.0f;
  data.m_localARY = 0.0f;
  nn::hid::DebugPadState state;
  nn::hid::GetDebugPadState(&state);
  data.unknown14 = (state.mAttributes & 1) != 0;
  data.m_localStyle = 4;
  if (state.mButtons & (1 << 0)) {
    data.m_localBtn |= unknown001_2;
  }
  if (state.mButtons & (1 << 1)) {
    data.m_localBtn |= unknown001_1;
  }
  if (state.mButtons & (1 << 2)) {
    data.m_localBtn |= unknown001_3;
  }
  if (state.mButtons & (1 << 3)) {
    data.m_localBtn |= unknown001_0;
  }
  if (state.mButtons & (1 << 4)) {
    data.m_localBtn |= unknown001_4;
  }
  if (state.mButtons & (1 << 5)) {
    data.m_localBtn |= unknown001_5;
  }
  if (state.mButtons & (1 << 6)) {
    data.m_localBtn |= unknown001_6;
  }
  if (state.mButtons & (1 << 7)) {
    data.m_localBtn |= unknown001_7;
  }
  if (state.mButtons & (1 << 12)) {
    data.m_localBtn |= unknown001_13;
  }
  if (state.mButtons & (1 << 10)) {
    data.m_localBtn |= unknown001_15;
  }
  if (state.mButtons & (1 << 11)) {
    data.m_localBtn |= unknown001_12;
  }
  if (state.mButtons & (1 << 13)) {
    data.m_localBtn |= unknown001_14;
  }
  if (state.mButtons & (1 << 8)) {
    data.m_localBtn |= unknown001_9;
  }
  if (state.mButtons & (1 << 9)) {
    data.m_localBtn |= unknown001_8;
  }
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

nn::hid::VibrationPlayer *DevPadNx::Impl::getVibPlayer(u32 id) {
  if (id - 1 < 0x3f) {
    return &unknown38[id].unknown18;
  }
  return nullptr;
}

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

template void mm::mtl::Delegate<void(float)>::memberFuncInvoker<ml::DevPadNx::Impl>(const mm::mtl::Delegate<void(float)> *, float);
