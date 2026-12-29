#include "gf/game/gf_game_scene.h"

#include <math.h>
#include <string.h>

#include "battle/utility_battle.h"
#include "eflib/effect_send_param.h"
#include "framework/coli/coli_object.h"
#include "framework/effect/effect_manager.h"
#include "framework/sound/sound_manager.h"
#include "fw/fw_camera.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_chrbl.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_achievement.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_develop.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_shop.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_item_handle.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_bgm.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_field_sound.h"
#include "gf/field/gf_field_time.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_arts_movie.h"
#include "gf/game/gf_game_chain_attack.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_inside_battle_lock.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_ride.h"
#include "gf/game/gf_game_save.h"
#include "gf/game/gf_game_slow_attack.h"
#include "gf/game/gf_game_state.h"
#include "gf/game/gf_game_target.h"
#include "gf/game/gf_game_trinity_attack.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/gf_game_voice.h"
#include "gf/game/gf_layer_pause.h"
#include "gf/game/item/gf_pouch_util.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_target.h"
#include "gf/game/sequential_play/gf_play_command.h"
#include "gf/game/sequential_play/gf_sequential_play.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/gf_pause.h"
#include "gf/menu/object/gf_menu_obj_exp_get.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_manager.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gf/sound/gf_sound.h"
#include "gf/util/gf_equip_util.h"
#include "gf/util/gf_item_util.h"
#include "gf/util/gf_util.h"
#include "gmk/gmk_dmg_gimmick.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/unique_ptr.h"
#include "mm_mtl/vector.h"

namespace gf {

namespace {

constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_60 = 60;   // Inferred role: achievement stats walk; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_62 = 62;   // Inferred role: achievement stats swim; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_146 = 146; // Inferred role: achievement stats battle damage; original name unknown.
constexpr f32 unknown018 = 0.5f;                   // Inferred role: field blade change wait time; original name unknown.
constexpr f32 unknown024 = 0.5f;                   // Inferred role: money log time; original name unknown.
constexpr int FRAME_UNKNOWN_30 = 30;               // Inferred role: stop enemy attack frame; original name unknown.
constexpr int AFTER_EVENT_UNKNOWN_1000 = 1000;     // Inferred role: after event count max; original name unknown.
constexpr f32 unknown025 = -999999.0f;             // Inferred role: invalid save pos; original name unknown.
constexpr f32 unknown026 = -999998.0f;             // Inferred role: invalid save pos limit; original name unknown.
constexpr u32 OBJ_LAYER_UNKNOWN_4 = 4;             // Inferred role: obj layer player; original name unknown.
constexpr int HOMURI_UNKNOWN_4 = 4;                // Inferred role: homuri blade set; original name unknown.
constexpr int PRIORITY_UNKNOWN_900 = 900;          // Inferred role: dead coli priority; original name unknown.
constexpr f32 unknown028 = 100.0f;                 // Inferred role: hikari room height; original name unknown.
constexpr u32 SAVED_HP_TYPE_UNKNOWN_1 = 1;         // Inferred role: saved hp type first; original name unknown.
constexpr u32 SAVED_HP_TYPE_UNKNOWN_3 = 3;         // Inferred role: saved hp type last; original name unknown.
constexpr u32 SHOP_UNKNOWN_39 = 39;                // Inferred role: shop privilege; original name unknown.
constexpr int FLAG_UNKNOWN_50547 = 50547;          // Inferred role: flag privilege item; original name unknown.
constexpr int FLAG_UNKNOWN_2133 = 2133;            // Inferred role: flag crystal count; original name unknown.
constexpr int FLAG_UNKNOWN_1551 = 1551;            // Inferred role: flag event money; original name unknown.
constexpr int FLAG_UNKNOWN_54665 = 54665;          // Inferred role: flag crystal popup; original name unknown.
constexpr u16 SCENARIO_FLAG_UNKNOWN_3048 = 3048;   // Inferred role: scenario flag suzaku activate; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_1001 = 1001;   // Inferred role: scenario flag new game save; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_1031 = 1031;   // Inferred role: scenario flag clear game blades; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_2005 = 2005;   // Inferred role: scenario flag byakko activate; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_2042 = 2042;   // Inferred role: scenario flag byakko set; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_4009 = 4009;   // Inferred role: scenario flag mercenaries level; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_7024 = 7024;   // Inferred role: scenario flag saika lens; original name unknown.
constexpr u32 SCENARIO_FLAG_UNKNOWN_8037 = 8037;   // Inferred role: scenario flag develop point move; original name unknown.
constexpr u16 SCENARIO_FLAG_UNKNOWN_10012 = 10012; // Inferred role: first scenario flag shown with the sepia filter; original name unknown.
constexpr u16 SCENARIO_FLAG_UNKNOWN_10014 = 10014; // Inferred role: second scenario flag shown with the sepia filter; original name unknown.
constexpr u16 SCENARIO_FLAG_UNKNOWN_10017 = 10017; // Inferred role: third scenario flag shown with the sepia filter; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_70 = 70;   // Inferred role: achievement stats homura cook item; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_71 = 71;   // Inferred role: achievement stats yuoh cook item; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_72 = 72;   // Inferred role: achievement stats musubi cook item; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_73 = 73;   // Inferred role: achievement stats may item; original name unknown.
constexpr u32 ACHIEVEMENT_STATS_UNKNOWN_74 = 74;   // Inferred role: achievement stats tuki item; original name unknown.
constexpr u32 EVENT_UNKNOWN_10037 = 10037;         // Inferred role: event nia set byakko; original name unknown.
constexpr u32 EVENT_UNKNOWN_10090 = 10090;         // Inferred role: event suzaku activate; original name unknown.
constexpr u32 EVENT_UNKNOWN_10091 = 10091;         // Inferred role: event suzaku release; original name unknown.
constexpr u32 EVENT_UNKNOWN_10150 = 10150;         // Inferred role: event env silent; original name unknown.
constexpr u32 EVENT_UNKNOWN_10439 = 10439;         // Inferred role: event shin set dummy; original name unknown.
constexpr u32 EVENT_UNKNOWN_30053 = 30053;         // Inferred role: event last kizuna talk; original name unknown.
constexpr u32 EVENT_UNKNOWN_30173 = 30173;         // Inferred role: event keep volume; original name unknown.
constexpr u32 EVENT_UNKNOWN_41007 = 41007;         // Inferred role: event save money; original name unknown.
constexpr int FRAME_UNKNOWN_10 = 10;               // Inferred role: control free frame; original name unknown.
constexpr f32 unknown029 = 1.0f;                   // Inferred role: auto heal interval; original name unknown.
constexpr f32 unknown032 = 10.0f;                  // Inferred role: auto heal rate; original name unknown.
constexpr f32 unknown033 = 0.01f;                  // Inferred role: move distance min; original name unknown.
constexpr f32 unknown034 = 5.0f;                   // Inferred role: move distance max; original name unknown.
constexpr u32 CRYSTAL_UNKNOWN_45005 = 45005;       // Inferred role: crystal list first; original name unknown.
constexpr u32 CRYSTAL_UNKNOWN_38 = 38;             // Inferred role: crystal item first; original name unknown.

bool isEnableBattleMomuri(u32 partyId) {
  DataParamAcc paramAcc(GfGameParty::getHandleBlade(partyId, -1));
  if (paramAcc.isValid() && paramAcc.getBdatId() == BLADE_HOMURI) {
    return false;
  }
  return GfDataBlade::getSetDriver(BLADE_HOMURI) == DRIVER_UNKNOWN_1;
}

void unknown001(const DataParamAcc &paramAcc, bool isDead, bool isSwim) { // Inferred role: updateColiPriority; original function name unknown.
  if (!paramAcc.isValid()) {
    return;
  }
  GfObj *obj = GfObjUtil::getObj(paramAcc.m_GF_OBJ_HANDLE);
  if (obj == nullptr) {
    return;
  }
  int priority = obj->unknown100->unknownb0;
  if (priority < 0) {
    return;
  }
  GfComAsm *comAsm = obj->getComponent<GfComAsm>();
  if (comAsm == nullptr) {
    return;
  }
  GfComCollider *collider = obj->getComponent<GfComCollider>();
  if (collider == nullptr) {
    return;
  }
  fw::ColiObject *coli = collider->unknown18[0];
  if (coli == nullptr) {
    return;
  }
  int currentPriority = coli->getPriority();
  if (priority == currentPriority && isDead) {
    bool isDeadState = isSwim;
    if (!isDeadState) {
      const char *state = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
      isDeadState = state != nullptr && (strcmp(state, "S_waterdead_00") == 0 || strcmp(state, "S_waterdead_01") == 0);
    }
    if (!isDeadState && comAsm->isEnd(ANIM_LAYER_UNKNOWN_0)) {
      const char *state = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
      isDeadState = state != nullptr && strcmp(state, "S_dead") == 0;
    }
    if (!isDeadState) {
      return;
    }
    coli->setPriority(PRIORITY_UNKNOWN_900);
    coli->clearState(fw::COLI_STATE_UNKNOWN_1);
  }
  if (priority != currentPriority && !isDead) {
    coli->setPriority(priority);
    coli->setState(fw::COLI_STATE_UNKNOWN_1);
  }
}

void addAchievementCount(u32 stats, int count) {
  for (int i = 0; i < count; i++) {
    SCOM_ACHIEV_INC::addTotalCount(stats, 1);
    SCOM_ACHIEV_INC::create(stats, 1, 0);
  }
}

const u16 unknown035[] = {10032, 10081, 10130, 10190, 10241, 10305, 10366, 10417, 10455, 10503}; // Inferred role: mapjump events; original name unknown.

} // namespace

namespace _gfgsc {

void setInvalidSavePos(mm::Vec3 &position) { position = mm::Vec3(unknown025, unknown025, unknown025); }

bool isInvalidSavePos(const mm::Vec3 &position) { return position.x < unknown026; }

// 0x7100334878. The `getComponent` and null test is written as in the other functions that read a component (there is no helper for it to call).
bool isPartyMemberGetFieldDamage(u32 partyId) {
  GfObj *obj = GfObjUtil::getObj(GfGameParty::getHandleMover(partyId));
  if (obj == nullptr) {
    return false;
  }
  GfComPropertyPc *property = obj->getComponent<GfComPropertyPc>();
  if (property != nullptr) {
    GfEnvProperty *env = property->unknown28.get();
    if (env != nullptr && (env->unknown2d0 & 1) && env->unknown280.unknown40 != fw::COLI_INVALID_DAMAGE_ID) {
      return true;
    }
  }
  GfFieldGimmick *gimmick = GfFieldGimmick::get();
  if (gimmick != nullptr && gimmick->m_gmkDmgPhantomManager.isGobInstInsideDmgPhantom(obj->unknownf8)) {
    return true;
  }
  return false;
}

} // namespace _gfgsc

void GfGameScene::EvtPlayerStop::startPlayerStop() {
  if (unknown08 != STATE_UNKNOWN_1) {
    m_gameScene->setPlayerStopFlag(unknown0c, true);
    unknown08 = STATE_UNKNOWN_1;
  }
}

void GfGameScene::setPlayerStopFlag(PLSTOP flag, bool isStop) { unknown1d8.push((isStop ? 0x80 : 0) | flag); }

void GfGameScene::EvtPlayerStop::endPlayerStop() {
  if (m_gameScene->isPlayerStopFlag(unknown0c)) {
    m_gameScene->setPlayerStopFlag(unknown0c, false);
    GfGameManager::setGmkTutorialMoverOK(false);
  }
  unknown08 = STATE_UNKNOWN_0;
}

void GfGameScene::EvtPlayerStop::resetState() {
  if (m_gameScene->isPlayerStopFlag(unknown0c)) {
    m_gameScene->setPlayerStopFlag(unknown0c, false);
    GfGameManager::setGmkTutorialMoverOK(false);
  }
  unknown08 = STATE_UNKNOWN_0;
}

bool GfGameScene::isPlayerStopFlag(PLSTOP flag) { return unknown1b8.test(flag); }

void GfGameScene::EvtPlayerStop::setPlayerStop(bool isStop) {
  if (GfManager::isExecModeThater()) {
    return;
  }
  if (isStop) {
    startPlayerStop();
  } else {
    endPlayerStop();
  }
}

void GfGameScene::EvtPlayerStop::update(const fw::UpdateInfo &) {
  if (unknown08 == STATE_UNKNOWN_1 && GfGameManager::isGmkTutorialMoverOK()) {
    unknown08 = STATE_UNKNOWN_2;
  }
}

void GfGameScene::BattleAchievement::battleStart() {
  unknown00 = true;
  unknown08 = 0;
  GfDataAchievement::clearTotalCount(ACHIEVEMENT_STATS_UNKNOWN_146);
}

void GfGameScene::BattleAchievement::battleEnd() {
  if (unknown04 != 0) {
    SCOM_ACHIEV_INC::createBattle();
  }
  GfDataAchievement::clearTotalCount(ACHIEVEMENT_STATS_UNKNOWN_146);
  unknown00 = false;
  unknown08 = 0;
  unknown04 = 0;
}

void GfGameScene::BattleAchievement::enemyDamage(GF_OBJ_HANDLE *, const MsgObjectNotifyDamage &damage) {
  if (unknown08 < damage.m_msgObjectDamage->unknown08) {
    unknown08 = damage.m_msgObjectDamage->unknown08;
    SCOM_ACHIEV_INC::createDamageMax(damage.m_GF_OBJ_HANDLE, damage.m_msgObjectDamage->unknown08);
  }
  SCOM_ACHIEV_INC::createDamageAdd(damage.m_GF_OBJ_HANDLE, damage.m_msgObjectDamage->unknown08);
  if (damage.m_msgObjectDamage->unknown28 & MsgObjectDamage::FLAG_UNKNOWN_1) {
    SCOM_ACHIEV_INC::createCriticalHit(damage.m_GF_OBJ_HANDLE);
  }
  unknown04++;
}

void GfGameScene::BattleAchievement::driverDamage(GF_OBJ_HANDLE *handle, const MsgObjectNotifyDamage &damage) {
  SCOM_ACHIEV_INC::createDamageGet(handle, damage.m_msgObjectDamage->unknown08);
  if (damage.m_msgObjectDamage->unknown28 & MsgObjectDamage::FLAG_UNKNOWN_1) {
    SCOM_ACHIEV_INC::createCriticalGet(handle);
  }
  unknown04++;
}

void GfGameScene::BattleAchievement::bladeDamage(GF_OBJ_HANDLE *, const MsgObjectNotifyDamage &) {}

void GfGameScene::BattleAchievement::addDamage(GF_OBJ_HANDLE *handle, const MsgObjectNotifyDamage &damage) {
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_ENEMY:
    enemyDamage(handle, damage);
    break;
  case OBJECT_TYPE_PC:
    driverDamage(handle, damage);
    break;
  case OBJECT_TYPE_BLADE:
    bladeDamage(handle, damage);
    break;
  }
}

