#include "gf/menu/object/gf_menu_obj_world_map.h"

#include <string.h>

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_field_skill.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_gmk_locator.h"
#include "gf/field/gf_gmk_locator_atlas.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/adapter/gf_menu_field_skill_adapter.h"
#include "gf/menu/adapter/gf_menu_world_map_adapter.h"
#include "gf/menu/adapter/gf_menu_zone_map_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_flag.h"
#include "gf/menu/gf_menu_location.h"
#include "gf/menu/gf_menu_map_info.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_sound_manager.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_field_skill_list.h"
#include "gf/menu/list/gf_menu_id_list.h"
#include "gf/menu/list/gf_menu_zone_map_list.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_form.h"
#include "gmk/gmk_kizuna_talk.h"
#include "gmk/gmk_landmark.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/ctrl/ui_ctrl_frame.h"
#include "ui/event/ui_event_data.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/stream/ui_stream_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gmk {
class GmkSet;
} // namespace gmk

namespace gf {

enum {
  FLAG_UNKNOWN_51161 = 0xc7d9, // Inferred role: first landmark found flag, as in GmkLandmark::getGameFlagId; original name unknown.
};

// Game symbol _ZN2gf20nd_lay_icon_node_tblE.
const char *nd_lay_icon_node_tbl[10] = {
    "LAY_icon_mapjump", "LAY_icon_area", "LAY_icon_collect", "LAY_icon_kizuna", "LAY_icon_salvage", "LAY_icon_shop", "LAY_icon_scenario", "LAY_icon_quest", "LAY_icon_field_skill", "LAY_icon_player"};

GfMenuObjWorldMap::GfMenuObjWorldMap(u32 handle)
    : GfMenuObject(handle), m_menuIDList(nullptr), unknown30(nullptr), unknown38(true), unknown40(nullptr), unknown48(nullptr), unknown50(this), unknown2e0(nullptr), unknown2e8(1.0f),
      unknown2f0(nullptr), unknown2f8(nullptr), unknown318(0), unknown320(nullptr), unknown328(nullptr), m_menuFieldSkillList(nullptr), unknown690(false), unknown6b8(nullptr), unknown6c0(),
      unknown2f10(0), unknown2f60(false), unknown2f61(false), m_menuCallContext(nullptr), unknown2f70(false), unknown2f78(nullptr), unknown2f80(0), unknown2f84(0), unknown2f88(nullptr),
      unknown2f90(nullptr) {
  unknown300.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
}

GfMenuObjWorldMap::~GfMenuObjWorldMap() {
  mm::mtl::safeRelease(m_menuIDList);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown2e0);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown2e0);
  mm::mtl::safeRelease(unknown2f0);
  mm::mtl::safeRelease(unknown2f8);
  if (unknown300.size() != 0) {
    unknown300.destroy();
  }
  mm::mtl::safeRelease(m_menuFieldSkillList);
  mm::mtl::safeRelease(unknown328);
  mm::mtl::safeRelease(unknown320);
  mm::mtl::safeRelease(unknown6b8);
  mm::mtl::safeRelease(m_menuCallContext);
  mm::mtl::safeRelease(unknown2f88);
  mm::mtl::safeRelease(unknown2f90);
}

void GfMenuObjWorldMap::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 272 as in the original file: it is the line argument of operator new.
#line 272
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  unknown173(main, mainListener);
  u32 world = acc.searchChild("LAY_world");
// __LINE__ must be 277 as in the original file: it is the line argument of operator new.
#line 277
  WorldListener *worldListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) WorldListener(this);
  unknown173(world, worldListener);
  u32 worldMap = acc.searchChild("LAY_worldmap");
// __LINE__ must be 281 as in the original file: it is the line argument of operator new.
#line 281
  WorldMapListener *worldMapListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) WorldMapListener(this);
  unknown173(worldMap, worldMapListener);
  u32 mapSelect = acc.searchChild("LAY_map_sellect");
// __LINE__ must be 285 as in the original file: it is the line argument of operator new.
#line 285
  MapSelectListener *mapSelectListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MapSelectListener(this);
  unknown173(mapSelect, mapSelectListener);
  setFSInputObject(0, mapSelect);
  u32 zoneSelect = acc.searchChild("LAY_zone_sellect");
// __LINE__ must be 290 as in the original file: it is the line argument of operator new.
#line 290
  ZoneSelectListener *zoneSelectListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ZoneSelectListener(this);
  unknown173(zoneSelect, zoneSelectListener);
  setFSInputObject(1, zoneSelect);
  u32 pointSelect = acc.searchChild("LAY_point_sellect");
// __LINE__ must be 295 as in the original file: it is the line argument of operator new.
#line 295
  PointSelectListener *pointSelectListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PointSelectListener(this);
  unknown173(pointSelect, pointSelectListener);
  setFSInputObject(2, pointSelect);
  u32 zoneMap = acc.searchChild("LAY_zonemap");
// __LINE__ must be 300 as in the original file: it is the line argument of operator new.
#line 300
  ZoneMapListener *zoneMapListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ZoneMapListener(this);
  unknown173(zoneMap, zoneMapListener);
  u32 iconFilter = acc.searchChild("LAY_icon_filter");
// __LINE__ must be 304 as in the original file: it is the line argument of operator new.
#line 304
  IconFilterListener *iconFilterListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) IconFilterListener(this);
  unknown173(iconFilter, iconFilterListener);
  // Ruling 3 (2026-11-13): the game shares stack slots between locals whose lifetimes do not overlap (the first three
  // UISelectObjList::CreateParam sit in the slot of the UIObjectAcc `filter`, the CreateParam of the filter block has its own slot,
  // the last CreateParam and the three UIListInfoBase::SetupParam sit in the slot of the CursorSetting): five block scopes.
  {
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown30 = ui::UISelectObjList::create(param);
    unknown30->pickupObject(acc.unknown10, "LAY_area_tag@%02d", 1);
    m_menuIDList = GfMenuIDList::create();
    ui::UIListInfoBase::SetupParam setup;
    setup.unknown08 = unknown30->getSize();
    setup.unknown10 = true;
    m_menuIDList->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
  }
  {
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown48 = ui::UISelectObjList::create(param);
    unknown48->pickupObject(acc.unknown10, "LAY_zonespot@%02d", 1);
    unknown40 = GfMenuZoneMapList::create();
    ui::UIListInfoBase::SetupParam setup;
    setup.unknown08 = unknown48->getSize();
    setup.unknown10 = true;
    unknown40->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
  }
  {
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown2f8 = ui::UISelectObjList::create(param);
    unknown2f8->pickupObject(acc.unknown10, "LAY_pointspot@%02d", 1);
    unknown2f0 = GfMenuZoneMapList::create();
    ui::UIListInfoBase::SetupParam setup;
    setup.unknown08 = unknown2f8->getSize();
    setup.unknown10 = true;
    unknown2f0->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
    unknown320 = GfMenuZoneMapList::create();
    unknown320->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
    unknown328 = GfMenuZoneMapList::create();
    unknown328->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
    setup.unknown08 = 2;
    m_menuFieldSkillList = GfMenuFieldSkillList::create();
    m_menuFieldSkillList->setup(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
  }
  {
    ui::UIObjectAcc filter(acc.unknown10, "LAY_icon_filter");
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown2f88 = ui::UISelectObjList::create(param);
    unknown2f88->pickupObject(acc.unknown10, "LAY_icon_filter@%02d", 1);
    ui::UICtrlCursorSelect::CursorSetting setting;
    setting.setType(0);
    setting.unknown18 = 0;
    unknown2f90 = ui::UICtrlCursorSelect::create(filter.searchChild("IMG_icon_filter_cursor"), setting, unknown2f88);
  }
  {
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown6b8 = ui::UISelectObjList::create(param);
  }
  m_menuCallContext = GfMenuCallContext::create();
  unknown2f84 = 0;
  for (u32 i = 0; i < 9; i++) {
    if (GfMenuFlag::get1(0x28 + i) == 1) {
      unknown2f84 |= 1 << i;
    }
  }
  GfDataBlade::getListForFieldSkill(unknown338);
  GfMenuObject::initialize();
  GfFieldGimmick *fieldGimmick = GfFieldGimmick::get();
  if (fieldGimmick != nullptr) {
    m_createInfo = fieldGimmick->m_gmkLocatorAtlas.m_createInfo;
  }
}

void GfMenuObjWorldMap::finalize() {
  if (m_createInfo.unknown00 > 0) {
    GfFieldGimmick::get()->m_gmkLocatorAtlas.create(m_createInfo);
  }
  GfMenuObject::finalize();
}

void GfMenuObjWorldMap::update() {
  unknown50.unknown003();
  GfMenuLocation::updateLocator();
  GfFieldGimmick::get()->m_gmkLocatorAtlas.update(0.0f);
  GfMenuObject::update();
}

void GfMenuObjWorldMap::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setFadeIn(handle);
    break;
  case 2:
    m_menuObjWorldMap->deleteMapImage();
    setFadeOut(handle, true);
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObjMainMenu2::setCloseKeyEnable(true);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

int GfMenuObjWorldMap::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::unknown002(handle);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjWorldMap::deleteMapImage() {
  if (unknown690 && unknown694.length() != 0) {
    ui::UIObjectAcc acc(unknown18);
    ui::UIStreamManager::get()->deleteImage(unknown694, acc.searchChild("LAY_floor"));
    unknown690 = false;
    unknown694.clear();
  }
}

int GfMenuObjWorldMap::setFadeOut(u32 handle, bool unknown) {
  int ctrl = setFadeOutSub(handle, unknown);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjWorldMap::WorldListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObjOperationInfo::setGuideText(2, 0);
    setFadeIn(handle);
    break;
  case 2:
    setFadeOut(handle, true);
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableFSInput(0);
    } else if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    if (!m_menuObjWorldMap->unknown38) {
      sendEvent(handle, 3, 2, 0);
    } else {
      setFadeOut(handle, event.unknown08 == 1);
    }
    GfMenuObject::disableInput(acc.searchChild("LAY_worldmap"));
    GfMenuObject::disableInput(acc.searchChild("LAY_map_sellect"));
    break;
  case 0x24:
    GfMenuObject::disableInput(acc.searchChild("LAY_worldmap"));
    GfMenuObject::disableInput(acc.searchChild("LAY_map_sellect"));
    setFadeOutSub(handle, false);
    m_menuObjWorldMap->unknown38 = false;
    break;
  case GfMenuTypes::unknown003_258:
    sendEvent(acc.searchChild("LAY_worldmap"), GfMenuTypes::unknown003_259, 0, 0);
    sendEvent(acc.searchChild("LAY_map_sellect"), GfMenuTypes::unknown003_259, 0, 0);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjWorldMap::sendEvent(u32 handle, u32 type, u32 param, u32 delay) {
  ui::EventData event;
  event.unknown0c = 0;
  event.unknown00 = type;
  event.unknown08 = param;
  ui::UIManager::get()->requestObjectEvent(handle, event, delay * (1.0f / 30.0f));
}

