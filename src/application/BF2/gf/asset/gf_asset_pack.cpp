#include "gf/asset/gf_asset_pack.h"

#include <string.h>

#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_pack_info.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/asset/gf_asset_util.h"
#include "gf/asset/gf_file_size_pool.h"
#include "gf/asset/gf_slot.h"
#include "gf/asset/gf_slot_mapping.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/sound/gf_sound.h"
#include "gf/util/gf_util.h"
#include "ml/dev_file_th.h"
#include "ml/fixed_size_alloc.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mm_mtl/hash.h"
#include "mm_mtl/reference_object.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gf {

class GfExtendResource : public mm::mtl::ReferenceObject {};

AssetPackInfo::AssetPackInfo() : m_GF_ASSET_HANDLE(unknown018), m_GF_OBJ_HANDLE(unknown020), unknown300(10) {
  for (u32 i = 0; i < 4; i++) {
    m_extendResource[i] = nullptr;
  }
  unknown304 = false;
  unknown305 = false;
  unknown306 = false;
  m_loadComplete = false;
  unknown308 = ASSET_TYPE_UNKNOWN_0;
  unknown334 = 0;
}

AssetPackInfo::~AssetPackInfo() {
  GfAssetPack **end = unknown10.end();
  for (GfAssetPack **it = unknown10.begin(); it != end; ++it) {
    GfAssetPack *pack = *it;
    pack->unknown254--;
    *it = nullptr;
    GfAssetManager::callEventAssetPack(pack);
    mm::mtl::safeRelease(pack);
  }
}

void AssetPackInfo::setLoadComplete() { m_loadComplete = false; }

void AssetPackInfo::setupLoadStart() { unknown334 = 0; }

void AssetPackInfo::replaceAssetPack(GfAssetType from, GfAssetType to, GfAssetPack *pack) { unknown308 = to; }

void AssetPackInfo::setExtendResource(u32 index, GfExtendResource *resource) { m_extendResource[index] = resource; }

void AssetPackInfo::releaseExtResource() {
  for (u32 i = 0; i < 4; i++) {
    mm::mtl::safeRelease(m_extendResource[i]);
  }
}

void AssetPackInfo::setNoCache(bool noCache) {
  for (GfAssetPack **it = unknown10.begin(); it != unknown10.end(); ++it) {
    (*it)->unknown239 = noCache;
  }
}

void AssetPackInfo::setUsingGame(bool usingGame) {
  if (usingGame) {
    for (GfAssetPack **it = unknown10.begin(); it != unknown10.end(); ++it) {
      GfAssetPack *pack = *it;
      if (pack != nullptr) {
        pack->createSoundPack();
        pack->addRef();
      }
    }
  } else {
    for (GfAssetPack **it = unknown10.begin(); it != unknown10.end(); ++it) {
      GfAssetPack *pack = *it;
      if (pack != nullptr) {
        pack->destroySoundPack();
        pack->release();
      }
    }
  }
  unknown305 = usingGame;
}

void AssetPackInfo::releaseEmptySlot() {
  for (GfAssetPack **it = unknown10.begin(); it != unknown10.end(); ++it) {
    (*it)->releaseEmptySlot();
  }
}

bool AssetPackInfo::isCached() const {
  if (m_loadComplete) {
    for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
      if (!(*it)->isEnableReload()) {
        return false;
      }
    }
  } else {
    for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
      if (!(*it)->isCached()) {
        return false;
      }
    }
  }
  return true;
}

void AssetPackInfo::applyPreFileSize() {
  for (GfAssetPack *pack : unknown10) {
    pack->applyPreFileSize();
  }
}

bool AssetPackInfo::isPreSizeSizeValid() const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (!(*it)->isPreSizeSizeValid()) {
      return false;
    }
  }
  return true;
}

void AssetPackInfo::lockEnterRersource() {
  for (GfAssetPack *pack : unknown10) {
    pack->lockEnterRersource();
  }
}

