#include "gf/game/gf_game_util.h"

#include <math.h>
#include <stdarg.h>

#include "battle/data_manager_battle.h"
#include "bdat.h"
#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_blade.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_chrenparam.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_maplist.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_achievement.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_develop.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_driver_skill.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_event.h"
#include "gf/data/gf_data_field_skill.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_hana.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_nanakoori.h"
#include "gf/data/gf_data_npc.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_item_handle.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_event.h"
#include "gf/field/gf_field_exec_cmd_turn.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_field_locator.h"
#include "gf/field/gf_field_manager.h"
#include "gf/field/gf_field_time.h"
#include "gf/field/gf_field_weather.h"
#include "gf/field/gf_real_time.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_player_formation.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/gf_game_voice.h"
#include "gf/game/kizunaring/gf_kizunaring_manager.h"
#include "gf/game/mercenaries/gf_game_mercenaries.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_target.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/object/component/behavior/gf_com_behavior_event.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/component/enemy/gf_behavior_enemy_field.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_enemy_state_id.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_append_info.h"
#include "gf/object/gf_init_param.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gf/util/gf_equip_util.h"
#include "gf/util/gf_item_util.h"
#include "gf/util/gf_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_collection.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_door.h"
#include "gmk/gmk_elevator.h"
#include "gmk/gmk_enemy/gmk_enemy.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_event.h"
#include "gmk/gmk_jump.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_map_gimmick.h"
#include "gmk/gmk_map_obj.h"
#include "gmk/gmk_mob/gmk_mob.h"
#include "gmk/gmk_mob/gmk_routed_mob.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "gmk/gmk_npc/gmk_npc_manager.h"
#include "gmk/gmk_npc/gmk_routed_npc.h"
#include "gmk/gmk_precious.h"
#include "gmk/gmk_salvage.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_tbox.h"
#include "gmk/gmk_warp.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"
#include "mm_mtl/vector.h"

namespace gf {

bool GfGameUtilCloudSea::isEnableChangeInn() {
  u32 map = GfGameManager::getMapID();
  if (map == 0) {
    return false;
  }

  u32 condition = GfBdatMaplist::get()->getMaplistebb_inn_cndID(map);
  if (condition == 0) {
    return false;
  }

  return GfGameCond::isGameCond(condition);
}

void GfGameUtilCloudSea::setInnCloudSea(CLOUD_SEA cloudSea) {
  GfDataMap::setCloudType(GfGameManager::getMapID(), cloudSea);
  GfFieldWeather::setCloudSea(GfGameManager::getMapID(), cloudSea);
}

CLOUD_SEA GfGameUtilCloudSea::getCloudSea() { return GfFieldWeather::getCurrentCloudSea(); }

enum {
  GAME_UNKNOWN_2695 = 2695, // Inferred role: game cond metsu without crystal; original name unknown.
};

enum {
  PRECIOUS_CATEGORY_UNKNOWN_28 = 28, // Inferred role: precious category of the owner bonus items; original enumerator name unknown.
};

enum {
  STATS_UNKNOWN_54 = 0x36, // Inferred role: stats money; original name unknown.
  STATS_UNKNOWN_55 = 0x37, // Inferred role: stats party money; original name unknown.
  STATS_UNKNOWN_56 = 0x38, // Inferred role: stats party money count; original name unknown.
};

enum {
  BELONGING_UNKNOWN_1 = 1, // Inferred role: belonging first; original name unknown.
  BELONGING_UNKNOWN_2 = 2, // Inferred role: belonging second; original name unknown.
};

enum {
  SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1001 = 1001, // Inferred role: scenario flag without crystal first; original name unknown.
  SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1030 = 1030, // Inferred role: scenario flag without crystal last; original name unknown.
};

constexpr u32 WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_18 = 18; // Inferred role: weapon type event battle idle first; original name unknown.
constexpr u32 WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_19 = 19; // Inferred role: weapon type event battle idle second; original name unknown.

constexpr u32 ETHER_UNKNOWN_999999999 = 999'999'999; // Inferred role: ether max; original name unknown.
constexpr int TRUST_UNKNOWN_16 = 16;                 // Inferred role: trust rank limit; original name unknown.
constexpr u32 TRUST_UNKNOWN_65535 = 0xffff;          // Inferred role: trust point max; original name unknown.
constexpr u32 ACHIEVEMENT_UNKNOWN_5 = 5;             // Inferred role: achievement level max; original name unknown.
constexpr u32 DRIVER_UNKNOWN_3_2 = 3;                // Inferred role: driver skill level max; original name unknown.
constexpr u32 GAME_UNKNOWN_9999 = 9'999;             // Inferred role: game clear count max; original name unknown.
constexpr u32 ACHIEVEMENT_UNKNOWN_300 = 300;         // Inferred role: achievement popup max; original name unknown.
constexpr int PARTY_UNKNOWN_300 = 300;               // Inferred role: party gauge max; original name unknown.
constexpr u32 OBJ_UNKNOWN_768 = 768;                 // Inferred role: follow obj max; original name unknown.
constexpr u32 HANDLE_UNKNOWN_8 = 8;                  // Inferred role: saika handle max; original name unknown.
constexpr u32 HANDLE_UNKNOWN_10_2 = 10;              // Inferred role: append handle max; original name unknown.
constexpr u32 DRIVER_UNKNOWN_2_2 = 2;                // Inferred role: driver accessory slot count; original name unknown.
constexpr u32 PARTY_UNKNOWN_3_2 = 3;                 // Inferred role: party driver count; original name unknown.
constexpr u32 SCENARIO_UNKNOWN_3048 = 3'048;         // Inferred role: scenario flag vandamme dead (as in gf_data_util.cpp; tested with `>` in addExpInn, 0x7100349dd4); original name unknown.

static const u32 unknown037[NATION_UNKNOWN_8] = {3, 6, 9, 10, 14, 12, 13, 15}; // Inferred role: nation locations; original name unknown.

// Inferred role: row of BDAT_FLD_WILDCARD_DATA holding the action window message of each gimmick type, -1 when the type has none; original name unknown.
static const int unknown038[gmk::GMK_TYPE_NUM] = {-1, -1, -1, 21, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 24,
                                                  -1, -1, 22, 23, -1, -1, 29, 28, 27, 26, -1, -1, 36, 25, -1, -1, -1, -1, 21, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

enum {
  ACTIONWINDOW_UNKNOWN_21 = 21, // Inferred role: row of the npc action window message with a model; original name unknown.
  ACTIONWINDOW_UNKNOWN_23 = 23, // Inferred role: row of the treasure box action window message; original name unknown.
  ACTIONWINDOW_UNKNOWN_28 = 28, // Inferred role: row of the npc action window message without a model; original name unknown.
  ACTIONWINDOW_UNKNOWN_45 = 45, // Inferred role: row of the unopened dug treasure box action window message; original name unknown.
};

bool GfGameUtil::isUiGfObjHandleValid(GF_OBJ_HANDLE *handle) {
  if (handle == unknown020) {
    return false;
  }

  GfObjAcc objAcc(handle);
  return objAcc.isValid() && !objAcc.isDestroy() && !objAcc.testFlag(OBJ_FLAG_UNKNOWN_17);
}

void GfGameUtil::UiEnemyStatusIconInfo::create(GF_OBJ_HANDLE *handle) {
  unknown00 = false;
  unknown01 = false;
  if (!isUiGfObjHandleValid(handle)) {
    return;
  }

  GfObjAcc objAcc(handle);
  GfObj *obj = objAcc.getObj();
  // The game tests only the low byte of the Detects column (tst w0, #0xff at 0x710034850c) where the accessor returns u32 (it zero-extends the u8 value itself, 0x7100234990): the u8 local is that
  // truncation (an accessor returning u8 loses its own `and` and no longer matches; `static_cast<u8>` in the comparison matches too).
  u8 detects = GfBdatChrEnArrange::get()->getChrEnArrangeDetects(mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->unknown30)->m_enArrangeID);
  unknown00 = detects != 0;
  GfComBehaviorEnemy *behavior = obj->getComponent<GfComBehaviorEnemy>();
  if (behavior != nullptr) {
    unknown01 = behavior->m_behaviorEnemyField.unknown37 != 0;
  }
}

void GfGameUtil::UiActionWindowInfo::create(GF_OBJ_HANDLE *handle) {
  unknown00 = nullptr;
  unknown08 = -1;
  if (!isUiGfObjHandleValid(handle)) {
    return;
  }

  GfObjAcc objAcc(handle);
  unknown00 = Bdat::getFP("fld_actionwindow");
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA);
  switch (objAcc.getType()) {
  case OBJECT_TYPE_NPC: {
    int row = objAcc.isValidModel() ? ACTIONWINDOW_UNKNOWN_21 : ACTIONWINDOW_UNKNOWN_28;
    unknown08 = Bdat::getValCheck(bdat, 1, row, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    break;
  }
  case OBJECT_TYPE_GIMMICK: {
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
    if (gmkInst == nullptr) {
      return;
    }

    switch (gmkInst->getGmkType()) {
    case gmk::GMK_TYPE_TBOX: {
      int row = ACTIONWINDOW_UNKNOWN_23;
      if (static_cast<gmk::GmkTbox *>(gmkInst)->getBdatInfo()->unknown02) {
        if (static_cast<gmk::GmkTbox *>(gmkInst)->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0) {
          row = ACTIONWINDOW_UNKNOWN_45;
        }
      }
      unknown08 = Bdat::getValCheck(bdat, 1, row, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
      break;
    }
    case gmk::GMK_TYPE_MAP_GIMMICK:
      unknown08 = static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "actionwindowID", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
      break;
    default: {
      int row = unknown038[gmkInst->getGmkType()];
      if (Bdat::getIdTop(bdat) > row || row >= Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat)) {
        return;
      }
      unknown08 = Bdat::getValCheck(bdat, 1, row, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
      break;
    }
    }
    break;
  }
  default:
    return;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Used by GfGameUtil::getUiOffsetId (0x71003480c0). Written in the case, as a local reference, or with the object or a reference to it as parameter: 201/202 instructions.
static u16 getEnemyOffsetId(const GfObjSetupEnemy *const &setup) { return GfBdatRsc::get()->getRscEnoffsetID(setup->unknown10); }

int GfGameUtil::getUiOffsetId(GF_OBJ_HANDLE *handle) {
  if (!isUiGfObjHandleValid(handle)) {
    return -1;
  }

  GfObjAcc objAcc(handle);
  switch (objAcc.getType()) {
  case OBJECT_TYPE_ENEMY:
    return getEnemyOffsetId(mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->unknown30));
  case OBJECT_TYPE_NPC:
    return GfDataNpc::getOffsetID(mm::mtl::dynamicCast<GfObjSetupNpc>(GfObjManager::getObjInfo(handle)->unknown30)->unknown10);
  case OBJECT_TYPE_MOB: {
    u8 *bdat = GfDataBdat::getFP(BDAT_RSC_MOB_LIST);
    return static_cast<u16>(Bdat::getValCheck(bdat, "OffsetID", mm::mtl::dynamicCast<GfObjSetupMob>(GfObjManager::getObjInfo(handle)->unknown30)->unknown10, gmk::BDAT_TYPE_UNKNOWN_2));
  }
  case OBJECT_TYPE_GIMMICK: {
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
    if (gmkInst == nullptr) {
      return -1;
    }

    switch (gmkInst->getGmkType()) {
    case gmk::GMK_TYPE_MAP_GIMMICK:
    case gmk::GMK_TYPE_JUMP:
    case gmk::GMK_TYPE_WARP:
    case gmk::GMK_TYPE_DOOR:
      return static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "offsetID", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    case gmk::GMK_TYPE_TBOX:
      if (static_cast<gmk::GmkTbox *>(gmkInst)->getBdatInfo()->unknown02 && static_cast<gmk::GmkTbox *>(gmkInst)->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0) {
        return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x2c, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
      } else {
        u8 *bdat = GfDataBdat::getFP(BDAT_RSC_TBOX_LIST);
        return static_cast<u16>(Bdat::getValCheck(bdat, "offsetID", mm::mtl::dynamicCast<GfObjSetupGimmick>(GfObjManager::getObjInfo(handle)->unknown30)->unknown10, gmk::BDAT_TYPE_UNKNOWN_2));
      }
    case gmk::GMK_TYPE_EVENT:
      return static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "UIOffset", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    case gmk::GMK_TYPE_COLLECTION:
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 7, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    case gmk::GMK_TYPE_SALVAGE:
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x20, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    case gmk::GMK_TYPE_SALVAGE_LOCATOR:
      if (static_cast<gmk::GmkSalvageLocator *>(gmkInst)->getData()->unknown00 == 2) {
        u8 *bdat = GfDataBdat::getFP(BDAT_RSC_TBOX_LIST);
        return static_cast<u16>(Bdat::getValCheck(bdat, "offsetID", mm::mtl::dynamicCast<GfObjSetupGimmick>(GfObjManager::getObjInfo(handle)->unknown30)->unknown10, gmk::BDAT_TYPE_UNKNOWN_2));
      }
      return -1;
    case gmk::GMK_TYPE_GRAVE:
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x27, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    case gmk::GMK_TYPE_KIZUNA_TALK:
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x43, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    case gmk::GMK_TYPE_ELEVATOR: {
      bool isCall = static_cast<gmk::GmkElevator *>(gmkInst)->isCallSwitch(handle);
      return static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), isCall ? "call_offsetID" : "lift_offsetID", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    }
    default:
      return -1;
    }
  }
  default:
    return -1;
  }
}

f32 GfGameUtil::getUiNameDist(GF_OBJ_HANDLE *handle) {
  GfObjAcc objAcc(handle);
  switch (objAcc.getType()) {
  case OBJECT_TYPE_ENEMY:
    return GfFieldManager::getEnemyBaloonRadius();
  case OBJECT_TYPE_NPC:
    return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xd, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  case OBJECT_TYPE_GIMMICK:
    break;
  default:
    return -1.0f;
  }

  gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
  if (gmkInst == nullptr) {
    return -1.0f;
  }

  switch (gmkInst->getGmkType()) {
  case gmk::GMK_TYPE_TBOX: {
    gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmkInst);
    const gmk::GmkTbox::BdatInfo *info = tbox->getBdatInfo();
    if (info->unknown02) {
      return tbox->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0 ? info->unknown04 : info->unknown03;
    }
    return info->unknown03;
  }
  case gmk::GMK_TYPE_EVENT:
    return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xe, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  case gmk::GMK_TYPE_COLLECTION:
    return static_cast<gmk::GmkCollection *>(gmkInst)->getBdatInfo()->unknown00;
  case gmk::GMK_TYPE_SALVAGE:
  case gmk::GMK_TYPE_KIZUNA_TALK:
    return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xd, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  case gmk::GMK_TYPE_SALVAGE_LOCATOR:
    if (static_cast<gmk::GmkSalvageLocator *>(gmkInst)->getData()->unknown00 == 2) {
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xd, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
    }
    return -1.0f;
  case gmk::GMK_TYPE_MAP_GIMMICK: {
    gmk::GmkMapGimmick *mapGimmick = static_cast<gmk::GmkMapGimmick *>(gmkInst);
    if (!mapGimmick->unknown68) {
      return -1.0f;
    }
    return mapGimmick->getBdatInfo()->unknown02;
  }
  case gmk::GMK_TYPE_GRAVE:
    return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0x29, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
  case gmk::GMK_TYPE_JUMP:
    return static_cast<gmk::GmkJump *>(gmkInst)->getBdatInfo()->unknown04;
  case gmk::GMK_TYPE_WARP:
    return static_cast<gmk::GmkWarp *>(gmkInst)->unknown002()->unknown02;
  case gmk::GMK_TYPE_DOOR:
    if (!(objAcc.getAttribute() & 4)) {
      return -1.0f;
    }
    return static_cast<gmk::GmkDoor *>(gmkInst)->getBdatInfo()->unknown04;
  case gmk::GMK_TYPE_ELEVATOR: {
    if (!(objAcc.getAttribute() & 4)) {
      return -1.0f;
    }
    gmk::GmkElevator *elevator = static_cast<gmk::GmkElevator *>(gmkInst);
    if (elevator->isCallSwitch(handle)) {
      return elevator->getBdatInfo()->unknown02;
    }
    return elevator->getBdatInfo()->unknown04;
  }
  default:
    return -1.0f;
  }
}

bool GfGameUtil::isUiNameDistMatch(GF_OBJ_HANDLE *handle) {
  if (isUiGfObjHandleValid(handle)) {
    GfObjAcc objAcc(handle);
    f32 distance = getUiNameDist(handle);
    if (!(distance <= 0.0f)) {
      const mm::Vec3 &position = objAcc.getWorldTransform().unknown00;
      return gmk::DistCond::isMatch(distance * distance, position);
    }
  }

  return false;
}

bool GfGameUtil::isUiInfoIconDistMatch(GF_OBJ_HANDLE *handle) {
  if (isUiGfObjHandleValid(handle)) {
    GfObjAcc objAcc(handle);
    switch (objAcc.getType()) {
    case OBJECT_TYPE_ENEMY:
    case OBJECT_TYPE_NPC:
    case OBJECT_TYPE_GIMMICK:
      break;
    default:
      return false;
    }

    // The game (0x7100348734) reads the bdat value 0xc once for the null and default paths: the two identical statements are merged. A bool set in the
    // case body and tested afterwards also matches (85 instructions), but the game holds no such value.
    f32 distance;
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
    if (gmkInst != nullptr) {
      switch (gmkInst->getGmkType()) {
      case gmk::GMK_TYPE_TBOX:
      case gmk::GMK_TYPE_COLLECTION:
      case gmk::GMK_TYPE_MAP_GIMMICK:
      case gmk::GMK_TYPE_GRAVE:
      case gmk::GMK_TYPE_DOOR:
      case gmk::GMK_TYPE_ELEVATOR:
        distance = getUiNameDist(handle);
        if (!(distance > 0.0f)) {
          return false;
        }
        distance *= Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0x39, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
        break;
      default:
        distance = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xc, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
        break;
      }
    } else {
      distance = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 0, 0xc, gmk::BDAT_TYPE_UNKNOWN_8).valueF32;
    }
    if (!(distance <= 0.0f)) {
      const mm::Vec3 &position = objAcc.getWorldTransform().unknown00;
      return gmk::DistCond::isMatch(distance * distance, position);
    }
  }

