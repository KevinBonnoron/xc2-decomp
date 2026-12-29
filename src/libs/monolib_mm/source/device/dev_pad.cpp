#include "ml/dev_pad.h"

#include <string.h>

#include "ml/dev_clock.h"
#include "ml/dev_graph.h"
#include "ml/lib_main.h"
#include "ml/reslist.h"
#include "ml/work_system.h"
#include "mm_math/mm_math.h"

namespace ml {

DevPad::DevPad(const char *name, WorkObj *parent) : WorkObj(name, parent, 0), unknown1b8(), unknown1c0(), m_down(), m_up(), m_btn(), m_dbl() {
  for (int i = 0; i < 11; i++) {
    memcpy(unknown2c8[i], m_down, sizeof(m_down));
  }
  unknown530 = 0;
  DevClock::getClockNow(unknown538);
  m_lowAnalog = 0.15f;
  unknown034 repeat = {0.0f, 0.1f, 0};
  for (int i = 0; i < 11; i++) {
    unknown4ac[i] = repeat;
  }
}

void DevPad::setWirelessPadMax(u32 max) { s_nMaxWirelessPad = mm::min(5u, max); }

u32 DevPad::getWirelessPadMax() { return s_nMaxWirelessPad; }

int DevPad::getPadMax() { return 11; }

void DevPad::setRepeatTime(float time) {
  DevPad *pad = get();
  if (pad != nullptr) {
    time = time < 0.03f ? 0.03f : time;
    for (int i = 0; i < 11; i++) {
      pad->unknown4ac[i].unknown04 = time;
    }
  }
}

bool DevPad::isInitialized() {
  DevPad *pad = get();
  if (pad == nullptr || pad->wkIsWaitException()) {
    return false;
  }

  return pad->wkIsActive();
}

bool DevPad::isConnectPad(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->isLocalConnect(padNo);
  }

  return false;
}

u32 DevPad::getStylePad(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->getLocalStyle(padNo);
  }

  return 0;
}

int DevPad::getUserSelectPadID() {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->getLocalUserSelectPadID();
  }

  return 0;
}

bool DevPad::isDebugPad(int padNo) { return padNo == s_debugPadNo; }

u32 DevPad::getBtn(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_btn[padNo];
  }

  return 0;
}

u32 DevPad::getDown(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_down[padNo];
  }

  return 0;
}

u32 DevPad::getUp(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_up[padNo];
  }

  return 0;
}

u32 DevPad::getRepeat(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_repeat[padNo];
  }

  return 0;
}

u32 DevPad::getDbl(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_dbl[padNo];
  }

  return 0;
}

f32 DevPad::getALX(int padNo, bool isLowCut) {
  DevPad *pad = get();
  if (pad == nullptr) {
    return 0.0f;
  }

  f32 value = pad->getLocalALX(padNo);
  f32 lowAnalog = getLowAnalog();
  if (isLowCut && value < lowAnalog && value > -lowAnalog) {
    return 0.0f;
  }

  return value;
}

f32 DevPad::getLowAnalog() {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->m_lowAnalog;
  }

  return 0.0f;
}

f32 DevPad::getALY(int padNo, bool isLowCut) {
  DevPad *pad = get();
  if (pad == nullptr) {
    return 0.0f;
  }

  f32 value = pad->getLocalALY(padNo);
  f32 lowAnalog = getLowAnalog();
  if (isLowCut && value < lowAnalog && value > -lowAnalog) {
    return 0.0f;
  }

  return value;
}

f32 DevPad::getARX(int padNo, bool isLowCut) {
  DevPad *pad = get();
  if (pad == nullptr) {
    return 0.0f;
  }

  f32 value = pad->getLocalARX(padNo);
  f32 lowAnalog = getLowAnalog();
  if (isLowCut && value < lowAnalog && value > -lowAnalog) {
    return 0.0f;
  }

  return value;
}

f32 DevPad::getARY(int padNo, bool isLowCut) {
  DevPad *pad = get();
  if (pad == nullptr) {
    return 0.0f;
  }

  f32 value = pad->getLocalARY(padNo);
  f32 lowAnalog = getLowAnalog();
  if (isLowCut && value < lowAnalog && value > -lowAnalog) {
    return 0.0f;
  }

  return value;
}

