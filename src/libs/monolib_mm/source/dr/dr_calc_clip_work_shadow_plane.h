#pragma once
#include <stddef.h>

#include "dr/dr_calc_clip_work.h"
#include "mm_math/mm_plane.h"
#include "types.h"

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

class DrCalcClipWorkShadowPlane : public DrCalcClipWork {
public:
  DrCalcClipWorkShadowPlane();
  ~DrCalcClipWorkShadowPlane();
  void setMatrix(const mm::Mat44 &matrix);
  bool clipTest(const mm::Vec3 &position, f32 radius) const override;
  int clipTypeTest(const mm::Vec3 &position, f32 radius) const override;

  mm::Plane unknown10[4]; // Inferred role: clip planes; original member name unknown.
};

static_assert(offsetof(DrCalcClipWorkShadowPlane, unknown10) == 0x10, "");
static_assert(sizeof(DrCalcClipWorkShadowPlane) == 0x90, "");

} // namespace ml
