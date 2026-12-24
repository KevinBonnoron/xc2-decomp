#include "framework/ik/ik_spine_rotate_solver.h"

#include <math.h>

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reflection.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/intrusive_ptr.h"

namespace fw {

void SpineRotateIKSolver::Param::createReflection(Reflection *reflection, const char *name, u32 index) {
#line 18
  ReflectionValueStruct *value = new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueStruct(name, sizeof(Param));
#line 19
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("minYaw0", offsetof(Param, minYaw0), -90.0f, 0.0f, -90.0f));
#line 20
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("maxYaw0", offsetof(Param, maxYaw0), 0.0f, 90.0f, 90.0f));
#line 21
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("minPitch0", offsetof(Param, minPitch0), -90.0f, 0.0f, -90.0f));
#line 22
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("maxPitch0", offsetof(Param, maxPitch0), 0.0f, 90.0f, 90.0f));
#line 23
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("minYaw1", offsetof(Param, minYaw1), -90.0f, 0.0f, -90.0f));
#line 24
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("maxYaw1", offsetof(Param, maxYaw1), 0.0f, 90.0f, 90.0f));
#line 25
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("minPitch1", offsetof(Param, minPitch1), -90.0f, 0.0f, -90.0f));
#line 26
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("maxPitch1", offsetof(Param, maxPitch1), 0.0f, 90.0f, 90.0f));
#line 27
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("ratio", offsetof(Param, ratio), 0.0f, 1.0f, 1.0f));
  reflection->setReflectionStruct(index, value);
}

SpineRotateIKSolver *SpineRotateIKSolver::create(const ParamAdapter &param, const char *boneName, const char *endBoneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
#line 42
  SpineRotateIKSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) SpineRotateIKSolver();
  solver->addRef();
  bool isSetup = solver->setupLimit(param, boneName, endBoneName, frame, pose);
  if (solver != nullptr && !isSetup) {
    solver->release();
    solver = nullptr;
  }

  return solver;
}

bool SpineRotateIKSolver::setupLimit(const ParamAdapter &param, const char *boneName, const char *endBoneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  m_paramAdapter = param;
  const anm::Skeleton *skeleton = unknown18->unknown18;
  if (boneName != nullptr) {
    unknown40 = skeleton->getBoneID(boneName);
  }
  if (endBoneName != nullptr) {
    unknown42 = skeleton->getBoneID(endBoneName);
  }

  return unknown40 != anm::Skeleton::INVALID_BONE || unknown42 != anm::Skeleton::INVALID_BONE;
}

SpineRotateIKSolver::SpineRotateIKSolver() : m_paramAdapter(), unknown40(0xffff), unknown42(0xffff), unknown44() {}

SpineRotateIKSolver::~SpineRotateIKSolver() {}

// Inferred helper: quaternion of the Euler angles x, y and z (radians); original name unknown. The body of mm::unknown005 with three floats: calling that one with a Vec3 leaves
// 4 differing blocks in SpineRotateIKSolver::calcIK (0x71001874d0).
static inline void unknown001(mm::Quat &quat, f32 x, f32 y, f32 z) {
  f32 halfX = x * 0.5f;
  f32 halfY = y * 0.5f;
  f32 halfZ = z * 0.5f;
  f32 sinX = sinf(halfX);
  f32 cosX = cosf(halfX);
  f32 sinY = sinf(halfY);
  f32 cosY = cosf(halfY);
  f32 sinZ = sinf(halfZ);
  f32 cosZ = cosf(halfZ);
  quat.x = sinX * cosY * cosZ - cosX * sinY * sinZ;
  quat.y = cosX * sinY * cosZ + sinX * cosY * sinZ;
  quat.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
  quat.w = cosX * cosY * cosZ + sinX * sinY * sinZ;
}

void SpineRotateIKSolver::calcIK(const UpdateInfo &info) {
  const Param *param = m_paramAdapter.get<Param>();
  if (unknown18 != nullptr && param != nullptr) {
    f32 pitch = 0.0f;
    f32 yaw = 0.0f;
    if (unknown40 != 0xffff) {
      anm::QsTransform transform = unknown18->getBoneModelSpace(unknown40);
      pitch = mm::clamp(unknown44[0] * param->ratio, param->minPitch0, param->maxPitch0) * mm::DEG_TO_RAD;
      yaw = mm::clamp(unknown44[1] * param->ratio, param->minYaw0, param->maxYaw0) * mm::DEG_TO_RAD;
      mm::Quat rotation;
      unknown001(rotation, pitch * unknown20, yaw * unknown20, unknown20 * 0.0f);
      transform.unknown10.unknown007(rotation);
      unknown18->setBoneModelSpace(unknown40, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
    }
    if (unknown42 != 0xffff) {
      anm::QsTransform transform = unknown18->getBoneModelSpace(unknown42);
      f32 pitch1 = mm::clamp(unknown44[0] - pitch, param->minPitch1, param->maxPitch1) * mm::DEG_TO_RAD;
      f32 yaw1 = mm::clamp(unknown44[1] - yaw, param->minYaw1, param->maxYaw1) * mm::DEG_TO_RAD;
      mm::Quat rotation;
      unknown001(rotation, pitch1 * unknown20, yaw1 * unknown20, unknown20 * 0.0f);
      transform.unknown10.unknown007(rotation);
      unknown18->setBoneModelSpace(unknown42, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
    }
  }
}

const mm::mtl::RTTI *SpineRotateIKSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
