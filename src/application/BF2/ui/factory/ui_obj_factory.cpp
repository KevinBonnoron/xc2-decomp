#include "ui/factory/ui_obj_factory.h"

#include <string.h>

#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ui_build_info.h"
#include "ui/ui_build_info_bdat.h"
#include "ui/ui_build_info_uio.h"
#include "ui/ui_obj_build_data.h"
#include "ui/ui_resource.h"
#include "ui/ui_util.h"

namespace ui {

UIObjFactory::UIObjFactory() {
  UIUtil::initObjectMap(0x1fa0);
  UIObjBuildData::initialize();
  unknown08.setAllocator(UIUtil::getProgAllocator());
  unknown08.reserve(0x20);
}

UIObjFactory::~UIObjFactory() {
  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown18 != nullptr) {
      delete it->unknown18;
      it->unknown18 = nullptr;
    }
    mm::mtl::safeRelease(it->unknown20);
  }
  unknown08.destroy();

  for (PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00 != nullptr) {
      delete it->unknown00;
      it->unknown00 = nullptr;
    }
    mm::mtl::safeRelease(it->unknown08);
  }
  unknown30.clear();
  UIUtil::termObjectMap();
}

void UIObjFactory::order(const OrderParam &param) {
  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown00 == param.unknown00 && strcmp(it->unknown10, param.unknown10) == 0) {
      return;
    }
  }

  OrderInfo info;
  info.unknown08 = param.m_uiGroup;
  info.unknown01 = param.unknown01;
  info.unknown00 = param.unknown00;
  info.unknown02 = param.unknown02;
  PreloadResource resource;
  bool preloaded = getPreloadResource(param.unknown10, resource);
  if (preloaded) {
    info.unknown10 = resource.unknown08->unknown0c.c_str();
    info.unknown18 = resource.unknown00;
    info.unknown20 = resource.unknown08;
    info.unknown28 = true;
  } else {
    switch (param.unknown04) {
    case 0:
      // __LINE__ must be 307 and 311 as in the original file: they are the line arguments of operator new.
#line 307
      info.unknown18 = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoBdat(param.unknown10);
      break;
    case 1:
#line 311
      info.unknown18 = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoUIO(param.unknown10);
      break;
    }
    info.unknown20 = nullptr;
    if (info.unknown18 != nullptr) {
      info.unknown10 = param.unknown10;
      info.unknown28 = false;
    }
  }
  unknown08.push_back(info);
}

bool UIObjFactory::getPreloadResource(const char *name, PreloadResource &resource) {
  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown08 != nullptr && strcmp(it->unknown08->unknown0c.c_str(), name) == 0) {
      resource = *it;
      return true;
    }
  }
  return false;
}

void UIObjFactory::registPreloadResource(u32 type, const char *name) {
  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00 != nullptr && strcmp(it->unknown00->getName(), name) == 0) {
      return;
    }
  }

  UIBuildInfo *buildInfo;
  switch (type) {
  case 0:
    // __LINE__ must be 212 and 216 as in the original file: they are the line arguments of operator new.
#line 212
    buildInfo = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoBdat(name);
    break;
  case 1:
#line 216
    buildInfo = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoUIO(name);
    break;
  default:
    return;
  }
  if (buildInfo != nullptr) {
    PreloadResource resource = {buildInfo, nullptr};
    unknown30.push_back(resource);
  }
}

void UIObjFactory::releasePreloadResource(const char *name) {
  for (PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (strcmp(it->unknown08->unknown0c.c_str(), name) == 0) {
      if (it->unknown00 != nullptr) {
        delete it->unknown00;
        it->unknown00 = nullptr;
      }
      mm::mtl::safeRelease(it->unknown08);
      unknown30.erase(it);
      return;
    }
  }
}

void UIObjFactory::update(const fw::UpdateInfo &) {
  PreloadResource *resource = unknown30.begin();
  while (resource != unknown30.end()) {
    if (resource->unknown08 == nullptr) {
      resource->unknown00->update();
      if (resource->unknown00->isReady()) {
        // __LINE__ must be 109 as in the original file: it is the line argument of operator new.
#line 109
        resource->unknown08 = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIResource(resource->unknown00->getName());
        resource->unknown08->addRef();
        resource->unknown08->load(resource->unknown00, UIUtil::getResourceAllocator());
        continue;
      }
    }
    ++resource;
  }

  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown20 == nullptr) {
      it->unknown18->update();
      if (!it->unknown18->isValid()) {
        unknown08.erase(it);
        return;
      }
      if (it->unknown18->isReady()) {
        // __LINE__ must be 167 as in the original file: it is the line argument of operator new.
#line 167
        it->unknown20 = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIResource(it->unknown10);
        it->unknown20->addRef();
        it->unknown20->load(it->unknown18, UIUtil::getResourceAllocator());
      }
      continue;
    }
    if (it->unknown20->isLoading()) {
      continue;
    }
    if (it->unknown20->isValid()) {
      createRootObject(*it);
    }
    if (it->unknown28) {
      it->unknown18 = nullptr;
      it->unknown20 = nullptr;
    } else {
      if (it->unknown18 != nullptr) {
        delete it->unknown18;
        it->unknown18 = nullptr;
      }
      mm::mtl::safeRelease(it->unknown20);
    }
    unknown08.erase(it);
    return;
  }
}

bool UIObjFactory::isLoading() const {
  if (unknown08.size() != 0) {
    return true;
  }

  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown08->isLoading()) {
      return true;
    }
  }
  return false;
}

} // namespace ui

template ui::UIObjFactory::OrderInfo *mm::mtl::Vector<ui::UIObjFactory::OrderInfo>::erase(ui::UIObjFactory::OrderInfo *);
