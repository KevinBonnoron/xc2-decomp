#include "framework/ik/ik_slope_ground_solver.h"

#include <math.h>

#include "framework/ik/ik_foot_placement_solver.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"

namespace fw {
class IKFootGroundInterface;

// Inferred helper: rotation of angle around axis, which is normalized through a temporary (zero when shorter than 1e-6); original name unknown. The normalization is written
// out: with Vec3::unknown001, unknown002 or unknown006 on the axis the z product has its operands swapped.
static inline void unknown209(mm::Quat &rotation, mm::Vec3 axis, f32 angle) {
  f32 length = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
  mm::Vec3 result;
  if (length <= 0.000001f) {
    result = mm::Vec3(mm::Vec3::zero);
  } else {
    result.x = axis.x * (1.0f / length);
    result.y = axis.y * (1.0f / length);
    result.z = axis.z * (1.0f / length);
  }
  f32 half = angle * 0.5f;
  f32 sine = sinf(half);
  rotation.w = cosf(half);
  rotation.x = result.x * sine;
  rotation.y = result.y * sine;
  rotation.z = result.z * sine;
}

// Inferred helper: Euler angles of a quaternion (x, then y, then z, column vectors); original name unknown.
static inline void unknown210(const mm::Quat &quat, mm::Vec3 &euler) {
  f32 x2 = quat.x + quat.x;
  f32 y2 = quat.y + quat.y;
  f32 z2 = quat.z + quat.z;
  f32 xz = z2 * quat.x;
  f32 wy = y2 * quat.w;
  f32 r = xz + wy;
  if (r >= 1.0f) {
    r = 1.0f;
  } else if (r <= -1.0f) {
    r = -1.0f;
  }
  euler.y = mm::asin(r);
  f32 xy = y2 * quat.x;
  f32 wz = z2 * quat.w;
  if (euler.y < 1.5707964f) {
    if (euler.y > -1.5707964f) {
      f32 yy = y2 * quat.y;
      f32 zz = z2 * quat.z;
      f32 yz = z2 * quat.y;
      f32 wx = x2 * quat.w;
      f32 xx = x2 * quat.x;
      euler.z = atan2f(-(xy - wz), 1.0f - (yy + zz));
      euler.x = atan2f(-(yz - wx), 1.0f - (xx + yy));
    } else {
      euler.z = -atan2f(-(xy + wz), xz - wy);
      euler.x = 0.0f;
    }
  } else {
    euler.z = atan2f(wz + xy, -(xz - wy));
    euler.x = 0.0f;
  }
}

// Inferred helper: quaternion of Euler angles, the x, y and z rotations composed in that order; original name unknown. Not mm::unknown005 or unknown009 (signs differ).
static inline void unknown211(mm::Quat &quat, const mm::Vec3 &rotation) {
  f32 halfX = rotation.x * 0.5f;
  f32 halfY = rotation.y * 0.5f;
  f32 halfZ = rotation.z * 0.5f;
  f32 sinX = sinf(halfX);
  f32 cosX = cosf(halfX);
  f32 sinY = sinf(halfY);
  f32 cosY = cosf(halfY);
  f32 sinZ = sinf(halfZ);
  f32 cosZ = cosf(halfZ);
  quat.x = sinX * cosY * cosZ + cosX * sinY * sinZ;
  quat.y = cosX * sinY * cosZ - sinX * cosY * sinZ;
  quat.z = cosX * cosY * sinZ + sinX * sinY * cosZ;
  quat.w = cosX * cosY * cosZ - sinX * sinY * sinZ;
}

void SlopeGroundSolver::slopeBody(const UpdateInfo &info) {
  const mm::Plane *plane = m_iKGroundInterface->getPlane();
  if (plane != nullptr && unknown88) {
    mm::Vec3 normal = plane->normal;
    const mm::Quat frameRotation = unknown10->getSyncedWorldTransform().unknown10;
    mm::Vec3 axis;
    axis.unknown004(mm::Vec3::unitY, normal);
    if (!axis.unknown003()) {
      mm::Quat inverse = mm::Quat::unknown002(frameRotation);
      axis = inverse.rotate(axis);
    } else {
      axis = mm::Vec3::unitX;
    }
    f32 angle = mm::acos(mm::clamp(normal.unknown005(mm::Vec3::unitY), -1.0f, 1.0f));
    mm::Quat rotation;
    unknown209(rotation, axis, angle);
    mm::Vec3 current;
    mm::unknown011(unknown40, mm::Vec3::unitY, current);
    mm::Vec3 target;
    mm::unknown011(rotation, mm::Vec3::unitY, target);
    mm::Vec3 euler;
    unknown210(rotation, euler);
    euler.x = mm::clamp(euler.x, -m_description.unknown14, m_description.unknown14);
    euler.z = mm::clamp(euler.z, -m_description.unknown18, m_description.unknown18);
    euler.y = 0.0f;
    unknown211(rotation, euler);
    f32 difference = mm::acos(mm::clamp(current.unknown005(target), -1.0f, 1.0f));
    f32 rate = mm::fabs(difference) / 1.5707964f;
    if (rate > 1.0f) {
      rate = 1.0f;
    }
    unknown40 = calcRotate(unknown40, rotation, (m_description.unknown0c * (1.0f - rate) + m_description.unknown08 * rate) * info.unknown04);
  } else if (!unknown40.unknown003()) {
    unknown40 = calcRotate(unknown40, mm::Quat::identity, m_description.unknown10 * info.unknown04);
  }
  anm::QsTransform transform = unknown18->getBoneModelSpace(0);
  transform.unknown10 = mm::Quat::mul(unknown40, transform.unknown10);
  unknown18->setBoneModelSpace(0, transform, anm::Pose::PROPAGATE_TYPE_UNKNOWN_1);
}

// __LINE__ of the game: it is the line argument of operator new.
#line 33
SlopeGroundSolver *SlopeGroundSolver::create(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKGroundInterface *ground) {
  SlopeGroundSolver *solver = new (Allocator::getProcAllocator(), 16, __FILE__, __LINE__) SlopeGroundSolver();
  solver->addRef();
  solver->createImpl(description, frame, pose, ground);
  return solver;
}

bool SlopeGroundSolver::createImpl(const Description &description, mm::mtl::IntrusivePtr<ReferenceFrame> &frame, anm::Pose &pose, IKGroundInterface *ground) {
  m_description = description;
  bind(frame, pose);
  m_iKGroundInterface = ground;
  unknown50.resize(description.unknown1c, mm::mtl::IntrusivePtr<FootPlacementIKSolver>());
  return true;
}

SlopeGroundSolver::SlopeGroundSolver() : unknown40(mm::Quat::identity), unknown88(true), unknown89(true) {}

SlopeGroundSolver::~SlopeGroundSolver() {}

FootPlacementIKSolver *SlopeGroundSolver::createFootPlacementIK(IKFootIndex index, ParamAdapter &param, const char *footName, const char *kneeName, const char *hipName, bool isMirror) {
  FootPlacementIKSolver::Description description;
  description.unknown00 = footName;
  description.unknown08 = kneeName;
  description.unknown10 = hipName;
  description.unknown25 = isMirror;
  description.m_paramAdapter = param;
  IKFootGroundInterface *ground = m_iKGroundInterface != nullptr ? m_iKGroundInterface->getFootGround(index) : nullptr;
  FootPlacementIKSolver *solver = FootPlacementIKSolver::create(description, unknown10, *unknown18, ground);
  unknown50[index] = solver;
  if (solver != nullptr) {
    solver->release();
  }
  return solver;
}

void SlopeGroundSolver::setEnablePlacement(bool enable) {
  unknown89 = enable;
  for (u32 i = 0; i < unknown50.size(); i++) {
    if (unknown50[i].get() != nullptr) {
      unknown50[i]->unknown003(enable);
    }
  }
}

void SlopeGroundSolver::solve(const UpdateInfo &info) {
  if (m_iKGroundInterface != nullptr) {
    slopeBody(info);
    if (unknown50.size() != 0) {
      solveFoot(info);
    }
  }
}

void SlopeGroundSolver::solveFoot(const UpdateInfo &info) {
  for (u32 i = 0; i < unknown50.size(); i++) {
    if (unknown50[i].get() != nullptr) {
      unknown50[i]->unknownc0 = unknown40;
      unknown50[i]->solve(info);
    }
  }
}

unknown208 SlopeGroundSolver::calcRotate(const mm::Quat &from, const mm::Quat &to, f32 maxAngle) {
  mm::Vec3 fromAxis = from.rotate(mm::Vec3::unitY);
  mm::Vec3 toAxis = to.rotate(mm::Vec3::unitY);
  f32 cosine = mm::clamp(fromAxis.unknown005(toAxis), -1.0f, 1.0f);
  f32 angle = mm::acos(cosine);
  f32 t = 1.0f;
  f32 absAngle = angle * (angle >= 0.0f ? 1.0f : -1.0f);
  if (absAngle > 0.00000011920929f) {
    t = mm::clamp(maxAngle / absAngle, 0.0f, 1.0f);
  }
  unknown208 result;
  mm::unknown021(result, from, to, t);
  f32 inverseLength = 1.0f / sqrtf(result.x * result.x + result.y * result.y + result.z * result.z + result.w * result.w);
  result.x *= inverseLength;
  result.y *= inverseLength;
  result.z *= inverseLength;
  result.w *= inverseLength;
  return result;
}

const mm::mtl::RTTI *SlopeGroundSolver::getRTTI() const { return &m_rtti; }

} // namespace fw