int GfMenuObjWorldMap::setFadeOutSub(u32 handle, bool unknown) {
  GfMenuObjUtil::PresetCtrlParam param;
  param.unknown04 = 1;
  param.unknown00 = 6;
  param.unknown10 = 2;
  if (unknown) {
    param.unknown0c = true;
  }
  return GfMenuObjUtil::startPresetCtrl(handle, param);
}

// Inferred role: world maps the list may show; original name unknown.
static const u32 unknown001[15] = {3, 4, 5, 6, 9, 10, 11, 12, 13, 14, 15, 16, 18, 20, 21};

void GfMenuObjWorldMap::WorldMapListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMapList(m_menuObjWorldMap->m_menuIDList);
    setupWorldMap(acc, m_menuObjWorldMap->m_menuIDList, m_menuObjWorldMap->unknown30);
    break;
  case GfMenuTypes::unknown003_257: {
    u32 map = event.unknown08;
    for (u32 i = 0; i < 15; i++) {
      mm::mtl::FixStr<32> name;
      name.format("IMG_objgrow@%02d", i + 1);
      {
        ui::UIObjectAcc grow(acc.unknown10, name.c_str());
        if (!grow.isValid()) {
          continue;
        }
        grow.setDisp(map == unknown001[i]);
      }
      name.format("LAY_map_obj@%02d", i + 1);
      {
        ui::UIObjectAcc object(acc.unknown10, name.c_str());
        if (!object.isValid()) {
          continue;
        }
        object.setDispPriority(map == unknown001[i] ? 9 : 8);
      }
      name.format("LAY_devinfo@%02d", i + 1);
      u32 devinfo = acc.searchChild(name.c_str());
      if (devinfo != 0) {
        if (map != 12 || GfDataUtil::getScenarioFlag() < 8037) {
          ui::UIObjectAcc(devinfo).setDisp(map == unknown001[i]);
        }
      }
    }
    break;
  }
  case GfMenuTypes::unknown003_259: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 1;
    param.unknown00 = 0.3f;
    param.unknown04 = 1;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    break;
  }
  case GfMenuTypes::unknown003_260: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 0.3f;
    param.unknown04 = 2;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjWorldMap::setupMapList(GfMenuIDList *list) {
  list->clear();
  for (u32 i = 0; i < 15; i++) {
    u32 map = unknown001[i];
    if (chkMapCond(map, nullptr)) {
      MenuID id = {map};
      list->addContents(id);
    }
  }
}

void GfMenuObjWorldMap::setupWorldMap(ui::UIObjectAcc &acc, GfMenuIDList *list, ui::UISelectObjList *) {
  mm::mtl::FixStr<32> name;
  u32 count = Bdat::getIdCount(GfDataBdat::getFP(BDAT_MNU_WORLD_MAP_COND));
  for (u32 i = 0; i < count; i++) {
    name.format("LAY_map_obj@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
  for (u32 i = 0; i < list->getSize(); i++) {
    u32 node = searchNodeId(list->getContents(i).unknown00);
    if (node != 0xffff) {
      name.format("LAY_map_obj@%02d", node + 1);
      u32 object = acc.searchChild(name.c_str());
      if (object != 0) {
        ui::UIObjectAcc map(object);
        setMapPos(map, list->getContents(i).unknown00);
        name.format("LAY_devinfo@%02d", node + 1);
        ui::UIObjectAcc(acc.searchChild(name.c_str())).setIgnoreSize(true);
        name.format("IMG_objstay@%02d", node + 1);
        GfMenuWorldMapAdapter::createFromList(acc.searchChild(name.c_str()), 3, list, i, false, false);
        ui::UIObjectAcc stay(acc.searchChild(name.c_str()));
        stay.startAnimation("loop", false);
        name.format("IMG_devgauge@%02d", node + 1);
        ui::UIObjectAcc gauge(acc.searchChild(name.c_str()));
        if (gauge.isValid()) {
          GfMenuWorldMapAdapter::createFromList(acc.searchChild(name.c_str()), 2, list, i, false, false);
        }
      }
    }
  }
}

void GfMenuObjWorldMap::MapSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMapSelect(acc, m_menuObjWorldMap->m_menuIDList);
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjWorldMap->m_menuIDList);
    GfMenuObjMainMenu2::setSystemKeyEnable(true);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    unknown0c = 0;
    break;
  case 3:
    if (event.unknown08 == 1) {
      refreshMapSelect(acc, m_menuObjWorldMap->m_menuIDList, m_menuObjWorldMap->unknown30, m_menuObjWorldMap->m_menuIDList->getIndex(true));
      GfMenuObject::enableFSInput(0);
      GfMenuObjMainMenu2::setSystemKeyEnable(true);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    }
    break;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    m_menuObjWorldMap->m_menuIDList->setIndex(index);
    GfMenuReference::setReferenceWorldMapID(m_menuObjWorldMap->m_menuIDList->getContents(index).unknown00);
    refreshMapSelect(acc, m_menuObjWorldMap->m_menuIDList, m_menuObjWorldMap->unknown30, m_menuObjWorldMap->m_menuIDList->getIndex(true));
    sendEvent(owner.searchChild("LAY_worldmap"), GfMenuTypes::unknown003_257, m_menuObjWorldMap->m_menuIDList->getContents(index).unknown00, 0);
    unknown186(previous, index);
    break;
  }
  case 8:
    if (event.unknown0c == 1) {
      if (isEnterMap(GfMenuReference::getReferenceWorldMapID())) {
        u32 map = GfMenuReference::getReferenceWorldMapID();
        if (map == 0) {
          break;
        }
        int gmkSetId = gmk::GmkManager::get()->findFirstBdatId_RSC_GmkSetList(map);
        if (gmkSetId == 0) {
          break;
        }
        const char *sheetName = gmk::GmkManager::get()->getSheetnameByType(gmkSetId, gmk::GMK_TYPE_LANDMARK);
        if (sheetName == nullptr) {
          break;
        }
        m_menuObjWorldMap->unknown2f78 = Bdat::getFP(sheetName);
        m_menuObjWorldMap->unknown2f70 = m_menuObjWorldMap->setupZoneList(m_menuObjWorldMap->unknown40);
        GfMenuZoneMapList *zones = m_menuObjWorldMap->unknown40;
        zones->m_groupMode = m_menuObjWorldMap->unknown2f70;
        if (m_menuObjWorldMap->unknown40->getSize() != 0) {
          GfMenuObjOperationInfo::remove(owner.searchChild("LAY_map_sellect"), owner.searchChild("LAY_worldmap"), 0, 0);
          GfMenuObjMainMenu2::setSystemKeyEnable(false);
          {
            GfMenuObjUtil::CtrlParam param;
            param.unknown004("fade_out_l");
            param.unknown00 = 0.3f;
            param.unknown04 = 2;
            param.unknown14 = 10;
            int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_area_tag");
            if (ctrl != -1) {
              GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
            }
          }
          acc.setDispChild(true, "LAY_area_tag_select");
          {
            GfMenuObjUtil::CtrlParam param;
            param.unknown004("fade_in_l");
            param.unknown00 = 0.3f;
            param.unknown14 = 8;
            GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_area_tag_select");
          }
          unknown164(owner.searchChild("LAY_zone_sellect"), GfMenuTypes::unknown003_259);
          ctrlScrollBar(acc.searchChild("LAY_area_scroll_bar"), true);
          unknown0c = 1;
          GfMenuObject::disableFSInput();
          GfMenuObjMainMenu2::setSystemKeyEnable(false);
          GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
          refreshMapSelect(acc, m_menuObjWorldMap->m_menuIDList, m_menuObjWorldMap->unknown30, -1);
          GfMenuObjUtil::playSECommonDecide();
          break;
        }
      }
      GfMenuObjUtil::playSECommon(2);
    } else if (event.unknown0c == 2) {
      unknown164(owner.searchChild("LAY_main"), GfMenuTypes::unknown003_34);
    }
    break;
  case GfMenuTypes::unknown003_257: {
    u32 map = event.unknown08;
    int index = -1;
    for (u32 i = 0; i < m_menuObjWorldMap->m_menuIDList->getSize(); i++) {
      if (m_menuObjWorldMap->m_menuIDList->getContents(i).unknown00 == map) {
        m_menuObjWorldMap->m_menuIDList->setIndex(i);
        index = i;
        break;
      }
    }
    if (index != -1) {
      refreshMapSelect(acc, m_menuObjWorldMap->m_menuIDList, m_menuObjWorldMap->unknown30, index);
    }
    GfMenuObject::setupInputSelection(handle, index, m_menuObjWorldMap->m_menuIDList->getSize());
    break;
  }
  case GfMenuTypes::unknown003_259:
    acc.setDisp(true);
    acc.setDispChild(true, "LAY_area_tag");
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown00 = 0.3f;
      param.unknown04 = 1;
      param.unknown14 = 8;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_area_tag");
      if (ctrl == -1) {
        GfMenuObject::enableFSInput(0);
        GfMenuObjMainMenu2::setSystemKeyEnable(true);
        GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      } else {
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      }
    }
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown00 = 0.3f;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_area_tag_select");
      unknown0c = 0;
    }
    ctrlScrollBar(acc.searchChild("LAY_area_scroll_bar"), false);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjWorldMap::setupMapSelect(ui::UIObjectAcc &acc, GfMenuIDList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 9; i++) {
    name.format("TXT_areaname@%02d", i + 1);
    GfMenuWorldMapAdapter *adapter = GfMenuWorldMapAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, true, false);
    if (adapter != nullptr) {
      unknown193(adapter, acc, name, "LAY_area_tag@%02d", i + 1);
    }
    name.format("IMG_stayicon@%02d", i + 1);
    GfMenuWorldMapAdapter::createFromList(acc.searchChild(name.c_str()), 3, list, i, true, false);
  }
  GfMenuWorldMapAdapter::createFromList(acc.searchChild("TXT_areaname_select"), 0, list, -1, true, false);
  GfMenuWorldMapAdapter::createFromList(acc.searchChild("IMG_stayicon_select"), 3, list, -1, true, false);
  acc.setDispChild(false, "LAY_area_tag_select");
  GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_area_scroll_bar"), list, "IMG_area_scroll_bar_base", true);
}

