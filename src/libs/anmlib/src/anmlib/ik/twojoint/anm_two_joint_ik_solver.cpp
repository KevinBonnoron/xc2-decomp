#include "anm/anm_two_joint_ik_solver.h"

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace anm {

#line 26
void projectNormal(const mm::Vec3 &normal, const mm::Vec3 &vector, mm::Vec3 *pPerpendicular, mm::Vec3 *pParallel) {
  MM_ASSERT(normal.isUnit());
  f32 dot = normal.unknown005(vector);
  *pParallel = normal * dot;
  *pPerpendicular = vector - *pParallel;
}

// Inferred role: point transformed by the rotation and the translation of a transform; original name unknown.
static inline void unknown001(const QsTransform &transform, const mm::Vec3 &point, mm::Vec3 &result) {
  transform.unknown10.unknown006(point, result);
  result.x += transform.unknown00.x;
  result.y += transform.unknown00.y;
  result.z += transform.unknown00.z;
}

// Inferred role: normalized linear interpolation along the shorter arc; original name unknown.
static inline void unknown002(const mm::Quat &from, const mm::Quat &to, f32 rate, mm::Quat &result) {
  f32 sign = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w >= 0.0f ? 1.0f : -1.0f;
  mm::Quat target(to.x * sign, to.y * sign, to.z * sign, to.w * sign);
  f32 rest = 1.0f - rate;
  mm::Quat start(from.x * rest, from.y * rest, from.z * rest, from.w * rest);
  mm::Quat scaled(rate * target.x, rate * target.y, rate * target.z, rate * target.w);
  result = mm::Quat(start.x + scaled.x, start.y + scaled.y, start.z + scaled.z, start.w + scaled.w);
  result.unknown013();
}

void TwoJointIKSolver::solve(const Description &description, const Input &input, Pose *pose) {
  if (!input.unknown2c && !input.unknown2d) {
    return;
  }
  QsTransform local0;
  local0.unknown00 = mm::Vec4::zero;
  local0.unknown10 = mm::Quat::identity;
  local0.unknown20 = mm::Vec4::unit;
  QsTransform local1;
  local1.unknown00 = mm::Vec4::zero;
  local1.unknown10 = mm::Quat::identity;
  local1.unknown20 = mm::Vec4::unit;
  if (description.unknown00[3] != Skeleton::INVALID_BONE) {
    local0 = pose->getBoneLocalSpace(description.unknown00[3]);
  }
  if (description.unknown00[4] != Skeleton::INVALID_BONE) {
    // The game stores bone 4 in local0 too, so local1 stays the identity.
    local0 = pose->getBoneLocalSpace(description.unknown00[4]);
  }

  if (input.unknown2c) {
    mm::Vec3 position0;
    pose->getBoneModelSpace(description.unknown00[0]).unknown00.unknown002(position0);
    mm::Vec3 position1;
    pose->getBoneModelSpace(description.unknown00[1]).unknown00.unknown002(position1);
    mm::Vec3 target;
    mm::Vec3 position2;
    if (input.unknown2d) {
      mm::Quat inverse = mm::Quat::unknown002(description.unknown40);
      target = input.unknown00 - input.unknown10.rotate(inverse.rotate(description.unknown30));
      position2 = pose->getBoneModelSpace(description.unknown00[2]).unknown00.unknown002();
    } else {
      target = input.unknown00;
      const QsTransform &end = pose->getBoneModelSpace(description.unknown00[2]);
      unknown001(end, description.unknown30, position2);
    }

    mm::Vec3 axis = pose->getBoneModelSpace(description.unknown00[1]).unknown10.rotate(description.unknown10);
    axis.unknown002();
    mm::Vec3 perpendicular0;
    mm::Vec3 parallel0;
    mm::Vec3 perpendicular1;
    mm::Vec3 parallel1;
    mm::Vec3 vector0 = position1 - position0;
    mm::Vec3 vector1 = position2 - position1;
    mm::Vec3 offset = target - position0;
    projectNormal(axis, vector0, &perpendicular0, &parallel0);
    projectNormal(axis, vector1, &perpendicular1, &parallel1);
    mm::Vec3 shift = parallel0 - parallel1;
    // In this order: as offset minus shift, 72 rows differ.
    f32 squaredDistance = -shift.unknown005(shift) + offset.unknown005(offset);
    f32 squared0 = perpendicular0.unknown005(perpendicular0);
    f32 squared1 = perpendicular1.unknown005(perpendicular1);
    f32 length0 = perpendicular0.unknown007();
    f32 length1 = perpendicular1.unknown007();
    f32 cosine = (squaredDistance - squared0 - squared1) / (-2.0f * length0 * length1);
    f32 targetAngle = mm::acos(mm::clamp(cosine, description.unknown20, description.unknown24));
    mm::Vec3 direction0 = perpendicular0;
    direction0.unknown002();
    mm::Vec3 negated = -direction0;
    mm::Vec3 direction1 = perpendicular1;
    direction1.unknown002();
    f32 difference = mm::acos(mm::clamp(negated.unknown005(direction1), -1.0f, 1.0f)) - targetAngle;
    QsTransform &bone1 = pose->accessBoneModelSpace(description.unknown00[1], Pose::PROPAGATE_TYPE_UNKNOWN_1);
    mm::Quat hingeRotation;
    hingeRotation.unknown014(bone1.unknown10.rotate(description.unknown10), difference * input.unknown24);
    bone1.unknown10 = mm::Quat::mul(bone1.unknown10, hingeRotation);
    bone1.unknown10.unknown013();

    const QsTransform &end = pose->getBoneModelSpace(description.unknown00[2]);
    if (input.unknown2d) {
      position2 = end.unknown00.unknown002();
    } else {
      unknown001(end, description.unknown30, position2);
    }

    mm::Vec3 from = position2;
    from -= position0;
    from.unknown001();
    mm::Vec3 to = target - position0;
    to.unknown001();
    mm::Quat rotation;
    TransformUtil::calcShortestRotation(from, to, &rotation);
    unknown002(mm::Quat::identity, rotation, input.unknown20, rotation);
    QsTransform &bone0 = pose->accessBoneModelSpace(description.unknown00[0], Pose::PROPAGATE_TYPE_UNKNOWN_1);
    bone0.unknown10 = mm::Quat::mul(bone0.unknown10, rotation);
    bone0.unknown10.unknown013();
  }

  if (input.unknown2d) {
    mm::Quat offsetRotation = description.unknown40;
    mm::Quat::unknown002(offsetRotation, offsetRotation);
    mm::Quat targetRotation = mm::Quat::mul(input.unknown10, offsetRotation);
    targetRotation.unknown013();
    QsTransform &bone2 = pose->accessBoneModelSpace(description.unknown00[2], Pose::PROPAGATE_TYPE_UNKNOWN_1);
    unknown002(bone2.unknown10, targetRotation, input.unknown28, bone2.unknown10);
  }

  if (description.unknown00[3] != Skeleton::INVALID_BONE) {
    QsTransform transform = pose->getBoneModelSpace(description.unknown00[3]);
    TransformUtil::mul(transform, local0, &transform);
    pose->setBoneModelSpace(description.unknown00[3], transform, Pose::PROPAGATE_TYPE_UNKNOWN_1);
  }
  if (description.unknown00[4] != Skeleton::INVALID_BONE) {
    QsTransform transform = pose->getBoneModelSpace(description.unknown00[4]);
    TransformUtil::mul(transform, local1, &transform);
    pose->setBoneModelSpace(description.unknown00[4], transform, Pose::PROPAGATE_TYPE_UNKNOWN_1);
  }
}

} // namespace anm
