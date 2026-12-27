#include "anm/anm_spherical_coordinates_ik_solver.h"

#include "anm/anm_coordinate_util.h"
#include "anm/anm_qs_transform.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace anm {

// The assert lines are 29 and 30 in the original.
#line 27
bool SphericalrdinatesIkSolver::solve(const Limit &limit, const mm::Vec3 &target, f32 weight, QsTransform *transform) {
  if (limit.fwdLS.unknown003()) {
    mm::MMStdBase::mmAssert("!limit.fwdLS.isZero()", __FILE__, __LINE__);
  }
#line 29
  if (limit.upAxisMS.unknown003()) {
    mm::MMStdBase::mmAssert("!limit.upAxisMS.isZero()", __FILE__, __LINE__);
  }
  mm::Vec3 position(transform->unknown00.x, transform->unknown00.y, transform->unknown00.z);
  mm::Vec3 direction = target - position;
  if (!direction.unknown003()) {
    direction.unknown001();
    mm::Vec3 front = transform->unknown10.rotate(limit.fwdLS);
    mm::Vec3 side;
    side.unknown004(limit.upAxisMS, front);
    if (!side.unknown003()) {
      side.unknown001();
    }
    mm::Vec3 up = limit.upAxisMS;
    f32 x = direction.unknown005(side);
    f32 y = direction.unknown005(up);
    f32 z = direction.unknown005(front);
    mm::Vec3 angles;
    angles.z = z;
    angles.x = x;
    angles.y = y;
    CoordinateUtil::convertRCSToSPC(&angles);
    if (limit.unknown30) {
      angles.y = mm::clamp(angles.y, -limit.unknown24, limit.unknown20);
      angles.z = mm::clamp(angles.z, -limit.unknown28, limit.unknown2c);
    }
    mm::Quat rotation;
    mm::unknown005(rotation, mm::Vec3(-angles.y, angles.z, 0.0f));
    transform->unknown10.unknown007(rotation);
  }
  return true;
}

} // namespace anm
