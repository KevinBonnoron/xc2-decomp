#pragma once
#include <stddef.h>

#include "anm/anm_asm_state.h"
#include "anm/anm_res_state_data.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace anm {

class AsmBlender;
class AsmListener;

class AdditiveInfo {
public:
  // Inferred role: elapsed time and phase of an ease, assigned as one 8 byte value (the game stores both with one 64-bit
  // constant at 0x7100963918, while 0x0c and 0x10 are stored separately); original type name unknown.
  struct unknown001 {
    f32 unknown00; // Inferred role: elapsed time; original member name unknown.
    s32 unknown04; // Inferred role: ease phase (0 none, 1 in, 2 out); original member name unknown.
  };

  // Inferred role: state of an ease; original type name unknown. update (0x7100963958) copies it, advances the copy and stores it back: that keeps its
  // early load of the target weight (0x1c), which no other reader of its entry block needs.
  struct unknown004 {
    unknown001 unknown00;
    f32 unknown08; // Inferred role: target weight; original member name unknown.
  };

  AdditiveInfo();
  void easeOut(AsmBlender *blender, AsmListener *listener, f32 time, InterpolateType type, InterpolateCurve curve);
  void easeIn(AsmBlender *blender, AsmListener *listener, mm::mtl::IntrusivePtr<AsmState> state, f32 time, f32 weight, InterpolateType type, InterpolateCurve curve);
  void update(f32 deltaTime, AsmBlender *blender, AsmListener *listener);
  void updateFrame(f32 deltaTime, AsmListener *listener);

  mm::mtl::IntrusivePtr<AsmState> unknown00; // Inferred role: state; original member name unknown.
  f32 unknown08;                             // Inferred role: ease time; original member name unknown.
  InterpolateCurve unknown0c;                // Inferred role: ease curve; original member name unknown.
  InterpolateType unknown10;                 // Inferred role: ease type; original member name unknown.
  unknown004 unknown14;
  f32 unknown20; // Inferred role: weight scale; original member name unknown.
};

static_assert(offsetof(AdditiveInfo::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(AdditiveInfo, unknown08) == 0x08, "");
static_assert(offsetof(AdditiveInfo, unknown0c) == 0x0c, "");
static_assert(offsetof(AdditiveInfo, unknown10) == 0x10, "");
static_assert(offsetof(AdditiveInfo, unknown14) == 0x14, "");
static_assert(offsetof(AdditiveInfo::unknown004, unknown08) == 0x08, "");
static_assert(offsetof(AdditiveInfo, unknown20) == 0x20, "");
static_assert(sizeof(AdditiveInfo) == 0x28, "");

} // namespace anm
