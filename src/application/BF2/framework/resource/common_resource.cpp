#include "framework/resource/common_resource.h"

#include "framework/asset/asset_data.h"
#include "framework/asset/asset_loader.h"
#include "framework/resource/resource_manager.h"
#include "ml/dev_file_th.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace fw {
enum eResourceType : int;

CommonResource *CommonResource::search(mtl::ALLOC_HANDLE handle, const char *path) { return static_cast<CommonResource *>(ResourceManager::get()->searchResource(0, handle, path)); }

CommonResource *CommonResource::search(mm::mtl::IAllocator *allocator, const char *path) { return static_cast<CommonResource *>(ResourceManager::get()->searchResource(0, allocator, path)); }

CommonResource *CommonResource::request_detail(mtl::ALLOC_HANDLE handle, const char *path, int priority, bool isSafe, bool isBlock) {
  CommonResource *resource = search(handle, path);
  if (resource != nullptr) {
    resource->addRef();
    return resource;
  }

  resource = new (ResourceManager::getMemSYS()) CommonResource(handle, static_cast<LOAD_PRIO>(priority), 0, 0);
  if (resource != nullptr) {
    resource->setPath(path);
    resource->addRef();
    if (isSafe) {
      resource->unknownb4 = true;
    } else {
      resource->unknownb4 = ResourceManager::isDelayReleaseExtention(path);
    }

    if (resource->unknownb4) {
      resource->unknown24 = 0x1000;
    }

    if (isBlock) {
      resource->updateBlock();
    } else {
      resource->update();
    }
  }

  return resource;
}

CommonResource *CommonResource::request_detail(mm::mtl::IAllocator *allocator, const char *path, int priority, bool isSafe, bool isBlock) {
  CommonResource *resource = search(allocator, path);
  if (resource != nullptr) {
    resource->addRef();
    return resource;
  }

  resource = new (ResourceManager::getMemSYS()) CommonResource(allocator, static_cast<LOAD_PRIO>(priority), 0, 0);
  if (resource != nullptr) {
    resource->setPath(path);
    resource->addRef();
    if (isSafe) {
      resource->unknownb4 = true;
    } else {
      resource->unknownb4 = ResourceManager::isDelayReleaseExtention(path);
    }

    if (resource->unknownb4) {
      resource->unknown24 = 0x1000;
    }

    if (isBlock) {
      resource->updateBlock();
    } else {
      resource->update();
    }
  }

  return resource;
}

CommonResource *CommonResource::request(mtl::ALLOC_HANDLE handle, const char *path, int priority, bool isSafe) { return request_detail(handle, path, priority, isSafe, false); }

CommonResource *CommonResource::request(mm::mtl::IAllocator *allocator, const char *path, int priority, bool isSafe) { return request_detail(allocator, path, priority, isSafe, false); }

CommonResource *CommonResource::blockRequest(mtl::ALLOC_HANDLE handle, const char *path, bool isSafe) { return request_detail(handle, path, 10, isSafe, true); }

CommonResource *CommonResource::blockRequest(mm::mtl::IAllocator *allocator, const char *path, bool isSafe) { return request_detail(allocator, path, 10, isSafe, true); }

CommonResource::CommonResource(mtl::ALLOC_HANDLE handle, LOAD_PRIO priority, u32 type, int option)
    : ResourceObject(type, handle, priority, option), unknownb0(STATE_UNKNOWN_0), unknownb4(false), m_assetLoader(nullptr), m_assetData(nullptr) {}

CommonResource::CommonResource(mm::mtl::IAllocator *allocator, LOAD_PRIO priority, u32 type, int option)
    : ResourceObject(type, allocator, priority, option), unknownb0(STATE_UNKNOWN_0), unknownb4(false), m_assetLoader(nullptr), m_assetData(nullptr) {}

CommonResource::~CommonResource() {
  if (m_assetLoader != nullptr) {
    m_assetLoader->Release();
    m_assetLoader = nullptr;
  }

  if (m_assetData != nullptr) {
    if (unknownb4) {
      ResourceManager::get()->removeSafeObject(m_assetData);
    }

    mm::mtl::safeRelease(m_assetData);
  }
}