  return false;
}

int GfGameUtil::getUiInfoIconBdatId(GF_OBJ_HANDLE *handle) {
  if (!isUiGfObjHandleValid(handle)) {
    return -1;
  }

  int iconType = GfQuestTarget::getIconType(handle, QuestID());
  if (iconType != 0) {
    return gmk::getBdatIdOfQuestTargetIcon(iconType);
  }

  // Every failing path leaves the switches with `break` to the one `return -1` at the end. Written as separate returns, the two returns of the attribute test
  // (453 and -1) are the only users of their blocks and SimplifyCFG hoists them into a select (`tst; csinv`); the game keeps two blocks (0x7100348c9c).
  GfObjAcc objAcc(handle);
  switch (objAcc.getType()) {
  case OBJECT_TYPE_NPC: {
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
    if (gmkInst == nullptr) {
      break;
    }

    switch (gmkInst->getGmkType()) {
    case gmk::GMK_TYPE_NPC:
    case gmk::GMK_TYPE_ROUTED_NPC: {
      u8 *bdat = gmkInst->getBindedBdatFp();
      u32 id = gmkInst->m_createInfo.unknown18;
      QuestID quest(static_cast<u16>(Bdat::getValCheck(bdat, "QuestID", id, gmk::BDAT_TYPE_UNKNOWN_2)), 0);
      if (!quest.empty()) {
        int questIcon = GfQuestTarget::getIconType(handle, quest);
        if (questIcon != 0) {
          return gmk::getBdatIdOfQuestTargetIcon(questIcon);
        }
        if ((objAcc.getAttribute() & 5) == 0) {
          break;
        }
      }
      u16 shop = Bdat::getValCheck(bdat, "ShopID", id, gmk::BDAT_TYPE_UNKNOWN_2);
      if (shop) {
        // The game tests the narrow value (and w8, w0, #0xffff; cbz) and widens it again for the next lookup (and w19, w0, #0xffff, 0x7100348cec).
        u32 shopId = static_cast<u16>(shop);
        return static_cast<u16>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_MNU_SHOP_LIST), "ShopIcon", shopId, gmk::BDAT_TYPE_UNKNOWN_2));
      }
      GfObj *obj = objAcc.getObj();
      if (obj != nullptr) {
        if (GfComBehaviorNpc *npc = obj->getComponent<GfComBehaviorNpc>()) {
          if (npc->m_bdatInfo.isIconTalkBonus()) {
            return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x33, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
          }
        }
      }
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x13, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    }
    case gmk::GMK_TYPE_BLADE:
      return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x13, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    default:
      break;
    }
    break;
  }
  case OBJECT_TYPE_GIMMICK: {
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
    if (gmkInst != nullptr) {
      switch (gmkInst->getGmkType()) {
      case gmk::GMK_TYPE_TBOX: {
        u16 fsId = gmk::getBindedFsId(*gmkInst);
        if (!fsId) {
          return 412;
        }
        return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x14, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
      }
      case gmk::GMK_TYPE_EVENT:
        return static_cast<gmk::GmkEvent *>(gmkInst)->unknown001()->unknown04;
      case gmk::GMK_TYPE_SALVAGE_LOCATOR:
        if (static_cast<gmk::GmkSalvageLocator *>(gmkInst)->getData()->unknown00 == 2) {
          return 412;
        }
        break;
      case gmk::GMK_TYPE_MAP_GIMMICK:
      case gmk::GMK_TYPE_JUMP:
      case gmk::GMK_TYPE_WARP: {
        u16 fsId = gmk::getBindedFsId(*gmkInst);
        if (fsId) {
          return Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x14, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
        }
        break;
      }
      default:
        break;
      }
    }
    if (objAcc.getAttribute() & 1) {
      return 453;
    }
    break;
  }
  default:
    break;
  }
  return -1;
}

bool GfGameUtil::getNameMsId(u32 &nameId, GF_OBJ_HANDLE *handle) {
  gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
  if (gmkInst == nullptr) {
    return false;
  }

  // The tbox, event, door and elevator lookups share one store with the masked id (0x7100349324); the plain returns below keep their own stores (0x7100349434). Returns everywhere: 127 instructions,
  // not 126.
  u32 msgId;
  switch (gmkInst->getGmkType()) {
  case gmk::GMK_TYPE_TBOX: {
    gmk::GmkTbox *tbox = static_cast<gmk::GmkTbox *>(gmkInst);
    if (tbox->getBdatInfo()->unknown02 && tbox->getProgress() == gmk::GmkTbox::PROGRESS_UNKNOWN_0) {
      msgId = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x2b, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
      break;
    }

    GfObjSetupGimmick *setup = GfObjUtil::getObjSetup<GfObjSetupGimmick>(handle);
    if (setup == nullptr) {
      return false;
    }
    msgId = static_cast<u16>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_RSC_TBOX_LIST), "MSG_ID", setup->unknown10, gmk::BDAT_TYPE_UNKNOWN_2));
    break;
  }
  case gmk::GMK_TYPE_EVENT:
    msgId = static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "Name", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    break;
  case gmk::GMK_TYPE_COLLECTION:
    nameId = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 3, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    return true;
  case gmk::GMK_TYPE_SALVAGE:
    nameId = 113;
    return true;
  case gmk::GMK_TYPE_SALVAGE_LOCATOR:
    if (static_cast<gmk::GmkSalvageLocator *>(gmkInst)->getData()->unknown00 != 2) {
      return false;
    }
    nameId = 2;
    return true;
  case gmk::GMK_TYPE_MAP_GIMMICK:
  case gmk::GMK_TYPE_JUMP:
  case gmk::GMK_TYPE_WARP:
  case gmk::GMK_TYPE_DOOR:
    msgId = static_cast<u16>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "tgtMSG_ID", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    break;
  case gmk::GMK_TYPE_GRAVE:
    nameId = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, 0x28, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    return true;
  case gmk::GMK_TYPE_KIZUNA_TALK:
    nameId = 114;
    return true;
  case gmk::GMK_TYPE_ELEVATOR: {
    gmk::GmkElevator *elevator = static_cast<gmk::GmkElevator *>(gmkInst);
    bool isCallSwitch = elevator->isCallSwitch(handle);
    msgId =
        static_cast<u16>(Bdat::getValCheck(elevator->getBindedBdatFp(), isCallSwitch ? "tgt_callswitchMSG_ID" : "tgt_liftswitchMSG_ID", elevator->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2));
    break;
  }
  default:
    return false;
  }

  nameId = msgId;
  return true;
}

static void makeWeaponBattleIdleState(mm::mtl::FixStr<32> &state, u32 weaponType) {
  mm::mtl::FixStr<16> weaponName;
  if (weaponType >= 10) {
    weaponName.format("%d_", weaponType);
  } else {
    weaponName.format("0%d_", weaponType);
  }

  state = "S_";
  state += weaponName.c_str();
  state += "btidle";
}

void GfGameUtil::findBladeSkillList(mm::mtl::FixedVector<GfMenuFieldSkill::BladeSkillInfo, 30> &list, u32 skill) {
  mm::mtl::FixedVector<u16, 422> blades;
  GfDataBlade::getListForFieldSkill(blades);
  for (u16 blade : blades) {
    DataParamAcc paramAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
    for (u32 index = 0; index < 3; index++) {
      u32 id = paramAcc.getFieldSkill(index, false);
      if (id == skill) {
        u32 level = paramAcc.getFieldSkillLevel(index, false);
        if (level != 0) {
          list.push_back({blade, static_cast<u16>(id), static_cast<u8>(level)});
          break;
        }
      }
    }
  }
}

bool GfGameUtil::evalSumFs(int condition, u32 option) {
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_FIELD_SKILL_SETTING);
  u16 skill1 = Bdat::getValCheck(bdat, "FieldSkillID1", condition, 2);
  u32 id1 = skill1;
  u32 level1 = 0;
  if (skill1) {
    level1 = Bdat::getValCheck(bdat, "FieldSkillLevel1", condition, 1);
  }
  u16 skill2 = Bdat::getValCheck(bdat, "FieldSkillID2", condition, 2);
  u32 id2 = skill2;
  u32 level2 = 0;
  if (skill2) {
    level2 = Bdat::getValCheck(bdat, "FieldSkillLevel2", condition, 1);
  }

  bool isMet = true;
  if (skill1) {
    u32 sum = getFsLevelSum(id1);
    isMet = static_cast<u8>(level1) <= sum;
  }
  bool isComplete = false;
  if (!skill2) {
    GfDataFieldSkill::setFieldSkillSettingAccessed(condition);
    isComplete = isMet;
  } else {
    u32 sum = getFsLevelSum(id2);
    isMet &= static_cast<u8>(level2) <= sum;
    GfDataFieldSkill::setFieldSkillSettingAccessed(condition);
    isComplete = isMet;
  }
  if (isComplete) {
    GfDataFieldSkill::setFieldSkillSettingComplete(condition);
  }

  {
    GfMenuFieldSkill::StartParam param;
    // Without this store the zero stores of the constructor come out in another order: 2 rows.
    param.unknown100 = nullptr;
    param.unknown00 = 1;
    if (skill1) {
      findBladeSkillList(param.unknown08, id1);
    }
    if (skill2) {
      findBladeSkillList(param.unknown08, id2);
    }
    param.unknown100 = GfDataBdat::getFP(BDAT_FLD_FIELDSKILLPLACE);
    param.unknown108 = static_cast<u16>(Bdat::getValCheck(bdat, "Name", condition, 2));
    param.unknown110 = GfDataBdat::getFP(BDAT_FLD_GMKNAME);
    param.unknown118 = option;
    param.unknown11c = condition;
    param.unknown120.push_back({skill1, static_cast<u8>(level1)});
    param.unknown120.push_back({skill2, static_cast<u8>(level2)});
    param.unknown130 = !isComplete;
    GfMenuFieldSkill::start(param);
  }

  if (isComplete) {
    SCOM_FIELD_SKILL::create(id1);
    SCOM_FIELD_SKILL::create(id2);
  }
  return isComplete;
}

u32 GfGameUtil::getFsLevelSum(u32 fieldSkill) {
  mm::mtl::FixedVector<u16, 422> blades;
  GfDataBlade::getListForFieldSkill(blades);
  u32 levelSum = 0;
  if (blades.size() != 0) {
    u16 *blade = blades.begin();
    u16 *end = blades.end();
    do {
      DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, *blade, static_cast<GimmickType>(0));
      for (u32 index = 0; index < 3; index++) {
        if (dataParamAcc.getFieldSkill(index, false) == fieldSkill) {
          levelSum += dataParamAcc.getFieldSkillLevel(index, false);
          break;
        }
      }
    } while (++blade != end);
  }

  return levelSum;
}

// Inferred role: epsilon comparison of two quaternions; original name unknown.
static inline bool unknown001(const mm::Quat &a, const mm::Quat &b) { return fabsf(b.x - a.x) <= 1e-6f && fabsf(b.y - a.y) <= 1e-6f && fabsf(b.z - a.z) <= 1e-6f && fabsf(b.w - a.w) <= 1e-6f; }

void GfGameUtil::flushProperty(GF_OBJ_HANDLE *handle) {
  GfObjProperty *property = GfObjUtil::getProperty(handle);
  if (property == nullptr) {
    return;
  }

  GfObjAcc acc(handle);
  const fw::Transform &worldTransform = acc.getWorldTransform();
  if (!worldTransform.unknown00.unknown009(property->unknown20)) {
    property->unknown20 = acc.getWorldTransform().unknown00;
  }
  const fw::Transform &worldTransform2 = acc.getWorldTransform();
  if (!unknown001(property->unknown30, worldTransform2.unknown10)) {
    property->unknown30 = acc.getWorldTransform().unknown10;
  }

  DataParamAcc paramAcc(handle);
  GfObjPropertyCharacter *character = property->unknown10;
  if (character != nullptr) {
    character->unknown08 = paramAcc.getLevel(false);
  }
  if (acc.getType() == OBJECT_TYPE_PC) {
    GfObjPropertyDriver *driver = property->getDriver();
    driver->unknown190 = paramAcc.getExp();
    driver->unknown198 = paramAcc.getWeaponPoint(0);
    driver->unknown19c = paramAcc.getSkillPoint();
    driver->unknown194 = paramAcc.getExpNext(false);
  } else if (acc.getType() == OBJECT_TYPE_BLADE) {
    mm::mtl::FixedArray<unknown110, 3> &skills = property->getBlade()->unknown190;
    SDataBlade &sdata = GfDataBlade::getSDataBlade(paramAcc.isValid() ? paramAcc.getBdatId() : 0);
    skills = sdata.unknownae;
  }
}

void GfGameUtil::collectOrderableLocators(mm::mtl::Vector<GfFieldLocator> &locators) {
  const gmk::GmkManager *gmkManager = gmk::GmkManager::get();
  if (gmkManager == nullptr) {
    return;
  }

  auto count = [](const gmk::IGmkList *list) { return list ? list->getInstNum() : 0; };
  auto getValid = [](gmk::IGmkList *list, u32 index) {
    const gmk::AGmkBase *instance = list->getInst(index);
    return instance && instance->isValid() ? instance : nullptr;
  };

  // At 0x71003494a4 sharing the four quest checks gives 401 instructions instead of 428. Only the event pass reloads the end of the set list.
  for (gmk::GmkSet *set : gmkManager->unknownf358) {
    gmk::IGmkList *list = set->getGmkList(gmk::GMK_TYPE_PRECIOUS);
    u32 num = count(list);
    for (u32 index = 0; index < num; index++) {
      const gmk::AGmkBase *gmkInst = getValid(list, index);
      if (gmkInst == nullptr) {
        continue;
      }
      const gmk::GmkPrecious *precious = static_cast<const gmk::GmkPrecious *>(gmkInst);
      u32 questId = precious->getBdatInfo()->unknown04;
      if (questId == 0) {
        continue;
      }
      QuestID quest = toQuestID(questId);
      if (GfQuestInfo::isParent(quest) && !GfQuestInfo::isScenarioQuest(quest) && GfQuestInfo::canQuestOrder(quest) && !GfQuestInfo::isQuestFin(quest)) {
        locators.push_back(GfFieldLocator(nullptr));
        locators.back().createLocatorPreciousPreorder(*precious);
      }
    }
  }

  gmkManager = gmk::GmkManager::get();
  for (const gmk::GmkSet *set : gmkManager->unknownf358) {
    const mm::mtl::Vector<gmk::GmkNpcIdInfo> &npcs = set->m_gmkNpcManager.unknown08;
    u32 num = npcs.size();
    for (u32 index = 0; index < num; index++) {
      const gmk::GmkNpcIdInfo &info = npcs[index];
      const QuestID &quest = info.m_bdatInfo.m_questID;
      if (quest.empty()) {
        continue;
      }
      if (GfQuestInfo::isParent(quest) && !GfQuestInfo::isScenarioQuest(quest) && GfQuestInfo::canQuestOrder(quest) && !GfQuestInfo::isQuestFin(quest)) {
        u16 npcId = info.m_createInfo.unknown00;
        QuestID progress = GfQuestInfo::getProgressQuest(quest);
        u32 mapId = GfGameManager::getMapID();
        int iconType = GfQuestTarget::getIconTypeTalk(npcId, progress, mapId, true);
        if (iconType == 0) {
          locators.push_back(GfFieldLocator(nullptr));
          locators.back().createLocatorTalkPreorder(info.m_createInfo.unknown00);
        }
      }
    }
  }

  const mm::mtl::Vector<gmk::GmkSet *> &sets = gmk::GmkManager::get()->unknownf358;
  for (gmk::GmkSet *const *it = sets.begin(); it != sets.end(); ++it) {
    gmk::GmkSet *set = *it;
    gmk::IGmkList *list = set->getGmkList(gmk::GMK_TYPE_EVENT);
    u32 num = count(list);
    for (u32 index = 0; index < num; index++) {
      const gmk::AGmkBase *gmkInst = getValid(list, index);
      if (gmkInst == nullptr) {
        continue;
      }
      const gmk::GmkEvent *event = static_cast<const gmk::GmkEvent *>(gmkInst);
      if (!event->unknown001()->isCondMatched()) {
        continue;
      }
      u16 iconId = event->unknown001()->unknown04;
      if (GfFieldLocator::isIconIdPreorder(iconId)) {
        locators.push_back(GfFieldLocator(nullptr));
        locators.back().createLocatorEventPreorder(*event);
      }
    }
  }
}

void GfGameUtil::addMoney(int money) {
  int total = GfDataUtil::getMoney() + money;
  GfDataUtil::setMoney(total < 0 ? 0 : (total > static_cast<int>(MONEY_UNKNOWN_999999999) ? MONEY_UNKNOWN_999999999 : total));
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->addMoneyLog();
  }

  if (money > 0) {
    SCOM_ACHIEV_INC::addTotalCount(STATS_UNKNOWN_54, money);
    SCOM_ACHIEV_INC::create(STATS_UNKNOWN_54, money, 0);
    SCOM_ACHIEV_INC::createParty(STATS_UNKNOWN_55, money);
    SCOM_ACHIEV_INC::createParty(STATS_UNKNOWN_56, 1);
  }
}