void GfMenuObjWorldMap::refreshMapSelect(ui::UIObjectAcc &, GfMenuIDList *, ui::UISelectObjList *objects, int index) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    name.format("IMG_tagbg@%02d", i + 1);
    ui::UIObjectAcc bg(objects->getObject(i), name.c_str());
    if (index == i) {
      bg.startAnimation("select", false);
    } else {
      bg.startAnimation("normal", false);
    }
  }
  if (index != -1) {
    objects->setIndex(index);
  }
}

bool GfMenuObjWorldMap::isEnterMap(u32 map) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_WORLD_MAP_COND);
  int top = Bdat::getIdTop(bdat);
  for (u32 i = 0; i < Bdat::getIdCount(bdat); i++) {
    if (Bdat::getVal(bdat, "mapId", top + i).valueU16 == map) {
      u16 enter = Bdat::getVal(bdat, "enter", top + i).valueU16;
      if (enter == 0 || GfGameCond::isGameCond(enter)) {
        return true;
      }
    }
  }
  return false;
}

bool GfMenuObjWorldMap::setupZoneList(GfMenuZoneMapList *list) {
  const char *mapName = GfDataMap::getMapResourceNameByMapID(GfMenuReference::getReferenceWorldMapID());
  list->clear();
  u8 *group = GfDataBdat::getFP(BDAT_MNU_MAP_GROUP);
  int top = Bdat::getIdTop(group);
  for (u32 i = 0; i < Bdat::getIdCount(group); i++) {
    const char *includeMap = Bdat::getVal(group, "include_map", top + i).valueString;
    if (includeMap != nullptr && strcmp(mapName, includeMap) == 0) {
      MenuZoneMapInfo info;
      info.unknown00 = top + i;
      u16 condition = Bdat::getVal(group, "condition", top + i).valueU16;
      if (condition == 0 || !GfGameCond::isGameCond(condition)) {
        u8 *mapJump = unknown2f78;
        int mapJumpTop = Bdat::getIdTop(mapJump);
        u32 mapJumpCount = Bdat::getIdCount(mapJump);
        bool isFound = false;
        for (u32 j = 0; j < mapJumpCount; j++) {
          u16 menuGroup = Bdat::getVal(mapJump, "menuGroup", mapJumpTop + j).valueU16;
          if (Bdat::getVal(mapJump, "MAPJUMPID", mapJumpTop + j).valueU16 != 0 && menuGroup == info.unknown00) {
            bool isOpen = GfGameFlag::getLocal(1, mapJumpTop + j + FLAG_UNKNOWN_51161) == 1;
            isFound |= isOpen;
            if (isOpen) {
              break;
            }
          }
        }
        if (isFound) {
          list->addContents(info);
        }
      }
    }
  }
  return list->getSize() != 0;
}

void GfMenuObjWorldMap::ctrlScrollBar(u32 handle, bool unknown) {
  GfMenuObjUtil::CtrlParam param;
  param.unknown08 = unknown ? 2 : 1;
  param.unknown00 = 0.3f;
  param.unknown0c = 1;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

void GfMenuObjWorldMap::ZoneSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(acc.unknown10);
    setupZoneSelect(acc, m_menuObjWorldMap->unknown40);
    unknown0c = 0;
    return;
  case 3:
    if (event.unknown08 == 1) {
      refreshZoneSelect(acc, m_menuObjWorldMap->unknown40, m_menuObjWorldMap->unknown48, m_menuObjWorldMap->unknown40->getIndex(true));
      GfMenuObject::enableFSInput(1);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    } else if (event.unknown08 == 2) {
      {
        mm::mtl::FixStr<32> name;
        name.format("IMG_zone_base_@%02d", m_menuObjWorldMap->unknown48->getIndex(false) + 1);
        ui::UIObjectAcc base(m_menuObjWorldMap->unknown48->getSelectObject(), name.c_str());
        if (base.isValid()) {
          base.startAnimation("open", false);
        }
      }
      sendEvent(owner.searchChild("LAY_zonemap"), GfMenuTypes::unknown003_259, 0, 0);
      sendEvent(owner.searchChild("LAY_icon_filter"), GfMenuTypes::unknown003_259, 0, 0);
      sendEvent(owner.searchChild("LAY_point_sellect"), GfMenuTypes::unknown003_259, 0, 2);
      sendEvent(owner.searchChild("LAY_worldmap"), GfMenuTypes::unknown003_260, 0, 0);
      sendEvent(handle, GfMenuTypes::unknown003_260, 0, 0);
    }
    return;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    if (m_menuObjWorldMap->unknown40->getSize() != 0) {
      m_menuObjWorldMap->unknown40->setIndex(index);
      int page = m_menuObjWorldMap->unknown40->getIndex(true);
      m_menuObjWorldMap->unknown40->getContents(index);
      refreshZoneSelect(acc, m_menuObjWorldMap->unknown40, m_menuObjWorldMap->unknown48, page);
      unknown186(previous, index);
      return;
    }
    break;
  }
  case 8:
    if (event.unknown0c == 1) {
      if (m_menuObjWorldMap->unknown40->getSize() == 0) {
        GfMenuObjUtil::playSECommon(2);
      } else {
        m_menuObjWorldMap->unknown2f0->clear();
        if (!m_menuObjWorldMap->unknown2f70) {
          m_menuObjWorldMap->unknown2f0->m_groupMode = false;
        } else {
          u8 *bdat = m_menuObjWorldMap->unknown2f78;
          u32 top = Bdat::getIdTop(bdat);
          u32 count = Bdat::getIdCount(bdat);
          m_menuObjWorldMap->unknown2f0->m_groupMode = true;
          for (u32 i = 0; i < count; i++) {
            Bdat::uVal group = Bdat::getVal(bdat, "menuGroup", top + i);
            if (Bdat::getVal(bdat, "MAPJUMPID", top + i).valueU16 != 0) {
              if (group.valueU16 == m_menuObjWorldMap->unknown40->getContents(m_menuObjWorldMap->unknown40->getIndex(false)).unknown00) {
                if (GfGameFlag::getLocal(1, top + i + FLAG_UNKNOWN_51161) == 1) {
                  MenuZoneMapInfo info;
                  info.unknown00 = top + i;
                  info.unknown04 = Bdat::getVal(bdat, "MSGID", top + i).valueU16;
                  info.unknown08 = Bdat::getVal(bdat, "stoff_cndID", top + i).valueU16;
                  info.unknown14 = Bdat::getVal(bdat, "menuPriority", top + i).valueU16;
                  m_menuObjWorldMap->unknown2f0->addContents(info);
                }
              }
            }
          }
          if (m_menuObjWorldMap->unknown300.size() != 0) {
            m_menuObjWorldMap->unknown300.destroy();
            m_menuObjWorldMap->unknown300.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
          }
          if (m_menuObjWorldMap->unknown2f0->getSize() != 0) {
            m_menuObjWorldMap->unknown2f0->sortFromPriority();
            m_menuObjWorldMap->unknown300.reserve(m_menuObjWorldMap->unknown2f0->getSize());
            m_menuObjWorldMap->unknown300.fill(MapJumpInfo());
          }
        }
        int ctrl = ctrlGroupUp(m_menuObjWorldMap->unknown48, m_menuObjWorldMap->unknown40->getSize());
        if (ctrl == -1) {
          {
            mm::mtl::FixStr<32> name;
            name.format("IMG_zone_base_@%02d", m_menuObjWorldMap->unknown48->getIndex(false) + 1);
            ui::UIObjectAcc base(m_menuObjWorldMap->unknown48->getSelectObject(), name.c_str());
            if (base.isValid()) {
              base.startAnimation("open", false);
            }
          }
          sendEvent(owner.searchChild("LAY_zonemap"), GfMenuTypes::unknown003_259, 0, 0);
          sendEvent(owner.searchChild("LAY_icon_filter"), GfMenuTypes::unknown003_259, 0, 0);
          sendEvent(owner.searchChild("LAY_point_sellect"), GfMenuTypes::unknown003_259, 0, 2);
          sendEvent(owner.searchChild("LAY_worldmap"), GfMenuTypes::unknown003_260, 0, 0);
          sendEvent(handle, GfMenuTypes::unknown003_260, 0, 0);
        } else {
          GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
        }
        ctrlScrollBar(acc.searchChild("LAY_zone_scroll_bar"), true);
        GfMenuObject::disableFSInput();
        GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
        unknown0c = 1;
        GfMenuObjUtil::playSECommonDecide();
      }
    } else if (event.unknown0c == 2) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown00 = 0.3f;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_zonespot");
      ctrlScrollBar(acc.searchChild("LAY_zone_scroll_bar"), true);
      GfMenuObject::disableFSInput();
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      sendEvent(owner.searchChild("LAY_map_sellect"), GfMenuTypes::unknown003_259, 0, 0);
      GfMenuObjUtil::playSECommonCancel();
    }
    return;
  case GfMenuTypes::unknown003_259:
    acc.setDisp(true);
    if (unknown0c == 1) {
      int ctrl = ctrlGroupReturn(m_menuObjWorldMap->unknown48, m_menuObjWorldMap->unknown40->getSize());
      if (ctrl == -1) {
        GfMenuObject::enableFSInput(1);
      } else {
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      }
      unknown0c = 0;
    } else {
      acc.setDispChild(true, "LAY_zonespot");
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown00 = 0.3f;
      param.unknown04 = 1;
      param.unknown14 = 8;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_zonespot");
      if (ctrl == -1) {
        GfMenuObject::enableFSInput(1);
        GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      } else {
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      }
    }
    ctrlScrollBar(acc.searchChild("LAY_zone_scroll_bar"), false);
    GfMenuObject::resetInputSelection(handle);
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjWorldMap->unknown40);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjWorldMap::setupZoneSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 9; i++) {
    name.format("TXT_zonename_@%02d", i + 1);
    GfMenuZoneMapAdapter *adapter = GfMenuZoneMapAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, true, false);
    name.format("LAY_zonespot@%02d", i + 1);
    if (adapter != nullptr) {
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("IMG_sonestay_@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
  GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_zone_scroll_bar"), list, "IMG_zone_scroll_bar_base", true);
}

void GfMenuObjWorldMap::refreshZoneSelect(ui::UIObjectAcc &, GfMenuZoneMapList *, ui::UISelectObjList *objects, int index) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    name.format("IMG_zone_base_@%02d", i + 1);
    ui::UIObjectAcc base(objects->getObject(i), name.c_str());
    name.format("TXT_zonename_@%02d", i + 1);
    ui::UIObjectAcc text(objects->getObject(i), name.c_str());
    if (index == i) {
      base.startAnimation("select", false);
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_normal2");
    } else {
      base.startAnimation("normal", false);
      GfMenuObjUtil::setColDefault(text.unknown10);
    }
  }
  if (index != -1) {
    objects->setIndex(index);
  }
}

