#include "device/nx/dev_touch_nx.h"

#include <math.h>

#include "ml/work_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"
#include "mtl/alloc_handle.h"
#include "nn/hid.h"

namespace ml {

DevTouchNx::DevTouchNx(const char *name, WorkObj *parent) : DevTouch(name, parent), unknown7d0(new (WorkUtil::getWorkMem(), nullptr, 0, 8) Impl) {}

int DevTouchNx::Impl::findIDIndex(int id, const nn::hid::TouchScreenState<16> &state) {
  for (int i = 0; i < state.count; i++) {
    if (state.touches[i].fingerId == id) {
      return i;
    }
  }
  return -1;
}

void DevTouchNx::Impl::update(DevTouchNx *touch) {
  nn::hid::TouchScreenState<16> states[16] = {};
  int stateCount = nn::hid::GetTouchScreenStates(states, 16);
  for (int i = 0; i < unknown00.count; i++) {
    const nn::hid::TouchState &last = unknown00.touches[i];
    if (findIDIndex(last.fingerId, states[0]) < 0) {
      touch->itUp(last.fingerId, last.x, last.y);
    }
  }
  for (int i = 0; i < states[0].count; i++) {
    int id = states[0].touches[i].fingerId;
    if (findIDIndex(id, unknown00) < 0) {
      touch->itDown(id, states[0].touches[i].x, states[0].touches[i].y);
      continue;
    }
    mm::Pnt<int> sum(0, 0);
    int num = 0;
    for (int j = 0; j < stateCount; j++) {
      if (states[j].samplingNumber <= unknown00.samplingNumber) {
        break;
      }
      int index = findIDIndex(id, states[j]);
      if (index >= 0) {
        sum.x += states[j].touches[index].x;
        sum.y += states[j].touches[index].y;
        num++;
      }
    }
    if (num > 0) {
      f32 x = static_cast<f32>(sum.x) / num;
      f32 y = static_cast<f32>(sum.y) / num;
      DevTouchInfo *info = DevTouch::getInfo(touch->getContactIndex(id));
      if (fabsf(x - info->unknown30.x) >= 0.5f || fabsf(y - info->unknown30.y) >= 0.5f) {
        touch->itMove(id, x, y);
      }
    }
  }
  unknown00 = states[0];
}

void DevTouchNx::updateDevice() { unknown7d0->update(this); }

bool DevTouchNx::createDevice() {
  nn::hid::InitializeTouchScreen();
  return true;
}

void DevTouchNx::releaseDevice() {}

} // namespace ml

// WorkUtil::createWork<DevTouchNx> (0x71007295c4) inlines the constructors of DevTouch and DevTouchNx, which are in this unit (device.cpp).
template ml::DevTouchNx *ml::WorkUtil::createWork<ml::DevTouchNx>(const char *, ml::WorkObj *, bool);