void GfGameUtil::addCoin(int coin) {
  int total = GfDataUtil::getCoin() + coin;
  GfDataUtil::setCoin(total < 0 ? 0 : (total > static_cast<int>(COIN_UNKNOWN_9999) ? COIN_UNKNOWN_9999 : total));
}

void GfGameUtil::addEther(int ether) {
  int total = GfDataHana::getEther() + ether;
  GfDataHana::setEther(total < 0 ? 0 : (total > static_cast<int>(ETHER_UNKNOWN_999999999) ? ETHER_UNKNOWN_999999999 : total));
}

static void unknown067(u32 exp);

// Inferred role: adds experience to one driver; Rex hands it on to the unused drivers; original name unknown (0x7100349f10).
// The game inlines it into addExpInn and keeps this copy for unknown067 (mutual recursion).
static void unknown065(u32 driver, u32 exp) {
  if (driver == 0) {
    return;
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  int total = dataParamAcc.getExp() + exp;
  GfDataDriver::setExp(driver, mm::max(total, 0));
  if (driver == DRIVER_UNKNOWN_1) {
    unknown067(exp);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Levels one driver up with the battle experience (the battle part of the level up of execLevelUp, up to level 99), inlined into unknown066 (0x710034a024).
// Written as a `{}` scope of unknown066 (same 119 instructions) 26 rows differ: the game keeps this accessor in the first frame slot (sp+40) above the one of unknown066 (sp+0). The body is
// execLevelUp's with the battle experience as the source and the level cap 99, not a call of it: the two differ in the experience read, the stores and the loop bound.
static void levelUpByBattleExp(u32 driver) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  if (dataParamAcc.isScenarioMask()) {
    return;
  }

  u32 oldLevel = dataParamAcc.getLevel(false);
  u32 battleExp = dataParamAcc.getBattleExp();
  if (oldLevel >= DRIVER_UNKNOWN_99) {
    return;
  }

  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  for (u32 currentLevel = dataParamAcc.getLevel(false); currentLevel < DRIVER_UNKNOWN_99; currentLevel = dataParamAcc.getLevel(false)) {
    if (currentLevel < bdatBattle->getGrowStart() || currentLevel >= bdatBattle->getGrowEnd() - 1) {
      break;
    }

    u32 needExp = bdatBattle->getGrowLevelExp(currentLevel + 1);
    if (battleExp < needExp) {
      break;
    }

    GfDataDriver::setLevel(driver, currentLevel + 1);
    battleExp -= needExp;
  }

  if (dataParamAcc.getLevel(false) == oldLevel) {
    return;
  }

  GfDataDriver::setBattleExp(driver, battleExp);
  ParamObj paramObj = {unknown020, OBJECT_TYPE_PC, driver};
  SCOM_FIELD_VOICE::createLevelup(paramObj);
  GF_OBJ_HANDLE *handle = GfGameParty::getHandleDriverByBdatID(driver);
  if (handle != unknown020) {
    SCOM_MAXIMUM_HEAL::create(handle);
  }

  GfEvent::callDriverLevel(driver, dataParamAcc.getLevel(false), oldLevel);
  GfDataDriver::openDriverArtsForLevelup(driver);
}

// Inferred role: adds battle experience to one driver and levels it up; Rex hands the experience on to the unused drivers; original name unknown (0x710034a024).
static void unknown066(u32 driver, u32 exp) {
  if (driver == 0) {
    return;
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  if (dataParamAcc.isScenarioMask()) {
    return;
  }

  int total = dataParamAcc.getBattleExp() + exp;
  GfDataDriver::setBattleExp(driver, mm::max(total, 0));
  levelUpByBattleExp(driver);
  if (driver == DRIVER_UNKNOWN_1) {
    unknown067(exp);
  }
}

// Inferred role: gives experience to the drivers 2 to 6 that are attached to the party and unused (not Vandamme); original name unknown (0x7100356b10).
// An explicit drivers.clear() after the loop (the destructor clears) raises the inline cost of this function so far that the game's calls of FixedVector::push_back and
// unknown065 (cost 95 and 225 against the threshold 275) are inlined into it: 112 instructions against the game's 72, and unknown065 disappears.
static void unknown067(u32 exp) {
  mm::mtl::FixedVector<u16, 16> drivers;
  for (u32 driver = DRIVER_UNKNOWN_2; driver <= DRIVER_UNKNOWN_6; driver++) {
    if (GfDataDriver::isAttachedParty(driver) && GfDataDriver::isActivateUnuse(driver) && driver != DRIVER_UNKNOWN_5) {
      drivers.push_back(driver);
    }
  }
  for (u16 driver : drivers) {
    unknown065(driver, exp);
  }
}

void GfGameUtil::addExpInn(u32 exp) {
  if (exp == 0) {
    return;
  }

  mm::mtl::FixedVector<u16, 16> drivers;
  GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_1, 0);
  GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_0, 0);
  for (u32 driver = DRIVER_UNKNOWN_1; driver <= DRIVER_UNKNOWN_6; driver++) {
    // The local places the zero extension of the driver id before the search (cmp w11, w24, uxth at 0x7100349d9c): 77 differing lines without it.
    u16 id = driver;
    if (mm::mtl::find(drivers.begin(), drivers.end(), id) == drivers.end()) {
      if (driver == DRIVER_UNKNOWN_5 && GfDataUtil::getScenarioFlag() > SCENARIO_UNKNOWN_3048) {
        continue;
      }
      drivers.push_back(id);
    }
  }
  for (u16 driver : drivers) {
    unknown065(driver, exp);
  }
}

void GfGameUtil::addExpBattle(u32 driver, u32 exp) {
  if (exp == 0) {
    return;
  }

  if (driver != 0) {
    unknown066(driver, exp);
    return;
  }

  mm::mtl::FixedVector<u16, 16> drivers;
  GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_1, 0);
  GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_0, 0);
  for (u16 member : drivers) {
    unknown066(member, exp);
  }
}

void GfGameUtil::execLevelUp(u32 driver, u32 level) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  if (dataParamAcc.isScenarioMask()) {
    return;
  }

  u32 oldLevel = dataParamAcc.getLevel(false);
  u32 exp = dataParamAcc.getExp() + dataParamAcc.getBattleExp();
  if (oldLevel >= DRIVER_UNKNOWN_99) {
    return;
  }

  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  for (u32 currentLevel = dataParamAcc.getLevel(false); currentLevel < level; currentLevel = dataParamAcc.getLevel(false)) {
    if (currentLevel < bdatBattle->getGrowStart() || currentLevel >= bdatBattle->getGrowEnd() - 1) {
      break;
    }

    u32 needExp = bdatBattle->getGrowLevelExp(currentLevel + 1);
    if (exp < needExp) {
      break;
    }

    GfDataDriver::setLevel(driver, currentLevel + 1);
    exp -= needExp;
  }

  if (dataParamAcc.getLevel(false) == oldLevel) {
    return;
  }

  GfDataDriver::setExp(driver, exp);
  GfDataDriver::setBattleExp(driver, 0);
  ParamObj paramObj = {unknown020, OBJECT_TYPE_PC, driver};
  SCOM_FIELD_VOICE::createLevelup(paramObj);
  GF_OBJ_HANDLE *handle = GfGameParty::getHandleDriverByBdatID(driver);
  if (handle != unknown020) {
    SCOM_MAXIMUM_HEAL::create(handle);
  }

  GfEvent::callDriverLevel(driver, dataParamAcc.getLevel(false), oldLevel);
  GfDataDriver::openDriverArtsForLevelup(driver);
}

void GfGameUtil::execLevelUpForDebug(u32 driver, u32 level) {}

void GfGameUtil::execDriverArtsLevelUp(u32 driver, u32 arts, u32 level) {
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (dataParamAcc.isScenarioMask()) {
    return;
  }

  u32 weaponType = bdatBattle->getArtsDrWpnType(arts);
  u32 artsLevel = dataParamAcc.getDriverArtsLevel(arts);
  while (artsLevel < level && artsLevel < DRIVER_ARTS_UNKNOWN_5) {
    u32 weaponPoint = dataParamAcc.getWeaponPoint(weaponType);
    u32 needWeaponPoint = bdatBattle->getArtsDrNeedWP(arts, artsLevel + 1);
    if (weaponPoint < needWeaponPoint) {
      break;
    }

    dataParamAcc.setDriverArtsLevel(arts, artsLevel + 1);
    dataParamAcc.addWeaponPoint(weaponType, -needWeaponPoint);
    artsLevel = dataParamAcc.getDriverArtsLevel(arts);
  }
}

unknown064 GfGameUtil::execDriverSkillLevelUp(u32 driver, u32 row, u32 level, bool isHidden) {
  u32 skillLevel = GfDataDriverSkill::getSkillLevel(driver, row, isHidden);
  if (skillLevel >= DRIVER_UNKNOWN_3_2) {
    return unknown064_1;
  }

  if (skillLevel + 1 != level) {
    return unknown064_2;
  }

  if (!GfDataDriverSkill::isSkillUnlock(driver, row, level, isHidden)) {
    return unknown064_4;
  }

  if (GfDataDriverSkill::getNextSkillPoint(driver, row, isHidden) > GfDataDriver::getSkillPoint(driver)) {
    return unknown064_3;
  }

  GfDataDriver::addSkillPoint(driver, -GfDataDriverSkill::getNextSkillPoint(driver, row, isHidden));
  GfDataDriverSkill::setSkillLevel(driver, row, level, isHidden);
  return unknown064_0;
}

unknown064 GfGameUtil::checkDriverSkillLevelUp(u32 driver, u32 row, u32 level, bool isHidden) {
  u32 skillLevel = GfDataDriverSkill::getSkillLevel(driver, row, isHidden);
  if (skillLevel >= DRIVER_UNKNOWN_3_2) {
    return unknown064_1;
  }

  if (skillLevel + 1 != level) {
    return unknown064_2;
  }

  if (!GfDataDriverSkill::isSkillUnlock(driver, row, level, isHidden)) {
    return unknown064_4;
  }

  if (GfDataDriverSkill::getNextSkillPoint(driver, row, isHidden) > GfDataDriver::getSkillPoint(driver)) {
    return unknown064_3;
  }

  return unknown064_0;
}

void GfGameUtil::addWp(u32 driver, u32 weaponType, int weaponPoint) {
  if (driver == 0) {
    GfObjAcc objAcc(GfGameManager::getPartyLeaderDriver());
    driver = objAcc.getDriverId();
    if (driver == 0) {
      return;
    }
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (dataParamAcc.isScenarioMask()) {
    return;
  }

  if (weaponType == 0) {
    weaponType = dataParamAcc.getWeaponType(-1, false);
  }

  dataParamAcc.addWeaponPoint(weaponType, weaponPoint);
}

void GfGameUtil::addWpForReserve(int weaponPoint) {
  mm::mtl::FixedVector<u16, 16> drivers;
  GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_1, 0);
  if (drivers.size() != 0) {
    u16 *driver = drivers.begin();
    do {
      addWp(*driver, 0, weaponPoint);
    } while (++driver != drivers.end());
  }
}

void GfGameUtil::addWpForObject(u32 driver, u32 weaponType, int weaponPoint) { addWp(driver, weaponType, weaponPoint); }

void GfGameUtil::addSP(u32 driver, int skillPoint) {
  if (driver == 0) {
    mm::mtl::FixedVector<u16, 16> drivers;
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_2, 0);
    if (drivers.size() != 0) {
      u16 *member = drivers.begin();
      do {
        addSP(*member, skillPoint);
      } while (++member != drivers.end());
    }
  } else {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
    if (!dataParamAcc.isScenarioMask()) {
      GfDataDriver::addSkillPoint(driver, skillPoint);
    }
  }
}

void GfGameUtil::addIdeaPoint(u32 driver, u32 idea, int point) {
  int total = GfGameManager::getOwnerBonus()->unknown00[OWNER_BONUS_UNKNOWN_4] + point;
  if (driver == 0) {
    mm::mtl::FixedVector<u16, 16> drivers;
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_2, 0);
    if (drivers.size() != 0) {
      u16 *member = drivers.begin();
      do {
        addIdeaPoint(*member, idea, total);
      } while (++member != drivers.end());
    }
  } else {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
    DataIdeaAcc dataIdeaAcc(dataParamAcc);
    int oldLevel = dataIdeaAcc.getLevel(idea);
    dataIdeaAcc.addPoint(idea, total);
    if (oldLevel != dataIdeaAcc.getLevel(idea)) {
      SCOM_POPUP::createIdea(driver, idea, dataIdeaAcc.getLevel(idea));
    }
  }
}

void GfGameUtil::setIdeaPointForDebug(u32 driver, u32 idea, int point) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  DataIdeaAcc dataIdeaAcc(dataParamAcc);
  dataIdeaAcc.setPointForDebug(idea, point);
}

void GfGameUtil::addDevelopPoint(u32 nation, u32 point) {
  bool isArcadiaDestroy = GfDataMap::isArcadiaDestroy();
  if (nation == NATION_UNKNOWN_6 && isArcadiaDestroy) {
    nation = NATION_UNKNOWN_5;
  }

  u32 addPoint = GfGameManager::getOwnerBonus()->unknown00[OWNER_BONUS_UNKNOWN_5] + point;
  if (nation == 0) {
    nation = NATION_UNKNOWN_1;
  }

  u32 pointMax = QuestListAcc::get()->getFLD_DevelopmentLevelValue(DEVELOP_LEVEL_UNKNOWN_5 + 2);
  u32 total = addPoint + GfDataDevelop::getPoint(nation);
  GfDataDevelop::setPoint(nation, total > pointMax ? pointMax : total);
  SCOM_LEVELUP_DEVELOP::create();
}

void GfGameUtil::execDevelopLevelUp() {
  QuestListAcc *questListAcc = QuestListAcc::get();
  u32 pointLevel1 = questListAcc->getFLD_DevelopmentLevelValue(3);
  u32 pointLevel2 = questListAcc->getFLD_DevelopmentLevelValue(4);
  u32 pointLevel3 = questListAcc->getFLD_DevelopmentLevelValue(5);
  u32 pointLevel4 = questListAcc->getFLD_DevelopmentLevelValue(6);
  u32 pointLevel5 = questListAcc->getFLD_DevelopmentLevelValue(7);
  for (u32 nation = NATION_UNKNOWN_1; nation <= NATION_UNKNOWN_8; nation++) {
    u32 oldLevel = GfDataDevelop::getLevel(nation);
    u32 point = GfDataDevelop::getPoint(nation);
    if (oldLevel < pointLevel5 && point >= pointLevel5) {
      GfDataDevelop::setLevel(nation, 5);
    } else if (oldLevel < pointLevel4 && point >= pointLevel4) {
      GfDataDevelop::setLevel(nation, 4);
    } else if (oldLevel < pointLevel3 && point >= pointLevel3) {
      GfDataDevelop::setLevel(nation, 3);
    } else if (oldLevel < pointLevel2 && point >= pointLevel2) {
      GfDataDevelop::setLevel(nation, 2);
    } else if (oldLevel < pointLevel1 && point >= pointLevel1) {
      GfDataDevelop::setLevel(nation, 1);
    }

    u32 level = GfDataDevelop::getLevel(nation);
    if (oldLevel != level) {
      SCOM_POPUP::createDevelop(unknown037[nation - NATION_UNKNOWN_1], level);
    }
  }

  GfQuestManager::eventCheckTaskAll();
}

void GfGameUtil::setDevelopLevelForDebug(u32 nation, u32 level) {
  if (nation == 0 || GfDataDevelop::getLevel(nation) >= level) {
    return;
  }

  GfDataDevelop::setPoint(nation, QuestListAcc::get()->getFLD_DevelopmentLevelValue(level + 2));
  SCOM_LEVELUP_DEVELOP::create();
}

u32 GfGameUtil::getTrustRank(u32 blade) {
  int trustRank = GfDataBlade::getTrustRank(blade);
  u32 creator = GfDataBlade::getCreator(blade);
  u32 driver = GfDataBlade::getSetDriver(blade);
  if (driver == 0) {
    driver = creator;
  }
  if (trustRank > RANK_UNKNOWN_6 && trustRank < TRUST_UNKNOWN_16) {
    trustRank = RANK_UNKNOWN_6;
  }

  if (creator != 0 && creator == driver) {
    return trustRank;
  }

  if (trustRank > 1) {
    trustRank--;
  }
  return trustRank;
}

u32 GfGameUtil::getKizunaLink(u32 blade) {
  GfBdatBtl *bdat = GfBdatBtl::get();
  u32 kizunaLinkSet = GfDataBlade::getSDataBlade(blade).unknown84a;
  u32 type = bdat->getBTL_Bl_KizunaLinkSetLinkChType(kizunaLinkSet);
  int number = bdat->getBTL_Bl_KizunaLinkSetLinkChNum(kizunaLinkSet);
  switch (type) {
  case 0:
    return bdat->getBTL_Bl_KizunaLinkSetKizunaLink1(kizunaLinkSet);
  case 1:
    if (static_cast<int>(getTrustRank(blade)) >= number) {
      return bdat->getBTL_Bl_KizunaLinkSetKizunaLink2(kizunaLinkSet);
    }
    break;
  case 2:
    if (GfGameCond::isGameCond(number)) {
      return bdat->getBTL_Bl_KizunaLinkSetKizunaLink2(kizunaLinkSet);
    }
    break;
  default:
    return 0;
  }

  return bdat->getBTL_Bl_KizunaLinkSetKizunaLink1(kizunaLinkSet);
}