int GfMenuObjWorldMap::ctrlGroupUp(ui::UISelectObjList *objects, u32 count) {
  // Both points are declared first: the game's stack holds topPos (sp+0xa8, 1.0.0: 0x71004e9794) and pos (sp+0xa0, 0x71004e9810) above the two UIObjectAcc (sp+0x88 and sp+0x70). With either
  // point declared at its first use, or the two swapped, the slots differ.
  mm::Pnt<s16> topPos;
  mm::Pnt<s16> pos;
  ui::UIObjectAcc top(objects->getObject(0));
  top.getPos(topPos);
  int ctrl = -1;
  for (u32 i = 0; i < objects->getSize() && i < count; i++) {
    ui::UIObjectAcc acc(objects->getObject(i));
    if (i == objects->getIndex(false)) {
      if (i != 0) {
        acc.getPos(pos);
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x20;
        param.unknown20 = pos.y - topPos.y;
        param.unknown00 = 0.3f;
        param.unknown04 = 2;
        param.unknown14 = 4;
        param.unknown0c = 1;
        ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
        acc.setDispPriority(9);
      }
    } else {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown00 = 0.3f;
      param.unknown04 = 2;
      param.unknown14 = 10;
      ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      acc.setDispPriority(8);
    }
  }
  return ctrl;
}

int GfMenuObjWorldMap::ctrlGroupReturn(ui::UISelectObjList *objects, u32 count) {
  int ctrl = -1;
  for (u32 i = 0; i < objects->getSize() && i < count; i++) {
    ui::UIObjectAcc acc(objects->getObject(i));
    if (i == objects->getIndex(false)) {
      if (i != 0) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x80000000;
        param.unknown00 = 0.3f;
        param.unknown04 = 1;
        param.unknown18 = GfMenuObjUtil::getCtrlID(acc.unknown10);
        param.unknown0c = 1;
        ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      }
    } else {
      acc.setDisp(true);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown00 = 0.3f;
      param.unknown04 = 1;
      param.unknown14 = 8;
      ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    }
    acc.setDispPriority(8);
  }
  return ctrl;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Used by event 0x41 of PointSelectListener::reciveEvent (0x71004e9dd8): the game tests event.unknown10 (cbnz), then loads the context, event.unknown08 and
// context->unknown0c (cmp c0c, e08) in that order, with a tail laid out as for ONE 50% branch, i.e. an IR `and` of the two compares. SimplifyCFG only makes the `and` when
// every operand is already loaded, and a helper whose three operands are plain arguments keeps the compare as `id == call` (an argument against a load would be swapped by
// InstCombine's complexity order). Forms tried without it (measured with check on the unit, 632 instructions each like the game): the plain `event.unknown10 == 0 && context->unknown0c ==
// event.unknown08` (91 lines differ from +0x60, 0x71004e9b08: the 0x41 tail is laid out after the case 8 tail instead of before the event 6 tail) and with the compare operands swapped (88
// lines); locals holding both ids (87, InstCombine sinks them into the second test: two branches); a helper taking `const GfMenuCallContext &` (87, the loads stay in the second test); helpers
// taking the event, by reference (3 lines differ from +0x33c) and by value (1 line from +0x348), and the id: the `and` is made but the compare is `event.unknown08 == id`, two swapped operands.
static bool isCallDecided(u32 result, u32 call, u32 id) { return result == 0 && id == call; }

// Ruling 8: the prologue (the owner and handle accessors, then the switch on the event) is written out in every listener of this class; a file-local struct that builds both accessors in its
// constructor gives 632 instructions like the game with 313 lines differing from +0x24 (0x71004e9acc).
void GfMenuObjWorldMap::PointSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    setupPointSelect(acc, m_menuObjWorldMap->unknown2f0);
    GfMenuObject::disableInput(handle);
    unknown0c = 0;
    return;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    if (index != 0xffffffff) {
      m_menuObjWorldMap->unknown2f0->setIndex(index);
      // The game calls getIndex(true) and drops the result (without the call 628 instructions, 119 lines differ from +0x60); the id local places the load of the entry before the call of
      // refreshPointSelect (inlined into the call 631 instructions, 134 lines).
      m_menuObjWorldMap->unknown2f0->getIndex(true);
      u32 id = m_menuObjWorldMap->unknown2f0->getContents(index).unknown00;
      refreshPointSelect(acc, m_menuObjWorldMap->unknown2f0, m_menuObjWorldMap->unknown2f8, id);
      m_menuObjWorldMap->loadTex();
      if (m_menuObjWorldMap->unknown50.unknown00.empty()) {
        sendEvent(owner.searchChild("LAY_zonemap"), GfMenuTypes::unknown003_257, 0, 0);
      } else if (previous != 0xffffffff) {
        GfMenuObjUtil::playSECommonCursor();
      }
      unknown0c = 1;
    }
    return;
  }
  case 8:
    if (event.unknown0c == 1) {
      if (m_menuObjWorldMap->unknown2f0->getSize() != 0) {
        if (isEnableJump(m_menuObjWorldMap->unknown2f0->getContents(m_menuObjWorldMap->unknown2f0->getIndex(false))) && unknown0c == 1) {
          GfMenuObjCommonText::open(m_menuObjWorldMap->m_menuCallContext, 0x3d, 0);
          GfMenuObject::setCallContextEventHandler(m_menuObjWorldMap->m_menuCallContext, acc.unknown10);
          return;
        }
      }
      GfMenuObjUtil::playSECommon(2);
    } else if (event.unknown0c == 2) {
      m_menuObjWorldMap->clearTex();
      m_menuObjWorldMap->unknown2f80 = 0;
      sendEvent(owner.searchChild("LAY_zonemap"), GfMenuTypes::unknown003_260, 0, 0);
      sendEvent(owner.searchChild("LAY_icon_filter"), GfMenuTypes::unknown003_260, 0, 0);
      sendEvent(owner.searchChild("LAY_zone_sellect"), GfMenuTypes::unknown003_259, 0, 0);
      sendEvent(owner.searchChild("LAY_worldmap"), GfMenuTypes::unknown003_259, 0, 0);
      sendEvent(handle, GfMenuTypes::unknown003_260, 0, 0);
      ctrlScrollBar(acc.searchChild("LAY_zone_scroll_bar"), true);
      GfMenuObject::disableFSInput();
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObjUtil::playSECommonCancel();
    }
    return;
  case 0xc:
    GfMenuObject::resetInputSelection(handle);
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjWorldMap->unknown2f0);
    GfMenuObject::enableFSInput(2);
    GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    GfMenuObject::hookAnimationEvent(0, m_menuObjWorldMap->unknown318);
    return;
  case 0x41:
    if (isCallDecided(event.unknown10, event.unknown08, m_menuObjWorldMap->m_menuCallContext->unknown0c)) {
      u32 id = m_menuObjWorldMap->unknown2f0->getContents(m_menuObjWorldMap->unknown2f0->getIndex(false)).unknown00;
      if (m_menuObjWorldMap->unknown2f0->m_groupMode) {
        id = Bdat::getVal(m_menuObjWorldMap->unknown2f78, "MAPJUMPID", id).valueU16;
      }
      GfPlayFactory::createSkipTravel(id);
      GfMenuObjUtil::playSE(0x17);
      GfMenuSoundManager::fadeInFieldBgm(1.0f);
      GfMenuObject::closeFSLayer(owner.unknown10, false, true);
      GfMenuObjMainMenu2::execMapJump();
    }
    return;
  case GfMenuTypes::unknown003_257: {
    int icon = event.unknown08;
    unknown0c = 0;
    if (icon == -1) {
      return;
    }
    for (u32 i = 0; i < m_menuObjWorldMap->unknown2f0->getSize(); i++) {
      const MenuZoneMapInfo &info = m_menuObjWorldMap->unknown2f0->getContents(i);
      if (info.unknown10 == icon) {
        m_menuObjWorldMap->unknown2f0->setIndex(i);
        refreshPointSelect(acc, m_menuObjWorldMap->unknown2f0, m_menuObjWorldMap->unknown2f8, info.unknown00);
        m_menuObjWorldMap->refreshZoneMap(i);
        GfMenuObject::resetInputSelection(handle);
        GfMenuObject::setupInputSelection(handle, m_menuObjWorldMap->unknown2f0->getIndex(false), m_menuObjWorldMap->unknown2f0->getSize());
        unknown0c = 1;
        break;
      }
    }
    break;
  }
  case GfMenuTypes::unknown003_259:
    if (m_menuObjWorldMap->unknown2f0->getSize() != 0) {
      mm::mtl::FixStr<32> name;
      acc.setDisp(true);
      refreshPointText(acc, m_menuObjWorldMap->unknown2f0, m_menuObjWorldMap->unknown2f8);
      u32 anime = 0;
      for (u32 i = 0; i < m_menuObjWorldMap->unknown2f8->getSize() && i < m_menuObjWorldMap->unknown2f0->getSize(); i++) {
        name.format("IMG_point_base_@%02d", i + 1);
        ui::UIObjectAcc base(m_menuObjWorldMap->unknown2f8->getObject(i), name.c_str());
        if (base.isValid()) {
          base.startAnimation("open", false);
          anime = base.unknown10;
        }
        name.format("TXT_pointname_@%02d", i + 1);
        ui::UIObjectAcc text(m_menuObjWorldMap->unknown2f8->getObject(i), name.c_str());
        // The fade in block (ruling 8) also appears, with other targets and parameters, in functions of other files. A file-local helper holding it (taking the handle, or the text accessor with
        // the setDisp) gives 632 instructions with 0 differing lines, but this is its only user in this file (the other fade in blocks of the file set unknown04 and a target name), so it is not used.
        text.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.unknown004("fade_in_l");
        param.unknown11 = true;
        param.unknown00 = 0.3f;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(text.unknown10, param, nullptr);
      }
      if (anime != 0) {
        GfMenuObject::hookAnimationEvent(acc.unknown10, anime);
        m_menuObjWorldMap->unknown318 = anime;
      }
      m_menuObjWorldMap->unknown2f0->setIndex(0);
      m_menuObjWorldMap->loadTex();
      ctrlScrollBar(acc.searchChild("LAY_zone_scroll_bar"), false);
    } else if (!m_menuObjWorldMap->unknown2f0->m_groupMode) {
      m_menuObjWorldMap->loadTex();
    }
    return;
  case GfMenuTypes::unknown003_260:
    acc.setDisp(false);
    return;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjWorldMap::setupPointSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 9; i++) {
    name.format("TXT_pointname_@%02d", i + 1);
    GfMenuZoneMapAdapter *adapter = GfMenuZoneMapAdapter::createFromList(acc.searchChild(name.c_str()), 1, list, i, true, false);
    name.format("LAY_pointspot@%02d", i + 1);
    if (adapter != nullptr) {
      adapter->unknown24 = acc.searchChild(name.c_str());
    }
  }
  GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_point_scroll_bar"), list, "IMG_point_scroll_bar_base", true);
}

