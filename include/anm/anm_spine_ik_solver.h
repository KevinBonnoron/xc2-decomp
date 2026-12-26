#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

struct QsTransform;

class SpineIKSolver {
public:
  // Layout evidence: fw::SpineIkSolver passes the bones and floats at 0x34 to 0x4c of itself.
  struct Description {
    u16 unknown00; // Inferred role: bone index; original member name unknown.
    u16 unknown02; // Inferred role: end bone index; original member name unknown.
    f32 unknown04; // Inferred role: angle threshold of the bone; original member name unknown.
    f32 unknown08; // Inferred role: angle threshold of the end bone; original member name unknown.
    f32 unknown0c; // Inferred role: response of the bone; original member name unknown.
    f32 unknown10; // Inferred role: response of the end bone; original member name unknown.
    f32 unknown14; // Inferred role: limit angle of the bone; original member name unknown.
    f32 unknown18; // Inferred role: limit angle of the end bone; original member name unknown.
  };

  // Layout evidence: fw::SpineIkSolver::calcIK (1.0.0: 0x71001886d8) fills two vectors and two floats.
  struct Input {
    mm::Vec3 unknown00; // Inferred role: target; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: front in model space; original member name unknown.
    f32 unknown20;      // Inferred role: weight; original member name unknown.
    f32 unknown24;      // Inferred role: weight; original member name unknown.
  };

  // Layout evidence: the three words fw::SpineIkSolver::calcIK clears before the call and reads after it.
  struct Output {
    Output() : unknown00(0), unknown04(0.0f), unknown08(0.0f) {}

    u32 unknown00; // Inferred role: bit 0 and 1 tell that the bone and the end bone were solved; original member name unknown.
    f32 unknown04; // Inferred role: unknown; original member name unknown.
    f32 unknown08; // Inferred role: unknown; original member name unknown.
  };

  static void solve(const Description &description, const Input &input, QsTransform *transform, QsTransform *endTransform, Output *output);
};

static_assert(sizeof(SpineIKSolver::Description) == 0x1c, "");
static_assert(offsetof(SpineIKSolver::Input, unknown20) == 0x20, "");
static_assert(sizeof(SpineIKSolver::Output) == 0xc, "");

} // namespace anm
