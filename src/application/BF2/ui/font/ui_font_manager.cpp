#include "ui/font/ui_font_manager.h"

#include <string.h>

#include "bdat.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/resource/common_resource.h"
#include "layer/layer_acc_font_style.h"
#include "layer/layer_acc_manager.h"
#include "layer/layer_base.h"
#include "layer/layer_tag.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/reference_object.h"
#include "ms/ms_wrapper.h"
#include "mtl/alloc_handle.h"
#include "ui/ui_build_info_bdat.h"
#include "ui/ui_resource.h"
#include "ui/ui_util.h"

namespace ui {

// Inferred role: maximum value of a colour component; original constant name unknown.
constexpr f32 unknown001 = 255.0f;

UIFontManager::UIFontManager() : unknown08(nullptr), m_fontStyle(), unknown68(false), unknown98(nullptr), unknowna0(nullptr) {
  ms::MsWrapper::init(fw::FrameworkMemory::getMem(5));
  unknown70.setAllocator(UIUtil::getProgAllocator());
  unknown70.reserve(8);
}

UIFontManager::~UIFontManager() {
  for (FontRes *it = unknown10.begin(); it != unknown10.end(); ++it) {
    mm::mtl::safeRelease(it->unknown08);
  }
  unknown10.clear();
  unknown70.clear();
  if (unknown70.capacity() != 0) {
    unknown70.destroy();
  }
  mm::mtl::safeRelease(m_fontStyle.unknown08);
  mm::mtl::safeRelease(unknown08);
  mm::mtl::safeRelease(unknown98);
  mm::mtl::safeRelease(unknowna0);
}

void UIFontManager::update(const fw::UpdateInfo &info) {
  if (unknown68 || unknown08 == nullptr || unknown08->isLoading()) {
    return;
  }
  layer::LayerAccManager manager;
  mm::mtl::FixStr<128> fileName;
  u8 *bdat = Bdat::getFP(unknown08->unknown0c.c_str());
  u8 *fontBdat = UIUtil::getBdatFP(UI_BDAT_RES_FONT);
  u8 *fontStyleBdat = UIUtil::getBdatFP(UI_BDAT_RES_FONT_STYLE);
  u8 *imageBdat = UIUtil::getBdatFP(UI_BDAT_RES_IMAGE);
  for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
    const int id = Bdat::getIdTop(bdat) + i;
    const u8 type = Bdat::getVal(bdat, "type", id).valueU8;
    const u16 resource = Bdat::getVal(bdat, "resource", id).valueU16;
    switch (type) {
    case 6: {
      const char *file = Bdat::getVal(imageBdat, "file", resource).valueString;
      UIUtil::makeMenuImageFileName(fileName, file);
      fw::CommonResource *common = unknown08->search(fileName.c_str());
      if (common == nullptr) {
        break;
      }
      const u8 imageType = Bdat::getVal(bdat, "image_type", id).valueU8;
      if (imageType == 1) {
        if (unknown98 == nullptr) {
          unknown98 = manager.createFontColorMapObj(common->getAssetData());
        }
      } else if (imageType == 2) {
        if (unknowna0 == nullptr) {
          unknowna0 = manager.createFontIconObj(common->getAssetData());
        }
      }
      break;
    }
    case 7:
      break;
    case 8: {
      const char *file = Bdat::getVal(fontBdat, "file", resource).valueString;
      UIUtil::makeMenuFontDataFileName(fileName, file);
      fw::CommonResource *common = unknown08->search(fileName.c_str());
      if (common == nullptr) {
        break;
      }
      FontRes font;
      font.unknown00 = resource;
      font.unknown04 = mm::mtl::hashStrCrc(file);
      font.unknown08 = manager.createFontResObj(common->getAssetData());
      unknown10.push_back(font);
      break;
    }
    case 9: {
      const char *file = Bdat::getVal(fontStyleBdat, "file", resource).valueString;
      UIUtil::makeMenuFontStyleFileName(fileName, file);
      fw::CommonResource *common = unknown08->search(fileName.c_str());
      if (common == nullptr) {
        break;
      }
      m_fontStyle.unknown00 = resource;
      m_fontStyle.unknown04 = 0;
      m_fontStyle.unknown08 = manager.createFontStyleObj(common->getAssetData());
      break;
    }
    case 10: {
      // The game looks the project file up in the font style table, not in the project table.
      const char *file = Bdat::getVal(fontStyleBdat, "file", resource).valueString;
      UIUtil::makeMSProjFileName(fileName, file);
      fw::CommonResource *common = unknown08->search(fileName.c_str());
      if (common == nullptr) {
        break;
      }
      importMSBP(common->getAssetData(), common->getAssetSize());
      break;
    }
    }
  }
  u8 *faceBdat = UIUtil::getBdatFP(UI_BDAT_FACE_PATTERN_LIST);
  if (faceBdat != nullptr) {
    for (int j = 0; j < Bdat::getIdCount(faceBdat); j++) {
      const int id = Bdat::getIdTop(faceBdat) + j;
      const char *name = Bdat::getVal(faceBdat, "name", id).valueString;
      if (name != nullptr && name[0] != '\0') {
        FacePattern pattern;
        pattern.unknown00 = mm::mtl::hashStrCrc(name);
        pattern.unknown04 = Bdat::getVal(faceBdat, "image_no", id).valueU8;
        unknown70.push_back(pattern);
      }
    }
  }
  unknown68 = true;
}

