#include "ui/ui_uio_library.h"

#include "framework/resource/common_resource.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/reference_object.h"
#include "ui/ui_util.h"

namespace ui {

UIUioLibrary::UIUioLibrary() {}

UIUioLibrary::~UIUioLibrary() { reset(); }

void UIUioLibrary::reset() {
  if (unknown08.capacity() != 0) {
    for (UioInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
      if (it->unknown08 != nullptr) {
        it->unknown08->release();
        it->unknown08 = nullptr;
      }
    }
    unknown08.destroy();
  }
}

bool UIUioLibrary::isLoading() const {
  for (const UioInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown08 != nullptr && !it->unknown08->valid()) {
      return true;
    }
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: UIUioLibrary::update (0x71006f8c38). Erases the element at it if its resource is loaded and empty, and returns the next position. With the body written out in update's loop (for, while,
// continue or break forms) the increment and the reload of the buffer are not in one block: 81 instructions both ways, in another order.
static UIUioLibrary::UioInfo *eraseIfEmpty(mm::mtl::Vector<UIUioLibrary::UioInfo> &list, UIUioLibrary::UioInfo *it) {
  if (it->unknown08 != nullptr && it->unknown08->valid() && it->unknown08->getAssetSize() == 0) {
    mm::mtl::safeRelease(it->unknown08);
    return list.erase(it);
  }
  return it + 1;
}

void UIUioLibrary::update(const fw::UpdateInfo &info) {
  for (UioInfo *it = unknown08.begin(); it != unknown08.end();) {
    it = eraseIfEmpty(unknown08, it);
  }
}

bool UIUioLibrary::add(const char *name) {
  u32 hash = mm::mtl::hashStrCrc(name);
  if (unknown08.capacity() != 0) {
    for (UioInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
      if (it->unknown00 == hash) {
        return true;
      }
    }
  } else {
    unknown08.setAllocator(UIUtil::getProgAllocator());
    unknown08.reserve(8);
  }

  mm::mtl::FixStr<128> fileName;
  UIUtil::makeMenuUIOFileName(fileName, name);
  u32 storedHash = mm::mtl::hashStrCrc(name);
  fw::CommonResource *resource = fw::CommonResource::request(UIUtil::getResourceAllocator(), fileName.c_str(), 10, false);
  if (resource != nullptr) {
    UioInfo info;
    info.unknown00 = storedHash;
    info.unknown08 = resource;
    unknown08.push_back(info);
  }
  return true;
}

} // namespace ui

template ui::UIUioLibrary::UioInfo *mm::mtl::Vector<ui::UIUioLibrary::UioInfo>::erase(ui::UIUioLibrary::UioInfo *);