void GfGameUtil::setTransformPreEnemy(GF_OBJ_HANDLE *handle, const mm::Vec3 &position, const mm::Vec3 &rotation) {
  GfObjAcc objAcc(handle);
  if (objAcc.isValidTransform() && objAcc.getType() == OBJECT_TYPE_ENEMY && !GfGameObj::isValidGameObj(handle, true, nullptr)) {
    GfComTransform *transform = objAcc.getObj()->getComponent<GfComTransform>();
    if (transform != nullptr) {
      mm::Quat quat;
      mm::unknown009(quat, rotation);
      transform->setPosition(position);
      transform->setRotation(quat);
    }
  }
}

void GfGameUtil::addTrustRankForKizunaRing(u32 blade) {
  int oldTrustRank = getTrustRank(blade);
  int trustRank = GfDataBlade::getTrustRank(blade);
  if (trustRank >= RANK_UNKNOWN_6) {
    return;
  }

  GfDataBlade::setTrustRank(blade, static_cast<GfIdea>(trustRank + 1));
  int newTrustRank = getTrustRank(blade);
  if (newTrustRank <= oldTrustRank) {
    return;
  }

  GfEvent::callDebugChangeIdea(DEBUG_UNKNOWN_4, blade, 0, 0);
  u32 driver = GfDataBlade::getSetDriver(blade);
  if (driver != 0 || (driver = GfDataBlade::getCreator(blade)) != 0) {
    SCOM_POPUP::createAffinity(blade, driver, newTrustRank);
  }
}

void GfGameUtil::addTrustPoint(u32 blade, u32 trustPoint) {
  if (trustPoint == 0) {
    return;
  }

  u32 total = GfDataBlade::getTrustPoint(blade) + trustPoint;
  if (total > TRUST_UNKNOWN_65535) {
    total = TRUST_UNKNOWN_65535;
  }

  GfDataBlade::setTrustPoint(blade, total);
  GfEvent::callDebugChangeIdea(DEBUG_UNKNOWN_4, blade, 0, 0);
  int oldTrustRank = GfDataBlade::getTrustRank(blade);
  if (GfDataBlade::isCompleteAchievement(blade)) {
    for (u32 trustRank = GfDataBlade::getTrustRank(blade); trustRank >= RANK_UNKNOWN_6 && trustRank < TRUST_UNKNOWN_16 && GfBdatBlade::get()->getFLD_IdeaTableTrustPoint(trustRank) <= total;
         trustRank = GfDataBlade::getTrustRank(blade)) {
      GfDataBlade::setTrustRank(blade, static_cast<GfIdea>(trustRank + 1));
    }

    if (oldTrustRank < GfDataBlade::getTrustRank(blade)) {
      u32 driver = GfDataBlade::getSetDriver(blade);
      if (driver != 0 || (driver = GfDataBlade::getCreator(blade)) != 0) {
        SCOM_POPUP::createAffinity(blade, driver, GfDataBlade::getTrustRank(blade));
      }
    }
  }

  GfQuestManager::eventCheckTaskAll();
}

void GfGameUtil::setTrustPointForDebug(u32 blade, u32 trustPoint) {
  GfDataBlade::setTrustPoint(blade, trustPoint);
  GfEvent::callDebugChangeIdea(DEBUG_UNKNOWN_4, blade, 0, 0);
  GfQuestManager::eventCheckTaskAll();
}

void GfGameUtil::setAchievementReleaseLevel(u32 blade, u32 line, u32 level) {
  level = mm::min(ACHIEVEMENT_UNKNOWN_5, level);
  ACHIEVEMENT_TYPE achievementType;
  u32 index;
  if (!GfDataAchievement::getAchievementType(achievementType, index, line) || !GfDataBlade::setAchievReleaseLevel(blade, line, level)) {
    return;
  }

  u32 achievement = GfDataBlade::getAchievementID(blade, line, level);
  if (achievement != 0) {
    QuestListAcc *questListAcc = QuestListAcc::get();
    u32 ideaCategory = questListAcc->getFLD_AchievementListIdeaCategory(achievement);
    int ideaValue = questListAcc->getFLD_AchievementListIdeaCategory(achievement);
    if (ideaValue != 0) {
      SCOM_ADD_IDEA::create(unknown020, ideaCategory, ideaValue);
    }
  }

  GfAchievementRelease release;
  release.unknown00 = blade;
  release.unknown04 = achievementType;
  release.unknown02 = level;
  GfEvent::callAchievmentRelease(release);
}

void GfGameUtil::setDispByGmkType(gmk::GmkType type, bool isDisp) { gmk::setDispByGmkType(type, isDisp); }

void GfGameUtil::setDispByGmkTypeAndBdatId(gmk::GmkType type, int bdatId, bool isDisp) { gmk::setDispByGmkTypeAndBdatId(type, bdatId, isDisp); }

void GfGameUtil::setDispByGmkTypeAndGmkIdx(gmk::GmkType type, u32 index, bool isDisp) {
  int gmkSet = GfFieldGimmick::getBdatIdFrom_FLD_maplist_To_RSC_GmkSetList(gmk::getCurrentMapBdatId());
  gmk::setDispByGmkTypeAndGmkIdx(gmkSet, type, index, isDisp);
}

bool GfGameUtil::collectGfObjHandleByGmkType(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &handles, gmk::GmkType type) {
  if (gmk::GmkManager::get() == nullptr || !gmk::GmkManager::get()->isValid()) {
    return false;
  }

  switch (type) {
  case gmk::GMK_TYPE_ENEMY:
    gmk::GmkManager::get()->collectGameObjsUnbound<gmk::GmkEnemy>(handles);
    break;
  case gmk::GMK_TYPE_ROUTED_ENEMY:
    gmk::GmkManager::get()->collectGameObjsUnbound<gmk::GmkRoutedEnemy>(handles);
    break;
  case gmk::GMK_TYPE_NPC:
    gmk::GmkManager::get()->collectGameObjs<gmk::GmkNpc>(handles);
    break;
  case gmk::GMK_TYPE_ROUTED_NPC:
    gmk::GmkManager::get()->collectGameObjs<gmk::GmkRoutedNpc>(handles);
    break;
  case gmk::GMK_TYPE_MAP_OBJ:
    gmk::GmkManager::get()->collectGameObjs<gmk::GmkMapObj>(handles);
    break;
  case gmk::GMK_TYPE_ROUTED_MAP_OBJ:
    gmk::GmkManager::get()->collectGameObjs<gmk::GmkRoutedMapObj>(handles);
    break;
  case gmk::GMK_TYPE_MOB:
    gmk::GmkManager::get()->collectGameObjsUnbound<gmk::GmkMob>(handles);
    break;
  case gmk::GMK_TYPE_ROUTED_MOB:
    gmk::GmkManager::get()->collectGameObjsUnbound<gmk::GmkRoutedMob>(handles);
    break;
  default:
    return false;
  }

  return true;
}

int GfGameUtil::getAntiBladeAreaBdatId() { return GfFieldGimmick::getBdatIdOfActiveGmkAntiBladeArea(); }

bool GfGameUtil::getGmkTargetPointPos(mm::Vec3 &position, GF_OBJ_HANDLE *handle) {
  gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(handle);
  if (gmkInst != nullptr) {
    u32 type = gmkInst->getGmkType();
    if (type <= gmk::GMK_TYPE_ROUTED_ENEMY) {
      return getGmkTargetPointPos(position, gmkInst->m_createInfo.unknown10->id);
    }
  }

  return false;
}

bool GfGameUtil::findNpcMat44(mm::Mat44 &matrix, int bdatId) {
  if (gmk::GmkManager::get() != nullptr) {
    int map = gmk::getCurrentMapBdatId();
    int gmkSetId = gmk::GmkManager::get()->findFirstBdatId_RSC_GmkSetList(map);
    if (gmkSetId > 0) {
      gmk::GmkSet *gmkSet = gmk::GmkManager::get()->findGmkSet(gmkSetId);
      if (gmkSet != nullptr) {
        const gmk::AGmkBase *gmkInst = gmkSet->findFirstGmkInstByBdatId(gmk::GMK_TYPE_NPC, bdatId);
        if (gmkInst != nullptr) {
          gmkInst->getMatrix(matrix, true);
          return true;
        }
      }
    }
  }

  return false;
}

bool GfGameUtil::getGmkTargetPointPos(mm::Vec3 &position, u32 gimmick) {
  if (gimmick == 0 || gmk::GmkManager::get() == nullptr) {
    return false;
  }

  const gmk::GmkManager *gmkManager = gmk::GmkManager::get();
  for (gmk::GmkSet *const *it = gmkManager->unknownf358.begin(); it != gmkManager->unknownf358.end(); ++it) {
    gmk::IGmkList *list = (*it)->getGmkList(gmk::GMK_TYPE_TARGET_POINT);
    if (list != nullptr && list->isValid() && gimmick <= list->getInstNum()) {
      const gmk::AGmkBase *gmkInst = list->getInst(gimmick - 1);
      if (gmkInst != nullptr && gmkInst->isValid()) {
        position = gmkInst->m_createBaseInfo.m_xform->unknown00;
        return true;
      }
    }
  }

  return false;
}

bool GfGameUtil::incEnemySuppress(u32 enemy) { return GfDataEnemy::incEnemySuppress(enemy); }

bool GfGameUtil::isEnableDeleteObject(GF_OBJ_HANDLE *handle) {
  GfObjAcc objAcc(handle);
  return !objAcc.isBattle();
}

bool GfGameUtil::isPointSavable(const mm::Vec3 &position) {
  const gmk::GmkManager *gmkManager = gmk::GmkManager::get();
  if (gmkManager != nullptr) {
    for (gmk::GmkSet *const *it = gmkManager->unknownf358.begin(); it != gmkManager->unknownf358.end(); ++it) {
      gmk::IGmkList *list = (*it)->getGmkList(gmk::GMK_TYPE_FIELD_VOLUME);
      if (list != nullptr) {
        u32 num = list->getInstNum();
        for (u32 index = 0; index < num; index++) {
          const gmk::AGmkBase *gmkInst = list->getInst(index);
          if (gmkInst != nullptr && gmkInst->isValid() && gmkInst->isInsideShape(position, 0.0f)) {
            return false;
          }
        }
      }
    }
  }

  return true;
}

namespace {

// Inferred role: traverser asking the enemies that hold an enemy id to clear their repop counter; original name unknown.
class unknown002 {
public:
  explicit unknown002(int enemy) : unknown00(enemy) {}

  void operator()(const gmk::AGmkBase &gmk) {
    if (!gmk.isValid()) {
      return;
    }
    switch (gmk.getGmkType()) {
    case gmk::GMK_TYPE_ENEMY: {
      const gmk::GmkEnemy &enemy = static_cast<const gmk::GmkEnemy &>(gmk);
      if (enemy.m_gmkEnemyInsts.m_popInfo.hasEneID(unknown00, true)) {
        enemy.m_gmkEnemyInsts.reqClearRepopCounter();
      }
      break;
    }
    case gmk::GMK_TYPE_ROUTED_ENEMY: {
      const gmk::GmkRoutedEnemy &enemy = static_cast<const gmk::GmkRoutedEnemy &>(gmk);
      if (enemy.m_gmkEnemyInsts.m_popInfo.hasEneID(unknown00, true)) {
        enemy.m_gmkEnemyInsts.reqClearRepopCounter();
      }
      break;
    }
    default:
      break;
    }
  }

  int unknown00;
};

} // namespace

void GfGameUtil::clearEnemyRepopCounter(int enemy) {
  const gmk::GmkManager *gmkManager = gmk::GmkManager::get();
  if (gmkManager != nullptr) {
    unknown002 traverser(enemy);
    gmkManager->traverseGmkInst(gmk::GMK_TYPE_ENEMY, traverser);
    gmkManager->traverseGmkInst(gmk::GMK_TYPE_ROUTED_ENEMY, traverser);
  }
}

u32 GfGameUtil::getFormationPlayerID(GF_OBJ_HANDLE *handle) {
  if (GfObjUtil::isTrinityBlade(handle)) {
    return -1;
  }

  GfGameParty::getPartyId(handle);
  u32 hierarchy = GfGameParty::getHierarchyByHandle(handle);
  if (hierarchy == 0) {
    return -1;
  }

  GfObjAcc objAcc(handle);
  if (objAcc.isRebuild()) {
    int *formationPlayerId;
    if (objAcc.getType() == OBJECT_TYPE_PC) {
      formationPlayerId = &mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30)->unknown70;
    } else if (objAcc.getType() == OBJECT_TYPE_BLADE) {
      formationPlayerId = &mm::mtl::dynamicCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->unknown30)->unknown74;
    } else {
      return hierarchy - 1;
    }

    if (*formationPlayerId >= 0) {
      return *formationPlayerId;
    }
  }

  return hierarchy - 1;
}

u32 GfGameUtil::setFormationParam(GF_OBJ_HANDLE *handle) {
  // The game reads the formation singleton twice (0x710034ceac before the first test, 0x710034cee4 after getObjType) and calls isTrinityBlade twice (0x710034ceb4, 0x710034cec8); a single test or a
  // single read does not match.
  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  if (GfObjUtil::isTrinityBlade(handle)) {
    return -1;
  }

  if (!GfObjUtil::isTrinityBlade(handle)) {
    u32 partyId = GfGameParty::getPartyId(handle);
    u32 type = GfObjUtil::getObjType(handle);
    GfGamePlayerFormation *current = GfGamePlayerFormation::get();
    const GfGamePlayerFormation::unknown004 *slot = current->unknown1a0;
    for (u32 index = 0; index < GfGamePlayerFormation::PLAYER_UNKNOWN_6; index++, slot++) {
      GfObjSetup *setup = GfObjUtil::getObjSetup(slot->m_playerHandle);
      if (setup != nullptr && setup->unknown14 == partyId && GfObjUtil::getObjType(slot->m_playerHandle) == type) {
        // The game copies the slot through a local (0x710034d010 loads its 64-bit word at 0x1b0, 0x710034d014 stores the handle, 0x710034d018 stores the low byte of the main pc flag back); assigning
        // the handle alone does not match.
        GfGamePlayerFormation::unknown004 player = formation->unknown1a0[index];
        player.m_playerHandle = handle;
        formation->unknown1a0[index] = player;
        return index;
      }
    }
  }

  // The three stores come once after the type branches (0x710034d078, 0x710034d07c, 0x710034d080), so the branches compute follow and isMain.
  u32 playerId = getFormationPlayerID(handle);
  bool isMain;
  int follow;
  u32 type = GfObjUtil::getObjType(handle);
  if (type == OBJECT_TYPE_PC) {
    follow = -(playerId == 0);
    isMain = playerId != 1;
  } else if (type == OBJECT_TYPE_BLADE) {
    isMain = playerId == 0;
    follow = playerId - 1;
  } else {
    follow = -1;
    isMain = true;
  }
  formation->unknown1a0[playerId].unknown00 = follow;
  formation->unknown1a0[playerId].m_playerHandle = handle;
  formation->unknown1a0[playerId].unknown10 = isMain;
  return playerId;
}

void GfGameUtil::resetFormationParam(GF_OBJ_HANDLE *handle) {
  if (GfObjUtil::isTrinityBlade(handle)) {
    return;
  }

  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  for (u32 playerId = 0; playerId < GfGamePlayerFormation::PLAYER_UNKNOWN_6; playerId++) {
    GF_OBJ_HANDLE *&player = formation->unknown1a0[playerId].m_playerHandle;
    if (player == handle) {
      formation->unknown1a0[playerId].unknown00 = PLAYER_ID_UNKNOWN_4294967295;
      player = unknown020;
      formation->unknown1a0[playerId].unknown10 = true;
      return;
    }
  }
}

void GfGameUtil::debugHpRatio(GF_OBJ_HANDLE *handle, f32 ratio) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }

  DataParamAcc dataParamAcc(handle);
  u32 hp = dataParamAcc.getHp();
  if (hp > 1) {
    u32 damage = static_cast<u32>(hp * ratio / 100.0f);
    if (damage == 0) {
      damage = 1;
    }

    MsgObjectDamage message(dataParamAcc.getHp() - damage, 0);
    obj->sendMessage(obj, message);
  }
}

void GfGameUtil::debugHpZero(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }

  DataParamAcc dataParamAcc(handle);
  GfObjAcc acc(handle);
  u32 hp = dataParamAcc.getHp();
  if (hp != 0) {
    MsgObjectDamage firstMessage(0, 0);
    firstMessage.unknown2e = true;
    firstMessage.unknown2f = false;
    firstMessage.unknown38 = true;
    obj->sendMessage(obj, firstMessage);
    MsgObjectDamage secondMessage(hp - GfQuestUtil::isReduceHpObj(handle), 0);
    secondMessage.unknown2e = true;
    secondMessage.unknown2f = true;
    secondMessage.unknown38 = true;
    obj->sendMessage(obj, secondMessage);
  }
}

void GfGameUtil::setHp(GF_OBJ_HANDLE *handle, u32 hp) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }

  MsgObjectHealHp message(hp, HEAL_TYPE_UNKNOWN_2);
  message.unknown21 = true;
  obj->sendMessage(obj, message);
}

void GfGameUtil::debugFallDead(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }

  MsgObjectDead message(DEAD_TYPE_UNKNOWN_4);
  obj->sendMessage(obj, message);
}

