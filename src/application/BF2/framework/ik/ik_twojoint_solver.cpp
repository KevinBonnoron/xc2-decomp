#include <math.h>

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/ik/ik_two_joint_solver.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

namespace fw {
class ReferenceFrame;

TwoJointIkSolver::TwoJointIkSolver() {
  unknown90 = mm::Vec3::zero;
  unknowna0 = mm::Quat::identity;
  unknownb0 = false;
  unknownb1 = false;
}

// __LINE__ of the game: it is the line argument of operator new.
#line 29
TwoJointIkSolver *TwoJointIkSolver::create(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  TwoJointIkSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) TwoJointIkSolver();
  if (!solver->setupLimit(description, frame, pose)) {
    mm::mtl::safeRelease(solver);
    return nullptr;
  }
  solver->addRef();
  return solver;
}

// Inferred helper: finds a required bone; original name unknown.
static inline bool unknown006(const anm::Skeleton &skeleton, const char *name, u16 &bone) {
  if (name == nullptr) {
    return false;
  }

  u16 index = skeleton.getBoneID(name);
  if (index == anm::Skeleton::INVALID_BONE) {
    return false;
  }

  bone = index;
  return true;
}

bool TwoJointIkSolver::setupLimit(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  const anm::Skeleton *skeleton = unknown18->unknown18;
  if (!unknown006(*skeleton, description.unknown00[0], unknown40.unknown00[0])) {
    return false;
  }

  if (!unknown006(*skeleton, description.unknown00[1], unknown40.unknown00[1])) {
    return false;
  }

  if (!unknown006(*skeleton, description.unknown00[2], unknown40.unknown00[2])) {
    return false;
  }

  if (description.unknown00[3] != nullptr) {
    u16 index = skeleton->getBoneID(description.unknown00[3]);
    if (index == anm::Skeleton::INVALID_BONE) {
      return false;
    }

    unknown40.unknown00[3] = index;
  }

  if (description.unknown00[4] != nullptr) {
    u16 index = skeleton->getBoneID(description.unknown00[4]);
    if (index == anm::Skeleton::INVALID_BONE) {
      return false;
    }

    unknown40.unknown00[4] = index;
  }

  mm::Quat rotation = unknown18->getBoneModelSpace(unknown40.unknown00[1]).unknown10;
  mm::Quat::inverse(rotation);
  unknown40.unknown10 = rotation.rotate(description.unknown30);
  unknown40.unknown10.unknown001();
  unknown40.unknown20 = cosf(description.unknown40 * mm::DEG_TO_RAD);
  unknown40.unknown24 = cosf(description.unknown44 * mm::DEG_TO_RAD);
  return true;
}

TwoJointIkSolver::~TwoJointIkSolver() {}

const mm::mtl::RTTI *TwoJointIkSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