GfGameScene::GfGameScene(const GfSetupParam &param)
    : m_initialized(false), unknown18(0.0f), unknown50(false), m_ownerBonus(), unknown118(0.0f), unknown12c(0.0f), unknown130(false), m_forceBossBattleBgm(false), unknown132(false),
      m_forceEventBgm(0.0f), m_playerTalkForce(false), m_gimmickCameraPause(false), m_deadType(static_cast<GfPlayerDead>(0)), unknown140(0), unknown144(0), unknown148(0), unknown14c(0),
      m_autoBattle(false), unknown1a9(true), unknown1bc(false), unknown1bd(false), unknown1c0(0), unknown1c4(0), unknown1c8(false), unknown1c9(true), unknown1ca(false), unknown1cb(false),
      unknown1cc(-1), unknown1d0(false), unknown270(true), unknown2a0(false), unknown3f8(unknown020), m_maskMainMenu(false), m_playEvent(false), unknown620(0), unknown624(0),
      unknown628(this, static_cast<PLSTOP>(3)), unknown638(this, static_cast<PLSTOP>(4)), unknown648(false), unknown650(reinterpret_cast<GF_SE_CATEGORY_HANDLE *>(-1)),
      unknown658(reinterpret_cast<GF_SE_CATEGORY_HANDLE *>(-1)), unknown660(reinterpret_cast<GF_SE_CATEGORY_HANDLE *>(-1)), unknown668(false), unknown669(false), unknown66c(0) {
  initialize(param);
}

void GfGameScene::initialize(const GfSetupParam &) {
  unknown0c[0] = -1;
  unknown0c[1] = -1;
  unknown0c[2] = -1;
  unknown18 = 0.0f;
  unknown50 = true;
  unknown150 = mm::Vec3::zero;
  unknown228[2] = 0;
  unknown228[1] = 0;
  unknown228[0] = 0;
  unknown280 = mm::Vec3::zero;
  unknown290 = mm::Vec3::zero;
  unknown2a0 = false;
  m_playEvent = false;
  unknown648 = false;
  unknown3f8[2] = unknown020;
  unknown3f8[1] = unknown020;
  unknown3f8[0] = unknown020;
  for (unknown007 &savePosition : unknown2b0) {
    savePosition.unknown00 = mm::Vec3::zero;
    savePosition.unknown10 = false;
  }
  clearPartyState();
  unknown160.push_back(unknown005(AMOVE_UNKNOWN_1, ACHIEVEMENT_STATS_UNKNOWN_62, isPlayerSwimOnCloud));
  unknown160.push_back(unknown005(AMOVE_UNKNOWN_0, ACHIEVEMENT_STATS_UNKNOWN_60, isPlayerWalkAndRun));
  unknown1ac[0] = 0;
  unknown1ac[1] = 0;
  unknown1ac[2] = 0;
  GfTrinityAttack::create();
  GfSlowAttack::create();
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    unknown650 = sound->createCategoryHandle();
    unknown658 = sound->createCategoryHandle();
    unknown660 = sound->createCategoryHandle();
  }
  m_initialized = true;
}

GfGameScene::~GfGameScene() {}

void GfGameScene::build(const GfSetupParam &param) {
  // __LINE__ must be 425 as in the original file: it is an argument of the allocation.
#line 425
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameScene(param);
}

void GfGameScene::destroy() {
  GfGameScene *scene = get();
  scene->finalize();
  delete scene;
}

void GfGameScene::finalize() {
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    sound->releaseCategoryHandle(unknown650);
    sound->releaseCategoryHandle(unknown658);
    sound->releaseCategoryHandle(unknown660);
  }
  GfSlowAttack::destroy();
  GfTrinityAttack::destroy();
  m_initialized = false;
}

void GfGameScene::clearPartyState() {
  for (int partyId = 0; partyId < 3; partyId++) {
    unknown240[partyId] = unknown006();
    unknown240[partyId].unknown00 = partyId;
  }
}

bool GfGameScene::isPlayerSwimOnCloud() {
  GfObjProperty *property = GfObjUtil::getProperty(GfGameManager::getControlMover());
  return property != nullptr && property->unknown18->unknown00 == PROPERTY_MOVE_UNKNOWN_2;
}

bool GfGameScene::isPlayerWalkAndRun() {
  GfObjProperty *property = GfObjUtil::getProperty(GfGameManager::getControlMover());
  return property != nullptr && property->unknown18->unknown00 == PROPERTY_MOVE_UNKNOWN_0;
}

bool GfGameScene::isInitialized() const { return m_initialized; }

void GfGameScene::clear() {
  m_ownerBonus = OwnerBonus();
  unknown50 = false;
  m_questIdForTaskLog = QuestID();
  m_deadType = GfPlayerDead();
  m_forceBossBattleBgm = false;
  unknown132 = false;
  m_forceEventBgm = 0.0f;
  m_playerTalkForce = false;
  m_gimmickCameraPause = false;
  m_autoBattle = false;
  unknown1bc = false;
  unknown1bd = false;
  unknown1c0 = 0;
  unknown1c4 = 0;
  unknown624 = 0;
  unknown1c9 = true;
  unknown1ca = false;
  unknown1cb = false;
  unknown1d0 = false;
  m_maskMainMenu = false;
  unknown228[2] = 0;
  unknown228[1] = 0;
  unknown228[0] = 0;
  unknown270 = true;
  unknown280 = mm::Vec3::zero;
  unknown290 = mm::Vec3::zero;
  m_playEvent = false;
  unknown648 = false;
  unknown3f8[2] = unknown020;
  unknown3f8[1] = unknown020;
  unknown3f8[0] = unknown020;
  unknown668 = false;
  unknown669 = false;
  destroySepiaFilter();
  clearPartyState();
  unknown1ac[0] = 0;
  unknown1ac[1] = 0;
  unknown1ac[2] = 0;
  unknown1b8.clear();
}

void GfGameScene::destroySepiaFilter() {
  if (unknown66c != 0) {
    if (fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->kill(unknown66c);
    }
    unknown66c = 0;
    GfGameEvent::setColorFilter(false, -1, -1, 0.0f);
  }
}

void GfGameScene::setupGame() {
  unknown50 = true;
  m_forceBossBattleBgm = false;
  unknown132 = false;
  m_forceEventBgm = 0.0f;
  m_playerTalkForce = false;
  m_gimmickCameraPause = false;
  m_autoBattle = false;
  unknown1a9 = true;
  unknown1d0 = false;
  m_maskMainMenu = false;
  unknown228[2] = 0;
  unknown228[1] = 0;
  unknown228[0] = 0;
  unknown270 = true;
  unknown280 = mm::Vec3::zero;
  unknown290 = mm::Vec3::zero;
  unknown2a0 = false;
  unknown3f8[2] = unknown020;
  unknown3f8[1] = unknown020;
  unknown3f8[0] = unknown020;
  unknown668 = false;
  unknown669 = false;
  destroySepiaFilter();
  m_playEvent = false;
  clearPartyState();
  unknown1ac[0] = 0;
  unknown1ac[1] = 0;
  unknown1ac[2] = 0;
  unknown1b8.clear();
}

bool GfGameScene::isPlayEvent() const { return m_playEvent; }

bool GfGameScene::isMaskMainMenu() const { return m_maskMainMenu; }

bool GfGameScene::isMoverGetFieldDamage() const { return _gfgsc::isPartyMemberGetFieldDamage(0); }

void GfGameScene::setEventPlayerStop(bool isStop) { unknown628.setPlayerStop(isStop); }

void GfGameScene::setResetBladePlayerStop(bool isStop) { unknown638.setPlayerStop(isStop); }

bool GfGameScene::isBattleStop() {
  GfGameScene *scene = get();
  if (scene == nullptr) {
    return false;
  }
  if (!GfGameTarget::testActive()) {
    return true;
  }
  if (GfChainAttack::get() != nullptr || GfArtsMovie::get() != nullptr) {
    return false;
  }
  if (scene->unknown130) {
    return true;
  }

  bool canStop;
  if (GfGameManager::getState() == GF_STATE_UNKNOWN_20) {
    canStop = true;
  } else if (GfGameState::getStateReserve() == GF_STATE_UNKNOWN_20) {
    canStop = true;
  } else if (GfGameManager::isControlFree()) {
    canStop = false;
  } else {
    canStop = !GfGameManager::isOpenPreciousMenu();
  }

  bool isNotChange = !GfGameManager::isBladeChange();
  bool isStop = canStop && isNotChange;
  if (isStop) {
    if (scene->unknown12c > 0.0f) {
      isStop = false;
    }
  }
  return isStop;
}

