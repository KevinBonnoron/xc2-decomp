// No game string names this file: named after its header skd/skd_collision_object.h. The game places these
// instantiations right after skd::CollionArray's constructor, which builds the three shape vectors.
#include "skd/skd_collision_object.h"

#include <math.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep
#include "skd/skd_dynamics.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace skd {

void ShpereCollObj::calc(anm::Pose &pose) {
  const anm::QsTransform &transform = pose.getBoneModelSpace(unknown20);
  mm::Vec3 local(unknown00->unknown20.x, unknown00->unknown20.y, unknown00->unknown20.z);
  mm::Vec3 world = transform.unknown10.rotate(local);
  unknown10 = world + mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
}

void CapsuleCollObj::calc(anm::Pose &pose) {
  const anm::QsTransform &transform = pose.getBoneModelSpace(unknown30);
  mm::Vec3 localPosition(unknown00->unknown20.x, unknown00->unknown20.y, unknown00->unknown20.z);
  mm::Vec3 worldPosition = transform.unknown10.rotate(localPosition);
  mm::Vec3 center = worldPosition + mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
  unknown20 = mm::Quat::mul(unknown00->unknown30, transform.unknown10).rotate(mm::Vec3::unitY);
  f32 half = unknown00->unknown44 * 0.5f;
  unknown10 = center - unknown20 * half;
}

void PlaneCollObj::calc(anm::Pose &pose) {
  const anm::QsTransform &transform = pose.getBoneModelSpace(unknown40);
  mm::Vec3 localPosition(unknown00->unknown20.x, unknown00->unknown20.y, unknown00->unknown20.z);
  mm::unknown011(transform.unknown10, localPosition, unknown20.unknown00);
  unknown20.unknown00 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z) + unknown20.unknown00;
  unknown20.unknown10 = mm::Quat::mul(unknown00->unknown30, transform.unknown10);
  mm::Vec3 normal = unknown20.unknown10.rotate(mm::Vec3::unitY);
  unknown10 = mm::Vec4(normal, -(unknown20.unknown00.x * normal.x + unknown20.unknown00.y * normal.y + unknown20.unknown00.z * normal.z));
}

bool ShpereCollObj::detect(f32 radius, const mm::Vec3 &position, mm::Vec3 *normal) const {
  mm::Vec3 direction = position - unknown10;
  f32 distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  f32 limit = unknown00->unknown40 + radius;
  if (distance < limit) {
    if (direction.unknown003()) {
      direction = mm::Vec3::unitY;
    } else {
      direction.unknown001();
    }
    *normal = direction * (limit - distance);
    return true;
  }
  return false;
}

// Inferred helper: pushes a sphere out along the offset from the nearest point of a capsule axis (unit Y when the offset is about zero); original name unknown.
static bool unknown001(const mm::Vec3 &direction, f32 limit, mm::Vec3 *normal) {
  f32 distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  if (distance < limit) {
    mm::Vec3 axis;
    if (direction.unknown003()) {
      axis = mm::Vec3::unitY;
    } else {
      axis = direction;
      axis.unknown001();
    }
    *normal = axis * (limit - distance);
    return true;
  }
  return false;
}

bool CapsuleCollObj::detect(f32 radius, const mm::Vec3 &position, mm::Vec3 *normal) const {
  mm::Vec3 direction = position - unknown10;
  f32 along = direction.unknown005(unknown20);
  f32 limit = unknown00->unknown40 + radius;
  if (along < 0.0f) {
    f32 distance = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (distance < limit) {
      // Decision 62: with an offset of about zero the game multiplies axis, never written (b.ls at 0x710097b580 to 0x710097b68c, which reads w8 to w10 without a load). With axis set
      // to Vec3::zero first: 181 instructions; to the offset: 142; against 137.
      mm::Vec3 axis;
      if (!direction.unknown003()) {
        axis = direction;
        axis.unknown001();
      }
      *normal = axis * (limit - distance);
      return true;
    }
  } else if (along > unknown00->unknown44) {
    direction = position - (unknown10 + unknown20 * unknown00->unknown44);
    return unknown001(direction, limit, normal);
  } else {
    direction -= unknown20 * along;
    return unknown001(direction, limit, normal);
  }
  return false;
}

bool PlaneCollObj::detect(f32 radius, const mm::Vec3 &position, mm::Vec3 *normal) const {
  mm::Vec4 point(position, 1.0f);
  f32 distance = point.x * unknown10.x + point.y * unknown10.y + point.z * unknown10.z + point.w * unknown10.w - radius;
  if (distance < 0.0f) {
    *normal = mm::Vec3(-(distance * unknown10.x), -(distance * unknown10.y), -(distance * unknown10.z));
    return true;
  }
  return false;
}