void GfMenuObjWorldMap::refreshPointSelect(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects, u32 point) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    u32 id = list->getContents(list->getPageIndex(i)).unknown00;
    name.format("IMG_point_base_@%02d", i + 1);
    ui::UIObjectAcc base(acc.searchChild(name.c_str()));
    if (id == point) {
      base.startAnimation("select", false);
    } else {
      base.startAnimation("normal", false);
    }
  }
  refreshPointText(acc, list, objects);
}

void GfMenuObjWorldMap::loadTex() {
  if (unknown2f80 != getFloor()) {
    unknown2f80 = getFloor();
    unknown50.unknown005();
    unknown50.unknown002(&GfMenuObjWorldMap::seqTexDelete);
    unknown50.unknown002(&GfMenuObjWorldMap::seqTexDeleteWait);
    unknown50.unknown002(&GfMenuObjWorldMap::seqTexLoad);
    unknown50.unknown002(&GfMenuObjWorldMap::seqTexLoadWait);
    unknown50.unknown002(&GfMenuObjWorldMap::seqTexDraw);
    unknown50.unknown002(&GfMenuObjWorldMap::seqGimik);
    unknown50.unknown002(&GfMenuObjWorldMap::seqNext);
  }
}

bool GfMenuObjWorldMap::isEnableJump(const MenuZoneMapInfo &info) {
  u32 worldMap = GfMenuReference::getReferenceWorldMapID();
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_MAPLIST);
  u32 allOffCondition = Bdat::getVal(bdat, "st_allOFF_cndID", worldMap).valueU16;
  u32 offCondition = Bdat::getVal(bdat, "st_OFF_cndID", worldMap).valueU16;
  if (allOffCondition != 0 && GfGameCond::isGameCondWithMap(allOffCondition, worldMap)) {
    return false;
  }
  if (offCondition != 0 && GfGameCond::isGameCondWithMap(offCondition, worldMap)) {
    return false;
  }
  if (info.unknown08 != 0 && GfGameCond::isGameCondWithMap(info.unknown08, worldMap)) {
    return false;
  }
  return true;
}

u32 GfMenuObjWorldMap::refreshZoneMap(int index) {
  u32 object = 0;
  if (unknown2f0->isGroupMode()) {
    for (u32 i = 0; i < unknown300.size(); i++) {
      ui::UIObjectAcc acc(unknown300[i].unknown00);
      if (acc.isValid()) {
        if (index == i) {
          acc.setImageIndex(2);
          object = acc.unknown10;
        } else {
          acc.setImageIndex(1);
        }
      }
    }
  } else {
    int icon = unknown2f0->getContents(index).unknown10;
    if (unknown2f0->getContents(index).unknown0c == 0) {
      for (u32 i = 0; i < unknown6c0[0].size(); i++) {
        ui::UIObjectAcc acc(unknown6c0[0][i]);
        if (acc.isValid()) {
          if (icon == i) {
            acc.setImageIndex(2);
            object = acc.unknown10;
          } else {
            acc.setImageIndex(1);
          }
        }
      }
    }
  }
  return object;
}

void GfMenuObjWorldMap::clearTex() {
  unknown50.unknown005();
  unknown50.unknown002(&GfMenuObjWorldMap::seqTexDelete);
  unknown50.unknown002(&GfMenuObjWorldMap::seqTexDeleteWait);
}

void GfMenuObjWorldMap::refreshPointText(ui::UIObjectAcc &acc, GfMenuZoneMapList *list, ui::UISelectObjList *objects) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < objects->getSize(); i++) {
    list->getContents(list->getPageIndex(i));
    name.format("TXT_pointname_@%02d", i + 1);
    ui::UIObjectAcc text(acc.unknown10, name.c_str());
    if (isEnableJump(list->getContents(list->getPageIndex(i)))) {
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_normal2");
    } else {
      GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
    }
  }
}

int GfMenuObjWorldMap::getTotalFieldSkillLv(u32 skill) {
  int total = 0;
  for (u16 blade : unknown338) {
    DataParamAcc acc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
    for (u32 i = 0; i < 3; i++) {
      if (acc.getFieldSkill(i, false) == skill) {
        total += acc.getFieldSkillLevel(i, false);
        break;
      }
    }
  }
  return total;
}

void GfMenuObjWorldMap::refreshIconFilter() {
  if (unknown2f88 != nullptr) {
    ui::UIObjectAcc filter(unknown18, "LAY_icon_filter");
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < 9 && i < unknown2f88->getSize(); i++) {
      bool isOn = (unknown2f84 & (1 << i)) != 0;
      name.format("IMG_icon_filter_on@%02d", i + 1);
      filter.setDispChild(isOn, name.c_str());
      name.format("IMG_icon_filter_off@%02d", i + 1);
      filter.setDispChild(!isOn, name.c_str());
    }
  }
}

void GfMenuObjWorldMap::updateDispIconNode() {
  ui::UIObjectAcc zoneMap(unknown18, "LAY_zonemap");
  for (u32 i = 0; i < 9; i++) {
    bool isDisp = (unknown2f84 & (1 << i)) != 0;
    ui::UIObjectAcc icon(zoneMap.searchChild(nd_lay_icon_node_tbl[i]));
    icon.setDisp(isDisp);
  }
}

void GfMenuObjWorldMap::IconFilterListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    return;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 prev = event.unknown0c;
      m_menuObjWorldMap->unknown2f88->setIndex(index);
      {
        ui::UIObjectAcc text(acc.unknown10, "TXT_icon_filter_index");
        u16 msgId = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_MSG_MAP_FILTER, index + 1);
        text.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_MS), msgId));
      }
      bool isOn = (m_menuObjWorldMap->unknown2f84 & (1 << index)) != 0;
      GfMenuObjOperationInfo::changeText(acc.unknown10, 11, isOn);
      if (prev != 0xffffffff && index != prev) {
        GfMenuObjUtil::playSECommonTab();
      }
    }
    break;
  }
  case 8: {
    u32 index = event.unknown08;
    if (index != 0xffffffff && event.unknown0c == 11) {
      if ((m_menuObjWorldMap->unknown2f84 & (1 << index)) == 0) {
        m_menuObjWorldMap->unknown2f84 |= 1 << index;
      } else {
        m_menuObjWorldMap->unknown2f84 &= ~(1 << index);
      }
      m_menuObjWorldMap->refreshIconFilter();
      m_menuObjWorldMap->updateDispIconNode();
      u32 isOn = m_menuObjWorldMap->unknown2f84 & (1 << index);
      if (isOn != 0) {
        GfMenuObjUtil::playSE(12);
      } else {
        GfMenuObjUtil::playSE(14);
      }
      GfMenuFlag::set1(index + 0x28, isOn != 0);
      GfMenuObjOperationInfo::changeText(acc.unknown10, 11, isOn != 0);
    }
    return;
  }
  case GfMenuTypes::unknown003_259:
    m_menuObjWorldMap->unknown2f88->setIndex(0);
    GfMenuObject::resetInputSelection(acc.unknown10);
    GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjWorldMap->unknown2f88);
    acc.setDisp(true);
    m_menuObjWorldMap->unknown2f90->setDisp(true);
    m_menuObjWorldMap->refreshIconFilter();
    GfMenuObject::enableInput(handle);
    break;
  case GfMenuTypes::unknown003_260:
    acc.setDisp(false);
    m_menuObjWorldMap->unknown2f90->setDisp(false);
    GfMenuObject::disableInput(handle);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

u32 GfMenuObjWorldMap::searchNodeId(u32 map) {
  for (u32 i = 0; i < 15; i++) {
    if (unknown001[i] == map) {
      return i;
    }
  }
  return 0xffff;
}

void GfMenuObjWorldMap::setMapPos(ui::UIObjectAcc &acc, u32 map) {
  mm::Pnt<s16> pos;
  if (chkMapCond(map, &pos)) {
    if (map != 20) {
      acc.setPosCenter(pos);
    }
    acc.setDisp(true);
  }
}

bool GfMenuObjWorldMap::isDispMap(u32 map) { return chkMapCond(map, nullptr); }

bool GfMenuObjWorldMap::chkMapCond(u32 map, mm::Pnt<s16> *pos) {
  u8 *cond = GfDataBdat::getFP(BDAT_MNU_WORLD_MAP_COND);
  u8 *worldMap = GfDataBdat::getFP(BDAT_MNU_WORLD_MAP);
  int top = Bdat::getIdTop(cond);
  for (u32 i = 0; i < Bdat::getIdCount(cond); i++) {
    if (Bdat::getVal(cond, "mapId", top + i).valueU16 == map) {
      mm::mtl::FixStr<32> name;
      for (u32 j = 0; j < 3; j++) {
        u32 number = j + 1;
        name.format("cond%d", number);
        if (GfGameCond::isGameCond(Bdat::getVal(cond, name.c_str(), top + i).valueU16)) {
          if (pos != nullptr) {
            name.format("pos%d", number);
            u16 row = Bdat::getVal(cond, name.c_str(), top + i).valueU16;
            pos->x = Bdat::getVal(worldMap, "posX", row).valueS16;
            pos->y = Bdat::getVal(worldMap, "posY", row).valueS16;
          }
          return true;
        }
      }
    }
  }
  return false;
}