bool GfGameScene::isControlFree() const {
  if (GfGameState::getState() == GF_STATE_UNKNOWN_3 && GfGameManager::getState() == GF_STATE_UNKNOWN_3 && unknown140 == 0) {
    return GfGameState::getStateReserve() == GF_STATE_UNKNOWN_3;
  }
  return false;
}

bool GfGameScene::isControlFreeState() const {
  if (GfGameState::getState() == GF_STATE_UNKNOWN_3 && GfGameManager::getState() == GF_STATE_UNKNOWN_3 && unknown140 == 0) {
    return GfGameState::getStateReserve() == GF_STATE_UNKNOWN_3;
  }
  return false;
}

void GfGameScene::setEraseQuestEnemyForEventStart(QuestID quest) {
  const mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024> *enemies = GfGameObj::getList(OBJECT_TYPE_ENEMY);
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024>::const_iterator it = enemies->begin(); it != enemies->end(); ++it) {
    DataParamAcc paramAcc(*it);
    if (paramAcc.getHp() == 0) {
      if (unknown418.size() != unknown418.capacity()) {
        unknown418.push_back(*it);
      }
    } else if (!quest.empty() && GfQuestTarget::getIconType(*it, quest) != 0) {
      if (unknown418.size() != unknown418.capacity()) {
        unknown418.push_back(*it);
      }
    }
  }
  m_forceBossBattleBgm = true;
}

void GfGameScene::setEnemyDead(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(GfMountManager::getHandle(handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_3));
  if (obj == nullptr) {
    return;
  }
  GfComCollider *collider = obj->getComponent<GfComCollider>();
  if (collider == nullptr) {
    return;
  }
  fw::ColiObject *coli = collider->unknown18[0];
  if (coli != nullptr) {
    coli->clearState(fw::COLI_STATE_UNKNOWN_1);
  }
}

void GfGameScene::setHomuriWeaponExtraMesh(bool isVisible, f32 time) {
  if (!GfGameManager::isClearGame()) {
    return;
  }
  u32 partyId = GfGameParty::getPartyId(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1);
  if (partyId == -1) {
    return;
  }
  DataParamAcc paramAcc(GfGameParty::getHandleBlade(partyId, -1));
  if (paramAcc.isValid() && paramAcc.getBdatId() == BLADE_HOMURI) {
    SCOM_HOMURI_PARTS::create(partyId, isVisible, time);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Without it (the block written in GfGameScene::isNeedResetBladeForBattleEndForMenuOpen, 0x7100336b98, with early returns or a result flag) the function is 88 instructions against 87.
static inline bool isHomuraResetNeeded() {
  if (GfGameManager::isChangeNormalHomuraForce(BLADE_HOMURA)) {
    return false;
  }
  GfObjAcc obj(GfGameParty::getHandleBladeByBdatID(BLADE_HOMURA));
  if (obj.isRebuild()) {
    return true;
  }
  if (GfGameCond::isGameCond(GfDataBlade::getSDataBlade(BLADE_HOMURA).unknown82a) && !GfGameUtil::isCondBladeModel(BLADE_HOMURA)) {
    return true;
  }
  return false;
}

bool GfGameScene::isNeedResetBladeForBattleEndForMenuOpen() const {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    int bladeSet = GfSelectBlade::getStartBattleSetId(partyId);
    if (bladeSet >= 0) {
      int current;
      {
        DataParamAcc paramAcc(GfGameParty::getHandleDriver(partyId));
        current = paramAcc.getBladeSet(false);
      }
      if (bladeSet != current) {
        return true;
      }
    }
  }

  bool result = false;
  if (isHomuraResetNeeded()) {
    result = true;
  }

  return result;
}

bool GfGameScene::isNeedResetBladeForBattleEndForBattleEnd() const {
  if (isNeedResetBladeForBattleEndForMenuOpen()) {
    return true;
  }

  for (u32 partyId = 0; partyId < 3; partyId++) {
    u32 driver = GfGameParty::getDriverBdatId(partyId);
    if (driver != DRIVER_UNKNOWN_1) {
      continue;
    }

    if (GfDataDriver::getBlade(driver, -1) == BLADE_HOMURI) {
      return true;
    }
  }

  return false;
}

bool GfGameScene::isEnableFieldBladeChange() const {
  if (unknown18 >= unknown018 && GfGameManager::isEnableOpenMainMenu()) {
    return GfGameManager::isControlFree();
  }
  return false;
}

bool GfGameScene::requestFieldBladeChange() {
  if (!isEnableFieldBladeChange()) {
    return false;
  }
  GF_OBJ_HANDLE *leader = GfGameManager::getPartyLeaderDriver();
  u32 partyId = GfGameParty::getPartyId(leader);
  if (partyId >= 3) {
    return false;
  }
  DataParamAcc paramAcc(leader);
  int bladeSet = paramAcc.getBladeSet(false);
  for (int count = GfDataDriver::getMaxSetBladeNum(paramAcc.getValidDriverId()); count > 0; count--) {
    bladeSet = bladeSet < count ? bladeSet + 1 : 0;
    u32 blade = paramAcc.getBlade(bladeSet, false);
    if (blade != 0 && blade != BLADE_HOMURI && !GfDataBlade::isDisableHomuraHikari(blade) && !GfDataBlade::isDummyBlade(blade)) {
      GfPlayFactory::createResetBladeForBladeSwitch(partyId, bladeSet);
      return true;
    }
  }
  return false;
}

bool GfGameScene::isNeedFieldBladeChange(u32 partyId) const {
  if (GfGameInsideBattleLock::get() != nullptr && GfGameInsideBattleLock::get()->unknown20) {
    return false;
  }
  if (GfManager::isDestroyNow()) {
    return false;
  }
  bool needChange = false;
  bool isNotEvent = !GfGameManager::isEvent(false);
  if (GfPlayComWaitBattleEnd::s_activate > 0 || isNotEvent) {
    GfObjAcc obj(GfGameParty::getHandleDriver(partyId));
    if (obj.isBattle()) {
      return false;
    }
    int bladeSet = GfSelectBlade::getStartBattleSetId(partyId);
    if (bladeSet >= 0) {
      DataParamAcc paramAcc(GfGameParty::getHandleDriver(partyId));
      bool same = bladeSet == paramAcc.getBladeSet(false);
      needChange = !same;
      // Ruling 5: the game keeps both cset ne and b.ne past the shared false return (0x7100335fa0 to 0x7100335fa8).
      if (same) {
        return false;
      }
    }
  }
  return needChange;
}

void GfGameScene::checkFieldBladeChange() {
  if (GfManager::isDestroyNow() || GfGameManager::isBattle() || GfGameManager::isGameOver() || GfGameManager::isPlayerDeadSequence()) {
    return;
  }
  for (u32 partyId = 0; partyId < 3; partyId++) {
    GfObjAcc obj(GfGameParty::getHandleDriver(partyId));
    if (obj.isBattle()) {
      continue;
    }
    DataParamAcc driverAcc(obj.getHandle());
    if (driverAcc.getHp() == 0) {
      continue;
    }
    int bladeSet = GfSelectBlade::getStartBattleSetId(partyId);
    if (bladeSet >= 0) {
      DataParamAcc paramAcc(GfGameParty::getHandleDriver(partyId));
      if (bladeSet != paramAcc.getBladeSet(false)) {
        if (isEnableRideCondition(partyId)) {
          GfPlayFactory::createResetBladeForBattleEnd(partyId, bladeSet, false);
        }
        continue;
      }
    }
    unknown228[partyId] = 0;
  }
}

bool GfGameScene::isEnableRideCondition(u32 partyId) const {
  if (partyId != 0) {
    return true;
  }
  if (GfGameRide::testRideOn()) {
    return false;
  }
  if (GfGameManager::isPlayerDeadSequence()) {
    return false;
  }
  GfObjAcc obj(GfGameManager::getPartyLeaderDriver());
  if (obj.isBattle()) {
    return false;
  }
  if (obj.getPartyID() != 0) {
    return true;
  }
  if (!GfDataParty::isRideChar(obj.getDriverId())) {
    return true;
  }
  if (unknown240[0].unknown08 < 3) {
    return false;
  }
  if (GfLayerPause::isLayerPause(OBJ_LAYER_UNKNOWN_4)) {
    return false;
  }
  return unknown240[0].unknown04 != MOVER_STATE_UNKNOWN_2;
}

void GfGameScene::checkFieldBladeChangeForRide() {
  if ((GfGameInsideBattleLock::get() != nullptr && GfGameInsideBattleLock::get()->unknown20) || GfManager::isDestroyNow() || GfGameManager::isGameOver() || GfGameManager::isPlayerDeadSequence() ||
      GfGameRide::testRideOn()) {
    unknown668 = false;
    return;
  }
  bool isRide = false;
  int bladeSet = GfSelectBlade::getStartBattleSetId(0);
  if (bladeSet >= 0) {
    DataParamAcc paramAcc(GfGameParty::getHandleDriver(0));
    isRide = GfDataParty::isRideChar(paramAcc.getValidDriverId()) && GfDataParty::isRideChar(GfDataDriver::getBlade(paramAcc.getValidDriverId(), bladeSet));
  }
  bool isRideBlade = unknown668;
  if (isRide && !isRideBlade) {
    unknown668 = true;
  } else if (isRideBlade && !isRide) {
    unknown668 = false;
  }
}

void GfGameScene::setForceBossBattleBgm(bool isForce) { m_forceBossBattleBgm = isForce; }

bool GfGameScene::isForceBossBattleBgm() const { return m_forceBossBattleBgm; }

void GfGameScene::setForceEventBgm(f32 time) { m_forceEventBgm = time; }

bool GfGameScene::isForceEventBgm() const { return m_forceEventBgm > 0.0f; }

bool GfGameScene::isPlayerTalkForce() { return m_playerTalkForce || m_gimmickCameraPause; }

void GfGameScene::setPlayerTalkForce(bool isForce) { m_playerTalkForce = isForce; }

void GfGameScene::setGimmickCameraPause(bool isPause) { m_gimmickCameraPause = isPause; }

void GfGameScene::refreshGimmickFlag() {}

void GfGameScene::setAutoBattle(bool isAuto) { m_autoBattle = isAuto; }

bool GfGameScene::isAutoBattle() { return m_autoBattle; }

bool GfGameScene::isRide(u32 partyId) const {
  if (partyId != -1) {
    GfObjAcc obj(GfGameParty::getHandleDriver(partyId));
    if (GfDataParty::isNiaByakko(partyId)) {
      return !obj.isBattle();
    }
  }
  return false;
}

bool GfGameScene::isRideObj(GF_OBJ_HANDLE *handle) const {
  GfObjAcc obj(handle);
  if (obj.getPartyID() == -1) {
    return false;
  }
  return GfDataParty::isRideChar(obj.getBdatId());
}

bool GfGameScene::isRideParty(u32 partyId) const { return GfDataParty::isNiaByakko(partyId); }

int GfGameScene::createPlayerPause() {
  u32 bit = 1;
  for (u32 pause = 0; pause < 32; pause++, bit <<= 1) {
    if ((unknown140 & bit) == 0) {
      unknown140 |= bit;
      return pause;
    }
  }
  return -1;
}

void GfGameScene::destroyPlayerPause(u32 pause) { unknown140 &= ~(1 << pause); }

bool GfGameScene::isPlayerPause() const {
  if (GfGameManager::getState() == GF_STATE_UNKNOWN_3) {
    return unknown140 != 0;
  }
  return true;
}

bool GfGameScene::isPlayerPauseForBattle() const {
  if (GfGameManager::getState() == GF_STATE_UNKNOWN_3 || GfGameManager::getState() == GF_STATE_UNKNOWN_24) {
    return unknown140 != 0;
  }
  return true;
}

void GfGameScene::setDeadType(GfPlayerDead dead) { m_deadType = dead; }

u32 GfGameScene::getDeadType() { return m_deadType; }

void GfGameScene::setDamageCharacter(GF_OBJ_HANDLE *handle) {
  for (unknown004 &character : unknown20) {
    if (character.m_GF_OBJ_HANDLE == handle) {
      character.unknown08 = 0.0f;
      return;
    }
  }
}

void GfGameScene::createDriverAppendModelControl(GF_OBJ_HANDLE *handle) {
  GfObjAcc obj(handle);
  if (!obj.isValidModel()) {
    return;
  }
  GF_OBJ_HANDLE *wire = GfMountManager::getHandle(handle, GFATTACH_UNKNOWN_2, OPTMNT_UNKNOWN_2);
  if (GfObjUtil::getObjType(wire) == OBJECT_TYPE_PC) {
    // __LINE__ must be 1206 as in the original file: it is an argument of the allocation.
#line 1206
    unknown70.push_back(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfAppendWire(wire, handle));
  }
}

void GfGameScene::destroyDriverAppendModelControl(GF_OBJ_HANDLE *handle) {
  mm::mtl::FixedList<GfAppendWire *, 8>::iterator it =
      mm::mtl::find_if(unknown70.begin(), unknown70.end(), [handle](GfAppendWire *wire) { return wire->unknown08 == handle || wire->unknown00 == handle; });
  if (it != unknown70.end()) {
    delete *it;
    unknown70.erase(it);
  }
}

void GfGameScene::enterExtraControlForHanaJS(GF_OBJ_HANDLE *handle) {
  if (unknown3b0.size() == 8) {
    return;
  }
  GfObjAcc obj(handle);
  if (obj.getBdatId() == BLADE_UNKNOWN_1005) {
    GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
    if (setup != nullptr && !setup->isEvent()) {
      unknown3b0.push_back(handle);
    }
  }
}

void GfGameScene::leaveExtraControlForHanaJS(GF_OBJ_HANDLE *handle) {
  GF_OBJ_HANDLE **it = mm::mtl::find(unknown3b0.begin(), unknown3b0.end(), handle);
  if (it != unknown3b0.end()) {
    unknown3b0.erase(it);
  }
}

GfAppendWire *GfGameScene::getAppendControl(GF_OBJ_HANDLE *handle) {
  mm::mtl::FixedList<GfAppendWire *, 8>::iterator it =
      mm::mtl::find_if(unknown70.begin(), unknown70.end(), [handle](GfAppendWire *wire) { return wire->unknown08 == handle || wire->unknown00 == handle; });
  if (it == unknown70.end()) {
    return nullptr;
  }
  return *it;
}

void GfGameScene::saveBattleHpForEnemy(GF_OBJ_HANDLE *handle) {
  if (!GfGameManager::isScenarioGame()) {
    return;
  }
  DataParamAcc paramAcc(handle);
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  if (setup == nullptr || !setup->isEvent()) {
    u32 hp = paramAcc.getHp();
    if (hp != 0) {
      u32 savedHpType = GfDataEnemy::getSavedHpType(paramAcc.getValidBdatId());
      if (savedHpType >= SAVED_HP_TYPE_UNKNOWN_1 && savedHpType <= SAVED_HP_TYPE_UNKNOWN_3) {
        GfDataEnemy::setSavedHp(savedHpType, hp);
      }
    }
  }
}

const mm::Vec3 &GfGameScene::getEnableSavePos() const {
  for (int i = 0; i < 7; i++) {
    if (unknown2b0[i].unknown10) {
      return unknown2b0[i + 1].unknown00;
    }
  }
  return GfGameManager::getControlMoverPosition();
}

bool GfGameScene::isDisableJumpForRide() const {
  if (unknown668) {
    GfObjAcc obj(GfGameParty::getHandleDriver(0));
    if (!isBattle() || obj.isBattle() || unknown240[0].unknown04 == MOVER_STATE_UNKNOWN_2) {
      return unknown668;
    }
  }
  return false;
}

bool GfGameScene::isBattle() const {
  if (get() != nullptr) {
    return (get()->unknown144 & FLAG_UNKNOWN_1) != 0;
  }
  return false;
}

bool GfGameScene::isResetBladePlay() const {
  if (GfPlayComResetBlade::isPlaying(0) || GfPlayComResetBlade::isPlaying(1)) {
    return true;
  }
  return GfPlayComResetBlade::isPlaying(2);
}

void GfGameScene::applyMapjumpForCleanup(const MapjumpCallbackInfo &info) {
  unknown130 = false;
  if (info.unknown04 != info.unknown08 && info.unknown04 != 0) {
    m_forceBossBattleBgm = false;
    unknown132 = false;
    m_forceEventBgm = 0.0f;
  }
}

void GfGameScene::applyMapjumpForStart(const MapjumpCallbackInfo &) {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    GF_OBJ_HANDLE *handle = GfGameParty::getHandleDriver(partyId);
    if (handle == unknown020) {
      continue;
    }
    DataParamAcc paramAcc(handle);
    if (paramAcc.isValid()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        MsgObjectHealHp message(0, HEAL_TYPE_UNKNOWN_1);
        obj->sendMessage(obj, message);
      }
    }
  }
  for (unknown007 &savePosition : unknown2b0) {
    savePosition.unknown00 = mm::Vec3::zero;
    savePosition.unknown10 = false;
  }
}

