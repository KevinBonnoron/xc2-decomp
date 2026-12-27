#pragma once
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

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
