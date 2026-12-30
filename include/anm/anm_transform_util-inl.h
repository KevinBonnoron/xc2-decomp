#pragma once
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace anm {

// Inferred role: rotate a translation, preserving its fourth component; original name unknown.
static inline void unknown015(mm::Vec4 &out, const mm::Vec4 &v, const mm::Quat &q) {
  f32 tx = q.y * v.z - q.z * v.y + q.w * v.x;
  f32 ty = q.z * v.x - v.z * q.x + v.y * q.w;
  f32 tz = v.y * q.x - q.y * v.x + v.z * q.w;
  f32 tw = -v.x * q.x - q.y * v.y - v.z * q.z;
  out.x = -(q.z * ty) + q.y * tz - q.x * tw + q.w * tx;
  out.y = -(q.x * tz) + q.z * tx - q.y * tw + q.w * ty;
  out.z = -(q.y * tx) + q.x * ty - q.z * tw + q.w * tz;
  out.w = v.w;
}

// The branch for opposite directions stands in calcShortestRotationLimit and skd::limitCone too (ruling 8): a helper for the axis gives 273 instructions with the operands of
// four multiplications swapped, taking or returning the axis; one which also applies the rotation gives 284.
inline void TransformUtil::calcShortestRotation(const mm::Vec3 &from, const mm::Vec3 &to, mm::Quat *rotation) {
  f32 cosine = mm::clamp(from.unknown005(to), -1.0f, 1.0f);
  f32 angle = mm::acos(cosine);
  mm::Vec3 axis;
  axis.unknown004(from, to);
  if (!axis.unknown003()) {
    axis.unknown001();
    mm::Vec3 side;
    side.unknown004(axis, from);
    f32 sign = side.unknown005(to) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    rotation->unknown014(axis, angle);
  } else if (cosine >= 0.0f) {
    *rotation = mm::Quat::identity;
  } else {
    axis.unknown004(from, mm::Vec3::unitZ);
    if (axis.unknown003()) {
      axis.unknown004(from, mm::Vec3::unitX);
    }
    axis.unknown001();
    rotation->unknown014(axis, angle);
  }
}

// Repeats calcShortestRotation with a clamp of the angle, written out as ruling 8 (0x710094d250 and 0x71001661d0, 295 and 273 instructions). Shared static inline
// helpers tried, none matching: from the cross product on, with cosine and angle by value, by reference or with the quaternion by reference (operands of four
// multiplications swapped in both functions) or with from by value (306 and 284 instructions); after the cross product (289 against 273); a template on the limit
// flag (swapped operands); cosine and angle from a second helper (calcShortestRotation differs from +0x28).
inline void TransformUtil::calcShortestRotationLimit(const mm::Vec3 &from, const mm::Vec3 &to, f32 limit, mm::Quat *rotation) {
#line 179
  MM_ASSERT(limit >= 0.0f);
  f32 cosine = mm::clamp(from.unknown005(to), -1.0f, 1.0f);
  f32 angle = mm::acos(cosine);
  angle = mm::clamp(angle, -limit, limit);
  mm::Vec3 axis;
  axis.unknown004(from, to);
  if (!axis.unknown003()) {
    axis.unknown001();
    mm::Vec3 side;
    side.unknown004(axis, from);
    f32 sign = side.unknown005(to) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    rotation->unknown014(axis, angle);
  } else if (cosine >= 0.0f) {
    *rotation = mm::Quat::identity;
  } else {
    axis.unknown004(from, mm::Vec3::unitZ);
    if (axis.unknown003()) {
      axis.unknown004(from, mm::Vec3::unitX);
    }
    axis.unknown001();
    rotation->unknown014(axis, angle);
  }
}

} // namespace anm
