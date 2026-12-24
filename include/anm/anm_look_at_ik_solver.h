#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

struct QsTransform;

class LookAtIKSolver {
public:
  // Layout evidence: solve (1.0.0: 0x710094d71c) asserts that the vectors at 0x0 and 0x20 of its first argument are not zero and reads the float at 0x30;
  // fw::LookAtIkSolver::resetLimit fills the three vectors and the angle.
  struct Limit {
    mm::Vec3 unknown00; // Inferred role: front of the bone, in the space of the bone; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: offset of the eye from the bone; original member name unknown.
    mm::Vec3 unknown20; // Inferred role: front in model space; original member name unknown.
    f32 unknown30;      // Inferred role: limit angle; original member name unknown.
  };

  // Layout evidence: solve reads four floats at 0x0 to 0xc and a vector at 0x10 of its last argument; fw::LookAtIkSolver::resetLimitParam fills the floats from the
  // degrees of its parameter.
  struct RangeLimit {
    f32 unknown00;      // Inferred role: limit angle up; original member name unknown.
    f32 unknown04;      // Inferred role: limit angle down; original member name unknown.
    f32 unknown08;      // Inferred role: limit angle left; original member name unknown.
    f32 unknown0c;      // Inferred role: limit angle right; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: up; original member name unknown.
  };

  static void solve(const Limit &limit, const mm::Vec3 &target, f32 weight, QsTransform *transform, RangeLimit *rangeLimit);
};

static_assert(offsetof(LookAtIKSolver::Limit, unknown30) == 0x30, "");
static_assert(sizeof(LookAtIKSolver::Limit) == 0x40, "");
static_assert(offsetof(LookAtIKSolver::RangeLimit, unknown10) == 0x10, "");
static_assert(sizeof(LookAtIKSolver::RangeLimit) == 0x20, "");

} // namespace anm
