#include "anm/anm_blender.h"

#include <algorithm>
#include <float.h>
#include <new>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_blend_util.h"
#include "anm/anm_control.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_space_resolve_util.h"
#include "anm/anm_transform_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/allocator.h"

namespace anm {

Blender::Blender(const Skeleton *skeleton, mm::mtl::IAllocator *allocator) : ReferenceObject(allocator), unknown18(allocator), unknown40(skeleton) {
  if (unknown40 == nullptr) {
    mm::MMStdBase::mmAssert("m_pSkeleton", __FILE__, __LINE__);
  }
  unknown40->addRef();
  unknown18.reserve(8);
  u32 boneCount = unknown40->unknown30.size();
  unknown48 = new (allocator->allocate(sizeof(Work), 8)) Work;
  u32 truckCount = 0;
  u32 slotCount = unknown40->unknown50.size();
  for (u32 i = 0; i < slotCount; i++) {
    u32 count = unknown40->unknown002(i).unknown18.size();
    if (truckCount <= count) {
      truckCount = count;
    }
  }
  unknown48->unknown50.setAllocator(allocator);
  unknown48->unknown50.resize(truckCount);
  unknown48->unknown00.setAllocator(allocator);
  unknown48->unknown00.resize(boneCount > truckCount ? boneCount : truckCount);
  unknown48->unknown28.setAllocator(allocator);
  unknown48->unknown28.resize(boneCount);
  unknown48->unknown78.setAllocator(allocator);
  unknown48->unknown78.resize(boneCount);
}

Blender::~Blender() {
  for (u32 i = 0; i < unknown18.size(); i++) {
    unknown18[i]->release();
  }
  unknown18.clear();
  unknown001(unknown40);
  unknown48->~Work();
  m_pAllocator->deallocate(unknown48);
  unknown48 = nullptr;
}

bool Blender::addControl(Control *pControl) {
  MM_ASSERT(pControl);
  if (pControl->m_pBinding->m_indexTable.size() == unknown40->unknown30.size()) {
    pControl->addRef();
    unknown18.push_back(pControl);
    return true;
  }
  return false;
}

bool Blender::removeControl(Control *pControl) {
  Control **it = mm::mtl::find(unknown18.begin(), unknown18.end(), pControl);
  if (it == unknown18.end()) {
    return false;
  }
  unknown18.erase(it);
  pControl->release();
  return true;
}

void Blender::sampleTrucks(u32 count, QsTransform *transforms) {
  const Skeleton *skeleton = unknown40;
  if (skeleton->getBoneCount() != count) {
    return;
  }
  if (unknown18.size() != 0) {
    Work *work = unknown48;
    for (u32 i = 0; i < count; i++) {
      transforms[i].unknown001();
    }
    std::fill(work->unknown00.begin(), work->unknown00.end(), 0.0f);
    {
      BlendNormalDst dst = {transforms, work->unknown00.m_buffer};
      for (u32 i = 0; i < unknown18.size(); i++) {
        const Binding *binding = unknown18[i]->m_pBinding;
        const Animation *animation = binding->m_pAnimation;
        if (animation->unknown23 != 0 || animation->unknown20 == 2) {
          continue;
        }
        f32 weight = unknown18[i]->unknown4c;
        if (weight < FLT_EPSILON) {
          continue;
        }
        switch (animation->unknown21) {
        case 0:
          unknown18[i]->sampleTrucks(work->unknown28.size(), work->unknown28.m_buffer);
          break;
        case 1: {
          QsTransform *poses = work->unknown28.m_buffer;
          unknown18[i]->sampleTrucks(work->unknown28.size(), poses);
          SpaceResolveUtil::clacPoseMSNoTruck(binding, unknown40, poses);
          SpaceResolveUtil::convertMStoLS(unknown40, poses);
          break;
        }
        default:
          continue;
        }
        Control *control = unknown18[i];
        BlendSrc src = {static_cast<u32>(work->unknown28.size()), work->unknown28.m_buffer, control->unknown20.m_buffer, weight};
        BlendUtil::blendNormal(src, &dst);
      }
    }
    {
      NormalizeSrc normalizeSrc = {count, unknown40->unknown40.m_pElements, work->unknown00.m_buffer};
      BlendUtil::normalizePose(normalizeSrc, transforms);
    }
    {
      BlendAddDst addDst = {transforms};
      for (u32 i = 0; i < unknown18.size(); i++) {
        const Animation *animation = unknown18[i]->m_pBinding->m_pAnimation;
        if (animation->unknown23 != 1) {
          continue;
        }
        f32 weight = unknown18[i]->unknown4c;
        if (weight < FLT_EPSILON || animation->unknown21 != 0) {
          continue;
        }
        unknown18[i]->sampleTrucks(work->unknown28.size(), work->unknown28.m_buffer);
        Control *control = unknown18[i];
        BlendSrc src = {static_cast<u32>(work->unknown28.size()), work->unknown28.m_buffer, control->unknown20.m_buffer, weight};
        BlendUtil::blendAdd(src, &addDst);
      }
    }
  } else {
    for (u32 i = 0; i < count; i++) {
      transforms[i] = skeleton->unknown40[i];
    }
  }
}

void Blender::sampleTrucksMS(u32 count, QsTransform *transforms) {
  const Skeleton *skeleton = unknown40;
  if (skeleton->getBoneCount() != count) {
    return;
  }
  if (unknown18.size() != 0) {
    Work *work = unknown48;
    for (u32 i = 0; i < count; i++) {
      transforms[i].unknown001();
    }
    std::fill(work->unknown00.begin(), work->unknown00.end(), 0.0f);
    {
      BlendNormalDst dst = {transforms, work->unknown00.m_buffer};
      for (u32 i = 0; i < unknown18.size(); i++) {
        const Binding *binding = unknown18[i]->m_pBinding;
        const Animation *animation = binding->m_pAnimation;
        if (animation->unknown23 != 0 || animation->unknown20 == 2) {
          continue;
        }
        f32 weight = unknown18[i]->unknown4c;
        if (weight < FLT_EPSILON) {
          continue;
        }
        switch (animation->unknown21) {
        case 0: {
          QsTransform *poses = work->unknown28.m_buffer;
          unknown18[i]->sampleTrucks(work->unknown28.size(), poses);
          SpaceResolveUtil::setReferencePoseNoTruck(binding, unknown40, poses);
          SpaceResolveUtil::convertLStoMS(unknown40, poses);
          break;
        }
        case 1:
          unknown18[i]->sampleTrucks(work->unknown28.size(), work->unknown28.m_buffer);
          break;
        default:
          continue;
        }
        Control *control = unknown18[i];
        BlendSrc src = {static_cast<u32>(work->unknown28.size()), work->unknown28.m_buffer, control->unknown20.m_buffer, weight};
        BlendUtil::blendNormal(src, &dst);
      }
    }
    {
      NormalizeMSSrc normalizeSrc = {unknown40, work->unknown00.m_buffer};
      BlendUtil::normalizePoseMS(normalizeSrc, transforms);
    }
    mm::mtl::Vector<bool> &mask = unknown48->unknown78;
    for (u32 i = 0; i < unknown18.size(); i++) {
      const Control *control = unknown18[i];
      for (u32 j = 0; j < count; j++) {
        s16 parent = unknown40->unknown003(j);
        if (parent == -1) {
          continue;
        }
        if (control->unknown20[parent] != 0.0f || mask[parent]) {
          mask[j] = true;
        }
      }
    }
    SpaceResolveUtil::convertMStoLSPartial(unknown40, mask.m_buffer, transforms);
    {
      BlendAddDst addDst = {transforms};
      for (u32 i = 0; i < unknown18.size(); i++) {
        const Animation *animation = unknown18[i]->m_pBinding->m_pAnimation;
        if (animation->unknown23 != 1) {
          continue;
        }
        f32 weight = unknown18[i]->unknown4c;
        if (weight < FLT_EPSILON || animation->unknown21 != 0) {
          continue;
        }
        unknown18[i]->sampleTrucks(work->unknown28.size(), work->unknown28.m_buffer);
        Control *control = unknown18[i];
        BlendSrc src = {static_cast<u32>(work->unknown28.size()), work->unknown28.m_buffer, control->unknown20.m_buffer, weight};
        BlendUtil::blendAdd(src, &addDst);
      }
    }
    SpaceResolveUtil::convertLStoMSPartial(unknown40, mask.m_buffer, transforms);
  } else {
    for (u32 i = 0; i < count; i++) {
      s16 parent = unknown40->unknown003(i);
      if (parent == -1) {
        transforms[i] = skeleton->unknown40[i];
      } else {
        TransformUtil::mul(transforms[parent], skeleton->unknown40[i], &transforms[i]);
      }
    }
  }
}

void Blender::sampleExtraTrucks(u16 slot, u32 count, f32 *values) {
  Work *work = unknown48;
  for (u32 i = 0; i < count; i++) {
    values[i] = 0.0f;
  }
  std::fill(work->unknown00.begin(), work->unknown00.end(), 0.0f);
  {
    BlendNormalExtraTruckDst dst = {values, work->unknown00.m_buffer};
    for (u32 i = 0; i < unknown18.size(); i++) {
      f32 weight = unknown18[i]->unknown4c;
      if (weight < FLT_EPSILON) {
        continue;
      }
      const Binding *pBinding = unknown18[i]->m_pBinding;
      // __LINE__ must be 573 as in the original: it is the line argument of the assert.
#line 573
      MM_ASSERT(pBinding);
      if (pBinding->unknown30.size() > slot) {
        const ExtraBinding &extraBinding = pBinding->unknown30[slot];
        const unknown002 *extraTruck = extraBinding.unknown00;
        if (extraTruck != nullptr && extraTruck->unknown11 == 0 && extraTruck->unknown10 != 2) {
          f32 *buffer = unknown48->unknown50.m_buffer;
          if (unknown18[i]->sampleExtraTrucks(slot, count, buffer)) {
            BlendExtraTruckSrc src = {count, buffer, &extraBinding.unknown08, weight};
            BlendUtil::blendNormalExtraTruck(src, &dst);
          }
        }
      }
    }
  }
  const ExtraTruckSlot &extraTruckSlot = unknown40->unknown002(slot);
  {
    NormalizeExtraTruckSrc src = {count, &extraTruckSlot.unknown18, work->unknown00.m_buffer, &extraTruckSlot};
    BlendUtil::normalizeExtraTruck(src, values);
  }
  {
    BlendAddExtraTruckDst addDst = {values};
    for (u32 i = 0; i < unknown18.size(); i++) {
      f32 weight = unknown18[i]->unknown4c;
      if (weight < FLT_EPSILON) {
        continue;
      }
      const Binding *pBinding = unknown18[i]->m_pBinding;
      // __LINE__ must be 640 as in the original: it is the line argument of the assert.
#line 640
      MM_ASSERT(pBinding);
      if (pBinding->unknown30.size() > slot) {
        const ExtraBinding &extraBinding = pBinding->unknown30[slot];
        const unknown002 *extraTruck = extraBinding.unknown00;
        if (extraTruck != nullptr && extraTruck->unknown11 == 1 && extraTruck->unknown10 != 2) {
          f32 *buffer = unknown48->unknown50.m_buffer;
          if (unknown18[i]->sampleExtraTrucks(slot, count, buffer)) {
            BlendExtraTruckSrc src = {count, buffer, &extraBinding.unknown08, weight};
            BlendUtil::blendAddExtraTruck(src, &addDst);
          }
        }
      }
    }
  }
  for (u32 i = 0; i < count; i++) {
    const unknown00f &limit = extraTruckSlot.unknown28[i];
    values[i] = mm::clamp(values[i], limit.unknown00, limit.unknown04);
  }
}

void Blender::getDeltaExtractMotion(f32 deltaTime, QsTransform *pDst) const {
// __LINE__ must be 502 as in the original: it is the line argument of the assert.
#line 502
  MM_ASSERT(pDst);
  pDst->unknown001();
  f32 weightSum = 0.0f;
  bool found = false;
  for (u32 i = 0; i < unknown18.size(); i++) {
    f32 weight = unknown18[i]->unknown4c;
    Control *const &control = unknown18[i];
    QsTransform motion;
    if (weight > FLT_EPSILON && control->m_pBinding->m_pAnimation->unknown23 != 1) {
      weightSum += weight;
      if (unknown18[i]->getDeltaExtractMotion(deltaTime, &motion)) {
        mm::Vec4 translation = motion.unknown00;
        pDst->unknown00.x += weight * translation.x;
        pDst->unknown00.y += weight * translation.y;
        pDst->unknown00.z += weight * translation.z;
        pDst->unknown00.w += weight * translation.w;
        mm::Vec4 scale = motion.unknown20;
        pDst->unknown20.x += weight * scale.x;
        pDst->unknown20.y += weight * scale.y;
        pDst->unknown20.z += weight * scale.z;
        pDst->unknown20.w += weight * scale.w;
        mm::Quat rotation = motion.unknown10;
        f32 sign = rotation.x * pDst->unknown10.x + rotation.y * pDst->unknown10.y + rotation.z * pDst->unknown10.z + rotation.w * pDst->unknown10.w >= 0.0f ? 1.0f : -1.0f;
        pDst->unknown10.x += weight * (rotation.x * sign);
        pDst->unknown10.y += weight * (rotation.y * sign);
        pDst->unknown10.z += weight * (rotation.z * sign);
        pDst->unknown10.w += weight * (rotation.w * sign);
        found = true;
      }
    }
  }
  if (!(found && weightSum > FLT_EPSILON)) {
    pDst->unknown00 = mm::Vec4::zero;
    pDst->unknown10 = mm::Quat::identity;
    pDst->unknown20 = mm::Vec4::unit;
  } else {
    f32 inverse = 1.0f / weightSum;
    pDst->unknown00.x *= inverse;
    pDst->unknown00.y *= inverse;
    pDst->unknown00.z *= inverse;
    pDst->unknown00.w *= inverse;
    pDst->unknown20.x *= inverse;
    pDst->unknown20.y *= inverse;
    pDst->unknown20.z *= inverse;
    pDst->unknown20.w *= inverse;
    pDst->unknown10.x *= inverse;
    pDst->unknown10.y *= inverse;
    pDst->unknown10.z *= inverse;
    pDst->unknown10.w *= inverse;
  }
}

void Blender::update(f32 deltaTime) {
  Control **it = unknown18.begin();
  Control **last = unknown18.end();
  for (; it != last; ++it) {
    (*it)->update(deltaTime);
  }
}

} // namespace anm
