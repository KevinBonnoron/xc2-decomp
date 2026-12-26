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
    mm::Vec3 fwdLS;       // Name from the assert "!limit.fwdLS.isZero()" of solve (0x710094d7a0). Inferred role: front of the bone, in the space of the bone.
    mm::Vec3 unknown10;   // Inferred role: offset of the eye from the bone; original member name unknown.
    mm::Vec3 limitAxisMS; // Name from the assert "!limit.limitAxisMS.isZero()" of solve (0x710094d7e8). Inferred role: front in model space.
    f32 limitAngle;       // Name from the assert "(0.0f <= limit.limitAngle) && (limit.limitAngle <= PI)" of solve (0x710094d81c).
  };

  // Layout evidence: solve reads four floats at 0x0 to 0xc and a vector at 0x10 of its last argument; fw::LookAtIkSolver::resetLimitParam fills the floats from the
  // degrees of its parameter.
  struct RangeLimit {
    f32 limitAngleUp; // The names of this struct come from the asserts of solve (0x710094d86c to 0x710094d94c), such as "(-PI <= pRange->limitAngleLeft) && (pRange->limitAngleLeft <= PI)".
    f32 limitAngleDown;
    f32 limitAngleLeft;
    f32 limitAngleRight;
    mm::Vec3 upAxisMS;
  };

  static void solve(const Limit &limit, const mm::Vec3 &target, f32 weight, QsTransform *transform, RangeLimit *rangeLimit);
};

static_assert(offsetof(LookAtIKSolver::Limit, limitAngle) == 0x30, "");
static_assert(sizeof(LookAtIKSolver::Limit) == 0x40, "");
static_assert(offsetof(LookAtIKSolver::RangeLimit, upAxisMS) == 0x10, "");
static_assert(sizeof(LookAtIKSolver::RangeLimit) == 0x20, "");

} // namespace anm
