#include "layer/layer_font_manager.h"

#include "layer/layer_font_icon_obj.h"
#include "layer/layer_font_res_base.h"
#include "layer/layer_font_res_obj.h"
#include "layer/layer_font_style_obj.h"
#include "layer/layer_manager.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace layer {

LayerFontManager::LayerFontManager(LayerManager *manager) {
  m_layerManager = manager;
  unknown00.unknown10 = 0;
  unknown18[0].unknown10 = 0;
  unknown18[1].unknown10 = 0;
  unknown48.unknown10 = 0;
  unknown78.unknown10 = 0;
  m_layerFontResObj = nullptr;
  unknown00.unknown00 = nullptr;
  unknown00.unknown08 = nullptr;
  unknown18[0].unknown00 = nullptr;
  unknown18[0].unknown08 = nullptr;
  unknown18[1].unknown00 = nullptr;
  unknown18[1].unknown08 = nullptr;
  unknown48.unknown00 = nullptr;
  unknown48.unknown08 = nullptr;
  unknown78.unknown00 = nullptr;
  unknown78.unknown08 = nullptr;
  m_layerFontIconObj = nullptr;
  m_layerFontStyleObj = nullptr;
}

LayerFontManager::~LayerFontManager() {
  unknown00.unknown003();
  unknown18[0].unknown003();
  unknown18[1].unknown003();
  unknown48.unknown003();
  unknown78.unknown003();
}

void LayerFontManager::allRelease() {
  unknown00.unknown003();
  unknown18[0].unknown003();
  unknown18[1].unknown003();
  unknown48.unknown003();
  unknown78.unknown003();
}

LayerBase *LayerFontManager::createFontResObj(const void *data) {
  LayerFontResObj *res = new (m_layerManager->unknown28) LayerFontResObj(this);
  res->setFontData(data);
  unknown18[LayerManager::s_nStkIdx].unknown002(res);
  if (m_layerFontResObj == nullptr) {
    m_layerFontResObj = res;
  }
  return res;
}

LayerBase *LayerFontManager::createStyleObj(const void *data) {
  LayerFontStyleObj *style = new (m_layerManager->unknown28) LayerFontStyleObj(this);
  style->setStyleData(data);
  unknown78.unknown002(style);
  if (m_layerFontStyleObj == nullptr) {
    m_layerFontStyleObj = style;
  }
  return style;
}

LayerBase *LayerFontManager::createFontIconObj(const void *data) {
  LayerFontIconObj *icon = new (m_layerManager->unknown28) LayerFontIconObj(this, data, LAYER_TYPE_UNKNOWN_11);
  unknown18[LayerManager::s_nStkIdx].unknown002(icon);
  if (m_layerFontIconObj == nullptr) {
    m_layerFontIconObj = icon;
  }
  return icon;
}

LayerBase *LayerFontManager::createFontColMapObj(const void *data) {
  LayerFontIconObj *colMap = new (m_layerManager->unknown28) LayerFontIconObj(this, data, LAYER_TYPE_UNKNOWN_12);
  unknown18[LayerManager::s_nStkIdx].unknown002(colMap);
  return colMap;
}

void LayerFontManager::releaseResObj(LayerFontResObj *res) { res->unknown28 |= 1 << LayerManager::s_nStkIdx; }

void LayerFontManager::releaseIconObj(LayerFontIconObj *icon) { icon->unknown28 |= 1 << LayerManager::s_nStkIdx; }

void LayerFontManager::releaseStyleObj(LayerFontStyleObj *style) {
  unknown78.unknown004(style);
  delete style;
}

// Evidence: the lists hold LayerFontResObj (type 10) and LayerFontIconObj (types 11, 12) nodes, which derive from unknown088 (manager at 0x20, flags at
// 0x28, setupResource in vtable slot 0x18: 0x71009142d4 calls it through the node, 0x710091436c reads the flags).
// `isIconRemoved` is declared before `isResRemoved` (the game clears w9, the res flag, before w8, 0x710091433c) and the default objects are stored in
// both arms of the search result (0x710091444c, 0x7100914454); a search that stores `nullptr` first or one store of the result is 161 instructions.
void LayerFontManager::update() {
  unknown48.unknown003();
  LayerBase *obj = unknown18[LayerManager::s_nDebIdx].unknown00;
  while (obj != nullptr) {
    LayerBase *next = obj->unknown10;
    unknown18[LayerManager::s_nDebIdx].unknown004(obj);
    static_cast<unknown088 *>(obj)->setupResource();
    unknown00.unknown002(obj);
    obj = next;
  }
  unknown18[LayerManager::s_nDebIdx].unknown10 = 0;
  unknown18[LayerManager::s_nDebIdx].unknown00 = nullptr;
  unknown18[LayerManager::s_nDebIdx].unknown08 = nullptr;
  bool isIconRemoved = false;
  bool isResRemoved = false;
  obj = unknown00.unknown00;
  while (obj != nullptr) {
    s32 index = LayerManager::s_nDebIdx;
    bool isRelease = (static_cast<unknown088 *>(obj)->unknown28 & (1 << index)) != 0;
    LayerBase *next = obj->unknown10;
    if (isRelease) {
      if (obj->unknown18 == LAYER_OBJ_TYPE_FONT_RES) {
        isResRemoved |= m_layerFontResObj == obj;
      } else if (obj->unknown18 == LAYER_TYPE_UNKNOWN_11) {
        isIconRemoved |= m_layerFontIconObj == obj;
      }
      unknown00.unknown004(obj);
      unknown48.unknown002(obj);
    }
    obj = next;
  }
  if (isResRemoved) {
    LayerBase *node = unknown00.unknown00;
    while (node != nullptr && node->unknown18 != LAYER_OBJ_TYPE_FONT_RES) {
      node = node->unknown10;
    }
    if (node != nullptr) {
      m_layerFontResObj = static_cast<LayerFontResObj *>(node);
    } else {
      m_layerFontResObj = nullptr;
    }
  }
  if (isIconRemoved) {
    LayerBase *node = unknown00.unknown00;
    while (node != nullptr && node->unknown18 != LAYER_TYPE_UNKNOWN_11) {
      node = node->unknown10;
    }
    if (node != nullptr) {
      m_layerFontIconObj = static_cast<LayerFontIconObj *>(node);
    } else {
      m_layerFontIconObj = nullptr;
    }
  }
}

} // namespace layer