bool AssetPackInfo::isUseSameAsset(const AssetPackInfo *other) const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (*it != nullptr) {
      for (GfAssetPack *const *otherIt = other->unknown10.begin(); otherIt != other->unknown10.end(); ++otherIt) {
        if (*otherIt != nullptr && *it == *otherIt) {
          return true;
        }
      }
    }
  }
  return false;
}

bool AssetPackInfo::getReloadObjectByUsingAssetPack(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &objects, const AssetPackInfo *other) const {
  GF_OBJ_HANDLE *obj = GfAssetManager::getObj(m_GF_ASSET_HANDLE);
  if (isUseSameAsset(other)) {
    if (objects.end() == mm::mtl::find(objects.begin(), objects.end(), obj)) {
      objects.push_back(obj);
    }
  }
  return !objects.empty();
}

void AssetPackInfo::updateReloadCount() {
  for (GfAssetPack **it = unknown10.begin(); it != unknown10.end(); ++it) {
    (*it)->updateReloadCount();
  }
}

bool AssetPackInfo::isFullResource() const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if ((*it)->unknown23a) {
      return true;
    }
  }
  return false;
}

bool AssetPackInfo::isExistAssetPack(const GfAssetPack *pack) const {
  if (pack == nullptr) {
    return false;
  }
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (*it == pack) {
      return true;
    }
  }
  return false;
}

bool AssetPackInfo::isExistAssetPack(AssetPackValue value) const {
  for (GfAssetPack *pack : unknown10) {
    if (pack->unknown10 == value) {
      return true;
    }
  }
  return false;
}

GfAssetPack *AssetPackInfo::getAssetPack(const char *name) const {
  for (GfAssetPack *pack : unknown10) {
    if (strcmp(pack->m_assetType.unknown08.c_str(), name) == 0) {
      return pack;
    }
  }
  return nullptr;
}

GfAssetPack *AssetPackInfo::getAssetPackByAssetType(GfAssetType type) const {
  for (GfAssetPack *pack : unknown10) {
    if (pack->m_assetType.m_assetType == type) {
      return pack;
    }
  }
  return nullptr;
}

bool AssetPackInfo::isSameResource(const AssetPackInfo *other) const {
  if (unknown10.size() != other->unknown10.size()) {
    return false;
  }
  for (size_t i = 0; i < unknown10.size(); i++) {
    if (unknown10[i]->unknown10 != other->unknown10[i]->unknown10) {
      return false;
    }
  }
  return true;
}

void AssetPackInfo::execReload() {
  GfAssetUtil::setRetargetLoad(m_GF_ASSET_HANDLE, false);
  for (GfAssetPack *pack : unknown10) {
    pack->m_assetType.destroyFileSizeCache();
    pack->releaseResource();
    pack->releaseSlotHandle();
    GfAssetManager::getSlotMapping()->requestSlotLoad(m_GF_ASSET_HANDLE, pack);
  }
}

void AssetPackInfo::setDestroy() {
  if (unknown304) {
    return;
  }
  unknown304 = true;
  GfAssetUtil::addDestroyObject(m_GF_ASSET_HANDLE, true);
}

GfAssetPack *AssetPackInfo::getAssetPack(GF_SLOT_HANDLE *handle) const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if ((*it)->m_GF_SLOT_HANDLE == handle) {
      return *it;
    }
  }
  return nullptr;
}

void AssetPackInfo::setAssetPack(GfAssetType type, GfAssetPack *pack) {
  if (mm::mtl::find(unknown10.begin(), unknown10.end(), pack) != unknown10.end()) {
    return;
  }
  pack->addRef();
  unknown10.push_back(pack);
  pack->unknown254++;
  if (unknown308 == ASSET_TYPE_UNKNOWN_0) {
    unknown308 = type;
  }
}

void AssetPackInfo::setModelName(const char *name) { unknown30c = util::getFilePtrFromPath(name); }

