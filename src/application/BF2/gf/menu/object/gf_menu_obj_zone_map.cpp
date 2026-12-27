#include "gf/menu/object/gf_menu_obj_zone_map.h"

#include <string.h>

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_map.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_gmk_locator.h"
#include "gf/field/gf_gmk_locator_atlas.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_world_map_adapter.h"
#include "gf/menu/adapter/gf_menu_zone_map_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_map_info.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_zone_map_list.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "ui/ctrl/ui_ctrl_frame.h"
#include "ui/ctrl/ui_ctrl_object.h"
#include "ui/event/ui_event_data.h"
#include "ui/input/ui_input_layer.h"
#include "ui/input/ui_input_manager.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/plugin/ui_object_sync_plugin.h"
#include "ui/stream/ui_stream_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"

namespace gmo_zone_map {

const char *nd_lay_icon_node_tbl[8] = {"LAY_icon_mapjump", "LAY_icon_enemy", "LAY_icon_collect", "LAY_icon_kizuna", "LAY_icon_shop", "LAY_icon_quest", "LAY_icon_scenario", "LAY_icon_salvage"};
const char *nd_lay_icon_always = "LAY_icon_always";

} // namespace gmo_zone_map

namespace gf {

GfMenuObjZoneMap::GfMenuObjZoneMap(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(1.0f), unknown48(nullptr), unknown50(nullptr), unknown70(false), unknown98(nullptr), unknown3100(0),
      unknown3124(false), unknown3125(false), m_menuCallContext(nullptr), unknown3130(this), unknown33c0(false), unknown33c8(nullptr), unknown33d0(0) {
  unknown58.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
}

GfMenuObjZoneMap::~GfMenuObjZoneMap() {
  if (unknown58.size() != 0) {
    unknown58.destroy();
  }
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown98);
  mm::mtl::safeRelease(m_menuCallContext);
}

void GfMenuObjZoneMap::finalize() {
  ui::UIObjectAcc acc(unknown18);
  if (unknown70 && unknown74.length() != 0) {
    ui::UIStreamManager::get()->deleteImage(unknown74, acc.searchChild("LAY_floor"));
    unknown70 = false;
    unknown74.clear();
  }
  GfFieldGimmick::get()->m_gmkLocatorAtlas.dispose();
  GfMenuObject::finalize();
}

void GfMenuObjZoneMap::update() {
  unknown3130.unknown003();
  GfFieldGimmick::get()->m_gmkLocatorAtlas.update(0.0f);
  GfMenuObject::update();
}

void GfMenuObjZoneMap::setupMain(ui::UIObjectAcc &acc) { GfMenuWorldMapAdapter::createFromReference(acc.searchChild("TXT_areaindex"), 0, false); }

int GfMenuObjZoneMap::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 1, 0);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjZoneMap::setDispIconNode(ui::UIObjectAcc &acc, u32 node) {
  if (node == 0) {
    for (u32 i = 0; i < 8; i++) {
      ui::UIObjectAcc icon(acc.searchChild(gmo_zone_map::nd_lay_icon_node_tbl[i]));
      icon.setDisp(true);
    }
  } else {
    for (u32 i = 0; i < 8; i++) {
      ui::UIObjectAcc icon(acc.searchChild(gmo_zone_map::nd_lay_icon_node_tbl[i]));
      icon.setDisp(node - 1 == i);
    }
  }
}

void GfMenuObjZoneMap::sendEvent(u32 handle, u32 type, u32 param) { unknown163(handle, type, param); }

int GfMenuObjZoneMap::setFadeOut(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 2, 0);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjZoneMap::setDispMapCursor(ui::UIObjectAcc &acc, bool isDisp) {
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursor", isDisp);
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursorline_w", isDisp);
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursorline_h", isDisp);
}

void GfMenuObjZoneMap::setupMapSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 8; i++) {
    name.format("TXT_zonename_@%02d", i + 1);
    GfMenuZoneMapAdapter *adapter = GfMenuZoneMapAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, true, false);
    name.format("LAY_zonespot@%02d", i + 1);
    if (adapter != nullptr) {
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("IMG_sonestay_@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
  ui::UIObjectAcc arrow1(acc.searchChild("IMG_zonearrow@01"));
  arrow1.startAnimation("loop", false);
  ui::UIObjectAcc arrow2(acc.searchChild("IMG_zonearrow@02"));
  arrow2.startAnimation("loop", false);
}

void GfMenuObjZoneMap::refreshMapSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects, u32 map) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    u32 id = list->getContents(list->getPageIndex(i)).unknown00;
    name.format("IMG_zone_base_@%02d", i + 1);
    ui::UIObjectAcc base(acc.searchChild(name.c_str()));
    name.format("TXT_zonename@%02d", i + 1);
    ui::UIObjectAcc text(acc.searchChild(name.c_str()));
    if (id == map) {
      base.setImageIndex(1);
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_bl_index");
    } else {
      base.setImageIndex(0);
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_dr_index");
    }
  }
  bool isDispPrev = list->getPageIndex(0) != 0;
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_zonearrow@01", isDispPrev);
  bool isDispNext = false;
  if (list->getSize() != 0) {
    isDispNext = list->getPageIndex(objects->getSize() - 1) != list->getSize() - 1;
  }
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_zonearrow@02", isDispNext);
}

