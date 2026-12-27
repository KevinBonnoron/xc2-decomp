#include <math.h>
#include <stddef.h>

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/debug/debug_draw.h"
#include "framework/ik/ik_look_at_solver.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "framework/reflection.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

namespace fw {

void LookAtIkSolver::BoxLimit::createReflection(Reflection *reflection, const char *name, u32 index) {
#line 23
  ReflectionValueStruct *value = new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueStruct(name, sizeof(BoxLimit));
#line 24
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleUp", offsetof(BoxLimit, limitAngleUp), 0.0f, 90.0f, 45.0f));
#line 25
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleDown", offsetof(BoxLimit, limitAngleDown), 0.0f, 90.0f, 30.0f));
#line 26
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleLeft", offsetof(BoxLimit, limitAngleLeft), 0.0f, 90.0f, 60.0f));
#line 27
  value->add(new (Allocator::getDebAllocator(), 16, __FILE__, __LINE__) ReflectionValueF32("limitAngleRight", offsetof(BoxLimit, limitAngleRight), 0.0f, 90.0f, 60.0f));
  reflection->setReflectionStruct(index, value);
}

LookAtIkSolver *LookAtIkSolver::create(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  // __LINE__ of the game: it is the line argument of operator new.
#line 42
  LookAtIkSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) LookAtIkSolver();
  solver->addRef();
  if (!solver->setupLimit(param, boneName, frame, pose)) {
    mm::mtl::safeRelease(solver);
  }

  return solver;
}

bool LookAtIkSolver::setupLimit(const ParamAdapter &param, const char *boneName, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose) {
  bind(frame, pose);
  if (boneName != nullptr) {
    u16 index = this->unknown18->unknown18->getBoneID(boneName);
    if (index != anm::Skeleton::INVALID_BONE) {
      unknownc8 = index;
      m_paramAdapter = param;
      resetLimit();
      return true;
    }
  }

  return false;
}

void LookAtIkSolver::resetLimit() {
  mm::Quat rotation = unknown18->getBoneModelSpace(unknownc8).unknown10;
  mm::Quat::inverse(rotation);
  unknown50 = mm::Vec3::zero;
  unknown40 = rotation.rotate(mm::Vec3::unitZ);
  unknown60 = mm::Vec3::unitZ;
  unknown70 = 3.1415927f;
  unknown90 = mm::Vec3::unitY;
  resetLimitParam();
}

LookAtIkSolver::LookAtIkSolver()
    : unknowna0(mm::Vec3::zero), unknownb0(mm::Vec3::zero), m_paramAdapter(), unknownc8(0xffff), unknowncc(1.0f), unknownd0(1.0f), unknownd4(false), unknowne0(mm::Quat::identity), unknownf0(0.0f),
      unknownf4(0.0f) {}

LookAtIkSolver::~LookAtIkSolver() {}

void LookAtIkSolver::startTargetFade(f32 time) {
  if (time > 0.0f) {
    unknownd4 = true;
    unknowne0 = unknown18->getBoneModelSpace(unknownc8).unknown10;
    unknownf0 = 0.0f;
    unknownf4 = time;
  }
}

void LookAtIkSolver::resetLimitParam() {
  const f32 *limit = m_paramAdapter.get<f32>();
  unknown80 = limit[0] * mm::DEG_TO_RAD;
  unknown84 = limit[1] * mm::DEG_TO_RAD;
  unknown88 = limit[2] * mm::DEG_TO_RAD;
  unknown8c = limit[3] * mm::DEG_TO_RAD;
}

void LookAtIkSolver::onDisable() {
  unknownd4 = false;
  unknowne0 = mm::Quat::identity;
  unknownf0 = 0.0f;
  unknownf4 = 0.0f;
}

void LookAtIkSolver::drawDebug() {
  ReferenceFrame *frame = unknown10.get();
  if (frame != nullptr) {
    Transform transform;
    TransformUtil::mul(frame->unknown40, unknown18->getBoneModelSpace(unknownc8), 1.0f, &transform);
    if (isEnable()) {
      mm::Mat44 matrix;
      matrix.unknown007(unknowna0);
      debug::drawSphereLine(matrix, 1.0f, mm::Col4::green, 12);
      debug::drawLine(transform.unknown00, unknowna0, mm::Col4::yellow);
    }

    f32 up = tanf(unknown80) * 0.5f;
    f32 down = tanf(unknown84) * 0.5f;
    f32 right = tanf(unknown8c) * 0.5f;
    f32 left = tanf(unknown88) * 0.5f;
    mm::Vec3 side;
    side.unknown004(unknown90, unknown60);
    const mm::Quat &rotation = frame->unknown40.unknown10;
    mm::Vec3 top = unknown90 * up;
    mm::Vec3 bottom = unknown90 * down;
    mm::Vec3 rightSide = side * right;
    mm::Vec3 leftSide = -side * left;
    mm::Vec3 corner0 = top + rightSide + unknown60 * 0.5f;
    rotation.unknown006(corner0, corner0);
    corner0 += transform.unknown00;
    mm::Vec3 corner1 = rightSide - bottom + unknown60 * 0.5f;
    rotation.unknown006(corner1, corner1);
    corner1 += transform.unknown00;
    mm::Vec3 corner2 = leftSide - bottom + unknown60 * 0.5f;
    rotation.unknown006(corner2, corner2);
    corner2 += transform.unknown00;
    mm::Vec3 corner3 = top + leftSide + unknown60 * 0.5f;
    rotation.unknown006(corner3, corner3);
    corner3 += transform.unknown00;
    debug::drawLine(transform.unknown00, corner0, mm::Col4::red);
    debug::drawLine(transform.unknown00, corner1, mm::Col4::red);
    debug::drawLine(transform.unknown00, corner2, mm::Col4::red);
    debug::drawLine(transform.unknown00, corner3, mm::Col4::red);
    debug::drawLine(corner0, corner1, mm::Col4::red);
    debug::drawLine(corner1, corner2, mm::Col4::red);
    debug::drawLine(corner2, corner3, mm::Col4::red);
    debug::drawLine(corner3, corner0, mm::Col4::red);
  }
}

const mm::mtl::RTTI *LookAtIkSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