void AssetPackInfo::setMotionName(const char *name) { unknown320 = util::getFilePtrFromPath(name); }

bool AssetPackInfo::getSlotHandle(mm::mtl::FixedVector<GF_SLOT_HANDLE *, 88> &slots) const {
  GfAssetPack *const *end = unknown10.end();
  for (GfAssetPack *const *it = unknown10.begin(); it != end; ++it) {
    GF_SLOT_HANDLE *slot = (*it)->m_GF_SLOT_HANDLE;
    if (slot != unknown006) {
      slots.push_back(slot);
    }
  }
  return !slots.empty();
}

GF_SLOT_HANDLE *AssetPackInfo::getSlotHandle(GfFileIdx index) const {
  GfAssetPack *pack = getAssetPack(index);
  if (pack != nullptr) {
    return pack->m_GF_SLOT_HANDLE;
  }
  return unknown006;
}

GfAssetPack *AssetPackInfo::getAssetPack(GfFileIdx index) const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if ((*it)->m_assetType.isExistFile(index)) {
      return *it;
    }
  }
  return nullptr;
}

GfAssetResource *AssetPackInfo::getResource(GfFileIdx index) {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    GfAssetResource *resource = (*it)->getResource(index);
    if (resource != nullptr) {
      return resource;
    }
  }
  return nullptr;
}

bool AssetPackInfo::isExist(GfFileIdx index) const {
  for (GfAssetPack *const *it = unknown10.begin(); it != unknown10.end(); ++it) {
    GfAssetResource *resource = (*it)->getResource(index);
    if (resource != nullptr) {
      return resource->isValidData();
    }
  }
  return false;
}

bool AssetPackInfo::isLoaded(mm::mtl::FixStr<128> *name) {
  GfAssetPack *const *end = unknown10.end();
  for (GfAssetPack *const *it = unknown10.begin(); it != end; ++it) {
    if (!(*it)->isLoaded(name)) {
      unknown334++;
      return unknown334 == 5400;
    }
  }
  return true;
}

void AssetPackInfo::setupStreamObject() {
  for (GfAssetPack *pack : unknown10) {
    pack->setupStreamObject();
  }
}

bool AssetPackInfo::isStopLoad() const {
  for (GfAssetPack *pack : unknown10) {
    if (!pack->isStopLoad()) {
      return false;
    }
  }
  return true;
}

fw::SoundPack *AssetPackInfo::getSePackByFileIdx(GfFileIdx index) {
  for (GfAssetPack *pack : unknown10) {
    fw::SoundPack *sePack = pack->getSePackByFileIdx(index);
    if (sePack != nullptr) {
      return sePack;
    }
  }
  return nullptr;
}

const char *AssetPackInfo::getLoadingFileForDebug() {
  for (GfAssetPack *pack : unknown10) {
    const char *name = pack->getLoadingFileForDebug();
    if (name[0] != '\0') {
      return name;
    }
  }
  return "";
}

GfAssetResource *GfAssetPack::getResource(GfFileIdx index) const {
  for (const unknown001 *it = unknown18.begin(); it != unknown18.end(); ++it) {
    if (it->unknown08 == index) {
      return it->m_assetResource;
    }
  }
  GfFileIdx common = m_assetType.getCommonResource(index);
  GfAssetResource *resource = nullptr;
  if (common != FILE_IDX_UNKNOWN_FFFFFFFF) {
    for (const unknown001 *it = unknown18.begin(); it != unknown18.end(); ++it) {
      if (it->unknown08 == common) {
        resource = it->m_assetResource;
        break;
      }
    }
  }
  return resource;
}

bool GfAssetPack::isLoaded(mm::mtl::FixStr<128> *) const {
  if (m_assetType.unknown50.empty()) {
    return false;
  }
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfFileIdx index = file->unknown00;
    GfAssetResource *resource = getResource(index);
    if (resource == nullptr) {
      if (m_assetType.isNoFile(index)) {
        continue;
      }
      return false;
    }
    if (!resource->isFinishLoad()) {
      return false;
    }
    if (resource->getAssetSize() == 0) {
      continue;
    }
  }
  return true;
}