u32 GfMenuObjWorldMap::getFloor() {
  if (!unknown40->m_groupMode) {
    return unknown40->getContents(unknown40->getIndex(false)).unknown00;
  }
  u16 image = unknown2f0->getContents(unknown2f0->getIndex(false)).unknown00;
  return Bdat::getVal(unknown2f78, "menuMapImage", image).valueU16;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Written inside GfMenuObjWorldMap::seqNext (0x71004eceb4), the control parameter lies below the accessor of LAY_main instead of sharing the slot of the frame setting above it.
static void openZoneScrollBar(u32 handle) {
  GfMenuObjUtil::CtrlParam scroll;
  scroll.unknown005(1, 0.3f);
  scroll.unknown0c = 1;
  GfMenuObjUtil::startCtrl(handle, scroll, nullptr);
}

bool GfMenuObjWorldMap::seqNext() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  GfMenuObjUtil::CtrlParam param;
  param.unknown005(1, 0.1f);
  param.unknown04 = 1;
  GfMenuObjUtil::startCtrl(main.searchChild("LAY_floor"), param, nullptr);
  mm::Rect<s16> rect;
  ui::UIObjectAcc(main.searchChild("IMG_frame")).getRect(rect, 2);
  {
    ui::UIInputPointer::SelectionSetup selection;
    selection.unknown10 = unknown6b8;
    selection.unknown08 = 0x100010;
    selection.unknown00 = rect;
    GfMenuObject::setupPointerSelection(main.searchChild("LAY_zonemap"), selection);
  }
  {
    ui::UICtrlFrame::Setting setting;
    setting.unknown08 = unknown694.c_str();
    setting.unknown00 = "IMG_frame";
    setting.unknown10 = "LAY_frame_cursor";
    setting.unknown20 = 0x20;
    setting.unknown2c = 0.2f;
    setting.unknown24 = 0.2f;
    setting.unknown38 = unknown6b8;
    setting.unknown18 = "LAY_icon";
    unknown2e0 = ui::UICtrlFrame::create(main.searchChild("LAY_frame"), setting);
    if (unknown2e0 != nullptr) {
      unknown2e0->setupEventHanding(main.searchChild("LAY_zonemap"), 3);
      main.setDispChild(true, "LAY_frame_cursor");
      {
        ui::UIObjectAcc pointer(main.unknown10, "IMG_frame_cursor_pointer");
        pointer.startAnimation("loop", false);
      }
      {
        ui::UIObjectAcc text(main.unknown10, "LAY_frame_cursor_text");
        GfMenuObjUtil::DockingOption option;
        option.unknown04 = mm::Pnt<s16>(0, -40);
        option.unknown08 = rect;
        option.unknown08.x -= 0x40;
        option.unknown08.width += 0x80;
        GfMenuObjUtil::createDockPluginEx(text.unknown10, main.searchChild("LAY_frame_cursor"), 3, option);
        text.setAlpha(0.0f);
      }
      {
        ui::UIObjectAcc skill(main.unknown10, "LAY_field_skill");
        GfMenuObjUtil::DockingOption option;
        option.unknown04 = mm::Pnt<s16>(0, -76);
        option.unknown08 = rect;
        option.unknown08.x -= 0x40;
        option.unknown08.width += 0x80;
        option.unknown08.height += 0x40;
        GfMenuObjUtil::createDockPluginEx(skill.unknown10, main.searchChild("LAY_frame_cursor"), 3, option);
        skill.setAlpha(0.0f);
      }
      mm::mtl::FixStr<32> name;
      int count = main.countChild("LAY_field_skill@%02d", 1);
      for (int i = 0; i < count; i++) {
        name.format("TXT_field_skill_name@%02d", i + 1);
        GfMenuFieldSkillAdapter *adapter = GfMenuFieldSkillAdapter::createFromList(main.searchChild(name.c_str()), 0, m_menuFieldSkillList, i);
        if (adapter != nullptr) {
          adapter->setUpdateAfter();
          unknown193(adapter, main, name, "LAY_field_skill@%02d", i + 1);
        }
        name.format("TXT_field_skill_lv@%02d", i + 1);
        adapter = GfMenuFieldSkillAdapter::createFromList(main.searchChild(name.c_str()), 1, m_menuFieldSkillList, i);
        if (adapter != nullptr) {
          adapter->setUpdateAfter();
        }
      }
      unknown2e8 = 1.0f;
    }
  }
  unknown164(main.searchChild("LAY_zonemap"), 0x101);
  if (!unknown2f0->isGroupMode()) {
    if (unknown2f0->getSize() == 0) {
      ui::UIObjectAcc point(main.unknown10, "LAY_point_sellect");
      point.setDisp(true);
      GfMenuObject::setupInputSelection(point.unknown10, -1, 0);
      GfMenuObject::enableFSInput(2);
      GfMenuObjOperationInfo::add(point.unknown10, 0, 0, 0);
      openZoneScrollBar(point.searchChild("LAY_zone_scroll_bar"));
    } else {
      unknown163(main.searchChild("LAY_point_sellect"), 0x103, 0);
    }
  }
  return true;
}

bool GfMenuObjWorldMap::seqTexDelete() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  if (unknown690) {
    GfMenuObjUtil::setChildDisp(main.unknown10, unknown694.c_str(), false);
    unknown6b8->clear();
    closeIconTable(main, unknown6c0);
    unknown300.fill(MapJumpInfo());
    GfFieldGimmick::get()->m_gmkLocatorAtlas.dispose();
    mm::mtl::safeRelease(unknown2e0);
    deleteMapImage();
  }
  ui::UIObjectAcc(main.searchChild("LAY_floor")).setDisp(false);
  return true;
}

bool GfMenuObjWorldMap::seqTexDeleteWait() { return true; }

bool GfMenuObjWorldMap::seqTexLoad() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  GfDataMap::getMapResourceNameByMapID(GfMenuReference::getReferenceWorldMapID());
  u32 floor = getFloor();
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MAP_INFO);
  const char *level = Bdat::getVal(bdat, "level_name", floor).valueString;
  u16 condition = Bdat::getVal(bdat, "condition", floor).valueU16;
  if (condition != 0 && GfGameCond::isGameCond(condition)) {
    level = Bdat::getVal(bdat, "level_name2", floor).valueString;
  }
  mm::mtl::FixStr<32> path;
  path.format("%s_map", level);
  mm::mtl::FixStr<32> name;
  name.format("%s%d", "IMG_floor", floor);
  ui::UIStreamManager::get()->createImage(name, main.searchChild("LAY_floor"), path.c_str(), 0);
  unknown690 = true;
  unknown694 = name;
  main.setDispChild(false, "LAY_frame_cursor");
  return true;
}

bool GfMenuObjWorldMap::seqTexLoadWait() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  ui::UIObjectAcc floor(main.searchChild("LAY_floor"));
  return !floor.isStreaming();
}

bool GfMenuObjWorldMap::seqGimik() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  if (GfFieldGimmick::get()->m_gmkLocatorAtlas.m_createInfo.unknown00 <= 0 || !(nullptr == GfFieldGimmick::get()->m_gmkLocatorAtlas.unknown438)) {
    return false;
  }
  if (unknown2f60) {
    const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
    unknown2f60 = GfFieldGimmick::get() != nullptr && GfFieldGimmick::get()->m_gmkLocatorAtlas.isBelongToCurMap(position);
  }
  setupIconTable(main, unknown6c0, unknown2f0, unknown2f14, unknown2f20, unknown2f30, unknown2f60);
  for (u32 node = 0; node < 10; node++) {
    for (u32 i = 0; i < unknown6c0[node].size(); i++) {
      unknown6b8->addObject(unknown6c0[node][i]);
    }
  }
  if (unknown2f0->m_groupMode) {
    for (u32 i = 0; i < unknown2f0->getSize(); i++) {
      unknown2f0->getContents(i).unknown10 = -1;
      for (u32 j = 0; j < unknown6b8->getSize(); j++) {
        if (unknown300[i].unknown00 == unknown6b8->getObject(j)) {
          unknown2f0->getContents(i).unknown10 = j;
          break;
        }
      }
    }
  }
  updateDispIconNode();
  return true;
}

void GfMenuObjWorldMap::closeIconTable(ui::UIObjectAcc &, mm::mtl::FixedArray<mm::mtl::FixedVector<u32, 256>, 10> &icons) {
  for (mm::mtl::FixedVector<u32, 256> *node = icons.begin(); node != icons.end(); ++node) {
    for (u32 *it = node->begin(); it != node->end(); ++it) {
      ui::UIObjectAcc icon(*it);
      if (icon.isValid() && !icon.isTerm()) {
        icon.setTerm();
      }
    }
    node->clear();
  }
}

