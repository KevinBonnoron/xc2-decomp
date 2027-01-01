#include "anm/anm_additive_info.h"

#include "anm/anm_asm_state.h"
#include "mm_math/mm_math.h"

namespace anm {

// Inferred role: elapsed time and phase of an ease that ends; original name unknown.
// Decision 2026-11-14 #20: the pair is stored as a unit (one 64-bit constant at 0x7100963918), not merged with 0x0c or 0x10.
static const AdditiveInfo::unknown001 unknown002 = {0.0f, 0};
// Inferred role: elapsed time and phase of an ease out that starts; original name unknown.
static const AdditiveInfo::unknown001 unknown003 = {0.0f, 2};

AdditiveInfo::AdditiveInfo() {
  unknown10 = INTERPOLATE_TYPE_UNKNOWN_1;
  unknown14.unknown00.unknown00 = 0.0f;
  unknown14.unknown08 = 1.0f;
  unknown20 = 1.0f;
  unknown08 = 0.01f;
  unknown14.unknown00.unknown04 = 0;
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
    unknown00->setWeight(unknown20 * weight);
    unknown14.unknown00.unknown04 = 0;
  } else {
    unknown08 = time;
    unknown0c = curve;
    unknown10 = type;
    unknown00->setWeight(0.0f);
    unknown14.unknown00.unknown04 = 1;
  }
  unknown14.unknown08 = weight;
  unknown14.unknown00.unknown00 = 0.0f;
}

void AdditiveInfo::easeOut(AsmBlender *blender, AsmListener *listener, f32 time, InterpolateType type, InterpolateCurve curve) {
  if (mm::fabs(time) < 1.1920929e-07f) {
    if (unknown00.get() != nullptr) {
      unknown00.get()->onLeave(listener);
      unknown00->dettach(blender);
      unknown00 = nullptr;
    }
    unknown14.unknown00 = unknown002;
  } else {
    unknown08 = time;
    unknown0c = curve;
    unknown10 = type;
    unknown14.unknown00 = unknown003;
  }
}

void AdditiveInfo::update(f32 deltaTime, AsmBlender *blender, AsmListener *listener) {
  if (unknown00.get() != nullptr && unknown14.unknown00.unknown04 != 0) {
    unknown004 ease = unknown14;
    ease.unknown00.unknown00 += deltaTime;
    unknown14 = ease;
    f32 rate = ease.unknown00.unknown00 / unknown08;
    if (ease.unknown00.unknown04 == 1) {
      if (rate >= 1.0f) {
        rate = 1.0f;
        unknown14.unknown00.unknown04 = 0;
      }
      if (unknown0c == INTERPOLATE_CURVE_UNKNOWN_1) {
        rate = 3.0f * (1.0f - rate) * rate * rate + rate * rate * rate;
      }
      unknown00->setWeight(rate * unknown14.unknown08 * unknown20);
    } else if (rate >= 1.0f) {
      unknown14.unknown00.unknown04 = 0;
      unknown00.get()->onLeave(listener);
      unknown00->dettach(blender);
      unknown00 = nullptr;
    } else {
      if (unknown0c == INTERPOLATE_CURVE_UNKNOWN_1) {
        rate = 3.0f * (1.0f - rate) * rate * rate + rate * rate * rate;
      }
      unknown00->setWeight((1.0f - rate) * unknown14.unknown08 * unknown20);
    }
  }
}

void AdditiveInfo::updateFrame(f32 deltaTime, AsmListener *listener) {
  // The state is not updated while unknown14.unknown00.unknown04 != 0 and unknown10 == 0; the game materialises that condition
  // (cmp at 0x7100963934, cset at 0x7100963938). The short-circuit forms measured branch instead and stop at
  // +0x4 with 10 or 11 instructions, so the bool stays.
  bool keepFrame = unknown14.unknown00.unknown04 != 0 && unknown10 == INTERPOLATE_TYPE_UNKNOWN_0;
  if (unknown00.get() != nullptr && !keepFrame) {
    unknown00->update(deltaTime, listener);
  }
}

} // namespace anm