bool GfGameUtil::isDriverRide(GF_OBJ_HANDLE *handle) {
  GfObjSetupDriver *setup = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
  return setup != nullptr && setup->unknown6c;
}

bool GfGameUtil::isSceneRide() {
  if (GfGameManager::isBattle()) {
    return false;
  }

  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3_2; partyId++) {
    GfObjAcc objAcc(GfGameParty::getHandleDriver(partyId));
    if (!objAcc.isValid()) {
      continue;
    }

    if (objAcc.isBattle()) {
      return false;
    }
  }

  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Finds the enemy nearest to the party leader (ground distance, enemies more than 2.0 below the leader skipped) for GfGameUtil::enterPlayerBattle (0x710034d6bc), unknown020 when the
// leader or every enemy is out. In the game the stack slot of the enemy accessor comes before the mover's and the leader accessor shares the slot of the start message, which only an inlined
// callee gives (its allocas are placed first and the leader precedes the enemy in it). Forms tried without the helper: the loop in the function body (range for) gives 161 instructions with
// 22 differing lines of stack offsets, the start message duplicated after the enemy target test 161 with 26; a local lambda with the loop matches as well.
static GF_OBJ_HANDLE *searchNearestEnemyFromLeader() {
  GfObjAcc leaderAcc(GfGameParty::getLeader());
  if (!leaderAcc.isValid()) {
    return unknown020;
  }

  GF_OBJ_HANDLE *nearest = unknown020;
  f32 nearestDistance = 10000.0f;
  for (GF_OBJ_HANDLE *const &handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
    GfObjAcc enemyAcc(handle);
    if (!enemyAcc.isValid()) {
      continue;
    }

    const mm::Vec3 &leaderPosition = leaderAcc.getWorldTransform().unknown00;
    const mm::Vec3 &enemyPosition = enemyAcc.getWorldTransform().unknown00;
    f32 deltaX = leaderPosition.x - enemyPosition.x;
    f32 deltaZ = leaderPosition.z - enemyPosition.z;
    f32 distance = deltaX * deltaX + deltaZ * deltaZ;
    if (distance > nearestDistance) {
      continue;
    }

    if (leaderAcc.getWorldTransform().unknown00.y - enemyAcc.getWorldTransform().unknown00.y > 2.0f) {
      continue;
    }

    nearest = handle;
    nearestDistance = distance;
  }

  return nearest;
}

bool GfGameUtil::enterPlayerBattle(bool isStart, GF_OBJ_HANDLE *target, bool isForce) {
  GF_OBJ_HANDLE *mover = GfGameManager::getControlMover();
  if (mover == unknown020) {
    return false;
  }

  GfObjAcc moverAcc(mover);
  if (moverAcc.isBattle()) {
    return true;
  }

  bool isChangeTarget = true;
  if (target == unknown020) {
    GfObjAcc targetAcc(moverAcc.getTarget());
    if (targetAcc.isValid() && targetAcc.getType() == OBJECT_TYPE_ENEMY) {
      isChangeTarget = false;
    } else {
      if (!isForce) {
        return false;
      }

      target = searchNearestEnemyFromLeader();
      if (target == unknown020) {
        return false;
      }
    }
  }

  if (isChangeTarget) {
    GfObjAcc targetAcc(target);
    MsgGameChangeTarget changeTarget(target);
    moverAcc.getObj()->sendMessage(moverAcc.getObj(), changeTarget);
  }

  // The game leaves the fields at 0x0c and 0x10 of the message unset, and sets the start condition after the message header: `MsgPcBattleStart battleStart(isStart)` does not match
  // (the conversion of `isStart` is made before the header size, first difference at 0x710034d8b0: `and w8, w19, #0x1` where the game has `orr w8, wzr, #0x40`).
  MsgPcBattleStart battleStart(0);
  battleStart.unknown08 = isStart;
  moverAcc.getObj()->sendMessage(moverAcc.getObj(), battleStart);
  if (GfGameScene *scene = GfGameScene::get()) {
    scene->setForceBattleTime(3.0f);
  }

  return true;
}

void GfGameUtil::setEnterbattleEnemyForDebug() {
  GF_OBJ_HANDLE *nearest = unknown020;
  f32 nearestDistance = 100000.0f;
  for (GF_OBJ_HANDLE *const &handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
    GfObjAcc acc(handle);
    mm::Vec3 difference = GfGameManager::getControlMoverPosition() - acc.getWorldTransform().unknown00;
    f32 distance = difference.unknown007();
    if (!(nearestDistance < distance)) {
      nearest = handle;
      nearestDistance = distance;
    }
  }

  if (nearest != unknown020) {
    GfObjAcc acc(nearest);
    GfComBehaviorEnemy *behavior = acc.getObj()->getComponent<GfComBehaviorEnemy>();
    if (behavior != nullptr) {
      GfComProperty *property = acc.getObj()->getComponent<GfComProperty>();
      GF_OBJ_HANDLE *leader = GfGameManager::getPartyLeaderDriver();
      if (property->unknown18) {
        property->unknown18->handle = leader;
      }
      behavior->setStateId(enemy::STATE_ID_UNKNOWN_0);
    }
  }
}

const char *GfGameUtil::getBladeModel(u32 blade, bool isDefault) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  if (!dataBlade.unknown720.empty() && !isDefault && isCondBladeModel(blade)) {
    return dataBlade.unknown720.c_str();
  }

  return dataBlade.unknown70c.c_str();
}

bool GfGameUtil::isCondBladeModel(u32 blade) {
  if (GfGameManager::isChangeNormalHomuraForce(blade)) {
    return false;
  }

  GfObjAcc objAcc(GfGameParty::getHandleDriver(GfGameParty::getPartyId(OBJECT_TYPE_BLADE, blade)));
  if (objAcc.isValid() && objAcc.isBattle()) {
    return false;
  }

  if (GfGameManager::isBattle()) {
    return false;
  }

  return GfGameCond::isGameCond(GfDataBlade::getSDataBlade(blade).unknown82a);
}

const char *GfGameUtil::getBladeMotion(u32 blade, bool isDefault) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  if (!dataBlade.unknown748.empty() && !isDefault && isCondBladeModel(blade)) {
    return dataBlade.unknown748.c_str();
  }

  return dataBlade.unknown734.c_str();
}

const char *GfGameUtil::getDriverModel(u32 driver) {
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  const char *model2 = bdatDriver->getChrDrModel2(driver);
  if (model2 != nullptr && *model2 != '\0' && isCondDriverModel(driver)) {
    return bdatDriver->getChrDrModel2(driver);
  }

  return bdatDriver->getChrDrModel(driver);
}

bool GfGameUtil::isCondDriverModel(u32 driver) { return GfGameCond::isGameCond(GfBdatChrDr::get()->getChrDrCondition(driver)); }

const char *GfGameUtil::getSalvageDriverModel(u32 driver) {
  if (driver == DRIVER_UNKNOWN_1) {
    return isTrueRex() ? "pc/pc000104" : "pc/pc000102";
  }

  return "";
}

void GfGameUtil::changeStopLayer(GF_OBJ_HANDLE *handle, bool isStop) {
  GfObjAcc acc(handle);
  if (acc.isValid()) {
    u32 stopLayer = isStop ? 1 : 4;
    GfObj *obj = acc.getObj();
    int stopSection = GfObjUtil::getLayerSection(stopLayer);
    u32 layer = acc.getLayer();
    int section = GfObjUtil::getLayerSection(layer);
    int sectionDiff = stopSection - section;
    if (stopSection != section && GfObjUtil::getParentHandle(handle) == unknown020) {
      for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = obj->unknownb8.begin(), last = obj->unknownb8.end(); it != last; ++it) {
        GfObj *child = mm::mtl::dynamicCast<GfObj>(it.operator->());
        GfObjUtil::changeLayer(child, child->m_layer + sectionDiff);
      }
      GfObjUtil::changeLayer(obj, layer + sectionDiff);
    }
  }
}

u32 GfGameUtil::getNowHp(GF_OBJ_HANDLE *handle, u32 objectType, u32 id) {
  GfStatusProperty *status = GfComProperty::unknown001(GfObjUtil::getObj(handle));
  if (status != nullptr) {
    return status->unknown10;
  }

  DataParamAcc dataParamAcc(objectType, id, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getHpMax(true);
}

u32 GfGameUtil::getMaxHp(GF_OBJ_HANDLE *handle, u32 objectType, u32 id) {
  GfStatusProperty *status = GfComProperty::unknown001(GfObjUtil::getObj(handle));
  if (status != nullptr) {
    return status->unknown0c;
  }

  DataParamAcc dataParamAcc(objectType, id, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getHpMax(true);
}

bool GfGameUtil::getNowHpForUi(GF_OBJ_HANDLE *handle, u32 *hp) {
  GfObjProperty *property = GfObjUtil::getProperty(handle);
  if (property == nullptr || property->unknown10 == nullptr) {
    return false;
  }

  *hp = property->unknown10->unknown04;
  return true;
}

bool GfGameUtil::getMaxHpForUi(GF_OBJ_HANDLE *handle, u32 *maxHp) {
  GfObjProperty *property = GfObjUtil::getProperty(handle);
  if (property == nullptr || property->unknown10 == nullptr) {
    return false;
  }

  *maxHp = property->unknown10->unknown00;
  return true;
}

void GfGameUtil::incGameClearCount() {
  GfGameFlag::setLocal(1, FLAG_UNKNOWN_48589, 1);
  SDataGame *dataGame = GfDataManager::getDataGame();
  if (dataGame->m_gameClearCount < GAME_UNKNOWN_9999) {
    dataGame->m_gameClearCount++;
  }
}

void GfGameUtil::refreshEnhanceState(u32 driver) {
  GfObj *obj = GfObjUtil::getObj(GfGameParty::getHandleDriverByBdatID(driver));
  if (obj == nullptr) {
    return;
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  MsgObjectMaxHp message(dataParamAcc.getHpMax(false));
  obj->sendMessage(obj, message);
}

void GfGameUtil::makeWeaponStateIdle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isBattle) {
  const char *motionName = util::getFilePtrFromPath(GfObjUtil::getMotionResourceName(handle));
  state = "S_";
  state += motionName;
  state += "_";
  state += isBattle ? "btidle" : "idle";
}

void GfGameUtil::makeWeaponStateIdle(mm::mtl::FixStr<32> &state, u32 driver, bool isBattle) {
  const char *motionName = util::getFilePtrFromPath(GfDataDriver::getMotionResourceName(driver));
  state = "S_";
  state += motionName;
  state += "_";
  state += isBattle ? "btidle" : "idle";
}

void GfGameUtil::makeWeaponStateStartBattle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle) {
  state = "S_";
  state += util::getFilePtrFromPath(GfObjUtil::getMotionResourceName(handle));
  state += "_";
  state += "btstart";
}

void GfGameUtil::makeStateIdle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isBattle) {
  if (!isBattle) {
    state = "S_idle";
    return;
  }

  DataParamAcc dataParamAcc(handle);
  if (dataParamAcc.getObjType() == OBJECT_TYPE_BLADE || dataParamAcc.getObjType() == OBJECT_TYPE_ENEMY) {
    state = "S_btidle";
    return;
  }

  u32 blade = dataParamAcc.getBlade(-1, false);
  if (blade == 0) {
    return;
  }

  if (GfGameManager::isEvent(false)) {
    u32 weaponType = GfDataBlade::getBladeWpnType(blade);
    if (dataParamAcc.getObjType() == OBJECT_TYPE_PC && (weaponType == WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_18 || weaponType == WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_19)) {
      state = "S_btidle";
      return;
    }
  }

  makeWeaponBattleIdleState(state, GfDataBlade::getBladeWpnType(blade));
}

void GfGameUtil::makeStateIdleByBlade(mm::mtl::FixStr<32> &state, u32 blade, bool isBattle) {
  if (!isBattle) {
    state = "S_idle";
    return;
  }

  if (blade == 0) {
    return;
  }

  u32 weaponType = GfDataBlade::getBladeWpnType(blade);
  if (GfGameManager::isEvent(false) && (weaponType == WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_18 || weaponType == WEAPON_TYPE_EVENT_BATTLE_IDLE_UNKNOWN_19)) {
    state = "S_btidle";
    return;
  }

  makeWeaponBattleIdleState(state, weaponType);
}

void GfGameUtil::makeWeaponCommandBattle(mm::mtl::FixStr<32> &command, GF_OBJ_HANDLE *handle, bool isStart, bool isMotion) {
  const char *resourceName = isMotion ? GfObjUtil::getMotionResourceName(handle) : GfObjUtil::getResourceName(handle);
  const char *fileName = util::getFilePtrFromPath(resourceName);
  command = "C_";
  command += fileName;
  command += "_";
  command += isStart ? "btstart" : "btend";
}

void GfGameUtil::makeWeaponCommandBattle(mm::mtl::FixStr<32> &command, u32 driver, bool isStart, bool isMotion) {
  const char *resourceName = isMotion ? GfDataDriver::getMotionResourceName(driver) : GfDataDriver::getModelResourceName(driver);
  const char *fileName = util::getFilePtrFromPath(resourceName);
  command = "C_";
  command += fileName;
  command += "_";
  command += isStart ? "btstart" : "btend";
}

void GfGameUtil::makeWeaponRecieveStateForUiModel(mm::mtl::FixStr<32> &state, u32 weaponType) {
  if (weaponType >= 10) {
    state.format("S_%d_bladearts_01", weaponType);
  } else {
    state.format("S_0%d_bladearts_01", weaponType);
  }
}

void GfGameUtil::makeCommandBattle(mm::mtl::FixStr<32> &command, bool isStart) {
  command = "C_";
  command += isStart ? "btstart" : "btend";
}

void GfGameUtil::makeStateBattle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isStart) {
  GfObjAcc objAcc(handle);
  u32 type = objAcc.getType();
  u32 bdatId = objAcc.getBdatId();
  if (type == OBJECT_TYPE_PC && !(bdatId >= DRIVER_UNKNOWN_7 && bdatId <= DRIVER_UNKNOWN_9)) {
    DataParamAcc dataParamAcc(handle);
    state.format("S_%02d_", dataParamAcc.getWeaponType(-1, false));
  } else {
    state = "S_";
  }

  state += isStart ? "btstart" : "btend";
}

void GfGameUtil::makeStateBattleByBlade(mm::mtl::FixStr<32> &state, u32 blade, bool isStart) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  state.format("S_%02d_", dataParamAcc.getWeaponType(-1, false));
  state += isStart ? "btstart" : "btend";
}

void GfGameUtil::getOwnerBonus(OwnerBonus &ownerBonus) {
  ownerBonus = OwnerBonus();
  GfBdatItem *bdatItem = GfBdatItem::get();
  mm::mtl::FixedVector<GfItem, 1024> items;
  GfItemUtil::getInfo(items, ItemType::ITEM_TYPE_UNKNOWN_6, false);
  for (GfItem *item = items.begin(); item != items.end(); item++) {
    if (bdatItem->getPreciousCategory(item->unknown00) == PRECIOUS_CATEGORY_UNKNOWN_28) {
      u32 type = bdatItem->getPreciousType(item->unknown00);
      if (type != 0) {
        GfBdatItem *bdat = GfBdatItem::get();
        u32 bonusType = bdat->getOwnerBonusType(type);
        s16 value = bdat->getOwnerBonusValue(type);
        s16 max = bdat->getOwnerBonusParamMax(bonusType);
        s16 *bonus = ownerBonus.unknown00;
        s16 total = bonus[bonusType] + value;
        bonus[bonusType] = total;
        if (total > max) {
          ownerBonus.unknown00[bonusType] = max;
        }
      }
    }
  }
}

void GfGameUtil::requestFieldDamage(GF_OBJ_HANDLE *handle) {
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setDamageCharacter(handle);
  }
}

void GfGameUtil::changeObjAttribute(GF_OBJ_HANDLE *handle, u32 attribute) {
  DataParamAcc dataParamAcc(handle);
  u32 objectType = dataParamAcc.getObjType();
  if (objectType == OBJECT_TYPE_PC || objectType == OBJECT_TYPE_BLADE) {
    GfReqCommand::reqChangeAttribute(dataParamAcc.getObjType(), dataParamAcc.getBlade(-1, false), attribute);
  }
}

u32 GfGameUtil::getObjAttribute(GF_OBJ_HANDLE *handle) {
  DataParamAcc dataParamAcc(handle);
  return dataParamAcc.getAttribute(-1, false);
}

void GfGameUtil::addInGameLog(GAMELOG_PRIO priority, const char *format, ...) {
  va_list arguments;
  va_start(arguments, format);
  va_end(arguments);
}

void GfGameUtil::setBladeSelect(GF_OBJ_HANDLE *handle, int slot) {
  DataParamAcc dataParamAcc(handle);
  u32 oldAttribute = dataParamAcc.getAttribute(-1, false);
  dataParamAcc.setBladeSet(slot);
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj != nullptr) {
    MsgObjectNotifyChangeAttribute message;
    message.unknown08 = dataParamAcc.getAttribute(-1, false);
    message.unknown0c = oldAttribute;
    obj->sendMessage(obj, message);
  }
}

GF_OBJ_HANDLE *GfGameUtil::getDebugPickObj() { return unknown020; }

void GfGameUtil::startWire(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, f32 time) {
  if (GfGameScene::get() == nullptr) {
    return;
  }

  GfAppendWire *wire = GfGameScene::get()->getAppendControl(handle);
  if (wire != nullptr) {
    wire->startWire(target, time);
  }
}