void GfGameScene::applyMapjumpForEnd(const MapjumpCallbackInfo &info) {
  SCOM_ZONE::create(info.unknown04);
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    sound->setCategoryVolume(unknown658, CATEGORY_WEATHER, 1.0f, 1.0f);
    sound->setCategoryVolume(unknown658, CATEGORY_BGM, 1.0f, 1.0f);
    sound->setCategoryVolume(unknown658, CATEGORY_EVT_BGM, 1.0f, 1.0f);
    sound->setCategoryVolume(unknown658, CATEGORY_FIELD, 1.0f, 1.0f);
    sound->setCategoryVolume(unknown658, CATEGORY_GIMMICK, 1.0f, 1.0f);
    sound->setCategoryVolume(unknown658, CATEGORY_ENV, 1.0f, 1.0f);
  }
}

void GfGameScene::gevExecBuy(u32, u32, u32 shop) {
  if (shop == SHOP_UNKNOWN_39 && GfGameFlag::getLocal(1, FLAG_UNKNOWN_50547) == 0 && GfDataShop::getPrivilegeItem(SHOP_UNKNOWN_39) != 0) {
    GfGameFlag::setLocal(1, FLAG_UNKNOWN_50547, 1);
  }
}

void GfGameScene::gevChangeParty() {
  GfSelectBlade::resetStartBattleSetId(0);
  GfSelectBlade::resetStartBattleSetId(1);
  GfSelectBlade::resetStartBattleSetId(2);
}

void GfGameScene::gevDriverActivate(u32 driver, ActivateType activateType, ActivateType oldActivateType) {
  if (activateType != 0 && oldActivateType == 0) {
    if (driver == DRIVER_UNKNOWN_5 && GfDataUtil::isVandammeDead()) {
      GfGameUtil::execDriverDead(DRIVER_UNKNOWN_5);
    }
  } else if (activateType == 0 && oldActivateType != 0) {
    GfGameUtil::execEquipDriverDefaultAcce(driver);
  }
}

void GfGameScene::gevBladeActivate(u32 blade, ActivateType activateType, ActivateType oldActivateType) {
  if (blade == BLADE_SUZAKU && activateType != 0 && oldActivateType == 0 && GfDataUtil::getScenarioFlag() == SCENARIO_FLAG_UNKNOWN_3048) {
    for (u32 slot = 0; slot < GfDataBlade::getEquipOrbMax(BLADE_SUZAKU); slot++) {
      GfEquipUtil::equipBladeOrb(BLADE_SUZAKU, 0, slot, GfItemHandle(0));
    }
    SDataBlade &dataBlade = GfDataBlade::getSDataBlade(BLADE_SUZAKU);
    dataBlade.m_equipWeapon = GfBdatChrBl::get()->getChrBlDefWeapon(BLADE_SUZAKU);
  }
  if (activateType == 0 && oldActivateType != 0 && !GfDataBlade::isUnselect(blade)) {
    GfGameUtil::execSaveAchievementPopup(blade);
  }
}

void GfGameScene::gevBladeUnselect(u32 blade, bool unselect) {
  if (!unselect && !GfDataBlade::isActivateUnuse(blade)) {
    GfGameUtil::execSaveAchievementPopup(blade);
  }
}

// The game's stores at 0x71003373cc: `strb wzr, [sp, #8]; str xzr, [sp]` (the constructor's memset of the first nine bytes, which the later stores of the
// level and amount cannot remove: unknown08 is not assigned here), then `str wzr, [sp, #0x18]` for unknown18 (set here: with it in the constructor the
// single store comes before the memset), `stp w8, w19, [sp]` and the handle. The three other users of `GfMenuObjExpGet::open`
// (`btl::CharacterManager::AddExpWpSp`, 0x71000636f4, 0x7100063800 and 0x710006385c) assign all of unknown00, unknown04 and unknown08, so the memset is gone
// there, and they too store `str wzr, [sp, #0x38]` (unknown18) before the other fields.
void GfGameScene::gevDriverLevel(u32 driver, u32 level, u32) {
  GF_OBJ_HANDLE *handle = GfGameParty::getHandleDriverByBdatID(driver);
  if (handle != unknown020 && !GfGameManager::isStartGame()) {
    GfMenuObjExpGet::OpenParam param;
    param.unknown18 = 0;
    param.unknown00.unknown00 = 3;
    param.unknown00.unknown04 = level;
    param.m_GF_OBJ_HANDLE = handle;
    GfMenuObjExpGet::open(param);
  }
}

void GfGameScene::gevMapjump(GEV event, const MapjumpCallbackInfo &info) {
  switch (event) {
  case GEV_UNKNOWN_4:
    applyMapjumpForCleanup(info);
    break;
  case GEV_UNKNOWN_7:
    applyMapjumpForEnd(info);
    break;
  case GEV_UNKNOWN_1:
    applyMapjumpForStart(info);
    break;
  default:
    break;
  }
}

void GfGameScene::gevItemAdd(u32 item, int count) {
  if (GfItemUtil::isPrecious(item)) {
    unknown50 = true;
  }
  unknown1a9 = true;
  GfBdatItem *bdatItem = GfBdatItem::get();
  u32 start = bdatItem->getCrystalListStart();
  u32 end = bdatItem->getCrystalListEnd();
  u32 crystalCount = 0;
  for (u32 crystal = start; crystal < end; crystal++) {
    crystalCount += GfItemUtil::getItemBoxCount(crystal);
  }
  GfGameFlag::setLocal(8, FLAG_UNKNOWN_2133, mm::min(0xffu, crystalCount));
  if (count > 0) {
    if (GfDataItem::isHomuraCookItem(item)) {
      addAchievementCount(ACHIEVEMENT_STATS_UNKNOWN_70, count);
    } else if (GfDataItem::isYuohCookItem(item)) {
      addAchievementCount(ACHIEVEMENT_STATS_UNKNOWN_71, count);
    } else if (GfDataItem::isMusubiCookItem(item)) {
      addAchievementCount(ACHIEVEMENT_STATS_UNKNOWN_72, count);
    } else if (GfDataItem::isMayItem(item)) {
      addAchievementCount(ACHIEVEMENT_STATS_UNKNOWN_73, count);
    } else if (GfDataItem::isTukiItem(item)) {
      addAchievementCount(ACHIEVEMENT_STATS_UNKNOWN_74, count);
    }
  }
}

