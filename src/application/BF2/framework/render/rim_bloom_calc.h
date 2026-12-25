#pragma once
#include <stddef.h>

#include "mm_math/mm_col3.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace fw {

// Layout evidence: getVal (1.0.0: 0x7100175e90) indexes the channels with a stride of 0x420 and reads the keys 0x18 bytes into a channel;
// calcEndFrame (1.0.0: 0x710016f138) reads the key counts at 0x418, 0x838 and 0xc58 and keeps the largest last key time at 0xc80.
class RimBloomCalc {
public:
  // Inferred role: key of a curve, a cubic Hermite segment starts at it; original type name unknown.
  struct unknown001 {
    f32 unknown00; // Inferred role: time; original member name unknown.
    f32 unknown04; // Inferred role: value; original member name unknown.
    f32 unknown08; // Inferred role: tangent entering the key; original member name unknown.
    f32 unknown0c; // Inferred role: tangent leaving the key; original member name unknown.
  };

  // Inferred role: curve of one channel; original type name unknown.
  struct unknown002 {
    mm::mtl::FixStr<16> unknown00;                  // Inferred role: channel name; original member name unknown.
    mm::mtl::FixedVector<unknown001, 64> unknown18; // Inferred role: keys; original member name unknown.
  };

  // Inferred role: header of the rim bloom file, copied as it is; original type name unknown.
  struct unknown003 {
    f32 unknown00[3]; // Inferred role: rim color; original member name unknown.
    f32 unknown0c;    // Inferred role: after image alpha; original member name unknown.
    f32 unknown10;    // Inferred role: after image emissive; original member name unknown.
    f32 unknown14;    // Inferred role: after image scale; original member name unknown.
    f32 unknown18;    // Inferred role: loop start time; original member name unknown.
    f32 unknown1c;    // Inferred role: loop end time; original member name unknown.
    // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
    // Its only user is EffectManager::getAfterImageParams (0x7100175654). Forms tried without it: references and pointers to the headers or to the curves with
    // the values written one by one (11 register rows each), a mm::Col3 copy (27 instructions), a member of RimBloomCalc instead of the header (merged loads).
    void copyAfterImage(mm::Col3 &color, f32 &alpha, f32 &emissive, f32 &scale) const {
      color = mm::Col3(unknown00[0], unknown00[1], unknown00[2]);
      alpha = unknown0c;
      emissive = unknown10;
      scale = unknown14;
    }
  };

  RimBloomCalc() : unknownc80(0.0f) {}
  f32 getVal(f32 time, u32 channel) const;
  void calcEndFrame();
  f32 calcValFromCurve(f32 time, u32 channel) const;

  unknown002 unknown00[3];
  unknown003 unknownc60; // Inferred role: header of the rim bloom file; original member name unknown.
  f32 unknownc80;        // Inferred role: time of the last key of all channels; original member name unknown.
};

static_assert(sizeof(RimBloomCalc::unknown001) == 0x10, "");
static_assert(offsetof(RimBloomCalc::unknown002, unknown18) == 0x18, "");
static_assert(sizeof(RimBloomCalc::unknown002) == 0x420, "");
static_assert(offsetof(RimBloomCalc, unknownc60) == 0xc60, "");
static_assert(offsetof(RimBloomCalc, unknownc80) == 0xc80, "");

} // namespace fw