void GfMenuObjWorldMap::getFloorAABB(u32 map, u32 floor, mm::Aabb &aabb, mm::Pnt<s16> &center) {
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

u32 GfMenuObjWorldMap::getFieldSkillFromGimmik(u8 *bdat, u32 id, u32 type) {
  if (type == 3 || type == 4) {
    mm::mtl::FixStr<32> name;
    for (int i = 1; i <= 5; i++) {
      name.format("FSID%d", i);
      if (Bdat::getMember(bdat, name.c_str()) != nullptr) {
        u16 skill = Bdat::getValCheck(bdat, name.c_str(), id, gmk::BDAT_TYPE_UNKNOWN_2);
        if (skill != 0 && GfDataFieldSkill::isFieldSkillSettingAccessed(skill) && !GfDataFieldSkill::isFieldSkillSettingComplete(skill)) {
          return skill;
        }
      }
    }
    return 0;
  }
  // Decision 2026-11-14 #8: the game keeps the raw FSID2 value in x22 and its 16-bit extension in w21 (0x71004ee2fc-0x71004ee308),
  // so the raw u16 and the widened u32 are two variables; the test reads the raw one.
  u16 fsid2 = Bdat::getValCheck(bdat, "FSID2", id, gmk::BDAT_TYPE_UNKNOWN_2);
  u32 skill = fsid2;
  if (Bdat::getMember(bdat, "FSID") != nullptr && (!fsid2 || GfDataFieldSkill::isFieldSkillSettingComplete(fsid2))) {
    skill = static_cast<u16>(Bdat::getValCheck(bdat, "FSID", id, gmk::BDAT_TYPE_UNKNOWN_2));
  }
  return skill;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether the icon of a jump point has to be linked to its list entry. User: setupIconTable (0x71004ed5c8), which tests both values as one (0x71004edd9c); the reference parameter lets the
// member be read ahead of the first test. Forms tried without the helper (714 instructions in the game): `&&` written in the test (713), with the member in a bool local (713), `&` (717).
static inline bool isGroupJump(bool isJump, const GfMenuZoneMapList &list) { return isJump && list.m_groupMode; }

void GfMenuObjWorldMap::setupIconTable(ui::UIObjectAcc &acc, mm::mtl::FixedArray<mm::mtl::FixedVector<u32, 256>, 10> &icons, GfMenuZoneMapList *list, mm::Pnt<s16> pos, mm::Vec2 scale,
                                       mm::Pnt<s16> center, bool isPlayer) {
  if (!list->m_groupMode) {
    list->clear();
  }
  unknown320->clear();
  unknown328->clear();
  const GfGmkLocatorAtlas &atlas = GfFieldGimmick::get()->m_gmkLocatorAtlas;
  if (atlas.m_createInfo.unknown00 > 0) {
    int count = atlas.unknown410.size();
    for (int i = 0; i != count; i++) {
      const GfGmkLocators &locators = atlas.unknown410[i];
      for (const GfGmkLocator &locator : locators.unknown00) {
        const gmk::AGmkBase *gimmick = locator.getBindedGmk();
        if (gimmick == nullptr) {
          continue;
        }
        gmk::GmkType type = gimmick->getGmkType();
        u8 *bdat = gimmick->getBindedBdatFp();
        u32 id = gimmick->m_createInfo.unknown18;
        u32 iconType = 0;
        switch (type) {
        case gmk::GMK_TYPE_NPC:
        case gmk::GMK_TYPE_ROUTED_NPC:
        case gmk::GMK_TYPE_TBOX:
        case gmk::GMK_TYPE_MAP_GIMMICK:
        case gmk::GMK_TYPE_JUMP:
        case gmk::GMK_TYPE_WARP: {
          iconType = 1;
          u32 skill = getFieldSkillFromGimmik(bdat, id, type);
          if (skill == 0) {
            if (type == gmk::GMK_TYPE_NPC && GfGmkLocator::isShop(*gimmick)) {
              iconType = 5;
              break;
            }
            continue;
          }
          if (!GfDataFieldSkill::isFieldSkillSettingAccessed(skill) || GfDataFieldSkill::isFieldSkillSettingComplete(skill)) {
            continue;
          }
          iconType = 8;
        } break;
        case gmk::GMK_TYPE_LANDMARK:
          iconType = Bdat::getVal(bdat, "category", id).valueU8 > 1;
          if (GfGameFlag::getLocal(1, id + FLAG_UNKNOWN_51161) != 1) {
            continue;
          }
          break;
        case gmk::GMK_TYPE_COLLECTION:
          iconType = 2;
          break;
        case gmk::GMK_TYPE_SALVAGE:
          iconType = 4;
          break;
        case gmk::GMK_TYPE_KIZUNA_TALK:
          if (!static_cast<const gmk::GmkKizunaTalk *>(gimmick)->getBdatInfo()->isCondMatched()) {
            continue;
          }
          iconType = 3;
          break;
        case gmk::GMK_TYPE_MAP_JUMP:
          break;
        default:
          if (!GfGmkLocator::isShop(*gimmick)) {
            continue;
          }
          iconType = 5;
          break;
        }
        bool isJump = iconType == 0;
        if (iconType == 0 || iconType == 1) {
          if (unknown40->m_groupMode) {
            u16 group = Bdat::getVal(bdat, "menuGroup", id).valueU16;
            if (group != unknown40->getContents(unknown40->getIndex(false)).unknown00 || Bdat::getVal(bdat, "menuMapImage", id).valueU16 != unknown2f80) {
              continue;
            }
          }
        } else if (iconType == 2 || iconType == 3 || iconType == 4 || iconType == 8) {
          if (unknown40->m_groupMode && Bdat::getMember(bdat, "menuMapImage") != nullptr) {
            u16 image = Bdat::getVal(bdat, "menuMapImage", id).valueU16;
            if (image != 0 && unknown2f80 != image) {
              continue;
            }
          }
        }
        u32 posNum = locator.getPosNum();
        for (u32 j = 0; j < posNum; j++) {
          mm::Vec3 position = *locator.getPos(j);
          s16 transX = 0;
          s16 transY = 0;
          if (isJump) {
            if (gimmick->getGmkType() == gmk::GMK_TYPE_LANDMARK) {
              if (!static_cast<const gmk::GmkLandmark *>(gimmick)->isFound()) {
                continue;
              }
            } else if (gimmick->getGmkType() != gmk::GMK_TYPE_MAP_JUMP) {
              continue;
            }
            u16 jump = Bdat::getVal(bdat, "MAPJUMPID", id).valueU16;
            if (jump == 0) {
              continue;
            }
            transX = Bdat::getVal(bdat, "menu_transX", id).valueS16;
            transY = Bdat::getVal(bdat, "menu_transY", id).valueS16;
            if (!list->m_groupMode) {
              MenuZoneMapInfo info;
              info.unknown00 = jump;
              info.unknown04 = Bdat::getVal(bdat, "MSGID", id).valueU16;
              info.unknown08 = Bdat::getVal(bdat, "stoff_cndID", id).valueU16;
              info.unknown0c = iconType;
              info.unknown10 = icons[iconType].size();
              list->addContents(info);
            }
            gmk::GmkForm form(nullptr);
            u8 *mapJump = GfDataBdat::getFP(BDAT_SYS_MAP_JUMP_LIST);
            gmk::GmkForm::CreateInfo info;
            info.unknown08 = -1;
            info.unknown0c = false;
            info.m_gmkSet = const_cast<gmk::GmkSet *>(atlas.unknown60);
            info.unknown08 = Bdat::getVal(mapJump, "FormationId", jump).valueU16 - 1;
            form.create(info);
            mm::Vec3 formPosition;
            f32 rotY;
            form.getPosRotY(formPosition, rotY, 0);
            position = formPosition;
            form.dispose();
          } else {
            if (iconType == 1) {
              MenuZoneMapInfo info;
              info.unknown04 = Bdat::getVal(bdat, "MSGID", id).valueU16;
              info.unknown08 = 0;
              info.unknown0c = 1;
              info.unknown10 = icons[iconType].size();
              unknown320->addContents(info);
              transX = Bdat::getVal(bdat, "menu_transX", id).valueS16;
              transY = Bdat::getVal(bdat, "menu_transY", id).valueS16;
            } else if (iconType == 8) {
              MenuZoneMapInfo info;
              u32 skill = getFieldSkillFromGimmik(bdat, id, type);
              if (skill != 0) {
                info.unknown00 = skill;
                info.unknown0c = 8;
                info.unknown10 = icons[iconType].size();
                unknown328->addContents(info);
              }
            }
          }
          mm::Vec2 offset = mm::Vec2(position.x - center.x, position.z - center.y) * 2.0f;
          mm::Pnt<s16> iconPos;
          mm::Vec2 ratio(scale);
          iconPos.x = pos.x + transX + static_cast<s16>(ratio.x * offset.x);
          iconPos.y = pos.y + transY + static_cast<s16>(ratio.y * offset.y);
          u32 handle = setupIconTableSub(acc, icons[iconType], iconType, iconPos, scale);
          if (isGroupJump(isJump, *list)) {
            for (u32 k = 0; k < list->getSize() && unknown300.size() > k; k++) {
              if (list->getContents(k).unknown00 == id) {
                unknown300[k].unknown00 = handle;
              }
            }
          }
        }
      }
    }
    u32 map = GfMenuReference::getReferenceWorldMapID();
    if (map == GfGameManager::getMapID()) {
      // Inferred role: locator data types of the icons drawn over the current map; original name unknown.
      static const u32 unknown006[3] = {0, 3, 1};
      // Inferred role: icon node of each of these types; original name unknown.
      static const u32 unknown007[3] = {6, 7, 6};
      for (u32 i = 0; i < 3; i++) {
        u32 type = unknown006[i];
        u32 num = GfMenuLocation::getLocatorDataNum(type);
        for (u32 j = 0; j < num; j++) {
          GfMenuLocation::LocatorData data;
          if (GfMenuLocation::getLocatorData(type, j, data, map, true) && data.unknown1c == map && data.unknown00.x > unknown2f40.min.x && data.unknown00.x < unknown2f40.max.x &&
              data.unknown00.y > unknown2f40.min.y && data.unknown00.y < unknown2f40.max.y && data.unknown00.z > unknown2f40.min.z && data.unknown00.z < unknown2f40.max.z &&
              static_cast<u32>(data.unknown14 - 455) < 3) {
            // Unlike the other icons, y comes before x here.
            mm::Pnt<s16> iconPos;
            f32 y = (data.unknown00.z - center.y) * 2.0f;
            iconPos.y = pos.y + static_cast<s16>(scale.y * y);
            f32 x = (data.unknown00.x - center.x) * 2.0f;
            iconPos.x = pos.x + static_cast<s16>(scale.x * x);
            u32 node = unknown007[static_cast<int>(data.unknown14 - 455u)];
            u32 handle = setupIconTableSub(acc, icons[node], node, iconPos, scale);
            ui::UIObjectAcc icon(handle);
            if (data.unknown14 == 457) {
              icon.setImageIndex(9);
            } else if (data.unknown14 == 456) {
              icon.setImageIndex(11);
            }
          }
        }
      }
    }
    if (isPlayer) {
      const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
      mm::Pnt<s16> iconPos;
      f32 x = (position.x - center.x) * 2.0f;
      iconPos.x = pos.x + static_cast<s16>(scale.x * x);
      f32 y = (position.z - center.y) * 2.0f;
      iconPos.y = pos.y + static_cast<s16>(scale.y * y);
      setupIconTableSub(acc, icons[9], 9, iconPos, scale);
    }
  }
}

u32 GfMenuObjWorldMap::setupIconTableSub(ui::UIObjectAcc &acc, mm::mtl::FixedVector<u32, 256> &icons, u32 type, mm::Pnt<s16> pos, mm::Vec2) {
  // Inferred role: image index of the icon of each node; original name unknown.
  static const u32 unknown002[10] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 0};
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
  }
  return handle;
}

const char *GfMenuObjWorldMap::getIconNodeName(u32 type) { return nd_lay_icon_node_tbl[type]; }

bool GfMenuObjWorldMap::chkFloor(u32, u32) { return true; }

void GfMenuObjWorldMap::setupZoneMap(ui::UIObjectAcc &, GfMenuZoneMapList *, ui::UISelectObjList *, bool) {}

