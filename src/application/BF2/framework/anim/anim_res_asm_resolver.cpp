#include <string.h>

#include "framework/anim/anim_res_asm_resolver.h"

#include "anm/anm_animation_importer.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_factory.h"
#include "anm/anm_mirror_mapper.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_simple_mapper.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_util.h"
#include "arc/arc_data.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep

namespace fw {

AnimResAsmResolver::AnimResAsmResolver(mm::mtl::IAllocator &allocator) : unknown08(&allocator), m_skekelton(nullptr), m_mirrorMapper(nullptr), m_simpleMapper(nullptr), unknown48(&allocator) {}

AnimResAsmResolver::~AnimResAsmResolver() {
  anm::unknown001(m_mirrorMapper);
  anm::unknown001(m_simpleMapper);
}

const anm::Binding *AnimResAsmResolver::importBinding(const char *name, u32 id) const {
  if (name != nullptr && unknown08[id].unknown00 != nullptr) {
    void *data = unknown08[id].getFileAdr(name);
    if (data != nullptr) {
      return anm::AnimationImporter::import(data);
    }
  }
  return nullptr;
}

bool AnimResAsmResolver::restoreBinding(const char *name, u32 id) const {
  if (name != nullptr && unknown08[id].unknown00 != nullptr) {
    void *data = unknown08[id].getFileAdr(name);
    if (data != nullptr) {
      return anm::AnimationImporter::restore(data);
    }
  }
  return false;
}

void AnimResAsmResolver::resolvePackFiles(const anm::ResStateArray &stateArray, u32 packNum, arc::CArcData *packs) {
  unknown08.resize(stateArray.unknown08.size());
  for (u32 i = 0; i < packNum; i++) {
    if (packs[i].unknown00 != nullptr) {
      const char *name = packs[i].getStr();
      for (u32 j = 0; j < stateArray.unknown08.size(); j++) {
        if (stateArray.unknown08[j] != nullptr && strcmp(stateArray.unknown08[j], name) == 0) {
          unknown08[j] = packs[i];
          break;
        }
      }
    }
  }
}

void AnimResAsmResolver::bindSkeleton(const anm::Skeleton *skeleton, const anm::Skeleton *retargetSkeleton) {
  m_skekelton = skeleton;

  mm::mtl::Vector<anm::Util::IgnoreName> ignoreNames(unknown48);
  ignoreNames.reserve(2);
  {
    anm::Util::IgnoreName ignoreName;
    ignoreName.unknown00 = "DJ_";
    ignoreName.unknown0c = 0;
    ignoreNames.push_back(ignoreName);
  }
  {
    anm::Util::IgnoreName ignoreName;
    ignoreName.unknown00 = "EX_";
    ignoreName.unknown0c = 0;
    ignoreNames.push_back(ignoreName);
  }

  mm::mtl::Vector<s8> ignore(unknown48);
  ignore.reserve(m_skekelton->getBoneCount());
  anm::Util::computeIgnoreMirrorFromName(ignoreNames, m_skekelton, &ignore);
  s16 rideBone = m_skekelton->getBoneID("EX_ride");
  if (rideBone != -1) {
    ignore[rideBone] = 0;
  }

  mm::mtl::Vector<anm::Util::PairName> pairNames(unknown48);
  pairNames.reserve(1);
  {
    anm::Util::PairName pairName;
    pairName.unknown00 = "_L";
    pairName.unknown0c = "_R";
    pairNames.push_back(pairName);
  }

  mm::mtl::Vector<s16> bonePairs(unknown48);
  bonePairs.reserve(m_skekelton->getBoneCount());
  anm::Util::computeBonePairFromName(pairNames, m_skekelton, ignore, &bonePairs);
  m_mirrorMapper = anm::Factory::createMirrorMapper(m_skekelton, bonePairs.m_buffer, anm::MIRROR_AXIS_UNKNOWN_0, unknown48);
  if (retargetSkeleton != nullptr) {
    m_simpleMapper = anm::Factory::createSimpleMapper(retargetSkeleton, m_skekelton, unknown48);
  }
}

const anm::Skeleton *AnimResAsmResolver::getSkekelton() const { return m_skekelton; }

anm::MirrorMapper *AnimResAsmResolver::getMirrorMapper() const { return m_mirrorMapper; }

anm::SimpleMapper *AnimResAsmResolver::getSimpleMapper() const { return m_simpleMapper; }

} // namespace fw

// The game instantiates these where AnimResAsmResolver::resolvePackFiles uses them, calling CArcData::CArcData(void *) out of line:
// they cannot sit in arc_data.cpp, which defines that constructor and would inline it.
template void mm::mtl::Vector<arc::CArcData>::extend(size_t, size_t);
template void mm::mtl::Vector<arc::CArcData>::resize(size_t);
