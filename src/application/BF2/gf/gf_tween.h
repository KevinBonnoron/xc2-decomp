#pragma once
#include <stddef.h>

#include "types.h"

namespace gf {

// Layout evidence: the constructors of GfFieldLocalSteer (0x710033f554) and GfFieldMoveSpeed (0x710034141c) store the
// TGfTween<float> vtable and initialize the members at 0x10 and 0x14 with 0.5 and 0.
template <typename T> class TGfTween {
public:
  TGfTween() : unknown10(0.5f), unknown14(0.0f) {}
  virtual ~TGfTween() {}

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives
  // a symbol. Role: restarts the tween. User: gf::GfFieldLocalSteer::update (1.0.0: 0x710033f9a8), which calls it twice; the four stores written at both calls
  // give 318 of 319 aligned instructions.
  void start(T from, T to, f32 duration) {
    unknown08 = from;
    unknown0c = to;
    unknown10 = duration;
    unknown14 = 0.0f;
  }

  T unknown08;   // Inferred role: start value; original member name unknown.
  T unknown0c;   // Inferred role: end value; original member name unknown.
  f32 unknown10; // Role and original member name unknown.
  f32 unknown14; // Role and original member name unknown.
};

// GfEnemyFieldMoveSpeed (0x710034171c) initializes four floats. Its update advances a value by a rate, not a time by a delta.
// Inheriting TGfTween<f32> aliases the destructor at vtable +0x10 to 0x7100343588; the game points to 0x7100343580.
class GfSpeedTween {
public:
  GfSpeedTween() : unknown08(0.0f), unknown0c(1.0f), unknown10(0.0f), unknown14(0.5f) {}
  virtual ~GfSpeedTween() {}

  f32 unknown08; // Inferred role: start value; original member name unknown.
  f32 unknown0c; // Inferred role: target value; original member name unknown.
  f32 unknown10; // Inferred role: current value; original member name unknown.
  f32 unknown14; // Inferred role: rate of change; original member name unknown.
};

static_assert(offsetof(GfSpeedTween, unknown08) == 0x08, "");
static_assert(offsetof(GfSpeedTween, unknown14) == 0x14, "");
static_assert(sizeof(GfSpeedTween) == 0x18, "");

} // namespace gf