void GfMenuObjZoneMap::setupPointSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 8; i++) {
    name.format("TXT_pointname_@%02d", i + 1);
    GfMenuZoneMapAdapter *adapter = GfMenuZoneMapAdapter::createFromList(acc.searchChild(name.c_str()), 1, list, i, true, false);
    name.format("LAY_pointspot@%02d", i + 1);
    if (adapter != nullptr) {
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("IMG_pointstay_@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
  ui::UIObjectAcc arrow1(acc.searchChild("IMG_pointarrow@01"));
  arrow1.startAnimation("loop", false);
  ui::UIObjectAcc arrow2(acc.searchChild("IMG_pointarrow@02"));
  arrow2.startAnimation("loop", false);
}

void GfMenuObjZoneMap::refreshPointSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects, u32 point) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    u32 id = list->getContents(list->getPageIndex(i)).unknown00;
    name.format("IMG_point_base_@%02d", i + 1);
    ui::UIObjectAcc base(acc.searchChild(name.c_str()));
    name.format("TXT_pointname_@%02d", i + 1);
    ui::UIObjectAcc text(acc.searchChild(name.c_str()));
    if (id == point) {
      base.setImageIndex(1);
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_bl_index");
    } else {
      base.setImageIndex(0);
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_dr_index");
    }
    if (!isEnableJump(list->getContents(list->getPageIndex(i)))) {
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
    }
  }
  bool isDispPrev = list->getPageIndex(0) != 0;
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_pointarrow@01", isDispPrev);
  bool isDispNext = false;
  if (list->getSize() != 0) {
    isDispNext = list->getPageIndex(objects->getSize() - 1) != list->getSize() - 1;
  }
  GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_pointarrow@02", isDispNext);
}

bool GfMenuObjZoneMap::isEnableJump(const MenuZoneMapInfo &info) {
  u32 worldMap = GfMenuReference::getReferenceWorldMapID();
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_MAPLIST);
  u32 allOffCondition = Bdat::getVal(bdat, "st_allOFF_cndID", worldMap).valueU16;
  u16 offCondition = Bdat::getVal(bdat, "st_OFF_cndID", worldMap).valueU16;
  if (allOffCondition != 0 && GfGameCond::isGameCond(allOffCondition)) {
    return false;
  }
  if (offCondition != 0 && GfGameCond::isGameCond(offCondition)) {
    return false;
  }
  if (info.unknown08 != 0 && GfGameCond::isGameCond(info.unknown08)) {
    return false;
  }
  return true;
}

bool GfMenuObjZoneMap::setupMapList(GfMenuZoneMapList *list) {
  const char *mapName = GfDataMap::getMapResourceNameByMapID(GfMenuReference::getReferenceWorldMapID());
  list->clear();
  u8 *group = GfDataBdat::getFP(BDAT_MNU_MAP_GROUP);
  int top = Bdat::getIdTop(group);
  for (u32 i = 0; i < Bdat::getIdCount(group); i++) {
    const char *includeMap = Bdat::getVal(group, "include_map", top + i).valueString;
    if (includeMap != nullptr && strcmp(mapName, includeMap) == 0) {
      MenuZoneMapInfo info;
      info.unknown00 = top + i;
      list->addContents(info);
    }
  }
  u32 size = list->getSize();
  if (size == 0) {
    u8 *mapInfo = GfDataBdat::getFP(BDAT_MNU_MAP_INFO);
    int infoTop = Bdat::getIdTop(mapInfo);
    for (u32 i = 0; i < Bdat::getIdCount(mapInfo); i++) {
      const char *levelName = Bdat::getVal(mapInfo, "level_name", infoTop + i).valueString;
      if (levelName != nullptr && strncmp(mapName, levelName, 5) == 0) {
        MenuZoneMapInfo info;
        info.unknown00 = infoTop + i;
        list->addContents(info);
      }
    }
  }
  return size != 0;
}

void GfMenuObjZoneMap::setupZoneMap(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects, bool) {
  for (u32 i = 0; i < list->getSize(); i++) {
    mm::mtl::FixStr<32> name;
    name.format("LAY_zonespot@%02d", i + 1);
    u32 object = acc.searchChild(name.c_str());
    if (object != 0) {
      objects->addObject(object);
    }
    if (i + 1 >= 8) {
      break;
    }
  }
  ui::UIObjectAcc cursor(acc.searchChild("IMG_cursor"));
  cursor.startAnimation("loop", false);
  ui::UIObjectSyncPlugin *plugin = ui::UIObjectSyncPlugin::create(acc.searchChild("IMG_cursorline_w"));
  plugin->setTargetObject(acc.searchChild("IMG_cursor"));
  plugin->setTargetFlag(ui::UIObjectSyncPlugin::TARGET_POS_CENTER);
  mm::mtl::safeRelease(plugin);
  plugin = ui::UIObjectSyncPlugin::create(acc.searchChild("IMG_cursorline_h"));
  plugin->setTargetObject(acc.searchChild("IMG_cursor"));
  plugin->setTargetFlag(ui::UIObjectSyncPlugin::TARGET_POS_CENTER);
  mm::mtl::safeRelease(plugin);
}

