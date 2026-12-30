#include "anm/anm_mirror_mapper.h"

#include <math.h>
#include <string.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util-inl.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec4.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

MirrorMapper::MirrorMapper(const Skeleton *pSkeleton, s16 *pBonePairTable, const mm::Quat &quat, mm::mtl::IAllocator *pAllocator)
    : ReferenceObject(pAllocator), unknown18(pSkeleton), unknown20(pAllocator), unknown48(pAllocator) {
  pSkeleton->addRef();
  u32 boneCount = pSkeleton->getBoneCount();
  unknown20.resize(boneCount);
  unknown48.resize(boneCount + 1);
  memcpy(unknown20.m_buffer, pBonePairTable, unknown20.size() * sizeof(s16));
  calcBoneInvariants(quat, 0.0f);
}

void MirrorMapper::canonicalize(f32 tolerance, mm::Quat *quat) {
  static const f32 s = sqrtf(2.0f) / 2.0f;
  static const mm::Quat table[24] = {
      {1.0f, 0.0f, 0.0f, 0.0f},  {0.0f, 1.0f, 0.0f, 0.0f},   {0.0f, 0.0f, 1.0f, 0.0f},  {0.0f, 0.0f, 0.0f, 1.0f},   {s, s, 0.0f, 0.0f},         {s, -s, 0.0f, 0.0f},
      {0.0f, s, s, 0.0f},        {0.0f, s, -s, 0.0f},        {0.0f, 0.0f, s, s},        {0.0f, 0.0f, s, -s},        {s, 0.0f, s, 0.0f},         {s, 0.0f, -s, 0.0f},
      {0.0f, s, 0.0f, s},        {0.0f, s, 0.0f, -s},        {s, 0.0f, 0.0f, s},        {s, 0.0f, 0.0f, -s},        {0.5f, 0.5f, 0.5f, 0.5f},   {0.5f, 0.5f, 0.5f, -0.5f},
      {0.5f, 0.5f, -0.5f, 0.5f}, {0.5f, 0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f, -0.5f},
  };
  for (u32 i = 0; i < 24; i++) {
    const mm::Quat &candidate = table[i];
    if (fabsf(quat->x * candidate.x + quat->y * candidate.y + quat->z * candidate.z + quat->w * candidate.w) >= 1.0f - tolerance) {
      *quat = candidate;
      return;
    }
  }
}

void MirrorMapper::calcBoneInvariants(const mm::Quat &quat, f32 tolerance) {
  Pose pose(unknown18, m_pAllocator);
  pose.setReferencePose();
  pose.syncModelSpace();
  const mm::mtl::Vector<QsTransform> &modelPose = pose.unknown48;
  unknown48[0] = quat;
  u32 boneCount = static_cast<u32>(unknown48.size()) - 1;
  for (u32 i = 0; i < boneCount; i++) {
    s16 pair = unknown20[i];
    if (pair < 0) {
      continue;
    }
    mm::Quat invariant = modelPose[i].unknown10;
    mm::Quat::inverse(invariant);
    invariant.unknown008(quat, invariant);
    invariant.unknown008(modelPose[pair].unknown10, invariant);
    invariant.unknown013();
    canonicalize(tolerance, &invariant);
    unknown48[static_cast<s16>(i) + 1UL] = invariant;
  }
}

// Inferred role: rotate translation by the parent invariant and reflect all four components; original name unknown.
static void unknown004(mm::Vec4 &out, const mm::Vec4 &v, const mm::Quat &q) {
  unknown015(out, v, q);
  out.x = -out.x;
  out.y = -out.y;
  out.z = -out.z;
  out.w = -out.w;
}

// Inferred role: invert a copy of the bone invariant in place; original name unknown.
static void unknown003(mm::Quat &inverse, const mm::Quat &bone) {
  inverse = bone;
  mm::Quat::unknown002(inverse, inverse);
}

void MirrorMapper::mirrorPose(const Binding &, const Binding &destination, const QsTransform *pSource, QsTransform *pDestination) const {
  for (u32 i = 0; i < destination.m_indexTable.size(); i++) {
    s16 pair = unknown20[i];
    if (pair < 0) {
      pDestination[i] = pSource[i];
    } else {
      const mm::Quat &parent = unknown48[unknown18->unknown003(i) + 1UL];
      const mm::Quat &bone = unknown48[static_cast<s16>(i) + 1UL];
      const QsTransform &in = pSource[i];
      QsTransform &out = pDestination[pair];
      unknown004(out.unknown00, in.unknown00, parent);
      mm::Quat inverse;
      unknown003(inverse, bone);
      out.unknown10 = mm::Quat::mul(inverse, in.unknown10);
      out.unknown10 = mm::Quat::mul(out.unknown10, parent);
      out.unknown20 = in.unknown20;
    }
  }
}

void MirrorMapper::mirrorExtractMotion(const QsTransform &source, QsTransform *destination) const {
  const mm::Quat &parent = unknown48[0];
  const mm::Quat &bone = unknown48[1];
  unknown004(destination->unknown00, source.unknown00, parent);
  mm::Quat inverse;
  unknown003(inverse, bone);
  destination->unknown10 = mm::Quat::mul(inverse, source.unknown10);
  destination->unknown10 = mm::Quat::mul(destination->unknown10, parent);
  destination->unknown20 = source.unknown20;
}

void MirrorMapper::setBonePairTable(s16 *pBonePairTable) { memcpy(unknown20.m_buffer, pBonePairTable, unknown20.size() * sizeof(s16)); }

MirrorMapper::~MirrorMapper() { unknown001(unknown18); }

} // namespace anm