void GfAssetPack::setupStreamObject() {
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    if (file->unknown98) {
      GfAssetResource *resource = getResource(file->unknown00);
      if (resource != nullptr) {
        resource->setupStreamObject();
      }
    }
  }
}

bool GfAssetPack::isStopLoad() const {
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr) {
      if (!resource->isFinishLoad()) {
        return false;
      }
      if (resource->getAssetSize() == 0) {
        continue;
      }
    }
  }
  return true;
}

void GfAssetPack::releaseEmptySlot() {
  if (!isLoaded(nullptr)) {
    return;
  }
  if (m_GF_SLOT_HANDLE == unknown006) {
    return;
  }
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && resource->getAssetSize() != 0) {
      return;
    }
  }
  releaseSlotHandle();
}

void GfAssetPack::createSoundPack() {
  if (unknown2b0 == FILE_IDX_UNKNOWN_FFFFFFFF) {
    return;
  }
  if (unknown2a8 == nullptr) {
    for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
      GfAssetResource *resource = getResource(file->unknown00);
      if (resource != nullptr) {
        if (GfSound::get() == nullptr) {
          return;
        }
        unknown2a8 = GfSound::get()->createObjSePack(resource);
        unknown2b4++;
        return;
      }
    }
  } else {
    unknown2b4++;
  }
}

fw::SoundPack *GfAssetPack::getSePackByFileIdx(GfFileIdx index) {
  GfAssetResource *resource = getResource(index);
  if (resource != nullptr && resource->isValidData()) {
    return unknown2a8;
  }
  return nullptr;
}

const char *GfAssetPack::getLoadingFileForDebug() {
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && !resource->isFinishLoad()) {
      return resource->getAssetName();
    }
  }
  return "";
}

GfAssetPack::~GfAssetPack() {
  destroySoundPack();
  releaseResource();
  releaseSlotHandle();
}

bool GfAssetPack::isExistReferenceMemory() const {
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && resource->unknown0c == GfAssetResource::unknown001_3) {
      return true;
    }
  }
  return false;
}

u64 GfAssetPack::getTimeStamp(const char *name) {
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && strcmp(resource->getAssetName(), name) == 0) {
      return resource->getAssetTimeStamp();
    }
  }
  return 0;
}

bool GfAssetPack::isNeedLoad() const {
  if (m_GF_SLOT_HANDLE == unknown006) {
    return true;
  }
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfFileIdx index = file->unknown00;
    if (m_assetType.isNoFile(index)) {
      continue;
    }
    if (getResource(index) == nullptr) {
      return true;
    }
  }
  return false;
}

bool GfAssetPack::changeBackupAssetType() {
  if (unknown288.empty()) {
    return false;
  }
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    if (getResource(file->unknown00) != nullptr) {
      return false;
    }
  }
  m_assetType.replaceAssetType(unknown288.front());
  unknown288.pop_front();
  unknown239 = true;
  return true;
}

bool GfAssetPack::releaseRefResource(void *data) {
  if (data == nullptr) {
    return false;
  }
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && resource->getAssetData() == data) {
      setForceDestroy();
      return true;
    }
  }
  return false;
}

GfAssetType GfAssetPack::getAssetType() const { return m_assetType.m_assetType; }

const char *GfAssetPack::getAssetName() const { return m_assetType.unknown08.c_str(); }

void GfAssetPack::lockEnterRersource() {
  unknown2b8 = true;
  m_assetType.unknown108 = true;
}

bool GfAssetPack::setForceDestroy() {
  if (unknown238) {
    return false;
  }
  unknown238 = true;
  return true;
}

void GfAssetPack::setTimeout() { m_timeout = true; }