// Drops the queued steps and queues the deletion of the map texture, for clearTex and loadTex. A macro: loadTex calling clearTex gives 152 instructions against the game's 164, because the inlined
// clearTex pushes its first two steps without the bounds check of the second one.
// Inferred macro name; macros leave no trace in the binary.
#define GF_ZONE_MAP_QUEUE_TEX_DELETE()                                                                                                                                                                 \
  do {                                                                                                                                                                                                 \
    unknown3130.unknown005();                                                                                                                                                                          \
    unknown3130.unknown002(&GfMenuObjZoneMap::seqTexDelete);                                                                                                                                           \
    unknown3130.unknown002(&GfMenuObjZoneMap::seqTexDeleteWait);                                                                                                                                       \
  } while (0)

void GfMenuObjZoneMap::clearTex() { GF_ZONE_MAP_QUEUE_TEX_DELETE(); }

void GfMenuObjZoneMap::setupPoint(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects) {
  objects->clear();
  for (u32 i = 0; i < list->getSize(); i++) {
    mm::mtl::FixStr<32> name;
    name.format("LAY_pointspot@%02d", i + 1);
    u32 object = acc.searchChild(name.c_str());
    if (object != 0) {
      objects->addObject(object);
    }
    if (i + 1 >= 8) {
      break;
    }
  }
}

void GfMenuObjZoneMap::setupHelp(ui::UIObjectAcc &acc) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 12; i++) {
    name.format("IMG_hp_zoneicon@%02d", i + 1);
    ui::UIObjectAcc icon(acc.searchChild(name.c_str()));
    icon.setImageIndex(i);
  }
}

bool GfMenuObjZoneMap::chkFloor(u32, u32) { return true; }

u32 GfMenuObjZoneMap::setupIconTableSub(ui::UIObjectAcc &acc, mm::mtl::FixedVector<u32, 256> &icons, u32 type, mm::Pnt<s16> pos, mm::Vec2) {
  // Inferred role: image index of the icon of each type; original name unknown.
  static const u32 unknown002[12] = {11, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  if (icons.size() == icons.capacity()) {
    return 0;
  }
  const char *name = getIconNodeName(type);
  ui::UIObjectAcc layout(acc.searchChild("LAY_icon"));
  u32 handle = ui::UIObjectAcc(layout.searchChild("IMG_zoneicon")).duplicate(layout.searchChild(name));
  ui::UIObjectAcc icon(handle);
  if (icon.isValid()) {
    icon.setDisp(true);
    icon.setPosCenter(pos);
    icon.setImageIndex(unknown002[type]);
    icons.push_back(handle);
    if (type == 1) {
      icon.setMulColor("yellow");
    }
  }
  return handle;
}

const char *GfMenuObjZoneMap::getIconNodeName(u32 type) {
  switch (type) {
  case 0:
    return gmo_zone_map::nd_lay_icon_node_tbl[0];
  case 5:
    return gmo_zone_map::nd_lay_icon_node_tbl[5];
  case 6:
    return gmo_zone_map::nd_lay_icon_node_tbl[6];
  case 7:
    return gmo_zone_map::nd_lay_icon_node_tbl[7];
  case 9:
    return gmo_zone_map::nd_lay_icon_node_tbl[9];
  case 10:
    return gmo_zone_map::nd_lay_icon_node_tbl[10];
  case 11:
    return gmo_zone_map::nd_lay_icon_node_tbl[11];
  default:
    return gmo_zone_map::nd_lay_icon_always;
  }
}

void GfMenuObjZoneMap::closeIconTable(ui::UIObjectAcc &, mm::mtl::FixedArray<mm::mtl::FixedVector<u32, 256>, 12> &icons) {
  for (mm::mtl::FixedVector<u32, 256> *floor = icons.begin(); floor != icons.end(); ++floor) {
    for (u32 *it = floor->begin(); it != floor->end(); ++it) {
      ui::UIObjectAcc icon(*it);
      if (icon.isValid() && !icon.isTerm()) {
        icon.setTerm();
      }
    }
    floor->clear();
  }
}

u32 GfMenuObjZoneMap::getFloor() {
  if (!unknown28->m_groupMode) {
    return unknown28->getContents(unknown28->getIndex(false)).unknown00;
  }
  u16 image = unknown48->getContents(unknown48->getIndex(false)).unknown00;
  return Bdat::getVal(unknown33c8, "menuMapImage", image).valueU16;
}

void GfMenuObjZoneMap::loadTex() {
  if (unknown33d0 != getFloor()) {
    unknown33d0 = getFloor();
    GF_ZONE_MAP_QUEUE_TEX_DELETE();
    bool (GfMenuObjZoneMap::*const steps[])() = {
        &GfMenuObjZoneMap::seqTexLoad, &GfMenuObjZoneMap::seqTexLoadWait, &GfMenuObjZoneMap::seqTexDraw, &GfMenuObjZoneMap::seqGimik, &GfMenuObjZoneMap::seqNext};
    for (u32 i = 0; i < 5; i++) {
      unknown3130.unknown002(steps[i]);
    }
  }
}

bool GfMenuObjZoneMap::seqNext() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  GfMenuObjUtil::CtrlParam param;
  param.unknown005(1, 0.15f);
  param.unknown04 = 1;
  GfMenuObjUtil::startCtrl(main.searchChild("LAY_floor"), param, nullptr);
  {
    ui::UIInputPointer::SelectionSetup selection;
    selection.unknown10 = unknown98;
    selection.unknown08 = 0x100010;
    ui::UIObjectAcc(main.searchChild("IMG_frame")).getRect(selection.unknown00, 2);
    GfMenuObject::setupPointerSelection(main.searchChild("LAY_zonemap"), selection);
  }
  ui::UICtrlFrame::Setting setting;
  setting.unknown08 = unknown74.c_str();
  setting.unknown00 = "IMG_frame";
  setting.unknown10 = "IMG_cursor";
  setting.unknown20 = 0xc;
  setting.unknown2c = 0.2f;
  setting.unknown24 = 0.2f;
  setting.unknown38 = unknown98;
  setting.unknown18 = "LAY_icon";
  unknown38 = ui::UICtrlFrame::create(main.searchChild("LAY_frame"), setting);
  if (unknown38 != nullptr) {
    unknown38->setupEventHanding(main.searchChild("LAY_zonemap"), 3);
    unknown163(main.searchChild("LAY_zonemap"), 0x101, unknown48->getIndex(false));
  }
  return true;
}

