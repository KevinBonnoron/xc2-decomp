#include "anm/anm_asm_blender.h"

#include <float.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_asm_callback_detector.h"
#include "anm/anm_blender.h"
#include "anm/anm_control.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_factory.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_res_clip_data.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/vector.h"

namespace anm {
class Binding;

AsmBlender::AsmBlender() : m_pBlender(nullptr), unknown20(false) {}

AsmBlender::~AsmBlender() {}

void AsmBlender::setup(const ResASM &resAsm, mm::mtl::IAllocator &allocator) { m_pBlender = Factory::createBlender(resAsm.m_pSkeleton, &allocator); }

void AsmBlender::cleanup() {
  unknown001(m_pBlender);
  mm::mtl::IntrusiveList<AsmClip>::iterator it = unknown08.begin();
  while (it != unknown08.end()) {
    it = unknown08.erase(it);
  }
  unknown20 = false;
}

void AsmBlender::sampleTrucks(u32 count, QsTransform *transforms) {
  if (m_pBlender != nullptr && !unknown20) {
    m_pBlender->sampleTrucks(count, transforms);
  }
  unknown002();
}

void AsmBlender::sampleTrucksMS(u32 count, QsTransform *transforms) {
  if (m_pBlender != nullptr && !unknown20) {
    m_pBlender->sampleTrucksMS(count, transforms);
  }
  unknown002();
}

void AsmBlender::sampleExtraTrucks(u16 slot, u32 count, f32 *values) {
  if (m_pBlender == nullptr) {
    return;
  }
  m_pBlender->sampleExtraTrucks(slot, count, values);
  Util::clampLimitExtraTruck(m_pBlender->unknown40->unknown50[slot], count, values);
}

bool AsmBlender::addClip(AsmClip &clip) {
  if (clip.unknown10 == nullptr || !m_pBlender->addControl(clip.unknown10)) {
    return false;
  }
  unknown08.push_back(&clip);
  unknown20 = false;
  return true;
}

void AsmBlender::removeClip(AsmClip &clip) {
  if (clip.unknown10 != nullptr && m_pBlender->removeControl(clip.unknown10)) {
    unknown08.erase(&clip);
  }
  unknown20 = false;
}

void AsmBlender::getDeltaExtractMotion(f32 deltaTime, QsTransform *transform) const {
// __LINE__ must be 133 as in the original: it is the line argument of the assert.
#line 133
  MM_ASSERT(m_pBlender);
  transform->unknown001();
  f32 weightSum = 0.0f;
  bool found = false;
  mm::mtl::IntrusiveList<AsmClip>::iterator it = unknown08.begin();
  while (it != unknown08.end()) {
    const Control *control = it.get()->unknown10;
    const Binding &binding = *control->m_pBinding;
    f32 weight = control->unknown4c;
    u8 blendHint = Util::getBlendHint(binding);
    if (weight > FLT_EPSILON && blendHint != 1) {
      const ResClipData *resClipData = it.get()->unknown18;
      QsTransform motion;
      if (Util::calcDeltaExtractMotion(binding, control->unknown48, deltaTime, resClipData->unknown10, resClipData->unknown14, &motion)) {
        weightSum += weight;
        found = true;
        mm::Vec4 translation = motion.unknown00;
        transform->unknown00.x = weight * translation.x + transform->unknown00.x;
        transform->unknown00.y = weight * translation.y + transform->unknown00.y;
        transform->unknown00.z = weight * translation.z + transform->unknown00.z;
        transform->unknown00.w = weight * translation.w + transform->unknown00.w;
        mm::Vec4 scale = motion.unknown20;
        transform->unknown20.x = weight * scale.x + transform->unknown20.x;
        transform->unknown20.y = weight * scale.y + transform->unknown20.y;
        transform->unknown20.z = weight * scale.z + transform->unknown20.z;
        transform->unknown20.w = weight * scale.w + transform->unknown20.w;
        mm::Quat rotation = motion.unknown10;
        f32 dot = rotation.x * transform->unknown10.x + rotation.y * transform->unknown10.y + rotation.z * transform->unknown10.z + rotation.w * transform->unknown10.w;
        f32 sign = dot >= 0.0f ? 1.0f : -1.0f;
        f32 x = rotation.x * sign;
        f32 y = rotation.y * sign;
        f32 z = rotation.z * sign;
        f32 w = rotation.w * sign;
        x = weight * x;
        y = weight * y;
        z = weight * z;
        w = weight * w;
        transform->unknown10.x = transform->unknown10.x + x;
        transform->unknown10.y = transform->unknown10.y + y;
        transform->unknown10.z = transform->unknown10.z + z;
        transform->unknown10.w = transform->unknown10.w + w;
      }
    }
    ++it;
  }
  if (found && weightSum > FLT_EPSILON) {
    f32 inverse = 1.0f / weightSum;
    transform->unknown00.x = inverse * transform->unknown00.x;
    transform->unknown00.y = inverse * transform->unknown00.y;
    transform->unknown00.z = inverse * transform->unknown00.z;
    transform->unknown00.w = inverse * transform->unknown00.w;
    transform->unknown20.x = inverse * transform->unknown20.x;
    transform->unknown20.y = inverse * transform->unknown20.y;
    transform->unknown20.z = inverse * transform->unknown20.z;
    transform->unknown20.w = inverse * transform->unknown20.w;
    transform->unknown10.x = inverse * transform->unknown10.x;
    transform->unknown10.y = inverse * transform->unknown10.y;
    transform->unknown10.z = inverse * transform->unknown10.z;
    transform->unknown10.w = inverse * transform->unknown10.w;
    transform->unknown10.unknown013();
  } else {
    transform->unknown00 = mm::Vec4::zero;
    transform->unknown10 = mm::Quat::identity;
    transform->unknown20 = mm::Vec4::unit;
  }
}

AsmClip::AsmClip() : unknown10(nullptr), unknown18(nullptr) {}

AsmClip::~AsmClip() { destroyControl(); }

void AsmClip::destroyControl() {
  if (unknown10 != nullptr) {
    unknown10->release();
    unknown10 = nullptr;
  }
  unknown18 = nullptr;
}

void AsmClip::createControl(const ResClipData &resClipData, mm::mtl::IAllocator &allocator) {
  unknown10 = Factory::createControl(resClipData.m_pBinding, &allocator);
  unknown18 = &resClipData;
}

bool AsmClip::update(f32 deltaTime, AsmListener *listener) {
  if (unknown10 == nullptr) {
    return true;
  }

  PlayMode playMode = Util::getPlayMode(*unknown10->m_pBinding);
  f32 previousTime = unknown10->unknown48;
  f32 time = previousTime + unknown10->unknown50 * deltaTime;
  f32 localTime = Util::calcLocalTime(time, unknown18->unknown10, unknown18->unknown14, playMode);
  unknown10->setLocalTime(localTime);
  bool end = time != localTime;
  bool reverse = unknown18->unknown00->speed < 0.0f;
  bool looped = playMode == PLAY_MODE_LOOP && end;
  if (listener != nullptr) {
    for (u32 i = 0; i < unknown18->unknown18.size(); i++) {
      if (!unknown18->unknown18[i].empty()) {
        CallBackDetector::executeFrame(*listener, previousTime, localTime, reverse, looped, unknown18->unknown18[i]);
      }
    }
  }

  if (playMode == PLAY_MODE_ONCE) {
    end = time >= unknown18->unknown14 - 0.0001f;
  }
  return end;
}

void AsmClip::setLocalTime(f32 time) {
  if (unknown10 != nullptr) {
    unknown10->setLocalTime(time);
  }
}

f32 AsmClip::getLocalTime() const {
  if (unknown10 != nullptr) {
    return unknown10->unknown48;
  }
  return 0.0f;
}

void AsmClip::setSpeed(f32 speed) {
  if (unknown10 != nullptr) {
    unknown10->unknown50 = unknown18->unknown00->speed * speed;
  }
}

void AsmClip::setWeight(f32 weight) {
  if (unknown10 != nullptr) {
    unknown10->unknown4c = unknown18->unknown00->weight * weight;
  }
}

} // namespace anm
