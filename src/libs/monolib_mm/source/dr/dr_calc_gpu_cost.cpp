#include "dr/dr_calc_gpu_cost.h"

namespace ml {

DrCalcGpuCost::DrCalcGpuCost() {
  // The game's constructor holds the folded result of setupParms(1.0f, 1.0f) (0x71008aa144, 32 instructions: stores 0x04, 0x30, 0x34, 0x10 to 0x1c, 0x38, the
  // two flags, then the call of setupParms).
  unknown04 = 95.0f;
  unknown30 = 0.1f;
  unknown34 = 0;
  unknown10 = 0.94f;
  unknown14 = 1.0f;
  unknown18 = 0.6f;
  unknown1c = 0.84f;
  unknown38 = 0;
  m_autoReduction = false;
  unknown3c = false;
  setupParms(1.0f, 1.0f);
}

void DrCalcGpuCost::setupParms(f32 scaleX, f32 scaleY) {
  f32 maxX = unknown10 * scaleX;
  f32 maxY = unknown14 * scaleY;
  f32 minX = unknown18 * scaleX;
  f32 minY = unknown1c * scaleY;
  unknown08 = unknown04 * 0.95f;
  unknown0c = unknown04 * 0.89f;
  unknown28 = (maxX - minX) / 5.0f;
  unknown2c = (maxY - minY) / 5.0f;
  // Both rounded values are s32 locals declared before either scale is stored (ruling 4, measured as the only matching order): the game converts both before the first store
  // (0x71008aa22c, 54 = 54 instructions, `fcvtzs w8` and `fcvtzs w9` ahead of `stp s1, s5, [x0, #0x28]` and the scale stores). With the conversions written inside the stores the
  // schedule has both fmul before both fcvtzs (20 differing lines); with each local declared right before its own store there is no match either.
  s32 hundredthsX = static_cast<s32>((maxX - unknown28 * static_cast<f32>(unknown34)) * 100.0f);
  s32 hundredthsY = static_cast<s32>((maxY - unknown2c * static_cast<f32>(unknown34)) * 100.0f);
  unknown20 = static_cast<f32>(hundredthsX) * 0.01f;
  unknown24 = static_cast<f32>(hundredthsY) * 0.01f;
  if (minX > unknown20) {
    unknown20 = minX;
  } else if (maxX < unknown20) {
    unknown20 = maxX;
  }
  if (minY > unknown24) {
    unknown24 = minY;
  } else if (maxY < unknown24) {
    unknown24 = maxY;
  }
}

DrCalcGpuCost::~DrCalcGpuCost() {}

} // namespace ml