bool GfMenuObjZoneMap::seqTexDelete() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  if (unknown70) {
    GfMenuObjUtil::setChildDisp(main.unknown10, unknown74.c_str(), false);
    unknown98->clear();
    closeIconTable(main, unknown0a0);
    ui::UIStreamManager::get()->deleteImage(unknown74, main.searchChild("LAY_floor"));
    GfFieldGimmick::get()->m_gmkLocatorAtlas.dispose();
    mm::mtl::safeRelease(unknown38);
    unknown70 = false;
  }
  ui::UIObjectAcc(main.searchChild("LAY_floor")).setDisp(false);
  GfMenuObjUtil::setChildDisp(main.unknown10, "IMG_cursor", false);
  GfMenuObjUtil::setChildDisp(main.unknown10, "IMG_cursorline_w", false);
  GfMenuObjUtil::setChildDisp(main.unknown10, "IMG_cursorline_h", false);
  return true;
}

bool GfMenuObjZoneMap::seqTexDeleteWait() { return true; }

bool GfMenuObjZoneMap::seqTexLoad() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  GfDataMap::getMapResourceNameByMapID(GfMenuReference::getReferenceWorldMapID());
  u32 floor = unknown33d0;
  const char *level = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_MAP_INFO), "level_name", floor).valueString;
  mm::mtl::FixStr<32> path;
  path.format("%s_map", level);
  mm::mtl::FixStr<32> name;
  name.format("%s%d", "IMG_floor", floor);
  ui::UIStreamManager::get()->createImage(name, main.searchChild("LAY_floor"), path.c_str(), 0);
  unknown70 = true;
  unknown74 = name;
  return true;
}

bool GfMenuObjZoneMap::seqTexLoadWait() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  ui::UIObjectAcc floor(main.searchChild("LAY_floor"));
  return !floor.isStreaming();
}

void GfMenuObjZoneMap::getFloorAABB(u32 map, u32 floor, mm::Aabb &aabb, mm::Pnt<s16> &center) {
  int index = GfMenuMapInfo::getMapInfoIndex(GfDataMap::getMapResourceNameByMapID(map));
  if (index != -1) {
    GfMenuMapInfo::MapAreaInfo area;
    if (GfMenuMapInfo::getMapAreaFromName(index, Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_MAP_INFO), "level_name", floor).valueString, area)) {
      mm::Vec3 min;
      min.x = area.unknown20;
      min.y = area.unknown24;
      min.z = area.unknown28;
      mm::Vec3 max;
      max.x = area.unknown2c;
      max.y = area.unknown30;
      max.z = area.unknown34;
      aabb.set(min, max);
      center.x = static_cast<s16>((min.x + max.x) * 0.5f);
      center.y = static_cast<s16>((min.z + max.z) * 0.5f);
    }
  }
}