void GfGameUtil::startWireWithClose(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, f32 time, f32 closeTime, f32 closeDistance) {
  if (GfGameScene::get() == nullptr) {
    return;
  }

  GfAppendWire *wire = GfGameScene::get()->getAppendControl(handle);
  if (wire != nullptr) {
    wire->startWireWithClose(target, time, closeTime, closeDistance);
  }
}

void GfGameUtil::startWireWithBone(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, const char *bone, f32 time) {
  if (GfGameScene::get() == nullptr) {
    return;
  }

  GfAppendWire *wire = GfGameScene::get()->getAppendControl(handle);
  if (wire != nullptr) {
    wire->startWireWithBone(target, bone, time);
  }
}

void GfGameUtil::endWire(GF_OBJ_HANDLE *handle, f32 time) {
  if (GfGameScene::get() == nullptr) {
    return;
  }

  GfAppendWire *wire = GfGameScene::get()->getAppendControl(handle);
  if (wire != nullptr) {
    wire->endWire(time);
  }
}

void GfGameUtil::setGameObjWait(GF_OBJ_HANDLE *handle, bool isWait) {
  GfObjUtil::setFlag(handle, OBJ_FLAG_UNKNOWN_16, isWait);
  mm::mtl::FixedList<GF_OBJ_HANDLE *, OBJ_UNKNOWN_768> followObjs;
  if (GfObjManager::get() != nullptr && GfObjManager::get()->getFollowObj(followObjs, handle)) {
    for (GF_OBJ_HANDLE *followObj : followObjs) {
      setGameObjWait(followObj, isWait);
    }
  }
}

bool GfGameUtil::isGameObjWait(GF_OBJ_HANDLE *handle) { return GfObjUtil::testFlag(handle, OBJ_FLAG_UNKNOWN_16); }

bool GfGameUtil::isPlayVoice(GF_OBJ_HANDLE *handle) { return GfGameVoice::getResult(handle) == CV_RESULT_UNKNOWN_2; }

void GfGameUtil::levelupForEnemy(GF_OBJ_HANDLE *handle, u32 addLevel) {
  DataParamAcc dataParamAcc(handle);
  GfObjSetupEnemy *setup = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  if (setup == nullptr) {
    return;
  }

  u32 levelMax = GfBdatChrEnParam::get()->getChrEnParamTableEnd() - 1;
  u32 level = dataParamAcc.getLevel(false) + addLevel;
  GfDataEnemy::setupGameParamForLevel(*setup->m_enemy, level > levelMax ? levelMax : level);
  GfObj *obj = GfObjUtil::getObj(handle);
  MsgObjectMaxHp changeHpMax(dataParamAcc.getHpMax(false));
  obj->sendMessage(obj, changeHpMax);
  u32 maxHp = dataParamAcc.getHpMax(false);
  u32 hp = dataParamAcc.getHp();
  if (hp < maxHp) {
    MsgObjectHealHp healHp(maxHp - hp, HEAL_TYPE_UNKNOWN_0);
    obj = GfObjUtil::getObj(handle);
    obj->sendMessage(obj, healHp);
  }
}

bool GfGameUtil::isDispWorldMap(u32 map) {
  u32 condition = GfBdatMaplist::get()->getMaplistmapON_cndID(map);
  return condition != 0 && GfGameCond::isGameCond(condition);
}

u32 GfGameUtil::getBladeOnBookedItem(u32 blade) {
  u32 item = GfDataBlade::getBookedItemInfo(blade);
  if (item == 0) {
    return 0;
  }

  return GfItemUtil::getItemBoxCount(item) == 0 ? 0 : item;
}

bool GfGameUtil::execActivateUnuseForBlade(u32 blade, bool isRelease) {
  if (GfDataBlade::isCommonBlade(blade)) {
    GfKizunaringBlade::removeAchievement(blade);
  }

  if (isRelease) {
    for (u32 slot = 0; slot < GfDataBlade::getEquipOrbMax(blade); slot++) {
      GfEquipUtil::equipBladeOrb(blade, 0, slot, GfItemHandle(0));
    }
  }

  ActivateType activateType = GfDataBlade::getBladeActivateType(GfDataBlade::getSDataBlade(blade));
  if (GfDataBlade::setActivateUnuse(blade)) {
    if (isRelease && GfDataBlade::isRareBlade(blade)) {
      GfDataBlade::resetAttachedParty(blade);
    }

    GfEvent::callBladeActivate(blade, activateType, ACTIVATE_TYPE_UNKNOWN_0);
  }

  return false;
}

bool GfGameUtil::execActivateMercenaryTeamForBlade(u32 blade) {
  if (GfDataBlade::isActivateMercenaryTeam(blade)) {
    return false;
  }

  ActivateType activateType = GfDataBlade::getBladeActivateType(GfDataBlade::getSDataBlade(blade));
  GfDataBlade::setActivateMercenaryTeam(blade);
  GfEvent::callBladeActivate(blade, activateType, ACTIVATE_TYPE_UNKNOWN_3);
  return true;
}

bool GfGameUtil::execActivateReserverForBlade(u32 blade) {
  ActivateType activateType = GfDataBlade::getBladeActivateType(GfDataBlade::getSDataBlade(blade));
  if (GfDataBlade::isActivateReserver(blade)) {
    if (GfDataBlade::getSetDriver(blade) != 0) {
      GfDataDriver::unsetBlade(blade);
    }

    return true;
  }

  if (!GfDataBlade::setActivateReserver(blade)) {
    return false;
  }

  GfEvent::callBladeActivate(blade, activateType, ACTIVATE_TYPE_UNKNOWN_1);
  return true;
}

void GfGameUtil::execEquipMercenariesBlade(u32 driver, u32 blade) {
  if (!GfDataBlade::isActivateMercenaryTeam(blade)) {
    return;
  }

  if (GfDataDriver::getBladeSet(driver) >= 0 && !GfDataBlade::isDummyBlade(GfDataDriver::getBlade(driver, -1))) {
    return;
  }

  u32 team = GfDataMercenaries::getTeamID(blade);
  GfGameMercenaries::cancelMission(GfDataMercenaries::getMissionIdByBlade(blade));
  GfGameMercenaries::clearTeamMember(team);
  if (GfDataBlade::isActivateReserver(blade)) {
    GfDataBlade::setActivateDriver(blade, -1, driver, 0);
  }
}

// Inferred helper: adds the blades set to a driver, except the dummy ones, to a list; original name unknown (0x7100350e28).
static void unknown004(mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> &blades, u32 driver) {
  for (u32 slot = 0; slot < 3; slot++) {
    u32 blade = GfDataDriver::getBlade(driver, slot);
    if (blade != 0 && !GfDataBlade::isDummyBlade(blade)) {
      blades.unknown002(blade);
    }
  }
}

void GfGameUtil::addTrusuPointByLastKizunaTalk() {
  mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> blades;
  unknown004(blades, DRIVER_UNKNOWN_1);
  unknown004(blades, DRIVER_UNKNOWN_2);
  unknown004(blades, DRIVER_UNKNOWN_6);
  unknown004(blades, DRIVER_UNKNOWN_3);
  blades.unknown002(BLADE_HOMURA);
  blades.unknown002(BLADE_HIKARI);
  blades.unknown002(BLADE_UNKNOWN_1011);
  blades.unknown002(BLADE_UNKNOWN_1005);
  blades.unknown002(BLADE_UNKNOWN_1006);
  blades.unknown002(BLADE_UNKNOWN_1007);
  for (u16 blade : blades) {
    addTrustPoint(blade, 300);
  }
}

u32 GfGameUtil::execAddRareBlade(const SDataBlade &dataBlade) {
  u32 blade = GfDataBlade::addRareBlade(dataBlade);
  if (blade != 0) {
    SDataBlade &addedBlade = GfDataBlade::getSDataBlade(blade);
    ActivateType activateType = GfDataBlade::getBladeActivateType(addedBlade);
    if (blade == BLADE_UNKNOWN_1022) {
      GfDataBlade::setCreator(BLADE_UNKNOWN_1050, GfDataBlade::getCreator(BLADE_UNKNOWN_1022));
    }

    if (addedBlade.m_createEvent != 0) {
      setWatchedEvent(addedBlade.m_createEvent);
    }

    GfEvent::callBladeActivate(blade, activateType, ACTIVATE_TYPE_UNKNOWN_1);
  }

  return blade;
}

// Inferred helper: fills a saved event entry with the game state of the moment; original name unknown (0x7100356c34).
static void unknown086(unknown125 &entry, u32 event) {
  entry.unknown00 = event;
  GfFieldTime *fieldTime = GfFieldTime::get();
  if (fieldTime != nullptr) {
    entry.unknown4c = fieldTime->getGameTime();
  }

  entry.unknown50 = GfFieldWeather::getCurrentMapWeatherID(false);
  entry.unknown52 = GfFieldWeather::getCurrentWtrType(false);
  for (u32 i = 0; i < 9; i++) {
    DataParamAcc acc(OBJECT_TYPE_PC, i + 1, GIMMICK_TYPE_UNKNOWN_0);
    entry.unknown0e[i] = acc.getEquipWeapon(-1, false);
    entry.unknown2e[i] = acc.getBlade(-1, false);
  }
}

// Inferred helper: appends a saved event entry unless the list is full; original name unknown.
static void unknown087(SDataGame &dataGame, const unknown125 &entry) {
  if (dataGame.unknown10ae84.unknownc350 < 500) {
    dataGame.unknown10ae84.unknown00[dataGame.unknown10ae84.unknownc350++] = entry;
  }
}

// The three arms write out the lookup of the data game, the saved event test and the entry set up (ruling 8; 3 repeats of 5 statements): a helper that takes the entry from the caller constructs it
// before the saved event test, where the game constructs it after (182 instructions against 151); the game calls getDataGame once per arm.
void GfGameUtil::setWatchedEvent(u32 event) {
  GfDataEvent::setWatchedEventFlag(event);
  if (GfDataEvent::isSaveScenarioEvent(event)) {
    SDataGame *dataGame = GfDataManager::getDataGame();
    if (GfDataEvent::isSavedEvent(event, *dataGame)) {
      return;
    }

    unknown125 entry;
    unknown086(entry, event);
    unknown087(*dataGame, entry);
  } else if (GfDataEvent::isBladeQuestEvent(event)) {
    SDataGame *dataGame = GfDataManager::getDataGame();
    if (GfDataEvent::isSavedEvent(event, *dataGame)) {
      return;
    }

    unknown125 entry;
    unknown086(entry, event);
    entry.unknown02 = GfDataEvent::getBladeQuestDriver(event);
    unknown087(*dataGame, entry);
  } else if (GfDataEvent::isBladeCreateEvent(event)) {
    SDataGame *dataGame = GfDataManager::getDataGame();
    if (GfDataEvent::isSavedEvent(event, *dataGame)) {
      return;
    }

    unknown125 entry;
    unknown086(entry, event);
    u32 blade = GfGameEvent::getPlayBladeId();
    if (blade != 0) {
      entry.unknown02 = GfDataBlade::getCreator(blade);
      entry.unknown08 = GfDataBlade::getAttribute(blade) & 0xff;
      for (u32 part = 0; part < 4; part++) {
        if (GfDataBlade::getExtraParts(blade, part)) {
          entry.unknown0a = part;
          break;
        }
      }

      entry.unknown04 = blade;
      entry.unknown06 = GfDataBlade::getVoiceID(blade);
    }

    unknown087(*dataGame, entry);
  }
}

u32 GfGameUtil::execAddCommonBlade(const SDataBlade &dataBlade) {
  u32 blade = GfDataBlade::addCommonBlade(dataBlade);
  if (blade != 0) {
    SDataBlade &addedBlade = GfDataBlade::getSDataBlade(blade);
    if (addedBlade.m_createEvent != 0) {
      setWatchedEvent(addedBlade.m_createEvent);
    }

    GfEvent::callBladeActivate(blade, ACTIVATE_TYPE_UNKNOWN_0, ACTIVATE_TYPE_UNKNOWN_1);
  }

  return blade;
}

void GfGameUtil::changeAlphaBelonging(GF_OBJ_HANDLE *handle, u32 belonging, f32 alpha, f32 time) {
  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_2);
  if (weapon == nullptr) {
    return;
  }

  switch (belonging) {
  case BELONGING_UNKNOWN_2:
    SCOM_OBJ_ALPHA::create(weapon->getCurrentHandles()[1], time, alpha);
    break;
  case BELONGING_UNKNOWN_1:
    SCOM_OBJ_ALPHA::create(weapon->getCurrentHandles()[0], time, alpha);
    break;
  }
}

bool GfGameUtil::hasBelonging(GF_OBJ_HANDLE *handle, u32 belonging) {
  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_2);
  if (weapon == nullptr) {
    return false;
  }

  switch (belonging) {
  case BELONGING_UNKNOWN_2:
    return weapon->getCurrentHandles()[1] != unknown020;
  case BELONGING_UNKNOWN_1:
    return weapon->getCurrentHandles()[0] != unknown020;
  default:
    return false;
  }
}

bool GfGameUtil::execTurnCmd(const ExecTurnCmdInfo &info) {
  GfObjAcc objAcc(info.m_GF_OBJ_HANDLE);
  GfObj *obj = objAcc.getObj();
  if (obj == nullptr) {
    return false;
  }

  if (GfComBehaviorEvent *event = obj->getComponent<GfComBehaviorEvent>()) {
    event->execTurnCmd(info.unknown08, info.unknown0c, info.unknown10, info.unknown14);
  } else if (GfComBehaviorEnemy *enemy = obj->getComponent<GfComBehaviorEnemy>()) {
    enemy->execTurnCmd(info.unknown08, info.unknown0c, info.unknown10, info.unknown14);
  } else if (GfComBehaviorNpc *npc = obj->getComponent<GfComBehaviorNpc>()) {
    npc->execTurnCmd(info.unknown08, info.unknown0c, info.unknown10, info.unknown14);
  } else {
    return false;
  }

  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// GfGameUtil::disposeTurnEnd (0x710034cb8c): direct calls, command locals (pointer or reference) and accessors give 179 instructions instead of 178.
// Without the enemy overload clang keeps the command address across calls; without either other overload it merges that command's last two CreateInfo stores.
static inline void disposeTurnCmd(GfComBehaviorEvent *event) { event->unknowna0.dispose(); }
static inline void disposeTurnCmd(GfComBehaviorEnemy *enemy) { enemy->unknown53f0.dispose(); }
static inline void disposeTurnCmd(GfComBehaviorNpc *npc) { npc->unknown2e0.dispose(); }

void GfGameUtil::disposeTurnEnd(GF_OBJ_HANDLE *handle) {
  GfObjAcc objAcc(handle);
  GfObj *obj = objAcc.getObj();
  if (obj == nullptr) {
    return;
  }

  if (GfComBehaviorEvent *event = obj->getComponent<GfComBehaviorEvent>()) {
    disposeTurnCmd(event);
  } else if (GfComBehaviorEnemy *enemy = obj->getComponent<GfComBehaviorEnemy>()) {
    disposeTurnCmd(enemy);
  } else if (GfComBehaviorNpc *npc = obj->getComponent<GfComBehaviorNpc>()) {
    disposeTurnCmd(npc);
  }
}

bool GfGameUtil::isTurnEnd(GF_OBJ_HANDLE *handle) {
  GfObjAcc objAcc(handle);
  GfObj *obj = objAcc.getObj();
  if (obj == nullptr) {
    return false;
  }

  if (GfComBehaviorEvent *event = obj->getComponent<GfComBehaviorEvent>()) {
    return event->unknowna0.unknown6c;
  }
  if (GfComBehaviorEnemy *enemy = obj->getComponent<GfComBehaviorEnemy>()) {
    return enemy->unknown53f0.unknown6c;
  }
  if (GfComBehaviorNpc *npc = obj->getComponent<GfComBehaviorNpc>()) {
    return npc->unknown2e0.unknown6c;
  }

  return false;
}

void GfGameUtil::execAddDevelopPointArcadia2Iyasaki() {
  u32 point = GfDataDevelop::getPoint(NATION_UNKNOWN_6);
  GfDataDevelop::resetPoint(NATION_UNKNOWN_6);
  SCOM_ADD_DEVELOP::create(NATION_UNKNOWN_5, point);
}

void GfGameUtil::dispRexCrystal(GF_OBJ_HANDLE *handle, bool isDisp) {
  GfObjAcc objAcc(handle);
  int mesh = objAcc.getExtMeshIdx("cc_rex");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, isDisp ? 1.0f : 0.0f);
  }
}

void GfGameUtil::dispHomuraCrystal(GF_OBJ_HANDLE *handle, bool isDisp) {
  if (handle == unknown020) {
    return;
  }

  GfObjAcc objAcc(handle);
  int mesh = objAcc.getExtMeshIdx("cc_homu");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, isDisp ? 1.0f : 0.0f);
  }

  mesh = objAcc.getExtMeshIdx("cc_zohar");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, isDisp ? 0.0f : 1.0f);
  }
}

void GfGameUtil::dispMetsuCrystal(GF_OBJ_HANDLE *handle, bool isDisp) {
  if (handle == unknown020) {
    return;
  }

  GfObjAcc objAcc(handle);
  int mesh = objAcc.getExtMeshIdx("Front_Armor");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, isDisp ? 1.0f : 0.0f);
  }
}