void GfAssetPack::setResource(GfFileIdx index, GfAssetResource *resource) {
  unknown001 entry;
  entry.m_assetResource = resource;
  entry.unknown08 = index;
  unknown18.push_back(entry);
  resource->addRef();
}

void GfAssetPack::releaseResource() {
  destroySoundPack();
  for (unknown001 &entry : unknown18) {
    mm::mtl::safeRelease(entry.m_assetResource);
  }
  unknown18.clear();
}

void GfAssetPack::updateCacheCount() {
  if (unknown254 == 0) {
    if (unknown27c < 99) {
      unknown27c++;
    }
  } else if (unknown27c != 0) {
    unknown27c = 0;
  }
}

void GfAssetPack::updateReloadCount() {
  u32 userCount = unknown254;
  if (getRefCount() - userCount == 1) {
    if (unknown280 < 99) {
      unknown280++;
    }
  } else if (unknown280 != 0) {
    unknown280 = 0;
  }
}

bool GfAssetPack::isEnableReload() const { return unknown280 > 9; }

void GfAssetPack::releaseSlotHandle() {
  if (m_GF_SLOT_HANDLE != reinterpret_cast<GF_SLOT_HANDLE *>(-1)) {
    GfAssetManager::releaseSlotHandle(m_GF_SLOT_HANDLE);
    m_GF_SLOT_HANDLE = reinterpret_cast<GF_SLOT_HANDLE *>(-1);
  }
}

bool GfAssetPack::isPreSizeSizeValid() const { return m_assetType.isPreSizeSizeValid(); }

bool GfAssetPack::isExistSameAsset(const GfAssetPack &other) const { return m_assetType.isExistSameAsset(other.m_assetType); }

void GfAssetPack::destroySoundPack() {
  if (unknown2b0 != FILE_IDX_UNKNOWN_FFFFFFFF && unknown2b4 > 0) {
    unknown2b4--;
    if (unknown2b4 <= 0 && GfSound::get() != nullptr) {
      GfSound::get()->destroyObjSePack(unknown2a8);
    }
  }
}

bool GfAssetPack::isCached() const {
  if (GfAssetManager::getSlotMapping()->isRequest(this)) {
    return false;
  }
  if (unknown254 != 0) {
    return false;
  }
  return unknown27c > 3;
}

void GfAssetPack::applyPreFileSize() { m_assetType.applyPreFileSize(); }

void GfAssetPack::calcAllFileSize() { unknown240 = m_assetType.calcAllFileSize(); }

s64 GfAssetPack::getAllFileSize() {
  if (unknown240 < 0) {
    calcAllFileSize();
  }
  return unknown240;
}

size_t GfAssetPack::getNeedLoadFileSize(size_t blockSize, bool) {
  size_t total = 0;
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfAssetResource *resource = getResource(file->unknown00);
    if (resource != nullptr && resource->unknown0c == GfAssetResource::unknown001_3) {
      continue;
    }
    s64 size = m_assetType.calcFileSize(file->unknown00);
    if (size > 0) {
      size_t rest = size % blockSize;
      if (rest != 0) {
        size = size + blockSize - rest;
      }
    }
    total += size;
  }
  return total;
}

void GfAssetPack::loadStart(mm::mtl::IAllocator *allocator) {
  m_assetType.unknown100 = allocator;
  for (GfAssetFiles::AssetFile *file : m_assetType.unknown50) {
    GfFileIdx index = file->unknown00;
    const mm::mtl::FixStr<128> &name = m_assetType.getFileName(index);
    if (getResource(index) == nullptr) {
      setResource(index, GfAssetResource::create(m_assetType.unknown08.c_str(), name.c_str(), allocator, 10));
    }
  }
}

void GfAssetPack::replaceAssetType(const GfAssetFilesInfo &filesInfo) {
  AssetPackInfo *info = GfAssetManager::getAssetPackInfo(filesInfo.m_GF_ASSET_HANDLE);
  info->unknown308 = filesInfo.unknown08;
  m_assetType.setInitializeParam(filesInfo);
}

