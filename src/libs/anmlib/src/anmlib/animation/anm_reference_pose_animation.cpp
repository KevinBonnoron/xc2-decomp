#include "anm/anm_reference_pose_animation.h"

#include <algorithm>
#include <new>

#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_skeleton.h"
#include "mm_mtl/allocator.h"

namespace anm {

ReferencePoseAnimation::ReferencePoseAnimation(const Skeleton *skeleton, mm::mtl::IAllocator *pAllocator) : Animation(pAllocator), unknown48(skeleton) {
  skeleton->addRef();
  unknown20 = -4;
  unknown18 = "reference_pose";
  unknown22 = 1;
  unknown23 = 0;
  unknown24 = 30.0f;
  unknown28 = 0.033333335f;
  unknown2c = 1;
  unknown30.m_pElements = nullptr;
  unknown30.m_size = 0;
  unknown40 = nullptr;
}

ReferencePoseAnimation::~ReferencePoseAnimation() { unknown001(unknown48); }

Binding *ReferencePoseAnimation::createBinding() {
  u32 boneCount = unknown48->getBoneCount();
  u32 size = boneCount * sizeof(s16) + sizeof(Binding);
  mm::mtl::IAllocator *pAllocator = m_pAllocator;
  Binding *binding = new (pAllocator->allocate(size, 8)) Binding(pAllocator);
  binding->m_pAnimation = this;
  addRef();
  // Integer sum: a pointer known non-null would drop the asserts which the game keeps in the loop below.
  binding->m_indexTable.m_pElements = reinterpret_cast<s16 *>(reinterpret_cast<size_t>(binding) + sizeof(Binding));
  binding->m_indexTable.m_size = boneCount;
  std::fill_n(binding->m_indexTable.m_pElements, boneCount, -1);
  for (u16 i = 0; i < boneCount; i++) {
    binding->m_indexTable[i] = i;
  }
  binding->unknown30.m_pElements = nullptr;
  binding->unknown30.m_size = 0;
  binding->addRef();
  return binding;
}

void ReferencePoseAnimation::sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const {
  u32 count = binding.m_indexTable.size();
  if (count != 0) {
    const Array<QsTransform> referencePose = unknown48->unknown40;
    for (u32 i = 0; i < count; i++) {
      s16 index = binding.m_indexTable[i];
      if (index >= 0) {
        transforms[i] = referencePose[index];
      }
    }
  }
}

s32 ReferencePoseAnimation::getImplType() const { return -4; }

} // namespace anm
