#include "device/nx/dev_touch_nx.h"

#include "ml/work_util.h"
#include "mtl/alloc_handle.h"
#include "nn/hid.h"

// Layout from ml::DevTouchNx::Impl::findIDIndex (count at 0x08, touches from 0x10 with 0x28 bytes each, the finger id at 0x0c of
// a touch) and from the size of DevTouchNx::Impl (0x290); the names are those of nnheaders. include/nn/hid.h does not declare them.
namespace nn {
namespace hid {
struct TouchState {
  s64 deltaTime;
  u32 attributes;
  u32 fingerId;
  u32 x;
  u32 y;
  u32 diameterX;
  u32 diameterY;
  s32 rotationAngle;
  u8 _24[4];
};

template <size_t N> struct TouchScreenState {
  s64 samplingNumber;
  s32 count;
  u8 _0c[4];
  TouchState touches[N];
};

static_assert(sizeof(TouchState) == 0x28, "");
static_assert(sizeof(TouchScreenState<16>) == 0x290, "");
} // namespace hid
} // namespace nn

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

void DevTouchNx::updateDevice() { unknown7d0->update(this); }

bool DevTouchNx::createDevice() {
  nn::hid::InitializeTouchScreen();
  return true;
}

void DevTouchNx::releaseDevice() {}

} // namespace ml

// WorkUtil::createWork<DevTouchNx> (0x71007295c4) inlines the constructors of DevTouch and DevTouchNx, which are in this unit (device.cpp).
template ml::DevTouchNx *ml::WorkUtil::createWork<ml::DevTouchNx>(const char *, ml::WorkObj *, bool);