void GfMenuObjZoneMap::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObjOperationInfo::add(handle, acc.searchChild("LAY_zonemap"), 0, 0);
    setupMain(acc);
    setFadeIn(handle);
    GfMenuObject::enableInput(handle);
    break;
  case 3:
    if (event.unknown08 == 2) {
      GfMenuObjOperationInfo::remove(handle, acc.searchChild("LAY_zonemap"), 0, 0);
      acc.setDisp(false);
      acc.setTerm();
    }
    break;
  case 8:
    if (event.unknown0c == 9) {
      m_menuObjZoneMap->unknown3100++;
      if (m_menuObjZoneMap->unknown3100 > 8) {
        m_menuObjZoneMap->unknown3100 = 0;
      }
      setDispIconNode(acc, m_menuObjZoneMap->unknown3100);
    } else if (event.unknown0c == 10) {
      unknown158(acc.searchChild("LAY_helpmenu"), GfMenuTypes::unknown003_260, 0, 0.0f);
    }
    break;
  case 0x21:
    acc.setDisp(true);
    break;
  case 0x22:
    setFadeOut(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjZoneMap::HelpListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupHelp(acc);
    m_menuObjZoneMap->unknown3125 = false;
    acc.setDisp(false);
    break;
  case GfMenuTypes::unknown003_260:
    if (!m_menuObjZoneMap->unknown3125) {
      int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 1, 0);
      GfMenuObject::hookCtrlEvent(handle, ctrl);
      m_menuObjZoneMap->unknown3125 = true;
    } else {
      int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 2, 0);
      GfMenuObject::hookCtrlEvent(handle, ctrl);
      m_menuObjZoneMap->unknown3125 = false;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjZoneMap::ZoneMapListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjZoneMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    m_menuObjZoneMap->unknown33c0 = setupMapList(m_menuObjZoneMap->unknown28);
    m_menuObjZoneMap->unknown28->setGroupMode(m_menuObjZoneMap->unknown33c0);
    setupZoneMap(owner, m_menuObjZoneMap->unknown28, m_menuObjZoneMap->unknown30, false);
    GfMenuObject::setupInputSelection(handle, -1, m_menuObjZoneMap->unknown30->getSize());
    GfMenuObject::disableInput(handle);
    GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursor", false);
    GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursorline_w", false);
    GfMenuObjUtil::setChildDisp(acc.unknown10, "IMG_cursorline_h", false);
    unknown0c = 0;
    return;
  case 6: {
    u32 index = event.unknown08;
    if (static_cast<int>(index) >= 0) {
      // The result is unused, but the game keeps the bounds asserts of the access (0x71004ef758).
      m_menuObjZoneMap->unknown48->getContents(index);
      sendEvent(owner.searchChild("LAY_point_sellect"), GfMenuTypes::unknown003_257, index);
      return;
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 9:
      m_menuObjZoneMap->unknown40 += 0.25f;
      if (m_menuObjZoneMap->unknown40 > 2.0f) {
        m_menuObjZoneMap->unknown40 = 2.0f;
      }
      GfMenuObject::changePointerRegionScale(acc.unknown10, m_menuObjZoneMap->unknown40);
      break;
    case 10:
      m_menuObjZoneMap->unknown40 -= 0.25f;
      if (m_menuObjZoneMap->unknown40 < 1.0f) {
        m_menuObjZoneMap->unknown40 = 1.0f;
      }
      GfMenuObject::changePointerRegionScale(acc.unknown10, m_menuObjZoneMap->unknown40);
      break;
    }
    return;
  case 10: {
    ui::UIObjectAcc cursor(acc.unknown10, "IMG_cursor");
    s16 x;
    s16 y;
    unknown191(event, x, y);
    if (m_menuObjZoneMap->unknown38 != nullptr) {
      // The game reads both from 0x0c (0x71004ef850-0x71004ef864) and the sender below writes 1.0f there (0x71004efb14), so immediate is false for that event.
      f32 scale = event.unknown0c_f32;
      bool immediate = event.unknown0c_u16 == 1;
      m_menuObjZoneMap->unknown38->movePoint(mm::Pnt<s16>(x, y), immediate);
      m_menuObjZoneMap->unknown38->setScale(scale, true);
    } else {
      cursor.setPosCenter(mm::Pnt<s16>(x, y));
    }
    return;
  }
  case 0x101: {
    u32 index = event.unknown08;
    const MenuZoneMapInfo &info = m_menuObjZoneMap->unknown48->getContents(index);
    if (m_menuObjZoneMap->unknown0a0[info.unknown0c].size() != 0) {
      u32 object = m_menuObjZoneMap->unknown0a0[info.unknown0c][m_menuObjZoneMap->unknown48->getContents(index).unknown10];
      if (object != 0) {
        mm::Pnt<s16> pos;
        ui::UIObjectAcc(object).getPosCenter(pos);
        // GfMenuObject::changePointerPos and UIInputManager::changePointerPos written out: the event is sent only when the pointer exists, and the call gives 338 instructions against 353.
        u32 input = ui::UIInputManager::get()->searchInputHandle(handle);
        if (input != 0) {
          ui::UIInputLayer *layer = ui::UIInputManager::get()->getInputLayer(input);
          if (layer != nullptr) {
            ui::UIInputPointer *pointer = layer->castUIInputPointer();
            if (pointer != nullptr) {
              pointer->changePointerPos(pos);
              ui::EventData move;
              move.unknown00 = 10;
              move.unknown08_u16 = pos.x;
              move.unknown0a = pos.y;
              move.unknown0c_f32 = 1.0f;
              ui::UIManager::get()->requestObjectEvent(handle, move, 0.0f);
            }
          }
        }
      }
    }
    return;
  }
  case 0x102:
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursor", true);
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursorline_w", true);
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursorline_h", true);
    GfMenuObject::enableInput(handle);
    break;
  case 0x103:
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursor", false);
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursorline_w", false);
    GfMenuObjUtil::setChildDisp(owner.unknown10, "IMG_cursorline_h", false);
    GfMenuObject::disableInput(handle);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjZoneMap::MapSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjZoneMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMapSelect(acc, m_menuObjZoneMap->unknown28);
    GfMenuObject::setupInputSelection(handle, 0, m_menuObjZoneMap->unknown28->getSize());
    GfMenuObject::enableInput(handle);
    return;
  case 6: {
    u32 index = event.unknown08;
    if (m_menuObjZoneMap->unknown28->getSize() != 0) {
      m_menuObjZoneMap->unknown28->setIndex(index);
      u32 map = m_menuObjZoneMap->unknown28->getContents(index).unknown00;
      refreshMapSelect(acc, m_menuObjZoneMap->unknown28, m_menuObjZoneMap->unknown30, map);
      return;
    }
    break;
  }
  case 8:
    if (event.unknown0c == 1) {
      if (m_menuObjZoneMap->unknown28->getSize() != 0) {
        u8 *bdat = m_menuObjZoneMap->unknown33c8;
        u32 top = Bdat::getIdTop(bdat);
        u32 count = Bdat::getIdCount(bdat);
        m_menuObjZoneMap->unknown48->clear();
        for (u32 i = 0; i < count; i++) {
          Bdat::uVal group = Bdat::getVal(bdat, "menuGroup", top + i);
          if (Bdat::getVal(bdat, "MAPJUMPID", top + i).valueU16 != 0) {
            if (group.valueU16 == m_menuObjZoneMap->unknown28->getContents(m_menuObjZoneMap->unknown28->getIndex(false)).unknown00) {
              MenuZoneMapInfo info;
              info.unknown00 = top + i;
              info.unknown04 = Bdat::getVal(bdat, "MSGID", top + i).valueU16;
              m_menuObjZoneMap->unknown48->addContents(info);
            }
          }
        }
        if (m_menuObjZoneMap->unknown58.size() != 0) {
          m_menuObjZoneMap->unknown58.destroy();
          m_menuObjZoneMap->unknown58.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
        }
        if (m_menuObjZoneMap->unknown48->getSize() != 0) {
          m_menuObjZoneMap->unknown58.reserve(m_menuObjZoneMap->unknown48->getSize());
          m_menuObjZoneMap->unknown58.fill(MapJumpInfo());
        }
        unknown164(owner.searchChild("LAY_zonemap"), GfMenuTypes::unknown003_258);
        unknown163(owner.searchChild("LAY_point_sellect"), GfMenuTypes::unknown003_258, 0);
        unknown163(handle, GfMenuTypes::unknown003_259, 0);
      }
    } else if (event.unknown0c == 2) {
      unknown164(owner.searchChild("LAY_main"), GfMenuTypes::unknown003_34);
      GfMenuObject::disableInput(owner.searchChild("LAY_zonemap"));
      GfMenuObject::disableInput(owner.searchChild("LAY_point_sellect"));
      GfMenuObject::disableInput(owner.searchChild("LAY_helpmenu"));
      GfMenuObject::disableInput(handle);
    }
    return;
  case GfMenuTypes::unknown003_258:
    acc.setDisp(true);
    GfMenuObject::enableInput(handle);
    break;
  case GfMenuTypes::unknown003_259:
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: GfMenuObjZoneMap::PointSelectListener::reciveEvent (0x71004f08d8). Same helper and argument order as in GfMenuObjBlKizunaRing, where the forms tried are listed.
static bool isDecideEventOfCall(u32 flag, u32 param, u32 call) { return flag == 0 && call == param; }

void GfMenuObjZoneMap::PointSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjZoneMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupPointSelect(acc, m_menuObjZoneMap->unknown48);
    GfMenuObject::disableInput(handle);
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      m_menuObjZoneMap->unknown48->setIndex(index);
      m_menuObjZoneMap->unknown48->getIndex(true);
      u32 point = m_menuObjZoneMap->unknown48->getContents(index).unknown00;
      refreshPointSelect(acc, m_menuObjZoneMap->unknown48, m_menuObjZoneMap->unknown50, point);
      m_menuObjZoneMap->loadTex();
      if (m_menuObjZoneMap->unknown3130.unknown00.empty()) {
        unknown163(owner.searchChild("LAY_zonemap"), 0x101, index);
      }
    }
    return;
  }
  case 8:
    if (event.unknown0c == 1) {
      if (isEnableJump(m_menuObjZoneMap->unknown48->getContents(m_menuObjZoneMap->unknown48->getIndex(false)))) {
        GfMenuObjCommonText::open(m_menuObjZoneMap->m_menuCallContext, 0x3d, 0);
        GfMenuObject::setCallContextEventHandler(m_menuObjZoneMap->m_menuCallContext, acc.unknown10);
      }
    } else if (event.unknown0c == 2) {
      m_menuObjZoneMap->clearTex();
      m_menuObjZoneMap->unknown33d0 = 0;
      unknown164(owner.searchChild("LAY_zonemap"), 0x103);
      unknown163(owner.searchChild("LAY_zone_sellect"), 0x102, 0);
      unknown163(handle, 0x103, 0);
    }
    return;
  case 0x41:
    if (isDecideEventOfCall(event.unknown10, event.unknown08, m_menuObjZoneMap->m_menuCallContext->unknown0c)) {
      u32 point = m_menuObjZoneMap->unknown48->getContents(m_menuObjZoneMap->unknown48->getIndex(false)).unknown00;
      u32 jump = Bdat::getVal(m_menuObjZoneMap->unknown33c8, "MAPJUMPID", point).valueU16;
      GfPlayFactory::createSkipTravel(jump);
      GfMenuObjUtil::playSE(0x17);
      GfMenuObject::closeFSLayer(owner.unknown10, false, true);
    }
    return;
  case 0x102:
    acc.setDisp(true);
    setupPoint(acc, m_menuObjZoneMap->unknown48, m_menuObjZoneMap->unknown50);
    GfMenuObject::setupInputSelection(handle, 0, m_menuObjZoneMap->unknown48->getSize());
    GfMenuObject::enableInput(handle);
    break;
  case 0x103:
    GfMenuObject::setupInputSelection(handle, -1, 0);
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjZoneMap::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 173 as in the original file: it is the line argument of operator new.
#line 173
  unknown173(main, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this));
  attachExternalCall(0x6c, main);
  u32 zoneMap = acc.searchChild("LAY_zonemap");
