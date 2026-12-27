#include "anm/anm_res_clip_data.h"

#include <algorithm>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_factory.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_res_resolver.h"
#include "anm/anm_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"

namespace anm {

class MirrorMapper;
class SimpleMapper;

ResClipData::ResClipData() : unknown00(nullptr), m_pBinding(nullptr), unknown10(0.0f), unknown14(0.0f), unknowne0(false) {}

void ResClipData::setup(const ResClipInfo &info, const ResResolver &resolver, mm::mtl::IAllocator &allocator) {
#line 42
  MM_ASSERT(m_pBinding == nullptr);
  unknown00 = &info;
  m_pBinding = resolver.importBinding(info.unknown00, info.unknown08);
  if (m_pBinding != nullptr) {
    if (info.unknown0c & 8) {
      const SimpleMapper *mapper = resolver.getSimpleMapper();
      if (mapper != nullptr) {
        m_pBinding = Factory::createRetargetAnimation(m_pBinding, mapper, &allocator);
      }
    }
    if (info.unknown0c & 1) {
      const MirrorMapper *mapper = resolver.getMirrorMapper();
      if (mapper != nullptr) {
        m_pBinding = Factory::createMirrorAnimation(m_pBinding, mapper, &allocator);
      }
    }
  }
  if (m_pBinding == nullptr) {
    m_pBinding = Factory::createReferencePoseAnimation(resolver.getSkekelton(), &allocator);
  }
  if (m_pBinding != nullptr && info.unknown18 < 0.0f) {
    unknown10 = Util::getPlayBackTime(*m_pBinding);
  } else {
    unknown10 = info.unknown18;
  }
  if (m_pBinding != nullptr && info.unknown1c < 0.0f) {
    unknown14 = Util::getPlayBackTime(*m_pBinding) - unknown10;
  } else {
    unknown14 = info.unknown1c - unknown10;
  }
  for (u32 i = 0; i < unknown18.size(); i++) {
    unknown18[i].setAllocator(&allocator);
  }
  if (m_pBinding != nullptr) {
    const Animation *pAnimation = m_pBinding->m_pAnimation;
    unknown18[0].reserve(pAnimation->unknown30.size());
    for (u32 i = 0; i < pAnimation->unknown30.size(); i++) {
      const Annotetion &annotation = pAnimation->unknown30[i];
      AsmKeyframeAnnotation keyframe;
      keyframe.unknown00 = annotation.unknown00 * m_pBinding->m_pAnimation->unknown28;
      keyframe.unknown08.unknown00 = annotation.unknown08;
      keyframe.unknown08.unknown08 = 1;
      keyframe.unknown08.unknown10 = annotation.unknown10;
      unknown18[0].push_back(keyframe);
    }
  }
}

void ResClipData::cleanup() {
  unknown001(m_pBinding);
  for (u32 i = 0; i < 5; i++) {
    unknown18[i].clear();
  }
}

void ResClipData::restore(const ResResolver &resolver) { resolver.restoreBinding(unknown00->unknown00, unknown00->unknown08); }

void ResClipData::setFrameAnnotation(u32 type, f32 frame, const AsmAnnotetion &annotation) {
  if (m_pBinding != nullptr) {
    AsmKeyframeAnnotation keyframe;
    keyframe.unknown00 = m_pBinding->m_pAnimation->unknown28 * frame;
    keyframe.unknown08 = annotation;
    unknown18[type].push_back(keyframe);
    unknowne0 = true;
  }
}

bool lessAsmKeyframeAnnotation(const AsmKeyframeAnnotation &annotation, const AsmKeyframeAnnotation &other) { return annotation.unknown00 < other.unknown00; }

void ResClipData::sortAnnotation(u32 type) {
  std::sort(unknown18[type].begin(), unknown18[type].end(), lessAsmKeyframeAnnotation);
  unknowne0 = false;
}

bool ResClipData::getReference(f32 time, QsTransform *transform) const {
  if (m_pBinding == nullptr) {
    return false;
  }
  const Animation *pAnimation = m_pBinding->m_pAnimation;
  MM_ASSERT(pAnimation);
  f32 clamped = mm::clamp(time, unknown10, unknown10 + unknown14);
  return pAnimation->getDeltaExtractMotion(unknown10, clamped, false, transform);
}

bool ResClipData::getDeltaReference(f32 previousTime, f32 time, QsTransform *transform) const {
  if (m_pBinding == nullptr) {
    return false;
  }
  const Animation *pAnimation = m_pBinding->m_pAnimation;
  MM_ASSERT(pAnimation);
  f32 from = mm::clamp(previousTime, unknown10, unknown10 + unknown14);
  f32 to = mm::clamp(time, unknown10, unknown10 + unknown14);
  return pAnimation->getDeltaExtractMotion(from, to - from, false, transform);
}

} // namespace anm

template mm::mtl::FixedArray<mm::mtl::Vector<anm::AsmAnnotetion>, 5>::~FixedArray();
template mm::mtl::FixedArray<mm::mtl::Vector<anm::AsmKeyframeAnnotation>, 5>::~FixedArray();
template void mm::mtl::Vector<anm::AsmAnnotetion>::expand(size_t, size_t);
template void mm::mtl::Vector<anm::AsmKeyframeAnnotation>::expand(size_t, size_t);
template void mm::mtl::Vector<anm::AsmKeyframeAnnotation>::assign(const mm::mtl::Vector<anm::AsmKeyframeAnnotation> &);