void GfGameScene::gevGameObjEnter(GF_OBJ_HANDLE *handle) {
  GfObjAcc obj(handle);
  switch (obj.getType()) {
  case OBJECT_TYPE_OPTION:
    createDriverAppendModelControl(handle);
    break;
  case OBJECT_TYPE_NPC:
    enterExtraControlForHanaJS(handle);
    break;
  case OBJECT_TYPE_BLADE: {
    enterExtraControlForHanaJS(handle);
    ActivateType activateType = GfDataBlade::getBladeActivateType(obj.getBladeId());
    GfEvent::callBladeActivate(obj.getBladeId(), activateType, activateType);
    break;
  }
  }
}

void GfGameScene::gevGameObjLeave(GF_OBJ_HANDLE *handle) {
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC: {
    GfObjSetupDriver *setup = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    if (setup != nullptr && setup->unknown14 != -1) {
      unknown228[setup->unknown14] = 0;
    }
    break;
  }
  case OBJECT_TYPE_BLADE:
  case OBJECT_TYPE_NPC:
    leaveExtraControlForHanaJS(handle);
    break;
  case OBJECT_TYPE_ENEMY:
    saveBattleHpForEnemy(handle);
    break;
  case OBJECT_TYPE_OPTION:
    destroyDriverAppendModelControl(handle);
    break;
  }
}

// The game calls isControlFree() first and tests the weather range, the old weather and its result afterwards (0x7100337ad4, 17 instructions, tail call of createBadWeather). The early
// return gives that order and the `tbz w0`; `weather - 3 < 3 && oldWeather == 0 && isControlFree()` in a named bool gives 18 and the same chain in one condition with the call first gives
// the tbz before the range test (3 differing lines).
void GfGameScene::gevChangeWeather(u32 weather, u32 oldWeather) {
  if (!GfGameManager::isControlFree()) {
    return;
  }
  if (oldWeather == WEATHER_UNKNOWN_0 && weather - WEATHER_C < 3) {
    SCOM_FIELD_VOICE::createBadWeather();
  }
}

void GfGameScene::gevChangeTimeRange(u32 timeRange) {
  if (!GfGameManager::isControlFree()) {
    return;
  }
  CV_FIELD voice;
  if (timeRange == TIME_RANGE_UNKNOWN_0) {
    voice = CV_FIELD_UNKNOWN_31;
  } else if (timeRange == TIME_RANGE_UNKNOWN_3) {
    voice = CV_FIELD_UNKNOWN_32;
  } else {
    return;
  }
  SCOM_FIELD_VOICE::createTime(voice);
}

void GfGameScene::gevControllFree(bool) {}

void GfGameScene::gevBattleStart() {
  m_battleAchievement.battleStart();
  if (m_forceBossBattleBgm) {
    if (GfGameManager::isExistBossEnemy() || GfFieldBgm::get()->isBossBgmCopied()) {
      unknown132 = true;
    } else {
      m_forceBossBattleBgm = false;
    }
  }
  m_forceEventBgm = 0.0f;
}

void GfGameScene::gevBattleEnd() {
  if (!GfGameManager::isPlayerDeadSequence()) {
    for (u32 partyId = 0; partyId < 3; partyId++) {
      DataParamAcc paramAcc(GfGameParty::getHandleDriver(partyId));
      if (paramAcc.isValid() && paramAcc.getHp() == 0) {
        GfObj *obj = GfObjUtil::getObj(paramAcc.m_GF_OBJ_HANDLE);
        if (obj != nullptr) {
          MsgObjectHealHp message(1, HEAL_TYPE_UNKNOWN_0);
          obj->sendMessage(obj, message);
        }
      }
    }
  }
  m_battleAchievement.battleEnd();
  if (unknown648) {
    m_forceBossBattleBgm = true;
  } else {
    m_forceBossBattleBgm = false;
    unknown132 = false;
  }
}

void GfGameScene::gevMercenariesMissionFlag(u32 mission, u32 flag, u32) {
  if (GfGameUtilNanakoori::checkCompleteMission(mission, flag)) {
    unknown1a9 = true;
  }
}

void GfGameScene::playEventSequenceStart(u32 event) {
  switch (event) {
  case EVENT_UNKNOWN_10037:
    GfDataDriver::setBlade(DRIVER_UNKNOWN_2, BLADE_BYAKKO, -1);
    break;
  case EVENT_UNKNOWN_10090: {
    GfDataBlade::setActivateDriver(BLADE_SUZAKU, -1, DRIVER_UNKNOWN_5, 0);
    int bladeSet = GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_5, BLADE_SUZAKU);
    DataParamAcc paramAcc(OBJECT_TYPE_PC, DRIVER_UNKNOWN_5, GimmickType());
    paramAcc.setBladeSet(bladeSet);
    GfDataBlade::setUnselect(BLADE_SUZAKU, true);
    break;
  }
  case EVENT_UNKNOWN_10091:
    GfDataBlade::setUnselect(BLADE_SUZAKU, false);
    GfDataBlade::setActivateUnuse(BLADE_SUZAKU);
    break;
  case EVENT_UNKNOWN_10439:
    GfDataDriver::unsetBlade(BLADE_UNKNOWN_1012);
    GfDataDriver::setBlade(DRIVER_UNKNOWN_7, BLADE_UNKNOWN_1013, -1);
    break;
  case EVENT_UNKNOWN_41007: {
    u32 money = GfDataUtil::getMoney();
    GfGameFlag::setLocal(16, FLAG_UNKNOWN_1551, mm::min(0xffffu, money));
    break;
  }
  }
  m_maskMainMenu = true;
  for (unknown007 &savePosition : unknown2b0) {
    savePosition.unknown00 = mm::Vec3::zero;
    savePosition.unknown10 = false;
  }
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE, 0.0f, 0.5f);
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE_NS, 0.0f, 0.5f);
  }
}

void GfGameScene::playEventSequenceEnd(u32 event) {
  if (event == EVENT_UNKNOWN_30053) {
    GfGameUtil::addTrusuPointByLastKizunaTalk();
  }
  m_playEvent = false;
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE, 1.0f, 0.2f);
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE_NS, 1.0f, 0.2f);
    sound->setCategoryVolume(unknown660, CATEGORY_ENV, 1.0f, 0.2f);
    sound->setCategoryVolume(unknown660, CATEGORY_GIMMICK, 1.0f, 0.2f);
    sound->setCategoryVolume(unknown660, CATEGORY_WEATHER, 1.0f, 0.2f);
    sound->setCategoryVolume(unknown660, CATEGORY_BGM, 1.0f, 0.2f);
  }
  if (GfManager::isExecModeThater()) {
    return;
  }
  GfGameUtil::setWatchedEvent(event);
}

void GfGameScene::playEventPlayStart(u32) {
  if (!unknown418.empty()) {
    for (GF_OBJ_HANDLE *obj : unknown418) {
      GfObjUtil::destroy(obj);
    }
  }
  unknown418.clear();
  m_playEvent = true;
}

void GfGameScene::playEventPlayEnd(u32 event) {
  m_playEvent = false;
  if (event != EVENT_UNKNOWN_30173) {
    GfSound *sound = GfSound::get();
    if (sound != nullptr) {
      sound->setCategoryVolume(unknown650, CATEGORY_CH_SE, 0.0f, 0.0f);
      sound->setCategoryVolume(unknown650, CATEGORY_CH_SE_NS, 0.0f, 0.0f);
      for (u16 mapjumpEvent : unknown035) {
        if (mapjumpEvent == event) {
          sound->setCategoryVolume(unknown658, CATEGORY_WEATHER, 0.0f, 0.0f);
          sound->setCategoryVolume(unknown658, CATEGORY_BGM, 0.0f, 0.0f);
          sound->setCategoryVolume(unknown658, CATEGORY_EVT_BGM, 0.0f, 0.0f);
          sound->setCategoryVolume(unknown658, CATEGORY_FIELD, 0.0f, 0.0f);
          sound->setCategoryVolume(unknown658, CATEGORY_GIMMICK, 0.0f, 0.0f);
          sound->setCategoryVolume(unknown658, CATEGORY_ENV, 0.0f, 0.0f);
        }
      }
      if (event == EVENT_UNKNOWN_10150) {
        sound->setCategoryVolume(unknown660, CATEGORY_ENV, 0.0f, 0.0f);
        sound->setCategoryVolume(unknown660, CATEGORY_GIMMICK, 0.0f, 0.0f);
        sound->setCategoryVolume(unknown660, CATEGORY_WEATHER, 0.0f, 0.0f);
        sound->setCategoryVolume(unknown660, CATEGORY_BGM, 0.0f, 0.0f);
      }
    }
  }
  GfQuestManager::requestOrderQuestForce();
}

void GfGameScene::playEventStartFrame(u32) {
  if (unknown648) {
    unknown648 = false;
    m_forceBossBattleBgm = false;
    unknown132 = false;
  }
  GfSound *sound = GfSound::get();
  if (sound != nullptr) {
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE, 1.0f, 0.0f);
    sound->setCategoryVolume(unknown650, CATEGORY_CH_SE_NS, 1.0f, 0.0f);
  }
}

void GfGameScene::createSepiaFilter() {
  fw::EffectManager *manager = fw::EffectManager::get();
  if (manager == nullptr) {
    return;
  }
  if (unknown66c != 0) {
    if (manager->isExist(unknown66c)) {
      return;
    }
    unknown66c = 0;
  }
  GfGameEvent::setColorFilter(true, 5000, 5000, 0.0f);
  unknown66c = fw::EffectManager::get()->create("cmn_205_000", nullptr, true);
  effect::SendParam param;
  // The constructor sets most of these already; the game stores them again after copying the matrix.
  param.unknown00 = mm::Mat44::identity;
  param.unknown60 = mm::Vec3(1.0f, 1.0f, 1.0f);
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  param.unknown80 = 1.0f;
  param.unknown84 = 0.0f;
  param.unknowna2 = 0;
  manager->setViewnum(unknown66c, 0);
  manager->setParam(unknown66c, &param);
}

void GfGameScene::updatePlayerState() {
  for (unknown006 &state : unknown240) {
    state.unknown04 = MOVER_STATE_UNKNOWN_0;
    state.unknown0d = false;
    GfObjProperty *property = GfObjUtil::getProperty(GfGameParty::getHandleMover(state.unknown00));
    if (property != nullptr && property->unknown18 != nullptr) {
      unknown070 *move = property->unknown18;
      state.unknown04 = MOVER_STATE_UNKNOWN_1;
      switch (move->unknown00) {
      case PROPERTY_MOVE_UNKNOWN_1:
        state.unknown04 = MOVER_STATE_UNKNOWN_2;
        break;
      case PROPERTY_MOVE_UNKNOWN_3:
        state.unknown04 = MOVER_STATE_UNKNOWN_3;
        break;
      case PROPERTY_MOVE_UNKNOWN_4:
        state.unknown04 = MOVER_STATE_UNKNOWN_5;
        break;
      }
      if (move->unknown80) {
        state.unknown04 = MOVER_STATE_UNKNOWN_4;
      }
      if (move->m_GF_OBJ_HANDLE != unknown020) {
        state.unknown04 = MOVER_STATE_UNKNOWN_5;
      }
      if (move->unknownc8 != 0.0f) {
        state.unknown0d = true;
      }
    }
    if (state.unknown04 == MOVER_STATE_UNKNOWN_1 && !GfGameManager::isControlFree()) {
      state.unknown04 = MOVER_STATE_UNKNOWN_5;
    }
    state.unknown0c = _gfgsc::isPartyMemberGetFieldDamage(state.unknown00);
    GfObjAcc obj(GfGameParty::getHandleMover(state.unknown00));
    state.unknown08 = obj.isBattle() ? 0 : state.unknown08 + 1;
  }
}

