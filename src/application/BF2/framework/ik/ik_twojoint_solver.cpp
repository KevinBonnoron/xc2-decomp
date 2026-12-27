#include <math.h>

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/ik/ik_two_joint_solver.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace fw {
class ReferenceFrame;

bool TwoJointIkSolver::setupLimit(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  const anm::Skeleton *skeleton = unknown18->unknown18;
  if (description.unknown00[0] == nullptr) {
    return false;
  }

  u16 index = skeleton->getBoneID(description.unknown00[0]);
  if (index == anm::Skeleton::INVALID_BONE) {
    return false;
  }

  unknown40[0] = index;
  if (description.unknown00[1] == nullptr) {
    return false;
  }

  index = skeleton->getBoneID(description.unknown00[1]);
  if (index == anm::Skeleton::INVALID_BONE) {
    return false;
  }

  unknown40[1] = index;
  if (description.unknown00[2] == nullptr) {
    return false;
  }

  index = skeleton->getBoneID(description.unknown00[2]);
  if (index == anm::Skeleton::INVALID_BONE) {
    return false;
  }

  unknown40[2] = index;
  if (description.unknown00[3] != nullptr) {
    index = skeleton->getBoneID(description.unknown00[3]);
    if (index == anm::Skeleton::INVALID_BONE) {
      return false;
    }

    unknown40[3] = index;
  }

  if (description.unknown00[4] != nullptr) {
    index = skeleton->getBoneID(description.unknown00[4]);
    if (index == anm::Skeleton::INVALID_BONE) {
      return false;
    }

    unknown48 = index;
  }

  mm::Quat rotation = unknown18->getBoneModelSpace(unknown40[1]).unknown10;
  mm::Quat::inverse(rotation);
  unknown50 = rotation.rotate(description.unknown30);
  unknown50.unknown001();
  unknown60 = cosf(description.unknown40 * mm::DEG_TO_RAD);
  unknown64 = cosf(description.unknown44 * mm::DEG_TO_RAD);
  return true;
}

TwoJointIkSolver::~TwoJointIkSolver() {}

const mm::mtl::RTTI *TwoJointIkSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
