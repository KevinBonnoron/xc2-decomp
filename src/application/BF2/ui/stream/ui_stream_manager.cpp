#include "ui/stream/ui_stream_manager.h"

#include <string.h>

#include "bdat.h"
#include "framework/memory/framework_memory.h"
#include "framework/resource/common_resource.h"
#include "framework/resource/localize_resource.h"
#include "fw/fw_render_resource.h" // IWYU pragma: keep
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "ui/object/ui_image_object.h"
#include "ui/object/ui_layout_object.h"
#include "ui/ui_displayinfo.h"
#include "ui/ui_object.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_object_base.h"
#include "ui/ui_util.h"

namespace ui {

UIStreamManager::UIStreamManager(mm::mtl::IAllocator *allocator) : unknown08(allocator), unknown58(nullptr) {
  mm::mtl::FixStr<128> fileName;
  UIUtil::makeMenuImageFileName(fileName, "cmn_stream_dummy");
  unknown58 = fw::RenderResource::request(unknown08, fileName.c_str(), 10);
}

UIStreamManager::~UIStreamManager() {
  for (mm::mtl::IntrusiveList<unknown002>::iterator it = unknown40.begin(); it != unknown40.end();) {
    unknown002 *content = it.get();
    it = unknown40.erase(it);
    mm::mtl::safeRelease(content->unknown48);
    mm::mtl::safeRelease(content->unknown40);
    delete content;
  }
  unknown28.clear();
  for (mm::mtl::IntrusiveList<unknown001>::iterator it = unknown28.begin(); it != unknown28.end();) {
    unknown001 *entry = it.get();
    it = unknown28.erase(it);
    mm::mtl::safeRelease(entry->unknown18);
    delete entry;
  }
  unknown28.clear();
  for (mm::mtl::IntrusiveList<Content>::iterator it = unknown10.begin(); it != unknown10.end();) {
    Content *content = it.get();
    it = unknown10.erase(it);
    delete content;
  }
  unknown10.clear();
  mm::mtl::safeRelease(unknown58);
}

u32 UIStreamManager::regist(u8 *bdat) {
  for (Content *it = unknown10.begin().get(); it != unknown10.end().get(); it = static_cast<Content *>(it->unknown00)) {
    if (it->unknown18 == bdat) {
      return it->unknown10;
    }
  }
// __LINE__ is the line argument of the operator new call.
#line 223
  Content *content = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) Content();
  if (content != nullptr) {
    content->unknown18 = bdat;
    content->unknown10 = mm::mtl::hashStrCrc(Bdat::getSheetName(bdat));
    unknown10.push_back(content);
    return content->unknown10;
  }
  return 0;
}

void UIStreamManager::start(u32 streamId, u32 handle, u32 index) {
  unknown001 *entry = nullptr;
  for (unknown001 *it = unknown28.begin().get(); it != unknown28.end().get(); it = static_cast<unknown001 *>(it->unknown00)) {
    if (it->unknown10 == handle) {
      entry = it;
      break;
    }
  }

  u8 *bdat = nullptr;
  for (Content *it = unknown10.begin().get(); it != unknown10.end().get(); it = static_cast<Content *>(it->unknown00)) {
    if (it->unknown10 == streamId) {
      bdat = it->unknown18;
      break;
    }
  }
  if (bdat == nullptr) {
    return;
  }

  UIImageObject *image = UIUtil::getImageObject(handle);
  if (image == nullptr) {
    return;
  }
  if (entry == nullptr) {
// __LINE__ is the line argument of the operator new call.
#line 283
    entry = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) unknown001();
    if (entry == nullptr) {
      return;
    }
    entry->unknown10 = handle;
    entry->unknown18 = nullptr;
    unknown28.push_back(entry);
  }

  const char *name = "cmn_stream_dummy";
  if (Bdat::getIdTop(bdat) <= index && Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat) > index) {
    name = Bdat::getVal(bdat, "filename", index).valueString;
    UIObjectAcc acc(handle);
    if (acc.isStreamImage2nd() && Bdat::getMember(bdat, "filename_2nd") != nullptr) {
      const char *name2nd = Bdat::getVal(bdat, "filename_2nd", index).valueString;
      if (name2nd != nullptr && *name2nd != '\0') {
        name = name2nd;
      }
    }
  }
  mm::mtl::FixStr<128> fileName;
  UIUtil::makeMenuImageFileName(fileName, name);

  fw::CommonResource *old = nullptr;
  if (entry->unknown18 != nullptr) {
    if (entry->unknown18->valid() && entry->unknown18->getAssetName() != nullptr && strcmp(entry->unknown18->getAssetName(), fileName.c_str()) == 0) {
      return;
    }
    old = entry->unknown18;
  }

  fw::CommonResource *resource;
  if (image->unknown98.test(UI_OBJECT_FLAG_UNKNOWN_16)) {
    resource = fw::LocalizeResource::request(unknown08, fileName.c_str(), 10, false);
  } else {
    resource = fw::RenderResource::request(unknown08, fileName.c_str(), 10);
  }
  entry->unknown18 = resource;
  if (resource == nullptr) {
    entry->unknown18 = old;
    return;
  }
  if (resource->valid()) {
    image->changeBin(entry->unknown18->getAssetData());
  } else {
    image->unknown98.set(UI_OBJECT_FLAG_STREAMING);
    if (old != nullptr) {
      image->changeBin(unknown58->getAssetData());
    }
  }
  if (old != nullptr) {
    mm::mtl::safeRelease(old);
  }
}