void GfGameScene::gevPlayEvent(GEV event, u32 eventId) {
  switch (event) {
  case GEV_UNKNOWN_9:
    playEventPlayStart(eventId);
    break;
  case GEV_UNKNOWN_10:
    playEventPlayEnd(eventId);
    break;
  case GEV_UNKNOWN_11:
    playEventSequenceStart(eventId);
    break;
  case GEV_UNKNOWN_12:
    playEventSequenceEnd(eventId);
    break;
  case GEV_UNKNOWN_13:
    playEventStartFrame(eventId);
    break;
  }
}

void GfGameScene::gevSelectHikari(bool) {
  if (GfDataBlade::getSetDriver(BLADE_HOMURA) != DRIVER_UNKNOWN_1 || GfDataBlade::getSetDriver(BLADE_HIKARI) != DRIVER_UNKNOWN_1) {
    return;
  }
  if ((GfDataBlade::isHikariCurrent() && GfDataDriver::getBlade(DRIVER_UNKNOWN_1, -1) == BLADE_HOMURA) ||
      (!GfDataBlade::isHikariCurrent() && GfDataDriver::getBlade(DRIVER_UNKNOWN_1, -1) == BLADE_HIKARI)) {
    int bladeSet = GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_1, GfDataBlade::isHikariCurrent() ? BLADE_HIKARI : BLADE_HOMURA);
    GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriverByBdatID(DRIVER_UNKNOWN_1);
    if (!GfObjUtil::isValid(driver)) {
      DataParamAcc paramAcc(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1, GimmickType());
      paramAcc.setBladeSet(bladeSet);
    } else {
      GfGameUtil::setBladeSelect(driver, bladeSet);
      RQ_SETUP_PARTY info;
      GfGameParty::getCurrentPartyInfo(info);
      GfReqCommand::reqChangeParty(info);
    }
  }
}

void GfGameScene::qevCompleteQuest(const QuestCompleteParam &) { unknown1a9 = true; }

void GfGameScene::updateAppendModel(const fw::UpdateInfo &info) {
  for (auto it = unknown70.begin(); it != unknown70.end(); ++it) {
    (*it)->update(info);
  }
  for (auto it = unknown70.begin(); it != unknown70.end();) {
    if (!GfObjUtil::isValid((*it)->unknown08)) {
      delete *it;
      it = unknown70.erase(it);
    } else {
      ++it;
    }
  }
}

void GfGameScene::postUpdate(const fw::UpdateInfo &info) { updateAppendModel(info); }

OwnerBonus &GfGameScene::getOwnerBonus() const { return m_ownerBonus; }

void GfGameScene::setCameraAvtivateOneTime() { unknown144 |= FLAG_UNKNOWN_0; }

bool GfGameScene::isPlayerCameraPause() {
  if (unknown144 & FLAG_UNKNOWN_2) {
    return true;
  }
  if (unknown144 & FLAG_UNKNOWN_0) {
    unknown144 &= ~FLAG_UNKNOWN_0;
    return false;
  }
  return GfPause::isPause(PAUSE_BIT_UNKNOWN_0);
}

void GfGameScene::setPlayerCameraPause(bool isPause) {
  if (isPause) {
    unknown144 |= FLAG_UNKNOWN_2;
  } else {
    unknown144 &= ~FLAG_UNKNOWN_2;
  }
}

void GfGameScene::enterBattle(bool isBattle) {
  if (isBattle != ((unknown144 & FLAG_UNKNOWN_1) != 0)) {
    if (!isBattle) {
      unknown144 &= ~FLAG_UNKNOWN_1;
      GfEvent::callBattleEnd();
      unknown1cb = false;
      return;
    }
    unknown144 |= FLAG_UNKNOWN_1;
    GfEvent::callBattleStart();
  }
  unknown1cb = false;
  if (!isBattle) {
    return;
  }
  u32 partyId = GfGameParty::getPartyId(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1);
  if (partyId == -1) {
    return;
  }
  DataParamAcc paramAcc(GfGameParty::getHandleBlade(partyId, -1));
  if (paramAcc.isValid() && paramAcc.getBdatId() == BLADE_HOMURI) {
    unknown1cb = true;
  }
}

void GfGameScene::setForceBattleTime(f32 time) {
  if (get() != nullptr) {
    get()->unknown12c = time;
  }
}

void GfGameScene::setForceStopBattle(bool isStop) {
  if (get() != nullptr) {
    get()->unknown130 = isStop;
  }
}

void GfGameScene::addDamage(GF_OBJ_HANDLE *handle, const MsgObjectNotifyDamage &damage) {
  m_battleAchievement.addDamage(handle, damage);
  setDamageCharacter(handle);
}

void GfGameScene::addMoneyLog() { unknown118 = unknown024; }

QuestID GfGameScene::getQuestIdForTaskLog() const { return m_questIdForTaskLog; }

void GfGameScene::updateOwnerBonus(const fw::UpdateInfo &) {
  if (unknown50) {
    unknown50 = false;
    GfGameUtil::getOwnerBonus(m_ownerBonus);
  }
}

void GfGameScene::updatePartyMover(const fw::UpdateInfo &) {
  mm::mtl::FixedArray<GF_OBJ_HANDLE *, 3> movers;
  movers[0] = GfGameParty::getHandleMover(0);
  movers[1] = GfGameParty::getHandleMover(1);
  movers[2] = GfGameParty::getHandleMover(2);
  for (GF_OBJ_HANDLE *mover : movers) {
    if (mover != unknown020 && unknown3f8[0] != mover && unknown3f8[1] != mover && unknown3f8[2] != mover) {
      GfEvent::callPartyMover(mover, true);
    }
  }
  for (GF_OBJ_HANDLE *mover : unknown3f8) {
    if (mover != unknown020 && mover != movers[0] && mover != movers[1] && mover != movers[2]) {
      GfEvent::callPartyMover(mover, false);
    }
  }
  unknown3f8 = movers;
}

void GfGameScene::updateParam(const fw::UpdateInfo &info) {
  updateOwnerBonus(info);
  {
    mm::mtl::FixedVector<u16, 16> drivers;
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_1, 0);
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_0, 0);
    for (u16 driver : drivers) {
      GfGameUtil::refreshEnhanceState(driver);
    }
  }
  updatePlayerState();
}

void GfGameScene::updateExtraControlForHanaJS(const fw::UpdateInfo &) {
  for (GF_OBJ_HANDLE *handle : unknown3b0) {
    GfObjAcc obj(handle);
    if (obj.getBdatId() == BLADE_UNKNOWN_1005) {
      int index = obj.getEtcParamIndex("skin_line");
      if (index >= 0 && GfDataUtil::getScenarioFlag() < 2034) {
        obj.setEtcParam(index, 0.0f);
      }
    }
  }
}

void GfGameScene::updatePartyBattle(const fw::UpdateInfo &) {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    GfObjAcc obj(GfGameParty::getHandleDriver(partyId));
    if (obj.isBattle() && unknown228[partyId] < 3) {
      unknown228[partyId]++;
      GfGameParty::setupBattleStart(partyId);
    }
  }
}

void GfGameScene::updateMaskMainMenu(const fw::UpdateInfo &) {
  if (!GfGameManager::isEvent(false) && GfGameManager::isFadeClear()) {
    m_maskMainMenu = false;
  }
}

void GfGameScene::updatePlayerStopFlag(const fw::UpdateInfo &) {
  if (unknown1d8.empty()) {
    return;
  }
  u8 request = unknown1d8.pop_front();
  if (request != 0) {
    unknown1b8.unknown010(request & 0x7f, (request & 0x80) != 0);
  }
}

void GfGameScene::updateStopEnemyAttackForEvent(const fw::UpdateInfo &) {
  if (unknown620 > 0) {
    unknown620--;
  }
  if (GfGameManager::isEvent(false) || GfGameManager::isTalking()) {
    unknown620 = FRAME_UNKNOWN_30;
  }
}

void GfGameScene::updatePartyObjFlag(const fw::UpdateInfo &) {
  for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_PC)) {
    GfObjUtil::applyExecUpdate(handle);
  }
  for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_BLADE)) {
    GfObjUtil::applyExecUpdate(handle);
  }
  for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_PC_WEAPON)) {
    GfObjUtil::applyExecUpdate(handle);
  }
}

void GfGameScene::updateBattleMomuri(const fw::UpdateInfo &) {
  if (unknown1cc != -1 && !GfReqManager::isValid(unknown1cc)) {
    unknown1cc = -1;
  }
  if (unknown1cb || GfGameManager::isMapjump()) {
    return;
  }
  u32 partyId = GfGameParty::getPartyId(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1);
  if (partyId == -1) {
    return;
  }
  if (!isEnableBattleMomuri(partyId)) {
    return;
  }
  GfBdatChrEnArrange *enArrange = GfBdatChrEnArrange::get();
  for (GF_OBJ_HANDLE *handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
    GfObjAcc obj(handle);
    if (obj.isBattle() && enArrange->isChrEnArrangeFlagHomuri(obj.getEnArrangeId())) {
      if (GfGameManager::isControlFree()) {
        unknown1cb = true;
        unknown1cc = GfReqCommand::reqChangeBladeWithSetId(GfGameParty::getPartyId(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1), HOMURI_UNKNOWN_4, false);
      }
      return;
    }
  }
}

void GfGameScene::updateHikariLv4Room(const fw::UpdateInfo &) {
  unknown1ca = false;
  if (GfGameManager::isMapjump()) {
    return;
  }
  u32 partyId = GfGameParty::getPartyId(OBJECT_TYPE_PC, DRIVER_UNKNOWN_1);
  if (partyId == -1) {
    return;
  }
  u32 blade;
  {
    DataParamAcc paramAcc(GfGameParty::getHandleBlade(partyId, -1));
    blade = paramAcc.getValidBdatId();
  }
  if (blade == BLADE_HIKARI && !GfGameManager::isRoom()) {
    GfObjAcc obj(GfGameParty::getHandleDriver(0));
    mm::Vec3 hit;
    mm::Vec3 position = obj.getWorldTransform().unknown00 + mm::Vec3(0.0f, 1.0f, 0.0f);
    if (!util::getUpperHitCollision(hit, position, unknown028)) {
      unknown1ca = true;
    }
  }
}

void GfGameScene::updateStartGame(const fw::UpdateInfo &) {
  if (unknown1c9 && GfGameManager::isControlFree() && !GfGameManager::isFadeout() && unknown1c4 == GEV_UNKNOWN_14) {
    unknown1c9 = false;
  }
}

void GfGameScene::updateAfterEventCount(const fw::UpdateInfo &) {
  if (!GfGameManager::isPlaySequenceClear()) {
    unknown624 = 0;
  } else if (unknown624 < AFTER_EVENT_UNKNOWN_1000) {
    unknown624++;
  }
}