// __LINE__ must be 179 as in the original file: it is the line argument of operator new.
#line 179
  unknown173(zoneMap, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ZoneMapListener(this));
  u32 mapSelect = acc.searchChild("LAY_zone_sellect");
// __LINE__ must be 183 as in the original file: it is the line argument of operator new.
#line 183
  unknown173(mapSelect, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MapSelectListener(this));
  u32 pointSelect = acc.searchChild("LAY_point_sellect");
// __LINE__ must be 187 as in the original file: it is the line argument of operator new.
#line 187
  unknown173(pointSelect, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PointSelectListener(this));
  u32 help = acc.searchChild("LAY_helpmenu");
// __LINE__ must be 191 as in the original file: it is the line argument of operator new.
#line 191
  unknown173(help, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) HelpListener(this));
  unknown28 = GfMenuZoneMapList::create();
  ui::UIListInfoBase::SetupParam mapParam;
  mapParam.unknown08 = 8;
  unknown28->setup(getAllocator(ALLOCATOR_UNKNOWN_0), mapParam);
  ui::UISelectObjList::CreateParam mapObjectParam;
  mapObjectParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown30 = ui::UISelectObjList::create(mapObjectParam);
  unknown48 = GfMenuZoneMapList::create();
  ui::UIListInfoBase::SetupParam pointParam;
  pointParam.unknown08 = 8;
  unknown48->setup(getAllocator(ALLOCATOR_UNKNOWN_0), pointParam);
  ui::UISelectObjList::CreateParam pointObjectParam;
  pointObjectParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown50 = ui::UISelectObjList::create(pointObjectParam);
  ui::UISelectObjList::CreateParam helpObjectParam;
  helpObjectParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown98 = ui::UISelectObjList::create(helpObjectParam);
  m_menuCallContext = GfMenuCallContext::create();
  u32 map = GfMenuReference::getReferenceWorldMapID();
  if (map != 0) {
    int gmkSetId = gmk::GmkManager::get()->findFirstBdatId_RSC_GmkSetList(map);
    if (gmkSetId != 0) {
      const char *sheetName = gmk::GmkManager::get()->getSheetnameByType(gmkSetId, gmk::GMK_TYPE_LANDMARK);
      if (sheetName != nullptr) {
        unknown33c8 = Bdat::getFP(sheetName);
        GfMenuObject::initialize();
      }
    }
  }
}

