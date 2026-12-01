#include "anm/anm_additive_info.h"

#include "anm/anm_asm_state.h"
#include "mm_math/mm_math.h"

namespace anm {

AdditiveInfo::AdditiveInfo() {
  unknown10 = INTERPOLATE_TYPE_UNKNOWN_1;
  unknown14 = 0.0f;
  unknown1c = 1.0f;
  unknown20 = 1.0f;
  unknown08 = 0.01f;
  unknown18 = 0;
  unknown0c = INTERPOLATE_CURVE_UNKNOWN_0;
}

void AdditiveInfo::easeIn(AsmBlender *blender, AsmListener *listener, mm::mtl::IntrusivePtr<AsmState> state, f32 time, f32 weight, InterpolateType type, InterpolateCurve curve) {
  if (unknown00.get() != nullptr) {
    unknown00.get()->onLeave(listener);
    unknown00->dettach(blender);
    unknown00 = nullptr;
  }
  unknown00 = state;
  unknown00->setLocalTime(0.0f);
  unknown00->attach(blender);
  unknown00->onEnter(listener);
  if (mm::fabs(time) < 1.1920929e-07f) {
    AsmState *current = unknown00.operator->();
    current->unknown24 = unknown20 * weight;
    current->onSetWeight();
    unknown18 = 0;
  } else {
    unknown08 = time;
    unknown0c = curve;
    unknown10 = type;
    AsmState *current = unknown00.operator->();
    current->unknown24 = 0.0f;
    current->onSetWeight();
    unknown18 = 1;
  }
  unknown1c = weight;
  unknown14 = 0.0f;
}

void AdditiveInfo::updateFrame(f32 deltaTime, AsmListener *listener) {
  // The state is not updated while unknown18 != 0 and unknown10 == 0; the game materialises that condition
  // (cmp at 0x7100963934, cset at 0x7100963938). The short-circuit forms measured branch instead and stop at
  // +0x4 with 10 or 11 instructions, so the bool stays.
  bool keepFrame = unknown18 != 0 && unknown10 == INTERPOLATE_TYPE_UNKNOWN_0;
  if (unknown00.get() != nullptr && !keepFrame) {
    unknown00->update(deltaTime, listener);
  }
}

} // namespace anm