void GfGameScene::updateControlFreeEvent(const fw::UpdateInfo &) {
  if (GfPlayComGmkTutorialSeq::s_activate <= 0 && (!GfGameManager::isBladeChange() || GfSequentialPlay::isInnerState(GF_STATE_UNKNOWN_11)) && !GfGameManager::isControlFree()) {
    if (unknown1c0 > 0 && --unknown1c0 == 0 && unknown1c4 != GEV_UNKNOWN_15) {
      unknown1c4 = GEV_UNKNOWN_15;
      GfEvent::callPlayerControl(GEV_UNKNOWN_15);
    }
  } else if (!GfManager::isExecModeAdvertize()) {
    if (unknown1c0 < FRAME_UNKNOWN_10 && ++unknown1c0 == FRAME_UNKNOWN_10 && unknown1c4 != GEV_UNKNOWN_14) {
      unknown1c4 = GEV_UNKNOWN_14;
      GfEvent::callPlayerControl(GEV_UNKNOWN_14);
    }
  }
}

void GfGameScene::updateEventFadeVolume(const fw::UpdateInfo &) {
  GfFieldSound *fieldSound = GfFieldSound::get();
  if (fieldSound != nullptr) {
    f32 volume;
    if (!GfGameManager::isEvent(false) && !GfGameManager::isTalking()) {
      volume = 1.0f;
    } else {
      volume = 1.0f - GfGameManager::getFadeoutAlpha();
    }
    fieldSound->setCategorySeFadeoutForEvent(volume);
  }
}

bool GfGameScene::isPartyBusy(u32 partyId) {
  if (mm::mtl::find(GfPlayComResetBlade::s_execFlag.begin(), GfPlayComResetBlade::s_execFlag.end(), static_cast<u8>(partyId)) != GfPlayComResetBlade::s_execFlag.end()) {
    return true;
  }
  return !isEnableRideCondition(partyId);
}

void GfGameScene::updatePartyInfo(const fw::UpdateInfo &) {
  if (GfGameManager::isBattle()) {
    for (u32 partyId = 0; partyId < 3; partyId++) {
      GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriver(partyId);
      GfGameParty::getHandleBlade(partyId, -1);
      unknown1ac[partyId] = GfGameObj::isValidGameObj(driver, true, nullptr);
    }
    return;
  }
  for (u32 partyId = 0; partyId < 3; partyId++) {
    GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriver(partyId);
    GF_OBJ_HANDLE *blade = GfGameParty::getHandleBlade(partyId, -1);
    if (!GfGameObj::isValidGameObj(driver, true, nullptr)) {
      unknown1ac[partyId] = 0;
      continue;
    }
    if (unknown0c[partyId] != -1) {
      unknown1ac[partyId] = 1;
      continue;
    }
    GfObjAcc driverObj(driver);
    GfObjAcc bladeObj(blade);
    if (driverObj.isBattle() || bladeObj.isBattle()) {
      unknown1ac[partyId] = 1;
      continue;
    }
    DataParamAcc paramAcc(driver);
    int bladeSet = GfSelectBlade::getStartBattleSetId(partyId);
    if (bladeSet >= 0 && bladeSet != paramAcc.getBladeSet(false)) {
      unknown1ac[partyId] = 1;
    } else if (unknown1ac[partyId] == 1 && !isPartyBusy(partyId)) {
      unknown1ac[partyId] = 0;
      GfEvent::callPartyReturnFieldState(partyId);
    }
  }
}

void GfGameScene::updateBladeChangeForBattle(const fw::UpdateInfo &) {
  for (u32 &request : unknown0c) {
    if (request != -1 && !GfReqManager::isValid(request)) {
      request = -1;
    }
  }
  checkFieldBladeChangeForRide();
  checkFieldBladeChange();
}

void GfGameScene::updateBladeChangeInField(const fw::UpdateInfo &info) {
  f32 time = unknown18;
  unknown18 = 0.0f;
  if (!GfGameManager::isControlFree() || GfGameManager::isBattle() || GfManager::isDestroyNow() || !btl::Utility::IsEnableFieldBladeChange()) {
    return;
  }
  GfObjAcc obj(GfGameManager::getPartyLeaderDriver());
  if (obj.isBattle()) {
    return;
  }
  if (!GfGameObj::isValidGameObj(obj.getHandle(), false, nullptr)) {
    return;
  }
  if (!GfGameObj::isValidGameObj(GfGameParty::getHandleBlade(GfGameParty::getPartyId(obj.getHandle()), -1), false, nullptr)) {
    return;
  }
  unknown18 = time + info.unknown04;
}

void GfGameScene::updateColiPrio(const fw::UpdateInfo &) {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    DataParamAcc driverAcc(GfGameParty::getHandleDriver(partyId));
    unknown001(driverAcc, driverAcc.getHp() == 0, unknown240[partyId].unknown04 == MOVER_STATE_UNKNOWN_2);
    DataParamAcc bladeAcc(GfGameParty::getHandleBlade(partyId, -1));
    unknown001(bladeAcc, driverAcc.getHp() == 0, unknown240[partyId].unknown04 == MOVER_STATE_UNKNOWN_2);
  }
}

