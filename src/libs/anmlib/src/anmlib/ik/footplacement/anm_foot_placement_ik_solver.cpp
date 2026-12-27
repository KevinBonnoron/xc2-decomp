#include "anm/anm_foot_placement_ik_solver.h"

#include <math.h>
#include <new>

#include "anm/anm_pose.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util-inl.h"
#include "anm/anm_transform_util.h"
#include "anm/anm_two_joint_ik_solver.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/allocator.h"

namespace anm {

FootPlacementIKSolver::FootPlacementIKSolver(const Description &desc, mm::mtl::IAllocator &allocator)
    : ReferenceObject(&allocator), m_desc(desc), unknowna0(0.0f), unknowna4(0.0f), unknownb0(desc.worldUpWS), unknownc0(0.0f), unknownc4(false), unknownd0(mm::Vec3::zero), unknowne0(mm::Vec3::zero),
      unknownf0(mm::Vec3::zero) {
  MM_ASSERT(desc.pSkeleton);
  MM_ASSERT((0 <= m_desc.hipBone) && (m_desc.hipBone < static_cast<s16>(m_desc.pSkeleton->getBoneCount())));
  MM_ASSERT((0 <= m_desc.kneeBone) && (m_desc.kneeBone < static_cast<s16>(m_desc.pSkeleton->getBoneCount())));
  MM_ASSERT((0 <= m_desc.ankleBone) && (m_desc.ankleBone < static_cast<s16>(m_desc.pSkeleton->getBoneCount())));
  MM_ASSERT(m_desc.worldUpWS.isUnit());
  MM_ASSERT(m_desc.modelUpMS.isUnit());
  MM_ASSERT(m_desc.kneeAxisLS.isUnit());
  MM_ASSERT((-1.0f <= m_desc.cosMaxKneeAngle) && (m_desc.cosMaxKneeAngle <= 1.0f));
  MM_ASSERT((-1.0f <= m_desc.cosMinKneeAngle) && (m_desc.cosMinKneeAngle <= 1.0f));
  MM_ASSERT(m_desc.cosMinKneeAngle >= m_desc.cosMaxKneeAngle);
  MM_ASSERT((m_desc.minAnkleHeightMS <= m_desc.plantedAnkleHeightMS) && (m_desc.plantedAnkleHeightMS <= m_desc.maxAnkleHeightMS));
  MM_ASSERT((m_desc.minAnkleHeightMS <= m_desc.raisedAnkleHeightMS) && (m_desc.raisedAnkleHeightMS <= m_desc.maxAnkleHeightMS));
}

FootPlacementIKSolver *FootPlacementIKSolver::create(const Description &desc, mm::mtl::IAllocator &allocator) {
  FootPlacementIKSolver *solver = new (allocator.allocate(sizeof(FootPlacementIKSolver), 16)) FootPlacementIKSolver(desc, allocator);
  solver->addRef();
  return solver;
}

// Inferred role: point transformed by the rotation and the translation of a transform; original name unknown.
// Not static: internal linkage passes point by value and the game keeps the operand order of the reference.
inline void unknown001(const QsTransform &transform, const mm::Vec3 &point, mm::Vec3 &result) {
  transform.unknown10.unknown006(point, result);
  mm::Vec3 translation;
  transform.unknown00.unknown002(translation);
  result += translation;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: interpolation along the shorter arc, user doFootPlacement (1.0.0: 0x710094b9f8). Written in place, the block after TwoJointIKSolver::solve holds 113 IR
// instructions, over the scan limit of memory dependence (100), and the normal is loaded again at the end.
static void blendRotation(const mm::Quat &from, const mm::Quat &to, f32 t, mm::Quat &result) {
  f32 sign = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w >= 0.0f ? 1.0f : -1.0f;
  mm::Quat end(to.x * sign, to.y * sign, to.z * sign, to.w * sign);
  f32 rest = 1.0f - t;
  mm::Quat start(from.x * rest, from.y * rest, from.z * rest, from.w * rest);
  mm::Quat scaled(t * end.x, t * end.y, t * end.z, t * end.w);
  result = mm::Quat(start.x + scaled.x, start.y + scaled.y, start.z + scaled.z, start.w + scaled.w);
}

void FootPlacementIKSolver::doFootPlacement(const Input &input, Output *pOutput, Pose *pPose) {
#line 75
  MM_ASSERT(pOutput);
  MM_ASSERT(pPose);
#line 78
  MM_ASSERT(input.pRaycastInterface);
  MM_ASSERT((0.0f <= input.onOffGain) && (input.onOffGain <= 1.0f));
  MM_ASSERT((0.0f <= input.groundAscendGain) && (input.groundAscendGain <= 1.0f));
  MM_ASSERT((0.0f <= input.groundDescendingGain) && (input.groundDescendingGain <= 1.0f));
  MM_ASSERT((0.0f <= input.footPlantedGain) && (input.footPlantedGain <= 1.0f));
  MM_ASSERT((0.0f <= input.footRaisedGain) && (input.footRaisedGain <= 1.0f));
  MM_ASSERT((0.0f <= input.footUnlockGain) && (input.footUnlockGain <= 1.0f));

  QsTransform worldToModel;
  TransformUtil::invert(input.unknown30, &worldToModel);
  mm::Vec3 upMS = worldToModel.unknown10.rotate(m_desc.worldUpWS);
  pOutput->unknown24 = true;
  mm::Vec3 modelUp = m_desc.modelUpMS;
  f32 ankleHeight = modelUp.x * input.unknown00.unknown00.x + modelUp.y * input.unknown00.unknown00.y + modelUp.z * input.unknown00.unknown00.z;
  const QsTransform &ankle = pPose->getBoneModelSpace(m_desc.ankleBone);
  mm::Vec3 anklePosition;
  ankle.unknown00.unknown002(anklePosition);
  mm::Quat ankleRotation = ankle.unknown10;
  mm::Vec3 footPosition;
  unknown001(input.unknown30, anklePosition, footPosition);
  mm::Vec3 normal;
  mm::Vec3 position;
  mm::Vec3 targetPosition;
  f32 height;
  bool isEnabled = input.unknown80;
  if (!isEnabled) {
    pOutput->unknown24 = false;
    normal = unknownb0;
    targetPosition = anklePosition + upMS * unknownc0;
    height = unknownc0 + footPosition.unknown005(m_desc.worldUpWS) - ankleHeight;
    pOutput->unknown20 = 0.0f;
    unknownc4 = false;
  } else {
    bool isLocked = unknownc4;
    if (m_desc.unknown70) {
      unknownc4 = false;
      if (ankleHeight < m_desc.plantedAnkleHeightMS) {
        if (isLocked) {
          footPosition = unknownd0;
          // Both lockPosition copies are needed by the match: passing footPosition swaps the operands of the rotation.
          mm::Vec3 lockPosition = footPosition;
          unknown001(worldToModel, lockPosition, anklePosition);
        } else {
          unknownd0 = footPosition;
          unknown001(input.unknown30, anklePosition + ankleRotation.rotate(m_desc.unknown60), unknowne0);
        }
        unknownc4 = true;
      }
    }

    bool isHit;
    {
      mm::Vec3 footTarget;
      mm::Vec3 ankleTarget = anklePosition + ankleRotation.rotate(m_desc.unknown60);
      if (m_desc.unknown70 && unknownc4) {
        footTarget = unknowne0;
      } else {
        unknown001(input.unknown30, ankleTarget, footTarget);
      }
      isHit = castFoot(input, footPosition, footTarget, &position, &normal);
    }

    if (!isHit) {
      pOutput->unknown24 = false;
      normal = unknownb0;
      targetPosition = anklePosition + upMS * unknownc0;
      height = unknownc0 + footPosition.unknown005(m_desc.worldUpWS) - ankleHeight;
      pOutput->unknown20 = 0.0f;
      unknownc4 = false;
      isEnabled = false;
    } else {
      mm::Vec3 hitPosition = position;
      if (unknownc4) {
        unknownd0 = hitPosition;
        footPosition = hitPosition;
        mm::Vec3 lockPosition = footPosition;
        unknown001(worldToModel, lockPosition, anklePosition);
        unknown001(input.unknown30, unknownd0, unknowne0);
      }
      pOutput->unknown24 = true;
      height = m_desc.worldUpWS.unknown005(hitPosition);
      mm::Vec3 translation;
      input.unknown30.unknown00.unknown002(translation);
      pOutput->unknown20 = height - m_desc.worldUpWS.unknown005(translation) + input.unknown60;
      mm::Vec3 heightOffset = m_desc.worldUpWS * height;
      f32 plantedRate = mm::clamp(1.0f - (ankleHeight - m_desc.plantedAnkleHeightMS) / (m_desc.raisedAnkleHeightMS - m_desc.plantedAnkleHeightMS), 0.0f, 1.0f);
      mm::Vec3 planarPosition = hitPosition - heightOffset;
      if (unknowna0 != 0.0f) {
        f32 gain = plantedRate * input.footPlantedGain + (1.0f - plantedRate) * input.footRaisedGain;
        gain *= height < unknowna4 ? input.groundDescendingGain : input.groundAscendGain;
        height = unknowna4 + (height - unknowna4) * gain;
      }
      if (m_desc.unknown70) {
        if (unknownc4) {
          unknownf0 = mm::Vec3::zero;
        } else {
          if (isLocked) {
            mm::Vec3 offset = unknownd0 - planarPosition;
            unknownf0 = offset;
            unknownf0 = unknownf0 - (m_desc.worldUpWS * m_desc.worldUpWS.unknown005(offset));
          }
          planarPosition += unknownf0;
          unknownf0 = unknownf0 * (1.0f - input.footUnlockGain);
        }
      }
      unknown001(worldToModel, planarPosition + m_desc.worldUpWS * height, targetPosition);
      targetPosition += (ankleHeight - input.unknown60) * upMS;
      f32 maxHeight = m_desc.maxAnkleHeightMS > anklePosition.y ? m_desc.maxAnkleHeightMS : anklePosition.y;
      f32 minHeight = mm::min(input.unknown60 + m_desc.minAnkleHeightMS, anklePosition.y);
      f32 targetHeight = targetPosition.unknown005(m_desc.modelUpMS);
      if (targetHeight > maxHeight) {
        targetPosition += m_desc.modelUpMS * (maxHeight - targetHeight);
      } else if (targetHeight < minHeight) {
        pOutput->unknown24 = false;
        normal = m_desc.worldUpWS;
        targetPosition = anklePosition;
        height = footPosition.unknown005(normal);
        pOutput->unknown20 = 0.0f;
        isEnabled = false;
      }
      unknownc0 = (targetPosition - anklePosition).unknown005(m_desc.modelUpMS);
    }
  }

  unknowna0 += ((isEnabled ? 1.0f : 0.0f) - unknowna0) * input.onOffGain;
  unknowna0 = mm::clamp(unknowna0, 0.0f, 1.0f);
  if (unknowna0 > 0.0f) {
    {
      TwoJointIKSolver::Description description;
      description.unknown00[0] = m_desc.hipBone;
      description.unknown00[1] = m_desc.kneeBone;
      description.unknown00[2] = m_desc.ankleBone;
      description.unknown10 = m_desc.kneeAxisLS;
      description.unknown20 = m_desc.cosMaxKneeAngle;
      description.unknown24 = m_desc.cosMinKneeAngle;
      TwoJointIKSolver::Input solverInput;
      solverInput.unknown00 = targetPosition;
      solverInput.unknown10 = ankleRotation;
      solverInput.unknown2c = true;
      solverInput.unknown2d = true;
      solverInput.unknown20 = unknowna0;
      solverInput.unknown24 = unknowna0;
      solverInput.unknown28 = unknowna0;
      TwoJointIKSolver::solve(description, solverInput, pPose);
    }

    mm::Vec3 groundNormal = normal;
    mm::Vec3 groundUp = input.unknown70;
    groundUp.unknown001();
    mm::Vec3 normalMS;
    worldToModel.unknown10.unknown006(groundNormal, normalMS);
    normalMS.unknown001();
    mm::Quat slope;
    TransformUtil::calcShortestRotationLimit(groundUp, normalMS, m_desc.unknown58, &slope);
    QsTransform &transform = pPose->accessBoneModelSpace(m_desc.ankleBone, Pose::PROPAGATE_TYPE_UNKNOWN_1);
    blendRotation(transform.unknown10, mm::Quat::mul(transform.unknown10, slope), unknowna0, transform.unknown10);
    transform.unknown10.unknown013();
  } else {
    pOutput->unknown20 = 0.0f;
  }

  unknownb0 = normal;
  unknowna4 = height;
  pOutput->unknown10 = normal;
  // Unwritten when the placement is disabled or castFoot returns false, as in the game (decision 62): castFoot receives sp+0xa0 at 0x710094c2b0, nothing else writes
  // it and 0x710094ceb8 copies it on every path. Writing it first gives 1351 (zero), 1347 (footPosition) or 1357 (zero when disabled) instructions instead of 1345.
  pOutput->unknown00 = position;
}

bool FootPlacementIKSolver::castRay(const Input &input, const mm::Vec3 &start, const mm::Vec3 &end, mm::Vec3 *pPosition, mm::Vec3 *pNormal) {
  if (input.pRaycastInterface != nullptr) {
    return input.pRaycastInterface->castRay(start, end, pPosition, pNormal);
  }
  return false;
}

bool FootPlacementIKSolver::castFoot(const Input &input, const mm::Vec3 &position, const mm::Vec3 &target, mm::Vec3 *pPosition, mm::Vec3 *pNormal) {
  f32 distanceUp = input.unknown90;
  f32 distanceDown = -input.unknown94;
  mm::Vec3 footPosition = mm::Vec3::zero;
  mm::Vec3 footNormal = mm::Vec3::zero;
  bool isFootHit;
  {
    mm::Vec3 end = m_desc.worldUpWS * distanceDown + position;
    mm::Vec3 start = m_desc.worldUpWS * distanceUp + position;
    isFootHit = castRay(input, start, end, &footPosition, &footNormal);
  }

  mm::Vec3 targetPosition = mm::Vec3::zero;
  mm::Vec3 targetNormal = mm::Vec3::zero;
  bool isTargetHit = false;
  if (!(fabsf(position.x - target.x) <= 0.000001f && fabsf(position.y - target.y) <= 0.000001f && fabsf(position.z - target.z) <= 0.000001f)) {
    mm::Vec3 end = m_desc.worldUpWS * distanceDown + target;
    mm::Vec3 start = m_desc.worldUpWS * distanceUp + target;
    if (castRay(input, start, end, &targetPosition, &targetNormal)) {
      f32 dot = targetNormal.unknown005(m_desc.worldUpWS);
      if (!(dot <= 0.0f)) {
        f32 length = distanceUp - distanceDown;
        f32 distance = targetNormal.unknown005(targetPosition);
        f32 denominator = length * dot;
        f32 t = (targetNormal.unknown005(m_desc.worldUpWS * distanceUp + position) - distance) / denominator;
        targetPosition = position - m_desc.worldUpWS * (length * t - distanceUp);
        isTargetHit = true;
      }
    }
  }

  if (isFootHit || isTargetHit) {
    mm::Vec3 footDelta = position - footPosition;
    mm::Vec3 targetDelta = position - targetPosition;
    if (isFootHit && !(footDelta.unknown005(footDelta) > targetDelta.unknown005(targetDelta))) {
      *pPosition = footPosition;
      *pNormal = footNormal;
    } else {
      *pPosition = targetPosition;
      *pNormal = targetNormal;
    }
    return true;
  }
  return false;
}

} // namespace anm
