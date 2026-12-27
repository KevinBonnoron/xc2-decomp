#pragma once
#include <stddef.h>
#include <string.h>

#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

class Pose;

void projectNormal(const mm::Vec3 &normal, const mm::Vec3 &vector, mm::Vec3 *pPerpendicular, mm::Vec3 *pParallel);

class TwoJointIKSolver {
public:
  // Layout evidence: solve (1.0.0: 0x710094f66c) reads the bones at 0x0 to 0x8, the vectors at 0x10 and 0x30, the floats at 0x20 and 0x24 and the quaternion at 0x40 of its
  // first argument; fw::TwoJointIkSolver::TwoJointIkSolver (0x7100189938) gives the initial values.
  struct Description {
    Description() {
      memset(unknown00, 0xff, sizeof(unknown00));
      unknown10 = mm::Vec3::zero;
      unknown20 = -1.0f;
      unknown24 = 0.0f;
      unknown30 = mm::Vec3::zero;
      unknown40 = mm::Quat::identity;
    }

    u16 unknown00[5];   // Inferred role: bone indices; original member name unknown.
    mm::Vec3 unknown10; // Inferred role: hinge axis in the space of the second bone; original member name unknown.
    f32 unknown20;      // Inferred role: cosine of the first angle; original member name unknown.
    f32 unknown24;      // Inferred role: cosine of the second angle; original member name unknown.
    mm::Vec3 unknown30; // Inferred role: unknown; original member name unknown.
    mm::Quat unknown40; // Inferred role: unknown; original member name unknown.
  };

  // Layout evidence: the stores of anm::FootPlacementIKSolver::doFootPlacement (1.0.0: 0x710094b9f8), where it takes the stack from sp+0x20 to the Description at sp+0x50.
  struct Input {
    mm::Vec3 unknown00; // Inferred role: target in model space; original member name unknown.
    mm::Quat unknown10; // Inferred role: rotation of the last bone; original member name unknown.
    f32 unknown20;      // Inferred role: weight of the first bone; original member name unknown.
    f32 unknown24;      // Inferred role: weight of the second bone; original member name unknown.
    f32 unknown28;      // Inferred role: weight of the last bone; original member name unknown.
    bool unknown2c;     // Role and original member name unknown.
    bool unknown2d;     // Role and original member name unknown.
  };

  static void solve(const Description &description, const Input &input, Pose *pose);
};

static_assert(offsetof(TwoJointIKSolver::Description, unknown10) == 0x10, "");
static_assert(offsetof(TwoJointIKSolver::Description, unknown40) == 0x40, "");
static_assert(sizeof(TwoJointIKSolver::Description) == 0x50, "");
static_assert(offsetof(TwoJointIKSolver::Input, unknown20) == 0x20, "");
static_assert(offsetof(TwoJointIKSolver::Input, unknown2c) == 0x2c, "");
static_assert(sizeof(TwoJointIKSolver::Input) == 0x30, "");

} // namespace anm