void GfGameScene::updateAutoHeal(const fw::UpdateInfo &info) {
  if (!GfGameManager::isControlFree() || GfGameManager::isBattle() || _gfgsc::isPartyMemberGetFieldDamage(0)) {
    for (unknown004 &character : unknown20) {
      if (character.unknown08 != 0.0f) {
        character.unknown08 = 0.0f;
      }
    }
    return;
  }
  if (GfSequentialPlay::isInnerState(GF_STATE_UNKNOWN_10)) {
    return;
  }
  for (u32 partyId = 0; partyId < 3; partyId++) {
    unknown004 &character = unknown20[partyId];
    GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriver(partyId);
    if (driver == unknown020) {
      if (character.m_GF_OBJ_HANDLE != unknown020) {
        character.m_GF_OBJ_HANDLE = unknown020;
      }
      continue;
    }
    if (character.m_GF_OBJ_HANDLE != driver) {
      character.m_GF_OBJ_HANDLE = driver;
    }
    if (unknown240[partyId].unknown0c) {
      character.unknown08 = 0.0f;
    }
    DataParamAcc paramAcc(driver);
    u32 hp = paramAcc.getHp();
    u32 maxHp = paramAcc.getHpMax(false);
    if (hp != maxHp) {
      character.unknown08 += info.unknown04;
      if (!(character.unknown08 < unknown029)) {
        character.unknown08 = 0.0f;
        GfObj *obj = GfObjUtil::getObj(driver);
        if (obj != nullptr) {
          u32 heal = floorf(maxHp * unknown032 * 0.01f + 0.000001f);
          MsgObjectHealHp message(hp + heal > maxHp ? maxHp - hp : heal, HEAL_TYPE_UNKNOWN_0);
          obj->sendMessage(obj, message);
        }
      }
    } else if (character.unknown08 > 0.0f) {
      character.unknown08 = 0.0f;
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Direct lookup in updateMaxHp drops the scene argument in update (0x710033b0a8). A helper for the heal message instead changes all three stack slots in updateMaxHp.
inline GfObj *GfGameScene::getPartyDriverObj(u32 partyId) const { return GfObjUtil::getObj(GfGameParty::getHandleDriver(partyId)); }

void GfGameScene::updateMaxHp(const fw::UpdateInfo &) {
  for (u32 partyId = 0; partyId < 3; partyId++) {
    GfObj *obj = getPartyDriverObj(partyId);
    if (obj == nullptr) {
      continue;
    }
    DataParamAcc paramAcc(obj->unknownf8);
    paramAcc.getHp();
    paramAcc.getHpMax(false);
    if (paramAcc.getHp() > paramAcc.getHpMax(false)) {
      MsgObjectHealHp message(0, HEAL_TYPE_UNKNOWN_1);
      obj->sendMessage(obj, message);
    }
  }
}

void GfGameScene::updateListeningPoint(const fw::UpdateInfo &) {
  mm::Mat44 matrix;
  if (unknown2a0) {
    matrix.unknown007(unknown290);
    unknown2a0 = false;
  } else {
    fw::CameraManager::get()->unknown20[0].getMtx(matrix);
    GfObjAcc obj(GfGameManager::getControlMover());
    if (obj.isValidTransform()) {
      const mm::Vec3 &position = obj.getWorldTransform().unknown00;
      matrix.setTrans(mm::Vec3(position.x, position.y + 1.5f, position.z));
    }
  }
  fw::SoundManager::get()->setListeningPoint(matrix);
  unknown280 = matrix.unknown004();
}

void GfGameScene::updateLog(const fw::UpdateInfo &info) {
  if (unknown118 > 0.0f) {
    unknown118 -= info.unknown04;
    if (unknown118 <= 0.0f) {
      unknown118 = 0.0f;
    }
  }
}

void GfGameScene::updateQuestTaskLog(const fw::UpdateInfo &) {
  QuestID quest = GfQuestManager::getProgressCurrentQuest(QTYPE_UNKNOWN_0);
  if (m_questIdForTaskLog.empty()) {
    if (!quest.empty()) {
      m_questIdForTaskLog.unknown00 = quest.unknown00;
      m_questIdForTaskLog.unknown02 = quest.unknown02;
    }
  } else if (!(m_questIdForTaskLog == quest)) {
    if (GfGameManager::isFadeout() || (GfGameManager::isControlFree() && !GfGameManager::isTalking() && !GfGameManager::isEvent(false)) || GfGameManager::isFullScreenMenu()) {
      m_questIdForTaskLog.unknown00 = quest.unknown00;
      m_questIdForTaskLog.unknown02 = quest.unknown02;
    }
  }
}

void GfGameScene::updateForceBattle(const fw::UpdateInfo &info) {
  if (!GfPause::isPause(PAUSE_BIT_UNKNOWN_0) && unknown12c > 0.0f) {
    unknown12c -= info.unknown04;
    if (unknown12c < 0.0f) {
      unknown12c = 0.0f;
    }
  }
}

void GfGameScene::updateMoveAchievement(const fw::UpdateInfo &) {
  GfObjAcc obj(GfGameManager::getControlMover());
  if (!obj.isValidTransform()) {
    return;
  }
  if (!GfPause::isPause(PAUSE_BIT_UNKNOWN_0) && GfGameManager::isControlFree()) {
    const mm::Vec3 &position = obj.getWorldTransform().unknown00;
    f32 x = position.x - unknown150.x;
    f32 y = position.y - unknown150.y;
    f32 z = position.z - unknown150.z;
    f32 distance = sqrtf(x * x + y * y + z * z);
    if (!(distance < unknown033)) {
      for (unknown005 &achievement : unknown160) {
        if (!achievement.unknown08()) {
          continue;
        }
        f32 moveDistance = distance < unknown034 ? distance + GfDataUtil::getMoveDistance(achievement.unknown00) : GfDataUtil::getMoveDistance(achievement.unknown00);
        u32 meter = moveDistance;
        if (meter != 0) {
          moveDistance -= meter;
          SCOM_ACHIEV_INC::addTotalCount(achievement.unknown04, 1);
          SCOM_ACHIEV_INC::create(achievement.unknown04, 1, 0);
          SCOM_ACHIEV_INC::createCurrentBlade(GfGameManager::getPartyLeaderDriver(), achievement.unknown04 + 1, 1);
        }
        GfDataUtil::setMoveDistance(achievement.unknown00, moveDistance);
      }
    }
  }
  unknown150 = obj.getWorldTransform().unknown00;
}

void GfGameScene::updateEventBgm(const fw::UpdateInfo &info) {
  if (m_forceEventBgm <= 0.0f) {
    return;
  }
  if (GfGameManager::isBattle()) {
    m_forceEventBgm = 0.0f;
  }
  if (GfGameManager::isControlFree()) {
    m_forceEventBgm -= info.unknown04;
    if (m_forceEventBgm < 0.0f) {
      m_forceEventBgm = 0.0f;
    }
  }
}

void GfGameScene::updateAutoFlag(const fw::UpdateInfo &) {
  if (unknown1a9) {
    unknown1a9 = false;
    if (GfGameUtilNanakoori::calcLevelAndFan()) {
      GfQuestManager::eventCheckTaskAll();
    }
  }
}

void GfGameScene::updateCrystalPopup(const fw::UpdateInfo &) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  for (u32 index = 0; index < 4; index++) {
    if (GfGameFlag::getLocal(1, FLAG_UNKNOWN_54665 + index) != 0) {
      continue;
    }
    u16 condition = bdatItem->getCrystalListCondition(CRYSTAL_UNKNOWN_45005 + index);
    if (condition != 0 && GfGameCond::isGameCond(condition)) {
      SCOM_POPUP::createCrystalOK(CRYSTAL_UNKNOWN_38 + index * 2);
      GfGameFlag::setLocal(1, FLAG_UNKNOWN_54665 + index, 1);
    }
  }
}

void GfGameScene::updateEnableSavePos(const fw::UpdateInfo &) {
  for (int i = 7; i > 0; i--) {
    unknown2b0[i].unknown00 = unknown2b0[i - 1].unknown00;
    unknown2b0[i].unknown10 = unknown2b0[i - 1].unknown10;
  }
  bool isEnable;
  if (!GfGameManager::isEnableOpenMainMenu() || GfPause::isPause(PAUSE_BIT_UNKNOWN_0)) {
    isEnable = false;
  } else if (GfSequentialPlay::isPlay()) {
    isEnable = false;
  } else {
    isEnable = !_gfgsc::isPartyMemberGetFieldDamage(0);
  }
  unknown2b0[0].unknown00 = GfGameManager::getControlMoverPosition();
  unknown2b0[0].unknown10 = isEnable;
}

void GfGameScene::updateRideRequest(const fw::UpdateInfo &) {
  if (!unknown669) {
    return;
  }
  if (!GfGameRide::testRideOn()) {
    GfObjAcc obj(GfGameParty::getHandleDriver(0));
    if (GfDataParty::isNiaByakko(0) && !obj.isBattle()) {
      if (isEnableRideCondition(0)) {
        unknown669 = false;
        GfGameRide::setRideOn(true);
      }
      return;
    }
  }
  unknown669 = false;
}

void GfGameScene::updateEnemySaveHp(const fw::UpdateInfo &) {
  const mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024> *enemies = GfGameObj::getList(OBJECT_TYPE_ENEMY);
  for (mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024>::const_iterator it = enemies->begin(); it != enemies->end(); ++it) {
    GfObjSetupEnemy *setup = GfObjUtil::getObjSetup<GfObjSetupEnemy>(*it);
    if (setup != nullptr && setup->unknownb4 != 0) {
      GfObjAcc obj(*it);
      if (obj.isBattle()) {
        MsgObjectSetHp message(setup->unknownb4);
        obj.getObj()->sendMessage(obj.getObj(), message);
        setup->unknownb4 = 0;
      }
    }
  }
}

void GfGameScene::setRideOn(u32 partyId) {
  if (partyId == -1) {
    return;
  }
  GfObjAcc obj(GfGameParty::getHandleDriver(partyId));
  if (GfDataParty::isNiaByakko(partyId) && !obj.isBattle()) {
    unknown669 = false;
    if (!GfGameRide::testRideOn()) {
      unknown669 = true;
    }
  }
}

void GfGameScene::gevChangeScenarioFlag(u32 scenarioFlag, u32 oldScenarioFlag) {
  GfWeapon *extra = GfObjUtil::getExtraMountObject(GfGameParty::getHandleDriverByBdatID(DRIVER_UNKNOWN_1));
  if (extra != nullptr) {
    f32 alpha = GfGameManager::isInMetJIJI() ? 1.0f : 0.0f;
    for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
      GF_OBJ_HANDLE *handle = extra->getCurrentHandles()[index];
      if (handle != unknown020) {
        GfObjAcc obj(handle);
        if (obj.isValid()) {
          obj.setAlphaNormal(alpha);
        }
      }
    }
  }
  bool isDispRexCrystal = unknown1bc;
  unknown1bc = !(GfGameUtil::isDispRexCrystal() || scenarioFlag == 0);
  if (unknown1bc != isDispRexCrystal) {
    GfGameUtil::dispRexCrystal(GfGameParty::getHandleDriverByBdatID(DRIVER_UNKNOWN_1), unknown1bc);
  }
  bool isDispHomuraCrystal = unknown1bd;
  unknown1bd = !(GfGameUtil::isDispHomuraCrystal() || scenarioFlag == 0);
  if (unknown1bd != isDispHomuraCrystal) {
    GfGameUtil::dispHomuraCrystal(GfGameParty::getHandleBladeByBdatID(BLADE_HOMURA), unknown1bd);
  }
  switch (scenarioFlag) {
  case SCENARIO_FLAG_UNKNOWN_2005: {
    GfDataBlade::setActivateDriver(BLADE_BYAKKO, -1, DRIVER_UNKNOWN_2, 0);
    int bladeSet = GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_2, BLADE_BYAKKO);
    DataParamAcc paramAcc(OBJECT_TYPE_PC, DRIVER_UNKNOWN_2, GimmickType());
    paramAcc.setBladeSet(bladeSet);
    break;
  }
  case SCENARIO_FLAG_UNKNOWN_2042: {
    int bladeSet = GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_2, BLADE_BYAKKO);
    DataParamAcc paramAcc(OBJECT_TYPE_PC, DRIVER_UNKNOWN_2, GimmickType());
    paramAcc.setBladeSet(bladeSet);
    break;
  }
  }
  if ((scenarioFlag > SCENARIO_FLAG_UNKNOWN_7024) != (oldScenarioFlag > SCENARIO_FLAG_UNKNOWN_7024)) {
    GfGameUtil::setSaikaLensOff();
  }
  switch (scenarioFlag) {
  case SCENARIO_FLAG_UNKNOWN_4009:
    if (GfDataMercenaries::getLevel() == 0) {
      GfDataMercenaries::setLevel(1);
    }
    break;
  case SCENARIO_FLAG_UNKNOWN_8037:
    GfDataDevelop::setPoint(NATION_UNKNOWN_5, GfDataDevelop::getPoint(NATION_UNKNOWN_6) + GfDataDevelop::getPoint(NATION_UNKNOWN_5));
    break;
  }
  if (scenarioFlag == SCENARIO_FLAG_UNKNOWN_1001 && oldScenarioFlag == 0) {
    GfGameSave::makeNewGameSaveData();
  }
  if (GfGameManager::isClearGame()) {
    if (scenarioFlag == SCENARIO_FLAG_UNKNOWN_1031) {
      unknown124 *dataParty = GfDataParty::getSDataParty();
      if (dataParty->unknown4e[0] != 0) {
        GfDataBlade::setActivateDriver(dataParty->unknown4e[0], -1, DRIVER_UNKNOWN_1, 0);
      }
      if (dataParty->unknown4e[1] != 0) {
        GfDataBlade::setActivateDriver(dataParty->unknown4e[1], -1, DRIVER_UNKNOWN_1, 0);
      }
      for (u32 index = 0; index < BLADE_UNKNOWN_422; index++) {
        u32 blade = GfDataBlade::getBladeID(index);
        if (blade != 0 && GfDataBlade::isUnselect(blade)) {
          GfDataBlade::setUnselect(blade, false);
        }
      }
    }
  }
}

void GfGameScene::updateSepia(const fw::UpdateInfo &) {
  if (unknown66c != 0) {
    if (fw::EffectManager::get() == nullptr || !fw::EffectManager::get()->isExist(unknown66c)) {
      unknown66c = 0;
    }
  }

  bool isExist = unknown66c != 0;
  u32 map = GfGameManager::getMapID();
  bool isMap = map == MAP_UNKNOWN_7 || map == MAP_UNKNOWN_17 || map == MAP_UNKNOWN_19;
  bool isNotEvent = !GfGameManager::isPlayEvent();
  u16 flag = GfDataUtil::getScenarioFlag();
  bool isScenario = flag == SCENARIO_FLAG_UNKNOWN_10012 || flag == SCENARIO_FLAG_UNKNOWN_10014 || flag == SCENARIO_FLAG_UNKNOWN_10017;
  bool isSepia = isMap && isScenario && isNotEvent;
  if (isSepia && !isExist) {
    createSepiaFilter();
  } else if (!isSepia && isExist) {
    destroySepiaFilter();
  }
}

void GfGameScene::update(const fw::UpdateInfo &info) {
  updatePartyBattle(info);
  updateMaskMainMenu(info);
  updateStartGame(info);
  unknown628.update(info);
  unknown638.update(info);
  updateAfterEventCount(info);
  updateControlFreeEvent(info);
  updatePartyInfo(info);
  if (GfTrinityAttack::get() != nullptr) {
    GfTrinityAttack::get()->update(info);
  }
  if (GfSlowAttack::get() != nullptr) {
    GfSlowAttack::get()->update(info);
  }
  updateBladeChangeForBattle(info);
  updateBladeChangeInField(info);
  for (u32 partyId = 0; partyId < 3; partyId++) {
    for (int i = 0; i < 3; i++) {
      GfObjAcc blade(GfGameParty::getHandleBlade(partyId, i));
      if (!blade.isValid()) {
        continue;
      }
      GfObjSetupBlade *setup = GfObjUtil::getObjSetup<GfObjSetupBlade>(blade.getHandle());
      if (setup == nullptr) {
        continue;
      }
      bool useModel = GfGameUtil::isCondBladeModel(blade.getBladeId());
      if (useModel == (setup->unknown71 != 0)) {
        continue;
      }
      if (blade.getHandle() == GfGameParty::getHandleBlade(partyId, -1)) {
        if (!GfGameManager::isEnableHoodHomuraScenes()) {
          continue;
        }
        // The scene pointer is tested but not passed in x0 (0x710033b048 to 0x710033b050): isNeedFieldBladeChange does not read this.
        if (GfGameScene::get() != nullptr && GfGameScene::get()->isNeedFieldBladeChange(partyId)) {
          continue;
        }
      }
      setup->unknown71 = useModel;
      GfObjUtil::rebuild(blade.getHandle());
      setup->unknown50 = 1.0f;
      setup->unknown60 = true;
      setup->unknown64 = VFACC_UNKNOWN_FFFFFFFF;
    }
  }
  updateColiPrio(info);
  updateAutoHeal(info);
  updateMaxHp(info);
  {
    mm::mtl::FixedVector<u16, 16> drivers;
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_2, 0);
    for (u16 driver : drivers) {
      if (!GfGameManager::isEvent(false) && !GfGameManager::isTalking() && !GfGameManager::isMapjump() && !GfGameManager::isStartGame()) {
        for (u32 slot = 0; slot < 3; slot++) {
          GfPouchUtil::updatePouch(driver, slot, GfPouchUtil::getPouch(driver, slot), info);
        }
      }
    }
  }
  updateListeningPoint(info);
  updateLog(info);
  updateQuestTaskLog(info);
  updateForceBattle(info);
  updateMoveAchievement(info);
  updateEventBgm(info);
  updateAutoFlag(info);
  updateHikariLv4Room(info);
  updateBattleMomuri(info);
  updatePartyObjFlag(info);
  updateStopEnemyAttackForEvent(info);
  updatePlayerStopFlag(info);
  updateCrystalPopup(info);
  updateEnableSavePos(info);
  updateExtraControlForHanaJS(info);
  updatePartyMover(info);
  updateRideRequest(info);
  updateSepia(info);
  updateEnemySaveHp(info);
}

} // namespace gf