void UIFontManager::importMSBP(const void *data, u32 size) {
  layer::LayerAccFontStyle fontStyle(m_fontStyle.unknown08);
  if (data == nullptr || size == 0) {
    return;
  }
  ms::MsWrapper::regist(static_cast<const char *>(data));
  u32 colorNum = ms::MsWrapper::getColorNum();
  if (colorNum != 0) {
    mm::mtl::Vector<layer::LayerStrInfo> *colorInfo = fontStyle.createColorInfo(colorNum);
    for (u32 i = 0; i < colorNum; i++) {
      LMSColor color;
      char name[32];
      if (!ms::MsWrapper::getColorName(i, name, 32)) {
        continue;
      }
      if (!ms::MsWrapper::getColor(i, &color)) {
        continue;
      }
      layer::LayerStrInfo info;
      info.setCol4(name, mm::Col4(color.unknown00 / unknown001, color.unknown01 / unknown001, color.unknown02 / unknown001, color.unknown03 / unknown001));
      colorInfo->push_back(info);
    }
  }
  for (s32 i = 0; i < ms::MsWrapper::getTagNum(1); i++) {
    if (strcmp(ms::MsWrapper::getTagName(1, i), "icon") != 0) {
      continue;
    }
    s32 iconNum = ms::MsWrapper::getTagParamListItemNum(1, i, 0);
    // The game compares the loop index with -1 here.
    if (i == -1) {
      break;
    }
    mm::mtl::Vector<layer::LayerStrInfo> *iconInfo = fontStyle.createIconInfo(iconNum);
    if (iconInfo == nullptr) {
      break;
    }
    for (s32 j = 0; j < ms::MsWrapper::getTagParamListItemNum(1, i, 0); j++) {
      layer::LayerStrInfo info;
      info.setS32(ms::MsWrapper::getTagParamListItemName(1, i, 0, j), j);
      iconInfo->push_back(info);
    }
    break;
  }
  ms::MsWrapper::unregist();
}

UIFontManager::FontRes *UIFontManager::getFontRes(u16 id) {
  for (FontRes *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (it->unknown00 == id) {
      return it;
    }
  }
  return nullptr;
}

UIFontManager::FontRes *UIFontManager::getFontRes(const char *name) {
  u32 hash = mm::mtl::hashStrCrc(name);
  for (FontRes *it = unknown10.begin(); it != unknown10.end(); ++it) {
    if (it->unknown04 == hash) {
      return it;
    }
  }
  return nullptr;
}

UIFontManager::FontRes *UIFontManager::getFontStyle() { return &m_fontStyle; }

UIFontManager::FontRes *UIFontManager::getFontResFromStyle(u16 style) {
  if (m_fontStyle.unknown08 == nullptr) {
    return nullptr;
  }
  layer::LayerAccFontStyle fontStyle(m_fontStyle.unknown08);
  return getFontRes(fontStyle.getFontName(style));
}

void UIFontManager::loadFontSet(const char *name, mm::mtl::IAllocator *allocator) {
  UIBuildInfoBdat buildInfo(name);
// __LINE__ is the line argument of the operator new call.
#line 263
  UIResource *resource = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIResource(name);
  mm::mtl::safeRelease(unknown08);
  resource->addRef();
  resource->load(&buildInfo, allocator);
  if (!resource->isValid()) {
    mm::mtl::safeRelease(unknown08);
  } else {
    unknown08 = resource;
  }
  unknown68 = false;
}

bool UIFontManager::getFontStyleInfo(u16 style, StyleInfo &info) {
  layer::LayerAccFontStyle fontStyle(m_fontStyle.unknown08);
  if (style >= fontStyle.getStyleDataMax()) {
    return false;
  }
  info.unknown00 = fontStyle.getStyleInfo(style).unknown08->unknown0c;
  info.unknown04 = fontStyle.getStyleInfo(style).unknown08->unknown10;
  return true;
}

bool UIFontManager::findFacePattern(const char *name, u32 &index) {
  u32 hash = mm::mtl::hashStrCrc(name);
  index = 0;
  for (FacePattern *it = unknown70.begin(); it != unknown70.end(); ++it) {
    if (it->unknown00 == hash) {
      index = it->unknown04;
      return true;
    }
  }
  return false;
}

bool UIFontManager::isLoading() const {
  if (unknown08 != nullptr) {
    return unknown08->isLoading();
  }
  return false;
}

} // namespace ui