void GfGameUtil::setSaikaLensOff(GF_OBJ_HANDLE *handle) {
  u16 scenarioFlag = GfDataUtil::getScenarioFlag();
  GfObjAcc objAcc(handle);
  switch (objAcc.getType()) {
  case OBJECT_TYPE_BLADE:
    if (objAcc.getBladeId() != BLADE_SAIKA) {
      return;
    }
    break;
  case OBJECT_TYPE_ENEMY:
    if (GfBdatChrEnArrange::get()->getChrEnArrangeBladeID(objAcc.getEnArrangeId()) != BLADE_SAIKA) {
      return;
    }
    break;
  }

  int mesh = objAcc.getExtMeshIdx("mt_lens_L");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, scenarioFlag > SCENARIO_UNKNOWN_7024 ? 0.0f : 1.0f);
  }

  mesh = objAcc.getExtMeshIdx("mt_lens_R");
  if (mesh >= 0) {
    objAcc.setExtMeshAlpha(mesh, scenarioFlag > SCENARIO_UNKNOWN_7024 ? 0.0f : 1.0f);
  }
}

void GfGameUtil::setSaikaLensOff() {
  mm::mtl::FixedVector<GF_OBJ_HANDLE *, HANDLE_UNKNOWN_8> handles;
  for (GF_OBJ_HANDLE *const &handle : *GfGameObj::getList(OBJECT_TYPE_BLADE)) {
    DataParamAcc dataParamAcc(handle);
    if (dataParamAcc.isValid() && dataParamAcc.getBdatId() == BLADE_SAIKA) {
      handles.push_back(handle);
    }
  }

  GfBdatChrEnArrange *bdatEnemyArrange = GfBdatChrEnArrange::get();
  for (GF_OBJ_HANDLE *const &handle : *GfGameObj::getListEnemyBlade()) {
    DataParamAcc dataParamAcc(handle);
    if (bdatEnemyArrange->getChrEnArrangeBladeID(dataParamAcc.isValid() ? dataParamAcc.getBdatId() : 0) == BLADE_SAIKA) {
      handles.push_back(handle);
    }
  }

  for (GF_OBJ_HANDLE *handle : handles) {
    setSaikaLensOff(handle);
  }
}

bool GfGameUtil::isDummyBlade(GF_OBJ_HANDLE *handle) {
  DataParamAcc dataParamAcc(handle);
  if (dataParamAcc.getObjType() != OBJECT_TYPE_BLADE) {
    return false;
  }

  return GfDataBlade::isDummyBlade(dataParamAcc.isValid() ? dataParamAcc.getBdatId() : 0);
}

GF_OBJ_HANDLE *GfGameUtil::getWeaponOwner(GF_OBJ_HANDLE *handle) {
  GF_OBJ_HANDLE *owner = GfObjUtil::getOwner(handle);
  GfAppendInfo *info = GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_0);
  if (info != nullptr) {
    GfObjSetupWeapon *setup = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
    if (setup != nullptr && info->unknown00[1].size() != 0 && !setup->m_initParamWeapon.m_append.unknown80) {
      return GfMountManager::getHandle(owner, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_3);
    }
  }
  return owner;
}

GF_OBJ_HANDLE *GfGameUtil::getDriverWeaponRight(GF_OBJ_HANDLE *handle) {
  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_0);
  if (weapon != nullptr) {
    GF_OBJ_HANDLE *weaponHandle = weapon->getCurrentHandles()[0];
    if (weaponHandle != unknown020) {
      return weaponHandle;
    }
  }

  weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_3);
  if (weapon != nullptr) {
    GF_OBJ_HANDLE *weaponHandle = weapon->getCurrentHandles()[0];
    if (weaponHandle != unknown020) {
      return weaponHandle;
    }
  }

  return unknown020;
}

GF_OBJ_HANDLE *GfGameUtil::getDriverWeaponLeft(GF_OBJ_HANDLE *handle) {
  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_0);
  if (weapon != nullptr) {
    GF_OBJ_HANDLE *weaponHandle = weapon->getCurrentHandles()[1];
    if (weaponHandle != unknown020) {
      return weaponHandle;
    }
  }

  weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_3);
  if (weapon != nullptr) {
    GF_OBJ_HANDLE *weaponHandle = weapon->getCurrentHandles()[0];
    if (weaponHandle != unknown020) {
      return weaponHandle;
    }
  }

  return unknown020;
}

void GfGameUtil::setKosmosArts3EnableBothWeapon(GF_OBJ_HANDLE *handle, bool isEnable) {
  GfObjAcc objAcc(handle);
  if (objAcc.getType() != OBJECT_TYPE_BLADE || objAcc.getBladeId() != BLADE_KOSMOS) {
    return;
  }

  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_0);
  if (weapon == nullptr) {
    return;
  }

  bool isAlternate = weapon->unknowna8;
  weapon->unknowna8 = false;
  GfObjAcc weaponAcc(weapon->getCurrentHandles()[1]);
  weaponAcc.setDisp(OBJDISP_UNKNOWN_5, isEnable);
  GfObj *obj = weaponAcc.getObj();
  if (obj != nullptr) {
    obj->setUpdateComponent(isEnable);
  }

  weapon->unknowna8 = isAlternate;
}

bool GfGameUtil::isHomuraHoodStyle() { return GfGameCond::isGameCond(GfDataBlade::getSDataBlade(BLADE_HOMURA).unknown82a); }

bool GfGameUtil::isTrueRex() { return GfGameCond::isGameCond(GfBdatChrDr::get()->getChrDrCondition(DRIVER_UNKNOWN_1)); }

bool GfGameUtil::isDriverEquipBlade(u32 driver, u32 blade) {
  if (driver == 0) {
    return false;
  }

  if (!GfDataBlade::isActivateUnuse(blade)) {
    u32 setDriver = GfDataBlade::getSetDriver(blade);
    if (setDriver == 0 || !GfDataDriver::isActivateUnuse(setDriver)) {
      u32 creator = GfDataBlade::getCreator(blade);
      if (creator == 0) {
        return driver == DRIVER_UNKNOWN_1;
      }

      if (creator == driver) {
        return true;
      }

      if (GfDataHana::isValid(blade)) {
        return driver == DRIVER_UNKNOWN_4;
      }

      if ((driver == DRIVER_UNKNOWN_11 || driver == DRIVER_UNKNOWN_1) && isTrueRex()) {
        return true;
      }
    }
  }

  return false;
}

GF_OBJ_HANDLE *GfGameUtil::getJijiHandle() {
  GfWeapon *append = GfMountManager::getAppendHandles(GfGameParty::getHandleDriverByBdatID(DRIVER_UNKNOWN_1), GFATTACH_UNKNOWN_1);
  if (append == nullptr) {
    return unknown020;
  }

  GF_OBJ_HANDLE *jiji = unknown020;
  for (u32 index = 0; index < HANDLE_UNKNOWN_10_2; index++) {
    if (append->getCurrentHandles()[index] != unknown020) {
      jiji = append->getCurrentHandles()[index];
      break;
    }
  }

  if (jiji != unknown020) {
    GfObjAcc objAcc(jiji);
    if (!(objAcc.getAlphaNormal() <= 0.0f)) {
      return jiji;
    }
  }

  return unknown020;
}

void GfGameUtil::changeHikariCurrent(bool hikariCurrent) {
  GfDataBlade::setHikariCurrent(hikariCurrent);
  GfEvent::callHikariCurrent(hikariCurrent);
}

u32 GfGameUtil::getObjNumberByEnArrangeId(u32 arrange) {
  u32 number = GfGameObj::get() != nullptr ? GfGameObj::get()->getObjNumberByEnArrangeId(arrange) : 0;
  return GfObjUtil::getSetupObjNumberByEnArrangeId(arrange) + number;
}

void GfGameUtil::setMaxPartyGauge() {
  if (btl::DataManager::get() != nullptr) {
    btl::DataManager::get()->SetPartyGauge(PARTY_UNKNOWN_300, false);
  }
}

GF_OBJ_HANDLE *GfGameUtil::getBlade(GF_OBJ_HANDLE *handle) { return GfMountManager::getHandle(handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_3); }

