#include "anm/anm_skeleton_mapper.h"

#include <algorithm>
#include <string.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace anm {

SkeletonMapper::SkeletonMapper(const Skeleton &skeletonA, const Skeleton &skeletonB, const SkeletonMapperData &data, mm::mtl::IAllocator *pAllocator)
    : ReferenceObject(pAllocator), unknown18(&skeletonA), unknown20(&skeletonB), m_pData(&data), unknown30(pAllocator) {
  u32 count;
  if (data.unknown28 > data.unknown2c) {
    count = data.unknown28;
  } else {
    count = data.unknown2c;
  }
  unknown30.reserve(count);
}

SkeletonMapper::~SkeletonMapper() {}

bool SkeletonMapper::enableBind(const Skeleton &skeletonA, const Skeleton &skeletonB, const SkeletonMapperData &data) {
  if (data.unknown28 == skeletonA.unknown30.size() && data.unknown2c == skeletonB.unknown30.size() && strcmp(skeletonA.unknown18, data.unknown18) == 0 &&
      strcmp(skeletonB.unknown18, data.unknown20) == 0) {
    return true;
  }
  return false;
}

void SkeletonMapper::mapPose(const QsTransform *source, const QsTransform *reference, QsTransform *pose) {
// __LINE__ must be 73 as in the original: it is the line argument of the assert.
#line 73
  MM_ASSERT(m_pData);
  for (u32 i = 0; i < m_pData->unknown30.size(); i++) {
    const unknown00d &pair = m_pData->unknown30[i];
    TransformUtil::mul(source[pair.unknown00], pair.unknown10, &pose[pair.unknown02]);
  }
  for (u32 i = 0; i < m_pData->unknown40.size(); i++) {
    const unknown00e &chain = m_pData->unknown40[i];
    TransformUtil::mul(source[chain.unknown04], chain.unknown10, &pose[chain.unknown02]);
    unknown30.clear();
    for (u16 bone = chain.unknown06; bone != 0 && bone != chain.unknown02; bone = unknown20->unknown003(bone)) {
      unknown30.push_back(bone);
    }
    unknown30.push_back(chain.unknown02);
    mm::Vec3 position = reference[chain.unknown06].unknown00.unknown002();
    for (u32 j = 1; j < unknown30.size() - 1; j++) {
      const QsTransform &local = reference[unknown30[j]];
      position = local.unknown10.rotate(position);
      position.x += local.unknown00.x;
      position.y += local.unknown00.y;
      position.z += local.unknown00.z;
    }
    position = pose[chain.unknown02].unknown10.rotate(position);
    position.x += pose[chain.unknown02].unknown00.x;
    position.y += pose[chain.unknown02].unknown00.y;
    position.z += pose[chain.unknown02].unknown00.z;
    std::reverse(unknown30.begin(), unknown30.end());
    const QsTransform &joint = pose[chain.unknown02];
    QsTransform end;
    TransformUtil::mul(source[chain.unknown04], chain.unknown40, &end);
    mm::Vec4 from = mm::Vec4(position, 1.0f) - joint.unknown00;
    mm::Vec4 to = end.unknown00 - joint.unknown00;
    mm::Quat rotation;
    TransformUtil::calcShortestRotation(from.unknown002(), to.unknown002(), &rotation);
    pose[chain.unknown02].unknown10 = mm::Quat::mul(rotation, pose[chain.unknown02].unknown10);
    for (u32 j = 1; j < unknown30.size() - 1; j++) {
      u16 child = unknown30[j];
      u16 parent = unknown30[j - 1];
      const QsTransform &local = reference[child];
      TransformUtil::mul(pose[parent], local, &pose[child]);
    }
  }
  for (u32 i = 0; i < m_pData->unknown50.size(); i++) {
    u16 bone = m_pData->unknown50[i];
    s16 parent = unknown20->unknown003(bone);
    if (parent >= 0) {
      const QsTransform &local = reference[bone];
      TransformUtil::mul(pose[parent], local, &pose[bone]);
    } else {
      pose[bone] = reference[bone];
    }
  }
}

} // namespace anm
