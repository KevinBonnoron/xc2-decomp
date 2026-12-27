#pragma once

#include <stddef.h>

#include "ml/dev_touch.h"
#include "mm_mtl/unique_ptr.h"
#include "types.h"

// Layout from ml::DevTouchNx::Impl::findIDIndex (count at 0x08, touches from 0x10 with 0x28 bytes each, the finger id at 0x0c of
// a touch) and from the size of DevTouchNx::Impl (0x290); the names are those of nnheaders (https://github.com/open-ead/nnheaders). include/nn/hid.h does not declare them.
namespace nn {
namespace hid {
struct TouchState {
  s64 deltaTime;
  u32 attributes;
  s32 fingerId;
  s32 x;
  s32 y;
  s32 diameterX;
  s32 diameterY;
  s32 rotationAngle;
  u8 _24[4];
};

template <size_t N> struct TouchScreenState {
  s64 samplingNumber;
  s32 count;
  u8 _0c[4];
  TouchState touches[N];
};

template <size_t N> int GetTouchScreenStates(TouchScreenState<N> *outValues, int count);

static_assert(sizeof(TouchState) == 0x28, "");
static_assert(sizeof(TouchScreenState<16>) == 0x290, "");
} // namespace hid
} // namespace nn

namespace ml {
class WorkObj;

class DevTouchNx : public DevTouch {
public:
  // The size comes from the allocation in the constructor; the members are unknown.
  class Impl {
  public:
    void update(DevTouchNx *touch);
    int findIDIndex(int id, const nn::hid::TouchScreenState<16> &state);

    nn::hid::TouchScreenState<16> unknown00; // Inferred role: touch screen state of the last update; original member name unknown.
  };

  DevTouchNx(const char *name, WorkObj *parent);
  void updateDevice() override;
  bool createDevice() override;
  void releaseDevice() override;

  mm::mtl::UniquePtr<Impl> unknown7d0; // Inferred role: implementation; original member name unknown.
};

static_assert(sizeof(DevTouchNx::Impl) == 0x290, "");
static_assert(offsetof(DevTouchNx, unknown7d0) == 0x7d0, "");
static_assert(sizeof(DevTouchNx) == 0x7e0, "");

} // namespace ml
