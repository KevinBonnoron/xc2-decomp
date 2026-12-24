#include "framework/ik/ik_two_chara_ground_solver.h"

#include "anm/anm_pose.h"
#include "anm/anm_skeleton.h"
#include "framework/ik/ik_foot_placement_solver.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/reference_object.h"

namespace anm {
struct QsTransform;
} // namespace anm
namespace mm {
struct Vec3;
} // namespace mm

namespace fw {
class IKFootGroundInterface;
struct UpdateInfo;

TwoCharaGroundSolver::TwoCharaGroundSolver()
    : m_description{0.3f, 4, nullptr, nullptr}, unknowna8(0), unknownac(0.0f), unknownb0(0.0f), unknownb4(0xffff), unknownb6(0xffff), unknownb8(false), unknownb9(false), unknownba(true),
      unknownbb(true), m_iKGroundInterface(nullptr) {}

TwoCharaGroundSolver::~TwoCharaGroundSolver() {}

TwoCharaGroundSolver *TwoCharaGroundSolver::create(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKGroundInterface *ground) {
#line 34
  TwoCharaGroundSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) TwoCharaGroundSolver();
  solver->addRef();
  if (!solver->createImpl(description, frame, pose, ground)) {
    mm::mtl::safeRelease(solver);
    return nullptr;
  }
  return solver;
}

bool TwoCharaGroundSolver::createImpl(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKGroundInterface *ground) {
  bind(frame, pose);
  m_description = description;
  m_iKGroundInterface = ground;
  unknown20.resize(description.unknown04, mm::mtl::IntrusivePtr<FootPlacementIKSolver>());
  unknown58.resize(description.unknown04, mm::mtl::IntrusivePtr<FootPlacementIKSolver>());
  const anm::Skeleton *skeleton = pose.unknown18;
  if (skeleton == nullptr) {
    return false;
  }

  u16 mainBone = anm::Skeleton::INVALID_BONE;
  if (description.unknown08 != nullptr) {
    mainBone = skeleton->getBoneID(description.unknown08);
  }
  unknownb4 = mainBone;
  if (mainBone == anm::Skeleton::INVALID_BONE) {
    return false;
  }

  u16 subBone = anm::Skeleton::INVALID_BONE;
  if (description.unknown10 != nullptr) {
    subBone = skeleton->getBoneID(description.unknown10);
  }
  unknownb6 = subBone;
  return subBone != anm::Skeleton::INVALID_BONE;
}

FootPlacementIKSolver *TwoCharaGroundSolver::createFootPlacementIKMain(IKFootIndex index, ParamAdapter param, const char *footName, const char *kneeName, const char *hipName, bool isMirror) {
  if (index >= unknown20.size()) {
    return nullptr;
  }

  FootPlacementIKSolver::Description description;
  description.unknown00 = footName;
  description.unknown08 = kneeName;
  description.unknown10 = hipName;
  description.unknown25 = isMirror;
  description.m_paramAdapter = param;
  IKFootGroundInterface *ground = m_iKGroundInterface != nullptr ? m_iKGroundInterface->getFootGround(index) : nullptr;
  FootPlacementIKSolver *solver = FootPlacementIKSolver::create(description, unknown10, *unknown18, ground);
  unknown20[index] = solver;
  if (solver != nullptr) {
    solver->release();
  }
  return solver;
}

FootPlacementIKSolver *TwoCharaGroundSolver::createFootPlacementIKSub(IKFootIndex index, ParamAdapter param, const char *footName, const char *kneeName, const char *hipName, bool isMirror) {
  if (index >= unknown58.size()) {
    return nullptr;
  }

  FootPlacementIKSolver::Description description;
  description.unknown00 = footName;
  description.unknown08 = kneeName;
  description.unknown10 = hipName;
  description.unknown25 = isMirror;
  description.m_paramAdapter = param;
  IKFootGroundInterface *ground = m_iKGroundInterface != nullptr ? m_iKGroundInterface->getFootGround(index) : nullptr;
  FootPlacementIKSolver *solver = FootPlacementIKSolver::create(description, unknown10, *unknown18, ground);
  unknown58[index] = solver;
  if (solver != nullptr) {
    solver->release();
  }
  return solver;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether the placement of the two characters has to run. The only user is solve (0x710018ab30, 27 instructions). With the condition written in solve the call block follows the last test and
// the return block comes after it (one wrong branch target): ||, nested ifs, early returns, |, the negated condition, != 0, == true, a bool member function and a helper taking the solver keep that
// layout; only a helper that takes the four values gives the game's.
static inline bool isPlacementRequired(bool isForced, f32 rate, f32 offset, bool isEnabled) { return isForced || rate < 0.0f || offset != 0.0f || isEnabled; }

void TwoCharaGroundSolver::solve(const UpdateInfo &info) {
  if (m_iKGroundInterface != nullptr && isPlacementRequired(unknownb9, unknownac, unknownb0, unknownb8)) {
    doPlacementRoot();
    doPlacementFoot(info);
  }
}

void TwoCharaGroundSolver::doPlacementFoot(const UpdateInfo &info) {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      if (unknowna8 == 1) {
        unknown20[i]->unknowna0.unknown004(FootPlacementIKSolver::FLAG_UNKNOWN_0);
      }
      unknown20[i]->solve(info);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->solve(info);
    }
  }
}

void TwoCharaGroundSolver::calcMainBodyTransform(Transform *result) {
  const anm::QsTransform &bone = unknown18->getBoneModelSpace(unknownb4);
  TransformUtil::mul(unknown10->unknown40, bone, 1.0f, result);
}

void TwoCharaGroundSolver::calcSubBodyTransform(Transform *result) {
  const anm::QsTransform &bone = unknown18->getBoneModelSpace(unknownb6);
  TransformUtil::mul(unknown10->unknown40, bone, 1.0f, result);
}

void TwoCharaGroundSolver::setEnablePlacement(bool enable) {
  unknownb8 = enable;
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->unknown003(enable && unknownba);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->unknown003(enable && unknownbb);
    }
  }
}

void TwoCharaGroundSolver::setGroundAngle(const mm::Vec3 &angle) {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->setGroundAngle(angle);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->setGroundAngle(angle);
    }
  }
}

void TwoCharaGroundSolver::overwriteRaycastUp(f32 distance) {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->unknown001(distance);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->unknown001(distance);
    }
  }
}

void TwoCharaGroundSolver::resetRaycastUp() {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->unknowna0.unknown004(FootPlacementIKSolver::FLAG_UNKNOWN_2);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->unknowna0.unknown004(FootPlacementIKSolver::FLAG_UNKNOWN_2);
    }
  }
}

void TwoCharaGroundSolver::overwriteRaycastDown(f32 distance) {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->unknown002(distance);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->unknown002(distance);
    }
  }
}

void TwoCharaGroundSolver::resetRaycastDown() {
  for (u32 i = 0; i < unknown20.size(); i++) {
    if (unknown20[i].get() != nullptr) {
      unknown20[i]->unknowna0.unknown004(FootPlacementIKSolver::FLAG_UNKNOWN_3);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    if (unknown58[i].get() != nullptr) {
      unknown58[i]->unknowna0.unknown004(FootPlacementIKSolver::FLAG_UNKNOWN_3);
    }
  }
}

const mm::mtl::RTTI *TwoCharaGroundSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
