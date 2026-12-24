#pragma once
#include <stddef.h>

#include "anm/anm_spherical_coordinates_ik_solver.h"
#include "framework/ik/ik_solver.h"
#include "fw/fw_param_manager.h"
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
class Reflection;

class SphericalCoordinatesIkSolver : public IkSolver {
public:
  struct AngleLimit {
    f32 limitAngleUp;
    f32 limitAngleDown;
    f32 limitAngleLeft;
    f32 limitAngleRight;

    static void createReflection(Reflection *reflection, const char *name, u32 index);
  };

  static mm::mtl::RTTI m_rtti;

  static SphericalCoordinatesIkSolver *create(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose);
  bool setupLimit(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose);
  SphericalCoordinatesIkSolver();
  ~SphericalCoordinatesIkSolver() override;
  void solve(const UpdateInfo &info) override;
  void resetLimit();
  void resetLimitParam();
  const mm::mtl::RTTI *getRTTI() const override;
  virtual bool isEnable() const;
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
  // build gives a symbol.
  // GfObjUtil::setEnableSPCIK (0x71005b27b0) stores true whatever it is given, yet its caller setEnableAllIK (0x71005b2060) passes `isEnable` in w20.
  // DeadArgumentElimination replaces the unused argument of a call to an external definition of the unit with undef (`mov w1, wzr`) but keeps the value
  // at a call to an inline (linkonce_odr) function, whose argument is dead only after inlining. Forms tried without the helper, both in setEnableSPCIK:
  // `m_enable = true` (w1 erased in setEnableAllIK) and `m_enable = isEnable` (the game stores the constant).
  void setEnable(bool isEnable) { m_enable = true; }

  anm::SphericalrdinatesIkSolver::Limit unknown20; // Inferred role: limit passed to the anm solver; original member name unknown.
  mm::Vec3 unknown60;                              // Inferred role: target position; original member name unknown.
  u16 unknown70;                                   // Inferred role: bone index; original member name unknown.
  bool m_enable;
  ParamAdapter m_paramAdapter; // Inferred role: limit param; original member name unknown.
};

static_assert(offsetof(SphericalCoordinatesIkSolver, unknown20) == 0x20, "");
static_assert(offsetof(SphericalCoordinatesIkSolver, unknown60) == 0x60, "");
static_assert(offsetof(SphericalCoordinatesIkSolver, unknown70) == 0x70, "");
static_assert(offsetof(SphericalCoordinatesIkSolver, m_enable) == 0x72, "");
static_assert(offsetof(SphericalCoordinatesIkSolver, m_paramAdapter) == 0x78, "");
static_assert(sizeof(SphericalCoordinatesIkSolver) == 0x80, "");

} // namespace fw