void UIStreamManager::deleteImage(const mm::mtl::FixStr<32> &name, u32 object) {
  ui::UIObjectAcc acc(object);
  for (mm::mtl::IntrusiveList<unknown002>::iterator it = unknown40.begin(); it != unknown40.end(); ++it) {
    unknown002 *content = it.get();
    if (strcmp(content->unknown18.c_str(), name.c_str()) != 0) {
      continue;
    }
    u32 child = acc.searchChild(name.c_str());
    if (child != 0) {
      ui::UIObjectAcc childAcc(child);
      childAcc.setTerm();
    }
    it = unknown40.erase(it);
    mm::mtl::safeRelease(content->unknown40);
    mm::mtl::safeRelease(content->unknown48);
    delete content;
  }
}

u32 UIStreamManager::getContentsNum(u32 streamId) {
  Content *it = unknown10.begin().get();
  Content *end = unknown10.end().get();
  while (it != end) {
    if (it->unknown10 == streamId) {
      int top = Bdat::getIdTop(it->unknown18);
      int count = Bdat::getIdCount(it->unknown18);
      return count + top;
    }
    it = static_cast<Content *>(it->unknown00);
  }
  return 0;
}

void UIStreamManager::update(const fw::UpdateInfo &info) {
  for (mm::mtl::IntrusiveList<unknown001>::iterator it = unknown28.begin(); it != unknown28.end();) {
    unknown001 *entry = it.get();
    UIObject *object = UIUtil::getObject(entry->unknown10);
    if (object->unknown98.test(UI_OBJECT_FLAG_TERM)) {
      it = unknown28.erase(it);
      mm::mtl::safeRelease(entry->unknown18);
      delete entry;
    } else if (object->unknown98.test(UI_OBJECT_FLAG_STREAMING) && entry->unknown18->valid()) {
      if (object == nullptr || !object->getRTTI()->isKindOf(&UIImageObject::m_rtti)) {
        // The game does not advance here either, so it looks at the same entry again.
        continue;
      }
      static_cast<UIImageObject *>(object)->changeBin(entry->unknown18->getAssetData());
      object->unknown98.set(UI_OBJECT_FLAG_STREAMING, false);
      continue;
    } else {
      ++it;
    }
  }

  for (mm::mtl::IntrusiveList<unknown002>::iterator it = unknown40.begin(); it != unknown40.end();) {
    unknown002 *content = it.get();
    UIObject *object = UIUtil::getObject(content->unknown10);
    if (object->unknown98.test(UI_OBJECT_FLAG_TERM)) {
      it = unknown40.erase(it);
      mm::mtl::safeRelease(content->unknown40);
      mm::mtl::safeRelease(content->unknown48);
      delete content;
    } else if (content->unknown50 && content->unknown48->valid()) {
      if (object != nullptr && object->getRTTI()->isKindOf(&UILayoutObject::m_rtti)) {
        UILayoutObject *layout = static_cast<UILayoutObject *>(object);
        const u32 maskHandle = content->unknown3c;
        const u32 child = layout->searchChild(content->unknown18.c_str());
        if (child != 0) {
          UIImageObject *image = UIUtil::getImageObject(child);
          image->changeBin(content->unknown48->getAssetData());
        } else {
          UIImageObject *image = UIImageObject::create(layout, content->unknown48->getAssetData(), 0, content->unknown18, UIUtil::getProgAllocator(), false);
          UIObject::importDisplayInfo(image->unknown50, image->unknownc8);
          image->unknown50.unknown0c = layout->unknown50.unknown0c;
          content->unknown14 = layout->addChild(layout->unknowne8, image);
          image->switchDisplayMode(1);
          image->unknown98.set(UI_OBJECT_FLAG_DUPLICATE, true);
          if (maskHandle != 0) {
            UIImageObject *mask = UIUtil::getImageObject(content->unknown3c);
            if (mask != nullptr && mask->unknown98.test(UI_OBJECT_FLAG_MASK)) {
              image->setMaskObject(mask);
            }
          }
        }
        object->unknown98.set(UI_OBJECT_FLAG_STREAMING, false);
      }
      content->unknown50 = false;
      mm::mtl::safeRelease(content->unknown40);
      content->unknown40 = content->unknown48;
      content->unknown48 = nullptr;
    } else {
      ++it;
    }
  }
}

} // namespace ui