// Inferred role: tells the blades whose driver and activation setupNewGameParam resets (the bit test of mask 0x27f7 at 0x710035273c, 0x7100352788, 0x71003527d8 and 0x7100352a00); original name
// unknown.
static bool unknown042(u32 blade) {
  switch (blade) {
  case BLADE_HOMURA:
  case BLADE_HIKARI:
  case BLADE_HOMURI:
  case BLADE_UNKNOWN_1005:
  case BLADE_UNKNOWN_1006:
  case BLADE_UNKNOWN_1007:
  case BLADE_SUZAKU:
  case BLADE_KAGUTSUCHI:
  case BLADE_SAIKA:
  case BLADE_UNKNOWN_1011:
  case BLADE_WADATSUMI:
    return true;
  default:
    return false;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Takes a blade out of the set of its driver and moves the selected slot of the driver to its first other blade (inlined in GfGameUtil::setupNewGameParam at 0x7100352a48).
// Forms tried without the helper: the same body inlined in the loop with `break` and the end of the search re-tested (1708 instructions against the game's 1705), the same body with `goto`
// (matches, but gotos are not accepted).
static void removeFromDriverSet(SDataBlade &dataBlade, u32 blade) {
  if (dataBlade.m_driverBySetBlade != 0) {
    SDataDriver &dataDriver = GfDataDriver::getSDataDriver(dataBlade.m_driverBySetBlade);
    for (int slot = 0; slot < GfDataDriver::getMaxSetBladeNum(dataBlade.m_driverBySetBlade); slot++) {
      if (dataDriver.unknown26[slot] == blade) {
        dataDriver.unknown26[slot] = 0;
        if (dataDriver.m_bladeSet == slot) {
          for (int next = 0; next < GfDataDriver::getMaxSetBladeNum(dataBlade.m_driverBySetBlade); next++) {
            if (dataDriver.unknown26[next] != 0) {
              dataDriver.m_bladeSet = next;
              return;
            }
          }
          dataDriver.m_bladeSet = -1;
        }
        return;
      }
    }
  }
}

// Inferred role: blades of the new game, read by GfGameUtil::setupNewGameParam from the rodata at 0x7100f6ab54; original name unknown.
static const u16 unknown044[12] = {BLADE_HOMURA,
                                   BLADE_HIKARI,
                                   BLADE_HOMURI,
                                   BLADE_BYAKKO,
                                   BLADE_SUZAKU,
                                   BLADE_KAGUTSUCHI,
                                   BLADE_SAIKA,
                                   BLADE_UNKNOWN_1005,
                                   BLADE_UNKNOWN_1006,
                                   BLADE_UNKNOWN_1007,
                                   BLADE_UNKNOWN_1011,
                                   BLADE_WADATSUMI};

void GfGameUtil::setupNewGameParam(const SDataGame &dataGame) {
  SDataGame *currentGame = GfDataManager::getDataGame();
  currentGame->unknown2c = dataGame.unknown2c;
  currentGame->unknown5a2c = dataGame.unknown5a2c;
  currentGame->unknown10ad4c = dataGame.unknown10ad4c;
  currentGame->unknown10ad48 = dataGame.unknown10ad48;
  currentGame->m_autoEventAfterLoad = dataGame.m_autoEventAfterLoad;
  currentGame->m_playerCameraDistance = dataGame.m_playerCameraDistance;
  currentGame->m_cameraFreeMode = dataGame.m_cameraFreeMode;
  currentGame->m_cameraPitch = dataGame.m_cameraPitch;
  currentGame->m_cameraYaw = dataGame.m_cameraYaw;
  currentGame->m_cameraHeight = dataGame.m_cameraHeight;
  currentGame->m_gameClearCount = dataGame.m_gameClearCount;
  currentGame->m_ether = dataGame.m_ether;
  currentGame->m_gameTime = dataGame.m_gameTime;
  currentGame->m_itemBox = dataGame.m_itemBox;
  currentGame->unknown10ad74 = dataGame.unknown10ad74;
  currentGame->unknown10ad40 = dataGame.unknown10ad40;
  currentGame->unknown10ad44 = dataGame.unknown10ad44;
  currentGame->m_coin = dataGame.m_coin;
  currentGame->m_collectFlagNewVersion = dataGame.m_collectFlagNewVersion;
  currentGame->m_money = dataGame.m_money;
  currentGame->m_elapseTime = dataGame.m_elapseTime;
  currentGame->m_rareBladeAppearType = dataGame.m_rareBladeAppearType;
  currentGame->m_saveRealTime = dataGame.m_saveRealTime;
  currentGame->m_taskAchieve = dataGame.m_taskAchieve;
  currentGame->unknown24 = dataGame.unknown24;
  // The game flag ranges copied from the save game. The numbers are indices into the flags of one width (the first argument, in bits), not the ids GfGameFlag::getFlag takes, and the game gives them
  // no name. Each range is a loop of its own in the game, some with a base and a count and the others with a first and a last index (SDataGame::unknown003, unknown002): a table of ranges walked by
  // one loop would give a single loop, so the calls stay written out (ruling 8; the quality gate reports the repeated statements).
  currentGame->unknown001(dataGame, 1, 0xbdcd);
  currentGame->unknown003(dataGame, 1, 0xd651, 300);
  currentGame->unknown003(dataGame, 1, 0xd588, 200);
  currentGame->unknown003(dataGame, 1, 0xc775, 100);
  currentGame->unknown003(dataGame, 1, 0xc710, 100);
  currentGame->unknown003(dataGame, 1, 0xc25e, 200);
  currentGame->unknown003(dataGame, 1, 0xc1b8, 64);
  currentGame->unknown003(dataGame, 1, 0xbdcf, 1000);
  currentGame->unknown003(dataGame, 1, 0xb78b, 100);
  currentGame->unknown003(dataGame, 1, 0x9fad, 1000);
  currentGame->unknown003(dataGame, 1, 0x9bc4, 1000);
  currentGame->unknown003(dataGame, 1, 0x9a97, 300);
  currentGame->unknown003(dataGame, 1, 0x8a5f, 2000);
  currentGame->unknown003(dataGame, 1, 0x88cd, 300);
  currentGame->unknown003(dataGame, 1, 0x7129, 50);
  currentGame->unknown003(dataGame, 1, 0x33d2, 100);
  currentGame->unknown003(dataGame, 1, 0x32d1, 256);
  currentGame->unknown003(dataGame, 1, 0x2f4a, 200);
  currentGame->unknown003(dataGame, 1, 0x16ac, 6000);
  currentGame->unknown003(dataGame, 1, 0x11fb, 1200);
  currentGame->unknown002(dataGame, 1, 0xfa2, 0x11fa);
  currentGame->unknown002(dataGame, 1, 0x1, 0xfa1);
  currentGame->unknown003(dataGame, 2, 0xe91a, 1000);
  currentGame->unknown002(dataGame, 2, 0xc209, 0xe919);
  currentGame->unknown002(dataGame, 2, 0x9af8, 0xc208);
  currentGame->unknown003(dataGame, 2, 0x8ce6, 2000);
  currentGame->unknown003(dataGame, 2, 0x8bb9, 300);
  currentGame->unknown003(dataGame, 2, 0x89c4, 500);
  currentGame->unknown003(dataGame, 2, 0x87cf, 500);
  currentGame->unknown003(dataGame, 2, 0x40fc, 15000);
  currentGame->unknown003(dataGame, 2, 0x663, 15000);
  currentGame->unknown002(dataGame, 2, 0x27a, 0x662);
  currentGame->unknown002(dataGame, 2, 0x25b, 0x279);
  currentGame->unknown002(dataGame, 4, 0x27b, 0x28b);
  currentGame->unknown002(dataGame, 4, 0x205, 0x20a);
  currentGame->unknown001(dataGame, 4, 0x1);
  currentGame->unknown002(dataGame, 4, 0x5, 0x1f9);
  currentGame->unknown002(dataGame, 8, 0xf8d, 0xf9d);
  currentGame->unknown002(dataGame, 8, 0x12, 0x5ee);
  currentGame->unknown002(dataGame, 8, 0x5ef, 0x847);
  currentGame->unknown002(dataGame, 16, 0x763, 0xb4b);
  currentGame->unknown001(dataGame, 16, 0x60b);
  currentGame->unknown002(dataGame, 16, 0x2e, 0x60a);
  currentGame->unknown002(dataGame, 16, 0x28, 0x2d);
  currentGame->unknown002(dataGame, 16, 0x22, 0x27);
  currentGame->unknown002(dataGame, 16, 0x1c, 0x21);
  currentGame->unknown002(dataGame, 16, 0x16, 0x1b);
  currentGame->unknown002(dataGame, 16, 0x5, 0x15);
  currentGame->unknown001(dataGame, 16, 0x3);
  currentGame->unknown002(dataGame, 32, 0x915, 0xcfd);
  currentGame->unknown002(dataGame, 32, 0x52c, 0x914);
  currentGame->unknown002(dataGame, 32, 0x143, 0x52b);
  currentGame->unknown002(dataGame, 32, 0x102, 0x142);
  currentGame->unknown002(dataGame, 32, 0x1, 0x101);
  currentGame->unknown001(dataGame, 1, 0x89fc);
  currentGame->unknown002(dataGame, 1, 0x89ff, 0x8a04);
  currentGame->unknown001(dataGame, 1, 0xc3de);
  currentGame->unknown001(dataGame, 1, 0xc3e9);
  currentGame->unknown001(dataGame, 1, 0xc400);
  currentGame->unknown001(dataGame, 1, 0xc40b);
  currentGame->unknown001(dataGame, 1, 0xc410);
  currentGame->unknown003(dataGame, 1, 0xc430, 29);
  currentGame->unknown002(dataGame, 1, 0xc44e, 0xc451);
  currentGame->unknown001(dataGame, 1, 0xc4a2);
  currentGame->unknown002(dataGame, 1, 0xc4d6, 0xc4d8);
  currentGame->unknown001(dataGame, 1, 0xc51c);
  currentGame->unknown002(dataGame, 1, 0xc559, 0xc55d);
  currentGame->unknown001(dataGame, 8, 0x84e);
  currentGame->unknown002(dataGame, 8, 0x854, 0x859);
  currentGame->unknown002(dataGame, 8, 0x85d, 0x862);

  // The blade list of the first driver is scoped: the game gives it and the list below one stack slot (0x7100352728, 0x71003527c4).
  {
    mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> blades;
    for (int slot = 0; slot < 3; slot++) {
      u32 blade = GfDataDriver::getSDataDriver(1).unknown26[slot];
      if (blade != 0 && !unknown042(blade) && !GfDataBlade::isDummyBlade(blade)) {
        blades.push_back(blade);
      }
    }
    if (blades.size() != 0) {
      GfDataParty::getSDataParty()->unknown4e[0] = blades[0];
      if (blades.size() != 1) {
        GfDataParty::getSDataParty()->unknown4e[1] = blades[1];
      }
    }
  }
  GfDataDriver::getSDataDriver(2).m_dataType = 0;
  GfDataDriver::getSDataDriver(4).m_dataType = 0;
  GfDataDriver::getSDataDriver(5).m_dataType = 0;
  GfDataDriver::getSDataDriver(6).m_dataType = 0;
  GfDataDriver::getSDataDriver(3).m_dataType = 0;
  for (int slot = 0; slot < GfDataDriver::getMaxSetBladeNum(1); slot++) {
    u32 setBlade = GfDataDriver::getBlade(1, slot);
    if (setBlade != 0 && setBlade != BLADE_UNKNOWN_1012) {
      GfDataDriver::unsetBlade(setBlade);
    }
  }
  GfDataBlade::setCreator(BLADE_SUZAKU, 5);
  {
    mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> blades;
    for (u32 i = 0; i < 12; i++) {
      blades.push_back(unknown044[i]);
    }
    // 0x412 is the blade id the game tests (BLADE_UNKNOWN_1042 has the same value but another role).
    for (u32 blade = BLADE_WADATSUMI; blade < 0x412; blade++) {
      blades.push_back(blade);
    }
    for (u32 blade = GfDataBlade::getStartCommonBlade(); blade < GfDataBlade::getEndCommonBlade(); blade++) {
      blades.push_back(blade);
    }
    for (u16 blade : blades) {
      SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
      if (unknown042(blade)) {
        removeFromDriverSet(dataBlade, blade);
        dataBlade.m_driverBySetBlade = 0;
        dataBlade.m_dataType = 0;
      } else if (dataBlade.m_dataType != 0) {
        GfDataBlade::setUnselect(blade, true);
      }
    }
  }
  GfQuestUtil::setupNewGameParam();
  GfGameMercenaries::setupNewGameParam();
  GfItemUtil::setupNewGameParam();
}

bool GfGameUtil::getDriverAcceList(mm::mtl::FixedVector<u16, 16> &drivers) {
  for (u32 driver = DRIVER_UNKNOWN_1; driver <= DRIVER_UNKNOWN_8; driver++) {
    if (driver == DRIVER_UNKNOWN_5 && GfDataUtil::isVandammeDead()) {
      continue;
    }

    drivers.push_back(driver);
  }

  return !drivers.empty();
}

bool GfGameUtil::isDispRexCrystal() {
  u16 scenarioFlag = GfDataUtil::getScenarioFlag();
  if (scenarioFlag == 0) {
    return false;
  }

  return scenarioFlag < SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1001 || scenarioFlag > SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1030;
}

bool GfGameUtil::isDispHomuraCrystal() {
  u16 scenarioFlag = GfDataUtil::getScenarioFlag();
  return scenarioFlag < SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1001 || scenarioFlag > SCENARIO_FLAG_WITHOUT_CRYSTAL_UNKNOWN_1030;
}

bool GfGameUtil::isDispMetsuCrystal() { return !GfGameCond::isGameCond(GAME_UNKNOWN_2695); }

void GfGameUtil::execEquipDriverDefaultAcce(u32 driver) {
  if (driver == 0 || GfDataDriver::isEquipDefaultAcce(driver)) {
    return;
  }

  GfDataDriver::getSDataDriver(driver).unknown572 = true;
  u32 accessory = GfBdatChrDr::get()->getChrDrDefAcce(driver);
  if (accessory == 0) {
    return;
  }

  if (GfItemUtil::isEnableAddItemBox(accessory, 1)) {
    GfItemUtil::addItemBoxWithSilent(accessory, 1);
  }

  GfEquipUtil::equipDriverAcce(driver, 0, accessory, GfItemHandle(0));
}

void GfGameUtil::execDriverDead(u32 driver) {
  for (u32 slot = 0; slot < DRIVER_UNKNOWN_2_2; slot++) {
    GfEquipUtil::equipDriverAcce(driver, slot, 0, GfItemHandle(0));
  }

  for (int slot = GfDataDriver::getMaxSetBladeNum(driver) - 1; slot >= 0; slot--) {
    u32 blade = GfDataDriver::getBlade(driver, slot);
    if (blade != 0) {
      GfDataDriver::unsetBlade(blade);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The game holds this loop twice in its only user, GfGameUtil::execBoosterAddForReleaseBlade (0x710034f660).
static u32 findBoosterByCategory(u32 category) {
  const GfBdatItem *bdatItem = GfBdatItem::get();
  for (u32 booster = bdatItem->getBoosterStart(), end = bdatItem->getBoosterEnd(); booster < end; booster++) {
    if (bdatItem->getBoosterCategory(booster) == category) {
      return booster;
    }
  }
  return bdatItem->getBoosterStart();
}

bool GfGameUtil::execBoosterAddForReleaseBlade(mm::mtl::FixedVector<GfItem, 1024> &items, u32 blade) {
  const GfBdatBlade *bdatBlade = GfBdatBlade::get();
  u32 crownPoint = GfDataBlade::getCrownPoint(blade);
  u32 releaseLevel = GfDataBlade::getKeyReleaseLevel(blade);
  if (GfDataBlade::getKizunaringCompleteNum(blade) == 0) {
    releaseLevel = 0;
  }
  u32 reward = bdatBlade->getBLD_ReleaceRewardReleace(crownPoint, releaseLevel);
  if (GfDataBlade::isCompleteAchievement(blade)) {
    reward = bdatBlade->getBLD_ReleaceRewardReleace007(crownPoint);
  }

  if (GfItemUtil::getType(reward) == ItemType::ITEM_TYPE_UNKNOWN_2) {
    u32 count = reward / 2 + reward % 2;
    u32 randomCount = reward - count;
    mm::mtl::FixedVector<u16, 64> boosters;
    u32 booster = findBoosterByCategory(GfDataBlade::getIdeaTypeByAttribute(blade));
    for (u32 i = 0; i < count; i++) {
      boosters.push_back(booster);
    }
    for (u32 i = 0; i < randomCount; i++) {
      boosters.push_back(findBoosterByCategory(ml::mtRand(4)));
    }

    u32 money = 0;
    for (u16 &item : boosters) {
      if (GfItemUtil::isEnableAddItemBox(item, 1)) {
        GfItemUtil::addItemBox(item, 1);
        items.push_back(GfItemUtil::getInfo(item));
      } else {
        ItemProperty property;
        GfItemUtil::getProperty(property, item, 0);
        money += property.m_itemPrice.unknown08;
      }
    }
    SCOM_ADD_MONEY::create(money);
  } else if (GfItemUtil::isEnableAddItemBox(reward, 1)) {
    GfItemUtil::addItemBox(reward, 1);
    items.push_back(GfItemUtil::getInfo(reward));
  }

  return !items.empty();
}

// Inferred role: takes a blade out of the party and marks it unselected; original name unknown.
static void unknown070(u32 blade) {
  if (!GfDataBlade::isActivateUnuse(blade)) {
    GfDataBlade::setUnselect(blade, true);
  }
  u16 driver = GfDataBlade::getSetDriver(blade);
  if (driver == DRIVER_UNKNOWN_1) {
    SCOM_PARTY_ADD::removeBlade(blade, false);
  }
}

void GfGameUtil::setPartyChange10010() {
  u32 count = 0;
  int slot = 0;
  while (slot < 3) {
    u16 blade = GfDataDriver::getBlade(DRIVER_UNKNOWN_1, slot++);
    switch (blade) {
    case BLADE_HOMURA:
    case BLADE_HIKARI:
    case BLADE_BYAKKO:
    case BLADE_SUZAKU:
    case BLADE_KAGUTSUCHI:
    case BLADE_SAIKA:
    case BLADE_UNKNOWN_1011:
      break;
    default:
      if (blade != 0) {
        count++;
      }
    }
  }

  unknown070(BLADE_UNKNOWN_1011);
  unknown070(BLADE_KAGUTSUCHI);
  unknown070(BLADE_BYAKKO);
  unknown070(BLADE_SAIKA);
  unknown070(BLADE_UNKNOWN_1005);
  unknown070(BLADE_UNKNOWN_1006);
  unknown070(BLADE_UNKNOWN_1007);

  SCOM_PARTY_ADD::removeBlade(BLADE_HOMURA, false);
  GfDataBlade::setUnselect(BLADE_HOMURA, true);
  SCOM_PARTY_ADD::removeBlade(BLADE_HIKARI, false);
  GfDataBlade::setUnselect(BLADE_HIKARI, true);
  SCOM_PARTY_ADD::removeBlade(BLADE_HOMURI, false);
  GfDataBlade::setUnselect(BLADE_HOMURI, true);

  if (count < 3) {
    for (u32 blade = BLADE_WADATSUMI; blade < BLADE_UNKNOWN_1042; blade++) {
      if (!GfDataBlade::isActivateUnuse(blade) && !GfDataBlade::isUnselect(blade) && !GfDataBlade::isActivateMercenaryTeam(blade) && GfDataBlade::getSetDriver(blade) == 0) {
        SCOM_PARTY_ADD::addBlade(blade, DRIVER_UNKNOWN_1, -1);
        if (++count >= 3) {
          break;
        }
      }
    }
  }
  if (count < 3) {
    for (u16 blade = GfDataBlade::getStartCommonBlade(); blade < GfDataBlade::getEndCommonBlade(); blade++) {
      if (!GfDataBlade::isActivateUnuse(blade) && !GfDataBlade::isUnselect(blade) && !GfDataBlade::isActivateMercenaryTeam(blade) && GfDataBlade::getSetDriver(blade) == 0) {
        SCOM_PARTY_ADD::addBlade(blade, DRIVER_UNKNOWN_1, -1);
        if (++count >= 3) {
          break;
        }
      }
    }
  }

  SCOM_PARTY_ADD::removeDriver(DRIVER_UNKNOWN_2, false);
  SCOM_PARTY_ADD::removeDriver(DRIVER_UNKNOWN_4, false);
  SCOM_PARTY_ADD::removeDriver(DRIVER_UNKNOWN_6, false);
  SCOM_PARTY_ADD::removeDriver(DRIVER_UNKNOWN_3, false);
  SCOM_PARTY_ADD::addDriver(DRIVER_UNKNOWN_1, -1);
}

void GfGameUtil::setPartyChange10020() {
  for (u32 index = 0; index < BLADE_UNKNOWN_422; index++) {
    u32 blade = GfDataBlade::getBladeID(index);
    if (blade == 0 || !GfDataBlade::isUnselect(blade)) {
      continue;
    }

    if (GfDataBlade::isRegularBlade(blade) && GfDataBlade::isUnselect(blade) && GfDataBlade::isActivateUnuse(blade)) {
      GfDataBlade::setActivateReserver(blade);
    }

    GfDataBlade::setUnselect(blade, false);
  }

  SCOM_PARTY_ADD::addBlade(BLADE_HIKARI, DRIVER_UNKNOWN_1, -1);
  SCOM_PARTY_ADD::addBlade(BLADE_HOMURA, DRIVER_UNKNOWN_1, -1);
  SCOM_PARTY_ADD::addBlade(BLADE_HOMURI, DRIVER_UNKNOWN_1, -1);
  SCOM_PARTY_ADD::addDriver(DRIVER_UNKNOWN_2, -1);
  SCOM_PARTY_ADD::addDriver(DRIVER_UNKNOWN_4, -1);
  SCOM_PARTY_ADD::addDriver(DRIVER_UNKNOWN_6, -1);
  SCOM_PARTY_ADD::addDriver(DRIVER_UNKNOWN_3, -1);
}

bool GfGameUtil::isBladeInVillage(u32 blade) {
  if (GfDataBlade::isActivateUnuse(blade) || GfDataBlade::isUnselect(blade)) {
    return false;
  }

  u32 driver = GfDataBlade::getSetDriver(blade);
  if (driver != 0 && (GfDataDriver::isActivateReserver(driver) || GfDataDriver::isActivateParty(driver))) {
    return false;
  }

  return true;
}

bool GfGameUtil::setupSaveAchievementPopup(u32 blade, u32 achievement, u32 level) {
  if (!GfDataBlade::isActivateUnuse(blade) && !GfDataBlade::isUnselect(blade)) {
    u32 driver = GfDataBlade::getSetDriver(blade);
    if (driver == 0 || !GfDataDriver::isActivateUnuse(driver)) {
      return false;
    }
  }

  SDataGame *dataGame = GfDataManager::getDataGame();
  if (dataGame->unknown1171d8.unknown4b0 < ACHIEVEMENT_UNKNOWN_300) {
    unknown107 &popup = dataGame->unknown1171d8.unknown00[dataGame->unknown1171d8.unknown4b0++];
    popup.unknown00 = blade;
    popup.unknown02 = achievement;
    popup.unknown03 = level;
  }

  return true;
}

void GfGameUtil::execSaveAchievementPopup(u32 blade) {
  SDataGame *dataGame = GfDataManager::getDataGame();
  u32 &popupNum = dataGame->unknown1171d8.unknown4b0;
  for (u32 index = 0; index < popupNum;) {
    unknown107 &popup = dataGame->unknown1171d8.unknown00[index];
    if (popup.unknown00 != blade) {
      index++;
      continue;
    }

    SCOM_POPUP::createAchievement(blade, popup.unknown02, popup.unknown03);
    if (index >= popupNum) {
      popupNum--;
      break;
    }

    popup = dataGame->unknown1171d8.unknown00[popupNum - 1];
    popupNum--;
  }
}

bool GfGameUtilNanakoori::checkCompleteMission(u32 mission, u32 flag) {
  if (flag == 4 && !GfDataNanakoori::isMissionComplete(mission)) {
    GfDataNanakoori::setMissionComplete(mission);
    return true;
  }
  return false;
}

bool GfGameUtilNanakoori::calcLevelAndFan() {
  GfDataNanakoori::setVocalLevel(GfDataNanakoori::getLevelForNanakoori(GfItemUtil::getItemBoxCount(GfDataNanakoori::getItemForVocalLevelUp())));
  GfDataNanakoori::setVisualLevel(GfDataNanakoori::getLevelForNanakoori(GfItemUtil::getItemBoxCount(GfDataNanakoori::getItemForVisualLevelUp())));
  GfDataNanakoori::setSoulLevel(GfDataNanakoori::getLevelForNanakoori(GfItemUtil::getItemBoxCount(GfDataNanakoori::getItemForSoulLevelUp())));
  u32 level = GfDataNanakoori::getSoulLevel() + GfDataNanakoori::getVisualLevel() + GfDataNanakoori::getVocalLevel();
  u32 special = GfDataNanakoori::getClearMissionForSpecial();
  u32 live = GfDataNanakoori::getClearMissionForLive();
  return GfDataNanakoori::setFan((live * 12 + special * 16 + GfDataNanakoori::getClearMissionForLesson() * 3) * level);
}

u32 GfWeapon::getRscRight() const {
  u32 rsc = 0;
  GfAppendInfo *info = GfObjUtil::getAppendInfo(getCurrentHandles()[0], GFATTACH_UNKNOWN_0);
  if (info != nullptr) {
    const mm::mtl::FixedVector<GfAppend *, 10> &appends = info->unknown00[info->unknownb0];
    u32 count = appends.size();
    if (count != 0) {
      rsc = appends[0]->getRscID();
    }
  }

  return rsc;
}

u32 GfWeapon::getRscLeft() const {
  u32 rsc = 0;
  GfAppendInfo *info = GfObjUtil::getAppendInfo(getCurrentHandles()[1], GFATTACH_UNKNOWN_0);
  if (info != nullptr) {
    const mm::mtl::FixedVector<GfAppend *, 10> &appends = info->unknown00[info->unknownb0];
    u32 count = appends.size();
    if (count != 0) {
      rsc = appends[0]->getRscID();
    }
  }

  return rsc;
}

} // namespace gf

// The game builds the shop, hana, skip travel and save data utilities in this unit: their functions alternate with the functions of GfGameUtil in one
// contiguous range with no other unit between (GfGameUtil to 0x7100352b34, GfGameUtilShop 0x7100352bd8 to 0x7100353240, GfGameUtilHana 0x71003532f8 to
// 0x7100354cc4, GfGameUtilCloudSea 0x7100354d48 to 0x7100354db8, GfGameUtilSkipTravel 0x7100354dbc to 0x7100354ec4, GfGameUtilNanakoori and GfWeapon
// 0x7100354f8c to 0x71003550e8, GfGameUtilSaveData 0x7100355178 to 0x7100355d90, GfGameUtil again 0x71003560ec to 0x7100356a28).
// clang-format off
#include "gf_game_util_shop.cpp"
#include "gf_game_util_hana.cpp"
#include "gf_game_util_skip_travel.cpp"
#include "gf_game_util_save_data.cpp"
// clang-format on