void GfAssetFiles::replaceAssetType(GfAssetType type) {
  if (type != ASSET_TYPE_UNKNOWN_0) {
    m_assetType = type;
  }
}

void GfAssetFiles::setInitializeParam(const GfAssetFilesInfo &info) {
  m_assetType = info.unknown08;
  if (info.unknown30 != nullptr) {
    unknown08 = info.unknown30;
    unknown04 = mm::mtl::hashStrCrc(info.unknown30);
  } else {
    // Assigned, not cleared: FixStr::clear stores the terminator before the length, the game stores the length first (1.0.0: 0x71001ba730).
    unknown08 = "";
    unknown04 = 0;
  }
  for (AssetFile *&file : unknown50) {
    if (file != nullptr) {
      delete file;
      file = nullptr;
    }
  }
  unknownd8.clear();
  unknown50.clear();
}

GfAssetFiles::~GfAssetFiles() {
  for (AssetFile **it = unknown50.begin(); it != unknown50.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
      *it = nullptr;
    }
  }
}

GfAssetFiles::AssetFile::AssetFile(GfFileIdx index, const char *name) : unknown00(index), unknown10(name) {
  unknown94 = -2;
  unknown98 = false;
  int size = ml::DevFileTh::getFileSize(name, nullptr);
  unknown94 = size < 0 ? -1 : size;
  if (unknown10.unknown006([](const char *p) { return strncmp(p, ".wimdo", 6) == 0; }) != -1) {
    unknown98 = true;
  }
}

bool GfAssetFiles::addResource(GfFileIdx index, const char *name) {
  for (AssetFile *file : unknown50) {
    if (file->unknown00 == index && strcmp(file->unknown10.c_str(), name) == 0) {
      return true;
    }
  }
  for (AssetFile *file : unknown50) {
    if (file->unknown00 == index) {
      continue;
    }
    u32 common = index | file->unknown00 << 16;
    if (mm::mtl::find(unknownd8.begin(), unknownd8.end(), common) != unknownd8.end()) {
      return true;
    }
    if (strcmp(file->unknown10.c_str(), name) == 0) {
      unknownd8.push_back(common);
      return true;
    }
  }
  // __LINE__ must be 607 as in the original file: it is the line argument of operator new.
#line 607
  AssetFile *file = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) AssetFile(index, name);
  unknown50.push_back(file);
  return !unknown108;
}

void GfAssetFiles::addResourceWithLockAsset(GfFileIdx index, const char *name) {
  unknown108 = false;
  addResource(index, name);
  unknown108 = true;
}

void GfAssetFiles::destroyFileSizeCache() {
  GfFileSizePool *pool = GfFileSizePool::get();
  if (pool == nullptr) {
    return;
  }
  AssetFile **end = unknown50.end();
  for (AssetFile **it = unknown50.begin(); it != end; ++it) {
    AssetFile *file = *it;
    if (file->unknown94 != -2) {
      pool->recalcFileSizeCache(file->unknown08, file->unknown10.c_str());
      file->unknown94 = -2;
      file->unknown08 = pool->requestFileSize(file->unknown10.c_str());
    }
  }
}

void GfAssetFiles::applyPreFileSize() {
  GfFileSizePool *pool = GfFileSizePool::get();
  if (pool == nullptr) {
    return;
  }
  AssetFile **end = unknown50.end();
  for (AssetFile **it = unknown50.begin(); it != end; ++it) {
    if ((*it)->unknown94 == -2) {
      pool->getFileSize((*it)->unknown94, (*it)->unknown08);
    }
  }
}

bool GfAssetFiles::isPreSizeSizeValid() const {
  for (AssetFile *const *it = unknown50.begin(); it != unknown50.end(); ++it) {
    if ((*it)->unknown94 == -2) {
      return false;
    }
  }
  return !unknown50.empty();
}

