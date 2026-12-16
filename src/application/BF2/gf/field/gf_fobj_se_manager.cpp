#include "gf/field/gf_fobj_se_manager.h"

#include "framework/sound/sound_manager.h"
#include "gf/gf_allocator.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace gf {

GfFobjSeManager::GfFobjSeManager(const CreateInfo *info) : unknown08(nullptr) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfFobjSeManager::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  unknown08 = fw::SoundManager::get()->findPack("se_fld_allmap", nullptr);
  if (unknown08 == nullptr) {
    dispose();
    return;
  }
  unknown10.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown10.reserve(info.unknown04);
  unknown38.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
}

void GfFobjSeManager::dispose() {
  if (!unknown10.empty()) {
    if (fw::SoundManager::get() != nullptr) {
      for (SeInfo &info : unknown10) {
        fw::SoundManager::get()->stopSe(info.unknown04, 0.5f);
      }
    }
    unknown10.destroy();
  }
  m_createInfo = CreateInfo();
}

// 0x71002f58f8, 142 instructions: the map is walked with a range-for over a reference. The game keeps the loop body's destinations as a
// state (3 = continue, 1 = return, 0 = end of body, tested with `and #3`); the iterator for loop (136 instructions, plain compare and
// b.mi) and a reference in the body (142 instructions, state tested with `(x | 4) & 7`) do not give it.
void GfFobjSeManager::createSe(u16 id) {
  if (unknown10.size() == unknown10.capacity()) {
    return;
  }
  for (mm::mtl::MapPair<u16, f32> &entry : unknown38) {
    if (entry.first != id) {
      continue;
    }
    if (entry.second < m_createInfo.unknown00) {
      return;
    }
  }
  u32 handle = fw::SoundManager::get()->playSe(id, unknown08, 1.0f, static_cast<fw::SoundCategory>(0));
  if (id != 0 && handle != 0) {
    SeInfo info;
    info.unknown00 = id;
    info.unknown04 = handle;
    unknown10.push_back(info);
    unknown38[id] = 0.0f;
  }
}

void GfFobjSeManager::update(f32 deltaTime) {
  if (m_createInfo.unknown04 == 0) {
    return;
  }

  for (SeInfo *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (!fw::SoundManager::get()->isPlaying(it->unknown04)) {
      it = unknown10.erase(it);
      --it;
    }
  }
  for (mm::mtl::Map<u16, f32>::iterator it = unknown38.begin(); it != unknown38.end(); ++it) {
    it->second += deltaTime;
  }
}

} // namespace gf

template gf::GfFobjSeManager::SeInfo *mm::mtl::Vector<gf::GfFobjSeManager::SeInfo>::erase(gf::GfFobjSeManager::SeInfo *);
template void mm::mtl::Vector<gf::GfFobjSeManager::SeInfo>::expand(size_t, size_t);