void DevPad::playVibration(int padNo, const PadVibrationInfo &info) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->playLocalVibration(padNo, info);
  }
}

void DevPad::stopVibration(int padNo) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->stopLocalVibration(padNo);
  }
}

void DevPad::loadVibration(u32 id, void *data, unsigned long size) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->loadLocalVibration(id, data, size);
  }
}

void DevPad::setLowAnalog(f32 lowAnalog) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->m_lowAnalog = lowAnalog;
  }
}

void DevPad::initCaptureName(const char *name) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->setCaptureName(name);
  }
}

void DevPad::capturePad(bool isCapture) {
  DevPad *pad = get();
  if (pad != nullptr) {
    pad->setCapture(isCapture);
  }
}

bool DevPad::isCaprurePad() {
  DevPad *pad = get();
  if (pad != nullptr) {
    return pad->isCapture();
  }

  return false;
}

void DevPad::wkUpdate() {}

bool DevPad::wkStandbyLogin() {
  if (!dg::s_bIgnore && !createDevice()) {
    return false;
  }

  return WorkObj::wkStandbyLogin();
}

bool DevPad::wkStandbyLogout() {
  if (unknown60.size() == 0 && WorkSystem::get() == nullptr && LibMain::get() == nullptr) {
    releaseDevice();
    return WorkObj::wkStandbyLogout();
  }

  return false;
}

void DevPad::setCaptureName(const char *name) {}

void DevPad::setCapture(bool isCapture) {}

bool DevPad::isCapture() const { return false; }

void DevPad::playLocalVibration(int padNo, const PadVibrationInfo &info) {}

void DevPad::stopLocalVibration(int padNo) {}

void DevPad::loadLocalVibration(u32 id, void *data, unsigned long size) {}

void DevPad::updateLocal() {
  if (!wkIsWaitException() && wkIsActive()) {
    f32 time;
    DevClock::getTimeNow(time, unknown538);
    // Decision 62: on clock failure 0x71007175e4 branches past the write to v8 at 0x7100717688. The game passes it at 0x7100717694 and adds s8 at 0x710071787c.
    // Initialising time to zero or assigning zero on failure gives 314 instructions against 313.
    updateDevice(time);
    for (int i = 0; i < 11; i++) {
      u32 btn = getLocalBtn(i);
      u32 previous = unknown1c0[i];
      u32 down = m_down[i];
      unknown1c0[i] = m_btn[i];
      m_btn[i] = btn;
      m_down[i] = btn & ~previous & ~down;
      m_up[i] = (previous ^ btn) & ~btn & ~m_up[i];
    }
    for (int i = 0; i < 11; i++) {
      unknown2c8[unknown530][i] = m_down[i];
    }
    unknown530 = unknown530 > 9 ? 0 : unknown530 + 1;
    for (int i = 0; i < 11; i++) {
      u32 down = 0;
      for (int j = unknown530; j < unknown530 + 10; j++) {
        down |= unknown2c8[j % 11][i];
      }
      m_dbl[i] = m_down[i] & down;
    }
    for (u32 i = 0; i < 11; i++) {
      unknown034 &repeat = unknown4ac[i];
      m_repeat[i] = getDown(i);
      if (getBtn(i) == 0) {
        repeat.unknown00 = 0.0f;
        repeat.unknown08 = 0;
      } else {
        repeat.unknown00 += time;
        if (repeat.unknown00 >= (repeat.unknown08 == 0 ? repeat.unknown04 * 5.0f : repeat.unknown04)) {
          repeat.unknown00 = 0.0f;
          m_repeat[i] |= getBtn(i);
          repeat.unknown08 = 1;
        }
      }
    }
    DevClock::getClockNow(unknown538);
  }
}

void DevPad::viBeginFrame() { updateLocal(); }

void DevPad::fnSubCpuUpdate(void *pad) { static_cast<DevPad *>(pad)->updateLocal(); }

} // namespace ml

template mm::mtl::PtrSingleton<ml::DevPad>::~PtrSingleton();