void CommonResource::update() {
  while (unknownb0 != STATE_UNKNOWN_2) {
    switch (unknownb0) {
    case STATE_UNKNOWN_0:
      if (unknown10.isValid()) {
        m_assetData = AssetData::CreateFromCache(unknown10, unknown2c.c_str());
      } else if (unknown18 != nullptr) {
        m_assetData = AssetData::CreateFromCache(unknown18, unknown2c.c_str());
      }

      if (m_assetData != nullptr) {
        if (unknownb4) {
          ResourceManager::get()->addSafeObject(m_assetData, static_cast<eResourceType>(0));
        }

        unknownb0 = STATE_UNKNOWN_2;
      } else {
        mm::mtl::FixStr<256> fileName;
        ml::DevFileTh::normalizeDvdFileName(fileName, unknown2c.c_str());
        if (unknown10.isValid()) {
          m_assetLoader = AssetLoader::Create(unknown10, fileName.c_str(), unknown28, unknown24);
        } else if (unknown18 != nullptr) {
          m_assetLoader = AssetLoader::Create(unknown18, fileName.c_str(), unknown28, unknown24);
        }

        unknownb0 = static_cast<State>(unknownb0 + 1);
      }
      break;
    case STATE_UNKNOWN_1:
      if (m_assetLoader == nullptr) {
        unknownb0 = STATE_UNKNOWN_2;
        break;
      }

      if (m_assetLoader->m_fileHandleTh != nullptr) {
        return;
      }

      if (m_assetLoader->unknownd0 == -2) {
        m_assetLoader->Release();
        m_assetLoader = nullptr;
        break;
      }

      if (m_assetLoader->isExist()) {
        m_assetLoader->unknownf0 = false;
        if (unknown10.isValid()) {
          m_assetData = AssetData::AssignFromMemory(unknown10, m_assetLoader->m_glassBreakage, m_assetLoader->unknownd0, m_assetLoader->unknown0c.c_str(), m_assetLoader->m_VAL64.unknown00);
        } else if (unknown18 != nullptr) {
          m_assetData = AssetData::AssignFromMemory(unknown18, m_assetLoader->m_glassBreakage, m_assetLoader->unknownd0, m_assetLoader->unknown0c.c_str(), m_assetLoader->m_VAL64.unknown00);
        }

        if (unknownb4) {
          ResourceManager::get()->addSafeObject(m_assetData, static_cast<eResourceType>(0));
        }
      }

      if (m_assetLoader != nullptr) {
        m_assetLoader->Release();
        m_assetLoader = nullptr;
      }
      break;
    default:
      break;
    }
  }
}

void CommonResource::updateBlock() {
  const char *path = unknown2c.c_str(); // Places the add of this + 44 before the first branch (0x7100199598); used by three calls.
  unknownb0 = STATE_UNKNOWN_2;
  if (unknown10.isValid()) {
    m_assetData = AssetData::CreateFromCache(unknown10, path);
  } else if (unknown18 != nullptr) {
    m_assetData = AssetData::CreateFromCache(unknown18, path);
  }

  if (m_assetData != nullptr) {
    if (unknownb4) {
      ResourceManager::get()->addSafeObject(m_assetData, static_cast<eResourceType>(0));
    }
    return;
  }

  mm::mtl::FixStr<256> fileName;
  ml::DevFileTh::normalizeDvdFileName(fileName, path);
  ml::DevFileParamTh param;
  param._08 = unknown10;
  param._10 = unknown18;
  param._54 = 0x1000;
  param.unknown00 = fileName.c_str();
  mm::VAL64 fileTime;
  int size = 0;
  void *data = ml::DevFileTh::readFileBlock(param, &size, &fileTime);
  if (data == nullptr) {
    return;
  }

  if (unknown10.isValid()) {
    m_assetData = AssetData::AssignFromMemory(unknown10, data, size, fileName.c_str(), fileTime.unknown00);
  } else if (unknown18 != nullptr) {
    m_assetData = AssetData::AssignFromMemory(unknown18, data, size, fileName.c_str(), fileTime.unknown00);
  }

  if (unknownb4) {
    ResourceManager::get()->addSafeObject(m_assetData, static_cast<eResourceType>(0));
  }
}

const char *CommonResource::getMemName() {
  if (unknown10.isValid()) {
    return mtl::MemManager::getName(unknown10);
  }

  if (unknown18 != nullptr) {
    return unknown18->getName();
  }

  return "undifine memory";
}

bool CommonResource::valid() const { return unknownb0 == STATE_UNKNOWN_2; }

void *CommonResource::getAssetData() {
  if (m_assetData != nullptr) {
    return m_assetData->unknown20;
  }

  return nullptr;
}

int CommonResource::getAssetSize() const {
  if (m_assetData != nullptr) {
    return m_assetData->unknown1c;
  }

  return 0;
}

const char *CommonResource::getAssetName() const { return m_assetData != nullptr ? m_assetData->unknown30.c_str() : nullptr; }

u64 CommonResource::getAssetTimeStamp() const {
  if (m_assetData != nullptr) {
    return m_assetData->unknown28;
  }

  return 0;
}

} // namespace fw
