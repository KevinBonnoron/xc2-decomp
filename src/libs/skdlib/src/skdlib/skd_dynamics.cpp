// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/skdlib/src/skdlib/skd_dynamics.cpp.
#include "skd/skd_dynamics.h"

#include <math.h>
#include <new>
#include <string.h>

#include "anm/anm_qs_transform.h"
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep
#include "skd/skd_collision_object.h"

namespace skd {

Dynamics::Dynamics(CollisionObject &collisionObject, const anm::Array<ResSolver> &solvers, anm::Pose &pose, ForceInterface *force, mm::mtl::IAllocator *allocator)
    : anm::ReferenceObject(allocator), m_pResSolver(&solvers), m_solvers(allocator), unknown48(allocator, pose), unknown198(0.1f), unknown19c(0.0f) {
  unknown190 = &collisionObject;
  collisionObject.addRef();
  unknown48.unknown08 = force;
  createSolver();
}

Dynamics::~Dynamics() {
  anm::unknown001(unknown190);
  destroySolver();
}

#line 237
void Dynamics::createSolver() {
  MM_ASSERT(m_pResSolver);
  MM_ASSERT(m_solvers.size() == 0);
  mm::mtl::IAllocator *allocator = m_pAllocator;
  u32 count = m_pResSolver->size();
  m_solvers.resize(count);
  for (u32 i = 0; i < count; i++) {
    const ResSolver &resSolver = (*m_pResSolver)[i];
    m_solvers[i] = new (allocator->allocate(sizeof(DynamicsSolver), 8)) DynamicsSolver(allocator, resSolver, i);
    m_solvers[i]->init(unknown48);
  }
}

void Dynamics::destroySolver() {
  u32 count = m_pResSolver->size();
  for (u32 i = 0; i < count; i++) {
    delete m_solvers[i];
  }
  m_solvers.clear();
}

// The game's m_solvers[i] asserts are at lines 67 (Dynamics::update) and 89 (Dynamics::updateMT); the function
// start lines are not independently evidenced.
#line 61
void Dynamics::update(f32 deltaTime) {
  if (deltaTime < 0.00000011920928955078125f) {
    return;
  }
  u32 count = m_solvers.size();
  for (u32 i = 0; i < count; i++) {
    MM_ASSERT(m_solvers[i]);
    m_solvers[i]->solve(deltaTime, unknown190->unknown18, unknown48);
  }
}

#line 83
void Dynamics::updateMT(f32 deltaTime, anm::ThreadPool &threadPool) {
  if (deltaTime < 0.00000011920928955078125f) {
    return;
  }
  u32 count = m_solvers.size();
  for (u32 i = 0; i < count; i++) {
    MM_ASSERT(m_solvers[i]);
    m_solvers[i]->solveMT(deltaTime, unknown190->unknown18, unknown48, threadPool);
  }
}

// Inferred helper: transform of a position and a rotation with unit scale, the rotation negated when its w is negative; original name unknown. Inlined twice in
// Dynamics::notifyMovement (0x710097a3f4).
static void unknown004(anm::QsTransform &transform, const mm::Vec3 &position, const mm::Quat &rotation) {
  transform.unknown00 = mm::Vec4(position, 1.0f);
  transform.unknown10 = rotation;
  if (transform.unknown10.w < 0.0f) {
    transform.unknown10.x = -transform.unknown10.x;
    transform.unknown10.y = -transform.unknown10.y;
    transform.unknown10.z = -transform.unknown10.z;
    transform.unknown10.w = -transform.unknown10.w;
  }
  transform.unknown20 = mm::Vec4::unit;
}

void Dynamics::notifyMovement(const mm::Vec3 &position, const mm::Quat &rotation, const mm::Vec3 &previousPosition, const mm::Quat &previousRotation) {
  anm::QsTransform inverse;
  anm::QsTransform current;
  unknown004(current, position, rotation);
  anm::QsTransform previous;
  unknown004(previous, previousPosition, previousRotation);
  anm::TransformUtil::invert(current, &inverse);
  anm::QsTransform delta;
  anm::TransformUtil::mul(inverse, previous, &delta);
  f32 length = sqrtf(delta.unknown00.x * delta.unknown00.x + delta.unknown00.y * delta.unknown00.y + delta.unknown00.z * delta.unknown00.z);
  if (length >= unknown198 && unknown198 > 0.0f) {
    f32 scale = unknown198 / length;
    delta.unknown00.x = scale * delta.unknown00.x;
    delta.unknown00.y = scale * delta.unknown00.y;
    delta.unknown00.z = scale * delta.unknown00.z;
    delta.unknown00.w = scale * delta.unknown00.w;
  }
  if (unknown19c > 0.0f) {
    mm::Vec3 axis = delta.unknown10.rotate(mm::Vec3::unitZ);
    f32 dot = mm::Vec3::unitZ.unknown005(axis);
    f32 cosine = dot < -1.0f ? -1.0f : (dot > 1.0f ? 1.0f : dot);
    f32 ratio = acosf(cosine) / unknown19c;
    if (ratio > 1.0f) {
      f32 t = 1.0f / ratio;
      f32 s = 1.0f - t;
      mm::Quat from;
      from.x = s * mm::Quat::identity.x;
      from.y = s * mm::Quat::identity.y;
      from.z = s * mm::Quat::identity.z;
      from.w = s * mm::Quat::identity.w;
      mm::Quat to;
      to.x = t * delta.unknown10.x;
      to.y = t * delta.unknown10.y;
      to.z = t * delta.unknown10.z;
      to.w = t * delta.unknown10.w;
      mm::Quat blended;
      blended.x = from.x + to.x;
      blended.y = from.y + to.y;
      blended.z = from.z + to.z;
      blended.w = from.w + to.w;
      f32 inverseLength = 1.0f / sqrtf(blended.x * blended.x + blended.y * blended.y + blended.z * blended.z + blended.w * blended.w);
      blended.x = blended.x * inverseLength;
      blended.y = blended.y * inverseLength;
      blended.z = blended.z * inverseLength;
      blended.w = inverseLength * blended.w;
      delta.unknown10 = blended;
    }
  }
  u32 count = m_pResSolver->size();
  for (u32 i = 0; i < count; i++) {
    m_solvers[i]->convertCoordinateSystem(delta);
  }
}

void Dynamics::resetDynamics() {
  u32 count = m_pResSolver->size();
  for (u32 i = 0; i < count; i++) {
    m_solvers[i]->resetNodes(unknown48);
  }
}

f32 Dynamics::getSolverBlendWeight(u32 index) const {
  if (index == static_cast<u32>(-1)) {
    return 0.0f;
  }
  if (m_solvers[index] == nullptr) {
    return 0.0f;
  }
  return m_solvers[index]->m_solverBlendWeight;
}

void Dynamics::setSolverBlendWeight(u32 index, f32 weight) {
  if (index == static_cast<u32>(-1)) {
    return;
  }
  if (m_solvers[index] != nullptr) {
    m_solvers[index]->m_solverBlendWeight = weight;
  }
}

s32 Dynamics::getSolverIndex(const char *name) const {
  s32 index = -1;
  for (u32 i = 0; i < m_solvers.size(); i++) {
    if (m_solvers[i] == nullptr) {
      continue;
    }
    const ResSolver *resSolver = m_solvers[i]->unknown08;
    if (resSolver == nullptr) {
      continue;
    }
    if (strcmp(name, resSolver->unknown00) == 0) {
      index = i;
      break;
    }
  }
  return index;
}

} // namespace skd

template void mm::mtl::Vector<skd::DynamicsSolver *>::extend(size_t, size_t);
template void mm::mtl::Vector<skd::DynamicsSolver *>::resize(size_t);
template void mm::mtl::Vector<skd::Node>::resize(size_t);
template void mm::mtl::Vector<skd::Node>::extend(size_t, size_t);