bool GfMenuObjZoneMap::seqTexDraw() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  mm::mtl::FixStr<32> name = unknown74;
  ui::UIObjectAcc floor(main.searchDuplicatedChild(name.c_str(), 0));
  if (floor.isValid()) {
    ui::UIObjectAcc zonemap(main.searchChild("LAY_zonemap"));
    mm::Rect<s16> frame;
    zonemap.getLayoutRect("zmap_frame", frame);
    mm::Rect<s16> rect;
    floor.getRect(rect, ui::UIObjectAcc::RECT_GLOBAL | ui::UIObjectAcc::RECT_SCALED);
    mm::Pnt<s16> center;
    center.x = frame.x + frame.width / 2;
    center.y = frame.y + frame.height / 2;
    floor.setPosCenter(center);
    unknown3104 = center;
    mm::Vec2 scale(frame.width, frame.height);
    scale.x /= rect.width;
    scale.y /= rect.height;
    if (scale.x < scale.y) {
      scale.y = scale.x;
    } else {
      scale.x = scale.y;
    }
    if (scale.y > 3.0f) {
      scale = mm::Vec2(3.0f, 3.0f);
    }
    floor.setScale(scale);
    unknown3110 = scale;
    floor.setRot(3.1415927f);
    u32 map = GfMenuReference::getReferenceWorldMapID();
    u32 level = getFloor();
    mm::Aabb area;
    getFloorAABB(map, level, area, unknown3120);
    GfGmkLocatorAtlas::CreateInfo info;
    info.unknown00 = map;
    info.unknown04 = level;
    info.unknown10.min = area.min;
    info.unknown10.max = area.max;
    GfFieldGimmick::get()->m_gmkLocatorAtlas.create(info);
    unknown3124 = false;
    if (GfGameManager::getMapID() == map) {
      const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
      unknown3124 = area.unknown011(position);
    }
  }
  return true;
}