GfFileIdx GfAssetFiles::getCommonResource(GfFileIdx index) const {
  for (const u32 *it = unknownd8.begin(); it != unknownd8.end(); ++it) {
    if ((*it & 0xffff) == index) {
      return static_cast<GfFileIdx>(*it >> 16);
    }
  }
  return FILE_IDX_UNKNOWN_FFFFFFFF;
}

bool GfAssetFiles::isExistFile(GfFileIdx index) const {
  GfFileIdx common = getCommonResource(index);
  if (common != FILE_IDX_UNKNOWN_FFFFFFFF) {
    index = common;
  }
  for (AssetFile *file : unknown50) {
    if (file->unknown00 == index) {
      return true;
    }
  }
  return false;
}

const mm::mtl::FixStr<128> &GfAssetFiles::getFileName(GfFileIdx index) const {
  static mm::mtl::FixStr<128> unknown002; // Inferred role: empty name returned for a missing file; original name unknown.
  GfFileIdx common = getCommonResource(index);
  if (common != FILE_IDX_UNKNOWN_FFFFFFFF) {
    index = common;
  }
  for (AssetFile *file : unknown50) {
    if (file->unknown00 == index) {
      return file->unknown10;
    }
  }
  return unknown002;
}

bool GfAssetFiles::isNoFile(GfFileIdx index) const {
  GfFileIdx common = getCommonResource(index);
  if (common != FILE_IDX_UNKNOWN_FFFFFFFF) {
    index = common;
  }
  for (AssetFile *file : unknown50) {
    if (file->unknown00 == index) {
      return file->unknown94 == -1;
    }
  }
  return false;
}

s64 GfAssetFiles::calcAllFileSize() const {
  s64 total = 0;
  for (AssetFile *const *it = unknown50.begin(); it != unknown50.end(); ++it) {
    s64 size = (*it)->unknown94;
    if (size > 0) {
      if ((size & 0x1fff) != 0) {
        size = size + 0x2000 - (size & 0x1fff);
      }
      total += size;
    }
  }
  return total;
}

s64 GfAssetFiles::calcFileSize(GfFileIdx index) const {
  for (AssetFile *const *it = unknown50.begin(); it != unknown50.end(); ++it) {
    if ((*it)->unknown00 == index && (*it)->unknown94 > 0) {
      return (*it)->unknown94;
    }
  }
  return 0;
}

bool GfAssetFiles::isExistSameAsset(const GfAssetFiles &other) const {
  for (u32 i = 0; i < unknown50.size(); i++) {
    AssetFile *file = unknown50[i];
    if (file == nullptr) {
      continue;
    }
    GfFileIdx index = file->unknown00;
    if (isExistFile(index) != other.isExistFile(index)) {
      return false;
    }
    if (isExistFile(index)) {
      if (strcmp(getFileName(index).c_str(), other.getFileName(index).c_str()) != 0) {
        return false;
      }
    }
  }
  return true;
}

void GfAssetPack::dispAssetLogForDebug() {}

void GfAssetPack::setLoadComplete() {}

u64 GfAssetPack::calcAssetPackValue(const char *name, GfAssetType type) { return static_cast<u64>(mm::mtl::hashStrCrc(name)) << 32 | static_cast<u32>(type); }

// __LINE__ must be 1029 as in the original file: it is the line argument of operator new.
#line 1029
GfAssetPack *GfAssetPack::create(const GfAssetFilesInfo &filesInfo) { return new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfAssetPack(filesInfo); }

} // namespace gf

template mm::mtl::FixedList<gf::GfAssetPack *, 1024>::iterator mm::mtl::FixedList<gf::GfAssetPack *, 1024>::erase(mm::mtl::FixedList<gf::GfAssetPack *, 1024>::iterator);
template class ml::fixed_size_alloc_inside<gf::AssetPackInfo, 1024>;
