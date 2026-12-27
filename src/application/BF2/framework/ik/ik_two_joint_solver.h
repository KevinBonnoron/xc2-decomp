#pragma once
#include <stddef.h>

#include "anm/anm_two_joint_ik_solver.h"
#include "framework/ik/ik_solver.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace anm {
class Pose;
} // namespace anm

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace fw {

class ReferenceFrame;

class TwoJointIkSolver : public IkFadeSolver {
public:
  static mm::mtl::RTTI m_rtti;

  struct Description {
    const char *unknown00[5]; // Inferred role: bone names; original member name unknown.
    mm::Vec3 unknown30;       // Inferred role: direction in model space; original member name unknown.
    f32 unknown40;            // Inferred role: angle in degrees; original member name unknown.
    f32 unknown44;            // Inferred role: angle in degrees; original member name unknown.
  };

  TwoJointIkSolver();
  static TwoJointIkSolver *create(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose);
  bool setupLimit(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose);
  ~TwoJointIkSolver() override;
  void calcIK(const UpdateInfo &info) override;
  const mm::mtl::RTTI *getRTTI() const override;

  anm::TwoJointIKSolver::Description unknown40; // Inferred role: description passed to the anm solver; original member name unknown.
  mm::Vec3 unknown90;                           // Inferred role: unknown; original member name unknown.
  mm::Quat unknowna0;                           // Inferred role: unknown; original member name unknown.
  bool unknownb0;                               // Inferred role: solve for the position; original member name unknown.
  bool unknownb1;                               // Inferred role: solve for the rotation; original member name unknown.
};

static_assert(offsetof(TwoJointIkSolver, unknown40) == 0x40, "");
static_assert(offsetof(TwoJointIkSolver, unknown90) == 0x90, "");
static_assert(offsetof(TwoJointIkSolver, unknowna0) == 0xa0, "");
static_assert(offsetof(TwoJointIkSolver, unknownb0) == 0xb0, "");
static_assert(sizeof(TwoJointIkSolver) == 0xc0, "");

} // namespace fw