void GfMenuObjZoneMap::setupIconTable(ui::UIObjectAcc &acc, mm::mtl::FixedArray<mm::mtl::FixedVector<u32, 256>, 12> &icons, GfMenuZoneMapList *, mm::Pnt<s16> origin, mm::Vec2 scale,
                                      mm::Pnt<s16> center, bool isPlayer) {
  const GfGmkLocatorAtlas &atlas = GfFieldGimmick::get()->m_gmkLocatorAtlas;
  if (atlas.m_createInfo.unknown00 > 0) {
    u32 count = atlas.unknown410.size();
    for (u32 i = 0; i != count; i++) {
      const GfGmkLocators &locators = atlas.unknown410[i];
      for (const GfGmkLocator &locator : locators.unknown00) {
        const gmk::AGmkBase *gimmick = locator.getBindedGmk();
        if (gimmick == nullptr) {
          continue;
        }
        gmk::GmkType type = gimmick->getGmkType();
        u8 *bdat = gimmick->getBindedBdatFp();
        int id = gimmick->m_createInfo.unknown18;
        u32 iconType = 6;
        u32 mapIconType = 0;
        switch (type) {
        case gmk::GMK_TYPE_LANDMARK:
          switch (Bdat::getVal(bdat, "category", id).valueU8) {
          case 0:
          case 1:
            break;
          default:
            mapIconType = 3;
            break;
          }
          [[clang::fallthrough]];
        case gmk::GMK_TYPE_MAP_JUMP:
          iconType = mapIconType;
          if (unknown28->m_groupMode) {
            u16 group = Bdat::getVal(bdat, "menuGroup", id).valueU16;
            if (group != unknown28->getContents(unknown28->getIndex(false)).unknown00) {
              continue;
            }
          }
          break;
        case gmk::GMK_TYPE_COLLECTION:
          break;
        case gmk::GMK_TYPE_SALVAGE:
          iconType = 11;
          break;
        case gmk::GMK_TYPE_KIZUNA_TALK:
          iconType = 7;
          break;
        default:
          if (!GfGmkLocator::isShop(*gimmick)) {
            continue;
          }
          iconType = 8;
          break;
        }
        u32 posNum = locator.getPosNum();
        for (u32 j = 0; j < posNum; j++) {
          const mm::Vec3 *position = locator.getPos(j);
          mm::Vec2 offset(position->x - center.x, position->z - center.y);
          offset = offset + offset;
          mm::Vec2 ratio(scale);
          mm::Pnt<s16> pos;
          pos.x = static_cast<s16>(ratio.x * offset.x) + origin.x;
          pos.y = origin.y + static_cast<s16>(ratio.y * offset.y);
          setupIconTableSub(acc, icons[iconType], iconType, pos, scale);
        }
      }
    }
    u32 map = GfMenuReference::getReferenceWorldMapID();
    for (u32 kind = 2; kind != 5; kind++) {
      u32 iconType = kind == 2 ? 10 : 9;
      const mm::mtl::Vector<GfMenuMapInfo::MiniIcon> *list;
      if (GfMenuMapInfo::getMiniIconList(kind, &list) && list->size() != 0) {
        for (u32 i = 0; i < list->size(); i++) {
          const GfMenuMapInfo::MiniIcon &icon = (*list)[i];
          if (icon.unknown04 == map) {
            mm::Pnt<s16> pos;
            f32 x = (icon.unknown10.x - center.x) * 2.0f;
            pos.x = origin.x + static_cast<s16>(scale.x * x);
            f32 y = (icon.unknown10.z - center.y) * 2.0f;
            pos.y = origin.y + static_cast<s16>(scale.y * y);
            setupIconTableSub(acc, icons[iconType], iconType, pos, scale);
          }
        }
      }
    }
    if (isPlayer) {
      const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
      mm::Pnt<s16> pos;
      f32 x = (position.x - center.x) * 2.0f;
      pos.x = origin.x + static_cast<s16>(scale.x * x);
      f32 y = (position.z - center.y) * 2.0f;
      pos.y = origin.y + static_cast<s16>(scale.y * y);
      setupIconTableSub(acc, icons[1], 1, pos, scale);
    }
  }
}

bool GfMenuObjZoneMap::seqGimik() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  if (GfFieldGimmick::get()->m_gmkLocatorAtlas.m_createInfo.unknown00 <= 0 || !(nullptr == GfFieldGimmick::get()->m_gmkLocatorAtlas.unknown438)) {
    return false;
  }
  setupIconTable(main, unknown0a0, unknown28, unknown3104, unknown3110, unknown3120, unknown3124);
  for (u32 node = 0; node < 12; node++) {
    for (u32 i = 0; i < unknown0a0[node].size(); i++) {
      unknown98->addObject(unknown0a0[node][i]);
    }
  }
  for (u32 i = 0; i < unknown58.size(); i++) {
    for (u32 j = 0; j < unknown98->getSize(); j++) {
      unknown58[i].unknown04 = -1;
      if (unknown58[i].unknown00 == unknown98->getObject(j)) {
        unknown58[i].unknown04 = j;
        break;
      }
    }
  }
  unknown3100 = 1;
  setDispIconNode(main, 1);
  return true;
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjZoneMap>(const mm::mtl::Delegate<bool()> *);
