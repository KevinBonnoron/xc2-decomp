#include "framework/effect/effect_pack.h"

#include "mtl/alloc_handle.h"
#include <unordered_map>

#include "eflib/effect_system_manager.h"
#include "framework/effect/effect_data.h"
#include "ml/path_util.h"

namespace fw {

namespace {

// Inferred role: header of a block in an effect pack, blocks are chained by relative offsets; original name unknown.
// Aligned to 8: the constructor (0x71001779d0) reads the kind and the next offset with one 64-bit load.
struct alignas(8) unknown001 {
  u32 unknown00;
  u32 unknown04;
  u8 unknown08;
  u8 _09[0x0c - 0x09];
  u32 unknown0c;
  u8 _10[0x14 - 0x10];
  char unknown14[1];
};

static_assert(offsetof(unknown001, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown001, unknown14) == 0x14, "");

// Inferred helper: the next block of the chain, or nullptr; original name unknown.
unknown001 *unknown002(unknown001 *block) {
  if (block->unknown0c == 0) {
    return nullptr;
  }

  return reinterpret_cast<unknown001 *>(reinterpret_cast<u8 *>(block) + block->unknown0c);
}

} // namespace

EffectPack::EffectPack(mtl::ALLOC_HANDLE handle, void *data, u32 size, const char *name, bool isCopy)
    : unknown10(data), unknown18(EffectManager::DataMap::allocator_type(handle)), unknown50(size), unknown54(isCopy), unknown58(name) {
  if (unknown10 != nullptr) {
    u32 count = getEfbNum(data);
    if (count != 0) {
      unknown18.reserve(count);
      unknown001 *block = static_cast<unknown001 *>(unknown10);
      if (block->unknown08 == 'a') {
        for (block = unknown002(block); block != nullptr; block = unknown002(block)) {
          EffectData *effect = EffectData::createFromMemory(block, 1, block->unknown14, true);
          if (effect != nullptr) {
            unknown18[block->unknown14] = effect;
          }
        }
      }
      effect::SystemManager::getPtr()->es_pack_regist(data, size);
    }
  }
  EffectManager::get()->addPack(this);
  addRef();
}

u32 EffectPack::getEfbNum(void *data) {
  unknown001 *block = static_cast<unknown001 *>(data);
  if (block->unknown08 == 'a') {
    u32 count = 0;
    while ((block = unknown002(block)) != nullptr) {
      count++;
    }
    return count;
  }

  return 0;
}
EffectPack *EffectPack::createFromMemory(void *data, u32 size, const char *name, bool isCopy) {
  mm::mtl::FixStr<128> path;
  ml::PathUtil::getFsaPath(path, name);
  EffectPack *pack = EffectManager::get()->findPack(path.c_str());
  if (pack != nullptr) {
    pack->addRef();
    return pack;
  }
  if (data != nullptr && static_cast<unknown001 *>(data)->unknown04 >> 20 == 0) {
    EffectManager *manager = EffectManager::get();
    if (manager != nullptr) {
      pack = new (manager->unknown2c) EffectPack(manager->unknown2c, data, size, path.c_str(), isCopy);
      if (pack != nullptr) {
        return pack;
      }
    }
  }
  return nullptr;
}

EffectPack::~EffectPack() {
  for (EffectManager::DataMap::iterator it = unknown18.begin(); it != unknown18.end(); ++it) {
    it->second->release();
  }

  unknown18.clear();
  if (unknown10 != nullptr) {
    effect::SystemManager::getPtr()->es_pack_free(reinterpret_cast<u64>(unknown10));
    unknown10 = nullptr;
  }

  EffectManager::get()->removePack(this);
}

void *EffectPack::searchEfb(const char *name) const {
  if (unknown10 != nullptr) {
    mm::mtl::FixStr<128> path;
    ml::PathUtil::getFsaPath(path, name);
    EffectManager::DataMap::const_iterator it = unknown18.find(std::string(path.c_str()));
    if (it != unknown18.end()) {
      if (it->second == nullptr) {
        return nullptr;
      }

      return it->second->getHandle();
    }
  }

  return nullptr;
}

EffectData *EffectPack::searchData(const char *name) const {
  if (unknown10 == nullptr) {
    return nullptr;
  }

  mm::mtl::FixStr<128> path;
  ml::PathUtil::getFsaPath(path, name);
  EffectManager::DataMap::const_iterator it = unknown18.find(std::string(path.c_str()));
  if (it != unknown18.end()) {
    return it->second;
  }

  return nullptr;
}

} // namespace fw
