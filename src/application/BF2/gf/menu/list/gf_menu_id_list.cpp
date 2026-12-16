#include "gf/menu/list/gf_menu_id_list.h"

#include <functional>

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/mercenaries/gf_game_mercenaries.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"

namespace gf {

// Inferred role: first mercenary zone; original name unknown.
constexpr u32 MERCENARY_ZONE_UNKNOWN_1 = 1;
// Inferred role: last mercenary zone; original name unknown.
constexpr u32 MERCENARY_ZONE_UNKNOWN_7 = 7;

// Inferred role: mercenary zone; original type name unknown.
struct unknown094 {
  u32 unknown00; // Inferred role: zone; original member name unknown.
  u32 unknown04; // Inferred role: condition; original member name unknown.
};

// Inferred role: mercenary zone to menu condition table; original table name unknown.
static const unknown094 unknown095[] = {
    {1, 25},
    {2, 26},
    {3, 27},
    {4, 28},
    {5, 29},
    {6, 30},
    {7, 31},
};

GfMenuIDList::GfMenuIDList() {}

GfMenuIDList::~GfMenuIDList() { ; }

GfMenuIDList *GfMenuIDList::create() {
  // __LINE__ must be 52 as in the original source: it is the line argument of operator new.
#line 52
  GfMenuIDList *list = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuIDList();
  list->addRef();
  return list;
}

void GfMenuIDList::setupMercenaryZoneList(const SetupParam &param, bool isCondition) {
  SetupParam setupParam = param;
  UIListInfo<MenuID>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), setupParam);
  if (isCondition) {
    for (u32 i = 0; i < sizeof(unknown095) / sizeof(unknown095[0]); i++) {
      if (GfMenuObjUtil::getMenuCondition(unknown095[i].unknown04)) {
        mm::mtl::FixedVector<u16, 500> missions;
        u32 zone = unknown095[i].unknown00;
        GfGameMercenaries::getZoneMission(missions, zone);
        if (!missions.empty()) {
          MenuID id = {zone};
          addContents(id);
        }
      }
    }
  } else {
    for (u32 zone = MERCENARY_ZONE_UNKNOWN_1; zone <= MERCENARY_ZONE_UNKNOWN_7; zone++) {
      mm::mtl::FixedVector<u16, 500> missions;
      GfGameMercenaries::getZoneMission(missions, zone);
      if (!missions.empty()) {
        MenuID id = {zone};
        addContents(id);
      }
    }
  }
}

void GfMenuIDList::setupMissionListFromZone(const SetupParam &param, u32 zone) {
  mm::mtl::FixedVector<u16, 500> missions;
  GfGameMercenaries::getZoneMission(missions, zone);
  SetupParam setupParam = param;
  UIListInfo<MenuID>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), setupParam);
  if (isValid()) {
    MenuID id = {};
    for (u32 i = 0; i < missions.size(); i++) {
      id.unknown00 = *missions.at(i);
      addContents(id);
    }
    sort(sortMissionComplete);
  }
}

bool GfMenuIDList::sortMissionComplete(const MenuID &mission, const MenuID &other) {
  bool isComplete = GfDataMercenaries::isOrderOnlyOne(mission.unknown00) && GfDataMercenaries::isMissionCompleteFlag(mission.unknown00);
  bool isOtherComplete = GfDataMercenaries::isOrderOnlyOne(other.unknown00) && GfDataMercenaries::isMissionCompleteFlag(other.unknown00);
  if (isComplete != isOtherComplete) {
    return !isComplete;
  }
  return mission.unknown00 < other.unknown00;
}

void GfMenuIDList::setupTeamList(const SetupParam &param) {
  mm::mtl::FixedVector<u16, 3> teams;
  u32 teamNum = GfDataMercenaries::getTeamNum();
  for (u32 team = 1; team <= teamNum; team++) {
    teams.push_back(team);
  }
  UIListInfo<MenuID>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
  if (isValid()) {
    MenuID id = {};
    for (u32 i = 0; i < teams.size(); i++) {
      id.unknown00 = *teams.at(i);
      addContents(id);
    }
  }
}

// The change table (BDAT_MNU_SHOP_CHANGE) row of a shop lists its task sets: DefTaskSetN always, AddTaskSetN when the game condition AddConditionN holds.
void GfMenuIDList::setupExcTaskListFromShop(const SetupParam &param, u32 shop) {
  UIListInfo<MenuID>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
  u8 *shopBdat = GfDataBdat::getFP(BDAT_MNU_SHOP_LIST);
  u8 *changeBdat = GfDataBdat::getFP(BDAT_MNU_SHOP_CHANGE);
  if (GfMenuBdat::isValidBdatID(shopBdat, shop)) {
    Bdat::uVal shopType = Bdat::getVal(shopBdat, "ShopType", shop);
    u16 table = Bdat::getVal(shopBdat, "TableID", shop).valueU16;
    if (shopType.valueU8 == 1 && table) {
      mm::mtl::FixStr<32> name;
      MenuID id = {};
      u32 index = 1;
      name.format("DefTaskSet%d", index);
      while (Bdat::getMember(changeBdat, name.c_str()) != nullptr) {
        index++;
        id.unknown00 = Bdat::getVal(changeBdat, name.c_str(), table).valueU16;
        if (id.unknown00 != 0) {
          addContents(id);
        }
        name.format("DefTaskSet%d", index);
      }
      index = 1;
      name.format("AddTaskSet%d", index);
      while (Bdat::getMember(changeBdat, name.c_str()) != nullptr) {
        mm::mtl::FixStr<32> condition;
        condition.format("AddCondition%d", index);
        if (GfGameCond::isGameCond(Bdat::getVal(changeBdat, condition.c_str(), table).valueU16)) {
          id.unknown00 = Bdat::getVal(changeBdat, name.c_str(), table).valueU16;
          if (id.unknown00 != 0) {
            addContents(id);
          }
        }
        index++;
        name.format("AddTaskSet%d", index);
      }
    }
  }
}

} // namespace gf
