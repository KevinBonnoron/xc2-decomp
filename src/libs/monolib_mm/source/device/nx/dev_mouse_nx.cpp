#include "device/nx/dev_mouse_nx.h"

#include <chrono>
#include <stdlib.h>

// Not declared in include/nn/hid.h: MouseState and GetMouseState follow open-ead nnheaders (nn/hid/hid_Mouse.h); the game reads the
// position at 0x8, the wheel delta at 0x18 and the buttons at 0x20 of its 0x28 bytes.
namespace nn {
namespace hid {

struct MouseButtonSet {
  u32 _00;
};

struct MouseAttributeSet {
  u32 _00;
};

struct MouseState {
  s64 samplingNumber;
  s32 x;
  s32 y;
  s32 deltaX;
  s32 deltaY;
  s32 wheelDeltaX;
  s32 wheelDeltaY;
  MouseButtonSet buttons;
  MouseAttributeSet attributes;
};

void GetMouseState(MouseState *state);

} // namespace hid
} // namespace nn

namespace ml {

// The click states are assigned again in the body: with plain members, or with the constructor alone, the zeros of the states merge with those of the queue before them.
DevMouseNx::DevMouseNx(const char *name, WorkObj *parent) : DevMouse(name, parent) {
  unknown310 = unknown002();
  unknown320 = unknown002();
  unknown330 = unknown002();
}

DevMouseNx::~DevMouseNx() {}

// The three button blocks are written out: a helper that takes the double click flag, its time and the limit gives 41 differing rows
// (measured, 270 instructions in both).
void DevMouseNx::updateDevice() {
  nn::hid::MouseState state = {};
  nn::hid::GetMouseState(&state);
  double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
  if (unknown340.full()) {
    unknown340.pop_back();
  }
  unknown340.push_front(mm::Pnt<int>(state.x, state.y));
  if (unknown340.size() > 1) {
    int count = 0;
    int sumX = 0;
    int sumY = 0;
    for (mm::Pnt<int> &pos : unknown340) {
      if (abs(pos.x - state.x) > 3 || abs(pos.y - state.y) > 3) {
        break;
      }
      sumX += pos.x;
      sumY += pos.y;
      count++;
    }
    if (count > 1) {
      state.x = static_cast<int>((static_cast<f32>(sumX) + 0.5f) / static_cast<f32>(count));
      state.y = static_cast<int>((static_cast<f32>(sumY) + 0.5f) / static_cast<f32>(count));
    }
  }
  if (state.x == 0 && state.y == 0) {
    unknown1fc = false;
    DevMouse::updateDevice();
    return;
  }
  unknown1fc = true;
  imPos(static_cast<s16>(state.x), static_cast<s16>(state.y));
  imWheel(state.wheelDeltaX);
  u32 buttons = state.buttons._00 & 7;
  bool wasLeft = !unknown200.empty() && (unknown200.front().unknown00 & 1);
  if (!(buttons & 1)) {
    if (wasLeft) {
      imLButtonUp();
    }
  } else if (!wasLeft) {
    imLButtonDown();
    if (unknown310.unknown00 && now - unknown310.unknown08 < 0.2) {
      imLButtonDbl();
      unknown310.unknown00 = false;
      unknown310.unknown08 = now;
    } else {
      unknown310.unknown00 = true;
      unknown310.unknown08 = now;
    }
  }
  bool wasRight = !unknown200.empty() && (unknown200.front().unknown00 & 2);
  if (!(buttons & 2)) {
    if (wasRight) {
      imRButtonUp();
    }
  } else if (!wasRight) {
    imRButtonDown();
    if (unknown320.unknown00 && now - unknown320.unknown08 < 0.2) {
      imRButtonDbl();
      unknown320.unknown00 = false;
      unknown320.unknown08 = now;
    } else {
      unknown320.unknown00 = true;
      unknown320.unknown08 = now;
    }
  }
  bool wasMiddle = !unknown200.empty() && (unknown200.front().unknown00 & 4);
  if (!(buttons & 4)) {
    if (wasMiddle) {
      imMButtonUp();
    }
  } else if (!wasMiddle) {
    imMButtonDown();
    if (unknown330.unknown00 && now - unknown330.unknown08 < 0.3) {
      imMButtonDbl();
      unknown330.unknown00 = false;
      unknown330.unknown08 = now;
    } else {
      unknown330.unknown00 = true;
      unknown330.unknown08 = now;
    }
  }
  if (unknown200.full()) {
    unknown200.pop_back();
  }
  unknown001 entry;
  entry.unknown00 = buttons;
  entry.unknown08 = now;
  unknown200.push_front(entry);
  DevMouse::updateDevice();
}

bool DevMouseNx::createDevice() { return true; }

void DevMouseNx::releaseDevice() {}

} // namespace ml