CollisionObject::CollisionObject(const ResCollisionArray &collisions, anm::Pose &pose, mm::mtl::IAllocator *allocator)
    : anm::ReferenceObject(allocator), unknown18(allocator, collisions, pose), unknowna0(&pose) {
  pose.addRef();
}

CollisionObject::~CollisionObject() { anm::unknown001(unknowna0); }

void CollisionObject::update() { unknown18.update(*unknowna0); }

// Inferred helper: the bone of a name, INVALID_BONE for a null name; original name unknown. Same statements as gf's static unknown002 (gf_com_model.cpp: a static function
// cannot be shared across units and anm::Skeleton is reserved). Written out in the three loops of CollionArray::CollionArray (0x710097bb08) the block is the same three-line search
// (the constructor also matches written out: 657 instructions).
static u16 unknown003(const anm::Skeleton *skeleton, const char *name) {
  u16 bone = anm::Skeleton::INVALID_BONE;
  if (name != nullptr) {
    bone = skeleton->getBoneID(name);
  }
  return bone;
}

CollionArray::CollionArray(mm::mtl::IAllocator *allocator, const ResCollisionArray &collisions, const anm::Pose &pose)
    : unknown00(&collisions), unknown08(allocator), unknown30(allocator), unknown58(allocator), unknown80(true) {
  const anm::Skeleton *skeleton = pose.unknown18;
  u32 sphereCount = collisions.unknown00.size();
  unknown08.reserve(mm::max(8u, sphereCount), 16);
  unknown08.resize(sphereCount);
  for (u32 i = 0; i < unknown08.size(); i++) {
    unknown08[i].unknown00 = &(*unknown00).unknown00[i];
    unknown08[i].unknown10 = mm::Vec3::zero;
    u16 bone = unknown003(skeleton, unknown08[i].unknown00->unknown10);
    ShpereCollObj &sphere = unknown08[i];
    if (bone == anm::Skeleton::INVALID_BONE) {
      sphere.unknown20 = anm::Skeleton::INVALID_BONE;
      unknown80 = false;
    } else {
      sphere.unknown20 = bone;
    }
  }
  u32 capsuleCount = unknown00->unknown10.size();
  unknown30.reserve(mm::max(8u, capsuleCount), 16);
  unknown30.resize(capsuleCount);
  for (u32 i = 0; i < unknown30.size(); i++) {
    unknown30[i].unknown00 = &(*unknown00).unknown10[i];
    unknown30[i].unknown10 = mm::Vec3::zero;
    unknown30[i].unknown20 = mm::Vec3::zero;
    u16 bone = unknown003(skeleton, unknown30[i].unknown00->unknown10);
    CapsuleCollObj &capsule = unknown30[i];
    if (bone == anm::Skeleton::INVALID_BONE) {
      capsule.unknown30 = anm::Skeleton::INVALID_BONE;
      unknown80 = false;
    } else {
      capsule.unknown30 = bone;
    }
  }
  u32 planeCount = unknown00->unknown20.size();
  unknown58.reserve(mm::max(8u, planeCount), 16);
  unknown58.resize(planeCount);
  for (u32 i = 0; i < unknown58.size(); i++) {
    unknown58[i].unknown00 = &(*unknown00).unknown20[i];
    unknown58[i].unknown10 = mm::Vec4::unitY;
    u16 bone = unknown003(skeleton, unknown58[i].unknown00->unknown10);
    PlaneCollObj &plane = unknown58[i];
    if (bone == anm::Skeleton::INVALID_BONE) {
      plane.unknown40 = anm::Skeleton::INVALID_BONE;
      unknown80 = false;
    } else {
      plane.unknown40 = bone;
    }
  }
}

void CollionArray::update(anm::Pose &pose) {
  if (!unknown80) {
    return;
  }
  for (u32 i = 0; i < unknown08.size(); i++) {
    unknown08[i].calc(pose);
  }
  for (u32 i = 0; i < unknown30.size(); i++) {
    unknown30[i].calc(pose);
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    unknown58[i].calc(pose);
  }
}

} // namespace skd

template void mm::mtl::Vector<skd::ShpereCollObj>::resize(size_t);
template void mm::mtl::Vector<skd::CapsuleCollObj>::resize(size_t);
template void mm::mtl::Vector<skd::PlaneCollObj>::resize(size_t);
template void mm::mtl::Vector<skd::ShpereCollObj>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::ShpereCollObj>::extend(size_t, size_t);
template void mm::mtl::Vector<skd::CapsuleCollObj>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::CapsuleCollObj>::extend(size_t, size_t);
template void mm::mtl::Vector<skd::PlaneCollObj>::expand(size_t, size_t);
template void mm::mtl::Vector<skd::PlaneCollObj>::extend(size_t, size_t);