bool GfMenuObjWorldMap::seqTexDraw() {
  ui::UIObjectAcc main(ui::UIObjectAcc(unknown18).searchChild("LAY_main"));
  mm::mtl::FixStr<32> name(unknown694);
  ui::UIObjectAcc image(main.searchDuplicatedChild(name.c_str(), 0));
  if (image.isValid()) {
    ui::UIObjectAcc zoneMap(main.searchChild("LAY_zonemap"));
    mm::Rect<s16> mask;
    zoneMap.getLayoutRect("mnu018_area_mask", mask);
    mm::Rect<s16> rect;
    image.getRect(rect, 3);
    mm::Pnt<s16> center;
    center.x = mask.x + mask.width / 2;
    center.y = mask.y + mask.height / 2;
    image.setPosCenter(center);
    unknown2f14 = center;
    mm::Vec2 scale(mask.width, mask.height);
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
    image.setScale(scale);
    unknown2f20 = scale;
    image.setRot(3.1415927f);
    u32 map = GfMenuReference::getReferenceWorldMapID();
    u32 floor = getFloor();
    mm::Aabb aabb;
    getFloorAABB(map, floor, aabb, unknown2f30);
    unknown2f40 = aabb;
    GfGmkLocatorAtlas::CreateInfo info;
    info.unknown00 = map;
    info.unknown04 = floor;
    info.unknown10 = aabb;
    GfFieldGimmick::get()->m_gmkLocatorAtlas.create(info);
    unknown2f60 = false;
    if (GfGameManager::getMapID() == map) {
      const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
      unknown2f60 = aabb.unknown011(position);
    }
  }
  return true;
}

// The cursor text and the field skill panel of the zone map, shown with the given opacities. A macro because the accessors live to the end of the caller's scope: case 6 destroys them after the
// cursor sound, so a function cannot hold its block, and a static inline function for the three hiding blocks gives 782 instructions (accessor argument) or 785 (handle argument) against the game's
// 784.
// Inferred macro name; macros leave no trace in the binary.
#define GF_WORLD_MAP_ZONE_INFO_ALPHA(handle, textAlpha, skillAlpha)                                                                                                                                    \
  ui::UIObjectAcc text(handle, "LAY_frame_cursor_text");                                                                                                                                               \
  text.setAlpha(textAlpha);                                                                                                                                                                            \
  ui::UIObjectAcc skill(handle, "LAY_field_skill");                                                                                                                                                    \
  skill.setAlpha(skillAlpha)

// Ruling 8: the two field skill blocks of case 6 and the two zoom blocks of case 8 are written out. A file-local static inline helper for one field skill gives 785 instructions against the game's
// 784; one for the zoom gives 782.
void GfMenuObjWorldMap::ZoneMapListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjWorldMap->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    unknown0c = 0;
    unknown10 = 0;
    GF_WORLD_MAP_ZONE_INFO_ALPHA(acc.unknown10, 0.0f, 0.0f);
    return;
  }
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableInput(handle);
      GfMenuObjOperationInfo::add(acc.unknown10, acc.searchChild("LAY_icon_filter"), 0, 0);
      bool isOn = (m_menuObjWorldMap->unknown2f84 & 1) != 0;
      GfMenuObjOperationInfo::changeText(acc.searchChild("LAY_icon_filter"), 0xb, isOn);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xc, m_menuObjWorldMap->unknown2e8 < 2.0f);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xd, 1.0f < m_menuObjWorldMap->unknown2e8);
    }
    return;
  case 6: {
    u32 index = event.unknown08;
    sendEvent(owner.searchChild("LAY_point_sellect"), GfMenuTypes::unknown003_257, index, 0);
    bool isText = false;
    bool isSkill = false;
    if (static_cast<int>(index) >= 0) {
      int object = m_menuObjWorldMap->unknown6b8->getObject(index);
      int type = -1;
      int node = -1;
      for (int i = 0; i < 10; i++) {
        for (u32 j = 0; j < m_menuObjWorldMap->unknown6c0[i].size(); j++) {
          if (object == m_menuObjWorldMap->unknown6c0[i][j]) {
            type = i;
            node = j;
            break;
          }
        }
      }
      if (node != -1 && type == 1) {
        for (u32 i = 0; i < m_menuObjWorldMap->unknown320->getSize(); i++) {
          const MenuZoneMapInfo &info = m_menuObjWorldMap->unknown320->getContents(i);
          if (info.unknown10 == node) {
            ui::UIObjectAcc cursor(acc.unknown10, "TXT_frame_cursor");
            cursor.setText(ui::UIStr(GfDataBdat::getFP(0x174), info.unknown04));
            isText = true;
          }
        }
      } else if (node != -1 && type == 8) {
        for (u32 i = 0; i < m_menuObjWorldMap->unknown328->getSize(); i++) {
          const MenuZoneMapInfo &info = m_menuObjWorldMap->unknown328->getContents(i);
          if (info.unknown10 == node) {
            u8 *bdat = GfDataBdat::getFP(0x60);
            MenuFieldSkill skill;
            m_menuObjWorldMap->m_menuFieldSkillList->clear();
            s16 id1 = Bdat::getValCheck(bdat, "FieldSkillID1", info.unknown00, 2);
            if (id1 != 0) {
              u32 skillId = static_cast<u16>(id1);
              ui::UIObjectAcc base(acc.unknown10, "IMG_field_skill_base@01");
              skill.unknown00 = id1;
              skill.unknown02 = Bdat::getValCheck(bdat, "FieldSkillLevel1", info.unknown00, 1);
              m_menuObjWorldMap->m_menuFieldSkillList->addContents(skill);
              if (static_cast<u32>(m_menuObjWorldMap->getTotalFieldSkillLv(skillId)) < skill.unknown02) {
                base.startAnimationFromIndex(1, false);
              } else {
                base.startAnimationFromIndex(2, false);
              }
            }
            s16 id2 = Bdat::getValCheck(bdat, "FieldSkillID2", info.unknown00, 2);
            if (id2 != 0) {
              u32 skillId = static_cast<u16>(id2);
              ui::UIObjectAcc base(acc.unknown10, "IMG_field_skill_base@02");
              skill.unknown00 = id2;
              skill.unknown02 = Bdat::getValCheck(bdat, "FieldSkillLevel2", info.unknown00, 1);
              m_menuObjWorldMap->m_menuFieldSkillList->addContents(skill);
              if (static_cast<u32>(m_menuObjWorldMap->getTotalFieldSkillLv(skillId)) < skill.unknown02) {
                base.startAnimationFromIndex(1, false);
              } else {
                base.startAnimationFromIndex(2, false);
              }
            }
            isSkill = true;
          }
        }
      }
    }
    GF_WORLD_MAP_ZONE_INFO_ALPHA(acc.unknown10, isText ? 1.0f : 0.0f, isSkill ? 1.0f : 0.0f);
    if (index != 0xffffffff) {
      if (unknown10 == 1) {
        unknown10 = 0;
      } else {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    return;
  }
  case 8:
    switch (event.unknown0c) {
    case 0xc:
      m_menuObjWorldMap->unknown2e8 += 0.25f;
      if (m_menuObjWorldMap->unknown2e8 > 2.0f) {
        m_menuObjWorldMap->unknown2e8 = 2.0f;
        GfMenuObjUtil::playSECommon(2);
      } else {
        GfMenuObjUtil::playSE(0x37);
      }
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xc, m_menuObjWorldMap->unknown2e8 < 2.0f);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xd, 1.0f < m_menuObjWorldMap->unknown2e8);
      GfMenuObject::changePointerRegionScale(acc.unknown10, m_menuObjWorldMap->unknown2e8);
      break;
    case 0xd:
      m_menuObjWorldMap->unknown2e8 -= 0.25f;
      if (m_menuObjWorldMap->unknown2e8 < 1.0f) {
        m_menuObjWorldMap->unknown2e8 = 1.0f;
        GfMenuObjUtil::playSECommon(2);
      } else {
        GfMenuObjUtil::playSE(0x38);
      }
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xc, m_menuObjWorldMap->unknown2e8 < 2.0f);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xd, 1.0f < m_menuObjWorldMap->unknown2e8);
      GfMenuObject::changePointerRegionScale(acc.unknown10, m_menuObjWorldMap->unknown2e8);
      break;
    }
    return;
  case 10: {
    ui::UIObjectAcc cursor(acc.unknown10, "IMG_areacursor");
    s16 x;
    s16 y;
    unknown191(event, x, y);
    if (m_menuObjWorldMap->unknown2e0 == nullptr) {
      cursor.setPosCenter(mm::Pnt<s16>(x, y));
    } else {
      f32 scale = event.unknown10_f32;
      bool immediate = event.unknown0c_u16 == 1;
      m_menuObjWorldMap->unknown2e0->movePoint(mm::Pnt<s16>(x, y), immediate);
      m_menuObjWorldMap->unknown2e0->setScale(scale, true);
    }
    return;
  }
  case 0x101: {
    u32 object = m_menuObjWorldMap->refreshZoneMap(m_menuObjWorldMap->unknown2f0->getIndex(false));
    if (object != 0) {
      ui::UIObjectAcc icon(object);
      mm::Pnt<s16> pos;
      icon.getPosCenter(pos);
      GfMenuObject::changePointerPos(handle, pos);
      ui::EventData move;
      move.unknown00 = 10;
      move.unknown08_u16 = pos.x;
      move.unknown0a = pos.y;
      move.unknown0c_u16 = 1;
      move.unknown10_f32 = m_menuObjWorldMap->unknown2e8;
      ui::UIManager::get()->requestObjectEvent(handle, move, 0.0f);
      GF_WORLD_MAP_ZONE_INFO_ALPHA(acc.unknown10, 0.0f, 0.0f);
    }
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xc, m_menuObjWorldMap->unknown2e8 < 2.0f);
    GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 0xd, 1.0f < m_menuObjWorldMap->unknown2e8);
    return;
  }
  case 0x103: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 1;
    param.unknown00 = 0.3f;
    param.unknown04 = 1;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown10 = 1;
    return;
  }
  case 0x104: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 0.3f;
    param.unknown04 = 2;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    acc.setDisp(false);
    GfMenuObject::disableInput(handle);
    GfMenuObjOperationInfo::remove(acc.unknown10, acc.searchChild("LAY_icon_filter"), 0, 0);
    GF_WORLD_MAP_ZONE_INFO_ALPHA(acc.unknown10, 0.0f, 0.0f);
    return;
  }
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjWorldMap>(const mm::mtl::Delegate<bool()> *);
