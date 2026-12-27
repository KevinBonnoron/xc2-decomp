#include "ui/ui_resource.h"

#include <string.h>

#include "framework/resource/common_resource.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/scn.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/reference_object.h"
#include "scn/scn_render_dr_sys_parm_acc.h"

namespace ui {

UIResource::UIResource(const char *name) : unknown0c(name) {}

UIResource::~UIResource() {
  releaseRenderViewList();
  releaseResourceList();
}

bool UIResource::isValid() const {
  if (unknown30.capacity() == 0 || unknown30.size() == 0) {
    return false;
  }

  for (const ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00->valid() && it->unknown00->getAssetSize() == 0) {
      return false;
    }
  }
  return true;
}

bool UIResource::isLoading() const {
  if (unknown30.capacity() != 0 && unknown30.size() != 0) {
    for (const ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
      if (!it->unknown00->valid()) {
        return true;
      }
    }

    if (unknown58.capacity() != 0) {
      for (const RenderViewInfo *it = unknown58.begin(); it != unknown58.end(); ++it) {
        if (!it->unknown00->unknown35) {
          return true;
        }
      }
    }
  }
  return false;
}

void UIResource::releaseRenderViewList() {
  if (unknown58.capacity() == 0) {
    return;
  }

  ml::ScnRenderDrSysParmAcc parmAcc(ml::Scn::get()->unknown38, 0);
  for (RenderViewInfo *it = unknown58.begin(); it != unknown58.end(); ++it) {
    if (it->unknown00 != nullptr) {
      parmAcc.deleteAddRenderView(it->unknown00);
      if (it->unknown00 != nullptr) {
        delete it->unknown00;
        it->unknown00 = nullptr;
      }
    }
  }
  unknown58.clear();
}

void UIResource::releaseResourceList() {
  if (unknown30.capacity() == 0) {
    return;
  }

  for (ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00 != nullptr) {
      mm::mtl::safeRelease(it->unknown00);
    }
  }
  unknown30.destroy();
}

void UIResource::releaseCaptureList() {
  if (unknown80.capacity() == 0) {
    return;
  }

  for (CaptureInfo *it = unknown80.begin(); it != unknown80.end(); ++it) {
    if (it->unknown00 != nullptr) {
      delete it->unknown00;
      it->unknown00 = nullptr;
    }
  }
  unknown80.clear();
}

ml::ScnRenderDrViewCtrl *UIResource::searchRednerView(const char *name) const {
  if (unknown30.capacity() == 0 || unknown30.size() == 0) {
    return nullptr;
  }

  for (const ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00->valid() && it->unknown00->getAssetSize() == 0) {
      return nullptr;
    }
  }

  if (unknown58.capacity() != 0) {
    u32 hash = mm::mtl::hashStrCrc(name);
    for (const RenderViewInfo *it = unknown58.begin(); it != unknown58.end(); ++it) {
      if (it->unknown00 != nullptr && it->unknown08 == hash) {
        return it->unknown00;
      }
    }
  }
  return nullptr;
}

ml::ScnRenderDrCapture *UIResource::searchCapture(const char *name) {
  const mm::mtl::Vector<ResourceInfo> &resources = unknown30;
  if (resources.capacity() == 0 || resources.size() == 0) {
    return nullptr;
  }

  for (const ResourceInfo *it = resources.begin(); it != resources.end(); ++it) {
    if (it->unknown00->valid() && it->unknown00->getAssetSize() == 0) {
      return nullptr;
    }
  }

  if (unknown80.capacity() != 0) {
    u32 hash = mm::mtl::hashStrCrc(name);
    for (CaptureInfo *it = unknown80.begin(); it != unknown80.end(); ++it) {
      if (it->unknown00 != nullptr && it->unknown20 == hash) {
        return &it->unknown08;
      }
    }
  }
  return nullptr;
}

fw::CommonResource *UIResource::search(const char *name) const {
  if (unknown30.capacity() == 0 || unknown30.size() == 0) {
    return nullptr;
  }

  for (const ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00->valid() && it->unknown00->getAssetSize() == 0) {
      return nullptr;
    }
  }

  for (const ResourceInfo *it = unknown30.begin(); it != unknown30.end(); ++it) {
    const char *assetName = it->unknown00->getAssetName();
    if (it->unknown00->valid() && assetName != nullptr && strcmp(assetName, name) == 0) {
      return it->unknown00;
    }
  }
  return nullptr;
}

} // namespace ui

template void mm::mtl::Vector<ui::UIResource::ResourceInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<ui::UIResource::RenderViewInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<ui::UIResource::CaptureInfo>::expand(size_t, size_t);
