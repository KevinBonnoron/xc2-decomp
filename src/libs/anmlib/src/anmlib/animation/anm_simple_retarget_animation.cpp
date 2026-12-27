#include "anm/anm_simple_retarget_animation.h"

#include <algorithm>
#include <new>

#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_simple_mapper.h"
#include "anm/anm_skeleton.h"
#include "mm/mm_std_base.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/vector.h"

namespace anm {

SimpleRetargetAnimation::SimpleRetargetAnimation(const Binding *pOriginal, const SimpleMapper *pMapper, mm::mtl::IAllocator *pAllocator)
    : Animation(pAllocator), m_pMapper(pMapper), m_pOriginal(pOriginal), unknowna0(nullptr) {
  MM_ASSERT(m_pMapper->m_pSkeletonA->getBoneCount() == m_pOriginal->m_indexTable.size());
  m_pMapper->addRef();
  m_pOriginal->addRef();
  unknown58 = m_pOriginal->m_pAnimation->unknown18;
  unknown58 += "_simple_map";
  const Animation *original = pOriginal->m_pAnimation;
  unknown18 = unknown58.c_str();
  unknown21 = original->unknown21;
  unknown20 = -3;
  unknown22 = original->unknown22;
  unknown23 = original->unknown23;
  unknown24 = original->unknown24;
  unknown28 = original->unknown28;
  unknown2c = original->unknown2c;
  Annotetion *annotations = original->unknown30.m_pElements;
  u32 annotationNum = original->unknown30.size();
  unknown30.m_pElements = annotations;
  unknown30.m_size = annotationNum;
}

SimpleRetargetAnimation::~SimpleRetargetAnimation() {
  unknown001(m_pMapper);
  unknown001(m_pOriginal);
  if (m_pAllocator != nullptr && unknowna0 != nullptr) {
    m_pAllocator->deallocate(unknowna0);
  }
}

Binding *SimpleRetargetAnimation::createBinding() {
  u32 boneCount = m_pMapper->m_pSkeletonB->getBoneCount();
  u32 size = boneCount * sizeof(s16) + sizeof(Binding);
  mm::mtl::IAllocator *pAllocator = m_pAllocator;
  Binding *binding = new (pAllocator->allocate(size, 8)) Binding(pAllocator);
  binding->m_pAnimation = this;
  addRef();
  binding->m_indexTable.m_pElements = reinterpret_cast<s16 *>(reinterpret_cast<size_t>(binding) + sizeof(Binding));
  binding->m_indexTable.m_size = boneCount;
  std::fill_n(binding->m_indexTable.m_pElements, boneCount, -1);
  u32 mappedNum = m_pMapper->unknown28.size();
  for (u16 i = 0; i < mappedNum; i++) {
    s16 index = m_pMapper->unknown28[i];
    if (index != -1) {
      binding->m_indexTable[i] = m_pOriginal->m_indexTable[index];
    }
  }
  u32 slotNum = m_pMapper->m_pSkeletonB->unknown50.size();
  u32 truckNum = 0;
  for (u16 i = 0; i < slotNum; i++) {
    truckNum += m_pMapper->m_pSkeletonB->unknown002(i).unknown18.size();
  }
  u32 dataSize = slotNum * sizeof(ExtraBinding) + truckNum * sizeof(s16);
  unknowna0 = pAllocator->allocate(dataSize, 8);
  ExtraBinding *next = static_cast<ExtraBinding *>(unknowna0);
  for (u32 i = 0; i < slotNum; next++, i++) {
    ExtraBinding *extraBinding = new (next) ExtraBinding;
    const ExtraTruckSlot &slot = m_pMapper->m_pSkeletonB->unknown50[i];
    s16 slotID = m_pMapper->m_pSkeletonA->getExtraTruckSlotID(slot.unknown00);
    if (slotID != -1 && m_pOriginal->unknown30.size() > slotID) {
      extraBinding->unknown00 = m_pOriginal->unknown30[slotID].unknown00;
    } else {
      extraBinding->unknown00 = nullptr;
    }
  }
  binding->unknown30.m_pElements = static_cast<ExtraBinding *>(unknowna0);
  binding->unknown30.m_size = slotNum;
  s16 *table = reinterpret_cast<s16 *>(next);
  for (u32 i = 0; i < slotNum; i++) {
    const mm::mtl::Vector<s16> &truckMap = m_pMapper->unknown50[i];
    ExtraBinding &extraBinding = binding->unknown30[i];
    const ExtraTruckSlot &slot = m_pMapper->m_pSkeletonB->unknown002(i);
    u32 count = slot.unknown18.size();
    if (count != 0) {
      extraBinding.unknown08.m_pElements = table;
      extraBinding.unknown08.m_size = count;
      s16 slotID = m_pMapper->m_pSkeletonA->getExtraTruckSlotID(slot.unknown00);
      if (slotID != -1 && slotID < m_pOriginal->unknown30.size()) {
        const ExtraBinding &source = m_pOriginal->unknown30[slotID];
        for (u32 j = 0; j < count; j++) {
          // The game indexes the truck map with the slot, not with the truck.
          s16 index = truckMap[i];
          if (index > 0) {
            extraBinding.unknown08[j] = source.unknown08[index];
          } else {
            extraBinding.unknown08[j] = -1;
          }
        }
      } else {
        extraBinding.unknown08.unknown001(-1);
      }
      table += count;
    } else {
      extraBinding.unknown08.m_pElements = nullptr;
      extraBinding.unknown08.m_size = 0;
    }
  }
  binding->addRef();
  return binding;
}

s32 SimpleRetargetAnimation::getImplType() const { return m_pOriginal->m_pAnimation->getImplType(); }

void SimpleRetargetAnimation::sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const { m_pOriginal->m_pAnimation->sampleTrucks(time, binding, transforms); }

bool SimpleRetargetAnimation::getExtractMotion(f32 time, QsTransform *transform) const { return m_pOriginal->m_pAnimation->getExtractMotion(time, transform); }

bool SimpleRetargetAnimation::getDeltaExtractMotion(f32 previousTime, f32 time, bool looped, QsTransform *transform) const {
  return m_pOriginal->m_pAnimation->getDeltaExtractMotion(previousTime, time, looped, transform);
}

} // namespace anm
