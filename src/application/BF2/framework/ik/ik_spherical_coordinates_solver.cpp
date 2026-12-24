#include "framework/ik/ik_spherical_coordinates_solver.h"

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "framework/reflection.h"
#include "fw/fw_transform.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"

namespace fw {

SphericalCoordinatesIkSolver *SphericalCoordinatesIkSolver::create(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  // __LINE__ of the game: it is the line argument of operator new.
#line 37
  SphericalCoordinatesIkSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) SphericalCoordinatesIkSolver();
  if (solver->setupLimit(param, boneName, frame, pose)) {
    solver->addRef();
  } else {
    mm::mtl::safeRelease(solver);
  }

  return solver;
}

bool SphericalCoordinatesIkSolver::setupLimit(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  if (boneName != nullptr) {
    u16 index = this->unknown18->unknown18->getBoneID(boneName);
    if (index != anm::Skeleton::INVALID_BONE) {
      unknown70 = index;
      m_paramAdapter = param;
      resetLimit();
      return true;
    }
  }

  return false;
}

void SphericalCoordinatesIkSolver::AngleLimit::createReflection(Reflection *reflection, const char *name, u32 index) {
#line 19
  ReflectionValueStruct *value = new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueStruct(name, sizeof(AngleLimit));
#line 20
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleUp", offsetof(AngleLimit, limitAngleUp), 0.0f, 90.0f, 30.0f));
#line 21
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleDown", offsetof(AngleLimit, limitAngleDown), 0.0f, 90.0f, 65.0f));
#line 22
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleLeft", offsetof(AngleLimit, limitAngleLeft), 0.0f, 180.0f, 180.0f));
#line 23
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleRight", offsetof(AngleLimit, limitAngleRight), 0.0f, 180.0f, 180.0f));
  reflection->setReflectionStruct(index, value);
}

SphericalCoordinatesIkSolver::SphericalCoordinatesIkSolver() : m_enable(false), m_paramAdapter() {}

SphericalCoordinatesIkSolver::~SphericalCoordinatesIkSolver() {}

void SphericalCoordinatesIkSolver::solve(const UpdateInfo &info) {
  if (!isEnable()) {
    return;
  }

  mm::Quat rotation;
  mm::Vec3 target = unknown003(unknown10->unknown40.unknown00, unknown10->unknown40.unknown10, unknown60, rotation);
  mm::unknown010(rotation, target);
  anm::QsTransform transform = unknown18->getBoneModelSpace(unknown70);
  anm::SphericalrdinatesIkSolver::solve(unknown20, target, isEnable() ? 1.0f : 0.0f, &transform);
  unknown18->setBoneModelSpace(unknown70, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
}

void SphericalCoordinatesIkSolver::resetLimit() {
  mm::Quat rotation = unknown18->getBoneModelSpace(unknown70).unknown10;
  mm::Quat::inverse(rotation);
  unknown20.unknown00 = rotation.rotate(mm::Vec3::unitZ);
  unknown20.unknown10 = mm::Vec3::unitY;
  unknown20.unknown30 = true;
  resetLimitParam();
}

void SphericalCoordinatesIkSolver::resetLimitParam() {
  const AngleLimit *limit = m_paramAdapter.get<AngleLimit>();
  unknown20.unknown20 = limit->limitAngleUp * mm::DEG_TO_RAD;
  unknown20.unknown24 = limit->limitAngleDown * mm::DEG_TO_RAD;
  unknown20.unknown28 = limit->limitAngleLeft * mm::DEG_TO_RAD;
  unknown20.unknown2c = limit->limitAngleRight * mm::DEG_TO_RAD;
}

const mm::mtl::RTTI *SphericalCoordinatesIkSolver::getRTTI() const { return &m_rtti; }

bool SphericalCoordinatesIkSolver::isEnable() const { return m_enable; }

} // namespace fw
