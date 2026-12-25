#include "framework/ik/ik_spine_solver.h"

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "framework/reflection.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"

namespace fw {

void SpineIkSolver::Param::createReflection(Reflection *reflection, const char *name, u32 index) {
#line 21
  ReflectionValueStruct *value = new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueStruct(name, sizeof(Param));
#line 22
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("angleThreasold0", offsetof(Param, angleThreasold0), 0.0f, 180.0f, 20.0f));
#line 23
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("angleThreasold1", offsetof(Param, angleThreasold1), 0.0f, 180.0f, 20.0f));
#line 24
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("response0", offsetof(Param, response0), 0.0f, 10.0f, 0.5f));
#line 25
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("response1", offsetof(Param, response1), 0.0f, 10.0f, 0.5f));
#line 26
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngle0", offsetof(Param, limitAngle0), 0.0f, 180.0f, 90.0f));
#line 27
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngle1", offsetof(Param, limitAngle1), 0.0f, 180.0f, 90.0f));
  reflection->setReflectionStruct(index, value);
}

SpineIkSolver *SpineIkSolver::create(const ParamAdapter &param, const char *boneName, const char *endBoneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  // __LINE__ of the game: it is the line argument of operator new.
#line 42
  SpineIkSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) SpineIkSolver();
  solver->addRef();
  if (!solver->setupLimit(param, boneName, endBoneName, frame, pose)) {
    mm::mtl::safeRelease(solver);
  }
  return solver;
}

bool SpineIkSolver::setupLimit(const ParamAdapter &param, const char *boneName, const char *endBoneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  const anm::Skeleton *skeleton = unknown18->unknown18;
  if (boneName != nullptr) {
    unknown34.unknown00 = skeleton->getBoneID(boneName);
  }
  if (endBoneName != nullptr) {
    unknown34.unknown02 = skeleton->getBoneID(endBoneName);
  }
  m_paramAdapter = param;
  resetLimit();
  return unknown34.unknown00 != anm::Skeleton::INVALID_BONE || unknown34.unknown02 != anm::Skeleton::INVALID_BONE;
}

SpineIkSolver::SpineIkSolver()
    : unknown34{0xffff, 0xffff, 0.0f, 0.0f, 0.1f, 0.1f, 1.5f, 1.5f}, unknown50(mm::Vec3::zero), unknown60(mm::Vec3::zero), unknown70(mm::Vec3::unitZ), m_paramAdapter(), unknown88(false),
      unknown90(mm::Quat::identity), unknowna0(mm::Quat::identity), unknownb8(), unknownbc() {
  unknownb0 = 0.0f;
  unknownb4 = 0.0f;
}

SpineIkSolver::~SpineIkSolver() {}

void SpineIkSolver::resetLimit() {
  const f32 *limit = m_paramAdapter.get<f32>();
  unknown34.unknown04 = limit[0] * mm::DEG_TO_RAD;
  unknown34.unknown08 = limit[1] * mm::DEG_TO_RAD;
  unknown34.unknown0c = limit[2];
  unknown34.unknown10 = limit[3];
  unknown34.unknown14 = limit[4] * mm::DEG_TO_RAD;
  unknown34.unknown18 = limit[5] * mm::DEG_TO_RAD;
}

void SpineIkSolver::calcIK(const UpdateInfo &info) {
  if (unknown24 != unknown002_2) {
    mm::Quat rotation;
    unknown60 = unknown003(unknown10->unknown40.unknown00, unknown10->unknown40.unknown10, unknown50, rotation);
    rotation.unknown006(unknown60, unknown60);
  }
  anm::SpineIKSolver::Input input;
  input.unknown00 = unknown60;
  input.unknown10 = unknown70;
  input.unknown20 = unknown20;
  input.unknown24 = unknown20;

  anm::QsTransform transform;
  if (unknown34.unknown00 != anm::Skeleton::INVALID_BONE) {
    transform = unknown18->getBoneModelSpace(unknown34.unknown00);
  }
  anm::QsTransform endTransform;
  if (unknown34.unknown02 != anm::Skeleton::INVALID_BONE) {
    endTransform = unknown18->getBoneModelSpace(unknown34.unknown02);
  }

  anm::SpineIKSolver::Output output;
  anm::SpineIKSolver::solve(unknown34, input, &transform, &endTransform, &output);
  bool isEndSolved;
  bool isSolved;
  isSolved = (output.unknown00 & 1) != 0;
  isEndSolved = (output.unknown00 & 2) != 0;
  if (unknown88) {
    f32 t;
    unknownb0 = info.unknown04 + unknownb0;
    if (unknownb0 >= unknownb4) {
      unknown88 = false;
      t = 1.0f;
    } else {
      t = unknownb0 / unknownb4;
    }
    t = calcBezier(t, 0.0f, 1.0f);
    if (unknown34.unknown00 != anm::Skeleton::INVALID_BONE) {
      unknown004(transform.unknown10, unknown90, transform.unknown10, t);
      transform.unknown10.unknown013();
      isSolved = true;
    }
    if (unknown34.unknown02 != anm::Skeleton::INVALID_BONE) {
      unknown004(endTransform.unknown10, unknowna0, endTransform.unknown10, t);
      endTransform.unknown10.unknown013();
      isEndSolved = true;
    }
  }

  if (isSolved && isEndSolved) {
    unknown18->setBoneModelSpace(unknown34.unknown00, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_0);
    unknown18->setBoneModelSpace(unknown34.unknown02, endTransform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
  } else if (isSolved) {
    unknown18->setBoneModelSpace(unknown34.unknown00, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
  } else if (isEndSolved) {
    unknown18->setBoneModelSpace(unknown34.unknown02, endTransform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
  }
  unknownb8 = output.unknown04;
  unknownbc = output.unknown08;
}

void SpineIkSolver::startTargetFade(f32 time) {
  if (time > 0.0f) {
    unknown88 = true;
    if (unknown34.unknown00 != 0xffff) {
      unknown90 = unknown18->getBoneModelSpace(unknown34.unknown00).unknown10;
    }
    if (unknown34.unknown02 != 0xffff) {
      unknowna0 = unknown18->getBoneModelSpace(unknown34.unknown02).unknown10;
    }
    unknownb0 = 0.0f;
    unknownb4 = time;
  }
}

void SpineIkSolver::onDisable() {
  unknown88 = false;
  unknown90 = mm::Quat::identity;
  unknowna0 = mm::Quat::identity;
  unknownb0 = 0.0f;
  unknownb4 = 0.0f;
}

const mm::mtl::RTTI *SpineIkSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
