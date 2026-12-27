#include "gf/menu/adapter/gf_menu_zone_map_adapter.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_object_plugin.h"
#include "ui/ui_str.h"

namespace gf {

static GfMenuZoneMapAdapter::TypeInfo TYPE_INFOS[] = {
    {&GfMenuZoneMapAdapter::update_ZoneMapName, {GfMenuAdapter::unknown004_2, 0, 0}},
    {&GfMenuZoneMapAdapter::update_ZonePointName, {GfMenuAdapter::unknown004_2, 0, 0}},
};

GfMenuZoneMapAdapter::GfMenuZoneMapAdapter(ui::UIObjectPlugin *plugin, bool isUpdateAlways)
    : GfMenuAdapter(plugin, false, isUpdateAlways), m_iConverter(nullptr), unknown58(0), unknown5c(0), _60(), unknown64(false) {}

GfMenuZoneMapAdapter::~GfMenuZoneMapAdapter() {
  if (m_iConverter != nullptr) {
    delete m_iConverter;
    m_iConverter = nullptr;
  }
}

GfMenuZoneMapAdapter *GfMenuZoneMapAdapter::create(u32 handle, u32 type, u32 mapId, u32 param, bool isUpdateAlways) {
  ui::UIObjectAcc acc(handle);
  if (acc.isValid()) {
    TypeInfo &info = TYPE_INFOS[type];
    ui::UIObjectPlugin *plugin = createPlugin(handle, info.setup);
    if (plugin != nullptr) {
      // __LINE__ must be 195 as in the original source: it is the line argument of operator new.
#line 195
      GfMenuZoneMapAdapter *adapter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuZoneMapAdapter(plugin, isUpdateAlways);
      adapter->unknown30.bind(adapter, info.update);
      adapter->unknown58 = mapId;
      adapter->unknown5c = param;
      plugin->release();
      return adapter;
    }
  }
  return nullptr;
}

bool GfMenuZoneMapAdapter::update_ZoneMapName() {
  u8 *bdat = unknown64 ? GfDataBdat::getFP(BDAT_MNU_MAP_GROUP) : GfDataBdat::getFP(BDAT_MNU_MAP_INFO);
  u32 nameId = Bdat::getVal(bdat, "disp_name", unknown58).valueU16;
  setText(ui::UIStr(GfDataBdat::getFP(BDAT_MNU_MAP_LEVEL_NAME_MS), nameId));
  return true;
}

bool GfMenuZoneMapAdapter::update_ZonePointName() {
  setText(ui::UIStr(GfDataBdat::getFP(BDAT_FLD_LANDMARK), unknown5c));
  return true;
}

GfMenuZoneMapAdapter *GfMenuZoneMapAdapter::createFromCoverter(u32 handle, u32 type, IConverter *converter, bool isUpdateAlways) {
  if (handle == 0) {
    return nullptr;
  }
  u32 mapId = converter->getMapId();
  GfMenuZoneMapAdapter *adapter = create(handle, type, mapId, converter->getParam(), isUpdateAlways);
  if (adapter != nullptr) {
    adapter->m_iConverter = converter;
  }
  return adapter;
}

GfMenuZoneMapAdapter *GfMenuZoneMapAdapter::createFromList(u32 handle, u32 type, GfMenuZoneMapList *list, u32 listIndex, bool isPageIndex, bool isUpdateAlways) {
  if (handle == 0) {
    return nullptr;
  }
  // __LINE__ must be 231 as in the original source: it is the line argument of operator new.
#line 231
  ListConverter *converter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ListConverter(list, listIndex, isPageIndex);
  return createFromCoverter(handle, type, converter, isUpdateAlways);
}

void GfMenuZoneMapAdapter::update(const fw::UpdateInfo &info) {
  if (m_iConverter != nullptr) {
    u32 newMapId = m_iConverter->getMapId();
    u32 newParam = m_iConverter->getParam();
    bool newIsGroupMode = m_iConverter->isGroupMode();
    if (unknown58 != newMapId) {
      unknown58 = newMapId;
      setChange();
    }
    if (unknown5c != newParam) {
      unknown5c = newParam;
      setChange();
    }
    if (unknown64 != newIsGroupMode) {
      unknown64 = newIsGroupMode;
      setChange();
    }
  }

  if (unknown30.isValid() && (unknown20 & (FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1)) != 0) {
    if (unknown58 != 0) {
      setDisp(unknown30());
    } else {
      setDisp(false);
    }
    unknown20 &= ~FLAG_UNKNOWN_0;
  }
}

u32 GfMenuZoneMapAdapter::ListConverter::getMapId() {
  if (listIndex == -1) {
    return list->getContents(list->getIndex(false)).unknown00;
  }
  if (isPageIndex) {
    if (listIndex < list->getSize()) {
      return list->getContents(list->getPageIndex(listIndex)).unknown00;
    }
    return 0;
  }
  if (listIndex < list->getSize()) {
    return list->getContents(listIndex).unknown00;
  }
  return 0;
}

u32 GfMenuZoneMapAdapter::ListConverter::getParam() {
  if (listIndex == -1) {
    return list->getContents(list->getIndex(false)).unknown04;
  }
  if (isPageIndex) {
    if (listIndex < list->getSize()) {
      return list->getContents(list->getPageIndex(listIndex)).unknown04;
    }
    return 0;
  }
  if (listIndex < list->getSize()) {
    return list->getContents(listIndex).unknown04;
  }
  return 0;
}

bool GfMenuZoneMapAdapter::ListConverter::isGroupMode() { return list->m_groupMode; }

} // namespace gf
