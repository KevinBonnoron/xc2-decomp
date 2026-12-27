#include "anm/anm_look_at_ik_solver.h"

#include <math.h>

#include "anm/anm_coordinate_util.h"
#include "anm/anm_qs_transform.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace anm {

// The names come from the assert texts of solve.
static const f32 PI = 3.1415927f;
static const f32 PI_2 = 1.5707964f;

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: rotation of the angle from front towards direction, the identity when the angle is small or the two are aligned. Its user is LookAtIKSolver::solve (0x710094d71c, 1089
// instructions). Forms tried without it: the identity assigned before the two tests (1099 instructions with the other statements of the time, 1 wrong target once assigned in both
// else branches). The six products are separate values: with Vec3::unknown004 the scheduler serialises them (1091 instructions).
static inline void calcRotationTowards(mm::Quat &rotation, const mm::Vec3 &front, const mm::Vec3 &direction, f32 angle) {
  if (angle > 0.01f) {
    f32 yz = front.y * direction.z;
    f32 zy = front.z * direction.y;
    f32 zx = front.z * direction.x;
    f32 xz = front.x * direction.z;
    f32 xy = front.x * direction.y;
    f32 yx = front.y * direction.x;
    mm::Vec3 axis(yz - zy, zx - xz, xy - yx);
    if (!axis.unknown003()) {
      axis.unknown002();
      rotation.unknown014(axis, angle);
      return;
    }
  }
  rotation = mm::Quat::identity;
}

#line 28
bool LookAtIKSolver::solve(const Limit &limit, const mm::Vec3 &target, f32 weight, QsTransform *transform, RangeLimit *pRange) {
  if (limit.fwdLS.unknown003()) {
    mm::MMStdBase::mmAssert("!limit.fwdLS.isZero()", __FILE__, __LINE__);
  }
#line 30
  if (limit.limitAxisMS.unknown003()) {
    mm::MMStdBase::mmAssert("!limit.limitAxisMS.isZero()", __FILE__, __LINE__);
  }
#line 32
  MM_ASSERT((0.0f <= limit.limitAngle) && (limit.limitAngle <= PI));
  f32 limitAngle = limit.limitAngle;
  if (pRange != nullptr) {
#line 37
    if (pRange->upAxisMS.unknown003()) {
      mm::MMStdBase::mmAssert("!pRange->upAxisMS.isZero()", __FILE__, __LINE__);
    }
#line 39
    MM_ASSERT((-PI_2 <= pRange->limitAngleUp) && (pRange->limitAngleUp <= PI_2));
    MM_ASSERT((-PI_2 <= pRange->limitAngleDown) && (pRange->limitAngleDown <= PI_2));
    MM_ASSERT((-PI <= pRange->limitAngleRight) && (pRange->limitAngleRight <= PI));
    MM_ASSERT((-PI <= pRange->limitAngleLeft) && (pRange->limitAngleLeft <= PI));
    f32 maxAngle = fabsf(pRange->limitAngleLeft) > pRange->limitAngleRight ? fabsf(pRange->limitAngleLeft) : pRange->limitAngleRight;
    maxAngle = maxAngle > pRange->limitAngleUp ? maxAngle : pRange->limitAngleUp;
    limitAngle = maxAngle > pRange->limitAngleDown ? maxAngle : pRange->limitAngleDown;
  }

  mm::Vec3 position(transform->unknown00.x, transform->unknown00.y, transform->unknown00.z);
  mm::Vec3 direction = target - position;
  f32 distance = direction.unknown007();
  direction *= 1.0f / distance;

  bool isInside = true;
  f32 minCosine = cosf(limitAngle);
  if (direction.unknown005(limit.limitAxisMS) < minCosine) {
    mm::Vec3 axis;
    axis.unknown004(limit.limitAxisMS, direction);
    axis.unknown001();
    mm::Quat rotation;
    rotation.unknown014(axis, limitAngle);
    direction = rotation.rotate(limit.limitAxisMS);
    isInside = false;
  }

  if (pRange != nullptr) {
    mm::Vec3 side;
    side.unknown004(pRange->upAxisMS, limit.limitAxisMS);
    mm::Vec3 up = pRange->upAxisMS;
    mm::Vec3 axis = limit.limitAxisMS;
    f32 x = direction.unknown005(side);
    f32 y = direction.unknown005(up);
    f32 z = direction.unknown005(axis);
    mm::Vec3 angles;
    angles.z = z;
    angles.x = x;
    angles.y = y;
    CoordinateUtil::convertRCSToSPC(&angles);
    mm::Vec3 limited;
    limited.x = angles.x;
    limited.y = mm::clamp(angles.y, -pRange->limitAngleDown, pRange->limitAngleUp);
    limited.z = mm::clamp(angles.z, -pRange->limitAngleRight, pRange->limitAngleLeft);
    CoordinateUtil::convertSPCToRCS(&limited);
    direction.x = side.x * limited.x + up.x * limited.y + axis.x * limited.z;
    direction.y = side.y * limited.x + up.y * limited.y + axis.y * limited.z;
    direction.z = side.z * limited.x + up.z * limited.y + axis.z * limited.z;
    mm::Vec3 requested = angles;
    isInside &= limited.y == requested.y && limited.z == requested.z;
  }

  mm::Vec3 front = transform->unknown10.rotate(limit.fwdLS);
  f32 angle = mm::acos(mm::clamp(direction.unknown005(front), -1.0f, 1.0f)) * weight;
  mm::Quat rotation;
  calcRotationTowards(rotation, front, direction, angle);

  if (limit.unknown10.unknown007() > 0.0f) {
    mm::Vec3 side;
    side.unknown004(limit.fwdLS, limit.unknown10);
    side.unknown001();
    mm::Vec3 up;
    up.unknown004(side, limit.fwdLS);
    up.unknown001();
    f32 height = up.unknown005(limit.unknown10);
    f32 squaredDistance = distance * distance;
    f32 squaredHeight = height * height;
    f32 reach = sqrtf(fabsf(squaredDistance - squaredHeight));
    f32 squaredReach = reach * reach;
    f32 radius = sqrtf(fabsf(-2.0f * squaredDistance * squaredReach + 2.0f * squaredReach * squaredHeight + squaredDistance * squaredDistance + 2.0f * squaredDistance * squaredHeight +
                             squaredReach * squaredReach + squaredHeight * squaredHeight)) *
                 0.5f / reach;
    f32 correction = radius > 1.1920929e-07f ? mm::acos(height / radius) : 0.0f;
    mm::Vec3 offset = transform->unknown10.rotate(limit.unknown10);
    // The game computes and normalizes this axis and never reads it; only the sqrtf call of the normalization is left.
    mm::Vec3 axis;
    axis.unknown004(front, offset);
    axis.unknown001();
    mm::Quat correctionRotation;
    correctionRotation.unknown014(offset, -correction);
    rotation = mm::Quat::mul(rotation, correctionRotation);
  }

  transform->unknown10 = mm::Quat::mul(transform->unknown10, rotation);
  return isInside;
}

} // namespace anm
