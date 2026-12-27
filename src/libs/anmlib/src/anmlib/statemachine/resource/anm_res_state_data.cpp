#include "anm/anm_res_state_data.h"

#include "anm/anm_array.h"
#include "anm/anm_asm_add_blend.h"
#include "anm/anm_asm_lerp_add_blend.h"
#include "anm/anm_asm_lerp_blend.h"
#include "anm/anm_asm_speed_lerp_blend.h"

namespace anm {

ResStateData::ResStateData() : unknown00(nullptr) {
  for (u32 i = 0; i < 4; i++) {
    unknown30[i] = 0;
  }
}

void ResStateData::setup(const ResState &state, const ResResolver &resolver, mm::mtl::IAllocator &allocator) {
  unknown00 = &state;
  unknown08.setAllocator(&allocator);
  for (u32 i = 0; i < 5; i++) {
    unknown50[i].setAllocator(&allocator);
    unknown118[i].setAllocator(&allocator);
  }
  switch (unknown00->type) {
  case unknown103_0: {
    const unknown105 *pSimpleState = static_cast<const unknown105 *>(unknown00);
    const ResClipInfo &clipInfo = pSimpleState->unknown68;
    unknown08.resize(1);
    unknown08[0].setup(clipInfo, resolver, allocator);
    break;
  }
  case unknown103_1: {
    const unknown105 *pFrozenState = static_cast<const unknown105 *>(unknown00);
    const ResClipInfo &clipInfo = pFrozenState->unknown68;
    unknown08.resize(1);
    unknown08[0].setup(clipInfo, resolver, allocator);
    break;
  }
  case unknown103_2: {
    const unknown106 *pComplexState = static_cast<const unknown106 *>(unknown00);
#line 73
    MM_ASSERT(pComplexState->m_pTree);
    switch (pComplexState->m_pTree->unknown00) {
    case 0: {
      const ResLerpTree *tree = reinterpret_cast<const ResLerpTree *>(pComplexState->m_pTree);
      u32 num = tree->unknown08.size();
      unknown08.resize(num);
      for (u32 i = 0; i < num; i++) {
        unknown08[i].setup(tree->unknown08[i].unknown08, resolver, allocator);
      }
      break;
    }
    case 2: {
      const ResSpeedLerpTree *tree = reinterpret_cast<const ResSpeedLerpTree *>(pComplexState->m_pTree);
      u32 num = tree->unknown08.size();
      unknown08.resize(num);
      for (u32 i = 0; i < num; i++) {
        unknown08[i].setup(tree->unknown08[i].unknown08, resolver, allocator);
      }
      break;
    }
    case 3: {
      const ResAddTree *tree = reinterpret_cast<const ResAddTree *>(pComplexState->m_pTree);
      u32 baseNum = tree->unknown08.size();
      u32 addNum = tree->unknown18.size();
      unknown08.resize(baseNum + addNum);
      for (u32 i = 0; i < baseNum; i++) {
        unknown08[i].setup(tree->unknown08[i], resolver, allocator);
      }
      for (u32 i = 0; i < addNum; i++) {
        unknown08[baseNum + i].setup(tree->unknown18[i].unknown08, resolver, allocator);
      }
      break;
    }
    case 4: {
      const ResLerpAddTree *tree = reinterpret_cast<const ResLerpAddTree *>(pComplexState->m_pTree);
      u32 baseNum = tree->unknown08.size();
      u32 addNum = tree->unknown18.size();
      unknown08.resize(baseNum + addNum);
      for (u32 i = 0; i < baseNum; i++) {
        unknown08[i].setup(tree->unknown08[i], resolver, allocator);
      }
      for (u32 i = 0; i < addNum; i++) {
        unknown08[baseNum + i].setup(tree->unknown18[i].unknown08, resolver, allocator);
      }
      break;
    }
    default:
#line 152
      MM_ASSERT(0);
      break;
    }
    break;
  }
  }
  for (const AsmAnnotetion &annotation : unknown00->unknown38) {
    unknown50[0].push_back(annotation);
  }
  for (const AsmAnnotetion &annotation : unknown00->unknown48) {
    unknown118[0].push_back(annotation);
  }
  for (const unknown104 *it = unknown00->unknown58.m_pElements, *last = it + unknown00->unknown58.size(); it != last; ++it) {
    setFrameAnnotation(0, 0, it->unknown00, it->unknown08);
  }
  sortAnnotation(0);
}

void ResStateData::cleanup() {
  unknown00 = nullptr;
  for (u32 i = 0; i < unknown08.size(); i++) {
    unknown08[i].cleanup();
  }
  for (u32 i = 0; i < 5; i++) {
    unknown50[i].clear();
    unknown118[i].clear();
  }
}

void ResStateData::restore(const ResResolver &resolver) {
  for (u32 i = 0; i < unknown08.size(); i++) {
    unknown08[i].restore(resolver);
  }
}

void ResStateData::sortAnnotation(u32 type) {
  for (u32 i = 0; i < unknown08.size(); i++) {
    if (unknown08[i].unknowne0) {
      unknown08[i].sortAnnotation(type);
    }
  }
}

void ResStateData::clearFrameAnnotation(u32 type) {
  for (u32 i = 0; i < unknown08.size(); i++) {
    unknown08[i].unknown18[type].clear();
  }
}

void ResStateData::setFrameAnnotation(u32 type, u32 clip, f32 frame, const AsmAnnotetion &annotation) { unknown08[clip].setFrameAnnotation(type, frame, annotation); }

} // namespace anm

template void mm::mtl::Vector<anm::ResClipData>::resize(size_t);
