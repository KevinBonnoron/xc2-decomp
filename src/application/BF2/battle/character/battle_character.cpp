#include "battle/character/battle_character.h"

#include <algorithm>
#include <float.h>
#include <iterator>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <utility>

#include "anm/anm_asm_listener.h"
#include "anm/anm_qs_transform.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/button_challenge.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/effect/effect_manager_battle.h"
#include "battle/group_data.h"
#include "battle/hate_ring_manager.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/coli/coli_object.h"
#include "framework/effect/effect_manager.h"
#include "framework/effect/effect_point.h"
#include "framework/memory/framework_memory.h"
#include "framework/message/message_manager.h"
#include "framework/navi/navi_manager.h"
#include "framework/primitive.h"
#include "framework/reference_frame.h"
#include "fw/fw_camera.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_pad.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/camera/gimmick/gf_camera_gimmick.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_en_book.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_time.h"
#include "gf/field/gf_fobj_dropitem.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_inside_battle_lock.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task.h"
#include "gf/game/smn_enemy/gf_smn_enemy.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/object/gf_menu_obj_battle_telop.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_damage_value.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_com_property_enemy.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/gf_com_dynamics.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_obj.h"
#include "gf/util/gf_item_util.h"
#include "gf/util/gf_util.h"
#include "ml/dev_pad.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_line.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"
#include "mm_mtl/vector.h"
#include "navi/nvmsh_ac_obj.h"

namespace btl {

constexpr int ALPHA_RATE_NUM = 7;
constexpr int BLADE_BDAT_ID_UNKNOWN_3EB = 0x3eb;
constexpr s16 COLLISION_PRIORITY_UNKNOWN_8AD0 = -30000;
constexpr f32 PAUSE_DT = 0.000001f;
constexpr f32 NORMALIZE_LENGTH_MIN = 0.000001f;
constexpr int ALPHA_WEAPON_FIRST = 12;
constexpr int ALPHA_WEAPON_LAST = 16;
constexpr int ALPHA_PROC_WEAPON = 6;
constexpr int ALPHA_PROC_LAST = 11;
constexpr int ALPHA_PROC_UNKNOWN_17 = 17;
constexpr int SE_HIT_ATTRIBUTE = 9;
constexpr int SE_ATTRIBUTE_NONE = 9;
constexpr int SE_HIT_BULLET = 17;
constexpr int SLOT_ALL = -17;
constexpr f32 DELAY_VOICE_TIME_SCALE = 4096.0f;
constexpr int BUFF_EFFECT_UNKNOWN_7 = 7;
constexpr int ENHANCE_GUARD_REFLECT_UNKNOWN_101 = 101;
constexpr int KAKUSEI_BDAT_ID_UNKNOWN_3EA = 0x3ea;
constexpr int KAKUSEI_BDAT_ID_UNKNOWN_3EB = 0x3eb;
constexpr int KAKUSEI_BDAT_ID_UNKNOWN_1032 = 1032;
constexpr int ACTION_FLAGS_SLIDE = 0x3c000;
constexpr int ACTION_FLAGS_UNKNOWN_3F020 = 0x3f020; // Inferred role: actions without fly height; original name unknown.
constexpr int ENHANCE_CRITICAL_DAMAGE_UNKNOWN_46 = 46;
constexpr int ENHANCE_MOVE_SPEED_UNKNOWN_347 = 347; // Inferred role: movement speed rate; original name unknown.
constexpr int ANIM_SPECIAL_PROC_TYPE_UNKNOWN_1 = 1;
constexpr int ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2 = 2;
constexpr f32 LAND_HEIGHT_NONE = -2999.0f;
constexpr int BUFF_EFFECT_TARGET_LOCK = 8;
constexpr int COMMAND_NUM = 10;
constexpr u16 ACTION_PHASE_BLADE_ARTS_MOVE = 8;
constexpr u16 ACTION_PHASE_UNKNOWN_3 = 3;
constexpr u16 ACTION_PHASE_BLADE_CHANGE_RETURN = 6;
constexpr int AI_STATE_ACTIVE = 1;
constexpr f32 AI_SCOUT_TIME = 10.0f;
constexpr u32 BLADE_CHANGE_ACTIONS = 0xd2;
constexpr int BLADE_SUPPORT_CONDITION_HATE_ELSE = 8;
constexpr int SP_ATTACK_SLOT = 15;
constexpr int SUPPORT_ID_UNKNOWN_11 = 11;
constexpr int CONDITION_UNKNOWN_F = 15;
constexpr int KIZUNA_STAGE_MAX = 6;
constexpr int RIM_BLOOM_ID_UNKNOWN_9 = 9; // Inferred role: no rim bloom; original name unknown.
constexpr int RIM_BLOOM_ID_UNKNOWN_23 = 23;
constexpr int RIM_BLOOM_ID_UNKNOWN_30 = 30;

BattleCharacter::BattleCharacter()
    : unknown118(gf::unknown020), unknown120(gf::unknown020), unknown128(gf::unknown020), unknown168(nullptr), unknown170(nullptr), unknowncd0(0.0f), unknowndb4(-1), unknowndb5(0), unknowndc0_0(0),
      unknownf5c(0), unknownf6a(-1), unknownf78_0(0), unknownf7d(-1), unknownf7e(-1), unknownf7f(-1), unknownf8c_1(false), unknownf8c_3(false), unknownf90_4(true), unknownf90_5(false),
      unknownf92_2(false), unknownf93_6(false), unknownf93_7(false), unknownf94_0(false), unknownf94_6(false), unknownf94_7(false), unknown107c(ACTION_ID_UNKNOWN_0) {
  unknown013();
  unknown017();
  unknown10c9_4 = false;
  unknown10d4 = -1.0f;
  unknown10db = 0;
  unknown112c = 0;
  unknown016();
  if (fw::NaviManager::get() != nullptr) {
    unknown170 = fw::NaviManager::get()->createObject();
  }
  for (u32 &effect : unknown130) {
    effect = 0;
  }
  for (f32 &rate : unknownf2c) {
    rate = 1.0f;
  }
  ResetCustomVoiceData();
}

BattleCharacter::~BattleCharacter() {
  for (int i = 0; i < EFFECT_ID_NUM; i++) {
    DeleteEffect(i, -1);
  }
  if (unknown170 != nullptr) {
    if (fw::NaviManager::get() != nullptr) {
      fw::NaviManager::get()->releaseObject(unknown170);
    }
    unknown170 = nullptr;
    unknownf8c_5 = false;
  }
}

void BattleCharacter::ResetHateRingData() {
  if (!m_player && unknown118 != gf::unknown020 && unknownf7d >= 0) {
    HateRingManager::get()->SetData(unknownf7d, unknown118, -1);
  }
}

void BattleCharacter::ResetDelayVoice() { unknowndd0.unknown00 = -1; }

void BattleCharacter::ResetCustomVoiceData() {
  unknownf5c = 0;
  unknownf60 = 0;
  for (int i = 0; i < 3; i++) {
    unknownf64[i].unknown00 = 0;
    unknownf64[i].unknown01 = 0;
  }
}

void BattleCharacter::SetupCustomVoiceData() {
  ResetCustomVoiceData();
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || !parameter->m_invalidTarget) {
    return;
  }
  gf::DataParamAcc acc(unknown118);
  int personality = acc.getPersonality();
  if (personality > 0) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_PERSONALITY);
    mm::mtl::FixStr<32> name;
    for (int i = 0; i < 3; i++) {
      u32 voice = Bdat::getValCheck(bdat, name.format("Custom%02d", i + 1).c_str(), personality, 1) & 0xff;
      unknownf64[i].unknown00 = voice;
      unknownf64[i].unknown01 = Bdat::getValCheck(bdat, name.format("CustomParam%02d", i + 1).c_str(), personality, 1);
      unknownf5c |= 1 << voice;
    }
  }
}

const CharacterParameter *BattleCharacter::GetCharacterParameterConst(bool) const {
  if (unknown168 == nullptr) {
    if (unknownf6a >= 0) {
      unknown168 = DataManager::get()->GetCharacterParameterConst(unknownf6a);
    }
  }
  return unknown168;
}

bool BattleCharacter::IsControlCharacter() const {
  if (!unknownf8c_1) {
    bool isControl = false;
    if (m_player) {
      gf::GF_OBJ_HANDLE *control = Utility::GetControlCharacterHandle();
      isControl = unknown118 == control;
    }
    unknownf8c_0 = isControl;
    unknownf8c_1 = true;
    return isControl;
  }
  return unknownf8c_0;
}

bool BattleCharacter::GetTargetPosDirection(const mm::Vec3 &position, mm::Vec3 &direction, bool isXZ, bool isNavi) const {
  if (isNavi) {
    unknown80 = position;
    unknownf8c_4 = true;
  }
  navi::NvmshAcObj *naviObject = unknown170;
  if (isNavi && naviObject != nullptr && (naviObject->unknown10 & 2) != 0 && naviObject->unknown08 == 1) {
    direction = naviObject->getMoveVec();
    if (isXZ) {
      Misc::NormalizeXZ(direction);
    }
    unknownf8c_5 = false;
  } else {
    unknownf8c_5 = isNavi;
    bool isFound = isXZ ? Misc::CalcDirectionXZ(unknown10, position, direction) : Misc::CalcDirection(unknown10, position, direction);
    if (!isFound) {
      return false;
    }
    if (!isNavi) {
      return true;
    }
  }

  if (IsControlCharacter() || unknownf8f_7 || unknownf90_3) {
    return true;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return true;
  }
  f32 radius = parameter->unknown2c * 0.5f;
  int num = mm::clamp(static_cast<int>(radius * 0.4f), 1, 4);
  const mm::Vec3 start = unknown10;
  mm::Vec3 ground = start;
  f32 step = radius / num;
  f32 distance = step;
  for (int i = 0; i < num; i++) {
    mm::Vec3 pos = direction * distance;
    pos += start;
    f32 landHeight = GetPosLandHeight(pos, distance + 1.0f, -1.0f);
    if (landHeight > ground.y && atanf((landHeight - ground.y) / step) >= 44.9f * mm::DEG_TO_RAD) {
      return false;
    }
    ground.y = landHeight;
    distance += step;
  }
  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: gives the parameter of the character of the same side which shows the kizuna line; false when there is no other character or no parameter. Its user is
// BattleCharacter::IsDead (0x7100021aac). Forms tried: written in IsDead (10 wrong targets), a static function (the handle is read before the list is cleared, 2 rows),
// about 60 forms of the result, of the search and of the function around it.
inline bool BattleCharacter::findKizunaLineParameter(const CharacterParameter *&parameter) const {
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
  if (list.empty()) {
    return false;
  }
  parameter = nullptr;
  CharacterManager *characterManager = CharacterManager::get();
  for (u8 id : list) {
    const BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (character->unknownf92_5) {
      parameter = character->GetCharacterParameterConst(true);
      break;
    }
  }
  return parameter != nullptr;
}

bool BattleCharacter::IsDead(u32 flags) const {
  if (!(flags & DEAD_CHECK_IGNORE_CHAIN_ATTACK) && ChainAttackManager::get()->IsProc(true) && !ChainAttackManager::get()->IsResult() && ChainAttackManager::get()->unknown08 == unknown118) {
    return false;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr) {
    if (m_battle) {
      if ((unknown1106_7 && IsEnemy()) || unknownf8f_0 || unknownf8f_2 || unknownf8f_4 || unknownf93_2) {
        return true;
      }
      if (unknownf85 != 0) {
        return false;
      }
    }
    if (parameter->m_invalidTarget) {
      if (parameter->unknown5df_6 || BladeChangeManager::get()->IsRegister(unknown118)) {
        return false;
      }
      const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (buddy == nullptr || buddy->IsDead(0)) {
        return true;
      }
    } else {
      if (parameter->IsInvalidTarget() && !findKizunaLineParameter(parameter)) {
        return true;
      }
      u32 hp = parameter->GetHP();
      u32 limit = 0;
      if (!(flags & 1) && parameter->unknown5a4 != 0) {
        limit = static_cast<u32>(parameter->GetMaxHP() * (parameter->unknown5a4 * 0.01f));
      }
      if (hp <= limit) {
        return true;
      }
    }
    return false;
  }
  return true;
}

bool BattleCharacter::IsControlCharacterGroup() const {
  if (unknownf8c_3) {
    return unknownf8c_2;
  }

  bool isGroup = false;
  if (IsControlCharacter()) {
    isGroup = true;
  } else {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    int party = parameter != nullptr ? parameter->unknown1c : -1;
    if (party >= 0) {
      gf::GF_OBJ_HANDLE *controlHandle = Utility::GetControlCharacterHandle();
      const BattleCharacter *control = CharacterManager::get()->GetCharacterConst(controlHandle);
      if (control != nullptr) {
        const CharacterParameter *controlParameter = control->GetCharacterParameterConst(true);
        isGroup = controlParameter != nullptr && party == controlParameter->unknown1c;
      }
    }
  }
  unknownf8c_2 = isGroup;
  unknownf8c_3 = true;
  return isGroup;
}

void BattleCharacter::SetCollisionPriority(int priority) {
  if (priority < 0) {
    return;
  }

  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown118);
  gf::GfComCollider *collider = obj->getComponent<gf::GfComCollider>();
  if (collider != nullptr) {
    fw::ColiObject *coli = collider->unknown18[0];
    if (coli != nullptr) {
      s16 oldPriority = coli->getPriority();
      coli->setPriority(priority);
      if (unknownf6c == COLLISION_PRIORITY_UNKNOWN_8AD0) {
        unknownf6c = oldPriority;
      }
    }
  }
  int oldObjectPriority = obj->unknown100->unknownb0;
  obj->unknown100->unknownb0 = priority;
  if (unknownf6e == COLLISION_PRIORITY_UNKNOWN_8AD0) {
    unknownf6e = oldObjectPriority;
  }
}

void BattleCharacter::ResetCollisionPriority() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown118);
  if (unknownf6c != COLLISION_PRIORITY_UNKNOWN_8AD0) {
    gf::GfComCollider *collider = obj->getComponent<gf::GfComCollider>();
    if (collider != nullptr) {
      fw::ColiObject *coli = collider->unknown18[0];
      if (coli != nullptr) {
        coli->setPriority(unknownf6c);
      }
    }
    unknownf6c = COLLISION_PRIORITY_UNKNOWN_8AD0;
  }
  if (unknownf6e != COLLISION_PRIORITY_UNKNOWN_8AD0) {
    obj->unknown100->unknownb0 = unknownf6e;
    unknownf6e = COLLISION_PRIORITY_UNKNOWN_8AD0;
  }
}

void BattleCharacter::SetChrCollisionFlag(bool isEnable) {
  if (unknownf90_4 != isEnable) {
    unknownf90_4 = isEnable;
    unknownf90_5 = true;
    WriteBackChrCollisionFlag();
  }
}

void BattleCharacter::WriteBackChrCollisionFlag() {
  if (!unknownf90_5) {
    return;
  }

  gf::GfComCollider *collider = gf::GfObjUtil::getObj(unknown118)->getComponent<gf::GfComCollider>();
  if (collider == nullptr) {
    return;
  }

  fw::ColiObject *coli = collider->unknown18[0];
  if (coli == nullptr) {
    return;
  }

  if (!unknownf90_4) {
    coli->clearState(fw::COLI_STATE_UNKNOWN_1);
  } else {
    if (IsDead(0)) {
      return;
    }
    coli->setState(fw::COLI_STATE_UNKNOWN_1);
  }
  unknownf90_5 = false;
}

void BattleCharacter::SetWeaponType(int weaponType) {
  unknownf7f = weaponType;
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    comAsm->setVariable("V_weaponselect", static_cast<int>(gf::GfDataWeapon::getAsmWeaponType(unknownf7f)));
  }
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_ITM_PC_WPN_TYPE);
  unknownf8b_0 = Bdat::getValCheck(bdat, "VoiceType", weaponType, 1);
}

bool BattleCharacter::IsOnSlide() const {
  if (!m_player) {
    return false;
  }

  return GetObject()->getComponent<gf::GfComPropertyPc>()->unknown110.unknown110_7;
}

void BattleCharacter::TurnObject(gf::GF_OBJ_HANDLE *handle, bool a, bool b) {
  if (handle == gf::unknown020) {
    handle = unknown120;
  }

  mm::Vec3 position;
  if (Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
    mm::Vec3 direction;
    unknownf8c_5 = false;
    if (Misc::CalcDirectionXZ(unknown10, position, direction)) {
      TurnDirection(direction, a, b);
    }
  }
}

void BattleCharacter::TurnTarget(bool isSecond, bool a, bool b) {
  gf::GF_OBJ_HANDLE *target = isSecond ? unknown128 : unknown120;
  TurnObject(target, a, b);
}

void BattleCharacter::ModifyDirection() {
  if (unknowndb4 >= 0) {
    TurnProc();
    return;
  }

  if (!unknownf8f_5) {
    unknown60 = unknown50;
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      unknown90 = comAsm->getLocomotion().unknown10;
      unknownf91_5 = true;
    }
    return;
  }

  bool isEnd = true;
  f32 angle = Misc::CalcAngle(unknown50, unknown60, true);
  if (fabsf(angle) > 0.05f * mm::DEG_TO_RAD) {
    f32 turn;
    if (!unknownf8f_6) {
      turn = mm::clamp(fabsf(angle) * (1.0f / 3.0f), unknownd84, unknownd88);
      isEnd = false;
    } else {
      turn = fabsf(angle);
      isEnd = true;
    }
    turn *= GetSyncCount(true);
    turn = turn > fabsf(angle) ? fabsf(angle) : turn;
    unknownd94 = angle < 0.0f ? -turn : turn;
  }
  unknownf8f_5 = !isEnd;
  unknownf8f_6 = false;
}

bool BattleCharacter::AI_Warp(ACTION_ID action) {
  if (IsControlCharacter()) {
    return false;
  }

  mm::Vec3 position;
  bool isDirect;
  if (!CheckWarp(action, position, isDirect)) {
    unknown11de = 0;
    return false;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    unknown11de++;
    if (unknown11de < 5) {
      return false;
    }
    unknown11de = 0;
  }
  SetWarp(position, isDirect, 2.0f);
  return true;
}

void BattleCharacter::ActionRun() {
  if (unknown107e == 0) {
    if (!unknownf8f_7 && (!m_player || !IsControlCharacter())) {
      unknownf8e_2 = true;
    }
    unknown107e = 1;
  }
  unknown1080 = 0;
}

void BattleCharacter::LockTarget() {
  if (IsControlCharacter()) {
    BattleGlobal::get()->unknown65de_6 = true;
  }
}

void BattleCharacter::ActionCommandEndBladeArts() {
  if (unknown107e == ACTION_PHASE_BLADE_ARTS_MOVE && unknownb0.unknown003() && unknownf7c != 1 && unknownf7c != 0x15) {
    SetAnimation(static_cast<ANIM_ID>(1), true, 0, 0, true, true);
    unknown066(false, false);
  }
}

void BattleCharacter::SetExitBattle(bool a, bool b) {
  unknownf8e_5 = a;
  unknownf8e_6 = b;
  if (b && IsControlCharacter()) {
    BattleGlobal::get()->unknown65e0_7 = true;
  }
}

bool BattleCharacter::IsInputButtonDirect(gf::pc::InputID input) const {
  if (!m_player) {
    return false;
  }

  gf::GF_OBJ_HANDLE *handle = ChainAttackManager::get()->IsProc(false) ? Utility::GetLeader() : unknown118;
  return gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComPropertyPc>()->unknown60.unknown08.test(input);
}

bool BattleCharacter::IsBanOperate() const {
  if (unknownf8e_4) {
    return true;
  }
  if (unknownf82 != 0 && !ChainAttackManager::get()->IsSelectAction()) {
    return true;
  }
  if (BattleGlobal::get()->unknown5b38.get() != nullptr || BattleGlobal::get()->unknown65df_0 || BattleGlobal::get()->unknown5af0.unknown5b00.get() != nullptr) {
    return true;
  }
  if (SpAttackManager::get()->unknown08.get() != nullptr || UIManager::get()->unknown45_1) {
    return true;
  }
  return false;
}

bool BattleCharacter::IsInputButton(gf::pc::InputID input) const {
  if (!IsControlCharacter() || !BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }

  bool isEnable = !IsBanOperate();
  if (((input & ~1) == gf::pc::INPUT_ID_UNKNOWN_14 || isEnable) && (!ChainAttackManager::get()->IsProc(false) || ChainAttackManager::get()->IsSelectAction())) {
    return IsInputButtonDirect(input);
  }
  return false;
}

bool BattleCharacter::IsInputStick(mm::Vec3 *stick, bool isCamera) const {
  if (IsBanOperate() || !IsControlCharacter() || !m_player) {
    return false;
  }

  gf::GfComPropertyPc *property = GetObject()->getComponent<gf::GfComPropertyPc>();
  if (!property->existInputXY()) {
    return false;
  }
  if (stick == nullptr) {
    return true;
  }

  f32 x = property->unknown60.unknown00;
  f32 y = property->unknown60.unknown04;
  mm::Vec3 input;
  if (isCamera) {
    input = property->unknown2b0 * y + property->unknown2d0 * x;
    if (input.unknown003()) {
      input = property->unknown1e0;
    }
  } else {
    input = mm::Vec3(x, y, 0.0f);
  }
  *stick = input;
  return true;
}

void BattleCharacter::SetWarpPostureByDir(const mm::Vec3 &direction) {
  mm::unknown005(unknowna0, mm::Vec3::unitZ, direction);
  unknownf8d_7 = true;
}

void BattleCharacter::NotifyBuddyWarp() {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    unknownf8e_0 = true;
  }
}

void BattleCharacter::SetPosition(const mm::Vec3 &position, bool isDirect) {
  unknown20 = position;
  unknownf8d_5 = true;
  unknownf8d_6 = isDirect;
  unknown050();
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr) {
    gf::GF_OBJ_HANDLE *buddyHandle = parameter->unknown10;
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(buddyHandle);
    if (buddy != nullptr) {
      buddy->NotifyBuddyWarp();
    }
  }
}

void BattleCharacter::StopEnd() {
  unknownccc = 0.0f;
  unknownf93_6 = false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: copies a velocity, x and y read before the first store. Its user is BattleCharacter::ResetWarp (0x710001f6b0). Forms tried without it: the assignment written
// in the function or through unknown050() (Vec3, Vec3NA, component by component, memcpy, temporaries and references, every order of the statements around it, about 6000
// forms), and this body inside unknown050(), which breaks NotifyBattleStart.
static inline void copyVelocity(mm::Vec3 &out, const mm::Vec3 &velocity) {
  f32 x = velocity.x;
  f32 y = velocity.y;
  out.x = x;
  out.y = y;
  out.z = velocity.z;
}

void BattleCharacter::ResetWarp() {
  copyVelocity(unknownd0, mm::Vec3::zero);
  unknowne0 = 1.0f;
  unknowne4 = 1.0f;
  unknownb0 = mm::Vec3::zero;
  unknownf8d_5 = false;
  unknownf8d_6 = false;
  unknownf8d_7 = false;
  unknown11d0 = 0;
  unknown11dc = 0;
  unknownf8e_0 = false;
  unknown11e3_6 = false;
}

bool BattleCharacter::StartBackHome() {
  unknownf8f_1 = true;
  return true;
}

void BattleCharacter::SetUpperCollisionPriority(int priority) {
  int value = priority + 0x50;
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->unknown1c >= 0) {
    value = value - parameter->unknown1c * 2 + parameter->m_invalidTarget;
  }
  SetCollisionPriority(value);
}

bool BattleCharacter::IsPlayer() const { return m_player; }

bool BattleCharacter::IsBlade() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && parameter->m_invalidTarget;
}

gf::GfObj *BattleCharacter::GetObject() const { return gf::GfObjUtil::getObj(unknown118); }

bool BattleCharacter::IsEnemy() const { return !m_player; }

bool BattleCharacter::IsDriver() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && !parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020;
}

CharacterParameter *BattleCharacter::GetCharacterParameter(bool isBattle) { return const_cast<CharacterParameter *>(GetCharacterParameterConst(isBattle)); }

gf::GF_OBJ_HANDLE *BattleCharacter::GetControlCharacterHandle() const { return Utility::GetControlCharacterHandle(); }

gf::GfObj *BattleCharacter::GetObject(gf::GF_OBJ_HANDLE *handle) const { return gf::GfObjUtil::getObj(handle); }

bool BattleCharacter::IsBattle() const { return m_battle; }

void BattleCharacter::ResetAnimationMoveDistance() {
  for (int i = 0; i < 20; i++) {
    unknownce4[i].unknown00 = ANIMATION_INVALID;
  }
}

// Inferred role: stops the alpha proc and forgets its rates; original name unknown.
static inline void unknown036(BattleCharacter::ALPHA_PROC_DATA &data) {
  data.unknown10 = 0.0f;
  data.unknown0c = 0.0f;
  data.unknown04 = -1.0f;
  data.unknown08 = -1.0f;
  data.unknown00 = -1.0f;
}

void BattleCharacter::ResetAlphaAnimation() {
  for (int i = 0; i < 17; i++) {
    unknown036(unknowndd8[i]);
  }
}

void BattleCharacter::InitializeEnhanceProcData(bool isFinalizeArtsEffect) {
  for (f32 &timer : unknown1108) {
    timer = 0.0f;
  }
  if (isFinalizeArtsEffect) {
    FinalizeArtsEffect(true);
  }
}

void BattleCharacter::DeleteKizunaAuraEffect() {
  if (unknown130[EFFECT_ID_KIZUNA_AURA] != 0) {
    if (gf::GfGameManager::isPlayEvent()) {
      fw::EffectManager::get()->remove(unknown130[EFFECT_ID_KIZUNA_AURA]);
    } else {
      fw::EffectManager::get()->dead(unknown130[EFFECT_ID_KIZUNA_AURA]);
    }
    unknown130[EFFECT_ID_KIZUNA_AURA] = 0;
  }
}

void BattleCharacter::DeleteKizunaLinkEffect() {
  if (unknown130[EFFECT_ID_KIZUNA_LINK] != 0) {
    fw::EffectManager::get()->destroyKizunaLine(unknown130[EFFECT_ID_KIZUNA_LINK]);
    unknown130[EFFECT_ID_KIZUNA_LINK] = 0;
    PlaySE(BTL_SE_HIT, 0x25, nullptr, true);
  }
  unknownf7a &= 0xfffe;
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->unknownf7a &= 0xfffe;
  }
}

void BattleCharacter::DeleteEffect(int effect, int fadeFrame) {
  if (effect == EFFECT_ID_KIZUNA_LINK) {
    DeleteKizunaLinkEffect();
    return;
  }
  if (unknown130[effect] != 0) {
    if (gf::GfGameManager::isPlayEvent()) {
      fadeFrame = -1;
    }
    fw::EffectManager *manager = fw::EffectManager::get();
    switch (fadeFrame) {
    case -1:
      manager->remove(unknown130[effect]);
      break;
    case 0:
      manager->dead(unknown130[effect]);
      break;
    default:
      manager->fadeOutDead(unknown130[effect], fadeFrame);
      break;
    }
    unknown130[effect] = 0;
  }
}

int BattleCharacter::GetBuffEffectIndex(int buff) const {
  if (Utility::IsBladeArtsBuff(buff)) {
    return IsBlade() ? -1 : 7;
  }
  switch (buff) {
  case 0xb:
    return IsBlade() ? -1 : 8;
  case 0xc:
    return IsBlade() ? -1 : 9;
  case 0xd:
    return IsBlade() ? -1 : 10;
  case 0xe:
    return IsBlade() ? 10 : -1;
  case 0xf:
    return IsBlade() ? -1 : 11;
  case 0x10:
    return IsBlade() ? -1 : 12;
  case 0x11:
    return IsBlade() ? -1 : 7;
  default:
    return -1;
  }
}

void BattleCharacter::StopStart(f32 time, bool isSyncBuddy) {
  unknown001(time);
  if (!isSyncBuddy) {
    return;
  }
  if (!SpAttackManager::get()->IsRegister(unknown118)) {
    return;
  }
  if (unknown107c == 10) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return;
    }
    gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(handle);
    if (buddy != nullptr) {
      buddy->unknown001(time);
    }
  }
}

bool BattleCharacter::CheckPowerCharge(u32 attack) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  if (!parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020 && parameter->IsBuff(3)) {
    f32 rate = parameter->GetBuffEffect(3) * 0.01f + 1.0f;
    BattleGlobal::get()->MulDamageRate(attack, rate, false);
    if (parameter->IsBuffInfinite(3)) {
      const_cast<CharacterParameter *>(parameter)->ClearBuff(3, false);
    }
    return true;
  }
  return false;
}

void BattleCharacter::AddTrust(u32 point, int level) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  int partyId = parameter->unknown1c;
  if (DataManager::get()->unknown001(partyId)) {
    const GROUP_BLADE_DATA *blade = &DataManager::get()->unknown10758[partyId].GetBladeDataConst(-1);
    u16 bladeId = blade->unknown24;
    if (static_cast<u32>(bladeId - 1001) < 1000) {
      if (level >= 0) {
        const CharacterParameter *levelParameter = GetCharacterParameterConst(true);
        if (levelParameter == nullptr) {
          return;
        }
        if (level < static_cast<int>(levelParameter->GetLevel()) - BtlSystemBalanceAccess::get()->unknownea) {
          return;
        }
      }
      gf::SCOM_ADD_TRUST::create(bladeId, point);
    }
  }
}

bool BattleCharacter::GetTargetDirection(mm::Vec3 &direction, bool flag1, bool flag2, gf::GF_OBJ_HANDLE *target) const {
  if (target == gf::unknown020) {
    target = unknown120;
  }
  mm::Vec3 position;
  bool result = false;
  if (Misc::GetObjectTransform(target, position, Misc::TRANS_TYPE_POSITION)) {
    result = GetTargetPosDirection(position, direction, flag1, flag2);
  }
  return result;
}

static const CharacterParameter *unknown002(const BattleCharacter *character) { // Inferred role: gets the cached parameter without checking the id; original function name unknown.
  if (character->unknown168 == nullptr) {
    character->unknown168 = DataManager::get()->GetCharacterParameterConst(character->unknownf6a);
  }
  return character->unknown168;
}

static const char *const unknown007[] = {"S", "M", "L", "LL"}; // Inferred role: size class names of the reaction bdat columns; original name unknown.

// Inferred role: rate of a reaction for the size class of the character; original name unknown.
static inline f32 unknown075(const BattleCharacter *character, int reaction, int level) {
  int sizeClass = unknown002(character)->unknown5a7Data.unknown5a8_0;
  if (sizeClass > 2) {
    sizeClass = 3;
  }
  mm::mtl::FixStr<32> name;
  name.format("PowLv%d_%s", level, unknown007[sizeClass]);
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_REACTION);
  u32 percent = static_cast<u16>(Bdat::getValCheck(bdat, name.c_str(), reaction, 2));
  f32 rate = 1.0f;
  if (percent != 0) {
    rate = percent * 0.01f;
  }
  return rate;
}

bool BattleCharacter::GetReactionBlowParam(int reaction, int level, f32 &horizontal, f32 &vertical) const {
  f32 rate = unknown075(this, reaction, level);
  bool result = true;
  switch (reaction) {
  case 1:
    horizontal = 0.3f;
    vertical = 0.59999996f;
    break;
  case 2:
    horizontal = 0.1f;
    vertical = 4.5f;
    break;
  case 4:
    horizontal = 0.0f;
    vertical = 1.05f;
    break;
  case 5:
    horizontal = 0.0f;
    vertical = 6.0f;
    break;
  case 6:
    horizontal = 0.0f;
    vertical = -9.0f;
    break;
  default:
    result = false;
    horizontal = 0.0f;
    vertical = 0.0f;
    break;
  }
  horizontal = rate * horizontal;
  vertical = rate * vertical;
  return result;
}

bool BattleCharacter::SetBlow(const mm::Vec3 &direction, f32 horizontalRate, f32 verticalRate, f32 time) {
  mm::Vec3 blow = direction;
  if (blow.y != 0.0f) {
    Misc::NormalizeXZ(blow);
  }
  blow.x = blow.x * horizontalRate;
  blow.z = blow.z * horizontalRate;
  bool isLand = false;
  if (verticalRate != 0.0f) {
    f32 landHeight = GetLandHeight();
    f32 rate;
    if (unknown10.y < landHeight + 2.7f) {
      rate = 1.0f;
    } else if (unknown10.y >= landHeight + 10.0f) {
      rate = 0.1f;
    } else {
      rate = ((10.0f - (unknown10.y - landHeight)) * 0.11986301f + 0.125f) * 0.9f;
    }
    blow.y = rate * verticalRate;
    if (blow.y < 0.0f) {
      isLand = unknownf90_1;
    }
  }
  if (blow.y > 0.0f) {
    if (unknownd0.y > blow.y) {
      blow.y = unknownd0.y;
    }
  } else if (unknownd0.y < blow.y) {
    blow.y = unknownd0.y;
  }
  unknownd0 = blow;
  f32 blowTime = 0.38f;
  if (0.0f <= time) {
    blowTime = time;
  }
  unknownd98 = blowTime;
  unknownf91_0 = false;
  if (isLand) {
    OnLandCallback(true, true);
  }
  if (blow.y > 0.0f) {
    f32 height = GetLandHeight() + BtlSystemBalanceAccess::get()->unknowna6 * 0.01f;
    if (height >= unknown110) {
      unknown110 = height;
      unknown114 = 3.0f;
    }
  }
  return true;
}

void BattleCharacter::WarpMirrorCopy() {
  gf::GF_OBJ_HANDLE *buddyHandle = unknown002(this)->unknown10;
  BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(buddyHandle);
  mm::Vec3 position;
  Misc::GetObjectTransform(buddyHandle, position, Misc::TRANS_TYPE_POSITION);
  SetPosition(position, true);
  SetWarpPostureByDir(buddy->unknown60);
}

// Inferred role: tests that the kizuna gauge of the group of the character is full; original name unknown.
static inline bool unknown040(const BattleCharacter *character) {
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  int partyId = parameter->unknown1c;
  if (!DataManager::get()->unknown001(partyId)) {
    return false;
  }
  return DataManager::get()->unknown10758[partyId].GetBladeDataConst(-1).GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX;
}

bool BattleCharacter::IsEnableRecastSpAttack() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || !parameter->m_invalidTarget) {
    return false;
  }

  const ARTS_SLOT_DATA *slot = &parameter->GetArtsPaletteDataConst(-1)->GetSlotDataConst(SP_ATTACK_SLOT, false);
  if (slot->unknown00_0 == 0) {
    return false;
  }

  const CharacterParameter *buddy = GetCharacterParameterConst(true);
  if (buddy == nullptr) {
    return false;
  }
  const int &partyId = buddy->unknown1c;
  if (slot->unknown03_7) {
    return false;
  }
  if (m_player && !IsControlCharacterGroup()) {
    return false;
  }
  if (BladeChangeManager::get()->IsRegister(unknown118)) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(true)) {
    return false;
  }

  if (unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EA) {
    if (!BattleGlobal::get()->unknown65df_1 && !IsControlCharacterGroup()) {
      return false;
    }
  }
  if (unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EB && !Utility::IsSatisfyCondition(CONDITION_UNKNOWN_F)) {
    return false;
  }

  if (!Utility::IsThirdCharacter(unknown118) && !unknown040(this)) {
    return false;
  }

  if (partyId >= 0 && DataManager::get()->unknown10758[partyId].unknown105_0) {
    return true;
  }
  return false;
}

void BattleCharacter::ArtsGravityProc(const ARTS_DATA &arts, int level) {
  if (arts.unknown20 == 0) {
    return;
  }

  unknownf92_1 = false;
  f32 frame = 0.0f;
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    frame = comAsm->getLocalTime(gf::ANIM_LAYER_UNKNOWN_0) * 30.0f;
  }
  u32 gravity = arts.unknown20;
  int endLevel = gravity >> 16 & 7;
  if (endLevel < level || (endLevel == level && frame >= static_cast<f32>(gravity >> 19))) {
    unknownf90_7 = true;
  } else {
    int startLevel = gravity & 7;
    if (level <= startLevel) {
      if (startLevel != level) {
        return;
      }
      if (!(frame >= static_cast<f32>(gravity >> 3 & 0x1fff))) {
        return;
      }
    }
    unknownf90_7 = false;
  }
}

// Inferred role: turns to the direction of a move command, then starts moving; original function name unknown.
static void unknown003(BattleCharacter *character, const ActionCommand *command) {
  mm::Vec3 direction;
  static_cast<const act_cmd::MOVE_DIR_RATE *>(command)->GetDirection(direction);
  character->TurnDirection(direction, false, true);
  character->SetAction(BattleCharacter::ACTION_ID_MOVE, false, false, 0, 0.0f);
}

// Inferred role: applies the movement speed rates of the character to a speed; original name unknown.
static inline f32 unknown047(BattleCharacter *character, f32 speed) {
  f32 result = speed * character->GetKizunaMoveSpeedRate();
  result *= character->SatisfyEnhanceCondition(ENHANCE_MOVE_SPEED_UNKNOWN_347, 0, 0.0f, nullptr, true) + 1.0f;
  return result;
}

// Inferred role: tests that the character is at least one meter above the land; original name unknown.
static inline bool unknown048(const BattleCharacter *character) {
  f32 landHeight = character->GetLandHeight();
  return character->unknown10.y - landHeight >= 1.0f;
}

// Inferred role: turns to the position of an object; original name unknown.
static inline void unknown049(BattleCharacter *character, gf::GF_OBJ_HANDLE *handle) {
  mm::Vec3 position;
  if (Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
    character->unknownf8c_5 = false;
    mm::Vec3 direction;
    if (Misc::CalcDirectionXZ(character->unknown10, position, direction)) {
      character->TurnDirection(direction, false, true);
    }
  }
}

// Inferred role: turns to the target position when allowed, then starts moving; original function name unknown.
static void unknown004(BattleCharacter *character, bool isTurnTarget) {
  if (isTurnTarget) {
    unknown049(character, character->unknown120);
  }
  character->SetAction(BattleCharacter::ACTION_ID_MOVE, false, false, 0, 0.0f);
}

void BattleCharacter::ActionCommandRun(const ActionCommand *command, ActionCommand::COMMAND_TYPE type) {
  unknown1080 = 1;
  if (unknowndb4 >= 0 || unknown10a0 >= 0) {
    return;
  }
  unknown1080 = 0;
  switch (type) {
  case ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE: {
    const act_cmd::MOVE_DIR_RATE *move = static_cast<const act_cmd::MOVE_DIR_RATE *>(command);
    mm::Vec3 direction;
    move->GetDirection(direction);
    f32 rate = move->GetRate();
    TurnDirection(direction, false, true);
    if (unknowndb4 < 0) {
      rate = unknown047(this, rate);
      if (m_player && !unknownf8f_7 && !unknownf90_1 && unknown048(this)) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
        unknown066(false, false);
        m_animationSpeed = 1.0f;
        rate *= 0.5f;
      } else {
        SetAnimation(move->IsFieldRun() ? ANIM_ID_C_MOVE : ANIM_ID_UNKNOWN_4, true, 0, 0, true, true);
        unknown066(false, false);
        m_animationSpeed = fmaxf(rate, 0.65f);
      }
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      f32 speed = rate * (move->IsFieldRun() ? parameter->unknown48 : parameter->unknown40);
      unknownb0.x = direction.x * speed;
      unknownb0.y = direction.y * speed;
      unknownb0.z = direction.z * speed;
    }
    unknown1080 = 1;
    break;
  }
  case ActionCommand::COMMAND_TYPE_BLADE_GUARD: {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter == nullptr) {
      return;
    }
    if (parameter->m_invalidTarget) {
      SetAction(ACTION_ID_UNKNOWN_12, false, false, 0, 0.0f);
    }
    break;
  }
  case ActionCommand::COMMAND_TYPE_MOVE_LOCK: {
    const act_cmd::MOVE_LOCK *move = static_cast<const act_cmd::MOVE_LOCK *>(command);
    f32 inputX;
    f32 inputY;
    move->GetInput(inputX, inputY);
    ANIM_ID anim;
    if (move->IsFieldRun()) {
      anim = ANIM_ID_C_MOVE;
    } else {
      anim = ANIM_ID_UNKNOWN_5;
      if (move->IsTurnTarget()) {
        anim = ANIM_ID_UNKNOWN_4;
        if (!(inputY > 0.0f)) {
          anim = fabsf(inputX) >= fabsf(inputY) ? ANIM_ID_UNKNOWN_4 : ANIM_ID_UNKNOWN_5;
        }
      }
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    f32 speed = unknown047(this, anim == ANIM_ID_C_MOVE ? parameter->unknown48 : anim == ANIM_ID_UNKNOWN_4 ? parameter->unknown40 : parameter->unknown44);
    if (move->IsTurnTarget()) {
      mm::Vec3 position;
      if (!Misc::GetObjectTransform(unknown120, position, Misc::TRANS_TYPE_POSITION)) {
        position = unknown60 * 5.0f;
        position += unknown10;
      }
      if (!move->IsSatellite()) {
        mm::Vec3 direction;
        Misc::CalcDirectionXZ(unknown10, position, direction);
        mm::Vec3 cross;
        Misc::GetCrossDirection(direction, cross, Misc::CROSS_MODE_LEFT);
        direction *= inputY;
        cross *= inputX;
        unknownb0 = direction + cross;
        unknownb0 *= speed;
      } else {
        f32 length = Misc::CalcLengthXZ(unknown10, position);
        f32 forward = speed * inputY;
        f32 side = fabsf(speed * inputX);
        f32 radius = length - forward;
        f32 angle = side / (radius * 6.2831855f) * 6.2831855f;
        mm::Vec3 direction;
        if (!Misc::CalcDirectionXZ(position, unknown10, direction)) {
          direction = mm::Vec3::unitZ;
        }
        mm::Vec3 cross;
        Misc::GetCrossDirection(direction, cross, inputX >= 0.0f ? Misc::CROSS_MODE_RIGHT : Misc::CROSS_MODE_LEFT);
        mm::Vec3 turned = direction;
        Misc::TurnDirectionAngle(turned, cross, angle, true);
        mm::Vec3 point = turned * radius + position;
        point.y = unknown10.y;
        unknownb0.x = point.x - unknown10.x;
        unknownb0.y = point.y - unknown10.y;
        unknownb0.z = point.z - unknown10.z;
      }
      if (anim == ANIM_ID_UNKNOWN_5) {
        unknown049(this, unknown120);
      } else {
        mm::Vec3 direction = unknownb0;
        Misc::NormalizeXZ(direction);
        TurnDirection(direction, false, true);
      }
    } else {
      unknownb0 = -unknown60;
      unknownb0 *= speed;
    }
    if (unknowndb4 < 0) {
      if (unknownf8f_7 || unknownf90_1 || !unknown048(this)) {
        int result = SetAnimation(anim, true, 0, 0, true, true);
        if (result == 1) {
          result = SetAnimation(ANIM_ID_UNKNOWN_4, true, 0, 0, true, true);
        }
        if (result != 2) {
          unknown066(false, false);
        }
        m_animationSpeed = fmaxf(Misc::CalcLengthXZ(mm::Vec3(inputX, 0.0f, inputY)), 0.65f);
      } else {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
        unknown066(false, false);
        m_animationSpeed = 1.0f;
        unknownb0.x *= 0.5f;
        unknownb0.z *= 0.5f;
      }
    } else {
      unknownb0 = mm::Vec3::zero;
    }
    unknown1080 = 1;
    break;
  }
  default:
    break;
  }
}

// Inferred role: gets the sound component of a character; original function name unknown.
static gf::GfComSound *unknown005(const BattleCharacter *character) { return gf::GfObjUtil::getObj(character->unknown118)->getComponent<gf::GfComSound>(); }

// Inferred role: makes the name of a battle sound effect; original function name unknown.
static mm::mtl::FixStr<32> unknown006(const char *tag, int number) {
  mm::mtl::FixStr<32> name;
  name.format("btl_%s_%03d", tag, number);
  return name;
}

void BattleCharacter::UpdateEffectPositionScale(int effect, const char *node, f32 scale) {
  if (unknown130[effect] == 0) {
    return;
  }

  fw::EffectManager *manager = fw::EffectManager::get();
  if (!manager->isExist(unknown130[effect])) {
    unknown130[effect] = 0;
    return;
  }

  mm::Vec3 position;
  if (node == reinterpret_cast<const char *>(-1)) {
    position = unknown10;
  } else {
    if (node == nullptr) {
      node = unknownc30.c_str();
    }
    if (!Misc::GetNodePosition(unknown118, node, position)) {
      position = unknown10;
      position.y += unknown002(this)->unknown38;
    }
  }
  if (scale <= 0.0f) {
    scale = unknown002(this)->unknown28;
  }
  mm::Vec3 scaleVector(scale, scale, scale);
  manager->setParam(unknown130[effect], position, scaleVector);
}

void BattleCharacter::CalcLocomotionMoveRate(f32 maxRate) {
  f32 length = GetAnimationMoveLength(0.0f, 1.0f, true);
  if (length <= 0.0f) {
    return;
  }
  mm::Vec3 position;
  gf::GF_OBJ_HANDLE *target = unknown128;
  if (GetObjectNearPosition(unknown118, target, position, nullptr, nullptr)) {
    f32 distance = Misc::CalcLengthXZ(unknown10, position);
    f32 rate = (distance - unknown002(this)->unknown2c) / length;
    unknowncdc = mm::clamp(rate, 0.15f, maxRate < 0.0f ? 1.0f : maxRate);
    unknownce0 = 1.0f;
  }
}

void BattleCharacter::DispEnhanceName(const CharacterParameter::ENHANCE_DATA &data) const {
  u8 name = data.unknown06;
  if (name != 0) {
    u32 flag = data.unknown07_0;
    f32 x = unknown10.x;
    f32 y = unknown10.y;
    f32 z = unknown10.z;
    y += unknown002(this)->unknown38;
    gf::GfMenuObjDamageBuff::OpenParam param;
    param.unknown00 = flag ^ 1;
    param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
    param.unknown18 = name;
    param.unknown20.x = x;
    param.unknown20.y = y;
    param.unknown20.z = z;
    gf::GfMenuObjDamageBuff::open(param);
  }
}

// Inferred role: rolls against a success rate; original name unknown.
static inline bool unknown056(const f32 &rate) { return ml::mtRandf1() <= rate; }

f32 BattleCharacter::SatisfyEnhanceCondition(int enhance, int value, f32 rate, void *argument, bool isDisp) {
  unknown1124.unknown001();
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return 0.0f;
  }
  if (IsDead(0) && !DataManager::IsValidDeadEnhance(enhance)) {
    return 0.0f;
  }
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr) {
    return 0.0f;
  }
  CharacterParameter::ENHANCE_DATA data;
  if (!parameter->GetEnhanceEffect(data, enhance)) {
    return 0.0f;
  }

  int specialType = 12;
  switch (enhance) {
  case 40:
  case 41:
  case 331: {
    if (argument == nullptr) {
      return 0.0f;
    }
    BattleCharacter *target = static_cast<BattleCharacter *>(argument);
    u32 stat = enhance == 41 ? parameter->GetSTR() : parameter->GetEtherPower();
    u32 amount = mm::max(1u, static_cast<u32>(stat * data.unknown00));
    DIRECT_DAMAGE_DATA damage;
    damage.unknown10 = 0;
    damage.unknown12 = 0;
    damage.unknown00 = this;
    damage.unknown08 = 11;
    damage.unknown11 = 1;
    damage.unknown0c = amount;
    target->NotifyDirectDamage(damage);
    break;
  }
  case 174:
    if (!unknown056(data.unknown04 * 0.01f)) {
      return 0.0f;
    }
  case 42:
  case 43:
  case 44:
  case 45:
  case 170:
  case 175: {
    CharacterParameter::unknown009 heal;
    heal.valueF32 = data.unknown00;
    if (!m_player && parameter->GetMaxHP() == value) {
      heal.valueF32 *= 0.01f;
    }
    heal.valueU32++;
    HealByRate(value, heal.valueF32, 12, this);
    break;
  }
  case 186:
  case 187:
    AddPartyGauge(data.unknown00);
    break;
  case 214: {
    if (!unknown056(data.unknown00)) {
      return 0.0f;
    }
    BattleCharacter *target = static_cast<BattleCharacter *>(argument);
    if (target != nullptr) {
      const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
      if (targetParameter != nullptr) {
        const ARTS_PALETTE_DATA *palette = targetParameter->GetArtsPaletteDataConst(-1);
        const ARTS_SLOT_DATA *slots[16];
        int count = 0;
        for (int i = 0; i < 16; i++) {
          if (i != SP_ATTACK_SLOT) {
            const ARTS_SLOT_DATA *slot = &palette->GetSlotDataConst(i, false);
            if (slot->unknown00_0 != 0) {
              slots[count++] = slot;
            }
          }
        }
        if (count > 0) {
          const_cast<ARTS_SLOT_DATA *>(slots[ml::mtRand(count)])->ResetRecast(false, false);
        }
      }
    }
    break;
  }
  case 247:
  case 248:
  case 315: {
    f32 gauge = data.unknown00;
    if (gauge != 0.0f) {
      const GROUP_DATA *group = GetGroupDataConst();
      if (group != nullptr && !group->unknown104_7) {
        const_cast<GROUP_DATA *>(group)->unknown001(-1)->AddGauge(gauge, true);
      }
    }
  } break;
  case 251: {
    mm::mtl::FixedVector<u8, 90> list;
    const f32 buffValue = data.unknown00;
    Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *character = characterManager->GetCharacterConst(id);
      CharacterParameter *characterParameter = character->GetCharacterParameter(true);
      if (characterParameter != nullptr) {
        mm::Vec3 position = character->unknown10;
        position.y += characterParameter->unknown38;
        characterParameter->SetBuff(5, -NextFloat(buffValue), 1.0f, &position);
      }
    }
    break;
  }
  case 257:
    HealFriendHpRate(NextFloat(data.unknown00), 12, this);
    break;
  case 263:
  case 363: {
    if (argument == nullptr) {
      return 0.0f;
    }
    BattleCharacter *target = static_cast<BattleCharacter *>(argument);
    int num = 1;
    int isSecond = 0;
    if (enhance != 263) {
      if (BattleGlobal::get()->IsEndDropHealPot2(value)) {
        return 0.0f;
      }
      BattleGlobal::get()->SetEndDropHealPot2(value);
      num = 2;
      isSecond = 1;
    }
    target->DropHeadPot(data.unknown00, num, num, 1, 1, isSecond);
    break;
  }
  case 285:
    SetPerfectAvoidTime(data.unknown00);
    break;
  case 294: {
    if (argument == nullptr) {
      return 0.0f;
    }
    if (!unknown056(data.unknown00)) {
      return 0.0f;
    }
    BattleCharacter *target = static_cast<BattleCharacter *>(argument);
    target->SetReaction(3, 1, this, true, nullptr, nullptr);
    target->StopAI(data.unknown04);
    break;
  }
  case 297:
    HealFriendHpRate(NextFloat(value * data.unknown00), 12, this);
    break;
  case 299: {
    if (argument == nullptr) {
      return 0.0f;
    }
    if (!unknown056(data.unknown00)) {
      return 0.0f;
    }
    static_cast<BattleCharacter *>(argument)->DropItem(static_cast<DROP_ITEM_TYPE>(2), false);
    break;
  }
  case 311: {
    if (argument == nullptr) {
      return 0.0f;
    }
    CharacterParameter *targetParameter = static_cast<BattleCharacter *>(argument)->GetCharacterParameter(true);
    if (targetParameter == nullptr) {
      return 0.0f;
    }
    targetParameter->unknownc0.unknown002(data.unknown04);
    break;
  }
  case 312:
  case 356: {
    int hp;
    int limit;
    if (enhance == 312) {
      hp = parameter->GetHP();
      limit = hp - 1;
    } else {
      hp = parameter->GetMaxHP();
      limit = hp;
    }
    if (limit < 1) {
      return 0.0f;
    }
    CharacterParameter::unknown009 damageRate;
    damageRate.valueF32 = data.unknown00;
    damageRate.valueU32++;
    int amount = mm::clamp(static_cast<int>(hp * damageRate.valueF32), 1, limit);
    DIRECT_DAMAGE_DATA damage;
    damage.unknown00 = nullptr;
    damage.unknown10 = 0;
    damage.unknown11 = 0;
    damage.unknown08 = 12;
    damage.unknown0c = amount;
    damage.unknown12 = 1;
    NotifyDirectDamage(damage);
    break;
  }
  case 313: {
    if (argument == nullptr) {
      return 0.0f;
    }
    u32 partyId = parameter->unknown1c;
    if (partyId >= HATE_COUNT) {
      return 0.0f;
    }
    EnemyParameter *enemy = static_cast<EnemyParameter *>(static_cast<BattleCharacter *>(argument)->GetCharacterParameter(true));
    f32 hateRate = 1.0f - data.unknown00 * rate;
    for (int i = 0; i < 2; i++) {
      enemy->MulHate(partyId, i, hateRate);
    }
    break;
  }
  case 314: {
    CharacterParameter::unknown009 type;
    type.valueF32 = rate;
    if (type.valueU32 == 0 || type.valueU32 == 2) {
      AddSlotRecast(value, data.unknown00, true);
    } else {
      BattleCharacter *target = IsBlade() ? this : CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (target != nullptr) {
        target->AddSlotRecast(SLOT_ALL, data.unknown00, true);
      }
    }
    break;
  }
  case 318:
    specialType = 13;
  case 279: {
    const CharacterParameter::SPECIAL_ENHANCE_TYPE type = static_cast<CharacterParameter::SPECIAL_ENHANCE_TYPE>(specialType);
    f32 special = parameter->GetSpecialEnhanceRate(type, nullptr) + data.unknown00;
    parameter->SetSpecialEnhanceRate(type, mm::min(special, data.unknown04 * 0.01f));
    break;
  }
  case 328:
    HealFriendByRate(value, NextFloat(data.unknown00), 12, this);
    break;
  case 329: {
    int partyId = parameter->unknown1c;
    if (partyId < 0) {
      return 0.0f;
    }
    GROUP_DATA &group = DataManager::get()->unknown10758[partyId];
    gf::GF_OBJ_HANDLE *driverHandle = group.unknown00;
    int bladeSet;
    BattleCharacter *target;
    {
      gf::DataParamAcc acc(driverHandle);
      bladeSet = acc.getBladeSet(false);
      const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
      target = driver != nullptr ? CharacterManager::get()->GetCharacterConst(driver->unknown120) : nullptr;
    }
    if (target == nullptr || target->IsDead(0)) {
      return 0.0f;
    }
    CharacterParameter *targetParameter = target->GetCharacterParameter(true);
    if (targetParameter == nullptr) {
      return 0.0f;
    }
    const GROUP_BLADE_DATA *blade = &group.GetBladeDataConst(bladeSet);
    if (!blade->unknown28_3) {
      return 0.0f;
    }
    int isNothing = 1;
    if (blade->unknown28_1) {
      u8 combo = targetParameter->GetFightComboDataConst()->unknown00;
      if (combo != 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
        f32 time = static_cast<u16>(Bdat::getValCheck(bdat, "BaseTime", combo, 2));
        targetParameter->unknownc0.unknown002(data.unknown00 * time);
        isNothing = 0;
      }
    }
    if (blade->unknown28_2 && targetParameter->unknown5a5 != 0) {
      f32 amount = data.unknown00 * 100.0f;
      int time = static_cast<int>(amount);
      if (amount - static_cast<f32>(time) >= 0.99f) {
        time++;
      }
      target->unknown180.ApplyElementalComboBonus(targetParameter->unknown5a5, 0, time);
      break;
    }
    if (isNothing) {
      return 0.0f;
    }
    break;
  }
  case 336: {
    const CharacterParameter *driverParameter = nullptr;
    if (m_player) {
      int partyId = parameter->unknown1c;
      if (partyId >= 0) {
        const GROUP_DATA &group = DataManager::get()->unknown10758[partyId];
        if (group.unknown105_5) {
          gf::GF_OBJ_HANDLE *handle = group.unknown00;
          const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(handle);
          if (driver != nullptr) {
            driverParameter = driver->GetCharacterParameterConst(true);
          }
        }
      }
    }
    if (driverParameter != nullptr) {
      ARTS_PALETTE_DATA palette = *driverParameter->GetArtsPaletteDataConst(-1);
      int count = 0;
      for (int i = 0; i < 3; i++) {
        const ARTS_SLOT_DATA &slot = palette.GetSlotDataConst(i, false);
        if (slot.unknown00_0 != 0) {
          count += slot.unknown04 >= 1.0f;
        }
      }
      data.unknown00 = data.unknown00 * count;
      if (data.unknown00 == 0.0f) {
        return 0.0f;
      }
    } else {
      data.unknown00 = 0.0f;
      return data.unknown00;
    }
    break;
  }
  default:
    break;
  }

  if (isDisp) {
    DispEnhanceName(data);
  }
  unknown1124 = data;
  return data.unknown00;
}

f32 BattleCharacter::GetGuardRate() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  u32 guardPercent = parameter->GetGuardPercent();
  f32 guardRate = static_cast<f32>(guardPercent) * 0.01f;
  f32 hpRate = parameter->GetHPRate();
  int last;
  if (hpRate >= 1.0f) {
    last = 0x79;
  } else {
    last = 0x82 - static_cast<int>(hpRate * 10.0f);
  }
  f32 bonus = 0.0f;
  if (last >= 0x79) {
    for (int enhance = 0x79; enhance <= last; enhance++) {
      CharacterParameter::ENHANCE_DATA data;
      parameter->GetEnhanceEffect(data, enhance);
      bonus += data.unknown00;
    }
  }
  f32 rate = guardRate + bonus;

  f32 result = rate;
  if (IsDriver()) {
    gf::GF_OBJ_HANDLE *buddyHandle = parameter->unknown10;
    const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(buddyHandle);
    result = 0.0f;
    if (!parameter->unknown5df_6 && !parameter->IsBuff(14) && buddy != nullptr && buddy->m_battle) {
      DataManager *dataManager = DataManager::get();
      f32 half = rate * 0.5f;
      rate = dataManager->unknown10758[parameter->unknown1c].unknown105_0 ? rate : half;
      result = rate;
      if (BladeArtsManager::get()->IsBladeAttack(unknown118)) {
        result = rate + 0.5f;
      }
    }
  }
  return result;
}

f32 BattleCharacter::GetGuardDamageRate(int rank) {
  f32 rate = -1.0f;
  bool isGuard = !(SatisfyEnhanceCondition(rank + 0x5c, 0, 0.0f, nullptr, true) > 0.0f);
  if (isGuard) {
    if (IsGuardReflect(rank)) {
      rate = 1.0f;
    } else {
      rate = CheckRandSatisfyEnhanceCondition(91, 0, 0.0f, nullptr) ? 0.0f : 0.5f;
    }
  }
  return rate;
}

// Inferred role: gets the value of a satisfied enhance and shows its name, else keeps the rate; original function name unknown.
inline f32 BattleCharacter::unknown011(const CharacterParameter *parameter, int enhance, f32 rate) const {
  CharacterParameter::ENHANCE_DATA data;
  if (parameter->GetEnhanceEffect(data, enhance)) {
    rate = data.unknown00;
    DispEnhanceName(data);
  }
  return rate;
}

f32 BattleCharacter::GetHealerEnhanceRate(HEALER_ENHANCE_PARAM &param) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 total = 0.0f;
  for (int i = 0; i < 2; i++) {
    f32 rate = 0.0f;
    switch (i) {
    case 0:
      if (param.unknown08) {
        rate = unknown011(parameter, 0xac, rate);
      }
      break;
    }
    total += rate;
  }
  return total;
}

f32 BattleCharacter::GetHealTargetEnhanceRate(HEAL_TARGET_ENHANCE_PARAM &param) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 total = 0.0f;
  for (int i = 0; i < 2; i++) {
    f32 rate = 0.0f;
    switch (i) {
    case 0: {
      rate = unknown011(parameter, !param.unknown08 ? 0xad : 0x108, rate);
      break;
    }
    }
    total += rate;
  }
  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_5, nullptr);
  if (IsPlayer()) {
    int partyId = parameter->unknown1c;
    f32 pouch = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_1, partyId);
    total += pouch * 0.01f;
  }
  return total;
}

void BattleCharacter::DispEnhanceNameDirect(int text, bool flag) const {
  if (text != 0) {
    f32 x = unknown10.x;
    f32 y = unknown10.y;
    f32 z = unknown10.z;
    y += unknown002(this)->unknown38;
    gf::GfMenuObjDamageBuff::OpenParam param;
    param.unknown00 = !flag;
    param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
    param.unknown18 = text;
    param.unknown20.x = x;
    param.unknown20.y = y;
    param.unknown20.z = z;
    gf::GfMenuObjDamageBuff::open(param);
  }
}

int BattleCharacter::GetArtsAttr(const ARTS_DATA &data, u32 attack) const {
  if (attack != 0) {
    int attribute = BattleGlobal::get()->GetAttackAttr(attack);
    if (attribute >= 0) {
      return attribute;
    }
  }
  int attribute = data.unknown0a_3;
  if (attribute == 0) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return 0;
    }
    attribute = parameter->GetAttribute();
  }
  return attribute;
}

bool BattleCharacter::IsNoDamage(bool) const {
  if (unknown10e0 > 0.0f) {
    return true;
  }
  const CharacterParameter *parameter = unknown002(this);
  if (parameter->unknown5a7Data.m_perfectAvoid == 10 || parameter->unknown5a7Data.m_perfectAvoid == 15) {
    return true;
  }
  if (parameter->IsInvalidTarget()) {
    return true;
  }
  BattleGlobal *global = BattleGlobal::get();
  if (m_player) {
    if (global->unknown5b38.get() != nullptr) {
      return true;
    }
    if (global->unknown65df_0 || global->unknown5af0.unknown5b00.get() != nullptr) {
      return true;
    }
    if (SpAttackManager::get()->unknown08.get() != nullptr) {
      return true;
    }
    if (ChainAttackManager::get()->IsProc(false)) {
      return true;
    }
  } else if (global->IsGameOver()) {
    return true;
  }
  return false;
}

void BattleCharacter::CancelButtonChallenge() {
  if (unknown10c0 != 0) {
    BattleGlobal::get()->unknown5e8.Cancel(unknown10c0);
    unknown10c0 = 0;
  }
}

bool BattleCharacter::IsBound() const {
  if (!unknownf90_3 && !Misc::IsInWater(unknown10, 5.0f)) {
    return ((1ull << unknownf7c) & 0xe00000000ull) != 0;
  }
  return false;
}

void BattleCharacter::SetRimBloom(RIMBLOOM_ID id, bool isEnable) {
  if (id == 0) {
    if (isEnable) {
      unknownf7a |= 1;
    } else {
      unknownf7a &= 0xfffe;
    }
  } else if (static_cast<u32>(id - 1) < 8) {
    unknownf7a &= 0xfe01;
    if (isEnable) {
      unknownf7a |= 1u << id;
    }
  }
}

bool BattleCharacter::IsDispWeaponAlpha(int alpha) const {
  if (alpha >= ALPHA_WEAPON_FIRST && alpha <= ALPHA_WEAPON_LAST) {
    f32 rate = unknowndd8[alpha].unknown08;
    if (rate < 0.0f) {
      return true;
    }
    return rate > 0.0f;
  }
  return false;
}

bool BattleCharacter::IsBoss() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && parameter->IsBoss();
}

bool BattleCharacter::IsNamed() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && parameter->IsNamed();
}

bool BattleCharacter::IsBossOrNamed() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && parameter->IsBossOrNamed();
}

bool BattleCharacter::IsMove() const { return unknown107c == ACTION_ID_MOVE || unknown1178 == AI_STATE_ACTIVE; }

bool BattleCharacter::IsMoveHealPot() const {
  if (unknown107c == ACTION_ID_MOVE && unknown1178 == AI_STATE_ACTIVE && static_cast<u8>(unknown1160.unknown00) == 20) {
    return true;
  }
  return false;
}

int BattleCharacter::GetSeType(int type, int attr) const {
  int seType = 1;
  switch (type) {
  case 60000:
    break;
  case 60001:
    seType = 2;
    break;
  case 60002:
    seType = Utility::GetWeaponSeType(unknownf7f);
    break;
  case 60003:
    seType = Utility::GetAttrSeType(attr);
    break;
  case 60004:
    seType = unknownf78_0;
    break;
  case 0:
    return 0;
  default:
    seType = type;
    break;
  }
  return seType;
}

int BattleCharacter::GetKizunaStage(f32 *rate) const {
  if (Utility::IsThirdCharacter(unknown118)) {
    return 6;
  }
  if (rate != nullptr) {
    *rate = 0.0f;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return 0;
  }
  int partyId = parameter->unknown1c;
  if (!DataManager::get()->unknown001(partyId)) {
    return 3;
  }
  return DataManager::get()->unknown10758[partyId].GetBladeDataConst(-1).GetKizunaStage(rate);
}

int BattleCharacter::GetHateEnemyNum() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return 0;
  }
  return HateRingManager::get()->GetHateEnemyNum(parameter->unknown1c);
}

void BattleCharacter::NotifyAngryEnd() {
  if (unknown130[6] == 0) {
    return;
  }
  if (!gf::GfGameManager::isPlayEvent()) {
    fw::EffectManager::get()->fadeOutDead(unknown130[6], 5);
  } else {
    fw::EffectManager::get()->remove(unknown130[6]);
  }
  unknown130[6] = 0;
}

void BattleCharacter::FinishLaunchRotate() {
  if (!unknown10c9_3) {
    return;
  }

  gf::GfObjUtil::setEnableBlowRotateIK(unknown118, false, 0.3f);
  unknown10c9_3 = false;
  unknown10b8 = 0.0f;
  unknown10bc = 0.0f;
  if (unknown130[5] != 0) {
    if (!gf::GfGameManager::isPlayEvent()) {
      fw::EffectManager::get()->dead(unknown130[5]);
    } else {
      fw::EffectManager::get()->remove(unknown130[5]);
    }
    unknown130[5] = 0;
  }
}

void BattleCharacter::CreateBuffEffect(int buff, bool isReset) {
  int index = GetBuffEffectIndex(buff);
  if (index < 0) {
    return;
  }

  fw::EffectManager *manager = fw::EffectManager::get();
  if (unknown130[index] != 0 && manager->isExist(unknown130[index])) {
    if (index != BUFF_EFFECT_UNKNOWN_7 && index != BUFF_EFFECT_TARGET_LOCK) {
      return;
    }
    DeleteEffect(index, 0);
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
  unknown130[index] = manager->create(reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "Effect", buff, 7)), nullptr, true);
  if (index == BUFF_EFFECT_TARGET_LOCK && isReset) {
    unknown70 = mm::Vec3::zero;
    unknowncd4 = 0.0f;
  }
  if (index != BUFF_EFFECT_TARGET_LOCK) {
    UpdateEffectPositionScale(index, nullptr, -1.0f);
    return;
  }
  UpdateTargetLockArrow();
}

f32 BattleCharacter::GetArtsAttackDistance(const ARTS_DATA &data) const {
  f32 distance = static_cast<u32>(data.unknown1c_0);
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return distance;
  }

  f32 result = distance;
  if (data.unknown08_5 == 12) {
    CharacterParameter::ENHANCE_DATA enhance;
    if (parameter->GetEnhanceEffect(enhance, 0xc3)) {
      result = distance + enhance.unknown00;
    }
  }
  return result * parameter->unknown28;
}

u8 BattleCharacter::CheckAttackPosition(gf::GF_OBJ_HANDLE *handle, bool isCheck, bool *isInvalid) const {
  const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  if (target == nullptr) {
    if (isInvalid != nullptr) {
      *isInvalid = true;
      return 0;
    }
    return 0;
  }

  if (isInvalid != nullptr) {
    *isInvalid = false;
  }
  const CharacterParameter *parameter = target->GetCharacterParameterConst(true);
  if (!isCheck || parameter->unknown5a7Data.m_perfectAvoid != 9) {
    mm::Vec3 direction = target->unknown50;
    mm::Vec3 vector;
    vector.x = unknown10.x - target->unknown10.x;
    vector.y = unknown10.y - target->unknown10.y;
    vector.z = unknown10.z - target->unknown10.z;
    Misc::NormalizeXZ(vector);
    f32 angle = Misc::CalcAngle(direction, vector, true);
    f32 absAngle = fabsf(angle);
    f32 half = parameter->unknown4c * 0.5f;
    if (absAngle <= half) {
      return 0;
    }
    if (absAngle >= 3.1415927f - half) {
      return 3;
    }
    return !(angle >= 0.0f) ? 2 : 1;
  }
  return 3;
}

void BattleCharacter::AchieveCondition(int condition, u32 value) const {
  if (!m_player) {
    return;
  }

  gf::GF_OBJ_HANDLE *const *handle;
  if ((condition == Utility::BTL_ACHIEVE_COND_BLADE_CHANGE) != IsBlade()) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr || parameter->unknown5df_6) {
      return;
    }
    handle = &parameter->unknown10;
  } else {
    handle = &unknown118;
  }
  Utility::AchieveCondition(static_cast<Utility::BTL_ACHIEVE_COND>(condition), *handle, value);
}

void BattleCharacter::SetAttackTarget(gf::GF_OBJ_HANDLE *handle, bool isNotify) {
  if (unknown10c8 >= 0) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(static_cast<int>(unknown10c8));
    if (character != nullptr) {
      handle = character->unknown118;
    }
    unknown10c8 = -1;
  }

  unknown128 = handle;
  if (handle == gf::unknown020) {
    unknown1101 = 0;
    return;
  }

  u8 position = CheckAttackPosition(handle, true, nullptr);
  unknown1101 = position;
  if (isNotify && position == ATTACK_POSITION_UNKNOWN_3) {
    AchieveCondition(Utility::BTL_ACHIEVE_COND_BACK_ATTACK, 0);
  }
  CheckWeaponDistance(handle);
}

void BattleCharacter::NotifyBuffStart(int buff) {
  CreateBuffEffect(buff, true);
  if (GetBuffEffectIndex(buff) >= 0) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
    if (Bdat::getFlagVal(bdat, "Flag", buff, "SE") != 0) {
      int se = Bdat::getFlagVal(bdat, "Flag", buff, "Buff") != 0 ? 0x35 : 0x36;
      PlaySE(BTL_SE_HIT, se, nullptr, true);
    }
  }
}

void BattleCharacter::ResetHate() {
  if (m_player) {
    return;
  }
  CharacterParameter *characterParameter = GetCharacterParameter(false);
  if (characterParameter == nullptr) {
    return;
  }
  static_cast<EnemyParameter *>(characterParameter)->ResetHate(-1, false);
}

void BattleCharacter::AddUseWeapon() {
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter != nullptr) {
    int weapon = unknownf7f;
    parameter->AddUseWeapon(weapon);
  }
}

void BattleCharacter::StartBladeTimer(BLADE_TIMER_MODE mode) {
  if (unknownf77_1 > mode) {
    return;
  }

  f32 time;
  if (mode == 1) {
    time = 5.0f;
  } else if (mode == 2) {
    time = static_cast<f32>(BtlSystemBalanceAccess::get()->unknownaf);
  } else if (mode == 3) {
    time = static_cast<f32>(BtlSystemBalanceAccess::get()->unknownb0);
  } else {
    time = 0.0f;
  }
  unknowncd0 = time;
  unknownf77_1 = mode;
}

void BattleCharacter::EndBladeTimer(BLADE_TIMER_MODE mode) {
  if (unknownf77_1 == mode) {
    unknowncd0 = 0.0f;
    unknownf77_1 = 0;
  }
}

void BattleCharacter::PlayHitSE(int kind, bool isCritical, const mm::Vec3 *position) {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return;
  }
  int hitKind = parameter->unknown5a7Data.unknown5a7_6;
  int se;
  if (hitKind == 0) {
    if (kind == 1) {
      se = 1 + isCritical;
    } else if (kind == 2) {
      se = 3 + isCritical;
    } else {
      return;
    }
  } else if (hitKind == 1) {
    if (kind == 1) {
      se = 5 + isCritical;
    } else if (kind == 2) {
      se = 7 + isCritical;
    } else {
      return;
    }
  } else {
    return;
  }
  PlaySE(BTL_SE_HIT, se, position, true);
}

void BattleCharacter::PlayHitAttrSE(int attribute, const mm::Vec3 *position) {
  if (attribute >= 1 && attribute <= ATTRIBUTE_COUNT) {
    PlaySE(BTL_SE_HIT, attribute + SE_HIT_ATTRIBUTE, position, true);
  }
}

void BattleCharacter::PlayHitBulletSE(int attribute, const mm::Vec3 *position) {
  if (attribute >= 1 && attribute <= ATTRIBUTE_COUNT) {
    PlaySE(BTL_SE_HIT, attribute + SE_HIT_BULLET, position, true);
  }
}

int BattleCharacter::GetIKData(f32 &weight, f32 &height) const {
  int id = unknowndc0_0;
  if (id == 0) {
    weight = 0.0f;
    height = 0.0f;
    return id;
  }
  weight = unknowndb8;
  height = unknowndbc;
  return id;
}

void BattleCharacter::SetupPosDir() {
  unknownf4 = FLT_MAX;
  Misc::GetObjectTransform(unknown118, unknown10, Misc::TRANS_TYPE_POSITION);
  Misc::GetObjectDirection(unknown118, unknown50, true);
}

gf::GF_OBJ_HANDLE *BattleCharacter::GetBuddyTargetObjectHandle() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return gf::unknown020;
  }

  gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
  BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(handle);
  return buddy != nullptr ? buddy->unknown120 : gf::unknown020;
}

const GROUP_BLADE_DATA *BattleCharacter::GetBladeDataConst(int index) const {
  const GROUP_DATA *group = GetGroupDataConst();
  if (group == nullptr) {
    return nullptr;
  }
  return &group->GetBladeDataConst(index);
}

int BattleCharacter::GetTrustRank(int index) const {
  if (!m_player) {
    return 5;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return 0;
  }
  int partyId = parameter->unknown1c;
  if (partyId < 0) {
    return 0;
  }

  const GROUP_DATA *group = &DataManager::get()->unknown10758[partyId];
  if (!group->unknown105_5) {
    return 0;
  }
  return group->GetBladeDataConst(index).GetTrustRank();
}

bool BattleCharacter::IsPriorityReaction(int left, int right) const {
  if (right < 0) {
    right = static_cast<u8>(unknown10c6_0);
  }
  if (right == left) {
    return static_cast<u32>(left - 1) < 2;
  }

  u8 *table = gf::GfDataBdat::getFP(gf::BDAT_BTL_REACTION);
  u8 leftPriority = 0;
  if (left != 0) {
    leftPriority = Bdat::getValCheck(table, "Priority", left, 1);
  }
  u8 rightPriority = 0;
  if (right != 0) {
    rightPriority = Bdat::getValCheck(table, "Priority", right, 1);
  }
  return leftPriority >= rightPriority;
}

int BattleCharacter::GetArtsSlotIndex(int arts) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return -1;
  }

  const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
  int index = -1;
  for (int i = 0; i < 3; i++) {
    bool isNoMatch = palette->GetSlotDataConst(i, false).unknown00_0 != arts;
    if (isNoMatch) {
      continue;
    }
    index = i;
    break;
  }
  return index;
}

bool BattleCharacter::IsBladeArtsEnd() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return false;
  }
  if (!parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020) {
    return unknown10c6_5 != 1;
  }
  return false;
}

gf::GF_OBJ_HANDLE *BattleCharacter::GetWeaponObjectHandle(bool isAlternate) const {
  gf::GfWeapon *weapon = GetWeaponInfo();
  if (weapon == nullptr) {
    return gf::unknown020;
  }

  const mm::mtl::FixedArray<gf::GF_OBJ_HANDLE *, 10> &handles = weapon->getCurrentHandles();
  if (!isAlternate) {
    gf::GF_OBJ_HANDLE *handle = handles[0];
    if (handle == gf::unknown020) {
      handle = handles[1];
    }
    return handle;
  }
  gf::GF_OBJ_HANDLE *handle = handles[1];
  if (handle == gf::unknown020) {
    handle = handles[0];
  }
  return handle;
}

bool BattleCharacter::IsPerfectAvoid() const {
  if (unknown10e8 > 0.0f) {
    return true;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter->unknown5a7Data.m_perfectAvoid == 0) {
    return false;
  }
  return (1U << parameter->unknown5a7Data.m_perfectAvoid & 0xc4U) != 0;
}

void BattleCharacter::ResetRequestPermit() {
  CharacterParameter *parameter = GetCharacterParameter(false);
  if (parameter == nullptr) {
    return;
  }
  int partyId = parameter->unknown1c;
  if (partyId < 0) {
    return;
  }

  DataManager *manager = DataManager::get();
  manager->unknown10758[partyId].unknown104_2 = 0;
  if (manager->unknown132a0 == partyId) {
    manager->unknown132a8 = true;
  }
}

gf::GfComProperty *BattleCharacter::GetComPropertyConst() const {
  gf::GfObj *obj = GetObject();
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->getComponent<gf::GfComProperty>();
}

gf::GfComEffectCaster *BattleCharacter::GetEffectCaster() {
  gf::GfObj *obj = GetObject();
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->getComponent<gf::GfComEffectCaster>();
}

gf::GfWeapon *BattleCharacter::GetWeaponInfo() const {
  if (!m_player) {
    return gf::GfMountManager::getGfWeapon(unknown118, gf::GFATTACH_UNKNOWN_0);
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return nullptr;
  }
  return gf::GfGameParty::getHandleWeapon(parameter->unknown1c, -1);
}

gf::GfComEffectCaster *BattleCharacter::GetWeaponEffectCaster() {
  gf::GfWeapon *weapon = GetWeaponInfo();
  if (weapon == nullptr) {
    return nullptr;
  }

  gf::GF_OBJ_HANDLE *handle = weapon->getCurrentHandles()[0];
  if (handle == gf::unknown020) {
    handle = weapon->getCurrentHandles()[1];
  }
  if (handle == gf::unknown020) {
    return nullptr;
  }

  return gf::unknown196<gf::GfComEffectCaster>(handle);
}

void BattleCharacter::SetLimitHP(int limit) {
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr) {
    return;
  }
  if (limit > 0) {
    unknownf92_7 = false;
    unknownf93_0 = false;
  } else {
    if (m_player) {
      unknownf92_7 = false;
    } else if (parameter->unknown5a4 != 0) {
      gf::DataParamAcc acc(unknown118);
      u32 resource = acc.getSDataEnemy()->unknown44;
      unknownf92_7 = !gf::GfBdatRsc::get()->isRscEnFlagNoVanish(resource);
    }
    unknownf93_0 = true;
  }
  if (IsDriver()) {
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (buddy != nullptr) {
      buddy->unknownf92_7 = unknownf92_7;
      buddy->unknownf93_0 = unknownf93_0;
    }
  }
  parameter->unknown5a4 = mm::clamp(limit, 0, 100);
}

int BattleCharacter::GetDriverType() const {
  if (m_player) {
    return 4;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter != nullptr && parameter->m_invalidTarget && !parameter->unknown5df_6) {
    BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (driver != nullptr) {
      return driver->m_driverType;
    }
  }
  return m_driverType;
}

void BattleCharacter::FluctuateKizuna(int type, f32 value) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }

  int partyId = parameter->unknown1c;
  if (partyId < 0) {
    return;
  }

  KIZUNA_FLUCTUATE data;
  Utility::GetFluctuateKizunaData(data, type, GetTrustRank(-1));
  if (data.unknown00 == 0) {
    return;
  }

  int first = partyId;
  int last = partyId;
  if (data.unknown04) {
    last = m_player ? 2 : 37;
    first = m_player ? 0 : 3;
  }

  f32 rate = 1.0f;
  switch (type) {
  case 11:
  case 12:
  case 13: {
    const int enhances[] = {246};
    f32 friendRate = 0.0f;
    for (int enhance : enhances) {
      friendRate += GetFriendEnhanceRate(enhance, false);
    }
    rate = friendRate + 1.0f;
  } break;
  }

  bool isSpecial = type == 18;
  for (int i = first; i <= last; i++) {
    GROUP_DATA &group = DataManager::get()->getPartyGroup(i);
    if (!group.unknown105_5 || group.unknown104_7) {
      continue;
    }
    gf::GF_OBJ_HANDLE *handle = group.unknown00;
    BattleCharacter *character = i == partyId ? this : CharacterManager::get()->GetCharacterConst(handle);
    if (character == nullptr || (character->IsDead(0) && !isSpecial)) {
      continue;
    }

    f32 correct = 0.0f;
    correct += data.unknown00 > 0 ? DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_7, i) * 0.01f
                                  : DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_8, i) * -0.01f;
    f32 gauge = data.unknown00 * value;
    gauge *= std::max(0.0f, rate + correct);
    GROUP_BLADE_DATA *blade = group.unknown001(-1);
    blade->AddGauge(gauge, true);
    if (type == 18) {
      if (blade->unknown00 < 1.0f) {
        blade->SetGauge(1.0f, false);
      } else if (blade->unknown00 > 750.0f) {
        blade->SetGauge(750.0f, false);
      }
    }
  }
}

const GROUP_DATA *BattleCharacter::GetGroupDataConst() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return nullptr;
  }
  int partyId = parameter->unknown1c;
  if (partyId < 0) {
    return nullptr;
  }

  const GROUP_DATA *group = &DataManager::get()->unknown10758[partyId];
  return group->unknown105_5 ? group : nullptr;
}

bool BattleCharacter::IsAnimationEnd() const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return true;
  }
  return comAsm->isEnd(gf::ANIM_LAYER_UNKNOWN_0);
}

const void *BattleCharacter::GetAnimationAppendix(const char *name) const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return nullptr;
  }
  return comAsm->getAppendix(name);
}

void BattleCharacter::SetBattleFace(bool isEnable, f32 time) {
  if (unknownf95_1 != isEnable && IsPlayer() && GetObject() != nullptr) {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      if (isEnable) {
        comAsm->easeIn("S_eye_battle", time, static_cast<gf::AnimLayer>(3));
      } else {
        comAsm->easeOut("S_eye_battle", time, static_cast<gf::AnimLayer>(3));
      }
      unknownf95_1 = isEnable;
    }
  }
}

const char *BattleCharacter::GetNowAnimationStateName() const {
  gf::GfObj *obj = GetObject();
  if (obj == nullptr) {
    return "";
  }
  gf::GfComAsm *comAsm = obj->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return "";
  }
  return comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
}

bool BattleCharacter::IsAnimationState(const char *name) const {
  gf::GfObj *obj = GetObject();
  const char *state = "";
  if (obj != nullptr) {
    gf::GfComAsm *comAsm = obj->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      state = comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
    }
  }
  return __builtin_strcmp(state + 2, name + 2) == 0;
}

bool BattleCharacter::IsPlayAnimation(ANIM_ID animId, int a, int b) const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    const char *state = comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
    const char *name = GetAnimationStateName(animId, a, b);
    return __builtin_strcmp(state + 2, name + 2) == 0;
  }
  return false;
}

bool BattleCharacter::DeleteRegisterCommand(ActionCommand::COMMAND_TYPE type) {
  bool isDeleted = false;
  int count = unknown1078;
  for (int i = 0; i < count; i++) {
    if (unknownfb0[i].unknown10_0 == type) {
      count--;
      ActionCommand *last = &unknownfb0[count];
      unknownfb0[i] = *last;
      last->Reset();
      i--;
      isDeleted = true;
      unknown1078 = count;
    }
  }
  return isDeleted;
}

f32 BattleCharacter::GetAnimationTime() const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return 0.0f;
  }
  return comAsm->getLocalTime(gf::ANIM_LAYER_UNKNOWN_0);
}

f32 BattleCharacter::GetAnimationFrame() const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return 0.0f;
  }
  return comAsm->getLocalTime(gf::ANIM_LAYER_UNKNOWN_0) * FRAME_RATE;
}

f32 BattleCharacter::GetAnimationLengthFrame() const {
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr) {
    return 0.0f;
  }
  const char *state = comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
  if (state == nullptr) {
    return 0.0f;
  }
  f32 time;
  if (!comAsm->getPlaybackTime(state, &time)) {
    return 0.0f;
  }
  f32 frame = time * FRAME_RATE;
  int base = static_cast<int>(frame);
  return static_cast<f32>(base + (frame - static_cast<f32>(base) >= 0.9f));
}

f32 BattleCharacter::GetAnimationLengthSec() const { return GetAnimationLengthFrame() * (1.0f / FRAME_RATE); }

int BattleCharacter::GetGroupIndex() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr ? parameter->unknown1c : -1;
}

bool BattleCharacter::IsEnableBackHome() const { return unknown107c == ACTION_ID_IDLE; }

bool BattleCharacter::IsDisp() const { return unknownf2c[0] > 0.0f; }

int BattleCharacter::GetWeaponType(bool isAsm) const {
  if (isAsm) {
    return gf::GfDataWeapon::getAsmWeaponType(unknownf7f);
  }

  return unknownf7f;
}

const BattleCharacter::CUSTOM_VOICE_DATA *BattleCharacter::GetCustomVoiceData(int voice, int *index) const {
  for (int i = 0; i < 3; i++) {
    if (unknownf64[i].unknown00 == voice) {
      if (index != nullptr) {
        *index = i;
      }
      return &unknownf64[i];
    }
  }
  return nullptr;
}

bool BattleCharacter::IsCustomVoice(int voice) const {
  u32 flag = 1 << voice;
  if ((unknownf5c & flag) == 0) {
    return false;
  }

  return (unknownf60 & flag) == 0;
}

void BattleCharacter::SetCustomVoiceEndFlag(int voice, bool isEnd) {
  if (isEnd) {
    unknownf60 |= 1 << voice;
  } else {
    unknownf60 &= ~(1 << voice);
  }
}

bool BattleCharacter::PlayCustomVoice(int voice) {
  if (!IsCustomVoice(voice)) {
    return false;
  }

  int index;
  if (GetCustomVoiceData(voice, &index) == nullptr) {
    return false;
  }
  if (!TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(0x2b + index), 0, 0)) {
    return false;
  }
  SetCustomVoiceEndFlag(voice, true);
  return true;
}

void BattleCharacter::ClearCustomVoiceEndFlag(u32 flags) { unknownf60 &= ~flags; }

int BattleCharacter::GetWeaponSeType() const { return Utility::GetWeaponSeType(unknownf7f); }

bool BattleCharacter::IsEnableTurnAI() const { return ((1 << unknown107c) & ((1 << ACTION_ID_IDLE) | (1 << ACTION_ID_MOVE))) != 0; }

void BattleCharacter::GetMoveDataPerSec(mm::Vec3 &moveData) const {
  moveData.x = this->unknownb0.x * FRAME_RATE;
  moveData.y = this->unknownb0.y * FRAME_RATE;
  moveData.z = this->unknownb0.z * FRAME_RATE;
}

void BattleCharacter::SetAnimationSpeed(f32 speed) { m_animationSpeed = speed; }

void BattleCharacter::SetAnimationMoveDistance(f32 distance) {
  ANIMATION_MOVE_DISTANCE_DATA *entry = nullptr;
  bool isSearch = true;
  for (int i = 0; i < 20 && isSearch; i++) {
    bool isEmpty = unknownce4[i].unknown00 == ANIMATION_INVALID;
    if (isEmpty) {
      entry = &unknownce4[i];
    }
    isSearch = !isEmpty;
  }
  if (entry == nullptr) {
    for (int i = 19; i > 0; i--) {
      const ANIMATION_MOVE_DISTANCE_DATA &source = unknownce4[i - 1];
      unknownce4[i] = source;
    }
    entry = &unknownce4[0];
  }
  entry->unknown00 = unknownf7c;
  entry->unknown04 = unknowncb0;
  entry->unknown06 = unknowncb4;
  entry->unknown02 = static_cast<int>(distance * 100.0f);
}

f32 BattleCharacter::GetAnimationMoveDistance() {
  int param0 = unknowncb0;
  int param1 = unknowncb4;
  int animation = unknownf7c;
  for (int i = 0; i < 20; i++) {
    if (unknownce4[i].unknown00 == animation && unknownce4[i].unknown04 == param0 && unknownce4[i].unknown06 == param1) {
      f32 distance = unknownce4[i].unknown02 * 0.01f;
      if (i != 0) {
        ANIMATION_MOVE_DISTANCE_DATA data = unknownce4[i];
        for (int j = i; j > 0; j--) {
          unknownce4[j] = unknownce4[j - 1];
        }
        unknownce4[0] = data;
      }
      return distance;
    }
  }
  return -1.0f;
}

// Inferred role: frame index of a rate of the animation; original name unknown.
static int unknown078(f32 rate, f32 frameNum) {
  if (rate <= 0.0f) {
    return 0;
  }
  if (rate >= 1.0f) {
    return frameNum;
  }
  return frameNum * rate;
}

f32 BattleCharacter::GetAnimationMoveLength(f32 start, f32 end, bool isCache) {
  bool isSet = false;
  if (end == 1.0f && isCache && start == 0.0f) {
    f32 distance = GetAnimationMoveDistance();
    if (distance >= 0.0f) {
      return distance;
    }
    isSet = true;
  }

  f32 move = 0.0f;
  f32 length = GetAnimationLengthSec();
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    const char *state = comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
    if (isCache) {
      f32 frameNum = GetAnimationLengthFrame();
      if (frameNum >= 1.0f) {
        int frame = unknown078(start, frameNum);
        int endFrame = unknown078(end, frameNum);
        anm::QsTransform transform;
        f32 sum = 0.0f;
        f32 maxSum = 0.0f;
        f32 time = length * (frame / frameNum);
        while (frame < endFrame) {
          f32 previous = time;
          frame++;
          time = length * (frame / frameNum);
          if (!comAsm->getLocomotionDeltaReference(state, previous, time, &transform)) {
            break;
          }
          sum += transform.unknown00.z;
          maxSum = sum > maxSum ? sum : maxSum;
        }
        move = maxSum;
      }
    } else {
      anm::QsTransform transform;
      if (start <= 0.0f) {
        if (!comAsm->getLocomotionReference(state, length, &transform)) {
          return move;
        }
      } else if (!comAsm->getLocomotionDeltaReference(state, length * start, length * end, &transform)) {
        return move;
      }
      move = transform.unknown00.z;
    }
    if (isSet) {
      SetAnimationMoveDistance(move);
    }
  }
  return move;
}

void BattleCharacter::SetIKData(const ARTS_DATA &data) {
  unknowndc0_7 = data.unknown15_0;
  unknowndc1_3 = data.unknown15_4;
  unknowndc2_3 = data.unknown16_4;
  unknowndc2_7 = data.unknown17_0;
  unknowndc3_7 = data.unknown2f_0;
}

void BattleCharacter::NotifyDirectDamage(const DIRECT_DAMAGE_DATA &data) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    if (parameter->unknown10 != gf::unknown020) {
      BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (driver != nullptr) {
        driver->NotifyDirectDamage(data);
      }
    }
    return;
  }

  NOTIFY_DAMAGE_DATA damage;
  damage.unknown00 = data.unknown00;
  damage.unknown28.unknown10_5 = data.unknown11;
  damage.unknown28.unknown10_7 = data.unknown12;
  bool isEnhance = true;
  f32 value = data.unknown0c;
  const int type = data.unknown08;
  switch (type) {
  case 1:
  case 2:
  case 3:
    damage.unknown28.unknown0d = type;
    break;
  case 4:
  case 5:
  case 6:
    damage.unknown28.unknown0d = type - 3;
    damage.unknown28.unknown11_0 = true;
    break;
  case 7:
    damage.unknown28.unknown0f_3 = true;
    unknown10e0 = fmaxf(unknown10e0, 5.0f);
    break;
  case 8:
    damage.unknown28.unknown0f_3 = true;
    isEnhance = false;
    break;
  case 10:
    damage.unknown4b = false;
    damage.unknown28.unknown0f_2 = true;
    break;
  case 11:
    damage.unknown28.unknown10_3 = true;
    isEnhance = false;
    break;
  case 14:
    if (!data.unknown10) {
      damage.unknown28.unknown11_0 = true;
    }
    break;
  case 15:
    damage.unknown28.unknown10_6 = true;
    break;
  case 16:
  case 17:
  case 18: {
    u8 kind;
    switch (type) {
    case 17:
      kind = 3;
      break;
    case 16:
      kind = 2;
      break;
    default:
      kind = 1;
      break;
    }
    damage.unknown28.unknown0d = kind;
    isEnhance = false;
    break;
  }
  case 19:
    isEnhance = false;
    break;
  }

  if (data.unknown10) {
    damage.unknown28.unknown0f_1 = true;
    if (isEnhance) {
      BattleCharacter *healer = data.unknown00;
      f32 rate;
      {
        HEAL_TARGET_ENHANCE_PARAM param;
        param.unknown00 = healer;
        param.unknown08 = type == 10;
        rate = GetHealTargetEnhanceRate(param) + 1.0f;
      }
      if (healer != nullptr) {
        HEALER_ENHANCE_PARAM param;
        param.unknown08 = false;
        param.unknown00 = this;
        rate += healer->GetHealerEnhanceRate(param);
      }
      value *= rate;
    }
  } else {
    f32 rate = 0.0f;
    if (data.unknown11) {
      rate += SatisfyEnhanceCondition(152, 0, 0.0f, nullptr, true);
    }
    f32 chain = 1.0f;
    if (isEnhance) {
      if (type >= 1 && type <= 6) {
        rate += GetFriendEnhanceRate(278, false);
      }
      if (!m_player) {
        chain = ChainAttackManager::get()->GetDamageRate();
      }
    }
    value *= chain;
    if (rate > 0.0f) {
      value -= static_cast<int>(rate * value);
    }
  }

  u32 amount = mm::clamp(static_cast<u32>(value), 1u, 999999u);
  damage.unknown28.unknown00 = amount;
  NOTIFY_DAMAGE_RET ret;
  NotifyDamage(damage, ret, nullptr);

  if (data.unknown10) {
    BattleCharacter *const &healer = data.unknown00;
    if (type == 12 && healer != nullptr && (BladeArtsManager::get()->IsRegister(unknown118) || SpAttackManager::get()->IsRegister(unknown118))) {
      healer->AchieveCondition(Utility::BTL_ACHIEVE_COND_RECOVER, amount);
    }
  }

  if (type == 13) {
    unknownf94_3 = false;
    unknownf94_4 = true;
  }
}

void BattleCharacter::NotifySufferDamage(const gf::MsgObjectNotifyDamage &message) {
  if (message.m_msgObjectDamage->unknown2e) {
    unknown1106_3 = true;
  } else if (m_battle) {
    unknownf94_7 = true;
  }
  const gf::MsgObjectDamage *damage = message.m_msgObjectDamage;
  if (damage->unknown00 != gf::MSG_OBJECT_UNKNOWN_16777266) {
    return;
  }
  if (!m_player && !m_battle) {
    u8 current = unknown1105_0;
    int reaction = damage->unknown2a;
    if (current == 0 || IsPriorityReaction(reaction, current) || (unknown1105_0 == damage->unknown2a && damage->unknown2b > unknown1105_4)) {
      unknown10ec = 1.0f;
      unknown1105_0 = damage->unknown2a;
      unknown1105_4 = damage->unknown2b;
    }
  }
  if (damage->unknown10 == 1) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      u32 maxHp = parameter->GetMaxHP();
      if (damage->unknown08 >= maxHp) {
        unknownf93_3 = true;
      }
    }
  }
  if (unknownf94_3) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->GetHP() == 1) {
      unknownf94_4 = true;
    }
  }
}

bool BattleCharacter::CheckValidPosition(CHECK_VALID_POS_DATA &data) const {
  gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
  if (collider == nullptr) {
    return false;
  }
  fw::ColiObject *coli = collider->unknown001();
  if (coli == nullptr) {
    return false;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  bool isState = coli->testState(static_cast<fw::ColiState>(1));
  if (isState) {
    coli->clearState(static_cast<fw::ColiState>(1));
  }

  f32 ballHeight = parameter->unknown30;
  f32 margin = parameter->unknown34;
  f32 radius = parameter->unknown2c;
  margin -= 0.05f;
  radius += mm::min(radius * 0.3f, 0.5f);
  f32 offset = radius * 1.5f + 0.01f;

  fw::TColiCheckResult<256> result;
  fw::ColiCheckConfig capsuleConfig;
  capsuleConfig.unknown04 = 0xfffffff6;
  capsuleConfig.unknown10 = 0;
  fw::ColiCheckConfig lineConfig;
  lineConfig.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
  lineConfig.unknown04 = 0x800000f0;
  lineConfig.unknown10 = 0;

  mm::Vec3 start = data.unknown20;
  start.y += ballHeight;
  bool isInsideLock = gf::GfGameInsideBattleLock::get()->unknown20 && unknownf8d_4;

  auto checkPosition = [&](const mm::Vec3 &position, f32 distance) {
    mm::Vec3 checkPos = position;
    f32 top = mm::max(data.unknown44, distance);
    f32 height = GetPosLandHeight(checkPos, top, -1.0f);
    if (!(height > checkPos.y - 2999.0f)) {
      return false;
    }
    if (fabsf(data.unknown10.y - height) >= data.unknown40) {
      return false;
    }
    mm::Vec3 from = checkPos;
    from.y = height + ballHeight;
    if (fw::ColiCheck::testLineChara(result, from, start, lineConfig)) {
      return false;
    }
    from = checkPos;
    from.y = height + offset;
    mm::Vec3 to = from;
    to.y += ballHeight;
    if (fw::ColiCheck::testCapsuleChara(result, from, to, radius, capsuleConfig)) {
      return false;
    }
    if (!unknownf90_3 && height <= Misc::GetLandHeight(checkPos, top + ballHeight + 3.0f, true) - margin) {
      return false;
    }
    if (isInsideLock) {
      checkPos.y = height;
      if (!gf::GfGameInsideBattleLock::isInside(checkPos)) {
        return false;
      }
    }
    data.unknown00 = mm::Vec3(checkPos.x, height, checkPos.z);
    if (unknownf90_4 && isState) {
      coli->setState(static_cast<fw::ColiState>(1));
    }
    return true;
  };

  if (data.unknown58 && checkPosition(data.unknown10, 0.0f)) {
    return true;
  }

  const f32 step = data.unknown54 > 0 ? 360.0f / data.unknown54 * mm::DEG_TO_RAD : 0.0f;
  if (data.unknown59) {
    mm::Vec3 cross;
    Misc::GetCrossDirection(data.unknown30, cross, Misc::CROSS_MODE_RIGHT);
    f32 angle = 0.0f;
    for (int i = 0; i < data.unknown54; i++) {
      mm::Vec3 direction = data.unknown30;
      int isOdd = i & 1;
      if (i != 0) {
        Misc::TurnDirectionAngle(direction, cross, isOdd == 0 ? -angle : angle, true);
      }
      f32 distance = data.unknown48;
      for (int j = 0; j < data.unknown50; j++) {
        mm::Vec3 position = direction * distance;
        position += data.unknown10;
        if (checkPosition(position, distance)) {
          return true;
        }
        distance += data.unknown4c;
      }
      if (!isOdd) {
        angle += step;
      }
    }
  } else {
    f32 distance = data.unknown48;
    for (int j = 0; j < data.unknown50; j++) {
      f32 angle = 0.0f;
      for (int i = 0; i < data.unknown54; i++) {
        f32 sin = sinf(angle);
        f32 cos = cosf(angle);
        mm::Vec3 position = mm::Vec3(cos, 0.0f, sin) * distance;
        position += data.unknown10;
        if (checkPosition(position, distance)) {
          return true;
        }
        angle += step;
      }
      distance += data.unknown4c;
    }
  }

  if (unknownf90_4 && isState) {
    coli->setState(static_cast<fw::ColiState>(1));
  }
  return false;
}

void BattleCharacter::StrikeDamageProc() {
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr || parameter->GetFightComboDataConst()->unknown00 != 4) {
    return;
  }
  u32 attack = parameter->GetFightComboDataConst()->unknown04;
  if (attack != 0) {
    int damage = BattleGlobal::get()->GetAttackDamage(attack);
    f32 rate = parameter->GetFightComboDataConst()->unknown02 * 0.01f;
    f32 value = damage * rate;
    u32 heal = static_cast<u32>(value);
    if (value - static_cast<f32>(heal) >= 0.5f) {
      heal++;
    }
    heal = mm::max(1u, heal);
    int driverId = parameter->GetFightComboDataConst()->unknown01;
    BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverId);
    DIRECT_DAMAGE_DATA data;
    data.unknown10 = 0;
    data.unknown11 = false;
    data.unknown12 = false;
    data.unknown00 = driver;
    data.unknown08 = 0;
    data.unknown0c = heal;
    NotifyDirectDamage(data);
    if (driver != nullptr) {
      TalkManager::get()->NotifyTrigger(driver->unknownf7d, TalkManager::TRIGGER_STRIKE_DAMAGE, 0, 0);
    }
  }
  DropHeadPotTrigger(DROP_HEALPOT_TRIGGER_UNKNOWN_3);
  DropItem(DROP_ITEM_TYPE_UNKNOWN_3, false);
  parameter->unknownc0.unknown001();
  if (!m_player) {
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, 1, 0);
  }
}

void BattleCharacter::NotifyStrikeDamage(int) { TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_STRIKE_DAMAGE, 0, 0); }

// Inferred role: values of the SelectType column of BTL_EN_DropItem; original names unknown.
enum class unknown077 : u8 {
  SELECT_TYPE_UNKNOWN_1 = 1, // Inferred role: shuffle the candidates; original name unknown.
};

void BattleCharacter::DropItem(DROP_ITEM_TYPE type, bool isDead) {
  if (m_player) {
    return;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  gf::DataParamAcc acc(unknown118);
  const gf::SDataEnemy *data = acc.getSDataEnemy();
  if (data == nullptr) {
    return;
  }

  bool isItem = false;
  bool isGold = false;
  switch (type) {
  case DROP_ITEM_TYPE_UNKNOWN_0:
  case DROP_ITEM_TYPE_UNKNOWN_3:
    isGold = true;
    isItem = true;
    break;
  case DROP_ITEM_TYPE_UNKNOWN_1:
    isItem = true;
    break;
  case DROP_ITEM_TYPE_UNKNOWN_2:
    isGold = true;
    break;
  }
  const BattleCharacter *attacker = CharacterManager::get()->GetCharacterConst(unknown10fc);
  if (isItem && isDead) {
    u32 precious = data->unknown1a;
    if (precious != 0 && gf::GfItemUtil::isPrecious(precious)) {
      gf::SCOM_ADD_ITEM::createForBattle(precious, 1);
    }
  }

  int gold = 0;
  int goldNum = 0;
  if (isGold) {
    gold = acc.getLevelGold();
    f32 typeRate = 1.0f;
    if (type == DROP_ITEM_TYPE_UNKNOWN_3) {
      typeRate = static_cast<f32>(BtlSystemBalanceAccess::get()->unknowne4) * 0.01f;
    }
    f32 ownerRate = gf::GfGameManager::getOwnerBonus()->unknown00[gf::OWNER_BONUS_UNKNOWN_7] * 0.01f + 1.0f;
    mm::clampRef(ownerRate, 1.0f, 2.0f);
    f32 chainRate = 0.0f;
    f32 friendRate = attacker != nullptr ? attacker->GetFriendEnhanceRate(216, false) : 0.0f;
    if (ChainAttackManager::get()->IsProc(true) && IsDead(0)) {
      chainRate = ChainAttackManager::get()->GetBonusRate();
    }
    f32 rate = typeRate * (ownerRate + friendRate + chainRate);
    f32 value = gold * rate;
    gold = value;
    if (gold > 0) {
      int divide = acc.getGoldDivide() + acc.getGoldDivideRev();
      const CharacterParameter *current = GetCharacterParameterConst(true);
      if (current != nullptr && current->IsNamed()) {
        f32 rate = BtlSystemBalanceAccess::get()->unknownd8 * divide;
        divide = static_cast<int>(rate);
        if (rate - divide >= 0.3f) {
          divide++;
        }
      }
      goldNum = mm::max(1, mm::min(divide, gold));
    }
  }

  int itemNum = 0;
  u32 items[20];
  if (isItem) {
    f32 dropRate = gf::GfGameManager::getOwnerBonus()->unknown00[gf::OWNER_BONUS_UNKNOWN_8] * 0.01f;
    mm::clampRef(dropRate, 0.0f, 1.0f);
    dropRate += 1.0f;
    if (attacker != nullptr) {
      dropRate += attacker->GetFriendEnhanceRate(217, false);
    }
    dropRate += SatisfyEnhanceCondition(335, 0, 0.0f, nullptr, true);
    if (type == DROP_ITEM_TYPE_UNKNOWN_3) {
      f32 rate = static_cast<f32>(BtlSystemBalanceAccess::get()->unknowne5) * 0.01f;
      dropRate *= rate;
    }
    bool isKakusei = BattleGlobal::get()->unknown65df_4;
    bool isCondition = Utility::IsSatisfyCondition(14);

    for (int i = 0; i < 2; i++) {
      u32 table = 0;
      f32 luckRate = 1.0f;
      switch (i) {
      case 0:
        table = data->unknown14;
        break;
      case 1: {
        if (!Utility::IsSatisfyCondition(10)) {
          continue;
        }
        table = data->unknown18;
        u32 luck = 0;
        {
          mm::mtl::FixedVector<u8, 90> list;
          Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_ENEMY, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
          CharacterManager *manager = CharacterManager::get();
          for (u8 id : list) {
            const CharacterParameter *member = manager->GetCharacterConst(id)->GetCharacterParameterConst(true);
            if (member != nullptr) {
              luck += member->GetLUK();
            }
          }
        }
        if (luck != 0) {
          luckRate = fmaxf(sqrtf(luck) * 2.0f * 0.01f + 0.85f, 1.0f);
        }
        break;
      }
      }
      if (table == 0) {
        continue;
      }

      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_EN_DROP_ITEM);
      bool isFirst = isDead && gf::GfDataEnBook::getDefeatNum(unknowncc8) == 0;
      // Inferred role: candidate of a drop table and its probability; original names unknown.
      struct unknown060 {
        u32 unknown00;
        f32 unknown04;
      } entries[8];
      int entryNum = 0;
      bool isAnyType = isCondition || i != 0;
      for (int k = 0; k < 8; k++) {
        mm::mtl::FixStr<32> name;
        u16 itemId = Bdat::getValCheck(bdat, name.format("ItemID%d", k + 1).c_str(), table, 2);
        u32 item = itemId;
        if (itemId) {
          if (entryNum >= 8) {
            break;
          }
          if (!isAnyType && gf::GfDataItem::getItemType(item) == gf::ItemType::ITEM_TYPE_UNKNOWN_9) {
            continue;
          }
        }
        if (itemId) {
          entries[entryNum].unknown00 = item;
          f32 prob;
          if (isFirst && static_cast<u8>(Bdat::getValCheck(bdat, name.format("FirstNamed%d", k + 1).c_str(), table, 1))) {
            prob = -1.0f;
          } else {
            prob = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, name.format("DropProb%d", k + 1).c_str(), table, 2))) * 0.001f;
          }
          entries[entryNum].unknown04 = prob;
          entryNum++;
        }
      }

      u8 limit = Bdat::getValCheck(bdat, "LimitNum", table, 1);
      bool isShuffle = false;
      if (limit != 0 && entryNum > limit) {
        isShuffle = static_cast<unknown077>(Bdat::getValCheck(bdat, "SelectType", table, 1)) == unknown077::SELECT_TYPE_UNKNOWN_1;
      }
      for (int k = 0; k < entryNum; k++) {
        if (isShuffle) {
          int remain = entryNum - k;
          if (remain >= 2) {
            int j = ml::mtRand() % remain;
            if (j != 0) {
              std::swap(entries[k], entries[k + j]);
            }
          }
        }
        f32 prob = luckRate * entries[k].unknown04;
        if (!(prob < 0.0f)) {
          prob = dropRate * prob;
          if (isKakusei) {
            prob = mm::min(prob * 1.5f, (prob + 1.0f) * 0.5f);
          }
          if (!(ml::mtRandf1() <= prob)) {
            continue;
          }
        }
        if (itemNum >= 20) {
          break;
        }
        items[itemNum++] = entries[k].unknown00;
        if (itemNum >= limit) {
          bool isUnlimited = !limit || entryNum <= limit;
          if (!isUnlimited) {
            break;
          }
        }
      }
    }

    if (itemNum < 20) {
      u32 table = data->unknown16;
      if (table != 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_EN_DROP_QUEST);
        for (int k = 0; k < 4; k++) {
          int number = k + 1;
          mm::mtl::FixStr<32> name;
          name.format("ItemID%d", number);
          u16 item = Bdat::getValCheck(bdat, name.c_str(), table, 2);
          if (item) {
            name.format("GetConditon%d", number);
            u16 condition = Bdat::getValCheck(bdat, name.c_str(), table, 2);
            if (condition && !gf::GfGameCond::isGameCond(condition)) {
              continue;
            }
            name.format("DropProb%d", number);
            f32 rate = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, name.c_str(), table, 2))) * 0.001f;
            f32 prob = dropRate * rate;
            if (isKakusei) {
              prob = mm::min(prob * 1.5f, (prob + 1.0f) * 0.5f);
            }
            if (!(ml::mtRandf1() <= prob)) {
              item = 0;
            } else if (itemNum >= 20) {
              break;
            }
          }
          if (item) {
            items[itemNum++] = item;
          }
        }
      }
    }
  }

  int total = itemNum + (gold > 0);
  if (total > 0) {
    int dropType;
    if (parameter->IsInvalidWarp()) {
      dropType = 3;
    } else {
      CharacterParameter::unknown008 kind = parameter->unknown5a7Data;
      dropType = kind.unknown5a8_0 == 0 ? 0 : kind.unknown5a8_0 == 1 ? 1 : 2;
    }
    mm::Vec3 position = unknown10;
    position.y += parameter->unknown38;
    f32 angle = 0.0f;
    f32 spread = mm::DEG_TO_RAD * 180.0f;
    {
      gf::DataParamAcc param(unknown118);
      bool isFront = false;
      const gf::SDataEnemy *enemy = param.getSDataEnemy();
      if (gf::GfBdatChrEnArrange::get()->isChrEnArrangeFlagDropFront(enemy->unknown00)) {
        gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
        const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(leader);
        mm::Vec3 direction;
        if (character != nullptr && Misc::CalcDirectionXZ(unknown10, character->unknown10, direction)) {
          angle = Misc::CalcRotY(direction);
          spread = 0.0f;
          isFront = true;
        }
      }
      if (!isFront) {
        angle = (ml::mtRandf1() - 0.5f) * (mm::DEG_TO_RAD * 360.0f);
        if (total > 1) {
          f32 minSpread = total * (mm::DEG_TO_RAD * 30.0f);
          f32 randSpread = ml::mtRandf1() * (mm::DEG_TO_RAD * 180.0f);
          spread = fminf(randSpread > minSpread ? randSpread : minSpread, mm::DEG_TO_RAD * 180.0f);
        }
      }
    }
    if (ChainAttackManager::get()->IsProc(false) && !ChainAttackManager::get()->IsResult()) {
      ChainAttackManager::get()->AddDropData(unknown118, gold, goldNum, items, itemNum, dropType, position, angle, spread);
    } else {
      gf::GfFobjDropitem::EmitInfo info;
      info.unknown00 = position;
      info.unknown28.setAllocator(fw::FrameworkMemory::getAllocator(5));
      info.unknown28.reserve(total);
      info.unknown54 = dropType;
      info.unknown10 = angle;
      info.unknown14 = spread;
      if (gold > 0) {
        gf::GfDropitemInfo item;
        item.unknown04.unknown00 = mm::min(goldNum, gold);
        item.unknown04.unknown01 = 100;
        item.unknown08 = gold;
        info.unknown28.push_back(item);
      }
      for (int i = 0; i < itemNum; i++) {
        gf::GfDropitemInfo item;
        item.unknown00 = items[i];
        item.unknown04.unknown00 = 1;
        item.unknown04.unknown01 = 100;
        info.unknown28.push_back(item);
      }
      gf::GfFobjDropitem::emitDropitems(info);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: drops the pots with the limits of a row of BTL_DropHeal. User: BattleCharacter::DropHeadPotTrigger (0x7100029ff4). Its parameters give the order in which the
// game widens the four bytes. Forms tried without it: DropHeadPot called directly and with the limits in an aggregate (217 instructions, 4 words differ), called in each case
// (218 instructions against 217).
static inline void dropConfiguredPots(BattleCharacter &character, f32 rate, int lvMax, int lvMin, int numMax, int numMin) { character.DropHeadPot(rate, numMin, numMax, lvMin, lvMax, 0); }

void BattleCharacter::DropHeadPotTrigger(DROP_HEALPOT_TRIGGER trigger) {
  if (m_player) {
    return;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  u8 row;
  {
    gf::DataParamAcc acc(unknown118);
    const gf::SDataEnemy *enemy = acc.getSDataEnemy();
    if (enemy == nullptr) {
      return;
    }
    row = enemy->unknown65;
  }
  if (row == 0) {
    return;
  }
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_DROP_HEAL);
  f32 rate = 0.0f;
  u8 numMin = 0;
  u8 numMax = 0;
  u8 lvMin = 0;
  u8 lvMax = 0;
  switch (trigger) {
  case DROP_HEALPOT_TRIGGER_UNKNOWN_0:
    if (!CharacterManager::get()->IsExistBattleEnemy(nullptr, unknown118, false)) {
      return;
    }
    rate = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "RatioDeath", row, 1))) * 0.01f;
    numMin = Bdat::getValCheck(bdat, "PotNumMin1", row, 1);
    numMax = Bdat::getValCheck(bdat, "PotNumMax1", row, 1);
    lvMin = Bdat::getValCheck(bdat, "PotLvMin1", row, 1);
    lvMax = Bdat::getValCheck(bdat, "PotLvMax1", row, 1);
    break;
  case DROP_HEALPOT_TRIGGER_UNKNOWN_1:
    rate = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "RatioStumbled", row, 1))) * 0.01f;
    numMin = Bdat::getValCheck(bdat, "PotNumMin2", row, 1);
    numMax = Bdat::getValCheck(bdat, "PotNumMax2", row, 1);
    lvMin = Bdat::getValCheck(bdat, "PotLvMin2", row, 1);
    lvMax = Bdat::getValCheck(bdat, "PotLvMax2", row, 1);
    break;
  case DROP_HEALPOT_TRIGGER_UNKNOWN_2:
    rate = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "RatioLaunch", row, 1))) * 0.01f;
    numMin = Bdat::getValCheck(bdat, "PotNumMin3", row, 1);
    numMax = Bdat::getValCheck(bdat, "PotNumMax3", row, 1);
    lvMin = Bdat::getValCheck(bdat, "PotLvMin3", row, 1);
    lvMax = Bdat::getValCheck(bdat, "PotLvMax3", row, 1);
    break;
  case DROP_HEALPOT_TRIGGER_UNKNOWN_3:
    rate = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "RatioStrike", row, 1))) * 0.01f;
    numMin = Bdat::getValCheck(bdat, "PotNumMin4", row, 1);
    numMax = Bdat::getValCheck(bdat, "PotNumMax4", row, 1);
    lvMin = Bdat::getValCheck(bdat, "PotLvMin4", row, 1);
    lvMax = Bdat::getValCheck(bdat, "PotLvMax4", row, 1);
    break;
  }
  dropConfiguredPots(*this, rate, lvMax, lvMin, numMax, numMin);
}

void BattleCharacter::HealDirect(u32 value, int type, BattleCharacter *healer) {
  DIRECT_DAMAGE_DATA data;
  data.unknown11 = 0;
  data.unknown12 = 0;
  data.unknown00 = healer;
  data.unknown08 = type;
  data.unknown0c = value;
  data.unknown10 = 1;
  NotifyDirectDamage(data);
}

void BattleCharacter::HealByRate(u32 value, f32 rate, int type, BattleCharacter *healer) {
  f32 amount = static_cast<f32>(value) * rate;
  u32 heal = static_cast<u32>(amount);
  if (amount - static_cast<f32>(heal) > 0.998f) {
    heal++;
  }
  HealDirect(mm::max(1u, heal), type, healer);
}

void BattleCharacter::ReviveHeal(BattleCharacter *reviver) {
  f32 rate = BtlSystemBalanceAccess::get()->unknowne7 * 0.01f + SatisfyEnhanceCondition(168, 0, 0.0f, nullptr, true);
  if (reviver) {
    rate += reviver->SatisfyEnhanceCondition(169, 0, 0.0f, nullptr, true);
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  rate = __builtin_fminf(rate, 1.0f);
  HealByRate(parameter->GetMaxHP(), rate, 7, reviver);
}

void BattleCharacter::HealHpRate(f32 rate, int type, BattleCharacter *healer) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  HealByRate(parameter->GetMaxHP(), rate, type, healer);
}

void BattleCharacter::HealFriendByRate(u32 value, f32 rate, int type, BattleCharacter *healer) {
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
  CharacterManager *characterManager = CharacterManager::get();
  for (u8 id : list) {
    characterManager->GetCharacterConst(id)->HealByRate(value, rate, type, healer);
  }
}

void BattleCharacter::HealFriendHpRate(f32 rate, int type, BattleCharacter *healer) {
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
  CharacterManager *characterManager = CharacterManager::get();
  for (u8 id : list) {
    characterManager->GetCharacterConst(id)->HealHpRate(rate, type, healer);
  }
}

bool BattleCharacter::IsEnableBladeGuard() const {
  const BattleCharacter *character = this;
  const CharacterParameter *buddy;
  while ((buddy = character->GetCharacterParameterConst(true)) != nullptr && !buddy->m_invalidTarget && buddy->unknown10 != gf::unknown020) {
    character = CharacterManager::get()->GetCharacterConst(buddy->unknown10);
    if (character == nullptr) {
      return false;
    }
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr || !parameter->m_invalidTarget || parameter->unknown1c < 0) {
    return false;
  }
  const GROUP_DATA *group = character->GetGroupDataConst();
  if (group == nullptr) {
    return false;
  }
  return group->unknown105_0;
}

bool BattleCharacter::IsEnableCancelReaction() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    return false;
  }
  if (!m_player) {
    parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return false;
    }
    if (parameter->m_invalidTarget || parameter->unknown10 == gf::unknown020 || m_driverType != 0) {
      return false;
    }
  }
  return unknown10c6_5 != 1 && unknown10c6_5 != 2;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: fall fast enough with rebounds left. User: BattleCharacter::OnLandCallback (0x7100029430). Forms tried without it (6 spellings of the compare in place,
// nested ifs, else if, helpers taking the velocity or the speed alone) give 258 instructions of 262.
static inline bool isHardLanding(f32 speed, u8 count, u8 max) { return speed < -2.0f && count < max; }

void BattleCharacter::OnLandCallback(bool isBound, bool isForce) {
  if (unknown108 > 0.0f) {
    f32 height = unknown10.y;
    f32 fall = unknown10c - height;
    f32 rate = unknown108 * fall;
    if (fall > 0.0f && rate >= 1.0f) {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        f32 value = rate * 0.2f;
        value *= parameter->GetMaxHP();
        u32 damage = value;
        if (damage != 0) {
          DIRECT_DAMAGE_DATA data;
          data.unknown00 = nullptr;
          data.unknown10 = 0;
          data.unknown11 = 0;
          data.unknown12 = 0;
          data.unknown08 = 19;
          data.unknown0c = damage;
          NotifyDirectDamage(data);
        }
      }
    }
    unknown10c = -FLT_MAX;
  }

  mm::Vec3 velocity = unknownd0;
  if (unknownf74 == 0 && isHardLanding(velocity.y, unknownf81_4, unknownf81_0) && ((1ull << unknownf7c) & 0x1f00000000ull) != 0) {
    bool isWater = Misc::IsInWater(unknown10, 5.0f);
    switch (unknown002(this)->unknown5a7Data.unknown5a8_0) {
    case 0:
      PlaySE(BTL_SE_HIT, isWater ? 62 : 61, nullptr, false);
      break;
    case 1:
      PlaySE(BTL_SE_HIT, isWater ? 64 : 63, nullptr, false);
      break;
    case 2:
      PlaySE(BTL_SE_HIT, isWater ? 66 : 65, nullptr, false);
      break;
    case 3:
      PlaySE(BTL_SE_HIT, isWater ? 68 : 67, nullptr, false);
      break;
    }
    unknownf74 = 20000;
  }
  if (velocity.x != 0.0f) {
    velocity.x *= 0.7f;
    if (fabsf(velocity.x) <= 0.001f) {
      velocity.x = 0.0f;
    }
  }
  if (velocity.z != 0.0f) {
    velocity.z *= 0.7f;
    if (fabsf(velocity.z) <= 0.001f) {
      velocity.z = 0.0f;
    }
  }

  if (isBound && (isForce || (!unknownf90_3 && !Misc::IsInWater(unknown10, 5.0f) && ((1ull << unknownf7c) & 0xe00000000ull) != 0))) {
    if (unknowne8 == FLT_MAX && unknownf81_4 < unknownf81_0) {
      unknownf81_4++;
      f32 bounce = unknownd98 * fabsf(velocity.y);
      if (bounce <= 1.0f) {
        velocity.y = 0.0f;
      } else {
        f32 limit = unknown075(this, 2, IsDead(0) ? 3 : 5) * 4.5f;
        velocity.y = bounce < limit ? bounce : limit;
      }
    } else {
      velocity.y = 0.0f;
    }
    unknowne4 = 1.0f;
    unknownf91_0 = true;
    BoundCallback();
  } else {
    velocity = mm::Vec3::zero;
    LandingCallback();
  }

  StrikeDamageProc();
  if (velocity.y == 0.0f) {
    unknowne4 = 1.0f;
  }
  unknownd98 = 0.38f;
  unknownd0 = velocity;
}

void BattleCharacter::LandingCallback() {}

void BattleCharacter::BoundCallback() {}

void BattleCharacter::ResetAlphaRate(int alpha) {
  int first = 0;
  int last = ALPHA_RATE_NUM - 1;
  if (alpha >= 0) {
    first = alpha;
    last = alpha;
  }

  for (int i = first; i <= last; i++) {
    unknownf2c[i] = -1.0f;
  }
}

f32 BattleCharacter::GetSyncCount(bool isSlow) const { return GetDt(isSlow, true) * FRAME_RATE; }

f32 BattleCharacter::GetDt(bool isSlow, bool isStopCheck) const {
  if (isStopCheck && unknownf93_6) {
    return 0.0f;
  }
  return isSlow ? unknowncc0 * unknownf58 : unknowncc0;
}

void BattleCharacter::RegisterSlow(SLOW_PROC_ID slow, f32 rate, f32 time) {
  unknownf4c[slow].unknown00 = rate;
  unknownf4c[slow].unknown04 = time;
  unknownf4c[slow].unknown08 = 0.0f;
}

void BattleCharacter::DeleteSlow(SLOW_PROC_ID slow) {
  unknownf4c[slow].unknown00 = 1.0f;
  unknownf4c[slow].unknown04 = 0.0f;
  unknownf4c[slow].unknown08 = 0.0f;
}

int BattleCharacter::GetAlphaSetID(ALPHA_PROC_ID alpha) {
  int id = alpha;
  if (id > ALPHA_PROC_LAST) {
    return ALPHA_PROC_WEAPON;
  }
  if (id >= 0 && id < ALPHA_PROC_WEAPON) {
    return id;
  }
  if (id >= ALPHA_PROC_WEAPON && id <= ALPHA_PROC_LAST) {
    return id - ALPHA_PROC_WEAPON;
  }
  return -1;
}

// Inferred role: type of the blade changes which the battle starts itself; original name unknown.
inline int BattleCharacter::unknown018() const {
  int type = 3;
  if (!BattleGlobal::get()->unknown65e1_2) {
    type = BattleGlobal::get()->unknown65dc;
  }
  return type;
}

bool BattleCharacter::CheckForceExit(ACTION_ID action) {
  if (unknownf8e_5 && unknownf8e_6) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->m_invalidTarget && unknowncc8 == BLADE_BDAT_ID_UNKNOWN_3EB) {
      if (BladeChangeManager::get()->IsRegister(unknown118)) {
        return true;
      }
      gf::GF_OBJ_HANDLE *driver = unknown002(this)->unknown10;
      int type = unknown018();
      BladeChangeManager::get()->StartBladeChange(driver, unknown118, type, 5, false);
      return true;
    }

    if (((1 << action) & 0x7fbde) != 0 || (IsDriver() && action == ACTION_ID_BLADE_ARTS)) {
      unknownf8e_4 = true;
      return true;
    }
  }
  return false;
}

void BattleCharacter::UpdateInvincible() {
  if (IsBlade()) {
    return;
  }

  if (!m_player && !m_battle) {
    if (!unknownf95_4) {
      unknownf95_3 = gf::GfObjUtil::testInvincible(unknown118);
      unknownf95_4 = true;
    }
    if (unknownf95_3) {
      gf::GfObjUtil::setInvincible(unknown118, true, false);
      return;
    }
  }

  if (!unknownf8e_4) {
    bool isNoDamage = IsNoDamage(false);
    gf::GfObjUtil::setInvincible(unknown118, isNoDamage, isNoDamage);
    if (isNoDamage) {
      return;
    }
  } else {
    gf::GfObjUtil::setInvincible(unknown118, false, false);
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  u32 limit = 0;
  if (parameter->unknown5a4 != 0) {
    f32 maxHp = parameter->GetMaxHP();
    f32 rate = static_cast<f32>(parameter->unknown5a4) * 0.01f;
    limit = static_cast<u32>(maxHp * rate);
  }
  u32 limitHp = IsImmortal(false, nullptr) + limit;
  gf::GfObjUtil::setLimitHP(unknown118, limitHp);
}

void BattleCharacter::LeverReduceProc() {
  if (unknown107c == ACTION_ID_UNKNOWN_0E) {
    const FIGHT_COMBO_DATA *combo = GetCharacterParameterConst(true)->GetFightComboDataConst();
    if ((combo->unknown00 | 1) == 3) {
      const fw::PadData *pad = &fw::PadManager::getControlPadData(0);
      f32 x = pad->unknown1c;
      f32 z = pad->unknown20;
      u32 trigger = pad->unknown04;
      mm::Vec3 stick;
      stick.x = x;
      stick.y = 0.0f;
      stick.z = z;
      if (Misc::CalcLengthXZ(stick) >= 0.7f && Misc::NormalizeXZ(stick)) {
        f32 angle = Misc::CalcAngle(mm::Vec3::unitX, stick, true) + 3.1415927f;
        BattleGlobal::get()->InputLeverGachaStick(angle);
      }
      if (trigger == 0) {
        return;
      }
      auto press = [trigger](u32 mask, int button) {
        if ((trigger & mask) != 0) {
          BattleGlobal::get()->InputLeverGachaButton(static_cast<BattleGlobal::LEVER_GACHA_DATA::BUTTON>(button));
        }
      };
      press(8, 0);
      press(2, 2);
      press(1, 3);
      press(4, 1);
      return;
    }
  }

  BattleGlobal::LEVER_GACHA_DATA &lever = BattleGlobal::get()->unknown5a88;
  lever.unknown00[0] = 0.0f;
  lever.unknown00[1] = 0.0f;
  lever.unknown00[2] = 0.0f;
  lever.unknown00[3] = 0.0f;
  lever.unknown10 = 0xffff;
  lever.unknown12 = 0xffff;
  lever.unknown14 = 0;
  lever.unknown15 = 0;
  lever.unknown16 = false;
}

void BattleCharacter::AddBladeArtsRecast(int chain, f32 rate) {
  BattleCharacter *character = this;
  while (true) {
    if (ChainAttackManager::get()->IsProc(true)) {
      return;
    }
    if (!character->IsDriver()) {
      break;
    }
    character = CharacterManager::get()->GetCharacterConst(character->GetCharacterParameterConst(true)->unknown10);
    if (character == nullptr) {
      return;
    }
  }
  if (!character->IsBlade()) {
    return;
  }

  const char *column = "Param";
  if (character->IsPlayer()) {
    if (!character->IsControlCharacterGroup()) {
      f32 enhance = character->SatisfyEnhanceCondition(326, 0, 0.0f, nullptr, true);
      column = enhance <= 0.0f ? "Param" : "Param2";
    }
  }
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_SP_ARTS_RECAST);
  f32 recast = static_cast<u8>(Bdat::getValCheck(bdat, column, chain, 1));
  character->AddSlotRecast(SLOT_ALL, (rate + 1.0f) * recast, false);
}

void BattleCharacter::AddRecast(f32 recast, bool isRate, int slot) { AddSlotRecast(slot < 0 ? SLOT_ALL : -1 - slot, recast, isRate); }

void BattleCharacter::RegisterDelayVoice(DELAY_VOICE_TYPE type, f32 time, int voice, int group, int priority) {
  if (type == DELAY_VOICE_TYPE_NORMAL) {
    unknowndd0.unknown00 = time * (1.0f / FRAME_RATE) * DELAY_VOICE_TIME_SCALE;
    unknowndd0.unknown02 = priority;
    unknowndd0.unknown04 = group;
    unknowndd0.unknown06 = voice;
  }
}

// The delay voice time is read through a reference: read through `this` (alignment 8), GVN widens the load of unknown00 into one 8-byte load
// that also serves the argument loads of NotifyTrigger (37 instructions against the game's 31 at 0x71000340f0).
void BattleCharacter::DelayVoiceProc() {
  unknown009 &voice = unknowndd0;
  if (voice.unknown00 != 0xffff) {
    int elapsed = unknownf93_6 ? 0 : static_cast<int>(unknowncc0 * unknownf58 * DELAY_VOICE_TIME_SCALE);
    int rest = voice.unknown00 - elapsed;
    if (voice.unknown00 <= elapsed) {
      TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(voice.unknown06), voice.unknown04, voice.unknown02);
      rest = 0xffff;
    }
    voice.unknown00 = rest;
  }
}

bool BattleCharacter::StartBladeSupport(int support) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }

  if (parameter->unknown5df_1 && parameter->m_invalidTarget) {
    gf::GfObjAcc acc(unknown118);
    if (!gf::GfDataBlade::isDummyBlade(acc.getBdatId()) && IsEnableTurnAI()) {
      SetAction(static_cast<ACTION_ID>(0xb), false, false, support, 0.0f);
      return true;
    }
  }
  return false;
}

void BattleCharacter::IsKakuseiEffect(bool &isEnable, bool &isKakusei) const {
  bool kakusei = false;
  bool enable = false;
  if (m_player && BattleGlobal::get()->unknown65df_4) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && !parameter->m_invalidTarget) {
      if (parameter->unknown10 == gf::unknown020) {
        kakusei = unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EB;
      } else {
        kakusei = unknowncc8 == 1;
      }
    } else {
      kakusei = unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EB;
    }
    enable = true;
  }
  isEnable = enable;
  isKakusei = kakusei;
}

bool BattleCharacter::IsGuardReflect(int guard) {
  if (SatisfyEnhanceCondition(guard + ENHANCE_GUARD_REFLECT_UNKNOWN_101, 0, 0.0f, nullptr, true) > 0.0f) {
    return true;
  }

  bool isEnable;
  bool isKakusei;
  IsKakuseiEffect(isEnable, isKakusei);
  return isKakusei;
}

void BattleCharacter::FluctuateTrust(int type, int level) {
  if (!m_player) {
    return;
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_TRUST_UP);
  u32 point = static_cast<u16>(Bdat::getValCheck(bdat, "Point", type, 2));
  if (point == 0) {
    return;
  }

  if (type != 1) {
    AddTrust(point, level);
    return;
  }

  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
  CharacterManager *characterManager = CharacterManager::get();
  for (u8 id : list) {
    characterManager->GetCharacterConst(id)->AddTrust(point, level);
  }
}

bool BattleCharacter::CheckPermitArts(u32 attack) {
  if (!m_player) {
    return false;
  }

  if (unknown107c != ACTION_ID_SP_ATTACK) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr || !parameter->m_invalidTarget) {
      return false;
    }
  }

  if (!BattleGlobal::get()->IsPermitArts(attack)) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return false;
    }
    DataManager *dataManager = DataManager::get();
    u16 flags = dataManager->unknown10758[parameter->unknown1c].unknown104;
    if (!(flags & 2)) {
      return false;
    }
    unknown10c9_1 = (flags & 4) >> 2;
    if (!(flags & 4)) {
      return false;
    }
    if (attack != 0) {
      BattleGlobal::get()->SetPermitArts(attack);
    }
  }
  return true;
}

// Inferred role: character id held by the value of a buff, which is the id plus one (NotifyDamage); original name unknown.
static inline int unknown045(f32 rate) {
  CharacterParameter::unknown009 value;
  value.valueF32 = rate;
  return value.valueU32 - 1;
}

void BattleCharacter::NotifyBuffEnd(int buff, f32 rest, bool isEnd) {
  int last = buff >= 0 ? buff : 22;
  int first = buff >= 0 ? buff : 1;
  for (int i = first; i <= last; i++) {
    if (isEnd && i == 21 && IsDriver()) {
      DIRECT_DAMAGE_DATA data;
      data.unknown00 = nullptr;
      data.unknown10 = 0;
      data.unknown11 = false;
      data.unknown12 = false;
      data.unknown08 = 15;
      data.unknown0c = 0;
      int character = unknown045(rest);
      if (character >= 0 && character < 90) {
        data.unknown00 = CharacterManager::get()->GetCharacterConst(character);
      }
      NotifyDirectDamage(data);
    }
    int index = GetBuffEffectIndex(i);
    if (index >= 0 && index != BUFF_EFFECT_UNKNOWN_7) {
      if (gf::GfGameManager::isPlayEvent()) {
        DeleteEffect(index, -1);
      } else {
        DeleteEffect(index, 5);
      }
    }
  }
}

void BattleCharacter::UpdateTargetLockArrow() {
  int index = GetBuffEffectIndex(11);
  if (index < 0) {
    return;
  }

  u32 &effect = unknown130[index];
  if (effect != 0 && !fw::EffectManager::get()->isExist(effect)) {
    effect = 0;
    unknown70 = mm::Vec3::zero;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || !parameter->IsBuff(11)) {
    return;
  }

  f32 count = GetSyncCount(true);
  f32 time = unknowncd4;
  unknowncd4 = count + time;
  if (effect == 0) {
    if (time < 0.0f) {
      return;
    }
    CreateBuffEffect(11, false);
    unknown70 = mm::Vec3::zero;
  }

  f32 rate;
  if (time < 0.0f) {
    rate = 1.0f;
  } else {
    rate = time * (1.0f / 15.0f);
    if (rate >= 1.0f) {
      rate = 1.0f;
      unknowncd4 -= 60.0f;
    }
  }

  mm::Vec3 position = unknown10;
  f32 height = parameter->unknown30;
  mm::Vec3 targetPosition;
  if (unknown70.unknown003()) {
    f32 value = parameter->GetBuffEffect(11);
    if (value == 0.0f) {
      return;
    }
    int id = unknown045(value);
    const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(id);
    if (target == nullptr) {
      return;
    }
    Misc::GetObjectTransform(target->unknown118, targetPosition, Misc::TRANS_TYPE_POSITION);
    const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
    if (targetParameter != nullptr) {
      targetPosition.y += targetParameter->unknown30 + 0.2f;
    } else {
      targetPosition.y += 2.0f;
    }
    unknown70 = targetPosition;
  } else {
    targetPosition = unknown70;
  }

  position.y += height * 0.8f;
  mm::Vec3 difference = targetPosition;
  difference -= position;
  mm::Vec3 point = difference;
  point *= rate;
  point += position;
  f32 wave = sinf(rate * 3.1415927f);
  f32 rise = mm::clamp(Misc::CalcLengthXZ(difference) * 0.25f, 2.0f, 4.0f);
  point.y += wave * rise;
  fw::EffectManager::get()->updateHateArrow(effect, point, 0.0f, 1.0f, mm::Col4::white);
}

bool BattleCharacter::IsAngry() const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  return parameter != nullptr && parameter->IsAngry();
}

void BattleCharacter::UpdateBuffEffect(int buff) {
  if (buff == BUFF_EFFECT_TARGET_LOCK) {
    UpdateTargetLockArrow();
  } else {
    UpdateEffectPositionScale(buff, nullptr, -1.0f);
  }
}

void BattleCharacter::ResetChangeActionStopSeData() {
  unknown10c4_0 = 0;
  unknown10c5_3 = 0;
}

void BattleCharacter::ReturnBladeChange() {
  SetAction(ACTION_ID_BLADE_CHANGE, false, false, 0, 0.0f);
  unknown107e = ACTION_PHASE_BLADE_CHANGE_RETURN;
}

void BattleCharacter::ReturnBladeArts() {
  SetAction(ACTION_ID_BLADE_ARTS, false, false, 0, 0.0f);
  BladeArtsManager *manager = BladeArtsManager::get();
  if (manager->IsRegister(unknown118)) {
    if (manager->IsBladeStart(unknown118)) {
      unknown107e = 6;
    } else {
      unknown107e = 11;
    }
  } else {
    unknown107e = 7;
  }
}

void BattleCharacter::NotifyChangeAttr(gf::GF_OBJ_HANDLE *handle, u32 attribute, u32 oldAttribute) {
  if (unknown120 == handle || unknown128 == handle) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character != nullptr && !character->IsDead(0)) {
      TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(0x18), attribute, 0);
    }
  }
}

bool BattleCharacter::SetAngry(bool isAngry, f32 time) {
  CharacterParameter *parameter = GetCharacterParameter(false);
  if (parameter == nullptr) {
    return false;
  }

  return parameter->SetAngry(isAngry, time);
}

void BattleCharacter::DispBladeLine(bool isOn, f32 time) {
  if ((isOn || unknownf95_0) && gf::GfObjUtil::getObj(unknown118) != nullptr) {
    gf::GfComAsm *comAsm = gf::GfObjUtil::getObj(unknown118)->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      if (isOn) {
        comAsm->easeIn("S_skinline", time, static_cast<gf::AnimLayer>(6));
      } else {
        comAsm->easeOut("S_skinline", time, static_cast<gf::AnimLayer>(6));
      }
      unknownf95_0 = isOn;
    }
  }
}

ActionCommand *BattleCharacter::GetActionCommand(ACTION_ID action, bool isSet) {
  int num = unknown1078;
  if (num <= 0) {
    return nullptr;
  }

  if (isSet) {
    for (long i = 0; i < num; i++) {
      ActionCommand *command = &unknownfb0[i];
      if (static_cast<s32>(command->unknown10) >= 0 && command->IsProcAction(static_cast<u8>(action))) {
        command->unknown10 |= 0x80000000;
        return command;
      }
    }
  } else {
    for (long i = 0; i < num; i++) {
      ActionCommand *command = &unknownfb0[i];
      if (static_cast<s32>(command->unknown10) >= 0 && command->IsProcAction(static_cast<u8>(action))) {
        return command;
      }
    }
  }

  return nullptr;
}

ActionCommand *BattleCharacter::GetFreeCommand() {
  if (unknown1078 >= COMMAND_NUM) {
    return nullptr;
  }
  ActionCommand *command = &unknownfb0[unknown1078];
  unknown1078++;
  command->Reset();
  return command;
}

bool BattleCharacter::IsRegisterCommand(ActionCommand::COMMAND_TYPE type) const {
  for (int i = 0; i < unknown1078; i++) {
    if (unknownfb0[i].unknown10_0 == type) {
      return true;
    }
  }
  return false;
}

void BattleCharacter::RegisterBladeGuardCommand() {
  if (IsRegisterCommand(ActionCommand::COMMAND_TYPE_BLADE_GUARD)) {
    return;
  }

  ActionCommand *command = GetFreeCommand();
  if (command != nullptr) {
    static_cast<act_cmd::BLADE_GUARD *>(command)->Initialize();
  }
  TalkManager::TRIGGER trigger = static_cast<TalkManager::TRIGGER>(TalkManager::TRIGGER_UNKNOWN_28 - m_player);
  TalkManager::get()->NotifyTrigger(unknownf7d, trigger, 0, 0);
}

void BattleCharacter::ActionCommandBladeArts(const ActionCommand *command, ActionCommand::COMMAND_TYPE type) {
  if ((type == ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE || type == ActionCommand::COMMAND_TYPE_MOVE_LOCK) && unknown107e == ACTION_PHASE_BLADE_ARTS_MOVE) {
    ActionCommandRun(command, type);
  }
}

bool BattleCharacter::IsRescue() const {
  if (unknown107c == ACTION_ID_RESCUE) {
    return true;
  }
  if (unknown107c == ACTION_ID_MOVE && unknown1178 == AI_STATE_ACTIVE && static_cast<ACTION_ID>(unknown1160.unknown00) == ACTION_ID_RESCUE) {
    return true;
  }
  return false;
}

bool BattleCharacter::MoveStop(bool isForce) {
  if (unknown1178 != AI_STATE_ACTIVE || static_cast<ACTION_ID>(unknown1160.unknown00) != ACTION_ID_IDLE || (unknown1180 & AI_FLAG_SCOUT) != 0) {
    return false;
  }
  unknown1180 |= isForce ? AI_FLAG_STOP_FORCE : AI_FLAG_STOP;
  return true;
}

void BattleCharacter::SetScout(bool isScout) {
  if (unknown1178 == AI_STATE_ACTIVE) {
    if (isScout) {
      unknown1180 |= AI_FLAG_SCOUT;
      unknown1174 += AI_SCOUT_TIME;
    } else {
      unknown1180 &= ~AI_FLAG_SCOUT;
    }
  }
}

bool BattleCharacter::IsScout() const { return unknown1178 == AI_STATE_ACTIVE && (unknown1180 & AI_FLAG_SCOUT) != 0; }

gf::GF_OBJ_HANDLE *BattleCharacter::GetRescueTarget() const {
  int target;
  if (unknown107c == ACTION_ID_RESCUE) {
    target = unknown108c;
  } else if (unknown107c == ACTION_ID_MOVE && unknown1178 == AI_STATE_ACTIVE) {
    AI_ACTION_DATA action = GetAIActionData();
    if (static_cast<ACTION_ID>(action.unknown00) != ACTION_ID_RESCUE) {
      return gf::unknown020;
    }
    target = action.unknown04;
  } else {
    return gf::unknown020;
  }

  if (target < 0) {
    return gf::unknown020;
  }
  return gf::GfGameParty::getHandleDriver(target);
}

bool BattleCharacter::IsPause() const { return GetDt(true, true) <= PAUSE_DT; }

f32 BattleCharacter::GetSystemDt() const { return m_systemDt; }

f32 BattleCharacter::GetSystemSyncCount() const { return m_systemDt * FRAME_RATE; }

bool BattleCharacter::IsEnableBladeChangeAction(ACTION_ID actionId) const { return ((1 << static_cast<u8>(actionId)) & BLADE_CHANGE_ACTIONS) != 0; }

void BattleCharacter::EnhanceProc() { EnhanceTimerProc(); }

bool BattleCharacter::IsEnableBattleFace() const { return m_player; }

void BattleCharacter::NotifyHateElse() { SetBladeSupportCondition(BLADE_SUPPORT_CONDITION_HATE_ELSE); }

void BattleCharacter::SetBladeSupportCondition(int condition) {
  if (!IsDriver() || !unknownf8d_1) {
    return;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || parameter->unknown5df_6 || parameter->IsBuff(14)) {
    return;
  }

  gf::GF_OBJ_HANDLE *buddyHandle = parameter->unknown10;
  BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(buddyHandle);
  if (buddy == nullptr || buddy->unknown11a8[condition] > 0.0f) {
    return;
  }
  int byte = condition >> 3;
  int bit = condition & 7;
  if ((buddy->unknown11e0[byte] & (1 << bit)) != 0 || parameter->IsBuff(condition + 1)) {
    return;
  }

  buddy->unknown11e0[byte] |= 1 << bit;
  u32 interval = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF), "Interval", condition + 1, 2));
  buddy->unknown11a8[condition] = interval * (1.0f / 30.0f);
}

void BattleCharacter::ActionCommandEndIdle() {}

void BattleCharacter::ActionCommandPutOutWeapon(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndPutOutWeapon() {}

void BattleCharacter::ActionCommandPutAwayWeapon(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndPutAwayWeapon() {}

void BattleCharacter::ActionCommandKizunaMax(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndKizunaMax() {}

void BattleCharacter::ActionCommandEndAttack() {}

void BattleCharacter::ActionCommandEndArts() {}

void BattleCharacter::ActionCommandBladeChange(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndBladeChange() {}

void BattleCharacter::ActionCommandSpAttack(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndSpAttack() {}

void BattleCharacter::ActionCommandSupport(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndSupport() {}

void BattleCharacter::ActionCommandBladeGuard(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndBladeGuard() {}

void BattleCharacter::ActionRepelled() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0:
    if (SetAnimation(static_cast<ANIM_ID>(0x1c), true, 0, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    TurnTarget(true, true, false);
    TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(9), 0, 0);
    unknownf8e_2 = true;
    phase = 1;
    break;
  case 1:
    if (IsAnimationEnd() || unknownf91_1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    break;
  }
  unknown107e = phase;
}

void BattleCharacter::ActionCommandRepelled(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndRepelled() {}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: whether the reaction or the fight combo keeps a landing character down. User: ActionDown (0x7100041264).
// Without it the combo test stays in eight bits or keeps a mask: written in place with int, u8, u32 or auto, as three tests, a range, a switch or a bool local (12 forms);
// a helper of the combo alone moves the blocks (6 forms).
static inline bool keepsDownOnLanding(int reaction, int combo) { return reaction == 6 || combo == 2 || combo == 3 || combo == 4; }

void BattleCharacter::ActionDown() {
  int reaction = unknown108c >> 16;
  int phase = unknown107e;
  bool isSlow = false;
  bool isRotate = false;

  switch (phase) {
  case 0:
    if (SetAnimation(ANIM_ID_C_DOWN_00, false, 0, 0, true, true) == 1) {
      if (reaction != 7) {
        SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      }
      return;
    }
    unknown066(false, false);
    unknownf8f_7 = false;
    if (unknown10b4 == FLT_MAX) {
      unknown10b4 = unknown10.y;
    }
    phase = 1;
    if (unknownd0.y > -0.01f && unknownd0.y != 0.0f) {
      CalcDownAnimationStepFrame(-0.01f);
    }
    break;
  case 1:
    isRotate = true;
    if (unknownd0.y <= 0.0f || unknownf90_1 || unknownf91_0) {
      SetAnimation(ANIM_ID_C_DOWN_01, false, 0, 0, true, true);
      unknown066(false, false);
      CalcDownAnimationStepFrame(1000000.0f);
      unknown1090 = 0.0f;
      phase = 2;
    } else if (unknownd0.y <= 2.7f) {
      isSlow = true;
    }
    break;
  case 2:
    isRotate = true;
    isSlow = true;
    unknown1090 += GetDt(true, true);
    if (unknown1090 >= 15.0f) {
      SetAnimation(ANIM_ID_C_BOUNCE, false, 0, 0, true, true);
      unknown066(false, false);
      unknown1090 = -1.0f;
      phase = 101;
    } else if (unknownf90_1 || unknownf91_0 || !(unknownf87 < 5)) {
      if (unknown107c == ACTION_ID_UNKNOWN_17 || !(unknownd0.y >= 2.0f)) {
        SetAnimation(ANIM_ID_C_BOUNCE, false, 0, 0, true, true);
        unknown066(false, false);
        m_animationSpeed = 1.0f;
        unknownd0.y = 0.0f;
        DeleteSlow(static_cast<SLOW_PROC_ID>(0));
        phase = 100;
        unknown1090 = 0.0f;
      } else {
        unknownf91_0 = false;
        phase = 0;
      }
    } else {
      CalcDownAnimationStepFrame(1000000.0f);
      if (unknownf90_0 && !IsDead(0)) {
        int combo = GetCharacterParameterConst(true)->GetFightComboDataConst()->unknown00;
        if (!keepsDownOnLanding(reaction, combo) && unknown10.y <= unknown10b4) {
          unknownf8f_7 = true;
          SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
          return;
        }
      }
    }
    break;
  case 100: {
    f32 speed = unknownd0.y;
    bool isPose = false;
    if (speed >= 0.0f && (unknownf90_1 || unknownf91_0) && IsAnimationEnd()) {
      if (speed <= 0.000001f || speed < 2.0f) {
        isPose = true;
      } else {
        SetAnimation(ANIM_ID_C_BOUNCE, false, 0, 0, true, true);
        unknown066(false, false);
      }
    }
    if (!isPose) {
      if (unknownf90_1) {
        unknown1090 += GetDt(true, true);
        if (unknown1090 >= 3.0f) {
          unknown1090 = -1.0f;
          isPose = true;
        }
      } else {
        unknown1090 = 0.0f;
      }
    }
    if (isPose) {
      SetAnimation(ANIM_ID_C_DOWNPOSE, false, 0, 0, true, true);
      unknown066(false, false);
      if (unknown1090 > 0.0f) {
        unknown1090 = 0.0f;
      }
      phase = 101;
    }
    break;
  }
  case 101:
    if (unknown1090 >= 0.0f && (!unknownf90_1 || IsDead(0))) {
      break;
    }
    if (reaction == 4 && GetCharacterParameterConst(true)->GetFightComboDataConst()->unknown00 == 2) {
      break;
    }
  case 102:
    if (unknown1090 >= 0.0f) {
      unknown050();
    }
    unknown10c6_0 = 0;
    SetAnimation(ANIM_ID_C_RISE, false, 0, 0, true, true);
    m_animationSpeed = 1.0f;
    phase = 150;
    break;
  case 150: {
    bool isCancel = IsEnableCancelReaction();
    bool isEnd = IsAnimationEnd();
    if (isCancel) {
      if (!isEnd && !unknownf91_1) {
        if (unknownf8d_3) {
          break;
        }
        gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
        if (comAsm == nullptr || !comAsm->execCmd("C_btidle", gf::ANIM_LAYER_UNKNOWN_0)) {
          break;
        }
        SetAnimationCallback(ANIM_ID_C_BTIDLE, 0, 0, "C_btidle");
      }
    } else if (!isEnd) {
      break;
    }
    if (unknownf8d_3) {
      unknownf8e_4 = true;
      phase = 152;
      break;
    }
  }
  case 151:
    unknownf8f_7 = unknownf90_0;
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  unknown107e = phase;

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  bool isBlow = false;
  f32 step;
  if (isRotate || isSlow) {
    int combo = parameter->GetFightComboDataConst()->unknown00;
    if (reaction == 5 && combo == 3) {
      step = GetDt(false, true) * FRAME_RATE;
      isBlow = isRotate;
    } else {
      isSlow = false;
    }
  }
  if (!isSlow) {
    DeleteSlow(static_cast<SLOW_PROC_ID>(0));
    unknowne0 = 1.0f;
  } else {
    unknown1094_f32 += step;
    f32 time = parameter->GetFightComboDataConst()->unknown08;
    f32 angle = time < 10.0f ? time * 0.1f : fminf(unknown1094_f32 * (1.0f / 6.0f), 1.0f);
    f32 wave = sinf(angle * (3.1415927f * 0.5f));
    f32 minRate = 0.08f / powf(parameter->GetFightComboDataConst()->unknown10, 1.35f);
    RegisterSlow(static_cast<SLOW_PROC_ID>(0), mm::clamp(1.0f - wave * (1.0f - minRate), minRate, 1.0f), -1.0f);
    const BattleGlobal *global = BattleGlobal::get();
    if (global->unknown5b38.get() != nullptr || global->unknown65df_0 || global->unknown5af0.unknown5b00.get() != nullptr || SpAttackManager::get()->unknown08.get() != nullptr) {
      unknowne0 = 0.002f;
    } else {
      unknowne0 = 1.0f;
    }
  }
  bool isBlowRot = isBlow && parameter->IsBlowRot();
  if (isBlowRot) {
    if (!unknown10c9_3) {
      gf::GfObjUtil::setEnableBlowRotateIK(unknown118, true, 0.0f);
      unknown10c9_3 = true;
      fw::EffectManager *manager = fw::EffectManager::get();
      if (unknown130[5] != 0) {
        manager->remove(unknown130[5]);
        unknown130[5] = 0;
      }
      unknown130[5] = manager->create("cmn_000_024", nullptr, true);
      UpdateEffectPositionScale(5, nullptr, GetLaunchEffectScale());
    }
  } else if (unknown10c9_3) {
    FinishLaunchRotate();
  }
  if (isBlowRot) {
    f32 speed = parameter->GetBlowRotSpeed();
    int start = BtlSystemBalanceAccess::get()->unknownb2;
    f32 fadeFrame = BtlSystemBalanceAccess::get()->unknownb3;
    if (unknown10bc >= static_cast<f32>(start)) {
      DeleteEffect(5, fadeFrame);
      f32 minSpeed = static_cast<f32>(BtlSystemBalanceAccess::get()->unknownb4) * mm::DEG_TO_RAD;
      if (fabsf(speed) > minSpeed) {
        f32 degree = (unknown10bc - static_cast<f32>(start)) * (90.0f / static_cast<f32>(fadeFrame)) + 90.0f;
        f32 rate = degree >= 180.0f ? 0.0f : sinf(degree * mm::DEG_TO_RAD);
        speed -= (speed - (speed < 0.0f ? -minSpeed : minSpeed)) * (1.0f - rate);
      }
    }
    f32 angle = unknown10b8 + step * speed;
    if (speed > 0.0f) {
      if (angle >= 6.2831855f) {
        angle -= 6.2831855f;
      }
    } else if (angle <= -6.2831855f) {
      angle += 6.2831855f;
    }
    unknown10b8 = angle;
    f32 offset = speed > 0.0f ? -6.2831855f : 6.2831855f;
    mm::Quat rotation;
    GetObject()->getComponent<gf::GfComModel>()->clacBoneRotateMS(unknownf70, &rotation);
    mm::Vec3 localAxis;
    {
      mm::Vec3 axis;
      parameter->GetBlowRotAxis(axis);
      mm::Quat::inverse(rotation);
      rotation.unknown006(axis, localAxis);
    }
    Misc::Normalize(localAxis);
    mm::Quat blowRotation = mm::unknown025(localAxis, offset + angle);
    gf::GfObjUtil::setBlowRotate(unknown118, blowRotation);
    unknown10bc += step;
    unknownf95_6 = true;
  }
}

void BattleCharacter::ActionCommandDown(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndDown() {}

void BattleCharacter::ActionCommandKnockBack(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndKnockBack() {}

void BattleCharacter::ActionCommandBreak(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndBreak() {}

void BattleCharacter::ActionCommandDead(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndDead() {}

void BattleCharacter::ActionCommandRescue(const ActionCommand *, ActionCommand::COMMAND_TYPE) {}

void BattleCharacter::ActionCommandEndRescue() {}

bool BattleCharacter::CheckIdeaJustLevel(int level) const {
  if (level < 0) {
    return true;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  return static_cast<int>(parameter->GetLevel()) - BtlSystemBalanceAccess::get()->unknownea <= level;
}

void BattleCharacter::AddIdea(u32 idea, u32 point) { gf::SCOM_ADD_IDEA::create(unknown118, idea, point); }

void BattleCharacter::SetNoDamageTime(f32 time) { unknown10e0 = unknown10e0 > time ? unknown10e0 : time; }

void BattleCharacter::SetSuperArmorTime(f32 time) { unknown10e4 = unknown10e4 > time ? unknown10e4 : time; }

void BattleCharacter::SetPerfectAvoidTime(f32 time) { unknown10e8 = unknown10e8 > time ? unknown10e8 : time; }

f32 BattleCharacter::GetArtsDamageRate(const ARTS_DATA::LEVEL_DATA &level) const { return level.unknown00 * 0.01f; }

f32 BattleCharacter::ApplyResistantAttr(f32 damage, int attribute) const {
  if (GetCharacterParameterConst(false)->unknown59e & (1 << attribute)) {
    damage = BtlSystemBalanceAccess::get()->unknown10 * damage;
  }
  return damage;
}

f32 BattleCharacter::GetArtsDamageRate(const ARTS_DATA &data, int level) const { return GetArtsDamageRate(data.unknown90[level - 1]); }

f32 BattleCharacter::GetWeaponAttack(bool isRevised, bool isAverage) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 attack;
  if (isRevised && !isAverage) {
    attack = parameter->unknownb0Data.unknownb4Data.unknownb4 * BtlSystemBalanceAccess::get()->unknown1c;
  } else {
    attack = parameter->unknownb0Data.unknownb4Data.unknownb4;
  }
  if (m_player) {
    int rank = GetTrustRank(-1);
    if (rank != 0) {
      u32 ratio = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_IDEA_TABLE), "WpnRatio", rank, 2));
      attack *= ratio * 0.01f;
    }
  }
  f32 rate = 1.0f;
  CharacterParameter::ENHANCE_DATA data;
  if (parameter->GetEnhanceEffect(data, unknownf7f + 0xda)) {
    rate += data.unknown00;
    DispEnhanceName(data);
  }
  if (parameter->GetEnhanceEffect(data, 0xda)) {
    rate += data.unknown00;
    DispEnhanceName(data);
  }
  attack *= rate;
  f32 range = parameter->unknownb0Data.unknownb4Data.unknownb6 * 0.01f;
  f32 random = isAverage ? 0.0f : ml::mtRandf1(-1.0f, 1.0f);
  return attack * (range * random + 1.0f);
}

f32 BattleCharacter::GetCriticalRate(const ARTS_DATA &data, int kizunaStage) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  u32 percent = parameter->GetCriticalPercent();
  f32 rate = percent * 0.01f;
  if (IsDriver() || IsBlade()) {
    if (kizunaStage < 0) {
      kizunaStage = GetKizunaStage(nullptr);
    }
    int id = Misc::CovertKizunaStageToID(kizunaStage);
    u32 revision = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA), "CriRateRev", id, 2));
    rate *= revision * 0.01f;
    if (IsDriver() && parameter->IsBuff(1)) {
      rate *= parameter->GetBuffEffect(1) * 0.01f + 1.0f;
    }
  }
  f32 artsRate = (data.unknown2c + 100) * 0.01f;
  rate *= artsRate;
  return GetCriticalProbabilityEnhanceRate() + rate;
}

u32 BattleCharacter::CreateElementalComboEffect(int combo) {
  u32 effect = 0;
  if (combo != 0) {
    gf::GfComEffectCaster *caster = GetEffectCaster();
    if (caster != nullptr) {
      gf::GfComProperty *property = GetComPropertyConst();
      if (property != nullptr) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO);
        gf::MsgFxCombo message;
        message.unknown10 = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "Effect", combo, 7));
        if (*message.unknown10 != '\0') {
          gf::GfObj *obj = static_cast<gf::GfObj *>(property->unknown08);
          caster->recieveMessage(obj, message);
          BattleGlobal *global = BattleGlobal::get();
          gf::GF_OBJ_HANDLE *handle = unknown118;
          bool isTarget = global->unknown5af0.unknown5af0 == handle;
          if (message.unknown18 != 0) {
            if (isTarget) {
              global->RegisterElementalComboInvalidSlowEffect(1, message.unknown18, caster);
            }
            effect = message.unknown18;
            caster->startTimer(effect);
          }
          PlaySE(BTL_SE_HIT, combo + 79, nullptr, isTarget);
        }
      }
    }
  }
  return effect;
}

void BattleCharacter::CreateElementalEffect(int effect) {
  gf::GfComEffectCaster *caster = GetEffectCaster();
  if (caster != nullptr) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_EFFECT);
    gf::MsgFxComboBuff message;
    message.unknown10 = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "Effect", effect, 7));
    if (*message.unknown10 != '\0') {
      gf::GfComProperty *property = GetComPropertyConst();
      if (property != nullptr) {
        gf::GfObj *obj = static_cast<gf::GfObj *>(property->unknown08);
        caster->recieveMessage(obj, message);
      }
    }
  }
}

void BattleCharacter::StopAI(f32 time) { unknown11cc = unknown11cc > time ? unknown11cc : time; }

// Inferred role: group asked for a permit, per party and permit input; original name unknown.
static const u8 unknown035[][3] = {{0, 1, 2}, {1, 0, 2}, {2, 0, 1}};

bool BattleCharacter::CheckRequestPermit() {
  if (!IsControlCharacter() || ChainAttackManager::get()->IsProc(false) || BattleGlobal::get()->unknown65e1_6) {
    return false;
  }
  int input;
  if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_16)) {
    if (UIManager::get()->unknown28 || UIManager::get()->unknown20 != gf::unknown020) {
      return false;
    }
    input = 0;
  } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_14)) {
    input = 1;
  } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_15)) {
    input = 2;
  } else {
    return false;
  }
  int partyId = unknown002(this)->unknown1c;
  u32 groupIndex = unknown035[partyId][input];
  if (!DataManager::get()->IsExistRequestPermit()) {
    const GROUP_DATA &group = DataManager::get()->unknown10758[groupIndex];
    if (group.unknown105_5 && group.unknown104_1 && !(group.unknown104_2 & 1)) {
      gf::GF_OBJ_HANDLE *handle = group.unknown00;
      const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
      if (character != nullptr) {
        const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
        if (parameter != nullptr && !parameter->IsBuff(13) && !parameter->IsBuff(14) && (!BladeChangeManager::get()->IsRegister(handle) || BladeChangeManager::get()->IsReceiveLater(handle))) {
          const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown120);
          if (target != nullptr && target->unknown180.IsEnableStartElementalCombo()) {
            DataManager::get()->RequestPermit(groupIndex, unknown120);
            return true;
          }
        }
      }
    }
  }
  BattleGlobal::get()->PlayErrorSE();
  return false;
}

// Inferred role: tests that the arts is one of a blade; original name unknown.
static inline bool unknown059(const ARTS_DATA &data) { return data.unknown02_6 == ARTS_DATA::DATA_TYPE_BLADE || data.unknown02_6 == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL; }

// Inferred role: reads the enhance of one condition, applies the condition to its rate and tells whether it overwrites the damage.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: BattleCharacter::GetDamageEnhanceRate (0x7100054340). Written in place in its loop with a validity flag: 812 instructions against 796; with the rate of the loop passed as value: 795.
static inline bool applyEnhanceCondition(const BattleCharacter *character, const CharacterParameter *parameter, const GROUP_DATA *group, int i, int enhance, f32 &value) {
  CharacterParameter::ENHANCE_DATA data;
  if (!parameter->GetEnhanceEffect(data, enhance)) {
    return false;
  }
  f32 rate = data.unknown00;
  switch (i) {
  case 5:
    if (BattleGlobal::get()->unknown868 > data.unknown04) {
      return false;
    }
    break;
  case 8:
  case 12:
  case 14: {
    int count = 0;
    switch (i) {
    case 8:
      count = BattleGlobal::get()->unknown5b8e;
      break;
    case 12:
      if (group != nullptr && group->unknown105_5) {
        count = group->unknownfc;
      }
      break;
    case 14:
      count = Utility::AI_CheckHpRateCharacterNum(character->unknown118, 100, Utility::CHECK_CHR_NUM_MODE_ENEMY);
      break;
    }
    if (count == 0) {
      return false;
    }
    rate = mm::min(rate * count, data.unknown04 * 0.01f);
    break;
  }
  case 19: {
    f32 lost = 100.0f - parameter->GetHPRate() * 100.0f;
    rate = (powf(rate, lost * 0.5f + 1.0f) + lost) * 0.01f;
    break;
  }
  case 20:
    rate = BattleGlobal::get()->unknown5b80;
    if (rate <= 0.0f) {
      return false;
    }
    break;
  case 21: {
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE);
    int count = 0;
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : list) {
      const BattleCharacter *character = manager->GetCharacterConst(id);
      const CharacterParameter *other = character->GetCharacterParameterConst(true);
      if (other != nullptr && other->GetGender() == gf::GENDER_UNKNOWN_2 && !(other->m_invalidTarget && character->unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_1032)) {
        count++;
      }
    }
    if (count <= 0) {
      return false;
    }
    rate *= count;
    break;
  }
  case 28:
  case 29: {
    int count = 0;
    switch (i) {
    case 28:
      count = parameter->GetEatNum();
      break;
    case 29: {
      mm::mtl::FixedVector<u8, 90> list;
      count = Utility::GetCharacterList(list,
                                        character->unknown118,
                                        Utility::CHECK_CHR_NUM_MODE_FRIEND,
                                        Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
      break;
    }
    }
    if (count == 0) {
      return false;
    }
    rate *= count;
    break;
  }
  case 30:
    rate *= 1.0f - parameter->GetHPRate();
    break;
  }
  value = rate;
  const bool result = data.unknown07_1;
  character->DispEnhanceName(data);
  return result;
}

f32 BattleCharacter::GetDamageEnhanceRate(DAMAGE_ENHANCE_PARAM &param) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  const CharacterParameter *targetParameter = param.unknown00->GetCharacterParameterConst(true);
  u8 combo = targetParameter->GetFightComboDataConst()->unknown00;
  const GROUP_DATA *group = parameter->unknown1c < 0 ? nullptr : &DataManager::get()->unknown10758[parameter->unknown1c];
  bool isKizunaStageMax = GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX;
  bool isOverwrite = false;
  bool isPlayer = IsPlayer();
  f32 total = 1.0f;
  for (int i = 0; i < 31; i++) {
    f32 rate = 0.0f;
    bool flag = false;
    int enhance = -1;
    switch (i) {
    case 0: {
      s8 family = targetParameter->unknown5a7Data.unknown5a8_4;
      if (family != -1) {
        enhance = family + 20;
      }
      break;
    }
    case 1:
      switch (param.unknown1c) {
      case 0:
        enhance = 48;
        break;
      case 3:
        enhance = 50;
        break;
      default:
        enhance = 49;
        break;
      }
      break;
    // Before case 2 and as (combo | 1): the game hoists the two combo tests out of the loop in this order.
    case 17:
      if ((combo | 1) == 3) {
        enhance = 286;
      }
      break;
    case 2:
      enhance = combo == 2 || combo == 3 ? (combo == 2 ? 52 : 53) : -1;
      break;
    case 3:
      if (static_cast<int>(parameter->GetLevel()) < static_cast<int>(targetParameter->GetLevel())) {
        enhance = 55;
      }
      break;
    case 4:
      if (Utility::AI_GetDeadCharacterNum(unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND) > 0) {
        enhance = 56;
      }
      break;
    case 5:
      enhance = 69;
      break;
    case 6:
    case 7: {
      f32 hpRate = parameter->GetHPRate();
      int first;
      int last;
      if (i == 6) {
        first = 59;
        last = hpRate >= 1.0f ? 59 : 68 - static_cast<int>(hpRate * 10.0f);
      } else {
        first = 152 - static_cast<int>(hpRate * 10.0f);
        last = 151;
      }
      for (int hpEnhance = first; hpEnhance <= last; hpEnhance++) {
        CharacterParameter::ENHANCE_DATA data;
        if (parameter->GetEnhanceEffect(data, hpEnhance)) {
          rate += data.unknown00;
          if (!flag) {
            flag = data.unknown07_1;
          }
          DispEnhanceName(data);
        }
      }
      break;
    }
    case 8:
      if (isPlayer && BattleGlobal::get()->unknown5b8e != 0) {
        enhance = 70;
      }
      break;
    case 9:
      if (param.unknown10 != nullptr && !param.unknown10->unknown2d_0) {
        enhance = 74;
      }
      break;
    case 10:
      if (param.unknown00->m_battle) {
        gf::GF_OBJ_HANDLE *handle = param.unknown00->unknown120;
        if (handle != gf::unknown020 && (handle == unknown118 || handle == parameter->unknown10)) {
          enhance = 75;
        }
      }
      break;
    case 11:
      if (isPlayer) {
        enhance = BattleGlobal::get()->unknown65e2_3 ? 76 : 77;
      }
      break;
    case 12:
      if (group != nullptr && group->unknown105_5 && group->unknownfc != 0) {
        enhance = 78;
      }
      break;
    case 13: {
      gf::GF_OBJ_HANDLE *buddyHandle = parameter->unknown10;
      if (buddyHandle != gf::unknown020) {
        int gender = parameter->GetGender();
        gf::DataParamAcc acc(buddyHandle);
        if (gender != acc.getGender()) {
          enhance = 79;
        }
      }
      break;
    }
    case 14:
      enhance = 188;
      break;
    case 15:
      if (isKizunaStageMax) {
        enhance = 252;
      }
      break;
    case 16:
      if (param.unknown08 != nullptr && param.unknown10 != nullptr && unknown059(*param.unknown10)) {
        enhance = 259 + mm::min<u32>(param.unknown08->unknown01_6, 3);
      }
      break;
    case 18: {
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
      CharacterManager *manager = CharacterManager::get();
      for (u8 id : list) {
        const BattleCharacter *character = manager->GetCharacterConst(id);
        if (character->IsDead(0) || character->GetCharacterParameterConst(true)->GetHPRate() <= Utility::GetDyingHpRate()) {
          enhance = 293;
          break;
        }
      }
      break;
    }
    case 19:
      if (param.unknown10 != nullptr && unknown059(*param.unknown10)) {
        enhance = 295;
      }
      break;
    case 20:
      if (m_player) {
        enhance = 298;
      }
      break;
    case 21:
      enhance = 322;
      break;
    case 22:
      if (BattleGlobal::get()->unknown65e0_2 || BattleGlobal::get()->unknown65e0_3) {
        enhance = 301;
      }
      break;
    case 23:
      if (param.unknown10 != nullptr && unknown059(*param.unknown10)) {
        enhance = 303;
      }
      break;
    case 24:
      if (isKizunaStageMax) {
        enhance = 323;
      }
      break;
    case 25:
      if (isKizunaStageMax) {
        enhance = 304;
      }
      break;
    case 26:
      if (param.unknown10 != nullptr && !param.unknown10->unknown2d_0) {
        enhance = 310;
      }
      break;
    case 27:
      if (combo == 2) {
        enhance = 311;
      }
      break;
    case 28:
      if (parameter->GetEatNum() > 0) {
        enhance = 342;
      }
      break;
    case 29:
      enhance = 350;
      break;
    case 30:
      enhance = 368;
      break;
    }

    if (enhance >= 0) {
      f32 value = 0.0f;
      flag = applyEnhanceCondition(this, parameter, group, i, enhance, value);
      rate = value;
    }

    total += rate;
    if (!isOverwrite && rate > 0.0f) {
      isOverwrite = flag;
    }
  }

  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_4, nullptr);
  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_12, nullptr);
  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_13, nullptr);
  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_9, nullptr);
  total += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_10, nullptr);
  if (param.unknown1c == 3 && parameter->IsBuff(8)) {
    total += parameter->GetBuffEffect(8) * 0.01f;
  }
  if (parameter->IsBuff(17)) {
    total += parameter->GetBuffEffect(17) * 0.01f;
  }
  if (m_player) {
    const ARTS_DATA *arts = param.unknown10;
    if (arts != nullptr && unknown059(*arts)) {
      int partyId = parameter->unknown1c;
      f32 pouch = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_11, partyId);
      total += pouch * 0.01f;
    }
    if (BattleGlobal::get()->unknown65e1_4) {
      int kakusei = unknowncc8;
      if (IsDriver()) {
        const BattleCharacter *blade = kakusei == 1 ? CharacterManager::get()->GetCharacterConst(parameter->unknown10) : nullptr;
        kakusei = blade != nullptr ? blade->unknowncc8 : 0;
      }
      if (kakusei == KAKUSEI_BDAT_ID_UNKNOWN_3EA) {
        total += BtlSystemBalanceAccess::get()->unknown30 * 0.01f;
      }
    } else if (BattleGlobal::get()->unknown65de_10) {
      total += BtlSystemBalanceAccess::get()->unknown2e * 0.01f;
    }
  }
  param.unknown20 = isOverwrite;
  return total;
}

f32 BattleCharacter::GetDefenseEnhanceRate(DEFENSE_ENHANCE_PARAM &param) const {
  int kizunaStage = GetKizunaStage(nullptr);
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 total = 1.0f;
  for (int i = 0; i < 5; i++) {
    f32 rate = 0.0f;
    int enhance = -1;
    switch (i) {
    case 0:
      enhance = param.unknown08 + 82;
      break;
    case 1: {
      f32 hpRate = parameter->GetHPRate();
      int last;
      if (hpRate >= 1.0f) {
        last = 132;
      } else {
        last = 141 - static_cast<int>(hpRate * 10.0f);
      }
      for (int hpEnhance = 132; hpEnhance <= last; hpEnhance++) {
        CharacterParameter::ENHANCE_DATA data;
        if (parameter->GetEnhanceEffect(data, hpEnhance)) {
          rate += data.unknown00;
          DispEnhanceName(data);
        }
      }
      break;
    }
    case 2: {
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
      CharacterManager *characterManager = CharacterManager::get();
      for (u8 id : list) {
        BattleCharacter *character = characterManager->GetCharacterConst(id);
        if (character->IsDead(0) || character->GetCharacterParameterConst(true)->GetHPRate() <= Utility::GetDyingHpRate()) {
          enhance = 293;
          break;
        }
      }
      break;
    }
    case 3:
      if (kizunaStage == KIZUNA_STAGE_MAX) {
        enhance = 304;
      }
      break;
    case 4:
      if (kizunaStage == KIZUNA_STAGE_MAX) {
        enhance = 323;
      }
      break;
    }
    if (enhance >= 0) {
      CharacterParameter::ENHANCE_DATA data;
      if (parameter->GetEnhanceEffect(data, enhance)) {
        switch (i) {
        default:
          rate = data.unknown00;
          break;
        case 4:
        case 2:
          rate = data.unknown04 * 0.01f;
          break;
        case 3:
          rate = data.unknown04 * -0.01f;
          break;
        }
        DispEnhanceName(data);
      }
    }
    total *= 1.0f - rate;
  }
  total *= 1.0f - parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_0, nullptr);
  total *= 1.0f - parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_3, nullptr);
  total *= 1.0f - parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_11, nullptr);
  if (parameter->IsBuff(16)) {
    total *= parameter->GetBuffEffect(16) * 0.01f;
  }
  if (parameter->IsBuff(17)) {
    total *= 0.5f;
  }
  if (m_player) {
    int type = param.unknown10 ? DataManager::POUCH_BUFF_TYPE_UNKNOWN_2 : DataManager::POUCH_BUFF_TYPE_UNKNOWN_3;
    int partyId = parameter->unknown1c;
    total *= DataManager::get()->GetPouchBuffParam(type, partyId) * -0.01f + 1.0f;
  }
  return fmaxf(total, 0.0f);
}

// Inferred role: lists the living characters on the side of this one, blades left out; an enemy only counts those in battle. Original name unknown. Used by GetFriendEnhanceRate,
// GetCriticalProbabilityEnhanceRate and AI_ChainAttack.
static inline int unknown076(const BattleCharacter *character, mm::mtl::FixedVector<u8, 90> &list) {
  u32 flags = Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE;
  if (!character->m_player) {
    flags |= Utility::CHARACTER_LIST_BATTLE;
  }
  return Utility::GetCharacterList(list, character->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, flags);
}

f32 BattleCharacter::GetFriendEnhanceRate(int enhance, bool isAny) const {
  mm::mtl::FixedVector<u8, 90> list;
  if (unknown076(this, list) < 1 || list.empty()) {
    return 0.0f;
  }

  CharacterManager *characterManager = CharacterManager::get();
  f32 rate = 0.0f;
  for (u8 id : list) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (enhance == 275) {
      int stage = character->GetKizunaStage(nullptr);
      if (stage != KIZUNA_STAGE_MAX) {
        continue;
      }
    }
    rate += character->SatisfyEnhanceCondition(enhance, 0, 0.0f, nullptr, true);
    if (isAny && rate > 0.0f) {
      break;
    }
  }
  return rate;
}

bool BattleCharacter::CheckRandFriendEnhanceRate(int enhance) const {
  f32 rate = GetFriendEnhanceRate(enhance, false);
  if (rate <= 0.0f) {
    return false;
  }

  return ml::mtRandf1() <= rate;
}

void BattleCharacter::ResetBladeSupportConditionFlag() { __builtin_memset(unknown11e0, 0, sizeof(unknown11e0)); }

void BattleCharacter::AsmCallback(const gf::MsgObjectNotifyAsmCallback &message) {
  u8 animId = unknownf7c;
  switch (animId) {
  case ANIM_ID_C_CHANGE:
  case 26:
  case 25:
  case 24:
  case 22:
  case ANIM_ID_C_DEATHBLOW:
  case ANIM_ID_C_BLADEARTS:
  case ANIM_ID_UNKNOWN_20:
    break;
  default:
    return;
  }

  const char *param = message.unknown10->unknown10;
  gf::GfFadeInfo info;
  if (!gf::GfObjUtil::parseFadeParam(param, &info)) {
    return;
  }

  for (int value : info.unknown08) {
    int id;
    switch (animId) {
    case 25:
    case 26:
    case ANIM_ID_C_CHANGE:
      if (animId == 26) {
        switch (unknown107c) {
        case ACTION_ID_BLADE_ARTS:
        case ACTION_ID_BLADE_CHANGE:
        case ACTION_ID_SP_ATTACK:
          break;
        default:
          continue;
        }
      } else if (unknown107c != ACTION_ID_BLADE_CHANGE) {
        continue;
      }
      id = 0;
      break;
    case 22:
    case 24:
      if (unknown107c != ACTION_ID_BLADE_CHANGE) {
        continue;
      }
      id = 12;
      break;
    case ANIM_ID_C_DEATHBLOW:
      if (unknown107c != ACTION_ID_SP_ATTACK) {
        continue;
      }
      id = Utility::IsThirdCharacter(unknown118) ? 6 : 15;
      break;
    case ANIM_ID_C_BLADEARTS:
      if (unknown107c != ACTION_ID_BLADE_ARTS && unknown107c != ACTION_ID_BLADE_CHANGE) {
        continue;
      }
      id = 13;
      break;
    case ANIM_ID_UNKNOWN_20:
      if (unknown107c != ACTION_ID_BLADE_ARTS) {
        continue;
      }
      id = 13;
      break;
    default:
      continue;
    }

    f32 rate;
    if (info.unknown00 == 0) {
      rate = 1.0f;
    } else {
      rate = 0.0f;
    }
    f32 time = info.unknown04 * (1.0f / 30.0f);
    if (rate >= 1.0f) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(id), 0.0f, 0.0f, false);
    }
    RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(id), rate, time, false);

    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    int isBlade = parameter != nullptr ? parameter->m_invalidTarget : 0;
    if (parameter != nullptr && info.unknown00 == 0 && (id == 13 || id == 15) && isBlade) {
      unknown10c9_6 = true;
    }
    if (id == 0) {
      gf::SCOM_BC_PARTICLE::create(unknown118, 0.5f);
    }
  }
}

void BattleCharacter::FluctuatePartyGauge(int value) {
  if (!m_player) {
    return;
  }

  int partyId = GetGroupIndex();
  DataManager::get()->FluctuatePartyGauge(value, partyId);
}

void BattleCharacter::AddPartyGauge(f32 value) {
  if (!m_player) {
    return;
  }

  int partyId = GetGroupIndex();
  DataManager::get()->AddPartyGauge(value, partyId, true);
}

void BattleCharacter::NotifyFriendDead(int) { PlayCustomVoice(1); }

void BattleCharacter::NotifyDropHealpot() { PlayCustomVoice(3); }

void BattleCharacter::NotifyEnemyAngry(gf::GF_OBJ_HANDLE *) { PlayCustomVoice(7); }

void BattleCharacter::NotifyBackAttack(int) { PlayCustomVoice(10); }

void BattleCharacter::NotifyElementalCombo(gf::GF_OBJ_HANDLE *, int, bool) {
  if (IsBlade()) {
    PlayCustomVoice(13);
  }
}

void BattleCharacter::NotifySufferElementalCombo(int, int) {
  if (IsBlade()) {
    PlayCustomVoice(14);
  }
}

void BattleCharacter::NotifyBuddyFightCombo(gf::GF_OBJ_HANDLE *, int fightCombo) {
  if (!IsCustomVoice(11)) {
    return;
  }
  const CUSTOM_VOICE_DATA *data = GetCustomVoiceData(11, nullptr);
  if (data != nullptr && (data->unknown01 == fightCombo || data->unknown01 == 0)) {
    PlayCustomVoice(11);
  }
}

void BattleCharacter::NotifyBuddySufferFightCombo(int, int fightCombo) {
  if (!IsCustomVoice(12)) {
    return;
  }
  const CUSTOM_VOICE_DATA *data = GetCustomVoiceData(12, nullptr);
  if (data != nullptr && (data->unknown01 == fightCombo || data->unknown01 == 0)) {
    PlayCustomVoice(12);
  }
}

void BattleCharacter::NotifyKillSpAttack() { PlayCustomVoice(9); }

bool BattleCharacter::NotifyBuddyAvoid(int level) {
  if (!IsCustomVoice(6)) {
    return false;
  }
  const CUSTOM_VOICE_DATA *data = GetCustomVoiceData(6, nullptr);
  if (data == nullptr || level < data->unknown01) {
    return false;
  }
  return PlayCustomVoice(6);
}

void BattleCharacter::NotifyLostHateTarget(int) {
  if (!IsCustomVoice(5)) {
    return;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return;
  }
  if (parameter->m_invalidTarget && gf::GfDataBlade::getRole(unknowncc8) == 1) {
    PlayCustomVoice(5);
  }
}

void BattleCharacter::AddKizuna(f32 kizuna) {
  if (kizuna == 0.0f) {
    return;
  }

  int partyId = GetGroupIndex();
  if (DataManager::get()->unknown001(partyId)) {
    DataManager::get()->unknown10758[partyId].unknown001(-1)->AddGauge(kizuna, true);
  }
}

void BattleCharacter::SetKizunaStage(int stage) {
  int partyId = GetGroupIndex();
  if (DataManager::get()->unknown001(partyId)) {
    DataManager::get()->unknown10758[partyId].unknown001(-1)->SetKizunaStage(stage, 0.5f, false);
  }
}

void BattleCharacter::AddKizunaStage(int value) { SetKizunaStage(mm::clamp(GetKizunaStage(nullptr) + value, 0, 6)); }

void BattleCharacter::ScoutProc() {
  if (m_player) {
    return;
  }

  gf::DataParamAcc acc(unknown118);
  int id = acc.getBdatIdEnParam();
  u8 radius = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM), "ScoutJoinRad", id, 1);
  JoinProc(static_cast<f32>(radius), true);
}

f32 BattleCharacter::GetLaunchEffectScale() const {
  f32 scale = static_cast<f32>(unknownf72) * 0.01f;
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter != nullptr) {
    scale *= parameter->unknown28;
  }
  return scale;
}

void BattleCharacter::NotifyAngryStart() {
  PlaySE(BTL_SE_HIT, 0x3c, nullptr, true);
  TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(0x33), 0, 0);
  unknown130[6] = fw::EffectManager::get()->create("cmn_000_025", nullptr, true);
  UpdateEffectPositionScale(6, nullptr, GetLaunchEffectScale());
}

void BattleCharacter::SetActionCallback(ACTION_ID) {}

void BattleCharacter::StartFullBurst(int count) {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);

  if (!parameter->unknown5df_6) {
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (buddy == nullptr || !buddy->m_battle) {
      return;
    }
  }

  unknown10ac = 0;
  unknown10ae = count;
  unknown10b0 = static_cast<f32>(count << 3);
}

void BattleCharacter::ResetActionCommand() {
  int count = unknown1078;
  for (int i = 0; i < count; i++) {
    // The game resets a stack copy of each command (0x2ec4c..0x2ec68), not the stored one.
    ActionCommand command = unknownfb0[i];
    command.Reset();
  }
  unknown1078 = 0;
}

void BattleCharacter::ActionCommandEndRun() {
  if (!unknownf8e_4 && unknown1080 == 0) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
  }
}

void BattleCharacter::UpdateCulling() {
  bool isDisable = unknownf83 != 0;
  gf::GfObjAcc acc(unknown118);
  acc.setCameraFadeDisableForBattle(isDisable);
}

void BattleCharacter::UpdateLaunchEffect() { UpdateEffectPositionScale(5, nullptr, GetLaunchEffectScale()); }

void BattleCharacter::UpdateBuffEffect() {
  UpdateEffectPositionScale(7, nullptr, -1.0f);
  UpdateTargetLockArrow();
  UpdateEffectPositionScale(9, nullptr, -1.0f);
  UpdateEffectPositionScale(10, nullptr, -1.0f);
  UpdateEffectPositionScale(11, nullptr, -1.0f);
  UpdateEffectPositionScale(12, nullptr, -1.0f);
}

void BattleCharacter::SlowProc() {
  f32 time = unknownf93_6 ? 0.0f : unknowncc0;
  SLOW_PROC_DATA &slow = unknownf4c[0];
  f32 rate;
  if (slow.unknown04 == 0.0f) {
    rate = 1.0f;
  } else if (slow.unknown04 > 0.0f) {
    if (time + slow.unknown08 >= slow.unknown04) {
      slow.unknown00 = 1.0f;
      slow.unknown04 = 0.0f;
      slow.unknown08 = 0.0f;
      rate = 1.0f;
    } else {
      slow.unknown08 = time + slow.unknown08;
      rate = mm::min(1.0f, slow.unknown00);
    }
  } else {
    rate = mm::min(1.0f, slow.unknown00);
  }

  unknownf58 = rate;
}

void BattleCharacter::DispElementalEffectUI(int effect) {
  u32 flags = unknown10f4;
  u32 bit = 1u << effect;
  if ((flags & bit) != 0) {
    return;
  }
  unknown10f4 = flags | bit;
  UIManager::get()->DispElementalEffectUI(unknown118, effect);
}

void BattleCharacter::DispReactionUI(int reaction, int resist, const mm::Vec3 *position) {
  if ((reaction == 1 || reaction == 2) && !IsDead(0)) {
    u8 name = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_REACTION), "Name", reaction, 1);
    if (name) {
      u32 textId = name;
      gf::GfMenuObjDamageBuff::OpenParam param;
      param.unknown00 = 2;
      param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
      param.unknown18 = textId;
      switch (resist) {
      case 1:
        param.unknown05 = 1;
        break;
      case 2:
        param.unknown04 = 1;
        break;
      }
      if (position != nullptr) {
        param.unknown20 = *position;
      } else {
        param.unknown20 = unknown10;
        param.unknown20.y += unknown002(this)->unknown38;
      }
      gf::GfMenuObjDamageBuff::open(param);
    }
  }
}

f32 BattleCharacter::GetChainSec() {
  f32 sec = static_cast<f32>(BtlSystemBalanceAccess::get()->unknown68) * (1.0f / 30.0f);
  f32 rate = SatisfyEnhanceCondition(327, 0, 0.0f, nullptr, true);
  return rate > 0.0f ? sec + rate * sec : sec;
}

bool BattleCharacter::IsInvalidDead(bool isIgnoreBattle) const {
  gf::GF_OBJ_HANDLE *handle = unknown118;
  if ((!isIgnoreBattle && !BattleGlobal::get()->IsEnableBattle()) || BattleGlobal::get()->unknown5af0.m_elementalComboImmortal == handle) {
    return true;
  }
  if (!m_player) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(false)) {
    return true;
  }
  if (!BladeArtsManager::get()->IsRegister(handle)) {
    return false;
  }
  s8 party = DataManager::get()->unknown132a0;
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  int partyId = parameter != nullptr ? parameter->unknown1c : -1;
  if (partyId == party && DataManager::get()->unknown132a2 == 3) {
    return true;
  }
  return false;
}

void BattleCharacter::RecoverNextBladeArtsRecast() {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr || !parameter->m_invalidTarget) {
    return;
  }
  const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
  for (int i = 0; i < 3; i++) {
    ARTS_SLOT_DATA *slot = palette->unknown001(i, false);
    if (slot->unknown00_0 == 0) {
      return;
    }
    if (slot->unknown04 < 1.0f) {
      slot->AddRecast(1.0f, true);
      return;
    }
  }
}

bool BattleCharacter::CheckRandSatisfyEnhanceCondition(int enhance, int value, f32 rate, void *param) {
  f32 satisfyRate = SatisfyEnhanceCondition(enhance, value, rate, param, false);
  if (satisfyRate <= 0.0f) {
    return false;
  }
  if (ml::mtRandf1() > satisfyRate) {
    return false;
  }
  DispEnhanceName(unknown1124);
  return true;
}

void BattleCharacter::NotifyGetHateTarget(int id, bool isFirst) {
  if (IsControlCharacter()) {
    PlaySystemSE(BTL_SE_HIT, 0x32, true, false);
  }
  if (!isFirst && IsCustomVoice(4)) {
    int index;
    if (GetCustomVoiceData(4, &index) == nullptr) {
      return;
    }
    if (TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(TalkManager::TRIGGER_UNKNOWN_43 + index), 0, 0)) {
      SetCustomVoiceEndFlag(4, true);
    }
  }
}

void BattleCharacter::StopSE(BTL_SE se, int number) {
  const char *tag = BattleGlobal::get()->GetSeTag(se);
  if (tag == nullptr) {
    return;
  }
  gf::GfComSound *sound = unknown005(this);
  if (sound != nullptr) {
    mm::mtl::FixStr<32> name = unknown006(tag, number);
    sound->stopSe(name.c_str());
  }
}

void BattleCharacter::PlaySystemSE(BTL_SE se, int number, bool isLoop, bool isStream) {
  if (number == 0) {
    return;
  }
  const char *tag = BattleGlobal::get()->GetSeTag(se);
  if (tag == nullptr) {
    return;
  }
  gf::GfComSound *sound = unknown005(this);
  if (sound != nullptr) {
    mm::mtl::FixStr<32> name = unknown006(tag, number);
    sound->playSe2D(name.c_str(), 1.0f, isLoop, isStream);
  }
}

bool BattleCharacter::PlaySE(BTL_SE se, int number, const mm::Vec3 *position, bool isFollow) {
  int attribute = unknownf77_4;
  if (attribute < SE_ATTRIBUTE_NONE) {
    unknownf77_4 = SE_ATTRIBUTE_NONE;
  } else {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter != nullptr) {
      attribute = parameter->GetAttribute();
    }
  }

  bool isPlayed = false;
  if (se != 0 && number != 0) {
    const char *tag = BattleGlobal::get()->GetSeTag(se);
    if (tag != nullptr) {
      gf::GfComSound *sound = unknown005(this);
      if (sound != nullptr) {
        mm::mtl::FixStr<32> name = unknown006(tag, number);
        mm::Vec3 offset;
        if (position == nullptr) {
          offset = mm::Vec3::zero;
        } else {
          offset.x = position->x - unknown10.x;
          offset.y = position->y - unknown10.y;
          offset.z = position->z - unknown10.z;
        }
        int oldAttribute = sound->getAttributeVariable();
        sound->setAttributeVariable(attribute);
        isPlayed = sound->playSe(name.c_str(), 1.0f, offset, isFollow);
        sound->setAttributeVariable(oldAttribute);
      }
    }
  }
  return isPlayed;
}

bool BattleCharacter::SetAnimationNoComplement(ANIM_ID animId, int a, int b, bool) {
  gf::GfComAsm *comAsm = gf::GfObjUtil::getObj(unknown118)->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    const char *state = GetAnimationStateName(animId, a, b);
    if (comAsm->setState(state, gf::ANIM_LAYER_UNKNOWN_0)) {
      SetAnimationCallback(animId, a, b, state);
      return false;
    }
  }
  return true;
}

bool BattleCharacter::IsSlide(bool isIgnoreBladeChange) const {
  if (((1 << unknown107c) & ACTION_FLAGS_SLIDE) != 0) {
    return true;
  }

  gf::GF_OBJ_HANDLE *handle = unknown118;
  if (BladeChangeManager::get()->IsRegister(handle)) {
    if (isIgnoreBladeChange) {
      return false;
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter != nullptr && parameter->m_invalidTarget) {
      return false;
    }
    if (unknown107c == ACTION_ID_BLADE_CHANGE) {
      return false;
    }
  }
  if (BladeArtsManager::get()->IsRegister(handle)) {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter != nullptr && parameter->m_invalidTarget) {
      return false;
    }
    if (unknownf7c != ACTION_ID_ATTACK) {
      return false;
    }
  }
  if (!SpAttackManager::get()->IsRegister(handle)) {
    if (ChainAttackManager::get()->IsProc(false)) {
      return false;
    }
    f32 landHeight = GetLandHeight();
    if (landHeight > unknown10.y + LAND_HEIGHT_NONE) {
      return true;
    }
  }
  return false;
}

static const int unknown057[] = {316, 80, 81};                  // Inferred role: enhances of the attacker for the reactions 3 to 5; original name unknown.
static const int unknown058[] = {158, 157, 153, 154, 155, 156}; // Inferred role: enhances of the defender for the reactions 1 to 6; original name unknown.

f32 BattleCharacter::GetCriticalProbabilityEnhanceRate() const {
  GetCharacterParameterConst(true);
  f32 total = 0.0f;
  for (int i = 0; i < 1; i++) {
    f32 rate = 0.0f;
    switch (i) {
    case 0:
      if (ChainAttackManager::get()->IsProc(true)) {
        mm::mtl::FixedVector<u8, 90> list;
        if (unknown076(this, list) > 0) {
          CharacterManager *manager = CharacterManager::get();
          for (u8 id : list) {
            rate += manager->GetCharacterConst(id)->SatisfyEnhanceCondition(191, 0, 0.0f, nullptr, true);
          }
        }
      }
      break;
    }
    total += rate;
  }
  return total;
}

int BattleCharacter::CheckResistReaction(int reaction, BattleCharacter *attacker, bool isCheck) {
  if (IsSuperArmor(reaction == 1 || reaction == 2 ? 1 : 2)) {
    return 1;
  }
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr) {
    return 1;
  }
  if (parameter->unknownb0Data.unknownb4Data.unknownb9.unknown01 & (1 << (reaction - 1))) {
    return 1;
  }
  if (ChainAttackManager::get()->IsProc(false)) {
    return 1;
  }
  if (parameter->IsBuff(6)) {
    parameter->ClearBuff(6, false);
    return 1;
  }
  if (!isCheck || !CheckRandSatisfyEnhanceCondition(296, 0, 0.0f, nullptr)) {
    if (attacker == nullptr) {
      return 0;
    }
    bool isEnable;
    bool isKakusei;
    if (!isCheck) {
      return 0;
    }
    const CharacterParameter *attackerParameter = attacker->GetCharacterParameterConst(true);
    if (attackerParameter != nullptr) {
      f32 rate = parameter->unknownb0Data.unknownb4Data.unknownb9.unknown00 & (1 << (reaction - 1)) ? BtlSystemBalanceAccess::get()->unknown28 : 1.0f;
      rate += sqrtf(static_cast<u32>(attackerParameter->GetLUK())) * 0.01f;
      rate += sqrtf(static_cast<u32>(parameter->GetLUK())) * -0.01f;
      if (attacker->m_player) {
        if (reaction == 1 || reaction == 2) {
          rate += (attackerParameter->unknown5a7Data.unknown5a8_0 - parameter->unknown5a7Data.unknown5a8_0) * 0.1f;
        }
        if (parameter->IsLevelDiffDamageCorrect()) {
          int attackerLevel = attackerParameter->GetLevel();
          int level = parameter->GetLevel();
          if (level > attackerLevel) {
            int diff = level - attackerLevel;
            u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_LV_REV);
            int top = Bdat::getIdTop(bdat);
            int max = top + static_cast<int>(Bdat::getIdCount(bdat)) - 1;
            int id = mm::clamp<int>(top + diff - 1, top, max);
            u32 revision = static_cast<u16>(Bdat::getValCheck(bdat, "ReactRevHigh", id, 2));
            rate += revision * -0.01f;
          }
        }
      }
      if (reaction >= 3 && reaction <= 5) {
        rate += attacker->SatisfyEnhanceCondition(unknown057[reaction - 3], 0, 0.0f, nullptr, true);
      }
      if (reaction >= 1 && reaction <= 6) {
        rate -= SatisfyEnhanceCondition(unknown058[reaction - 1], 0, 0.0f, nullptr, true);
      }
      if (reaction >= 3 && reaction <= 6) {
        attacker->IsKakuseiEffect(isEnable, isKakusei);
        if (isEnable) {
          rate += 0.5f;
        }
      }
      if (!(ml::mtRandf1() > rate)) {
        return 0;
      }
    } else {
      return 0;
    }
  }
  return 2;
}

bool BattleCharacter::IsSuperArmor(int level) const {
  if (IsNoDamage(false)) {
    return true;
  }
  if (unknown10e4 > 0.0f) {
    return true;
  }
  if (SpAttackManager::get()->IsRegister(unknown118)) {
    return true;
  }
  if (m_player) {
    if (ChainAttackManager::get()->IsProc(false)) {
      return true;
    }
    bool isEnable;
    bool isKakusei;
    IsKakuseiEffect(isEnable, isKakusei);
    if (isKakusei) {
      return true;
    }
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr) {
    return false;
  }
  if (((parameter->unknown5a7Data.m_perfectAvoid & 0x1d) | 2) != 3) {
    int armor = parameter->unknown5a7Data.unknown5a9_5;
    if (armor == 0) {
      return false;
    }
    if (armor < level) {
      return false;
    }
  }
  return true;
}

void BattleCharacter::AttackTimingProc(const ARTS_SLOT_DATA &slot, const ARTS_DATA &data, int hit) {
  if (!unknown1106_1) {
    unknown1106_1 = data.unknown05_3 != 0 ? data.unknown30[hit].unknown01 != 0 : true;
  }

  bool isFinish = true;
  bool isFinishNow = false;
  if (!unknown1106_2) {
    int isLastHit = unknown1106_2;
    int lastLoop = data.unknown0b_4 == 0 ? 0 : data.unknown0b_4 - 1;
    if (!unknownf91_1 || unknownf80 >= lastLoop) {
      bool isOwnAttack = true;
      if (data.unknown02_6 == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL) {
        isOwnAttack = SpAttackManager::get()->IsLastAttackDriver(unknown118) == IsDriver();
      }
      if (isOwnAttack) {
        isLastHit = hit >= (data.unknown05_3 != 0 ? data.unknown18_3 : data.unknown09_3 - 1);
      }
    } else {
      isLastHit = false;
    }
    if (!isLastHit) {
      unknown10d0 = -1.0f;
    } else {
      unknown10d0 = GetChainSec();
      isFinishNow = true;
    }
    unknown1106_2 = isFinishNow;
    isFinish = isFinishNow;
  }

  AttackTimingRactProc(data, hit, unknown128, unknown10cc);

  if (data.unknown10_0 != 0 && BattleGlobal::get()->IsShootBullet(unknown10cc)) {
    if (data.GetHitWeightRate(hit) > 0.0f) {
      int effectType = data.unknown13_4;
      int effect = data.unknown30[hit].unknown03;
      gf::GF_OBJ_HANDLE *handle;
      gf::GfComEffectCaster *caster;
      if (effectType != 0) {
        bool isAlternate = effect > 100;
        handle = GetWeaponObjectHandle(isAlternate);
        caster = gf::unknown196<gf::GfComEffectCaster>(handle);
        if (caster == nullptr) {
          gf::GF_OBJ_HANDLE *other = GetWeaponObjectHandle(!isAlternate);
          gf::GfObj *obj = gf::GfObjUtil::getObj(other);
          if (obj != nullptr) {
            caster = obj->getComponent<gf::GfComEffectCaster>();
            if (caster != nullptr) {
              handle = other;
            }
          }
        }
      } else {
        handle = unknown118;
        caster = gf::unknown196<gf::GfComEffectCaster>(handle);
      }

      if (caster != nullptr) {
        const CharacterParameter *parameter = GetCharacterParameterConst(false);
        mm::Vec3 position;
        mm::Vec3 direction;
        bool isFound = false;
        fw::EffectPoint *point = caster->getEffectPoint();
        if (point != nullptr) {
          static const char *const EFFECT_POINT_NAMES[] = {"EFP_ATK_%03d", "EFP_MZL_%03d", "EFP_WPN_%03d"};
          mm::mtl::FixStr<32> name;
          name.format(EFFECT_POINT_NAMES[effectType], effect);
          int index = point->getPointIndex(name.c_str());
          if (index >= 0 && index < point->getPointCount()) {
            const mm::Mat44 &matrix = point->getPointTransform(index);
            mm::Vec3 offset = matrix.unknown004();
            mm::Vec3 axis(matrix.rows[2][0], matrix.rows[2][1], matrix.rows[2][2]);
            gf::GfObjAcc acc(gf::GfObjUtil::getObj(handle));
            const fw::Transform &transform = acc.getWorldTransform();
            transform.unknown10.unknown006(offset, position);
            transform.unknown10.unknown006(axis, direction);
            mm::Vec3 objPosition;
            Misc::GetObjectTransform(handle, objPosition, Misc::TRANS_TYPE_POSITION);
            position += objPosition;
            isFound = true;
          }
        }
        if (!isFound) {
          position = unknown10;
          position.y += parameter->unknown30 * 0.6f;
          f32 x = parameter->unknown2c * unknown50.x;
          f32 z = parameter->unknown2c * unknown50.z;
          position.x += x;
          position.z += z;
          direction = unknown50;
        }

        int attr = GetArtsAttr(data, unknown10cc);
        EffectManager::get()->CreateBullet(slot.unknown01_6, data, hit, unknown10cc, attr, unknown118, unknown128, position, direction, isFinish);

        u32 bulletEffect = data.unknown11_4;
        if (bulletEffect != 0) {
          u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET_EFFECT);
          int seType = GetSeType(static_cast<u16>(Bdat::getValCheck(bdat, "MuzSePack", bulletEffect, 2)), attr);
          if (seType != 0) {
            u8 number = Bdat::getValCheck(bdat, "MuzSeSlot", bulletEffect, 1);
            if (number) {
              PlaySE(static_cast<BTL_SE>(seType), static_cast<int>(number), &position, true);
            }
          }
        }
      }
    }
  } else {
    AttackProc(slot, data, hit, unknown128, nullptr, nullptr, 0, true);
  }

  if (m_player && IsBlade() && unknownf92_2 && unknownf2c[6] > 0.0f) {
    gf::GfWeapon *weapon = GetWeaponInfo();
    if (weapon != nullptr) {
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_RSC_PC_WPN);
      for (int i = 0; i < 2; i++) {
        u32 rsc = i == 0 ? weapon->getRscRight() : weapon->getRscLeft();
        gf::GF_OBJ_HANDLE *handle = weapon->getCurrentHandles()[i];
        if (rsc != 0 && handle != gf::unknown020 && Bdat::getFlagVal(bdat, "Flag", rsc, "SpMuz") != 0) {
          gf::GfComEffectCaster *caster = gf::unknown196<gf::GfComEffectCaster>(handle);
          if (caster != nullptr) {
            gf::GfComEffectCaster::EffectSetUp setup;
            setup.unknown28 = "cmn_000_026";
            setup.unknown44 = i == 0 ? 3 : 5;
            caster->effectStart(setup, nullptr);
          }
        }
      }
    }
  }

  if (isFinishNow) {
    if (IsControlCharacterGroup()) {
      if (slot.unknown01_3 == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL || (slot.unknown01_3 == ARTS_DATA::DATA_TYPE_BLADE && slot.unknown01_6 == 2)) {
        int attr = GetArtsAttr(data, unknown10cc);
        if (attr >= 1 && attr <= 8) {
          static const u32 VIBRATION[] = {14, 23, 19, 7, 6, 11, 10, 8};
          fw::PadManager::playVibration(ml::PadVibrationInfo(VIBRATION[attr - 1]));
        }
      }
    }
    SatisfyEnhanceCondition(356, 0, 0.0f, nullptr, true);
  }
}

// Inferred role: whether the character stands at position; user AttackTimingRactProc (0x710004cc78).
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Without it: unknown003 of unknown10 - position, of position - unknown10 and through a reference of unknown10, a helper taking both vectors, the comparisons written in place with <= and with >, and
// a free function taking the character (7 forms; the loads of unknown10 then go through its address).
inline bool BattleCharacter::isAt(const mm::Vec3 &position) const { return unknown10.unknown009(position); }

void BattleCharacter::AttackTimingRactProc(const ARTS_DATA &data, int hit, gf::GF_OBJ_HANDLE *target, u32 attack) {
  int reaction = data.unknown30[hit].unknown02;
  switch (reaction) {
  case 30:
  case 31:
    BattleGlobal::get()->SetValidAttackRange(attack, reaction == 31);
    break;
  case 32:
  case 33:
    BattleGlobal::get()->SetShootBullet(attack, reaction == 33);
    break;
  case 41:
  case 42: {
    int range = data.unknown0a_0;
    if (data.unknown0a_0 == 1 || data.unknown0a_0 == 6) {
      mm::Vec3 position;
      mm::Vec3 direction;
      bool isRandom = true;
      if (range == 6) {
        BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
        if (character != nullptr) {
          position = character->unknown10;
          if (!isAt(position)) {
            Misc::CalcDirectionXZ(unknown10, position, direction);
            if (reaction == 42) {
              mm::Vec3 cross;
              Misc::GetCrossDirection(direction, cross, ml::mtRandf1() < 0.5f ? Misc::CROSS_MODE_LEFT : Misc::CROSS_MODE_RIGHT);
              Misc::TurnDirectionAngle(direction, cross, ml::mtRandf1(40.0f * mm::DEG_TO_RAD, 70.0f * mm::DEG_TO_RAD), true);
            }
            isRandom = false;
          }
        }
      }
      if (isRandom) {
        position = unknown10;
        Misc::RandomVector(direction);
      }
      f32 distance = data.unknown24 * GetCharacterParameterConst(false)->unknown28;
      mm::Vec3 offset = direction * distance;
      mm::Vec3 destination = offset + position;
      unknowncdc = Misc::CalcLengthXZ(unknown10, destination) * (1.0f / 10.2f);
      unknownce0 = 1.0f;
      mm::Vec3 turn;
      Misc::CalcDirectionXZ(unknown10, destination, turn);
      TurnDirection(turn, false, false);
    }
    break;
  }
  case 43:
  case 44: {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
    if (character == nullptr) {
      break;
    }
    const CharacterParameter *targetParameter = character->GetCharacterParameterConst(false);
    if (targetParameter == nullptr) {
      break;
    }
    mm::Vec3 position = character->unknown10;
    mm::Vec3 destination;
    mm::Vec3 direction;
    if (reaction != 44) {
      // The game reads the parameter and does not use it.
      GetCharacterParameterConst(false);
      Misc::CalcDirectionXZ(unknown10, position, direction);
      mm::Vec3 vector;
      Misc::GetCrossDirection(direction, vector, Misc::CROSS_MODE_RIGHT);
      mm::Vec3 side = vector;
      Misc::TurnDirectionAngle(side, direction, ml::mtRandf1() * (180.0f * mm::DEG_TO_RAD), true);
      f32 distance = ml::mtRandf1() * 2.0f + targetParameter->unknown2c;
      destination = side * distance;
      destination += position;
      f32 bottom = position.y;
      f32 top = bottom + targetParameter->unknown30 + 1.5f;
      destination.y = ml::mtRandf1() * (top - bottom) + bottom;
      SetPosition(destination, true);
      mm::Vec3 from = destination;
      from.y += GetCharacterParameterConst(false)->unknown38;
      mm::Vec3 to = position;
      to.y += targetParameter->unknown30;
      if (from.y < to.y) {
        to.y = position.y + targetParameter->unknown38;
      }
      direction.x = to.x - from.x;
      direction.y = to.y - from.y;
      direction.z = to.z - from.z;
      Misc::Normalize(direction);
      vector = direction;
      Misc::NormalizeXZ(vector);
      mm::Quat yaw;
      mm::unknown005(yaw, mm::Vec3::unitZ, vector);
      mm::Quat pitch;
      mm::unknown005(pitch, vector, direction);
      unknowna0 = mm::Quat::mul(yaw, pitch);
      unknownf8d_7 = true;
    } else {
      destination = unknownfa0;
      SetPosition(destination, true);
      Misc::CalcDirectionXZ(destination, position, direction);
      SetWarpPostureByDir(direction);
    }
    SetChrCollisionFlag(reaction == 44);
    unknownf90_7 = reaction == 44;
    break;
  }
  case 34: {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    int combo = parameter->unknown5a5;
    if (combo != 0) {
      int attribute = static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO), "Atr", combo, 1));
      BattleGlobal::get()->SetAttackAttr(attack, attribute);
    }
    unknown180.MulRestTimeSpeed(BtlSystemBalanceAccess::get()->unknown46 * 0.01f);
    UIManager::get()->DispSystemMessageUI(this, 3, true);
    break;
  }
  case 35: {
    CharacterParameter *parameter = GetCharacterParameter(false);
    int attribute = ml::mtRand(1, 9);
    parameter->SetOverwriteAttr(attribute);
    break;
  }
  case 36: {
    if (target == gf::unknown020) {
      target = unknown120;
    }
    mm::Vec3 position;
    if (Misc::GetObjectTransform(target, position, Misc::TRANS_TYPE_POSITION)) {
      unknownf8c_5 = false;
      mm::Vec3 direction;
      if (Misc::CalcDirectionXZ(unknown10, position, direction)) {
        TurnDirection(direction, false, false);
      }
    }
    break;
  }
  case 38: {
    int circle = data.unknown19_0;
    EffectManager::get()->CreateCircleEffect(circle, unknown118, target);
    break;
  }
  case 45:
    unknown180.MulRestTimeSpeed(BtlSystemBalanceAccess::get()->unknown44 * 0.01f);
    UIManager::get()->DispSystemMessageUI(this, 4, true);
    break;
  }

  if (!m_player) {
    switch (reaction) {
    case 19: {
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
      f32 range = data.unknown24 * GetCharacterParameterConst(false)->unknown28;
      CharacterManager *manager = CharacterManager::get();
      for (int index : list) {
        BattleCharacter *character = manager->GetCharacterConst(index);
        if (!character->IsAngry() && Misc::CheckInRange(unknown10, character, range, false)) {
          character->SetAngry(true, -1.0f);
        }
      }
      break;
    }
    case 26:
      SummonProc(data.unknownb8_2.unknown00, data.unknown2e_5);
      break;
    case 27: {
      int level = data.unknown90[0].unknown00;
      if (level != 0) {
        gf::GfGameUtil::levelupForEnemy(unknown118, level);
        gf::GfMenuObjDamageValue::OpenParam param;
        param.unknown00 = 6;
        param.unknown20 = unknown10;
        param.unknown20.y += GetCharacterParameterConst(false)->unknown38;
        gf::GfMenuObjDamageValue::open(param);
      }
      break;
    }
    case 28: {
      gf::GfComBehaviorEnemy *behavior = gf::GfObjUtil::getObj(unknown118)->getComponent<gf::GfComBehaviorEnemy>();
      if (behavior != nullptr) {
        behavior->unknown5500 |= 1;
        behavior->unknown5501 |= 2;
      }
      break;
    }
    case 37:
      SetAngry(true, -1.0f);
      break;
    case 39: {
      gf::GfObjAcc acc(unknown118);
      acc.setExtMeshAlpha(0, 0.0f);
      break;
    }
    case 40: {
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
      CharacterManager *manager = CharacterManager::get();
      for (int index : list) {
        const BattleCharacter *character = manager->GetCharacterConst(index);
        u32 enemy = character->unknowncc8;
        if (BtlSystemBalanceAccess::get()->IsSpBenkeiWeapondEnemy(enemy)) {
          BattleGlobal::get()->CreateSpecialEffect(0);
          break;
        }
      }
      break;
    }
    }
  }
}

void BattleCharacter::ActionCommandIdle(const ActionCommand *command, ActionCommand::COMMAND_TYPE type) {
  switch (type) {
  case ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE:
    unknown003(this, command);
    break;
  case ActionCommand::COMMAND_TYPE_MOVE_LOCK:
    unknown004(this, static_cast<const act_cmd::MOVE_LOCK *>(command)->IsTurnTarget());
    break;
  case ActionCommand::COMMAND_TYPE_SUFFER_DAMAGE:
    unknown107e = ACTION_PHASE_UNKNOWN_3;
    unknown10c9_2 = false;
    break;
  case ActionCommand::COMMAND_TYPE_BLADE_GUARD: {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter == nullptr) {
      return;
    }
    if (parameter->m_invalidTarget) {
      SetAction(ACTION_ID_UNKNOWN_12, false, false, 0, 0.0f);
    }
    break;
  }
  default:
    break;
  }
}

void BattleCharacter::ActionCommandAttack(const ActionCommand *command, ActionCommand::COMMAND_TYPE type) {
  if (type == ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE) {
    unknown003(this, command);
  } else if (type == ActionCommand::COMMAND_TYPE_MOVE_LOCK) {
    unknown004(this, true);
  } else if (type == ActionCommand::COMMAND_TYPE_ATTACK_REPELLED) {
    SetAction(ACTION_ID_UNKNOWN_13, false, false, 0, 0.0f);
  }
}

void BattleCharacter::ActionCommandArts(const ActionCommand *command, ActionCommand::COMMAND_TYPE type) {
  if (type == ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE) {
    if (!unknown1105_17) {
      return;
    }
    unknown003(this, command);
  } else if (type == ActionCommand::COMMAND_TYPE_MOVE_LOCK) {
    if (!unknown1105_17) {
      return;
    }
    unknown004(this, static_cast<const act_cmd::MOVE_LOCK *>(command)->IsTurnTarget());
  } else if (type == ActionCommand::COMMAND_TYPE_ATTACK_REPELLED) {
    SetAction(ACTION_ID_UNKNOWN_13, false, false, 0, 0.0f);
  }
}

bool BattleCharacter::CheckAttackAction(ACTION_ID action, bool isIncludeBladeArts) const {
  switch (static_cast<u8>(action)) {
  case ACTION_ID_ATTACK:
  case ACTION_ID_ARTS:
  case ACTION_ID_SP_ATTACK:
    return true;
  case ACTION_ID_BLADE_ARTS: {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    bool isInvalidTarget = false;
    if (parameter != nullptr) {
      isInvalidTarget = parameter->m_invalidTarget;
    }
    return isInvalidTarget | isIncludeBladeArts;
  }
  default:
    return false;
  }
}

f32 BattleCharacter::GetCriticalDamageRate(bool isUnknown) {
  f32 rate = isUnknown ? BtlSystemBalanceAccess::get()->unknown24 : BtlSystemBalanceAccess::get()->unknown20;
  f32 enhance = SatisfyEnhanceCondition(ENHANCE_CRITICAL_DAMAGE_UNKNOWN_46, 0, 0.0f, nullptr, true);
  return NextFloat(rate + enhance);
}

void BattleCharacter::ResetBattleEnd_Attack() {
  unknown1103 = 0;
  unknown10d0 = -1.0f;
  unknown10e8 = 0.0f;
  unknown10ec = 0.0f;
  unknown10e0 = 0.0f;
  unknown10e4 = 0.0f;
  unknown10f0 = 0.7f;
  unknown10f6 = 0;
  unknown1102 = 0;
  unknown1105_0 = 0;
  unknown1105_4 = 0;
  unknown1106_5 = false;
}

u64 BattleCharacter::GetAnimSpecialProcData(ANIM_SPDATA_TYPE type) const {
  if (type != 0) {
    return 0;
  }
  if (unknowndc4.unknown03_0 == ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2) {
    return unknowndcc - unknowndc8;
  }
  return 0;
}

void BattleCharacter::ModifyMoveData_FloatWater() {
  if (unknownf90_3) {
    mm::Vec3 position;
    position.x = unknown10.x + unknownb0.x;
    position.y = unknown10.y + unknownb0.y;
    position.z = unknown10.z + unknownb0.z;
    f32 landHeight = GetPosLandHeight(position, unknownf0 + 5.0f, -1.0f);
    if (!(landHeight > position.y + LAND_HEIGHT_NONE) && unknown10c6_0 == 0) {
      unknownb0.x = 0.0f;
      unknownb0.z = 0.0f;
      GetLandHeight();
    }
  }
}

void BattleCharacter::ResetAllEffect() {
  CharacterParameter *parameter = GetCharacterParameter(false);
  if (parameter != nullptr) {
    parameter->unknown59e = 0;
    parameter->ClearAllBuff();
    parameter->unknownc0.unknown001();
    parameter->SetAngry(false, -1.0f);
  }
  unknown180.Reset(false);
  CancelButtonChallenge();
}

void BattleCharacter::InitializeAttackData(bool isReset) {
  if (isReset) {
    unknown10d4 = -1.0f;
    unknown10db = 0;
    unknown1103 = 0;
    unknown10cc = 0;
    unknown10d0 = -1.0f;
    unknown10e4 = 0.0f;
    unknown10e8 = 0.0f;
    unknown10dc = 0.0f;
    unknown10e0 = 0.0f;
    unknown10f0 = 0.7f;
    unknown10ec = 0.0f;
    unknown10f4 = 0;
    unknown10f6 = 0;
    unknown10fc = -1;
    unknown10fe = -1;
    unknown1100 = 0;
    unknown1101 = 0;
    unknown1102 = 0;
    unknown1104 = -1;
    unknown1105_0 = 0;
    unknown1105_4 = 0;
    unknown1106_3 = 0;
    unknown1106_4 = 0;
    unknown1106_5 = 0;
    unknown1106_6 = 0;
    unknown1106_7 = 0;
    unknown1107_2 = 0;
    unknown1107_3 = 1;
    unknown1107_4 = 0;
  }
  unknown10fa = -1;
  unknown10fb = 0;
  unknown10f8 = 0;
  unknown1106_0 = 0;
  unknown1106_1 = 0;
  unknown1106_2 = 0;
  unknown1107_0 = 0;
  unknown1105_17 = 0;
}

void BattleCharacter::CreateDeadEffect() {
  if (!m_player) {
    return;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    return;
  }
  if (!gf::GfGameManager::isPlayEvent() && unknown130[0] == 0) {
    fw::EffectManager *manager = fw::EffectManager::get();
    u32 effect = manager->create("cmn_000_022", nullptr, true);
    if (effect != 0) {
      unknown130[0] = effect;
      f32 scale = GetCharacterParameterConst(false)->unknown28;
      manager->setParam(effect, unknown10, mm::Vec3(scale, scale, scale));
      unknownd0.z = 0.0f;
      unknownd0.x = 0.0f;
    }
  }
}

void BattleCharacter::NotifyDead(const gf::MsgObjectNotifyDead &message) {
  if (IsControlCharacter()) {
    BattleGlobal *global = BattleGlobal::get();
    if (!global->unknown65de_0) {
      DataManager::get()->SetPartyGauge(0, true);
    } else if (message.unknown08 == 4) {
      global->unknown65df_7 = true;
    } else if (message.unknown08 == 3) {
      if (message.unknown10 != nullptr && message.unknown10->unknown00 == 0x1000032) {
        const CharacterParameter *parameter = GetCharacterParameterConst(false);
        if (parameter != nullptr) {
          u32 maxHp = parameter->GetMaxHP();
          if (message.unknown10->unknown08 >= maxHp) {
            BattleGlobal::get()->unknown65df_7 = true;
          }
        }
      }
    }
  }
  unknown1106_6 = true;
}

void BattleCharacter::FinalizeArtsEffect(bool isFinalize) {
  if (unknown112c != 0) {
    CharacterParameter *parameter = GetCharacterParameter(false);
    parameter->SetArtsEffect(0);
    parameter->unknown5a7Data.unknown5a9_5 = 0;
    if (isFinalize) {
      parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_HP_RATE, 0);
      parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_ETHER_POWER_RATE, 0);
    }
    parameter->ClearBuff(0x16, false);
    if (!Utility::IsThirdCharacter(unknown118)) {
      SetChrCollisionFlag(true);
    }
    unknown112c = 0;
  }
}

void BattleCharacter::SuccessChain(int chain, bool isUnknown) {
  if (ChainAttackManager::get()->IsProc(true)) {
    return;
  }
  if (isUnknown) {
    SatisfyEnhanceCondition(175, GetCharacterParameter(false)->GetMaxHP(), 0.0f, nullptr, true);
  }
  f32 recast = SatisfyEnhanceCondition(176, 0, 0.0f, nullptr, true);
  AddBladeArtsRecast(chain, recast);
  if (m_player) {
    bool isControl = IsControlCharacter();
    BattleGlobal::get()->AddChainCount(isControl);
    if (isControl) {
      UIManager::get()->DispChainUI(unknown118);
      PlaySystemSE(BTL_SE_HIT, 0x46, true, false);
    }
  }
  unknown10d0 = -1.0f;
}

int BattleCharacter::IsActBladeArts(int arts, bool isUnknown) const {
  if (gf::GfDataBlade::isDummyBlade(unknowncc8)) {
    return -1;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (!parameter->unknown5df_1) {
    return -1;
  }
  if (!isUnknown) {
    if (IsControlCharacter() && (UIManager::get()->unknown28 || UIManager::get()->unknown20 != gf::unknown020)) {
      return -1;
    }
  }

  gf::GF_OBJ_HANDLE *buddy = parameter->unknown10;
  gf::GF_OBJ_HANDLE *handle = unknown118;
  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(buddy);
  if (character == nullptr) {
    return -1;
  }
  if (BladeArtsManager::get()->IsRegister(buddy) || BladeArtsManager::get()->IsRegister(handle)) {
    return -1;
  }
  if (BladeChangeManager::get()->IsRegister(buddy)) {
    if (unknown10c6_5 == 2 || !BladeChangeManager::get()->IsReceiveLater(unknown118)) {
      return -1;
    }
  }
  if (SpAttackManager::get()->IsRegister(buddy) || SpAttackManager::get()->IsRegister(handle)) {
    return -1;
  }
  if (parameter->IsBuff(14)) {
    return -1;
  }
  const CharacterParameter *buddyParameter = character->GetCharacterParameterConst(true);
  if (buddyParameter != nullptr && buddyParameter->IsBuff(13)) {
    return -1;
  }
  if (character->unknown10c6_0 != 0) {
    return -1;
  }
  if (character->IsRescue()) {
    return -1;
  }
  if (IsOnSlide() || character->IsOnSlide()) {
    return -1;
  }

  if (arts < 0) {
    arts = -1;
    for (int i = 0; i < 3; i++) {
      const ARTS_SLOT_DATA &slot = GetArtsSlotData(i, false, -1);
      if (slot.unknown00_0 == 0 || (!isUnknown && slot.unknown04 < 1.0f)) {
        break;
      }
      arts = i;
    }
  }

  bool isEnable = false;
  if (arts >= 0) {
    int result = IsEnableArts(-1, arts, 1, CharacterManager::get()->GetCharacterConst(buddy)->unknown120);
    result = ChainAttackManager::get()->unknown19e4_2 ? result & ~0x180 : result;
    if (isUnknown) {
      result &= ~0x1c0;
    }
    isEnable = result == 0;
  }
  if (isEnable) {
    return arts;
  }
  return -1;
}

void BattleCharacter::ManagerUpdate_Attack() {
  f32 dt = unknownf93_6 ? 0.0f : unknowncc0 * unknownf58;
  if (unknown10e0 > 0.0f) {
    unknown10e0 = __builtin_fmaxf(unknown10e0 - dt, 0.0f);
  }
  if (unknown10e4 > 0.0f) {
    unknown10e4 = __builtin_fmaxf(unknown10e4 - dt, 0.0f);
  }
  if (unknown10e8 > 0.0f) {
    unknown10e8 = __builtin_fmaxf(unknown10e8 - dt, 0.0f);
  }
  if (unknown10ec > 0.0f) {
    unknown10ec = unknown10ec - dt;
    if (unknown10ec <= 0.0f) {
      unknown10ec = 0.0f;
      unknown1105_0 = 0;
      unknown1105_4 = 0;
    }
  }
  unknown10f0 = dt + unknown10f0;
  if (unknown10f6 != 0) {
    s16 elapsed = dt * 4096.0f;
    unknown10f6 = unknown10f6 > elapsed ? unknown10f6 - elapsed : 0;
  }
  if (unknown10d0 > 0.0f) {
    unknown10d0 = unknown10d0 - m_systemDt;
  }
}

// Role: true once the kakusei has lasted one and a half times the third blade timer.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ManagerUpdate (0x710002c278). Form tried without it: the balance value used in the expression without a local, 10 differing rows.
static inline bool isKakuseiTimeOver() {
  f32 time = BtlSystemBalanceAccess::get()->unknownb0;
  return BattleGlobal::get()->unknown5b64 >= time * 1.5f;
}

// Role: the higher of two heights.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ManagerUpdate (0x710002c278). Forms tried without it: mm::max gives 1107 instructions against 1093, the ternary in place 1089.
static inline f32 getHigher(f32 a, f32 b) { return a > b ? a : b; }

// Role: the change type while the timer runs.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ManagerUpdate (0x710002c278). Forms tried without it: the ternary in place gives 1092 instructions against 1093, an `if` 6 differing rows.
static inline int getRunningChangeType(bool isLanding) { return isLanding ? 3 : 5; }

// Role: starts the blade change which the battle chooses; called at two places.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: ManagerUpdate (0x710002c278).
inline bool BattleCharacter::startChosenBladeChange(gf::GF_OBJ_HANDLE *blade, bool isRunning) {
  int slot = unknown018();
  int type = 5;
  if (isRunning) {
    type = getRunningChangeType(m_battle && unknownf90_1);
  } else {
    if (unknownf90_1) {
      type = 4;
    }
    BattleGlobal::get()->unknown65df_6 = true;
  }
  if (!BladeChangeManager::get()->StartBladeChange(unknown118, blade, slot, type, false)) {
    return false;
  }
  BattleGlobal::get()->unknown65df_4 = false;
  BattleGlobal::get()->unknown65e1_3 = false;
  unknownf77_1 = 0;
  if (m_battle) {
    SetAction(ACTION_ID_BLADE_CHANGE, false, false, 0, 0.0f);
  }
  return true;
}

void BattleCharacter::ManagerUpdate(const fw::UpdateInfo &updateInfo) {
  unknowncc0 = updateInfo.unknown04;
  m_systemDt = updateInfo.unknown00;
  unknown10c9_0 = false;
  unknown1106_4 = false;
  SetupPosDir();

  bool isRunning = BattleGlobal::get()->unknown65de_0 || BattleGlobal::get()->IsGameOver();
  bool isBattle = m_battle;
  bool isBlade = IsBlade();
  CharacterParameter *parameter = GetCharacterParameter(true);
  f32 height = unknowne8;
  if (isBattle) {
    if (IsInvalidDead(true)) {
      const gf::EnviromentSensor *sensor = GetEnviromentSensor();
      if (sensor->unknown24_2) {
        f32 limit = sensor->m_verticalData.unknownb0.unknown00.y + 1.5f;
        if (height == FLT_MAX) {
          height = limit;
        } else {
          height = getHigher(height, limit);
        }
      }
    }
    bool isFloat = unknownf90_0 || unknownf90_3 || parameter->GetFightComboDataConst()->unknown00 == 4;
    if (isFloat || SpAttackManager::get()->IsRegister(unknown118) || (DataManager::get()->unknown132a2 == 3 && DataManager::get()->unknown132a0 == GetGroupIndex()) ||
        (IsBlade() && unknowncc8 == BLADE_BDAT_ID_UNKNOWN_3EB)) {
      const gf::EnviromentSensor *sensor = GetEnviromentSensor();
      if (sensor->unknown24_1) {
        f32 limit = sensor->m_verticalData.unknown70.unknown00;
        if (isFloat) {
          limit -= 0.05f;
        } else {
          limit -= unknownf0 - 0.05f;
        }
        if (height == FLT_MAX) {
          height = limit;
        } else {
          height = getHigher(height, limit);
        }
      }
    }
  }
  unknownf8 = height;

  if (!isBattle) {
    unknownc0 = mm::Vec3::zero;
    unknownf86 = 0xff;
    unknownf87 = 0;
    unknownf88 = 0;
  } else {
    bool isStill = unknownb0.unknown003();
    f32 frame = updateInfo.unknown04 * FRAME_RATE;
    if (frame < NORMALIZE_LENGTH_MIN) {
      unknownf86 = 0xff;
      unknownf87 = 0;
    } else {
      if (!isStill && !(unknown100 <= NORMALIZE_LENGTH_MIN)) {
        f32 rate = Misc::CalcLengthXZ(unknown10, unknown40) / unknown100 / frame;
        if (rate >= 1.0f) {
          unknownf86 = 0xff;
        } else {
          unknownf86 = static_cast<int>(rate * 255.0f);
        }
      } else {
        unknownf86 = (unknownf7c < 4 || unknownf7c > 6) ? 0xff : 0;
      }
      if (!(unknownb0.y >= 0.0f)) {
        bool isFalling = unknown10.y >= unknown40.y || (unknown10.y - unknown40.y) / unknownb0.y / frame < 0.6f;
        if (isFalling) {
          if (unknownf87 != 0xff) {
            unknownf87++;
          }
        } else {
          unknownf87 = 0;
        }
      } else {
        unknownf87 = 0;
      }
    }

    if (isStill || unknownc0.unknown003()) {
      unknownf88 = 0;
    } else {
      mm::Vec3 move = unknownb0;
      Misc::NormalizeXZ(move);
      mm::Vec3 lastMove = unknownc0;
      Misc::NormalizeXZ(lastMove);
      if (Misc::CalcAngle(move, lastMove, false) < 70.0f * mm::DEG_TO_RAD) {
        unknownf88 = 0;
      } else if (unknownf88 != 0xff) {
        unknownf88++;
      }
    }
    unknownc0 = unknownb0;
  }

  bool isUp = unknownf8e_3;
  unknownb0 = mm::Vec3::zero;
  unknownd94 = 0.0f;
  unknownf91_5 = false;
  unknownf8e_3 = false;
  SlowProc();

  if (isBattle) {
    if (!unknownf93_6) {
      if (!(unknownf86 > 152)) {
        if (unknownf89 != 0xff) {
          unknownf89++;
          unknownf8a = 0;
        }
      } else if (++unknownf8a >= 10) {
        unknownf89 = 0;
        unknownf8a = 0;
      }
    }
  } else {
    unknownf89 = 0;
    if (m_player && !isBlade) {
      if (IsDead(0)) {
        if (isRunning) {
          if (unknown130[0] == 0) {
            if (unknownf90_1) {
              CreateDeadEffect();
            } else {
              f32 landHeight = GetLandHeight();
              f32 y = unknown10.y;
              if (!(y > landHeight + 2.0f)) {
                const gf::EnviromentSensor *sensor = GetEnviromentSensor();
                if (!(sensor->unknown24_2 && y <= sensor->m_verticalData.unknownb0.unknown00.y)) {
                  CreateDeadEffect();
                }
              }
            }
          }
        } else if (!BattleGlobal::get()->IsGameOver()) {
          DIRECT_DAMAGE_DATA data;
          data.unknown00 = nullptr;
          data.unknown11 = false;
          data.unknown12 = false;
          data.unknown08 = 8;
          data.unknown0c = 1;
          data.unknown10 = 1;
          NotifyDirectDamage(data);
          DeleteEffect(0, 0);
        }
      } else {
        gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
        if (comAsm != nullptr) {
          const char *state = comAsm->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
          if (state != nullptr) {
            if (__builtin_strcmp(state + 2, "lure") == 0) {
              if (!unknownf94_6) {
                TalkManager::get()->unknown1576 = true;
                TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(16), 2, 0);
                unknownf94_6 = true;
              }
            } else {
              unknownf94_6 = false;
            }
          }
        }
        DeleteEffect(0, -1);
      }
    }
  }

  if (isBattle) {
    SetupSpecialEnhanceData();
    if (((1ull << unknownf7c) & 0xf00000000ull) == 0) {
      unknownf81_4 = 0;
    }

    gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
    fw::ColiObject *coli = collider->unknown001();
    bool wasLanding = unknownf90_1;
    if (coli != nullptr) {
      bool isLanding = false;
      if (!(unknownd0.y > 0.0f) && !isUp) {
        if (unknownf90_3) {
          f32 landHeight = GetLandHeight();
          if (!(unknown10.y > landHeight + 0.05f)) {
            unknownd0.y = 0.0f;
            unknowne4 = 1.0f;
            isLanding = true;
          }
        } else {
          isLanding = coli->isLanding();
        }
        if (!isLanding && unknownf8 != FLT_MAX) {
          isLanding = unknown10.y <= unknownf8 + 0.05f;
        }
      }
      unknownf90_1 = isLanding;
      if (isLanding) {
        unknownf91_7 = false;
        if (!wasLanding) {
          OnLandCallback(unknownf87 < 5, false);
        } else {
          unknownd0.y = 0.0f;
          unknowne4 = 1.0f;
        }
      }
    } else {
      unknownd0.y = 0.0f;
      unknowne4 = 1.0f;
      unknownf90_1 = true;
      unknownf91_7 = false;
    }
    if (unknownf90_1 && (unknownf91_0 || unknownd0.y == 0.0f) && parameter->GetFightComboDataConst()->unknown00 == 3) {
      parameter->unknownc0.unknown001();
    }
    if (unknownf8f_7 || unknownf90_1) {
      unknown10c = -FLT_MAX;
    } else {
      unknown10c = unknown10c > unknown10.y ? unknown10c : unknown10.y;
    }
  }

  gf::GfGameInsideBattleLock *lock = gf::GfGameInsideBattleLock::get();
  if (lock->unknown20) {
    unknowncd8 -= m_systemDt;
    if (unknowncd8 < 0.0f) {
      bool isInside = m_player ? gf::GfGameInsideBattleLock::isInside(unknown10) : gf::GfGameInsideBattleLock::isInside(unknown118);
      if (!isInside && unknownf8d_4 && !IsControlCharacter()) {
        unknown11e3_7 = false;
        isInside = true;
      }
      f32 time = 0.0f;
      if (isInside) {
        time = ml::mtRandf1() * 2.0f + 4.0f;
      }
      unknowncd8 = time;
      unknownf8d_4 = isInside;
    }
  } else {
    unknowncd8 = 0.0f;
    unknownf8d_4 = false;
  }

  if (unknownf94_3 && !BattleGlobal::get()->unknown65df_4) {
    unknownf94_3 = false;
    unknownf94_4 = false;
  }
  UpdateTarget();
  if (m_player && !isBlade) {
    CheckWeaponDistance(unknown120);
  }
  ManagerUpdate_Attack();
  AlphaAnimation(static_cast<ALPHA_PROC_ID>(17));

  int mode = unknownf77_1;
  if (mode != 0) {
    if (mode == 1) {
      switch (unknown10c6_0) {
      case 2:
      case 4:
      case 5:
      case 6: {
        gf::DataParamAcc acc(unknown118);
        if (acc.getBladeSet(false) != BattleGlobal::get()->unknown65dc) {
          unknowncd0 = 0.0f;
        }
        break;
      }
      default:
        unknowncd0 = 0.0f;
        break;
      }
    } else if (mode == 3) {
      if (BattleGlobal::get()->unknown65de_10) {
        unknowncd0 = 999999.0f;
      } else if (!BattleGlobal::get()->unknown65df_4 || !BattleGlobal::get()->IsEnableBattle() || !CharacterManager::get()->IsExistBattleEnemy(nullptr, gf::unknown020, false) || isKakuseiTimeOver()) {
        unknowncd0 = 0.0f;
      }
    }
    f32 step = unknowncc0;
    if (isRunning && unknowncd0 > step) {
      unknowncd0 -= step;
    } else if (!ChainAttackManager::get()->IsProc(false)) {
      if (mode == 3) {
        if (((1 << unknown107c) & 0xd2) != 0 && !IsDead(0)) {
          if (!startChosenBladeChange(parameter->unknown10, isRunning)) {
            unknowncd0 = 0.01f;
          }
        }
      } else {
        unknowncd0 = 0.0f;
        unknownf77_1 = 0;
      }
    }
  } else if (m_player && unknowncc8 == 1) {
    gf::DataParamAcc acc(unknown118);
    if (acc.getBladeSet(false) == 4 && !ChainAttackManager::get()->IsProc(false) && !BladeChangeManager::get()->IsRegister(unknown118) && !BattleGlobal::get()->unknown65de_10 &&
        (!BattleGlobal::get()->unknown65df_4 || isKakuseiTimeOver())) {
      startChosenBladeChange(parameter->unknown10, isRunning);
    }
  }

  if (unknownf74 != 0) {
    if (isRunning) {
      u32 step = m_systemDt * 60000.0f;
      unknownf74 = unknownf74 > step ? unknownf74 - step : 0;
    } else {
      unknownf74 = 0;
    }
  }

  if (isRunning) {
    unknown180.Update(GetSyncCount(false));
  } else if (isBattle) {
    unknown180.UpdateElementalComboEffect(GetSyncCount(false));
  } else {
    unknown180.Reset(true);
  }

  int limit = -1;
  if (isRunning) {
    u32 count = gf::GfQuestManager::getReduceHpQuestMax();
    for (u32 i = 0; i < count; i++) {
      gf::QuestID quest = gf::GfQuestManager::getReduceHpQuest(i);
      if (quest.empty()) {
        continue;
      }
      limit = gf::GfQuestTask::getReduceHpObj(quest, unknown118);
      if (limit != 0) {
        break;
      }
      limit = -1;
    }
  } else if (!isBattle) {
    limit = 0;
  }
  if (limit >= 0) {
    SetLimitHP(limit);
  }

  if (gf::GfGameManager::isPlayEvent()) {
    for (int i = 0; i < EFFECT_ID_NUM; i++) {
      DeleteEffect(i, -1);
    }
  }
  WriteBackChrCollisionFlag();
}

void BattleCharacter::PreManagerUpdate(const fw::UpdateInfo &) {
  unknown30 = unknown10;
  unknown10f4 = 0;
  unknown168 = nullptr;
  unknownf8c_1 = false;
  unknownf8c_3 = false;
  unknownf91_6 = false;
  if (!m_battle) {
    unknownf82 = 0;
    return;
  }
  bool isEnableBattle = BattleGlobal::get()->IsEnableBattle();
  gf::GF_OBJ_HANDLE *handle = unknown118;
  if (!isEnableBattle) {
    unknownf82 |= 1;
  } else {
    unknownf82 &= 0xfe;
  }
  if (unknownf82 & 2) {
    if (!BladeChangeManager::get()->IsRegister(handle)) {
      unknownf82 &= 0xfd;
    }
  }
  if (unknownf82 & 4) {
    if (!BladeArtsManager::get()->IsRegister(handle)) {
      unknownf82 &= 0xfb;
    }
  }
  if (unknownf82 & 8) {
    if (!SpAttackManager::get()->IsRegister(handle)) {
      unknownf82 &= 0xf7;
    }
  }
}

// Inferred role: gets the arts palette of the cached parameter without testing it for null; original function name unknown.
// The call form through GetCharacterParameterConst gives 22 instructions for GetSupportSlotData (0x7100031520) against the game's 25: the
// null parameter of an invalid id is simplified away. Written out in a helper that calls the palette, the null path stays.
static const ARTS_PALETTE_DATA *unknown008(const BattleCharacter *character, int index) {
  const CharacterParameter *parameter = character->unknown168;
  if (parameter == nullptr && character->unknownf6a >= 0) {
    parameter = DataManager::get()->GetCharacterParameterConst(character->unknownf6a);
    character->unknown168 = parameter;
  }
  return parameter->GetArtsPaletteDataConst(index);
}

const ARTS_SLOT_DATA &BattleCharacter::GetSupportSlotData(int slot) const { return *unknown008(this, -1)->GetSupportSlotDataConst(slot); }

const ARTS_SLOT_DATA &BattleCharacter::GetArtsSlotData(int slot, bool isTalent, int index) const { return unknown008(this, index)->GetSlotDataConst(slot, isTalent); }

// Ruling 8: where ActionBladeArts and ActionSpAttack need the arts of a slot but not the slot data, they call GetArtsSlotData and GetArtsData in place of this function.
// With the call, ActionBladeArts gives 2680 instructions against 2679 and ActionSpAttack 2877 against 2877 with other code.
void BattleCharacter::GetSlotArtsData(ARTS_DATA &data, int slot, bool isTalent, int index) const { unknown008(this, index)->GetSlotDataConst(slot, isTalent).GetArtsData(data); }

void BattleCharacter::GetObjectNearPosition(const mm::Vec3 &first, const mm::Vec3 &second, f32 scale, mm::Vec3 &position, mm::Vec3 *directionOut) const {
  mm::Vec3 direction;
  Misc::CalcDirectionXZ(second, first, direction);
  mm::Vec3 nearPosition;
  nearPosition.x = direction.x * scale;
  nearPosition.y = direction.y * scale;
  nearPosition.z = direction.z * scale;
  nearPosition.x += second.x;
  nearPosition.y += second.y;
  nearPosition.z += second.z;
  if (directionOut != nullptr) {
    *directionOut = direction;
  }
  position = nearPosition;
}

void BattleCharacter::ExitSendPowerProc(f32 time) {
  if (unknown10a0 < 0) {
    return;
  }
  if (unknown10a0 == 0) {
    unknown10a0 = -1;
    unknown10a4 = 1.0f;
    unknown10a8 = 0.0f;
  } else if (unknown10a0 == 1 || unknown10a0 == 2) {
    unknown10a0 = 3;
    unknown10a4 = time;
  }
}

bool BattleCharacter::IsEnableSpeakVoice() const {
  bool isEnable = false;
  if (!IsDead(0)) {
    if (unknown10c6_0 == 0) {
      isEnable = true;
    }
  }
  return isEnable;
}

const BattleCharacter::ACTION_FUNC_DATA BattleCharacter::m_aActionFuncList[] = {
    {&BattleCharacter::ActionIdle, &BattleCharacter::ActionCommandIdle, &BattleCharacter::ActionCommandEndIdle},
    {&BattleCharacter::ActionPutOutWeapon, &BattleCharacter::ActionCommandPutOutWeapon, &BattleCharacter::ActionCommandEndPutOutWeapon},
    {&BattleCharacter::ActionPutAwayWeapon, &BattleCharacter::ActionCommandPutAwayWeapon, &BattleCharacter::ActionCommandEndPutAwayWeapon},
    {&BattleCharacter::ActionRun, &BattleCharacter::ActionCommandRun, &BattleCharacter::ActionCommandEndRun},
    {&BattleCharacter::ActionKizunaMax, &BattleCharacter::ActionCommandKizunaMax, &BattleCharacter::ActionCommandEndKizunaMax},
    {&BattleCharacter::ActionAttack, &BattleCharacter::ActionCommandAttack, &BattleCharacter::ActionCommandEndAttack},
    {&BattleCharacter::ActionArts, &BattleCharacter::ActionCommandArts, &BattleCharacter::ActionCommandEndArts},
    {&BattleCharacter::ActionBladeArts, &BattleCharacter::ActionCommandBladeArts, &BattleCharacter::ActionCommandEndBladeArts},
    {&BattleCharacter::ActionBladeChange, &BattleCharacter::ActionCommandBladeChange, &BattleCharacter::ActionCommandEndBladeChange},
    {&BattleCharacter::ActionSpAttack, &BattleCharacter::ActionCommandSpAttack, &BattleCharacter::ActionCommandEndSpAttack},
    {&BattleCharacter::ActionSupport, &BattleCharacter::ActionCommandSupport, &BattleCharacter::ActionCommandEndSupport},
    {&BattleCharacter::ActionBladeGuard, &BattleCharacter::ActionCommandBladeGuard, &BattleCharacter::ActionCommandEndBladeGuard},
    {&BattleCharacter::ActionRepelled, &BattleCharacter::ActionCommandRepelled, &BattleCharacter::ActionCommandEndRepelled},
    {&BattleCharacter::ActionDown, &BattleCharacter::ActionCommandDown, &BattleCharacter::ActionCommandEndDown},
    {&BattleCharacter::ActionKnockBack, &BattleCharacter::ActionCommandKnockBack, &BattleCharacter::ActionCommandEndKnockBack},
    {&BattleCharacter::ActionBreak, &BattleCharacter::ActionCommandBreak, &BattleCharacter::ActionCommandEndBreak},
    {&BattleCharacter::ActionDead, &BattleCharacter::ActionCommandDead, &BattleCharacter::ActionCommandEndDead},
    {&BattleCharacter::ActionRescue, &BattleCharacter::ActionCommandRescue, &BattleCharacter::ActionCommandEndRescue},
};

void BattleCharacter::PlayArtsSE(int number) {
  if (number != 0) {
    BTL_SE type = static_cast<BTL_SE>(unknownf78_0);
    if (PlaySE(type, number, nullptr, false)) {
      unknown10c5_3 = number;
      unknown10c4_0 = type;
    }
  }
}

void BattleCharacter::UpdateBladeGuardEffect(const mm::Vec3 *position) {
  if (unknown130[3] == 0) {
    return;
  }
  fw::EffectManager *manager = fw::EffectManager::get();
  if (!manager->isExist(unknown130[3])) {
    unknown130[3] = 0;
    return;
  }

  mm::Vec3 effectPosition;
  Misc::GetNodePosition(unknown118, unknownc30.c_str(), effectPosition);
  effectPosition.x = unknown10.x;
  effectPosition.z = unknown10.z;
  const f32 rate = unknown002(this)->unknown28;
  mm::Vec3 scale(rate, rate, rate);
  f32 rotation;
  if (position != nullptr) {
    mm::Vec3 direction;
    direction.x = position->x - unknown10.x;
    direction.y = position->y - unknown10.y;
    direction.z = position->z - unknown10.z;
    Misc::NormalizeXZ(direction);
    rotation = Misc::CalcRotY(direction);
    unknown10dc = rotation;
  } else {
    rotation = unknown10dc;
  }
  mm::Vec3 effectRotation(0.0f, rotation, 0.0f);
  manager->setParam(unknown130[3], effectPosition, effectRotation, scale);
}

void BattleCharacter::AimIKProc() {
  bool isAim = false;
  if ((unknownf7c == ANIM_ID_C_ATTACK || unknownf7c == ANIM_ID_UNKNOWN_13 || unknownf7c == ANIM_ID_C_DEATHBLOW || unknownf7c == ANIM_ID_UNKNOWN_20) && unknowndc3_7) {
    int number = unknowncb4;
    if (number > static_cast<int>(unknowndc2_3) || (number == static_cast<int>(unknowndc2_3) && GetAnimationFrame() >= static_cast<u32>(unknowndc2_7))) {
      unknowndc3_7 = false;
    } else if (number > static_cast<int>(unknowndc0_7) || (number == static_cast<int>(unknowndc0_7) && GetAnimationFrame() >= static_cast<u32>(unknowndc1_3))) {
      BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown128);
      if (target != nullptr) {
        mm::Vec3 position = unknown10;
        position.y += GetCharacterParameterConst(true)->unknown30 * 0.5f;
        mm::Vec3 targetPosition;
        if (!Misc::GetNodePosition(unknown128, target->unknownc30.c_str(), targetPosition)) {
          targetPosition = target->unknown10;
          targetPosition.y += target->GetCharacterParameterConst(true)->unknown38;
        }
        mm::Vec3 front = unknown50;
        mm::Vec3 direction;
        direction.x = targetPosition.x - position.x;
        direction.y = targetPosition.y - position.y;
        direction.z = targetPosition.z - position.z;
        Misc::Normalize(direction);
        mm::Vec3 flat(direction.x, front.y, direction.z);
        Misc::Normalize(flat);
        unknowndbc = Misc::CalcAngle(front, flat, true) * -mm::RAD_TO_DEG;
        unknowndb8 = mm::asin(mm::clamp(direction.y, -1.0f, 1.0f)) * -mm::RAD_TO_DEG;
        isAim = true;
      }
    }
  }

  if (unknowndc0_0 == 3 || unknowndc0_0 == 0) {
    unknowndc0_0 = isAim;
  } else {
    unknowndc0_0 = isAim ? 2 : 3;
  }
}

// Inferred role: takes the alpha of the driver's proc once the own one has ended; original name unknown.
static inline void unknown032(BattleCharacter::ALPHA_PROC_DATA &data, const BattleCharacter::ALPHA_PROC_DATA &source) {
  if (data.unknown0c <= 0.0f) {
    data.unknown04 = data.unknown08 = source.unknown08;
  }
}

void BattleCharacter::WeaponMountProc() {
  unknownf92_3 = false;
  if (GetDriverType() == 2) {
    return;
  }

  gf::OPTMNT type = gf::GfMountManager::getMountType(unknown118, gf::GFATTACH_UNKNOWN_0);
  if (type == gf::OPTMNT_UNKNOWN_0) {
    return;
  }

  bool isMount = IsBlade() ? type == gf::OPTMNT_UNKNOWN_3 : type != gf::OPTMNT_UNKNOWN_3;
  if (!unknownf92_2 && isMount) {
    unknownf92_3 = true;
    f32 rate = -1.0f;
    gf::GfGameMount *mount = gf::GfMountManager::getMount(gf::GfObjUtil::getMountHandle(unknown118, gf::GFATTACH_UNKNOWN_0));
    if (mount != nullptr) {
      const gf::GfWeapon *weapon = mount->m_weapon;
      for (u32 i = 0; i < 10; i++) {
        gf::GF_OBJ_HANDLE *handle = weapon->getCurrentHandles()[i];
        if (handle != gf::unknown020) {
          rate = Misc::GetVolumeFadeAlphaRate(handle);
        }
      }
    }
    unknownf2c[6] = rate;

    if (!BladeChangeManager::get()->IsRegister(unknown118)) {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        gf::GF_OBJ_HANDLE *driverHandle = parameter->unknown10;
        const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
        if (driver != nullptr) {
          unknown032(unknowndd8[12], driver->unknowndd8[12]);
          unknown032(unknowndd8[13], driver->unknowndd8[13]);
          unknown032(unknowndd8[15], driver->unknowndd8[15]);
        }
      }
    }
  }
  unknownf92_2 = isMount;

  if (!isMount || IsBlade()) {
    return;
  }

  switch (unknownf76_6) {
  case 1:
    if (type == gf::OPTMNT_UNKNOWN_2 || unknownf8d_3) {
      return;
    }
    gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_2);
    break;
  case 2:
    if (type == gf::OPTMNT_UNKNOWN_1) {
      return;
    }
    gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_1);
    break;
  default:
    return;
  }
  gf::GfObjUtil::resetWeaponMotion(unknown118, gf::OPTMNT_UNKNOWN_FFFFFFFF);
}

void BattleCharacter::ModifyMoveData_NotOnLandHorz() {
  if (m_player && !IsBlade() && !unknownf90_1) {
    mm::Vec3 move = unknownb0;
    if (move.z != 0.0f || move.x != 0.0f) {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        f32 distance = parameter->unknown2c;
        mm::Vec3 position = unknown10;
        f32 y = position.y + move.y;
        f32 height = GetLandHeight() + BtlSystemBalanceAccess::get()->unknowna6 * 0.01f;
        if (height >= unknown110) {
          unknown110 = height;
          unknown114 = 3.0f;
        } else if (unknown114 > 0.0f) {
          unknown114 -= GetDt(true, true);
        } else {
          unknown110 = height + (unknown110 - height) * 0.92f;
        }
        const f32 limit = unknown110;
        if (y <= limit) {
          return;
        }

        mm::Vec3 direction = move;
        if (!Misc::NormalizeXZ(direction)) {
          return;
        }
        f32 radius = distance * 0.8f;
        f32 length = Misc::CalcLengthXZ(move);
        int count = length / (radius * 0.5f);
        mm::clampRef(count, 1, 5);
        length = count <= 1 ? length : length / static_cast<f32>(count);
        fw::ColiCheckConfig config;
        config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
        config.unknown04 = 0xfffffff6;
        config.unknown10 = 0;
        f32 checkHeight = radius + limit;
        for (int i = 0; i < count; i++) {
          distance += length;
          mm::Vec3 checkPosition = position + direction * distance;
          checkPosition.y = checkHeight;
          // A block of its own after checkPosition, or jump threading copies the cleanup of the result.
          {
            fw::TColiCheckResult<256> result;
            if (fw::ColiCheck::testSphereChara(result, checkPosition, radius, config)) {
              f32 offset = length * i;
              unknownb0.x = direction.x * offset;
              unknownb0.z = direction.z * offset;
              break;
            }
          }
        }
        return;
      }
    }
  }
  unknown110 = -FLT_MAX;
  unknown114 = -1.0f;
}

void BattleCharacter::ModifyMoveData_FlyHeight() {
  if (!unknownf8f_7 || IsDead(0) || unknownf91_6 || (unknownf91_7 && unknownf92_1) || (ACTION_FLAGS_UNKNOWN_3F020 & (1 << unknown107c)) != 0) {
    return;
  }

  f32 height = GetLandHeight();
  const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown120);
  if (target != nullptr) {
    f32 targetHeight = target->GetLandHeight();
    height = height < targetHeight ? targetHeight : height;
  }
  height += unknownec;
  if (unknowne8 != FLT_MAX) {
    height = height > unknowne8 ? height : unknowne8;
  } else {
    const gf::EnviromentSensor *sensor = GetEnviromentSensor();
    if (sensor->unknown24_2) {
      f32 deadHeight = sensor->m_verticalData.unknownb0.unknown00.y + 0.5f;
      height = height > deadHeight ? height : deadHeight;
    }
  }

  f32 difference = height - (unknown10.y + unknownb0.y);
  if (fabsf(difference) > NORMALIZE_LENGTH_MIN) {
    f32 count = GetSyncCount(true);
    f32 minimum = count * 0.01f;
    if (!(fabsf(difference) <= minimum)) {
      f32 maximum = count * 0.2f;
      f32 move = mm::clamp(fabsf(difference) * 0.2f, minimum, maximum);
      unknownb0.y += difference < 0.0f ? -move : move;
    } else {
      unknownb0.y += difference;
    }
  }
}

void BattleCharacter::ModifyMoveData_AttackTarget() {
  if (!unknownf8e_1) {
    return;
  }

  mm::Vec3 position;
  mm::Vec3 direction;
  gf::GF_OBJ_HANDLE *target = unknown128;
  if (!GetObjectNearPosition(unknown118, target, position, nullptr, &direction)) {
    return;
  }

  mm::Plane plane;
  plane.set(position, direction);
  position = unknown10;
  direction.x = position.x + unknownb0.x;
  direction.z = position.z + unknownb0.z;
  direction.y = position.y;
  if (!(Misc::CalcLengthXZ(position, direction) > 0.01f)) {
    return;
  }

  mm::Line line;
  line.unknown00 = position - direction;
  line.unknown00.unknown006();
  const mm::Vec3 start(position.x, position.y, position.z);
  line.unknown10 = direction;
  mm::Vec3 point;
  if (!plane.unknown003(point, line)) {
    return;
  }
  mm::Vec3 fromStart = point - start;
  if (fromStart.unknown005(point - direction) <= 0.0f) {
    unknownb0.x = fromStart.x;
    unknownb0.z = fromStart.z;
  }
}

// Inferred role: whether the ground at the position is lower than the land height by a slope over the limit seen from the length; original name unknown.
static inline bool unknown030(const BattleCharacter *character, const mm::Vec3 &position, f32 length, f32 landHeight) {
  f32 size = fmaxf(length, 0.5f);
  f32 height = character->GetPosLandHeight(position, size, size + 2.5f);
  if (height >= landHeight) {
    return false;
  }
  return atanf((landHeight - height) / length) >= 44.8f * mm::DEG_TO_RAD;
}

// Inferred role: stops the horizontal move and keeps the position over the land height; original name unknown.
static inline void unknown031(mm::Vec3 &move, const mm::Vec3 &position, f32 landHeight) {
  move.x = 0.0f;
  move.z = 0.0f;
  if (position.y + move.y < landHeight) {
    move.y = landHeight - position.y + 0.001f;
  }
}

void BattleCharacter::ModifyMoveData_CheckFall() {
  if (!unknownf8e_2 || unknownf8f_7) {
    return;
  }

  mm::Vec3 move = unknownb0;
  if (Misc::CalcLengthXZ(move) <= NORMALIZE_LENGTH_MIN) {
    return;
  }

  mm::Vec3 position = unknown10;
  mm::Vec3 direction = move;
  Misc::NormalizeXZ(direction);
  f32 radius = fmaxf(GetCharacterParameterConst(true)->unknown2c * 0.65f, 0.1f);
  mm::Vec3 checkPosition;
  f32 length = Misc::CalcLengthXZ(move);
  f32 distance = radius > length ? radius : length;
  checkPosition = direction * distance;
  checkPosition += position;
  f32 landHeight = GetLandHeight();
  if (!unknown030(this, checkPosition, distance, landHeight)) {
    return;
  }

  if (distance < 3.0f && !unknown030(this, direction * 3.0f + position, 3.0f, landHeight)) {
    return;
  }

  if (radius >= length) {
    unknown031(unknownb0, position, landHeight);
    return;
  }

  mm::Vec3 low = position;
  mm::Vec3 high = checkPosition;
  int i = 0;
  do {
    if (distance < 0.02f) {
      break;
    }
    mm::Vec3 middle = (low + high) * 0.5f;
    if (unknown030(this, middle, Misc::CalcLengthXZ(position, middle), landHeight)) {
      high = middle;
    } else {
      low = middle;
    }
    distance *= 0.5f;
  } while (++i < 10);

  if (Misc::CalcLengthXZ(position, high) <= radius + 0.02f) {
    unknown031(unknownb0, position, landHeight);
    return;
  }

  mm::Vec3 back;
  back.x = position.x - high.x;
  back.y = position.y - high.y;
  back.z = position.z - high.z;
  Misc::NormalizeXZ(back);
  mm::Vec3 stop = back * (radius + 0.02f) + high;
  unknownb0.x = stop.x - position.x;
  unknownb0.z = stop.z - position.z;
}

void BattleCharacter::ActionProc() {
  bool isProc = true;
  if (IsBlade()) {
    if (unknown10a0 >= 0) {
      SendPowerProc();
    }
    if (unknown10c9_2) {
      if (unknown10a0 >= 0) {
        isProc = false;
      } else {
        unknown10c9_2 = false;
      }
    }
  }
  if (unknown10ac >= 0) {
    FullBurstProc();
  }

  int action = unknown107c;
  if (action != ACTION_ID_UNKNOWN_0) {
    const ACTION_FUNC_DATA &func = m_aActionFuncList[action - 1];
    if (isProc) {
      (this->*func.unknown00)();
    }
    while (unknown107c == action) {
      const ActionCommand *command = GetActionCommand(static_cast<ACTION_ID>(action), true);
      if (command == nullptr) {
        break;
      }
      (this->*func.unknown10)(command, static_cast<ActionCommand::COMMAND_TYPE>(command->unknown10_0));
    }
    if (unknown107c == action) {
      (this->*func.unknown20)();
    }
  }

  ResetActionCommand();
  if (unknown10c9_4 && unknownf92_2) {
    memset(&unknowndd8[16], 0, sizeof(unknowndd8[16]));
    AlphaAnimation(static_cast<ALPHA_PROC_ID>(16));
  }
}

void BattleCharacter::ActionPutAwayWeapon() {
  if (unknownf8e_6) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    unknownf8e_4 = true;
    return;
  }

  int phase = unknown107e;
  switch (phase) {
  case 0:
    if (IsBlade() && unknowncc8 == 1003) {
      if (!BladeChangeManager::get()->IsRegister(unknown118)) {
        gf::GF_OBJ_HANDLE *driver = unknown002(this)->unknown10;
        int type = unknown018();
        BladeChangeManager::get()->StartBladeChange(driver, unknown118, type, 5, false);
      }
      break;
    }
    if (!m_player) {
      gf::DataParamAcc acc(unknown118);
      if (acc.isWeaponDrawDisp()) {
        gf::SCOM_OBJ_ALPHA::createWeapon(unknown118, 0.5f, 0.0f);
      }
    }
    if (SetAnimation(static_cast<ANIM_ID>(3), true, 0, 0, true, true) == 1) {
      SetAnimation(static_cast<ANIM_ID>(0), true, 0, 0, true, true);
    }
    unknown066(false, false);
    phase = 1;
    break;
  case 1: {
    gf::GfComAsm *asmComponent = GetObject()->getComponent<gf::GfComAsm>();
    if (asmComponent != nullptr && !asmComponent->isEnd(static_cast<gf::AnimLayer>(0)) && !unknownf91_1) {
      break;
    }
    unknownf8e_4 = true;
    return;
  }
  }
  unknown107e = phase;
}

void BattleCharacter::DeadProc() {
  if (!IsDead(0)) {
    return;
  }
  ResetAllEffect();
  if (unknownf8f_0) {
    if (!unknownf93_5) {
      gf::SCOM_DESTROY_GAME_OBJ::create(unknown118, 1.0f, 0);
      unknownf93_5 = true;
    }
    unknown1106_7 = true;
    return;
  }
  if (unknownf93_2) {
    SetAction(ACTION_ID_UNKNOWN_17, false, false, 0, 0.0f);
  } else if ((unknownf8f_2 || unknownf93_4) && unknownf92_7 && !unknownf93_5) {
    if (unknown1104 < 0) {
      gf::SCOM_DESTROY_GAME_OBJ::create(unknown118, 0.5f, 0);
    } else {
      gf::SCOM_DESTROY_GAME_OBJ::create(unknown118, 0.5f, unknown1104);
    }
    unknownf93_5 = true;
    if (unknownf8f_2) {
      gf::MsgObjectNotifyDead message(0, nullptr);
      message.unknown08 = 8;
      gf::SCOM_CHAR_DEAD::create(unknown118, message);
    }
  }
  if (m_battle && !unknownf8f_2 && unknownf93_0 && !unknownf93_2) {
    SetAction(ACTION_ID_UNKNOWN_17, false, false, 0, 0.0f);
  }
  if (unknown1106_7) {
    return;
  }

  if (BattleGlobal::get()->unknown65de_0) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr || !parameter->m_invalidTarget) {
      BattleGlobal *global = BattleGlobal::get();
      if (m_player) {
        global->unknown5b8c++;
      } else {
        global->unknown5b8e++;
      }
    }
  }

  CharacterParameter *parameter = GetCharacterParameter(true);
  if (!m_player) {
    gf::GfObj *object = GetObject();
    if (object != nullptr) {
      object->unknown110 &= ~4;
    }
    if (unknownf92_7 && parameter != nullptr && parameter->GetHP() != 0) {
      parameter->SetHP(0);
    }
  }

  if (parameter != nullptr &&
      (m_player || !unknownf93_2 || (parameter->IsFallDeadDrop() && (unknownf90_0 || (GetCharacterParameterConst(true) != nullptr && GetCharacterParameterConst(true)->IsBoss())))) &&
      parameter->unknown5a4 == 0) {
    const CharacterParameter *own = GetCharacterParameterConst(true);
    if (own == nullptr || !own->m_invalidTarget) {
      int party = parameter->unknown1c;
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
      CharacterManager *manager = CharacterManager::get();
      for (u8 id : list) {
        BattleCharacter *character = manager->GetCharacterConst(id);
        if (party >= 0) {
          const CharacterParameter *friendParameter = character->GetCharacterParameterConst(true);
          if (friendParameter != nullptr && party == friendParameter->unknown1c) {
            continue;
          }
        }
        if (character->IsCustomVoice(1)) {
          int index;
          if (character->GetCustomVoiceData(1, &index) != nullptr &&
              TalkManager::get()->NotifyTrigger(character->unknownf7d, static_cast<TalkManager::TRIGGER>(TalkManager::TRIGGER_UNKNOWN_43 + index), 0, 0)) {
            character->SetCustomVoiceEndFlag(1, true);
          }
        }
      }
    }

    if (parameter->unknown5a4 == 0 || static_cast<u32>(parameter->GetMaxHP() * (parameter->unknown5a4 * 0.01f)) == 0) {
      int se = parameter->GetDeadSEID();
      if (se != 0) {
        PlaySE(static_cast<BTL_SE>(unknownf78_0), se, nullptr, true);
      }
      TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_UNKNOWN_8, unknowncc8, 0);
    }

    BattleCharacter *killer = CharacterManager::get()->GetCharacterConst(unknown10fc);
    bool isKill = false;
    if (killer != nullptr && killer->IsPlayer() != IsPlayer()) {
      isKill = true;
    } else if (!m_player && unknownf93_2) {
      killer = CharacterManager::get()->GetCharacterConst(Utility::GetLeader());
      isKill = true;
    }

    const CharacterParameter *current = GetCharacterParameterConst(true);
    if (current != nullptr && !current->m_invalidTarget && current->unknown10 != gf::unknown020) {
      if (!(SatisfyEnhanceCondition(245, 0, 0.0f, nullptr, true) > 0.0f)) {
        FluctuateKizuna(18, 1.0f);
      }
    }
    isKill = isKill && killer != nullptr;
    if (isKill) {
      killer->FluctuateKizuna(1, 1.0f);
    }

    current = GetCharacterParameterConst(true);
    if (current == nullptr || !current->m_invalidTarget) {
      f32 rate = SatisfyEnhanceCondition(196, 0, 0.0f, nullptr, true);
      if (rate > 0.0f) {
        mm::mtl::FixedVector<u8, 90> list;
        Utility::GetCharacterList(list,
                                  unknown118,
                                  Utility::CHECK_CHR_NUM_MODE_FRIEND,
                                  Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
        CharacterManager *manager = CharacterManager::get();
        for (u8 id : list) {
          BattleCharacter *character = manager->GetCharacterConst(id);
          const CharacterParameter *friendParameter = character->GetCharacterParameterConst(true);
          if (friendParameter != nullptr) {
            character->HealByRate(friendParameter->GetMaxHP(), NextFloat(rate), 12, this);
          }
        }
      }
    }

    if (!m_player) {
      if (isKill) {
        int level = parameter->GetLevel();
        killer->FluctuateTrust(1, level);
        int idea = parameter->unknown5a7Data.unknown5a8_4;
        killer->FluctuateIdea(1, idea, level);
        const CharacterParameter *enemy = GetCharacterParameterConst(true);
        if (enemy != nullptr && enemy->IsNamed()) {
          killer->FluctuateIdea(2, idea, level);
        }
        enemy = GetCharacterParameterConst(true);
        if (enemy != nullptr && enemy->IsBoss()) {
          killer->FluctuateIdea(3, idea, -1);
        }
      }
      DropItem(static_cast<DROP_ITEM_TYPE>(0), true);
      DropHeadPotTrigger(static_cast<DROP_HEALPOT_TRIGGER>(0));

      {
        int level = parameter->GetLevel();
        gf::DataParamAcc acc(unknown118);
        u32 exp = acc.getLevelExp();
        u32 wp = acc.getLevelWp();
        u32 sp = acc.getLevelSp();
        f32 bonus;
        if (ChainAttackManager::get()->IsProc(true)) {
          bonus = ChainAttackManager::get()->GetBonusRate();
          ChainAttackManager::get()->unknown19e4_1 = true;
        } else {
          int combo = parameter->unknown5a6;
          if (combo != 0) {
            u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_UNITE_COMBO);
            u32 percent = static_cast<u8>(Bdat::getValCheck(bdat, "BonusRate", combo, 1));
            bonus = percent * 0.01f;
            gf::GfMenuObjBattleTelop::OpenParam param;
            param.unknown00 = 1;
            gf::GfMenuObjBattleTelop::open(param);
          } else {
            bonus = 0.0f;
          }
        }
        f32 expRate = 0.0f;
        f32 wpRate = 0.0f;
        f32 spRate = 0.0f;
        if (killer != nullptr && unknown10fc >= 0) {
          expRate += killer->SatisfyEnhanceCondition(181, 0, 0.0f, nullptr, true);
          wpRate += killer->SatisfyEnhanceCondition(182, 0, 0.0f, nullptr, true);
        }
        expRate += bonus;
        wpRate += bonus;
        spRate += bonus;
        CharacterManager::get()->AddExpWpSp(level, exp, wp, sp, expRate, wpRate, spRate);
      }

      if (parameter->IsChild()) {
        BattleGlobal::get()->unknown65e1_0 = true;
      }
      if (parameter->IsNamed()) {
        const CharacterParameter *enemy = GetCharacterParameterConst(true);
        if (enemy == nullptr || !enemy->m_invalidTarget) {
          BattleGlobal::get()->RequestJingle(static_cast<BattleGlobal::JINGLE_TYPE>(1));
        }
      }
      Utility::RegisterEnemyBook(Utility::ENBOOK_TYPE_DEFEAT_ENEMY, unknown118, 0);
      gf::GfDataEnBook::getDefeatNum(unknowncc8);
      if (parameter->IsNamed()) {
        Utility::RegisterEnemyBook(Utility::ENBOOK_TYPE_BOSS_TIME, unknown118, static_cast<u32>(parameter->unknown54));
      }
    } else if (killer != nullptr && !killer->m_player && unknown118 == Utility::GetLeader()) {
      Utility::RegisterEnemyBook(Utility::ENBOOK_TYPE_DEAD_PLAYER, killer->unknown118, 0);
    }
  }

  if (!m_player) {
    u32 enemy = unknowncc8;
    if (BtlSystemBalanceAccess::get()->IsSpBenkeiWeapondEnemy(enemy)) {
      BattleGlobal::get()->DeleteSpecialEffect(0);
    }
  }
  unknown1102 = 0;
  unknown1106_7 = true;
}

int BattleCharacter::CheckFightCombo(gf::GF_OBJ_HANDLE *handle, const ARTS_DATA &data, int hit, int &fightCombo) {
  fightCombo = 0;
  if (!SpAttackManager::get()->IsRegister(handle) && data.unknown0c_0 != 0) {
    u32 reaction = data.unknown30[hit].unknown02 - 1;
    if (reaction < 4) {
      return CheckFightCombo(handle, static_cast<u8>(reaction) + 1, data.unknown2d_2, fightCombo);
    }
  }
  return 0;
}

int BattleCharacter::CheckFightCombo(gf::GF_OBJ_HANDLE *handle, int fightCombo, bool isForce, int &reaction) {
  if (ChainAttackManager::get()->IsProc(true)) {
    return 0;
  }

  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
  if (!isForce && !(SatisfyEnhanceCondition(369, 0, 0.0f, nullptr, true) > 0.0f)) {
    const FIGHT_COMBO_DATA *data = target->GetCharacterParameterConst(false)->GetFightComboDataConst();
    if (data->unknown00 != static_cast<u8>(Bdat::getValCheck(bdat, "PreCombo", fightCombo, 1))) {
      return 0;
    }
  }

  u8 value = Bdat::getValCheck(bdat, "Reaction", fightCombo, 1);
  reaction = value ? target->CheckResistReaction(static_cast<int>(value), this, true) : 0;
  return fightCombo;
}

void BattleCharacter::SetWarpDirect(const mm::Vec3 &position) {
  SetPosition(position, true);
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  gf::GF_OBJ_HANDLE *handle = parameter != nullptr && parameter->m_invalidTarget ? parameter->unknown10 : unknown120;
  const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  if (target != nullptr) {
    mm::Vec3 direction;
    Misc::CalcDirectionXZ(position, target->unknown10, direction);
    SetWarpPostureByDir(direction);
  }
  unknown11d0 = 0.0f;
  unknown11dc = 0;
  unknownf8e_0 = false;
  unknown11e3_6 = false;
  unknown11e3_7 = false;
  unknown1190 = 0.0f;
  unknown11a0 = 0.0f;
  unknown1198 = 0.0f;
  unknown119c = 0.0f;
}

bool BattleCharacter::GetBladeMovePos(mm::Vec3 &position, const CALC_BLADE_MOVE_POS_PARAM *param) const {
  const BattleCharacter *driver = nullptr;
  const BattleCharacter *blade = nullptr;
  if (param != nullptr) {
    driver = param->unknown00;
    blade = param->unknown08;
  }
  if (driver == nullptr) {
    if (IsBlade()) {
      gf::GF_OBJ_HANDLE *handle = unknown002(this)->unknown10;
      driver = CharacterManager::get()->GetCharacterConst(handle);
      if (driver == nullptr) {
        return false;
      }
    } else {
      driver = this;
    }
  }
  if (blade == nullptr) {
    if (IsBlade()) {
      blade = this;
    } else {
      gf::GF_OBJ_HANDLE *handle = unknown002(this)->unknown10;
      blade = CharacterManager::get()->GetCharacterConst(handle);
      if (blade == nullptr) {
        return false;
      }
    }
  }

  f32 driverRadius = 0.5f;
  const CharacterParameter *driverParameter = driver->GetCharacterParameterConst(true);
  if (driverParameter != nullptr) {
    driverRadius = driverParameter->unknown2c;
  }

  mm::Vec3 driverPosition;
  if (driver->unknownf8d_5) {
    driverPosition = driver->unknown20;
  } else {
    driverPosition = driver->unknown10;
  }
  mm::Vec3 direction;
  if (param != nullptr && param->unknown10 != nullptr) {
    direction = *param->unknown10;
  } else {
    gf::GF_OBJ_HANDLE *targetHandle = driver->unknown120;
    const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(targetHandle);
    if (target == nullptr) {
      return false;
    }
    if (!Misc::CalcDirectionXZ(driverPosition, target->unknown10, direction)) {
      direction = mm::Vec3::unitZ;
    }
  }

  const CharacterParameter *bladeParameter = blade->GetCharacterParameterConst(true);
  f32 bladeRadius = bladeParameter->unknown2c;
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_KIZUNA_LINK);
  f32 distance = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(bdat, "AppEndNum", bladeParameter->unknown5a0, 2))) * 0.01f + static_cast<u16>(bladeParameter->unknown5a2) * 0.01f * 0.75f;
  distance = bladeParameter->unknown5df_6 ? distance + 2.5f : distance;
  distance = driverRadius + bladeRadius + (distance * 0.8f > distance - 1.0f ? distance * 0.8f : distance - 1.0f);

  bool isKeep = param == nullptr || param->unknown18 != 0;
  f32 angle = unknown11df_0 * (10.0f * mm::DEG_TO_RAD);
  mm::Vec3 result;
  if (isKeep && unknown119c != 0.0f) {
    mm::Vec3 cross;
    Misc::GetCrossDirection(direction, cross, unknown119c < 0.0f ? Misc::CROSS_MODE_RIGHT : Misc::CROSS_MODE_LEFT);
    mm::Vec3 side = direction;
    Misc::TurnDirectionAngle(side, cross, angle, true);
    result = distance * side;
    result += driverPosition;
  } else {
    mm::Vec3 rightCross;
    Misc::GetCrossDirection(direction, rightCross, Misc::CROSS_MODE_RIGHT);
    mm::Vec3 leftCross;
    Misc::GetCrossDirection(direction, leftCross, Misc::CROSS_MODE_LEFT);
    mm::Vec3 right = direction;
    mm::Vec3 left = direction;
    Misc::TurnDirectionAngle(right, rightCross, angle, true);
    Misc::TurnDirectionAngle(left, leftCross, angle, true);
    mm::Vec3 rightPosition = distance * right;
    rightPosition += driverPosition;
    mm::Vec3 leftPosition = distance * left;
    leftPosition += driverPosition;
    bool isRight;
    switch (unknown11df_5) {
    case 0:
      isRight = Misc::CalcLengthXZ(rightPosition, blade->unknown10) <= Misc::CalcLengthXZ(leftPosition, blade->unknown10);
      break;
    case 1:
      isRight = true;
      break;
    default:
      isRight = false;
      break;
    }
    if (isRight) {
      result = rightPosition;
    } else {
      result = leftPosition;
    }
    unknown119c = isRight ? -0.2f : 0.2f;
  }

  CHECK_VALID_POS_DATA data(result, 0.25f);
  data.unknown10.y = unknown10.y > driverPosition.y ? unknown10.y : driverPosition.y;
  data.unknown20 = driverPosition;
  data.unknown40 = fmaxf(Misc::CalcLengthXZ(driverPosition, result) * 1.15f, 1.5f);
  data.unknown44 = driver->unknownf90_1 ? 2.0f : 0.75f;
  if (IsEnemy()) {
    data.unknown48 = 0.25f;
    data.unknown4c = 0.35f;
    data.unknown50 = 3;
    data.unknown54 = 3;
  } else {
    data.unknown48 = 0.25f;
    data.unknown4c = 0.25f;
    data.unknown50 = 4;
    data.unknown54 = 6;
  }
  data.unknown58 = true;
  if (!CheckValidPosition(data)) {
    return false;
  }
  position = data.unknown00;
  return true;
}

bool BattleCharacter::SetWarp(const mm::Vec3 &position, bool isDirect, f32 time) {
  mm::Vec3 warpPosition = position;
  CHECK_VALID_POS_DATA data(position, time);
  if (isDirect) {
    mm::Vec3 cameraPosition = fw::CameraManager::get()->unknown20[0].getCameraPosition();
    mm::Vec3 direction;
    if (Misc::CalcDirectionXZ(warpPosition, cameraPosition, direction)) {
      if (m_player) {
        mm::Vec3 cross;
        Misc::GetCrossDirection(direction, cross, Misc::CROSS_MODE_RIGHT);
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        if (parameter != nullptr && parameter->unknown1c == 1) {
          Misc::TurnDirectionAngle(direction, cross, mm::DEG_TO_RAD * 25.0f, true);
        } else {
          Misc::TurnDirectionAngle(direction, cross, mm::DEG_TO_RAD * -25.0f, true);
        }
      }
      data.unknown30 = direction;
      data.unknown59 = true;
    }
  }
  bool isBound = unknownf90_3;
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget && unknowncc8 == BLADE_BDAT_ID_UNKNOWN_3EB) {
    unknownf90_3 = false;
  }
  bool isValid = CheckValidPosition(data);
  unknownf90_3 = isBound;
  if (isValid) {
    warpPosition = data.unknown00;
    SetWarpDirect(warpPosition);
    return true;
  }
  return false;
}

// Inferred role: ends the full burst; original name unknown.
inline void BattleCharacter::unknown017() {
  unknown10ac = -1;
  unknown10b0 = 0.0f;
}

// Inferred role: clears the AI move target; original name unknown.
inline void BattleCharacter::unknown016() {
  unknown1130 = nullptr;
  __builtin_memset(&unknown1140, 0, offsetof(BattleCharacter, unknown1180) + sizeof(unknown1180) - offsetof(BattleCharacter, unknown1140));
}

void BattleCharacter::SetAiMoveTarget(const AI_MOVE_TARGET_PARAM &param) {
  unknown016();
  unknown1178 = AI_STATE_ACTIVE;
  unknown1160.unknown00 = param.unknown34;
  unknown1160.unknown04 = param.unknown38;
  unknown1168 = param.unknown40;
  unknown116c = param.unknown44;
  unknown1170 = param.unknown30;
  unknown1174 = param.unknown3c;
  unknown1130 = param.unknown00;
  if (param.unknown00 == gf::unknown020) {
    unknown1140 = param.unknown10;
  }
  unknown1150 = param.unknown20;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the leader is the blade itself or its driver. User: BattleCharacter::IsEnableArts (0x7100049be4). Forms tried without it: 25 of the two compares in place
// (`|`, `||`, `|=`, if, locals for both handles); each keeps the operands of one orr exchanged or adds a branch.
static inline bool isSelfOrDriver(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *self, gf::GF_OBJ_HANDLE *driver) { return handle == self || handle == driver; }

int BattleCharacter::IsEnableArts(int index, int slot, int type, gf::GF_OBJ_HANDLE *target) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);

  bool isFree = true;
  bool isPermit = false;
  if ((type == 0 || type == 2) && m_player && IsBlade()) {
    DataManager *manager = DataManager::get();
    const GROUP_DATA &group = manager->unknown10758[parameter->unknown1c];
    if (group.unknown104_1) {
      gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
      isFree = false;
      bool isLeader = isSelfOrDriver(leader, unknown118, parameter->unknown10);
      isPermit = (group.unknown104_2 & 1) ? !isLeader : isLeader;
    }
  }

  int result = 0;
  if (unknown10c6_0 != 0) {
    result |= 4;
  }
  if (parameter->IsBuff(IsBlade() ? 14 : 13)) {
    result |= 0x800;
  }

  bool isEnable = false;
  int action = unknown107c;
  if (((1 << action) & 0x1832) != 0) {
    isEnable = true;
  } else {
    switch (action) {
    case ACTION_ID_UNKNOWN_2:
      if (m_player) {
        isEnable = unknown11e3_1;
      }
      break;
    case ACTION_ID_ATTACK:
      isEnable = unknown11e3_1 || IsControlCharacter() || !m_player;
      break;
    case ACTION_ID_ARTS:
      if (!unknown10c9_1) {
        isEnable = type == 1 || (isPermit && !IsControlCharacter()) || (unknown11e3_1 && unknown1107_0);
        if (!isEnable) {
          result |= 2;
        }
      }
      break;
    case ACTION_ID_BLADE_CHANGE:
      if (IsBlade()) {
        if (!parameter->unknown5df_6) {
          gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
          const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(handle);
          if (driver != nullptr) {
            if (driver->unknown107c == ACTION_ID_BLADE_CHANGE) {
              isEnable = driver->unknown11e3_1;
            } else {
              isEnable = driver->unknown10c6_5 != 2;
            }
          }
        }
      } else {
        isEnable = unknown11e3_1;
      }
      break;
    }
  }
  if (!isEnable) {
    result |= 1;
  }
  if (type == 2 || !isEnable) {
    return result;
  }

  const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, index);
  if (slotData.unknown00_0 == 0) {
    return 8;
  }
  ARTS_DATA data;
  slotData.GetArtsData(data);
  if (action == ACTION_ID_UNKNOWN_2 && !data.unknown2d_0) {
    return result | 1;
  }

  if (target == gf::unknown020) {
    if (data.unknown03_0 == 12) {
      target = Utility::AI_GetCharacterHandle(Utility::AI_GetEatTargetCharacterID(unknown118, GetArtsAttackDistance(data)));
    } else {
      target = unknown120;
    }
    if (target == gf::unknown020) {
      return 0x10;
    }
  }
  if (unknown128 != gf::unknown020 && target != unknown128) {
    return 0x20;
  }
  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
  if (character == nullptr) {
    return 0x10;
  }
  if (character->IsDead(0)) {
    return 0x40;
  }

  if (type == 0 && !isFree && !isPermit) {
    result |= 0x200;
  }
  if (slotData.unknown04 < 1.0f) {
    result |= 0x100;
  }

  if (data.unknown03_5 != 1 && !data.unknown2d_5 && !ChainAttackManager::get()->IsProc(true)) {
    f32 range = GetArtsAttackDistance(data);
    if (!data.unknown2d_3) {
      range *= parameter->unknown28;
    }
    mm::Vec3 position;
    if (!(IsBlade() && Misc::GetObjectTransform(parameter->unknown10, position, Misc::TRANS_TYPE_POSITION))) {
      position = unknown10;
    }
    if (!Misc::CheckInRange(position, target, range, IsOverlapVert(character))) {
      result |= 0x80;
    }
  }
  if (!IsEnableArtsHeight(data.unknown02_6 == 3)) {
    result |= 0x1000;
  }
  return result;
}

bool BattleCharacter::IsEnableArtsHeight(bool isBuddy) const {
  const BattleCharacter *characters[2] = {this, nullptr};
  int count = 1;
  if (isBuddy) {
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    characters[1] = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    count = 2;
  }

  for (int i = 0; i < count; i++) {
    const BattleCharacter *character = characters[i];
    if (character == nullptr) {
      return false;
    }
    if (character->unknownf8f_7 || character->unknownf90_1) {
      continue;
    }
    f32 height = character->unknown10.y;
    f32 landHeight = character->GetLandHeight();
    if (height - 3.0f > landHeight) {
      return false;
    }
    const gf::EnviromentSensor *sensor = character->GetEnviromentSensor();
    if (sensor->unknown24_1) {
      f32 waterHeight = sensor->m_verticalData.unknown70.unknown00;
      if (waterHeight > landHeight && waterHeight - character->GetCharacterParameterConst(false)->unknown34 >= landHeight) {
        return false;
      }
    }
  }
  return true;
}

void BattleCharacter::AddFriendKizuna(f32 kizuna) {
  if (kizuna == 0.0f) {
    return;
  }

  int first = m_player ? 0 : 3;
  int last = m_player ? 2 : 37;
  for (int i = first; i <= last; i++) {
    const GROUP_DATA *group = &DataManager::get()->unknown10758[i];
    if (!group->unknown105_5 || group->unknown104_7) {
      continue;
    }
    gf::GF_OBJ_HANDLE *handle = group->unknown00;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character != nullptr) {
      character->AddKizuna(kizuna);
    }
  }
}

f32 BattleCharacter::GetKizunaMoveSpeedRate() const {
  if (!m_player && !IsDriver() && !IsBlade()) {
    return 1.0f;
  }

  int id = Misc::CovertKizunaStageToID(GetKizunaStage(nullptr));
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA);
  return static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "MoveSpeedRev", id, 2))) * 0.01f;
}

// Inferred role: turns a follower to the object which it follows; original name unknown.
static inline void unknown055(BattleCharacter *character) {
  const CharacterParameter *parameter = character->GetCharacterParameterConst(false);
  mm::Vec3 position;
  Misc::GetObjectTransform(parameter->unknown10, position, Misc::TRANS_TYPE_POSITION);
  mm::Vec3 direction;
  Misc::CalcDirectionXZ(character->unknown10, position, direction);
  character->TurnDirection(direction, false, true);
}

void BattleCharacter::ActionBladeGuard() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0: {
    if (SetAnimation(static_cast<ANIM_ID>(0x10), true, 0, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknown066(false, false);
    unknown055(this);
    phase = 1;
    break;
  }
  case 1:
    if (IsAnimationEnd() || unknownf91_1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    break;
  }
  unknown107e = phase;
}

void BattleCharacter::ActionBreak() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0: {
    ANIM_ID anim;
    if (unknown10c6_5 != 0 || unknownf8d_3 || unknownf7c == 1 || unknownf7c == 6 || unknownf7c == 30) {
      anim = static_cast<ANIM_ID>(30);
    } else {
      anim = static_cast<ANIM_ID>(29);
    }
    bool isFailed = SetAnimation(anim, false, 0, 0, true, true) == 1;
    phase = isFailed ? phase : 1;
    unknown107e = phase;
    if (!isFailed) {
      return;
    }
    break;
  }
  case 1:
    if (!IsAnimationEnd() && !unknownf91_1) {
      unknown107e = phase;
      return;
    }
    unknown107e = phase;
    break;
  default:
    return;
  }

  if (!unknownf8d_3) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
  } else {
    unknownf8e_4 = true;
    unknown107e = 2;
  }
}

bool BattleCharacter::AI_KizunaMax(ACTION_ID actionId) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || !parameter->m_invalidTarget || unknownf92_6) {
    return false;
  }
  if (actionId != ACTION_ID_MOVE && actionId != ACTION_ID_IDLE) {
    return false;
  }
  if (unknown1178 == AI_STATE_ACTIVE && unknown1160.unknown00 != ACTION_ID_IDLE) {
    return false;
  }
  if (parameter->unknown5df_6 || parameter->IsBuff(14)) {
    return false;
  }
  f32 rate;
  int stage = GetKizunaStage(&rate);
  if (stage >= KIZUNA_STAGE_MAX) {
    unknownf92_6 = true;
    return false;
  }
  if (stage != KIZUNA_STAGE_MAX - 1 || rate < 1.0f) {
    return false;
  }
  SetAction(ACTION_ID_UNKNOWN_5, false, false, 0, 0.0f);
  return true;
}

bool BattleCharacter::AI_PickupHealPot(ACTION_ID actionId) {
  if (!unknown11e3_5 || !m_player || IsBlade()) {
    return false;
  }
  if (!IsProcAI(false) || (unknown1178 == AI_STATE_ACTIVE && unknown1160.unknown00 != ACTION_ID_IDLE) ||
      ((1 << actionId) & ((1 << ACTION_ID_IDLE) | (1 << ACTION_ID_MOVE) | (1 << ACTION_ID_ATTACK))) == 0) {
    unknown11a4 = FLT_MAX;
    return false;
  }
  mm::Vec3 position;
  gf::GF_OBJ_HANDLE *handle = GetNearHealPotPosition(-1.0f, position);
  if (handle == gf::unknown020) {
    unknown11a4 = FLT_MAX;
    return false;
  }
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
  CharacterManager *characterManager = CharacterManager::get();
  for (u8 id : list) {
    if (id != unknownf7d) {
      const BattleCharacter *character = characterManager->GetCharacterConst(id);
      if (character->unknown107c == ACTION_ID_MOVE && character->unknown1178 == AI_STATE_ACTIVE && static_cast<ACTION_ID>(character->unknown1160.unknown00) == ACTION_ID_UNKNOWN_20) {
        unknown11a4 = FLT_MAX;
        return false;
      }
    }
  }
  bool isNeed = false;
  bool isLow = false;
  f32 minDistance = FLT_MAX;
  f32 pickupTime = -1.0f;
  for (u8 id : list) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (character != this && character->IsControlCharacter()) {
      const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
      minDistance = fmaxf((position - character->unknown10).unknown007() - parameter->unknown2c, 0.0f);
    }
    if (!isLow) {
      f32 hpRate = character->GetCharacterParameterConst(true)->GetHPRate();
      if (hpRate <= 0.6f) {
        pickupTime = BtlSystemBalanceAccess::get()->unknown9d;
        isLow = true;
        isNeed = true;
      } else if (hpRate <= 0.8f && !isNeed) {
        pickupTime = BtlSystemBalanceAccess::get()->unknown9e;
        isNeed = true;
      }
    }
  }
  if (!isNeed) {
    unknown11a4 = FLT_MAX;
    return false;
  }
  f32 distance = (position - unknown10).unknown007();
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  distance = fmaxf(distance - parameter->unknown2c, 0.0f);
  if (parameter->IsBuff(0xd)) {
    distance *= 0.5f;
  }
  if (distance > pickupTime || (!isLow && (distance > minDistance || GetHateEnemyNum() > 0))) {
    unknown11a4 = FLT_MAX;
    return false;
  }
  if (!(unknown11a4 <= 0.0f)) {
    f32 time = distance * (1.0f / FRAME_RATE);
    unknown11a4 = unknown11a4 < time ? unknown11a4 : time;
    return false;
  }
  f32 waitTime = isLow ? BtlSystemBalanceAccess::get()->unknown9f : BtlSystemBalanceAccess::get()->unknowna0;
  unknown11a4 = FLT_MAX;
  bool isMove = false;
  {
    // The block ends the lifetime of `direction` before the test below (AI_PickupHealPot 0x710005d1b4).
    mm::Vec3 direction;
    if (GetTargetPosDirection(position, direction, true, true)) {
      DeleteRegisterCommand(ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE);
      ActionCommand *command = GetFreeCommand();
      if (command == nullptr) {
        return false;
      }
      static_cast<act_cmd::MOVE_DIR_RATE *>(command)->Initialize(direction, 1.0f, false);
      AI_MOVE_TARGET_PARAM param;
      param.unknown00 = handle;
      param.unknown20 = direction;
      param.unknown30 = 0.5f;
      param.unknown34 = ACTION_ID_UNKNOWN_20;
      param.unknown3c = waitTime;
      SetAiMoveTarget(param);
      isMove = true;
    }
  }
  if (isMove) {
    unknown11e3_2 = true;
  }
  return isMove;
}

bool BattleCharacter::AI_Support(ACTION_ID actionId) {
  if (!IsBlade()) {
    return false;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter->IsBuff(14)) {
    ResetBladeSupportConditionFlag();
    return false;
  }
  if (m_player && !unknownf94_2) {
    bool isEnable;
    bool isKakusei;
    IsKakuseiEffect(isEnable, isKakusei);
    if (isKakusei) {
      gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
      const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(handle);
      if (buddy != nullptr && buddy->unknownf94_4 && StartBladeSupport(SUPPORT_ID_UNKNOWN_11)) {
        if (!BattleGlobal::get()->unknown65de_10) {
          unknownf94_2 = true;
        }
        return true;
      }
    }
  }
  const CharacterParameter *own = GetCharacterParameterConst(true);
  if (own != nullptr && own->unknown1c >= 0) {
    const GROUP_DATA &group = DataManager::get()->unknown10758[own->unknown1c];
    if (group.unknown105_5 && !group.unknown104_6) {
      ResetBladeSupportConditionFlag();
      return false;
    }
  }
  if (actionId != ACTION_ID_MOVE && actionId != ACTION_ID_IDLE) {
    return false;
  }
  if (unknown1178 == AI_STATE_ACTIVE && unknown1160.unknown00 != ACTION_ID_IDLE) {
    return false;
  }
  bool isForce = false;
  if (parameter->unknown5df_6) {
    unknown11e2_0++;
    isForce = true;
  }
  f32 kizunaRate = -1.0f;
  int list[3];
  int count = 0;
  for (int i = 0; i < 3; i++) {
    const ARTS_SLOT_DATA &slot = GetSupportSlotData(i);
    int arts = slot.unknown00_0;
    if (arts == 0 || slot.unknown04 < 1.0f) {
      continue;
    }
    int condition = arts - 1;
    if (condition == BLADE_SUPPORT_CONDITION_HATE_ELSE && (!m_player || BattleGlobal::get()->unknown65df_4)) {
      continue;
    }
    if (isForce) {
      continue;
    }
    if (!(unknown11e0[condition >> 3] & (1 << (condition & 7)))) {
      continue;
    }
    u32 baseProb = static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF), "BaseProb", arts, 1));
    f32 rate = baseProb * 0.01f;
    int rank = GetTrustRank(-1);
    if (rank != 0) {
      u32 revision = static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_IDEA_TABLE), "NArtsProbRev", rank, 1));
      rate *= revision * 0.01f;
    }
    if (kizunaRate < 0.0f) {
      int id = Misc::CovertKizunaStageToID(GetKizunaStage(nullptr));
      u32 revision = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA), "BArtsProbRev", id, 2));
      kizunaRate = revision * 0.01f;
    }
    rate *= kizunaRate;
    rate *= SatisfyEnhanceCondition(249, 0, 0.0f, nullptr, true) + 1.0f;
    if (ml::mtRandf1() > rate) {
      continue;
    }
    list[count++] = i;
  }
  ResetBladeSupportConditionFlag();
  if (count < 1) {
    return false;
  }
  return StartBladeSupport(list[ml::mtRand(count)]);
}

// Inferred role: sends the message to the effect caster of the object, false without one; original name unknown.
inline bool BattleCharacter::unknown034(fw::Message &message) {
  gf::GfComProperty *property = GetComPropertyConst();
  gf::GfComEffectCaster *caster = GetEffectCaster();
  if (property == nullptr || caster == nullptr) {
    return false;
  }
  gf::GfObj *sender = static_cast<gf::GfObj *>(property->unknown08);
  caster->recieveMessage(sender, message);
  return true;
}

void BattleCharacter::UpdateEffect() {
  KizunaLinkEffectProc();
  KizunaAuraEffectProc();
  UpdateBladeGuardEffect(nullptr);
  UpdateLaunchEffect();
  UpdateBuffEffect();
  if (unknown130[0] != 0) {
    if (IsDead(0)) {
      UpdateEffectPositionScale(0, reinterpret_cast<const char *>(-1), -1.0f);
    } else {
      DeleteEffect(0, 0);
    }
  }
  UpdateEffectPositionScale(6, nullptr, GetLaunchEffectScale());

  if (!unknownf95_2) {
    int current = unknownf79_2;
    int id = RIM_BLOOM_ID_UNKNOWN_9;
    if (unknownf7a != 0) {
      if (current <= 8 && current != 0 && ((1 << current) & unknownf7a) != 0) {
        id = current;
      } else if ((unknownf7a & 0x1fe) != 0) {
        for (int i = 1; i <= 8; i++) {
          if ((unknownf7a & (1 << i)) != 0) {
            id = i;
            break;
          }
        }
      } else if ((unknownf7a & 1) != 0) {
        id = 0;
      }
    }

    switch (id) {
    case RIM_BLOOM_ID_UNKNOWN_9:
      if (current != RIM_BLOOM_ID_UNKNOWN_9) {
        gf::MsgFxRimBloomEnd message;
        unknown034(message);
      }
      break;
    case 0: {
      gf::MsgFxRimBloom message;
      message.unknown0d = false;
      message.unknown0c = current != id;
      message.unknown08 = RIM_BLOOM_ID_UNKNOWN_9;
      unknown034(message);
      break;
    }
    default: {
      gf::MsgFxRimBloom message;
      message.unknown0d = false;
      message.unknown0c = current != id;
      message.unknown08 = id;
      unknown034(message);
      break;
    }
    }
    unknownf79_2 = id;
  } else if (!(GetObject()->getComponent<gf::GfComEffectCaster>()->unknown1c > -1.0f)) {
    unknownf95_2 = false;
  }
}

void BattleCharacter::SetOneShotRimBloom(int id) {
  if (id >= RIM_BLOOM_ID_UNKNOWN_23 && id <= RIM_BLOOM_ID_UNKNOWN_30) {
    gf::MsgFxRimBloom message;
    message.unknown0d = false;
    message.unknown0c = true;
    message.unknown08 = id;
    if (unknown034(message)) {
      unknownf95_2 = true;
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: hits added by the weight of a hit. User: BattleCharacter::CalcDamage (0x710004e428).
// Tried without it, in the caller (8 forms: if and else chains, switch, one joined condition, with and without the count local): the `weight > 0.0f` test which the game keeps is dropped, or the
// branches differ.
static inline u32 getHitWeightBonus(const CharacterParameter *parameter, int avoid, f32 weight) {
  if (avoid != 16) {
    return 0;
  }
  u32 num = 0;
  u32 count = parameter->unknown50;
  if (weight > 0.0f && count != 0) {
    f32 value = weight * count;
    num = value;
    f32 rest = value - num;
    if (rest > 0.0f) {
      num += ml::mtRandf1() <= rest;
    }
  }
  return num;
}

BattleCharacter::unknown043 BattleCharacter::CalcDamage(gf::GF_OBJ_HANDLE *handle, ATTACK_POSITION position, const ARTS_SLOT_DATA &slot, const ARTS_DATA &data, int hit, u32 attack, int count,
                                                        bool isArtsPermit) {
  unknown043 result;
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  CharacterParameter::unknown008 kind = parameter->unknown5a7Data;
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
  int fightCombo = targetParameter->GetFightComboDataConst()->unknown00;
  int targetAvoid = targetParameter->unknown5a7Data.m_perfectAvoid;
  if (data.unknown03_5 >= 1 && data.unknown03_5 <= 3) {
    result.unknown0f_0 = true;
  }

  const ARTS_DATA::LEVEL_DATA &level = data.unknown90[slot.unknown02_5 - 1];
  bool isEnableKakusei;
  bool isKakusei;
  IsKakuseiEffect(isEnableKakusei, isKakusei);
  bool isEnableTargetKakusei;
  bool isTargetKakusei;
  target->IsKakuseiEffect(isEnableTargetKakusei, isTargetKakusei);
  bool isJust = BattleGlobal::get()->IsJustDistanceAttack(attack);

  int artsType = data.unknown03_0;
  u32 damage = 0;
  switch (data.unknown03_0) {
  case ARTS_DATA::ARTS_TYPE_HEAL: {
    u32 stat = parameter->GetEtherPower();
    f32 power = stat;
    power = (power + GetWeaponAttack(isJust, false)) * (level.unknown00 * 0.01f);
    power = slot.unknown08 * power;
    f32 rate;
    {
      HEALER_ENHANCE_PARAM param;
      param.unknown00 = target;
      param.unknown08 = data.unknown2d_0;
      rate = GetHealerEnhanceRate(param) + 1.0f;
    }
    {
      HEAL_TARGET_ENHANCE_PARAM param;
      param.unknown08 = false;
      param.unknown00 = this;
      rate += target->GetHealTargetEnhanceRate(param);
    }
    power *= rate;
    power += ml::mtRandf1(power * 0.04f + 2.0f);
    if (isEnableKakusei || unknown056(GetCriticalRate(data, -1) * 0.5f)) {
      power *= GetCriticalDamageRate(true);
      result.unknown10_0 = true;
    }
    damage = mm::clamp<u32>(power, 1, 999999);
    result.unknown0f_1 = true;
    break;
  }
  case 1:
  case 2: {
    int dataType = data.unknown02_6;
    bool isNull = false;
    if (!m_player) {
      int effect = DataManager::get()->unknown132a3;
      if ((effect == 1 && data.unknown2e_4) || (effect == 5 && data.unknown2e_3)) {
        isNull = true;
        DispElementalEffectUI(effect);
      }
    } else if (!target->m_battle) {
      isNull = gf::GfObjUtil::testInvincible(target->unknown118);
    }

    bool isHit;
    if (isNull) {
      isHit = false;
    } else if (fightCombo == 2 || fightCombo == 3 || (isArtsPermit && BattleGlobal::get()->IsPermitArts(attack))) {
      isHit = true;
    } else if (m_player && ChainAttackManager::get()->IsProc(true)) {
      isHit = true;
    } else {
      bool isAvoid = target->unknown10e8 > 0.0f;
      if (!isAvoid) {
        int avoid = unknown002(target)->unknown5a7Data.m_perfectAvoid;
        isAvoid = avoid != 0 && ((1 << avoid) & 0xc4) != 0;
      }
      if (isAvoid) {
        result.unknown0f_6 = true;
        isHit = false;
      } else if (target->CheckRandSatisfyEnhanceCondition(283, 0, 0.0f, nullptr) || (data.unknown2d_4 && target->CheckRandSatisfyEnhanceCondition(334, 0, 0.0f, nullptr))) {
        result.unknown0f_5 = true;
        isHit = false;
      } else if (CheckRandSatisfyEnhanceCondition(283, 0, 0.0f, nullptr)) {
        isHit = true;
      } else {
        u32 dex = parameter->GetDEX();
        f32 accuracy = dex;
        switch (position) {
        case ATTACK_POSITION_UNKNOWN_0:
          break;
        case ATTACK_POSITION_UNKNOWN_3:
          accuracy *= 1.25f;
          break;
        default:
          accuracy *= 1.1f;
          break;
        }
        if (parameter->IsPlayerParameter()) {
          int level = parameter->GetLevel();
          int targetLevel = targetParameter->GetLevel();
          if (level > targetLevel) {
            int diff = level - targetLevel;
            u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_LV_REV);
            int top = Bdat::getIdTop(bdat);
            int max = top + static_cast<int>(Bdat::getIdCount(bdat)) - 1;
            int id = mm::clamp<int>(diff + top - 1, top, max);
            u32 revision = static_cast<u16>(Bdat::getValCheck(bdat, "HitRevLow", id, 2));
            f32 rate = revision * 0.01f;
            accuracy *= rate;
          }
        }
        if (IsDriver() && parameter->IsBuff(2)) {
          accuracy *= parameter->GetBuffEffect(2) * 0.01f + 1.0f;
        }
        accuracy *= data.unknown2b * 0.01f + 1.0f;
        if (BattleGlobal::get()->unknown65e1_4 && m_player) {
          int id = unknowncc8;
          if (IsDriver()) {
            if (id == 1) {
              const BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
              if (blade != nullptr) {
                id = blade->unknowncc8;
              }
            } else {
              id = 0;
            }
          }
          if (id == KAKUSEI_BDAT_ID_UNKNOWN_3EA) {
            accuracy *= BtlSystemBalanceAccess::get()->unknown32 * 0.01f;
          }
        }
        u32 agi = targetParameter->GetAGI();
        f32 evasion = agi;
        if (target->m_player) {
          evasion = targetParameter->unknown5df_1 ? evasion : evasion * 0.88f;
          if (BattleGlobal::get()->unknown65e1_4 && target->IsDriver() && target->unknowncc8 == 1) {
            const BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(targetParameter->unknown10);
            if (blade != nullptr && blade->unknowncc8 == KAKUSEI_BDAT_ID_UNKNOWN_3EA) {
              evasion *= BtlSystemBalanceAccess::get()->unknown32 * 0.01f;
            }
          }
        }
        f32 rate = 1.0f;
        if (!(evasion <= 0.0f)) {
          rate = BtlSystemBalanceAccess::get()->unknown14 * (accuracy / evasion);
        }
        HIT_ENHANCE_PARAM hitParam;
        hitParam.unknown00 = target;
        rate += GetHitEnhanceRate(hitParam);
        AVOID_ENHANCE_PARAM avoidParam;
        avoidParam.unknown00 = this;
        rate -= target->GetAvoidEnhanceRate(avoidParam);
        if (isEnableKakusei) {
          rate = rate * 1.5f < (rate + 1.0f) * 0.5f ? rate * 1.5f : (rate + 1.0f) * 0.5f;
        }
        if (isEnableTargetKakusei) {
          rate = rate * 0.5f > rate * 1.5f - 0.5f ? rate * 0.5f : rate * 1.5f - 0.5f;
        }
        rate = mm::clamp<f32>(rate, 0.0f, BtlSystemBalanceAccess::get()->unknown18);
        int isSuccess = ml::mtRandf1() <= rate;
        if (isSuccess) {
          if (targetParameter->UsePerfectAvoid()) {
            result.unknown0f_6 = true;
            isSuccess = false;
          }
        } else {
          SetBladeSupportCondition(1);
        }
        result.unknown0f_5 = !isSuccess;
        isHit = isSuccess;
      }
    }
    result.unknown0f_4 = !isHit;
    if (!isHit) {
      break;
    }

    bool isPhysical = artsType == 1;
    int attr = GetArtsAttr(data, attack);
    u32 stat = isPhysical ? parameter->GetSTR() : parameter->GetEtherPower();
    f32 value = stat;
    f32 weapon = GetWeaponAttack(isJust, false);
    value = m_player ? value + weapon : value * weapon;
    f32 power = slot.unknown08 * value * (level.unknown00 * 0.01f);
    if (!(SatisfyEnhanceCondition(303, 0, 0.0f, nullptr, true) > 0.0f)) {
      f32 pierce = data.unknown2d_1 ? 1.0f : 0.0f;
      pierce += SatisfyEnhanceCondition(305, 0, 0.0f, nullptr, true);
      pierce -= target->SatisfyEnhanceCondition(159, 0, 0.0f, nullptr, true);
      if (!(pierce > 0.0f && ml::mtRandf1() <= pierce)) {
        int armor;
        if (target->m_player) {
          armor = isPhysical ? targetParameter->GetPArmor() : targetParameter->GetEArmor();
        } else {
          armor = isPhysical ? targetParameter->GetResistPowerAttack() : targetParameter->GetResistEtherAttack();
        }
        f32 defense = armor * 0.01f;
        defense += target->SatisfyEnhanceCondition(282, 0, 0.0f, nullptr, true);
        if (CheckRandSatisfyEnhanceCondition(306, 0, 0.0f, nullptr)) {
          defense = -defense;
        }
        power *= fmaxf(1.0f - defense, 0.0f);
      }
    }

    int effectType = 0;
    if (data.unknown19_3 != 0) {
      effectType = Bdat::getArrayValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_HIT_EFFECT), "type", data.unknown19_3, hit, 1).valueU8;
    }
    if (effectType == 0) {
      effectType = parameter->unknownb0Data.unknownb4Data.unknownbb_5;
    }
    result.unknown0e = effectType;

    if (!isPhysical) {
      if (DataManager::get()->IsSpecialEffects(!m_player)) {
        power *= 5.0f;
      }
      if (DataManager::get()->IsSpecialEffects(!target->m_player)) {
        power *= 0.2f;
      }
      if (targetAvoid == 13) {
        power *= 0.5f;
      }
    }

    bool isOverwrite;
    {
      bool isDamageOverwrite;
      power *= BattleGlobal::get()->GetDamageRate(attack, &isDamageOverwrite);
      isOverwrite = isDamageOverwrite;
    }

    bool isGuard = false;
    bool isPerfectGuard = false;
    switch (targetAvoid) {
    case 3:
      isGuard = true;
      break;
    case 4:
      isGuard = true;
      isPerfectGuard = true;
      break;
    default:
      if (target->IsEnableGuard(position) && !target->IsNoDamage(false)) {
        f32 guardRate = target->GetGuardRate();
        if (guardRate > 0.0f && ml::mtRandf1() <= guardRate) {
          if (target->IsDriver()) {
            gf::GF_OBJ_HANDLE *driver = targetParameter->unknown10;
            BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(driver);
            if (blade != nullptr) {
              blade->RegisterBladeGuardCommand();
            }
          }
          isGuard = true;
        }
      }
      break;
    }
    if (isGuard && CheckRandSatisfyEnhanceCondition(57, 0, 0.0f, nullptr)) {
      isGuard = false;
    }

    bool isGuarded = false;
    bool isAbsorb = false;
    u32 minDamage = 1;
    if (isGuard) {
      f32 guardDamageRate = isPerfectGuard ? 0.0f : target->GetGuardDamageRate(attr);
      if (guardDamageRate > 0.0f) {
        power *= guardDamageRate;
      } else if (guardDamageRate == 0.0f) {
        power = 0.0f;
        minDamage = 0;
      } else {
        power *= -guardDamageRate;
        isAbsorb = true;
      }
      isGuarded = true;
    }
    result.unknown0f_7 = isGuarded;
    result.unknown0c = attr;

    f32 attrRate = 1.0f;
    int targetAttr = targetParameter->GetAttribute();
    if (targetAttr != 0) {
      bool isWeak = (isKakusei && data.unknown2d_0) || (targetAttr != attr && (targetParameter->GetWeakAttributeFlag() & (1 << attr)) != 0);
      if (!isWeak) {
        if (targetAttr == attr) {
          attrRate = BtlSystemBalanceAccess::get()->unknown0c;
        }
      } else {
        attrRate = BtlSystemBalanceAccess::get()->unknown08;
        attrRate += parameter->GetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_7, nullptr);
        attrRate += SatisfyEnhanceCondition(340, 0, 0.0f, nullptr, true);
        attrRate += target->SatisfyEnhanceCondition(341, 0, 0.0f, nullptr, true);
        result.unknown10_1 = true;
      }
    }
    power *= attrRate;

    if (!isKakusei && (unknown002(target)->unknown59e & (1 << attr)) != 0) {
      power *= BtlSystemBalanceAccess::get()->unknown10;
    }
    if (fightCombo != 0) {
      power *= fightCombo == 4 ? 1.0f : targetParameter->GetFightComboDataConst()->unknown02 * 0.01f;
    }

    u8 *classBdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_CLASS);
    int charClass = parameter->GetClass();
    if (charClass != 0) {
      u32 revision = static_cast<u8>(Bdat::getValCheck(classBdat, "DamageUP", charClass, 1));
      if (revision != 0) {
        power *= revision * 0.01f + 1.0f;
      }
    }
    int targetClass = targetParameter->GetClass();
    if (targetClass != 0) {
      u32 revision = static_cast<u8>(Bdat::getValCheck(classBdat, "DamageDown", targetClass, 1));
      if (revision != 0) {
        power *= fmaxf(1.0f - revision * 0.01f, 0.0f);
      }
    }

    {
      DAMAGE_ENHANCE_PARAM param;
      param.unknown00 = target;
      param.unknown08 = &slot;
      param.unknown10 = &data;
      param.unknown18 = attr;
      param.unknown1c = position;
      power *= GetDamageEnhanceRate(param);
      isOverwrite = param.unknown20 || isOverwrite;
    }
    {
      DEFENSE_ENHANCE_PARAM param;
      param.unknown00 = this;
      param.unknown08 = attr;
      param.unknown0c = position;
      param.unknown10 = isPhysical;
      power *= target->GetDefenseEnhanceRate(param);
    }

    const GROUP_DATA *group = GetGroupDataConst();
    if (group != nullptr) {
      power *= group->unknownf4;
    }
    const GROUP_DATA *targetGroup = target->GetGroupDataConst();
    if (targetGroup != nullptr) {
      power *= targetGroup->unknownf8;
    }

    if (!target->m_battle) {
      if (position == ATTACK_POSITION_UNKNOWN_3 && !unknown1106_5) {
        power *= SatisfyEnhanceCondition(51, 0, 0.0f, nullptr, true) + 1.5f;
        if (unknown1124.unknown07_1) {
          isOverwrite = true;
        }
      } else if (target->IsPlayer()) {
        power *= 1.25f;
      }
    }

    if (parameter->IsLevelDiffDamageCorrect() && targetParameter->IsPlayerParameter()) {
      int level = parameter->GetLevel();
      int targetLevel = targetParameter->GetLevel();
      if (level != targetLevel) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_LV_REV);
        int top = Bdat::getIdTop(bdat);
        int max = top + static_cast<int>(Bdat::getIdCount(bdat)) - 1;
        int diff = level > targetLevel ? level - targetLevel : targetLevel - level;
        int id = mm::clamp<int>(diff + top - 1, top, max);
        int revision;
        if (level > targetLevel) {
          revision = static_cast<u16>(Bdat::getValCheck(bdat, "DamageRevHigh", id, 2));
        } else {
          revision = static_cast<u16>(Bdat::getValCheck(bdat, "DamageRevLow", id, 2));
        }
        power *= revision * 0.01f;
      }
    }

    int stage = GetKizunaStage(nullptr);
    switch (dataType) {
    case ARTS_DATA::DATA_TYPE_DRIVER:
      if (stage == 0) {
        power *= 0.5f;
      }
      break;
    case ARTS_DATA::DATA_TYPE_BLADE: {
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA);
      u32 revision = static_cast<u16>(Bdat::getValCheck(bdat, "BArtsDamageRev", Misc::CovertKizunaStageToID(stage), 2));
      power *= revision * 0.01f;
      break;
    }
    }
    if (target->GetKizunaStage(nullptr) == 0) {
      power *= 1.5f;
    }
    bool isBladeArts = dataType == ARTS_DATA::DATA_TYPE_BLADE || dataType == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL;
    if (isBladeArts) {
      int rank = GetTrustRank(-1);
      if (rank != 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_FLD_IDEA_TABLE);
        int revision = static_cast<s16>(Bdat::getValCheck(bdat, "BladeArtsRev", rank, 5));
        power *= revision * 0.01f;
      }
    }

    if (m_player && static_cast<u32>(attr - 1) < 8) {
      static const int IDEA_TYPES[] = {0, 0, 1, 2, 2, 1, 3, 3};
      int ideaType = IDEA_TYPES[attr - 1];
      int idea = parameter->GetIdeaLevel(ideaType);
      if (idea != 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BLD_IDEA);
        u32 revision = static_cast<u16>(Bdat::getValCheck(bdat, "AtrDamRev", idea, 2));
        if (revision != 0) {
          power *= revision * 0.01f;
        }
      }
    }
    if (!target->m_player) {
      power *= ChainAttackManager::get()->GetDamageRate();
    }

    f32 weight = data.GetHitWeightRate(hit);
    u32 bonus;
    if (weight <= 0.0f) {
      minDamage = 0;
      bonus = 0;
    } else {
      bonus = getHitWeightBonus(parameter, kind.m_perfectAvoid, weight);
    }
    power *= weight;

    if (!isGuarded) {
      if (isEnableKakusei || unknown056(GetCriticalRate(data, stage))) {
        power *= GetCriticalDamageRate(false);
        result.unknown10_0 = true;
      } else if (!data.unknown2d_0) {
        SetBladeSupportCondition(0);
      }
    }

    if (isPhysical) {
      power *= target->SatisfyEnhanceCondition(338, 0, 0.0f, nullptr, true) + 1.0f;
    } else {
      power *= 1.0f - target->SatisfyEnhanceCondition(337, 0, 0.0f, nullptr, true);
      power *= target->SatisfyEnhanceCondition(339, 0, 0.0f, nullptr, true) + 1.0f;
    }
    u32 powerValue = power;
    damage = mm::clamp<u32>(powerValue + bonus, minDamage, 999999);

    if (!isAbsorb && damage != 0 && targetAvoid == 17) {
      isAbsorb = true;
    }
    if (isAbsorb) {
      result.unknown0f_1 = true;
      result.unknown10_4 = true;
      isOverwrite = false;
    } else {
      bool isKill = false;
      const CharacterParameter *enemy = target->GetCharacterParameterConst(true);
      if (enemy == nullptr || !enemy->IsBossOrNamed()) {
        s8 family = targetParameter->unknown5a7Data.unknown5a8_4;
        if (family != -1) {
          isKill = CheckRandSatisfyEnhanceCondition(family + 29, 0, 0.0f, nullptr);
        }
        if (!isKill && isBladeArts) {
          f32 hpRate = targetParameter->GetHPRate();
          int last;
          if (hpRate >= 1.0f) {
            last = 265;
          } else {
            last = 274 - static_cast<int>(hpRate * 10.0f);
          }
          f32 total = 0.0f;
          int name = 0;
          bool flag = false;
          for (int enhance = 265; enhance <= last; enhance++) {
            CharacterParameter::ENHANCE_DATA effect;
            if (parameter->GetEnhanceEffect(effect, enhance)) {
              total += effect.unknown00;
              if (effect.unknown06 != 0) {
                name = effect.unknown06;
                flag = effect.unknown07_0;
              }
            }
          }
          if (total > 0.0f && ml::mtRandf1() <= total) {
            isKill = true;
            DispEnhanceNameDirect(name, flag);
          }
        }
        if (!isKill) {
          isKill = CheckRandSatisfyEnhanceCondition(287, 0, 0.0f, nullptr);
        }
      }
      result.unknown10_6 = isKill;
    }
    result.unknown10_2 = isOverwrite;
    break;
  }
  case 12:
    result.unknown10_6 = true;
    break;
  }

  if (count >= 2 && damage != 0 && SatisfyEnhanceCondition(358, 0, 0.0f, nullptr, true) > 0.0f) {
    damage = mm::max<u32>(1, damage / static_cast<f32>(count));
  }
  result.unknown00 = damage;
  result.unknown11_1 = BattleGlobal::get()->unknown65de_0;
  result.unknown11_1 = !result.unknown11_1;
  return result;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Ratio of the damage to the maximum HP in BattleCharacter::NotifyDamage (0x7100050988); written in the test it leaves 2 blocks and
// 2 rows.
static inline f32 damageRatio(u32 damage, u32 maxHp) { return static_cast<f32>(damage) / maxHp; }

void BattleCharacter::DecideDamage(NOTIFY_DAMAGE_DATA &data, NOTIFY_DAMAGE_RET &ret) {
  CharacterParameter *parameter = GetCharacterParameter(true);
  u32 damage = data.unknown28.unknown00;
  u32 blocked = 0;
  u32 over = 0;
  if (data.unknown28.unknown0f_1) {
    if (parameter->IsBuff(15)) {
      damage = 0;
    }
  } else {
    if (!data.unknown28.unknown0f_4) {
      int avoid = parameter->unknown5a7Data.m_perfectAvoid;
      if (IsNoDamage(false) || avoid == 4) {
        if (avoid == 15) {
          parameter->unknown50 += damage;
          UIManager::get()->DispSystemMessageUI(this, 5, true);
        }
        data.unknown28.unknown11_2 = true;
        damage = 0;
      } else if (data.unknown28.unknown10_6) {
        damage = parameter->GetHP();
      } else if (!data.unknown28.unknown10_7) {
        u32 armored = parameter->CalcDamageArmor(damage);
        blocked = damage > armored ? damage - armored : 0;
        damage = armored;
      }
    }
    u32 hp = parameter->GetHP();
    u32 limit = 0;
    if (parameter->unknown5a4 != 0) {
      limit = static_cast<u32>(parameter->GetMaxHP() * (parameter->unknown5a4 * 0.01f));
    }
    if (damage + limit >= hp) {
      u32 minHp = IsImmortal(true, &ret.unknown08) + limit;
      if (minHp != 0) {
        over = damage - (hp - minHp);
        damage = hp - minHp;
      }
    }
  }
  data.unknown28.unknown00 = damage;
  data.unknown28.unknown04 = blocked;
  data.unknown28.unknown08 = over;
}

void BattleCharacter::NotifyDamage(NOTIFY_DAMAGE_DATA &data, NOTIFY_DAMAGE_RET &ret, const mm::Vec3 *position) {
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return;
  }
  DecideDamage(data, ret);
  u32 isDead = IsDead(0);
  bool isBattle = IsBattle();
  CharacterParameter *parameter = GetCharacterParameter(false);
  BattleCharacter *attacker = data.unknown00;

  mm::Vec3 hitPosition;
  if (attacker == this || data.unknown28.unknown0d != 0) {
    if (!Misc::GetNodePosition(unknown118, unknownc30.c_str(), hitPosition)) {
      hitPosition = unknown10;
      hitPosition.y += parameter->unknown38;
    }
  } else {
    mm::Vec3 start;
    bool isNoStart = false;
    if (position != nullptr) {
      start = *position;
    } else if (attacker != nullptr) {
      start = attacker->unknown10;
      f32 top = start.y + unknown002(attacker)->unknown38;
      start.y = top < unknown10.y ? unknown10.y : (top > unknown10.y + parameter->unknown30 ? unknown10.y + parameter->unknown30 : top);
    } else {
      isNoStart = true;
    }

    bool isHit = false;
    if (!isNoStart) {
      gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
      if (collider != nullptr) {
        mm::Vec3 end = unknown10;
        end.y = start.y + (end.y - start.y) * 0.25f;
        if (Misc::CheckHitSegment(collider, start, end, &hitPosition)) {
          isHit = true;
          f32 distance = (end - hitPosition).unknown007();
          distance += 0.15f;
          mm::Vec3 direction;
          direction.x = hitPosition.x - end.x;
          direction.y = hitPosition.y - end.y;
          direction.z = hitPosition.z - end.z;
          Misc::Normalize(direction);
          hitPosition = direction * distance;
          hitPosition += end;
          f32 top = unknown10.y + parameter->unknown30 * 0.9f;
          hitPosition.y = hitPosition.y < top ? hitPosition.y : top;
        }
      }
    }
    if (!isHit) {
      if (!Misc::GetNodePosition(unknown118, unknownc30.c_str(), hitPosition)) {
        hitPosition = unknown10;
        hitPosition.y = (start.y + unknown10.y + parameter->unknown38) * 0.5f;
      }
      mm::Vec3 direction;
      if (!isNoStart && Misc::CalcDirectionXZ(hitPosition, start, direction)) {
        f32 length = Misc::CalcLengthXZ(hitPosition, start) * 0.65f;
        f32 distance = mm::min(length, parameter->unknown2c * 0.7f);
        hitPosition.x += direction.x * distance;
        hitPosition.z += direction.z * distance;
      }
    }
  }

  if (data.unknown24 > 0.0f) {
    fw::CameraManager *camera = fw::CameraManager::get();
    if (camera != nullptr) {
      mm::Mat44 inverse = camera->unknown20[0].unknown40;
      inverse.unknown012();
      mm::Vec3 right(inverse.rows[0][0], inverse.rows[0][1], inverse.rows[0][2]);
      mm::Vec3 up(inverse.rows[1][0], inverse.rows[1][1], inverse.rows[1][2]);
      mm::Vec3 base = hitPosition;
      mm::Vec3 moved = hitPosition + up;
      moved += right;
      mm::Vec3 screen;
      mm::Vec3 movedScreen;
      if (gf::util::getScreenPos(screen, base) && gf::util::getScreenPos(movedScreen, moved)) {
        f32 width = movedScreen.x - screen.x;
        f32 height = movedScreen.y - screen.y;
        f32 low = data.unknown24 * 0.5f;
        f32 high = data.unknown24 * 1.5f;
        high = fminf(high, 1.0f);
        f32 x = ml::mtRandf1(low, high);
        f32 y = ml::mtRandf1(low, high);
        u32 bits = ml::mtRand();
        f32 offsetX = 70.0f / width * ((bits & 0x80) == 0 ? x : -x);
        f32 offsetY = 50.0f / height * ((bits & 0x4000) == 0 ? y : -y);
        hitPosition += offsetX * right;
        hitPosition += offsetY * up;
      }
    }
  }

  auto getLinePosition = [&hitPosition](mm::Vec3 &result, int line) {
    result = hitPosition;
    fw::CameraManager *camera = fw::CameraManager::get();
    if (camera != nullptr) {
      mm::Mat44 inverse = camera->unknown20[0].unknown40;
      inverse.unknown012();
      mm::Vec3 up(inverse.rows[1][0], inverse.rows[1][1], inverse.rows[1][2]);
      mm::Vec3 base = hitPosition;
      mm::Vec3 moved;
      moved.x = hitPosition.x + up.x;
      moved.y = hitPosition.y + up.y;
      moved.z = hitPosition.z + up.z;
      mm::Vec3 screen;
      mm::Vec3 movedScreen;
      if (gf::util::getScreenPos(screen, base) && gf::util::getScreenPos(movedScreen, moved)) {
        result += up * (static_cast<f32>(line) * 25.0f / (movedScreen.y - screen.y));
      }
    }
  };

  if (data.unknown28.unknown0f_4) {
    {
      gf::GfMenuObjDamageValue::OpenParam param;
      param.unknown00 = data.unknown28.unknown0f_6 ? 5 : 2;
      param.unknown08 = Utility::GetDamageAttackerType(unknown118, attacker != nullptr ? attacker->unknown118 : gf::unknown020, false);
      param.unknown20 = hitPosition;
      gf::GfMenuObjDamageValue::open(param);
    }
    if (attacker != nullptr && data.unknown10 != nullptr) {
      SatisfyEnhanceCondition(41, 0, 0.0f, attacker, true);
    }
    SatisfyEnhanceCondition(279, 0, 0.0f, nullptr, true);
    if (data.unknown28.unknown0f_5) {
      FluctuateKizuna(5, 1.0f);
      AchieveCondition(Utility::BTL_ACHIEVE_COND_AVOID, 0);
      if (unknown1102 != 255) {
        unknown1102++;
        BattleCharacter *driver = nullptr;
        if (!parameter->unknown5df_6) {
          gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
          driver = CharacterManager::get()->GetCharacterConst(handle);
        }
        if ((driver == nullptr || !driver->NotifyBuddyAvoid(unknown1102)) && m_player) {
          u8 limit = BtlSystemBalanceAccess::get()->unknowned;
          if (unknown1102 >= limit) {
            mm::mtl::FixedVector<u8, 90> list;
            int num = Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE);
            if (num > 0) {
              int id = list[ml::mtRand(num)];
              TalkManager::get()->NotifyTrigger(id, static_cast<TalkManager::TRIGGER>(46), unknownf7d, 0);
            }
          }
        }
      }
    }
    if (!m_battle) {
      gf::MsgObjectDamage message(0, 0, 0, &hitPosition);
      message.unknown2f = false;
      message.m_GF_OBJ_HANDLE = attacker != nullptr ? attacker->unknown118 : gf::unknown020;
      message.unknown29 = 0;
      message.unknown2a = 0;
      message.unknown2b = 0;
      message.unknown2c = 0;
      message.unknown2d = data.unknown10 != nullptr && data.unknown10->unknown2d_0;
      message.unknown2e = true;
      message.unknown30 = false;
      if (attacker != nullptr) {
        gf::GfObjUtil::getObj(attacker->unknown118)->sendMessage(GetObject(), message);
      } else {
        gf::GfObjUtil::getObj(unknown118)->sendMessage(GetObject(), message);
      }
    }
  } else {
    bool isAttack = false;
    int current = static_cast<u8>(unknown10c6_0);
    u32 damage = data.unknown28.unknown00;
    u32 blocked = data.unknown28.unknown04;
    u32 over = data.unknown28.unknown08;
    bool isDamage = damage != 0;
    bool isBlocked = !damage && blocked != 0;
    if (data.unknown4c && !isBlocked) {
      const ARTS_DATA *arts = data.unknown10;
      isAttack = arts == nullptr || (arts->unknown30[data.unknown18].unknown01 != 0 && arts->unknown03_0 >= 1 && arts->unknown03_0 <= 3);
    }

    int line = 0;
    bool isHit = !isAttack || isDamage;
    if (isHit) {
      int buff = data.unknown44;
      if (buff != 0) {
        line = data.unknown47 ? 2 : 1;
        mm::Vec3 buffPosition;
        getLinePosition(buffPosition, line);
        if (data.unknown47) {
          UIManager::get()->DispBuffUI(buffPosition, buff, true);
        } else {
          CharacterParameter::unknown009 value;
          if (buff == 21 || buff == 11) {
            if (attacker != nullptr) {
              const CharacterParameter *attackerParameter = attacker->GetCharacterParameterConst(false);
              int id = attackerParameter != nullptr && attackerParameter->m_invalidTarget ? CharacterManager::get()->SearchCharacter(attackerParameter->unknown10) : attacker->unknownf7d;
              value.valueU32 = id + 1;
            } else {
              value.valueF32 = -1.0f;
            }
          } else {
            value.valueF32 = 1.0f;
          }
          if (value.valueF32 > 0.0f) {
            parameter->SetBuff(buff, value.valueF32, data.unknown40, &buffPosition);
          }
        }
      }
    }

    int reaction = 0;
    int level = 0;
    if (damage != 0 && data.unknown45 != 0) {
      mm::Vec3 comboPosition;
      line++;
      getLinePosition(comboPosition, line);
      int attackerId = attacker != nullptr ? attacker->unknownf7d : -1;
      SetFightCombo(data.unknown45, attackerId, false, data.unknown46, &comboPosition, data.unknown1c);
      if (data.unknown46 == 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
        u8 comboReaction = Bdat::getValCheck(bdat, "Reaction", data.unknown45, 1);
        int id = comboReaction;
        if (comboReaction && IsPriorityReaction(id, current)) {
          level = static_cast<u8>(Bdat::getValCheck(bdat, "ReactionLv", data.unknown45, 1));
          current = level == 0 ? current : comboReaction;
          reaction = level == 0 ? 0 : comboReaction;
        }
      }
    }

    u32 guarded = blocked + damage;
    int nextReaction = reaction;
    int nextLevel = level;
    if (data.unknown08 != nullptr && data.unknown10 != nullptr) {
      int hitReaction = 0;
      int hitLevel = 0;
      switch (data.unknown10->unknown30[data.unknown18].unknown02) {
      case 5:
        hitReaction = 1;
        hitLevel = 1;
        break;
      case 6:
        hitReaction = 1;
        hitLevel = 2;
        break;
      case 7:
        hitReaction = 1;
        hitLevel = 3;
        break;
      case 8:
        hitReaction = 1;
        hitLevel = 4;
        break;
      case 9:
        hitReaction = 1;
        hitLevel = 5;
        break;
      case 10:
        hitReaction = 2;
        hitLevel = 1;
        break;
      case 11:
        hitReaction = 2;
        hitLevel = 2;
        break;
      case 12:
        hitReaction = 2;
        hitLevel = 3;
        break;
      case 13:
        hitReaction = 2;
        hitLevel = 4;
        break;
      case 14:
        hitReaction = 2;
        hitLevel = 5;
        break;
      default:
        break;
      }
      if (hitReaction != 0 && IsPriorityReaction(hitReaction, current)) {
        nextLevel = hitLevel;
        nextReaction = hitReaction;
        if (!isBattle) {
          int resist = CheckResistReaction(hitReaction, attacker, true);
          if (resist != 0) {
            mm::Vec3 resistPosition;
            getLinePosition(resistPosition, line + 1);
            DispReactionUI(hitReaction, resist, &resistPosition);
            nextReaction = reaction;
            nextLevel = level;
          }
        }
      }
    }

    u32 total = guarded + over;
    u32 amount = total;
    if (!data.unknown28.unknown0f_1) {
      if (attacker != nullptr) {
        unknown10fc = attacker->unknownf7d;
      } else {
        unknown10fc = -1;
      }
      const ARTS_DATA *arts = data.unknown10;
      if (arts != nullptr) {
        unknown1104 = arts->unknown2d_0 ? data.unknown28.unknown0c : -1;
      }

      u8 flags = 0;
      if (!data.unknown28.unknown10_6) {
        if (data.unknown28.unknown10_0) {
          flags |= gf::MsgObjectDamage::FLAG_UNKNOWN_1;
        }
        if (data.unknown28.unknown0f_7) {
          flags |= gf::MsgObjectDamage::FLAG_UNKNOWN_3;
        }
        if (data.unknown28.unknown10_2) {
          flags |= gf::MsgObjectDamage::FLAG_UNKNOWN_2;
        }
        if (data.unknown28.unknown10_5) {
          flags |= gf::MsgObjectDamage::FLAG_UNKNOWN_4;
        }
        if (data.unknown28.unknown11_0) {
          flags |= gf::MsgObjectDamage::FLAG_UNKNOWN_5;
        }
      }
      UpdateInvincible();

      {
        gf::MsgObjectDamage message(damage, 0, flags, &hitPosition);
        // The game stores this value again after the constructor (2225 instructions without this line).
        message.unknown0c = damage;
        message.unknown2f = isAttack;
        message.m_GF_OBJ_HANDLE = attacker != nullptr ? attacker->unknown118 : gf::unknown020;
        message.unknown29 = data.unknown28.unknown0c;
        message.unknown2a = nextReaction;
        message.unknown2b = nextLevel;
        message.unknown2c = data.unknown28.unknown0d;
        message.unknown2d = data.unknown10 != nullptr && data.unknown10->unknown2d_0;
        message.unknown2e = true;
        message.unknown30 = data.unknown28.unknown11_2;
        (attacker != nullptr ? attacker->GetObject() : GetObject())->sendMessage(GetObject(), message);
      }
      if (!m_battle) {
        gf::GfObjUtil::setInvincible(unknown118, unknownf95_3, false);
      }
      if (data.unknown1c != 0) {
        const ARTS_DATA *hitArts = data.unknown10;
        gf::GF_OBJ_HANDLE *handle = hitArts != nullptr && hitArts->unknown0a_0 != 0 && hitArts->unknown10_0 == 0 ? unknown118 : gf::unknown020;
        BattleGlobal::get()->AddAttackDamage(handle, data.unknown1c, total, false);
      }
      if (ChainAttackManager::get()->IsProc(true)) {
        ChainAttackManager::get()->AddTotalDamage(guarded);
      }
      if (damage != 0) {
        SetBladeSupportCondition(4);
        TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(3), damage, 0);
      }
    } else {
      if (!data.unknown28.unknown0f_2 && unknown10f6 == 0 && parameter->GetHPRate() <= 0.3f) {
        if (attacker != nullptr && attacker != this) {
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(22), 0, 0);
          unknown10f6 = 0xa000;
        }
      }
      u32 hp = parameter->GetHP();
      gf::MsgObjectHealHp message(damage, 2, data.unknown28.unknown0f_3, &hitPosition);
      message.m_GF_OBJ_HANDLE = attacker != nullptr ? attacker->unknown118 : gf::unknown020;
      message.unknown20 = data.unknown28.unknown10_0;
      if (attacker != nullptr) {
        gf::GfObjUtil::getObj(attacker->unknown118)->sendMessage(GetObject(), message);
      } else {
        gf::GfObj *obj = GetObject();
        obj->sendMessage(obj, message);
      }
      amount = parameter->GetHP() - hp;
    }

    bool isEffect = false;
    if (!data.unknown28.unknown0f_1) {
      if ((isBlocked || isAttack) && !data.unknown28.unknown0f_0) {
        if (attacker != this && attacker != nullptr && !data.unknown28.unknown11_0) {
          const ARTS_DATA *arts = data.unknown10;
          bool isBloom = false;
          if (arts != nullptr && (arts->unknown02_6 | 2) == 3) {
            SetOneShotRimBloom(data.unknown28.unknown0c + 22);
            isBloom = true;
          }
          if ((data.unknown4d || isBlocked) && arts != nullptr) {
            isEffect = true;
            gf::GfComEffectCaster *caster = attacker->GetEffectCaster();
            if (caster != nullptr) {
              attacker->GetCharacterParameterConst(false);
              gf::MsgFxHit message;
              message.unknown10 = hitPosition;
              message.unknown34 = data.unknown28.unknown0c;
              message.unknown30 = data.unknown28.unknown0e;
              message.unknown40 = arts->unknown19_3;
              message.unknown3e = arts->unknown30[data.unknown18].unknown05;
              message.unknown38 = !data.unknown48;
              message.unknown3b = attacker->IsControlCharacterGroup();
              message.unknown39 = 1;
              message.unknown3c = isBlocked || data.unknown28.unknown10_4;
              message.unknown3d = 0;
              message.unknown3a = isBloom;
              gf::GfComProperty *property = GetComPropertyConst();
              if (property != nullptr) {
                gf::GfObj *sender = static_cast<gf::GfObj *>(property->unknown08);
                caster->recieveMessage(sender, message);
              }
            }
          }
        }
      }
    } else {
      BattleGlobal *global = BattleGlobal::get();
      if (!((global->unknown65df_0 || global->unknown5af0.unknown5b00.get() != nullptr) && BladeArtsManager::get()->IsRegister(unknown118)) && !SpAttackManager::get()->IsRegister(unknown118)) {
        isEffect = true;
        gf::GfComEffectCaster *caster = GetEffectCaster();
        if (caster != nullptr) {
          gf::GfComEffectCaster::EffectSetUp setup;
          setup.unknown28 = "cmn_000_007";
          setup.unknown38 = parameter->unknown28;
          caster->effectStart(setup, unknownc30.c_str());
        }
      }
    }

    if (isAttack || isEffect) {
      bool isGuardEffect = false;
      if (data.unknown28.unknown0f_7) {
        const CharacterParameter *own;
        if (m_player || ((own = GetCharacterParameterConst(false)) != nullptr && !own->m_invalidTarget && own->unknown10 != gf::unknown020)) {
          fw::EffectManager *manager = fw::EffectManager::get();
          if (unknown130[3] != 0) {
            manager->remove(unknown130[3]);
            unknown130[3] = 0;
          }
          unknown130[3] = manager->create("cmn_000_008", nullptr, true);
          isGuardEffect = true;
          UpdateBladeGuardEffect(&hitPosition);
        }
        AchieveCondition(Utility::BTL_ACHIEVE_COND_GUARD, 0);
      }

      if (isBlocked || data.unknown28.unknown10_4) {
        PlaySE(BTL_SE_HIT, 28, nullptr, true);
      } else if (total == 0) {
        PlaySE(BTL_SE_HIT, 26, nullptr, true);
      } else if (data.unknown28.unknown0f_7) {
        PlaySE(BTL_SE_HIT, isGuardEffect ? 29 : 30, &hitPosition, true);
      } else if (!data.unknown28.unknown0f_1) {
        const ARTS_DATA *arts = data.unknown10;
        if (arts != nullptr && arts->unknown10_0 != 0) {
          auto getBulletSE = [this, &data](int effect, BTL_SE &se, int &number) {
            u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET_EFFECT);
            int seType = GetSeType(static_cast<u16>(Bdat::getValCheck(bdat, "ImpSePack", effect, 2)), data.unknown28.unknown0c);
            if (seType != 0) {
              u8 slot = Bdat::getValCheck(bdat, "ImpSeSlot", effect, 1);
              if (slot) {
                se = static_cast<BTL_SE>(seType);
                number = slot;
                return true;
              }
            }
            return false;
          };
          int effect = arts->unknown11_4;
          BTL_SE se;
          int number;
          if (effect != 0 && getBulletSE(effect, se, number)) {
            unknownf77_4 = data.unknown28.unknown0c;
            PlaySE(se, number, &hitPosition, true);
          } else {
            PlayHitBulletSE(data.unknown28.unknown0c, &hitPosition);
          }
        } else {
          if (arts != nullptr && arts->unknown02_6 == ARTS_DATA::DATA_TYPE_ENEMY) {
            PlaySE(BTL_SE_HIT, arts->unknownb8_2.unknown02, &hitPosition, true);
          } else {
            PlayHitSE(data.unknown28.unknown0e, !data.unknown48, &hitPosition);
          }
          if (arts != nullptr && arts->unknown2e_2) {
            PlayHitAttrSE(data.unknown28.unknown0c, &hitPosition);
          }
        }
      }

      if (IsDead(0)) {
        DeadProc();
        if (!(isDead & 1) && parameter->GetHP() == 0) {
          ret.unknown00[7] = true;
          if (attacker != nullptr && attacker->IsPlayer() != IsPlayer()) {
            const CharacterParameter *attackerParameter = attacker->GetCharacterParameterConst(false);
            if (attackerParameter != nullptr) {
              attacker->SatisfyEnhanceCondition(44, attackerParameter->GetMaxHP(), 0.0f, nullptr, true);
            }
            f32 rate = attacker->GetFriendEnhanceRate(290, false);
            if (rate > 0.0f) {
              attacker->HealFriendHpRate(NextFloat(rate), 12, attacker);
            }
          }
        }
      } else {
        if (nextReaction != 0 && isBattle) {
          SetReaction(nextReaction, nextLevel, attacker, nextReaction == 1 || nextReaction == 2, nullptr, nullptr);
        }
        if (attacker != nullptr && data.unknown3c == 3) {
          unknown10fe = attacker->unknownf7d;
          unknown1100 = 30;
        }
        if (data.unknown28.unknown0f_7) {
          FluctuateKizuna(4, 1.0f);
        }
        if (data.unknown28.unknown10_1) {
          FluctuateKizuna(17, data.unknown20);
        }
        if (data.unknown28.unknown10_0) {
          FluctuateKizuna(14, 1.0f);
        }
        if (data.unknown45 != 0 && data.unknown46 == 0) {
          FluctuateKizuna(21, 1.0f);
        }
        if (parameter->IsBuff(22)) {
          CharacterParameter::unknown009 value;
          value.valueF32 = parameter->GetBuffEffect(22);
          int except = value.valueU32;
          const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
          for (int i = 0; i < 16; i++) {
            if (i == except) {
              continue;
            }
            ARTS_SLOT_DATA *slot = palette->unknown001(i, false);
            if (slot->unknown00_0 == 0) {
              break;
            }
            if ((slot->unknown01_3 | 2) == ARTS_DATA::DATA_TYPE_ENEMY) {
              slot->AddRecast(data.unknown20, false);
            }
          }
        }
      }
    }

    if (data.unknown4b && attacker != nullptr && attacker->m_player) {
      f32 enhance = attacker->GetHateEnhanceRate(data.unknown10);
      f32 rate = 1.0f;
      if (!data.unknown28.unknown0f_1 && data.unknown3c == 3) {
        rate = attacker->GetCharacterParameterConst(false)->IsBuff(8) ? 0.5f : 1.0f;
      }
      bool hasAmount = amount != 0;
      u32 isHeal = data.unknown28.unknown0f_1;
      HATE_FLUCTUATE_TYPE type;
      if (!m_player) {
        if (hasAmount && !isHeal && !data.unknown28.unknown11_0 && isAttack) {
          HateFluctuate(HATE_FLUCTUATE_TYPE_UNKNOWN_0, attacker, (enhance + 1.0f) * rate, amount);
        }
        type = HATE_FLUCTUATE_TYPE_UNKNOWN_5;
      } else {
        if (hasAmount && isHeal) {
          HateFluctuate(HATE_FLUCTUATE_TYPE_UNKNOWN_2, attacker, enhance + 1.0f, amount);
        }
        type = HATE_FLUCTUATE_TYPE_UNKNOWN_4;
      }
      const ARTS_DATA *arts = data.unknown10;
      if (arts != nullptr) {
        const CharacterParameter *attackerParameter = attacker->GetCharacterParameterConst(false);
        int artsClass = attackerParameter->GetClass();
        int classHate = 0;
        if (artsClass != 0) {
          u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_CLASS);
          classHate = static_cast<s8>(data.unknown10->unknown2d_0 ? Bdat::getValCheck(bdat, "AutoHate", artsClass, 4) : Bdat::getValCheck(bdat, "ArtsHate", artsClass, 4));
        }
        int hate;
        {
          gf::DataParamAcc acc(attacker->unknown118);
          hate = data.unknown10->unknown2d_0 ? acc.getArtsHate(false) : acc.getAutoHate(false);
        }
        int totalHate = data.unknown10->unknown2a + hate + classHate;
        if (totalHate != 0) {
          f32 value = totalHate * 0.01f;
          value = value * (enhance + 1.0f) * rate * data.unknown20;
          if (value > 0.0f) {
            HateFluctuate(type, attacker, value, attackerParameter->GetLevel());
          }
        }
      }
    }

    if (!data.unknown28.unknown0f_1 && isAttack) {
      if (attacker != nullptr && data.unknown10 != nullptr && attacker->IsPlayer() != IsPlayer()) {
        SatisfyEnhanceCondition(40, 0, 0.0f, attacker, true);
        SatisfyEnhanceCondition(248, 0, 0.0f, nullptr, true);
        unknown1102 = 0;
      }
      if (damage > 0) {
        unknown1106_3 = true;
        unknown1106_4 = true;
        if (!IsRegisterCommand(ActionCommand::COMMAND_TYPE_SUFFER_DAMAGE)) {
          ActionCommand *command = GetFreeCommand();
          if (command != nullptr) {
            static_cast<act_cmd::SUFFER_DAMAGE *>(command)->Initialize();
          }
        }
      }
      if (m_player && damage != 0 && unknowncc8 == 1) {
        gf::DataParamAcc acc(unknown118);
        if (acc.getBladeSet(false) == BattleGlobal::get()->unknown65dc && Utility::IsSatisfyCondition(5) && damageRatio(damage, parameter->GetMaxHP()) >= 0.25f && ml::mtRandf1() <= 0.3f) {
          int state = unknown10c6_0;
          if ((state == 2 || state == 4 || state == 5 || state == 6) && unknown107c == ACTION_ID_UNKNOWN_0E && unknown107e < 150) {
            StartBladeTimer(static_cast<BLADE_TIMER_MODE>(1));
          }
        }
      }
    }
  }

  bool isHit = !data.unknown28.unknown0f_1 && !data.unknown28.unknown0f_4;
  if (isHit && data.unknown10 != nullptr && attacker != nullptr && attacker->IsPlayer() != IsPlayer()) {
    SatisfyEnhanceCondition(174, parameter->GetMaxHP(), 0.0f, nullptr, true);
    if (m_player && BattleGlobal::get()->unknown65df_4) {
      const CharacterParameter *own = GetCharacterParameterConst(false);
      bool isDriver = own != nullptr && !own->m_invalidTarget && own->unknown10 != gf::unknown020;
      if (isDriver ? unknowncc8 == 1 : unknowncc8 == 1003) {
        SatisfyEnhanceCondition(331, 0, 0.0f, attacker, true);
      }
    }
  }
  if (ret.unknown08) {
    unknown10e0 = fmaxf(unknown10e0, 5.0f);
  }
}

// Inferred role: the animation names; original name unknown.
static const char *const unknown010[] = {"C_btidle",
                                         "C_idle",
                                         "C_btstart",
                                         "C_btend",
                                         "C_btmoveF",
                                         "C_btmoveB",
                                         "C_move",
                                         "C_btturnLA",
                                         "C_btturnLB",
                                         "C_btturnRA",
                                         "C_btturnRB",
                                         "C_max",
                                         "C_attack_%02d_%02d",
                                         "C_arts_%02d_%02d",
                                         "C_deathblow_%02d_%02d",
                                         "C_inculde",
                                         "C_bladedefense",
                                         "C_send",
                                         "C_send_02",
                                         "C_bladearts_%02d",
                                         "C_arts_%02d_%02d",
                                         "C_cheer",
                                         "C_weaponchange_00",
                                         "C_weaponchange_01",
                                         "C_weaponchange_02",
                                         "C_weaponchange_00",
                                         "C_weaponchange_02",
                                         "C_change_%02d",
                                         "C_reflection",
                                         "C_damage",
                                         "C_damage",
                                         "C_knockback",
                                         "C_down_00",
                                         "C_down_01",
                                         "C_bounce",
                                         "C_downpose",
                                         "C_rise",
                                         "C_dead",
                                         "C_help"};

const char *BattleCharacter::GetAnimationCommandName(ANIM_ID animId, int number, int sub) const {
  const char *name = unknown010[animId];
  switch (animId) {
  case ANIM_ID_C_ATTACK:
  case ANIM_ID_UNKNOWN_13:
  case ANIM_ID_C_DEATHBLOW:
  case ANIM_ID_UNKNOWN_20:
    unknownc7c.format(name, number, sub);
    name = unknownc7c.c_str();
    break;
  case ANIM_ID_C_BLADEARTS:
  case ANIM_ID_C_CHANGE:
    unknownc7c.format(name, number);
    name = unknownc7c.c_str();
    break;
  default:
    break;
  }
  return name;
}

const char *BattleCharacter::GetAnimationStateName(ANIM_ID animId, int number, int sub) const {
  const char *name = GetAnimationCommandName(animId, number, sub);
  bool isCommon;
  if (!IsDriver() || (!m_player && m_driverType != 0)) {
    isCommon = ((1ULL << animId) & (1ULL << ANIM_ID_C_DEATHBLOW | 1ULL << ANIM_ID_UNKNOWN_20)) == 0;
  } else {
    isCommon = ((1ULL << animId) & (1ULL << ANIM_ID_C_IDLE | 1ULL << ANIM_ID_C_MOVE | 1ULL << ANIM_ID_C_CHEER | 1ULL << ANIM_ID_UNKNOWN_30 | 1ULL << ANIM_ID_C_KNOCKBACK | 1ULL << ANIM_ID_C_DOWN_00 |
                                    1ULL << ANIM_ID_C_DOWN_01 | 1ULL << ANIM_ID_C_BOUNCE | 1ULL << ANIM_ID_C_DOWNPOSE | 1ULL << ANIM_ID_C_RISE | 1ULL << ANIM_ID_C_DEAD)) != 0;
  }
  if (isCommon) {
    unknownc94.format("S%s", name + 1);
  } else {
    unknownc94.format("S_%02d%s", gf::GfDataWeapon::getAsmWeaponType(unknownf7f), name + 1);
  }
  return unknownc94.c_str();
}

void BattleCharacter::CreateReflectEffect(const BattleCharacter *attacker) {
  if (attacker == nullptr) {
    return;
  }

  gf::GfComProperty *property = GetComPropertyConst();
  if (property == nullptr) {
    return;
  }
  gf::GfComEffectCaster *caster = GetEffectCaster();
  if (caster == nullptr) {
    return;
  }

  mm::Vec3 position;
  Misc::GetNodePosition(unknown118, unknownc30.c_str(), position);
  position.x = unknown10.x;
  position.z = unknown10.z;
  mm::Vec3 direction;
  f32 distance;
  {
    mm::Vec3 attackerPosition = attacker->unknown10;
    if (!Misc::CalcDirectionXZ(position, attackerPosition, direction)) {
      direction = unknown50;
    }
    f32 length = Misc::CalcLengthXZ(position, attackerPosition) * 0.65f;
    distance = mm::min(length, GetCharacterParameterConst(false)->unknown2c * 0.85f);
  }
  position.x += direction.x * distance;
  position.z += direction.z * distance;
  f32 rotation = Misc::CalcRotY(direction);

  gf::MsgFxHit message;
  message.unknown10 = position;
  message.unknown20 = mm::Vec3(0.0f, rotation, 0.0f);
  message.unknown3d = 1;
  gf::GfObj *owner = static_cast<gf::GfObj *>(property->unknown08);
  caster->recieveMessage(owner, message);
}

bool BattleCharacter::IsInAttackRange(int slot, f32 *distance) const {
  if (distance != nullptr) {
    *distance = 0.0f;
  }

  gf::GF_OBJ_HANDLE *handle = unknown120;
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  if (target == nullptr || target->IsDead(0)) {
    return false;
  }

  if (slot < 0) {
    if (unknown107c == ACTION_ID_ATTACK && unknown11e3_1) {
      slot = unknown11e2_0 < 2 ? unknown11e2_0 + 1 : 0;
    } else {
      slot = 0;
    }
  }

  ARTS_DATA data;
  GetSlotArtsData(data, slot, true, -1);
  if (data.unknown00_0 == 0) {
    return false;
  }

  f32 range = GetArtsAttackDistance(data);
  if (!data.unknown2d_3) {
    range *= GetCharacterParameterConst(false)->unknown28;
  }
  if (distance != nullptr) {
    *distance = range;
  }
  bool isOverlap = IsOverlapVert(target);
  return Misc::CheckInRange(unknown10, target, range, isOverlap);
}

const gf::EnviromentSensor *BattleCharacter::GetEnviromentSensor() const {
  gf::GfObj *obj = GetObject();
  if (m_player) {
    return obj->getComponent<gf::GfComPropertyPc>()->getEnvSensor();
  }
  gf::GfObj *owner = static_cast<gf::GfObj *>(obj->getComponent<gf::GfComPropertyEnemy>()->unknown08);
  return &owner->getComponent<gf::GfComEnvSensor>()->m_envSensor;
}

void BattleCharacter::BattleEndInitialize() {
  unknownf94_1 = false;
  unknownf94_2 = false;
  unknownf94_3 = false;
  unknownf94_4 = false;
  unknownf8d_2 = true;
  unknown1103 = 0;
  unknown10d0 = -1.0f;
  unknown10e0 = 0.0f;
  unknown10e4 = 0.0f;
  unknown10e8 = 0.0f;
  unknown10ec = 0.0f;
  unknown10f0 = 0.7f;
  unknown10f6 = 0;
  unknown1102 = 0;
  unknown1105_0 = 0;
  unknown1105_4 = 0;
  unknown1106_5 = 0;
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter != nullptr) {
    parameter->BattleEndInitialize();
  }
  if (IsControlCharacter()) {
    TalkManager::get()->unknown1577 = false;
  }
  if (m_player) {
    gf::GfObjUtil::setInvincible(unknown118, false, false);
  }
}

f32 BattleCharacter::GetHitEnhanceRate(HIT_ENHANCE_PARAM &) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 total = 0.0f;
  for (int i = 0; i < 3; i++) {
    f32 rate = 0.0f;
    int enhance = 0;
    switch (i) {
    case 0:
      if (gf::GfFieldTime::get() != nullptr) {
        enhance = gf::GfFieldTime::get()->getTimeRangeDN() == 6 ? 0xb4 : 0xb3;
      }
      break;
    case 1:
      if (GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX) {
        enhance = 0x140;
      }
      break;
    case 2:
      rate = GetFriendEnhanceRate(0x113, false);
      break;
    }
    if (enhance != 0) {
      rate = unknown011(parameter, enhance, rate);
    }
    total += rate;
  }
  return total;
}

f32 BattleCharacter::GetAvoidEnhanceRate(AVOID_ENHANCE_PARAM &) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  bool isKizunaStageMax = GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX;
  f32 total = 0.0f;
  for (int i = 0; i < 4; i++) {
    f32 rate = 0.0f;
    int enhance = 0;
    switch (i) {
    case 0: {
      f32 hpRate = parameter->GetHPRate();
      int last;
      if (hpRate >= 1.0f) {
        last = 0x6e;
      } else {
        last = 0x77 - static_cast<int>(hpRate * 10.0f);
      }
      if (last >= 0x6e) {
        for (int hpEnhance = 0x6e; hpEnhance <= last; hpEnhance++) {
          CharacterParameter::ENHANCE_DATA data;
          if (parameter->GetEnhanceEffect(data, hpEnhance)) {
            rate += data.unknown00;
            DispEnhanceName(data);
          }
        }
      }
      break;
    }
    case 1:
      if (unknown107c == ACTION_ID_MOVE) {
        enhance = 0x78;
      }
      break;
    case 2:
      if (isKizunaStageMax) {
        enhance = 0xfd;
      }
      break;
    case 3:
      rate = GetFriendEnhanceRate(0x113, false);
      break;
    }
    if (enhance != 0) {
      rate = unknown011(parameter, enhance, rate);
    }
    total += rate;
  }
  return total;
}

bool BattleCharacter::IsEnableGuard(ATTACK_POSITION position) const {
  if (!m_battle) {
    return false;
  }
  const CharacterParameter::unknown007 &weapon = GetCharacterParameterConst(true)->unknownb0Data;
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && !parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020) {
    return IsEnableBladeGuard();
  }
  return weapon.isGuardPosition(position);
}

f32 BattleCharacter::GetHateEnhanceRate(const ARTS_DATA *data) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  f32 total = 0.0f;
  if (data != nullptr) {
    for (int i = 0; i < 4; i++) {
      f32 rate = 0.0f;
      int enhance = -1;
      bool isDecrease = false;
      switch (i) {
      case 0:
        enhance = data->unknown2d_0 ? 0xa4 : 0xa2;
        break;
      case 1:
        enhance = data->unknown2d_0 ? 0xa3 : 0xa1;
        isDecrease = true;
        break;
      case 2:
        if (data->unknown03_0 != ARTS_DATA::ARTS_TYPE_HEAL) {
          enhance = 0x119;
          isDecrease = true;
        }
        break;
      case 3:
        enhance = 0x124;
        break;
      }
      if (enhance >= 0) {
        rate = unknown011(parameter, enhance, rate);
        if (isDecrease) {
          rate = -rate;
        }
      }
      total += rate;
    }
  }
  return total;
}

void BattleCharacter::ActionKnockBack() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0:
    if (SetAnimation(ANIM_ID_C_KNOCKBACK, false, 0, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknown066(false, false);
    phase = 1;
    break;
  case 1:
    if (!IsAnimationEnd() && !unknownf91_1) {
      if (!IsEnableCancelReaction() || unknownf8d_3) {
        break;
      }
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm == nullptr || !comAsm->execCmd("C_btidle", gf::ANIM_LAYER_UNKNOWN_0)) {
        break;
      }
      SetAnimationCallback(ANIM_ID_C_BTIDLE, 0, 0, "C_btidle");
    }
    if (!unknownf8d_3) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknownf8e_4 = true;
    phase = 3;
    break;
  case 2:
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  unknown107e = phase;
}

bool BattleCharacter::ProgressActionState(ACTION_ID actionId, int step, bool isCheck) {
  if (unknown107c != actionId) {
    return false;
  }

  switch (actionId) {
  case ACTION_ID_BLADE_ARTS:
    if (step == 1 && unknown107e == ACTION_PHASE_BLADE_ARTS_MOVE && IsDriver()) {
      if (!isCheck) {
        unknown107e = 9;
      }
      return true;
    }
    break;
  case ACTION_ID_SP_ATTACK:
    switch (step) {
    case 1:
      if (unknown107e == 2) {
        if (!isCheck) {
          unknown107e = 3;
        }
        return true;
      }
      break;
    case 2:
      if (unknown107e == 11) {
        if (!isCheck) {
          unknown107e = 12;
        }
        return true;
      }
      break;
    case 3:
      if (unknown107e == 8) {
        if (!isCheck) {
          unknown107e = 9;
        }
        return true;
      }
      break;
    }
    break;
  case ACTION_ID_BLADE_CHANGE:
    switch (step) {
    case 1:
      if (IsDriver() && unknown107e == 3) {
        if (!isCheck) {
          unknown107e = 4;
        }
        return true;
      }
      break;
    case 2:
      if (IsBlade() && unknown107e == 9) {
        if (!isCheck) {
          unknown107e = 10;
        }
        return true;
      }
      break;
    }
    break;
  }
  return false;
}

void BattleCharacter::AlphaAnimation(ALPHA_PROC_ID alpha) {
  int firstSet, lastSet;
  f32 time = 0.0f;
  if (alpha != ALPHA_PROC_UNKNOWN_17) {
    firstSet = lastSet = GetAlphaSetID(alpha);
  } else {
    firstSet = 0;
    lastSet = ALPHA_PROC_WEAPON;
    time = GetDt(false, true);
  }

  f32 rate[ALPHA_PROC_WEAPON + 1];
  for (int i = firstSet; i <= lastSet; i++) {
    rate[i] = 1.0f;
  }

  bool isSingle = alpha != ALPHA_PROC_UNKNOWN_17;
  int last = isSingle ? alpha : ALPHA_WEAPON_LAST;
  int first = isSingle ? alpha : 0;
  bool isAlive;
  if (!isSingle) {
    isAlive = unknown107c != ACTION_ID_UNKNOWN_17;
  }
  for (int i = first; i <= last; i++) {
    ALPHA_PROC_DATA &data = unknowndd8[i];
    if (!isSingle && !isAlive && m_player && !IsBlade()) {
      if (data.unknown0c > 0.0f) {
        unknown036(data);
      } else if (data.unknown08 >= 0.0f && data.unknown08 != 1.0f) {
        unknown036(data);
      }
    }

    if (data.unknown0c > 0.0f) {
      f32 elapsed = data.unknown10 + time;
      f32 ratio = elapsed >= data.unknown0c ? 1.0f : elapsed / data.unknown0c;
      data.unknown08 = data.unknown00 * (1.0f - ratio) + data.unknown04 * ratio;
      if (ratio >= 1.0f) {
        data.unknown0c = data.unknown10 = 0.0f;
        data.unknown00 = data.unknown08 = data.unknown04;
      } else {
        data.unknown10 = elapsed;
      }
    }

    if (data.unknown08 >= 0.0f) {
      int set = GetAlphaSetID(static_cast<ALPHA_PROC_ID>(i));
      if (set >= 0) {
        rate[set] *= data.unknown08;
      }
    }
  }

  int attribute = unknown002(this)->GetAttribute();
  for (int i = firstSet; i <= lastSet; i++) {
    if (i == 0 && IsBlade() && m_player && !BladeChangeManager::get()->IsRegister(unknown118)) {
      unknownf2c[i] = Misc::GetVolumeFadeAlphaRate(unknown118);
    }

    f32 value = rate[i];
    if (i == ALPHA_PROC_WEAPON || !isSingle) {
      if (i == ALPHA_PROC_WEAPON) {
        if (value != unknownf2c[i] || unknownf92_3 || (m_player && IsDriver() && unknown107c == ACTION_ID_UNKNOWN_17)) {
          if (unknownf92_2) {
            gf::GfGameMount *mount = gf::GfMountManager::getMount(gf::GfObjUtil::getMountHandle(unknown118, gf::GFATTACH_UNKNOWN_0));
            if (mount != nullptr) {
              for (u32 index = 0; index < 10; index++) {
                gf::GF_OBJ_HANDLE *handle = mount->m_weapon->getCurrentHandles()[index];
                if (handle != gf::unknown020) {
                  Misc::SetVolumeFadeRate(handle, value, attribute, -1);
                }
              }
            }
          }
        }
      } else if (value != unknownf2c[i]) {
        Misc::SetVolumeFadeRate(unknown118, value, attribute, static_cast<u32>(i) < ALPHA_PROC_WEAPON ? i : -1);
      }
    }
    unknownf2c[i] = value;
  }
}

// Inferred role: gives a satisfied enhance of the character to every character of the list; original name unknown.
static inline void unknown041(const CharacterParameter *parameter, const mm::mtl::FixedVector<u8, 90> &list, int enhance, CharacterParameter::SPECIAL_ENHANCE_TYPE type) {
  CharacterParameter::ENHANCE_DATA data;
  if (parameter->GetEnhanceEffect(data, enhance)) {
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : list) {
      CharacterParameter *other = manager->GetCharacterConst(id)->GetCharacterParameter(true);
      if (other != nullptr) {
        other->AddSpecialEnhanceRate(type, data.unknown00, data.unknown04);
      }
    }
  }
}

void BattleCharacter::SetupSpecialEnhanceData() {
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr || !m_battle || parameter->m_invalidTarget || IsDead(0)) {
    return;
  }

  const mm::Vec3 &position = unknown10;
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);

  // Inferred role: gives a satisfied enhance to every character of the list in the range of its parameter; original name unknown.
  auto addAroundEnhance = [&](int enhance, CharacterParameter::SPECIAL_ENHANCE_TYPE type) {
    CharacterParameter::ENHANCE_DATA data;
    if (parameter->GetEnhanceEffect(data, enhance)) {
      f32 range = data.unknown04;
      CharacterManager *manager = CharacterManager::get();
      for (u8 id : list) {
        BattleCharacter *character = manager->GetCharacterConst(id);
        if (Misc::CheckInRange(position, character, range, false)) {
          CharacterParameter *other = character->GetCharacterParameter(true);
          if (other != nullptr) {
            other->AddSpecialEnhanceRate(type, data.unknown00, data.unknown04);
          }
        }
      }
    }
  };

  {
    CharacterParameter::ENHANCE_DATA data;
    if (parameter->GetEnhanceEffect(data, 0x83)) {
      CharacterManager *manager = CharacterManager::get();
      for (u8 id : list) {
        if (id != unknownf7d) {
          BattleCharacter *character = manager->GetCharacterConst(id);
          CharacterParameter *other = character->GetCharacterParameter(true);
          if (other != nullptr && Misc::CheckInRange(position, character, 5.0f, false)) {
            other->AddSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_0, data.unknown00);
          }
        }
      }
    }
  }
  {
    CharacterParameter::ENHANCE_DATA data;
    if (parameter->GetEnhanceEffect(data, 0xa5)) {
      parameter->SetSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_1, data.unknown00);
    }
  }
  {
    CharacterParameter::ENHANCE_DATA data;
    if (parameter->GetEnhanceEffect(data, 0x141)) {
      BattleGlobal *global = BattleGlobal::get();
      global->unknown5b60 += data.unknown00;
    }
  }
  unknown041(parameter, list, 0x133, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_7);
  unknown041(parameter, list, 0x134, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_8);

  if (Utility::IsThirdCharacter(unknown118) || unknown040(this)) {
    unknown041(parameter, list, 0x120, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_3);
    unknown041(parameter, list, 0x121, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_4);
    unknown041(parameter, list, 0x123, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_5);
    {
      CharacterParameter::ENHANCE_DATA data;
      if (parameter->GetEnhanceEffect(data, 0x12c)) {
        mm::mtl::FixedVector<u8, 90> enemies;
        Utility::GetCharacterList(enemies, unknown118, Utility::CHECK_CHR_NUM_MODE_ENEMY, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE);
        f32 rate = fmaxf(1.0f - data.unknown00, 0.0001f);
        CharacterManager *manager = CharacterManager::get();
        for (u8 id : enemies) {
          CharacterParameter *other = manager->GetCharacterConst(id)->GetCharacterParameter(true);
          if (other != nullptr) {
            other->MinSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_6, rate);
          }
        }
      }
    }
    unknown041(parameter, list, 0x14a, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_9);
  }

  addAroundEnhance(0x167, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_10);
  addAroundEnhance(0x168, CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_11);
}

// Inferred role: gives the target of another character of the party which has one, else keeps the target; original name unknown.
static inline gf::GF_OBJ_HANDLE *unknown042(BattleCharacter *self, gf::GF_OBJ_HANDLE *handle) {
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, self->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
  CharacterManager *manager = CharacterManager::get();
  for (u8 id : list) {
    BattleCharacter *character = manager->GetCharacterConst(id);
    if (character->unknownf92_5) {
      self->unknownf92_7 = character->unknownf92_7;
      self->unknownf93_0 = character->unknownf93_0;
      if (character->unknown120 != gf::unknown020) {
        return character->unknown120;
      }
    }
  }
  return handle;
}

// Inferred role: true when the target chosen for the battle of a player character stays; original name unknown.
static inline bool unknown044(BattleCharacter *self) {
  if (!self->m_battle) {
    return false;
  }
  BattleGlobal *global = BattleGlobal::get();
  if (!global->unknown65de_0 || (global->unknown65da & 1) != 0 || ChainAttackManager::get()->IsProc(true) || self->unknownf8d_5) {
    return false;
  }
  gf::GF_OBJ_HANDLE *handle = self->unknown120;
  const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
  if (BattleGlobal::get()->unknown65de_1) {
    if (target == nullptr || !target->m_battle) {
      BattleCharacter *enemy = CharacterManager::get()->GetBattleEnemyCharacter(true, true);
      if (enemy != nullptr) {
        self->unknown120 = enemy->unknown118;
      }
    }
    return true;
  }
  return target != nullptr && !target->IsDead(0) && (target->m_battle || handle == BattleGlobal::get()->unknown10 || !BattleGlobal::get()->unknown65e0_6);
}

void BattleCharacter::UpdateTarget() {
  unknownf94_0 = false;
  gf::GfTargetProperty *property = GetObject()->getComponent<gf::GfComProperty>()->unknown18.get();
  if (property == nullptr) {
    return;
  }
  gf::GF_OBJ_HANDLE *fieldTarget = property->handle;

  if (IsControlCharacter()) {
    unknown120 = fieldTarget;
    if (!m_battle && BattleGlobal::get()->unknown65de_1) {
      BattleCharacter *enemy = CharacterManager::get()->GetBattleEnemyCharacter(true, true);
      if (enemy != nullptr) {
        gf::GfComBehaviorPc *behavior = GetObject()->getComponent<gf::GfComBehaviorPc>();
        if (behavior != nullptr) {
          gf::GF_OBJ_HANDLE *handle = enemy->unknown118;
          gf::pc::StateUtil::setTarget(*behavior, handle);
          unknown120 = handle;
        }
      }
    }
  } else {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->m_invalidTarget) {
      gf::GF_OBJ_HANDLE *handle = unknown128;
      if (handle == gf::unknown020) {
        handle = parameter->unknown5df_6 ? Utility::GetLeader() : parameter->unknown10;
      }
      unknown120 = handle;
    } else if (!m_player) {
      gf::GF_OBJ_HANDLE *handle = HateRingManager::get()->GetTargetHandle(unknown118);
      if (handle == gf::unknown020) {
        handle = Utility::GetLeader();
        const CharacterParameter *own = GetCharacterParameterConst(true);
        if (own != nullptr && own->IsInvalidTarget()) {
          handle = unknown042(this, handle);
        }
      }
      if (unknown120 != handle) {
        unknown120 = handle;
      }
    } else if (!unknown044(this)) {
      gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
      if (leader != gf::unknown020) {
        gf::GfObj *obj = gf::GfObjUtil::getObj(leader);
        if (obj != nullptr) {
          gf::GF_OBJ_HANDLE *handle = obj->getComponent<gf::GfComProperty>()->unknown18.get()->handle;
          if (handle != gf::unknown020 || gf::GfObjUtil::getObjType(handle) == gf::OBJECT_TYPE_ENEMY) {
            unknown120 = handle;
          }
        }
      }
    }
  }

  if (m_battle) {
    const CharacterParameter *own = GetCharacterParameterConst(true);
    if (own == nullptr || !own->m_invalidTarget) {
      CharacterParameter *parameter = GetCharacterParameter(true);
      if (parameter != nullptr && parameter->IsBuff(11)) {
        bool isKept = false;
        f32 effect = parameter->GetBuffEffect(11);
        if (effect != 0.0f) {
          int id = unknown045(effect);
          const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(id);
          if (target != nullptr && target->m_battle && !target->IsDead(0) && target->unknown118 != gf::unknown020) {
            if (target->unknown118 != fieldTarget) {
              unknown120 = target->unknown118;
            }
            LockTarget();
            isKept = true;
          }
        }
        if (!isKept) {
          parameter->ClearBuff(11, false);
        }
      }
    }
    if (unknown128 != gf::unknown020 && gf::GfObjUtil::getObj(unknown128) == nullptr) {
      unknown128 = gf::unknown020;
    }
  }

  if (gf::GfObjUtil::getObj(unknown120) == nullptr) {
    unknown120 = gf::unknown020;
  }
  if (m_battle) {
    unknownf94_0 = unknown120 != fieldTarget;
  }
}

void BattleCharacter::RegisterAlphaAnimation(ALPHA_PROC_ID id, f32 rate, f32 time, bool isGroup) {
  int last = id;
  int first = id;
  if (isGroup) {
    if (static_cast<u32>(id) < ALPHA_PROC_WEAPON) {
      first = 0;
      last = ALPHA_PROC_WEAPON - 1;
    } else if (static_cast<u32>(id - ALPHA_PROC_WEAPON) < ALPHA_PROC_WEAPON) {
      first = ALPHA_PROC_WEAPON;
      last = ALPHA_PROC_LAST;
    } else if (static_cast<int>(id) == ALPHA_PROC_UNKNOWN_17) {
      first = 0;
      last = ALPHA_WEAPON_LAST;
    } else {
      return;
    }
  }

  for (int i = first; i <= last; i++) {
    ALPHA_PROC_DATA &data = unknowndd8[i];
    if (time <= 0.0f) {
      data.unknown0c = data.unknown10 = 0.0f;
      data.unknown00 = data.unknown04 = data.unknown08 = rate;
      AlphaAnimation(static_cast<ALPHA_PROC_ID>(i));
    } else {
      f32 duration = data.unknown0c;
      f32 current = data.unknown08;
      if (!(duration > 0.0f) && current < 0.0f) {
        current = Misc::GetVolumeFadeAlphaRate(unknown118);
      }
      if (current == rate) {
        time = 0.001f;
      }
      data.unknown00 = current;
      data.unknown04 = rate;
      data.unknown08 = current;
      data.unknown0c = time;
      data.unknown10 = 0.0f;
    }
  }
}

// Inferred role: weapon mount type per animation, in the low three bits; original name unknown.
static const u8 unknown038[ANIMATION_INVALID] = {0x82, 0x81, 0x80, 0x00, 0x82, 0x82, 0x81, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x80, 0x82, 0x82, 0x82, 0x82, 0x82,
                                                 0x80, 0x00, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x82, 0x82, 0x81, 0x83, 0x83, 0x83, 0x83, 0x83, 0x83, 0x83, 0x82};

// Inferred role: fades a weapon of this character in; original name unknown.
static inline void unknown039(const BattleCharacter *character, gf::GF_OBJ_HANDLE *weapon) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(weapon);
  if (obj != nullptr) {
    gf::GfObj *parent = gf::GfObjUtil::getParentObj(obj);
    if (parent != nullptr && parent->unknownf8 == character->unknown118) {
      gf::SCOM_OBJ_ALPHA::create(weapon, 0.5f, 1.0f);
    }
  }
}

void BattleCharacter::SetAnimationCallback(ANIM_ID animId, int number, int sub, const char *state) {
  int oldAnim = unknownf7c;
  int oldNumber = unknowncb0;
  unknownf7c = animId;
  unknowncb0 = number;
  unknowncb4 = sub;

  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    unknownc60 = comAsm->getStateName();
  } else {
    unknownc60 = "";
  }
  SetAnimationSpeed(1.0f);
  unknownf80 = 0;
  unknowncdc = 1.0f;
  unknownce0 = 1.0f;
  unknown066(true, false);
  unknowncbc = 0.0f;
  unknownf91_1 = comAsm->isLoop(gf::ANIM_LAYER_UNKNOWN_0);
  unknownf91_2 = false;

  bool isWeaponFade = false;
  switch (oldAnim) {
  case 2:
    isWeaponFade = animId != ANIM_ID_C_BTIDLE || ChainAttackManager::get()->IsProc(false);
    break;
  case 3:
    isWeaponFade = !unknownf8e_4;
    break;
  }
  if (isWeaponFade && unknownf92_2) {
    gf::GF_OBJ_HANDLE *weapon = GetWeaponObjectHandle(false);
    unknown039(this, weapon);
    gf::GF_OBJ_HANDLE *second = GetWeaponObjectHandle(true);
    if (second != weapon) {
      unknown039(this, second);
    }
  }

  unknownf76_6 = unknown038[animId];
  if (unknownf76_6 == 3) {
    unknownf76_6 = unknownf8d_3;
  }

  bool isFace = false;
  if (animId != static_cast<ANIM_ID>(3) && animId != ANIM_ID_C_CHEER && !unknownf8e_4) {
    isFace = true;
    const char *appendix = static_cast<const char *>(GetAnimationAppendix(state + 2));
    if (appendix != nullptr) {
      mm::mtl::FixStr<64> name = appendix;
      isFace = name.unknown003("face") == -1;
    }
  }
  SetBattleFace(isFace, 1.0f / 3.0f);

  DeleteAnimSpecialProc();
  RegisterAnimSpecialProc(animId, number, sub);

  bool isBladeArtsStart = oldAnim == ANIM_ID_C_BLADEARTS && oldNumber == 1;
  if (oldAnim == 24 || isBladeArtsStart) {
    RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(oldAnim == ANIM_ID_C_BLADEARTS ? 13 : 12), 1.0f, 5.0f / 30.0f, false);
  }

  if (animId == ANIM_ID_C_MOVE) {
    comAsm->setVariable("V_speed", unknown002(this)->unknown48 * 108.0f);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The arts animations of the two arts actions. BattleCharacter::RegisterAnimSpecialProc (0x71000281c8). Forms tried without the helper with separate returns, written in the
// function: the condition as one expression (three operand orders), two conditional expressions, a switch setting a flag (two forms) and a helper returning the comparisons.
static inline bool isWeaponArtsAnimation(BattleCharacter::ACTION_ID actionId, BattleCharacter::ANIM_ID animId) {
  switch (actionId) {
  case BattleCharacter::ACTION_ID_ARTS:
    if (animId == BattleCharacter::ANIM_ID_UNKNOWN_13) {
      return true;
    }
    break;
  case BattleCharacter::ACTION_ID_BLADE_ARTS:
    if (animId == BattleCharacter::ANIM_ID_UNKNOWN_20) {
      return true;
    }
    break;
  default:
    break;
  }
  return false;
}

bool BattleCharacter::RegisterAnimSpecialProc(ANIM_ID animId, int a, int b) {
  const ACTION_ID actionId = static_cast<ACTION_ID>(unknown107c);
  int type = 0;
  if (m_player && unknowncc8 == 1 && actionId == ACTION_ID_ARTS && animId == ANIM_ID_UNKNOWN_13 && b == 1) {
    int slot = unknown108c;
    ARTS_DATA data;
    GetSlotArtsData(data, slot, false, -1);
    if (data.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER && data.unknownb8_0.unknown04 == 1 && (data.unknown08_5 == 1 || data.unknown08_5 == 17) && data.unknown08_0 == 4) {
      unknowndc8 = 6;
      unknowndcc = 40;
      type = ANIM_SPECIAL_PROC_TYPE_UNKNOWN_1;
    }
  }
  if (type == 0 && gf::GfDataWeapon::getAsmWeaponType(unknownf7f) == 15 && isWeaponArtsAnimation(actionId, animId) && b == 1) {
    bool isBall = false;
    {
      int slot = unknown108c;
      ARTS_DATA data;
      GetSlotArtsData(data, slot, false, -1);
      isBall = data.unknown10_0 != 0 && Bdat::getFlagVal(gf::GfDataBdat::getFP(gf::BDAT_BTL_BULLET), "Flag", data.unknown10_0, "Ball");
    }
    if (isBall) {
      mm::mtl::FixStr<32> name;
      name.format("%02d_arts_%02d_01", 15, a);
      const char *appendix = static_cast<const char *>(GetAnimationAppendix(name.c_str()));
      if (appendix != nullptr) {
        mm::mtl::FixStr<256> text(appendix);
        for (int i = 0; i < 2; i++) {
          static const char *const keys[] = {"st=", "ed="};
          int pos = text.unknown003(keys[i]);
          if (pos == -1) {
            break;
          }
          int keyLength = strlen(keys[i]);
          int end = text.unknown005(',', pos);
          if (end == -1) {
            end = text.length();
          }
          mm::mtl::FixStr<256> value;
          if (!text.empty()) {
            int start = pos + keyLength;
            int num = end - start;
            if (num == -1) {
              num = text.length() - start;
            }
            text.unknown001(value, start, num);
          }
          switch (i) {
          case 0:
            unknowndc8 = atoi(value.c_str());
            break;
          case 1:
            unknowndcc = atoi(value.c_str());
            break;
          }
        }
      }
      type = ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2;
    }
  }
  if (type == 0) {
    unknowndc4.unknown03_0 = 0;
    unknowndc4.unknown03_3 = 0;
    return false;
  }
  unknowndc4.unknown00 = animId;
  unknowndc4.unknown01 = a;
  unknowndc4.unknown02 = b;
  unknowndc4.unknown03_0 = type;
  return true;
}

void BattleCharacter::DeleteAnimSpecialProc() {
  if (unknowndc4.unknown03_0 != 0) {
    switch (unknowndc4.unknown03_0) {
    case 1:
      if (unknowndc4.unknown03_3 == 2) {
        gf::GfGameUtil::endWire(unknown118, 0.0f);
      }
      break;
    case ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2:
      if (unknownf92_2) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(14), 1.0f, 0.1f, false);
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        gf::OPTMNT type = gf::OPTMNT_UNKNOWN_1;
        if (parameter != nullptr) {
          type = parameter->m_invalidTarget ? gf::OPTMNT_UNKNOWN_3 : gf::OPTMNT_UNKNOWN_1;
        }
        gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, type);
      }
      break;
    default:
      break;
    }
    unknowndc4.unknown03_0 = 0;
    unknowndc4.unknown03_3 = 0;
  }
}

void BattleCharacter::AnimationSpecialProc() {
  if (unknowndc4.unknown03_0 == 0) {
    return;
  }
  unknown021 data = unknown023();
  if (data.isOtherAnimation(unknownf7c) || data.unknown01 != unknowncb0 || data.unknown02 != unknowncb4) {
    DeleteAnimSpecialProc();
    return;
  }

  int step = data.unknown03_3;
  switch (data.unknown03_0) {
  case 1:
    switch (step) {
    case 0:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndc8) - 5) {
        unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
        step = 1;
      }
      break;
    case 1:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndc8)) {
        gf::GfGameUtil::startWire(unknown118, unknown128, 3.0f * (1.0f / FRAME_RATE));
        step = 2;
      }
      break;
    case 2:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndcc)) {
        gf::GfGameUtil::endWire(unknown118, 3.0f * (1.0f / FRAME_RATE));
        step = 3;
      }
      break;
    }
    break;
  case ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2:
    switch (step) {
    case 0:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndc8) - 5) {
        unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
        step = 1;
      }
      break;
    case 1:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndc8)) {
        step = 2;
      }
      break;
    case 2:
      if (static_cast<int>(GetAnimationFrame()) >= static_cast<int>(unknowndcc)) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(14), 1.0f, 0.1f, false);
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        gf::OPTMNT type = gf::OPTMNT_UNKNOWN_1;
        if (parameter != nullptr) {
          type = parameter->m_invalidTarget ? gf::OPTMNT_UNKNOWN_3 : gf::OPTMNT_UNKNOWN_1;
        }
        gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, type);
        step = 3;
      }
      break;
    }
    break;
  }
  unknowndc4.unknown03_3 = step;
}

gf::GF_OBJ_HANDLE *BattleCharacter::GetNearHealPotPosition(f32 range, mm::Vec3 &position) const {
  mm::Vec3 myPosition = unknown10;
  const mm::mtl::FixedList<gf::GF_OBJ_HANDLE *, gf::GAME_UNKNOWN_1024> *list = gf::GfGameObj::getList(gf::OBJECT_TYPE_FIELD_OBJ);
  gf::GF_OBJ_HANDLE *result = gf::unknown020;
  if (list->size() > 0) {
    f32 limit = range < 0.0f ? range : range * range;
    f32 best = FLT_MAX;
    for (gf::GF_OBJ_HANDLE *handle : *list) {
      gf::GfObjSetupFieldObj *setup = mm::mtl::dynamicCast<gf::GfObjSetupFieldObj>(gf::GfObjManager::getObjInfo(handle)->unknown30);
      if (setup->unknown78 == gf::BDAT_BTL_HEAL_POT) {
        mm::Vec3 potPosition;
        if (Misc::GetObjectTransform(handle, potPosition, Misc::TRANS_TYPE_POSITION)) {
          f32 length = Misc::CalcSquareLength(myPosition, potPosition);
          if (!(length >= best) && (range < 0.0f || !(length > limit))) {
            position = potPosition;
            best = length;
            result = handle;
          }
        }
      }
    }
  }
  return result;
}

bool BattleCharacter::CheckInvalidSpAttack() {
  if (unknowncc8 == gf::BLADE_HIKARI) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return false;
    }
    int party = parameter->unknown1c;
    if (party >= 0 && DataManager::get()->unknown10758[party].unknown105_5) {
      if (DataManager::get()->unknown10758[party].unknown101 == SP_ATTACK_SLOT && !BattleGlobal::get()->unknown65df_1 && IsControlCharacterGroup()) {
        ARTS_SLOT_DATA &slot = const_cast<ARTS_SLOT_DATA &>(GetArtsSlotData(SP_ATTACK_SLOT, false, -1));
        if (slot.unknown00_0 == 0) {
          return false;
        }
        slot.ResetRecast(false, false);
        TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_UNKNOWN_19, 0, 0);
        return true;
      }
      return false;
    }
  }
  return false;
}

bool BattleCharacter::IsOverlapVert(const BattleCharacter *other) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  const CharacterParameter *otherParameter = other->GetCharacterParameterConst(true);
  if (otherParameter == nullptr) {
    return false;
  }
  f32 height = parameter->unknown30;
  f32 bottom = unknown10.y;
  f32 top = bottom + height;
  f32 otherTop = otherParameter->unknown30 + other->unknown10.y;
  if (other->unknown10.y <= bottom && bottom <= otherTop) {
    return true;
  }
  if (other->unknown10.y <= top && top <= otherTop) {
    return true;
  }
  if (bottom <= other->unknown10.y && other->unknown10.y <= top) {
    return true;
  }
  return otherTop <= top && bottom <= otherTop;
}

void BattleCharacter::HateFluctuate(HATE_FLUCTUATE_TYPE type, BattleCharacter *target, f32 value, int count) {
  if (!m_player) {
    if (target == nullptr || !target->m_player) {
      return;
    }
    f32 hate = 0.0f;
    int hateType = -1;
    switch (type) {
    case HATE_FLUCTUATE_TYPE_UNKNOWN_0: {
      f32 rate = BtlSystemBalanceAccess::get()->unknown95 * 0.01f;
      f32 base = count * value * rate;
      hate = (SatisfyEnhanceCondition(345, 0, 0.0f, nullptr, true) + 1.0f) * base;
      hateType = 0;
      break;
    }
    case HATE_FLUCTUATE_TYPE_UNKNOWN_1:
      hate = BtlSystemBalanceAccess::get()->unknown92 * 0.01f * value;
      hateType = 0;
      break;
    case HATE_FLUCTUATE_TYPE_UNKNOWN_3: {
      f32 rate = BtlSystemBalanceAccess::get()->unknown96 * 0.01f;
      hate = count * value * rate;
      hateType = 0;
      break;
    }
    case HATE_FLUCTUATE_TYPE_UNKNOWN_5:
      hate = ((count - 1) * 120.0f + 2000.0f) * value;
      hateType = 1;
      break;
    }
    CharacterParameter *parameter = GetCharacterParameter(true);
    if (parameter == nullptr) {
      return;
    }
    if (hateType == 0) {
      const FIGHT_COMBO_DATA *combo = parameter->GetFightComboDataConst();
      if (hate > 0.0f && combo->unknown00 == 3) {
        return;
      }
    }
    const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
    if (targetParameter == nullptr) {
      return;
    }
    int partyId = targetParameter->unknown1c;
    if (partyId < 0 || (targetParameter->m_invalidTarget && targetParameter->unknown5df_6)) {
      return;
    }
    static_cast<EnemyParameter *>(parameter)->AddHate(partyId, hateType, hate);
  } else {
    HATE_FLUCTUATE_TYPE enemyType;
    switch (type) {
    case HATE_FLUCTUATE_TYPE_UNKNOWN_2:
      enemyType = HATE_FLUCTUATE_TYPE_UNKNOWN_3;
      break;
    case HATE_FLUCTUATE_TYPE_UNKNOWN_4:
      enemyType = HATE_FLUCTUATE_TYPE_UNKNOWN_5;
      break;
    default:
      return;
    }
    gf::GF_OBJ_HANDLE *handle = unknown118;
    for (int id = 20; id < 90; id++) {
      BattleCharacter *enemy = CharacterManager::get()->GetCharacterConst(id);
      if (enemy != nullptr && enemy->m_battle && enemy->unknown120 == handle && !enemy->IsBlade() && !enemy->IsDead(0)) {
        enemy->HateFluctuate(enemyType, target, value, count);
      }
    }
  }
}

void BattleCharacter::KizunaAuraEffectProc() {
  int partyId = unknown002(this)->unknown1c;
  if (partyId >= 0 && m_battle && IsDisp() && !BladeChangeManager::get()->IsRegister(unknown118) && (IsBlade() || GetDriverType() != 2) &&
      !(IsBlade() && Utility::IsThirdCharacter(unknown118) && !SpAttackManager::get()->IsDispThirdChr()) && !gf::GfGameManager::isPlayEvent() && DataManager::get()->unknown001(partyId) &&
      GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX) {
    fw::EffectManager *manager = fw::EffectManager::get();
    if (unknown130[EFFECT_ID_KIZUNA_AURA] == 0) {
      unknown130[EFFECT_ID_KIZUNA_AURA] = manager->create("cmn_000_011", nullptr, true);
      gf::GfComEffectCaster *caster = gf::unknown196<gf::GfComEffectCaster>(unknown118);
      if (caster != nullptr) {
        caster->setCaster(unknown130[EFFECT_ID_KIZUNA_AURA]);
      }
    }
    if (unknown130[EFFECT_ID_KIZUNA_AURA] != 0) {
      mm::Vec3 scale(1.0f, 1.0f, 1.0f);
      manager->setParam(unknown130[EFFECT_ID_KIZUNA_AURA], unknown10, scale);
    }
  } else {
    DeleteKizunaAuraEffect();
  }
}

void BattleCharacter::ActionPutOutWeapon() {
  int phase = unknown107e;
  switch (phase) {
  case 0:
    if (!m_player) {
      gf::DataParamAcc acc(unknown118);
      if (acc.isWeaponDrawDisp()) {
        gf::SCOM_OBJ_ALPHA::createWeapon(unknown118, 0.5f, 1.0f);
      }
      if (unknown1105_0 != 0) {
        SetAction(ACTION_ID_IDLE, false, false, (unknown1105_0 << 16) | unknown1105_4, 0.0f);
        unknown10ec = 0.0f;
        unknown1105_0 = 0;
        unknown1105_4 = 0;
        return;
      }
    }
    if (unknownf82 & 2) {
      SetAction(ACTION_ID_IDLE, false, false, 1, 0.0f);
      return;
    }
    if (SetAnimation(static_cast<ANIM_ID>(2), true, 0, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknown066(false, false);
    if (IsControlCharacter()) {
      const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown120);
      if (target != nullptr) {
        const CharacterParameter *parameter = target->GetCharacterParameterConst(true);
        if (parameter != nullptr) {
          int level = parameter->GetLevel();
          if (parameter->IsNamed()) {
            level += 15;
          }
          int difference = level - GetCharacterParameterConst(true)->GetLevel();
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(0), difference, 0);
        }
      }
    }
    phase = 1;
    break;
  case 1:
    unknown11e3_1 = true;
    if (!unknownf91_1) {
      gf::GfComAsm *asmComponent = GetObject()->getComponent<gf::GfComAsm>();
      if (asmComponent != nullptr && !asmComponent->isEnd(static_cast<gf::AnimLayer>(0))) {
        break;
      }
    }
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  unknown107e = phase;
}

bool BattleCharacter::CheckAttackTiming(int start, int end) {
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }

  int slot = unknown10fa;
  bool isTalent = unknown1106_0;
  const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, isTalent, -1);
  ARTS_DATA data;
  slotData.GetArtsData(data);

  if (unknownf91_2) {
    unknown10fb = 0;
    unknown10f8 = 0;
  }
  int hitCount = data.unknown09_3;
  if (hitCount == 0) {
    unknown1106_1 = 1;
    unknown1106_2 = 1;
  }
  if (unknown10fb >= hitCount) {
    return false;
  }

  if (start == 0) {
    start = unknown10fb;
  }
  if (end < 0) {
    end = hitCount - 1;
  }
  f32 frame = GetAnimationFrame();
  if (start == 0 && unknowndc4.unknown03_0 == ANIM_SPECIAL_PROC_TYPE_UNKNOWN_2 && static_cast<int>(unknowndc8) >= 1) {
    data.unknown30[0].unknown00 = unknowndc8;
  }

  bool isProc = false;
  for (int i = start; i <= end; i++) {
    u16 mask = 1 << i;
    if ((unknown10f8 & mask) != 0) {
      continue;
    }
    int hitFrame = data.unknown30[i].unknown00;
    if (hitFrame == 0xff || frame < hitFrame) {
      break;
    }
    AttackTimingProc(slotData, data, i);
    unknown10f8 |= 1 << i;
    unknown10fb++;
    isProc = true;
  }
  return isProc;
}

void BattleCharacter::CheckWeaponDistance(gf::GF_OBJ_HANDLE *handle) {
  bool isOut = false;
  bool isBattle = IsBattle();
  if (handle != gf::unknown020 && isBattle) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      u8 range = parameter->unknownb0Data.unknownb4Data.unknownb8;
      if (range != 0) {
        const BattleCharacter *character = this;
        if (IsBlade() && !parameter->unknown5df_6) {
          character = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
        }
        if (character != nullptr && Misc::CheckInRange(character->unknown10, handle, range, false)) {
          isOut = parameter->unknownb0Data.unknownb4Data.unknownb7 == 0 || !Misc::CheckInRange(character->unknown10, handle, parameter->unknownb0Data.unknownb4Data.unknownb7, false);
        }
      }
    }
  }
  unknown1107_4 = isOut;
}

bool BattleCharacter::AI_Exit(ACTION_ID actionId) {
  switch (actionId) {
  case ACTION_ID_ATTACK:
    if (!IsControlCharacter()) {
      return false;
    }
    break;
  case ACTION_ID_ARTS:
    if (!IsOnSlide()) {
      return false;
    }
    break;
  case ACTION_ID_IDLE:
  case ACTION_ID_MOVE:
    break;
  default:
    return false;
  }

  if (!unknownf90_1) {
    if (BattleGlobal::get()->unknown65de_0) {
      unknown11d4 = 0.0f;
      return false;
    }
    unknown11d4 += m_systemDt;
    if (!(unknown11d4 >= 5.0f)) {
      return false;
    }
  } else {
    unknown11d4 = 0.0f;
  }

  BattleGlobal *global = BattleGlobal::get();
  if (!m_player) {
    if (ChainAttackManager::get()->IsProc(false)) {
      unknownf8e_7 = false;
      return false;
    }
    if (global->IsEnableBattle()) {
      if (!unknownf8e_5 && !unknownf8f_1) {
        return false;
      }
    } else if (global->unknown65de_2 && global->unknown65de_3) {
      return false;
    }
    if (IsDead(0)) {
      return false;
    }
    SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
    return true;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (unknownf93_3 || global->IsGameOver() || parameter->IsBuff(11) || ChainAttackManager::get()->IsProc(false) || global->unknown65de_10) {
    unknownf8e_7 = false;
    return false;
  }

  if (IsControlCharacter()) {
    if (unknownf8e_7) {
      SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
      return true;
    }
    if (global->IsEnableBattle()) {
      if (unknownf8e_5 || unknown120 == gf::unknown020 || gf::GfObjUtil::getObjType(unknown120) != gf::OBJECT_TYPE_ENEMY || IsOnSlide()) {
        SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
        return true;
      }
      if (unknownf8d_1) {
        if (!global->unknown65de_0 && actionId != ACTION_ID_ATTACK) {
          SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
          TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_ENEMY_WIN, global->unknown5b8c, 0);
          return true;
        }
      }
    } else if (!(global->unknown65de_2 && global->unknown65de_3)) {
      SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
      return true;
    }

    UIManager::get()->unknown44_2 = true;
    if (!UIManager::get()->unknown45_0 || !IsInputButton(gf::pc::INPUT_ID_UNKNOWN_6)) {
      return false;
    }
    global->unknown65df_4 = false;
    unknownf8e_7 = true;
    UIManager::get()->NotifyInput(UIManager::INPUT_TYPE_REVERSE_PALETTE_3, 0);
    return true;
  }

  if (!IsPlayer() && !IsBlade()) {
    return false;
  }
  if (unknownf8e_7) {
    SetAction(ACTION_ID_PUT_AWAY_WEAPON, false, false, 0, 0.0f);
    return true;
  }
  const BattleCharacter *character = nullptr;
  if (IsBlade() && !parameter->unknown5df_6) {
    character = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
  }
  if (character == nullptr) {
    if (global->unknown65de_0 && global->unknown65e0_7) {
      return false;
    }
    gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
    character = CharacterManager::get()->GetCharacterConst(leader);
    if (character == nullptr) {
      return false;
    }
  }
  // Without the local the battle flag of the other character is read as one byte (decision 61).
  bool isBattle = character->IsBattle();
  if (character->unknown107c != ACTION_ID_PUT_AWAY_WEAPON && isBattle && !IsOnSlide()) {
    return false;
  }
  unknownf8e_7 = true;
  if (IsBlade() && unknowncc8 == BLADE_BDAT_ID_UNKNOWN_3EB) {
    global->unknown65df_4 = false;
  }
  return false;
}

bool BattleCharacter::AI_Arts(ACTION_ID actionId, int slot) {
  if (GetCharacterParameterConst(true)->IsBuff(13)) {
    return false;
  }
  bool isAuto = false;
  bool isInput = false;
  if (IsControlCharacter()) {
    if (slot < 0) {
      if (!UIManager::get()->unknown45_0) {
        return false;
      }
      if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_7)) {
        slot = 0;
      } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_8)) {
        slot = 1;
      } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_9)) {
        slot = 2;
      }
      isInput = slot >= 0;
    }
  } else {
    if (IsBlade()) {
      return false;
    }
    if (m_player) {
      if (!BattleGlobal::get()->unknown65e0_6) {
        return false;
      }
      if (!Utility::AI_CheckState(unknown120, Utility::CHECK_STATE_UNKNOWN_0, 0) && unknown120 != BattleGlobal::get()->unknown10) {
        return false;
      }
    }
    if (GetCharacterParameterConst(true) == nullptr) {
      return false;
    }
    constexpr int ARTS_SLOT_NUM = 3;
    int first = slot < 0 ? 0 : slot;
    int last = slot < 0 ? ARTS_SLOT_NUM - 1 : slot;
    if (slot >= 0) {
      slot = -1;
    }
    int list[ARTS_SLOT_NUM];
    int count = 0;
    for (int i = first; i <= last; i++) {
      if (IsEnableArts(-1, i, 0, gf::unknown020) == 0) {
        list[count++] = i;
      }
    }
    if (count == 1) {
      slot = list[0];
      isAuto = true;
    } else if (count >= 2) {
      slot = list[ml::mtRand(count)];
      isAuto = true;
    }
  }
  if (slot < 0) {
    return false;
  }
  bool isChain = ChainAttackManager::get()->IsProc(true);
  int chainType = 0;
  if (unknown10d0 > 0.0f) {
    switch (actionId) {
    case ACTION_ID_ATTACK:
      switch (unknown11e2_0) {
      case 0:
        chainType = 1;
        break;
      case 1:
        chainType = 2;
        break;
      case 2:
        chainType = 3;
        break;
      }
      break;
    case ACTION_ID_ARTS:
      if (unknown11e3_1) {
        chainType = 4;
      }
      break;
    case ACTION_ID_BLADE_CHANGE:
      if (unknown11e3_1) {
        chainType = 5;
      }
      break;
    }
  }
  bool result = StartArts(slot, isChain, isAuto);
  if (result && chainType != 0) {
    if (chainType >= 1 && chainType <= 3) {
      unknown10c7 = unknown11e2_0;
    }
    int chain;
    bool isUnknown;
    switch (chainType & 7) {
    case 1:
      chain = 2;
      isUnknown = true;
      break;
    case 2:
      chain = 3;
      isUnknown = true;
      break;
    case 3:
      chain = 4;
      isUnknown = true;
      break;
    case 4:
    case 5:
      chain = 13;
      isUnknown = false;
      break;
    default:
      chain = 0;
      break;
    }
    if (chain != 0) {
      SuccessChain(chain, isUnknown);
      unknown10c9_7 = true;
    }
  }
  if (isInput) {
    UIManager::get()->NotifyInput(UIManager::INPUT_TYPE_ARTS_PALETTE, slot);
  }
  return result;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build
// gives a symbol. Tells whether a driver of the party already goes to a rescue. Used by AI_Rescue (0x7100059afc); with the search written in the caller it
// does not match (538 of 545 instructions, 9 wrong targets).
inline bool BattleCharacter::isAnyRescueMoving() const {
  CharacterManager *manager = CharacterManager::get();
  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list,
                            unknown118,
                            Utility::CHECK_CHR_NUM_MODE_FRIEND,
                            Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
  for (int index : list) {
    if (manager->GetCharacterConst(index)->IsRescue()) {
      return true;
    }
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build
// gives a symbol. Tells whether the rescue AI may pick the driver as far as talking goes. Used by AI_Rescue (0x7100059afc); with the tests written in the
// caller it does not match (544 of 545 instructions, 17 other ones).
static inline bool isNotTalked(const BattleCharacter *character, CharacterManager *manager) {
  if (TalkManager::get()->IsTalk(character->unknownf7d)) {
    return false;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter != nullptr && !parameter->unknown5df_6) {
    int buddy = manager->SearchCharacter(parameter->unknown10);
    if (buddy >= 0 && TalkManager::get()->IsTalk(buddy)) {
      return !(BattleGlobal::get()->unknown86c < 0.2f);
    }
  }
  return true;
}

bool BattleCharacter::AI_Rescue(ACTION_ID actionId, int target) {
  if (BattleGlobal::get()->IsGameOver() || !m_player) {
    return false;
  }
  if (IsBlade() || GetCharacterParameterConst(true)->IsBuff(13)) {
    return false;
  }
  if (unknown1178 == AI_STATE_ACTIVE && unknown1160.unknown00 != 20 && unknown1160.unknown00 != ACTION_ID_IDLE) {
    return false;
  }
  if (actionId != ACTION_ID_IDLE && actionId != ACTION_ID_MOVE && actionId != ACTION_ID_ATTACK) {
    return false;
  }
  if (DataManager::get()->GetPartyGauge() < 100) {
    return false;
  }

  bool isControl = IsControlCharacter();
  bool isAuto;
  bool isAll;
  bool isPressed;
  f32 limit;
  if (!isControl) {
    if (isAnyRescueMoving()) {
      return false;
    }
    isAll = target < 0;
    isPressed = true;
    limit = -1.0f;
    isAuto = true;
  } else {
    isPressed = IsInputButton(gf::pc::INPUT_ID_UNKNOWN_18);
    isAll = false;
    limit = 3.0f;
    isAuto = false;
  }

  CharacterManager *manager = CharacterManager::get();
  int partyId = GetCharacterParameterConst(true)->unknown1c;
  int bestId = -1;
  f32 bestDistance = FLT_MAX;
  gf::GF_OBJ_HANDLE *bestHandle;
  const BattleCharacter *best;
  for (int i = 0; i < 3; i++) {
    if (i == partyId) {
      continue;
    }
    gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(i);
    if (handle == gf::unknown020) {
      continue;
    }
    const BattleCharacter *character = manager->GetCharacterConst(handle);
    if (character == nullptr || !character->IsDead(0)) {
      continue;
    }
    if (character->m_battle && !character->unknownf93_7) {
      continue;
    }
    if (target >= 0 && character->unknownf7d != target) {
      continue;
    }
    if (isAll && !character->IsControlCharacter()) {
      continue;
    }
    if (isAuto && !isNotTalked(character, manager)) {
      continue;
    }
    f32 distance = (unknown10 - character->unknown10).unknown007();
    if (bestDistance < distance || (limit >= 0.0f && limit < distance)) {
      continue;
    }
    bool isNear = !(fabsf(unknown10.y - character->unknown10.y) > BtlSystemBalanceAccess::get()->unknownef);
    bestId = isNear ? i : bestId;
    bestDistance = isNear ? distance : bestDistance;
    best = isNear ? character : best;
    bestHandle = isNear ? handle : bestHandle;
  }
  if (bestId < 0) {
    return false;
  }

  if (isAll && isPressed) {
    // Inferred role: rank of the drivers who could rescue; original type name unknown.
    struct RESCUER_DATA {
      int unknown00;
      f32 unknown04;
      f32 unknown08;
    };
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    CharacterManager *characterManager = CharacterManager::get();
    RESCUER_DATA rescuers[3];
    int count = 0;
    for (int index : list) {
      BattleCharacter *character = characterManager->GetCharacterConst(index);
      if (character != best) {
        rescuers[count].unknown00 = index;
        rescuers[count].unknown04 = character->SatisfyEnhanceCondition(169, 0, 0.0f, nullptr, true);
        rescuers[count].unknown08 = Misc::CalcSquareLengthXZ(character->unknown10, best->unknown10);
        count++;
      }
    }
    const RESCUER_DATA *first = nullptr;
    for (int i = 0; i < count; i++) {
      const RESCUER_DATA *previous = first;
      first = &rescuers[i];
      if (previous != nullptr && !(first->unknown04 > previous->unknown04)) {
        const RESCUER_DATA *current = first;
        first = previous;
        if (current->unknown04 == previous->unknown04 && current->unknown08 < previous->unknown08) {
          first = current;
        }
      }
    }
    if (first == nullptr || first->unknown00 != unknownf7d) {
      isPressed = false;
    }
  }

  if (isPressed) {
    if (bestDistance <= 3.0f) {
      SetAction(ACTION_ID_RESCUE, true, false, bestId, 0.0f);
      return true;
    }
    if (isAuto) {
      gf::GF_OBJ_HANDLE *handle = bestHandle != gf::unknown020 ? bestHandle : unknown120;
      mm::Vec3 position;
      mm::Vec3 direction;
      if (!Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
        return false;
      }
      if (!GetTargetPosDirection(position, direction, true, true)) {
        return false;
      }
      DeleteRegisterCommand(ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE);
      ActionCommand *command = GetFreeCommand();
      if (command == nullptr) {
        return false;
      }
      static_cast<act_cmd::MOVE_DIR_RATE *>(command)->Initialize(direction, 1.0f, false);

      f32 distance = 3.0f - unknown002(this)->unknown2c;
      const CharacterParameter *parameter = best->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        distance -= parameter->unknown2c;
      }
      AI_MOVE_TARGET_PARAM param;
      param.unknown34 = ACTION_ID_RESCUE;
      param.unknown38 = bestId;
      param.unknown30 = distance;
      param.unknown3c = 10.0f;
      param.unknown00 = bestHandle;
      param.unknown10 = mm::Vec3::zero;
      param.unknown20 = direction;
      SetAiMoveTarget(param);
    } else {
      return false;
    }
    unknown11e3_2 = true;
    return true;
  }
  if (isControl && bestDistance <= 3.0f) {
    UIManager::get()->RegisterRescueUI(bestHandle);
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Tells whether the special attack can follow the action. Used by AI_SpAttack (0x710005c024); the mask test written in the caller
// (351 instructions against 354) and flags set by the switch (350 to 352) do not give the game's code, nor does this helper with bool (355).
static inline u16 isSpAttackAction(BattleCharacter::ACTION_ID actionId, u16 isChange) {
  switch (actionId) {
  case BattleCharacter::ACTION_ID_IDLE:
  case BattleCharacter::ACTION_ID_MOVE:
  case BattleCharacter::ACTION_ID_ATTACK:
  case BattleCharacter::ACTION_ID_ARTS:
    return 1;
  default:
    return actionId == BattleCharacter::ACTION_ID_BLADE_CHANGE && isChange;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Refuses the special attack with the error sound. Used by AI_SpAttack (0x710005c024); written out (357 instructions), as
// lambdas (363) and with one argument (355) the game's code does not come out.
static inline bool rejectSpAttack(bool isCheck, bool isInput) {
  if (!isCheck && isInput) {
    BattleGlobal::get()->PlayErrorSE();
  }
  return false;
}

bool BattleCharacter::AI_SpAttack(ACTION_ID actionId, bool isCheck, bool isOrder) {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr || (!parameter->m_invalidTarget && parameter->unknown10 == gf::unknown020)) {
    return false;
  }
  bool isInput = false;
  if (IsControlCharacter()) {
    if (!isOrder || !UIManager::get()->unknown45_0 || UIManager::get()->unknown28 || UIManager::get()->unknown20 != gf::unknown020 || !IsInputButton(gf::pc::INPUT_ID_UNKNOWN_16)) {
      return false;
    }
    isInput = true;
  } else if (m_player) {
    if (!BattleGlobal::get()->unknown65e0_6) {
      return false;
    }
    if (!Utility::AI_CheckState(unknown120, Utility::CHECK_STATE_UNKNOWN_0, 0) && unknown120 != BattleGlobal::get()->unknown10) {
      return false;
    }
    if (BladeArtsManager::get()->unknown198 > 0 || SpAttackManager::get()->unknown208 > 0) {
      return false;
    }
  }
  gf::GF_OBJ_HANDLE *driverHandle;
  gf::GF_OBJ_HANDLE *bladeHandle;
  if (IsDriver()) {
    if (m_player) {
      if (!isInput && Utility::IsSatisfyCondition(1)) {
        return false;
      }
    } else if (isOrder) {
      return rejectSpAttack(isCheck, isInput);
    }
    driverHandle = unknown118;
    bladeHandle = parameter->unknown10;
  } else if (parameter->unknown5df_6) {
    driverHandle = parameter->unknown10;
    bladeHandle = unknown118;
  } else {
    return rejectSpAttack(isCheck, isInput);
  }
  const CharacterParameter *driverParameter = CharacterManager::get()->GetCharacterConst(driverHandle)->GetCharacterParameterConst(true);
  if (!driverParameter->IsBuff(13) && !driverParameter->IsBuff(14)) {
    int partyId = parameter->unknown1c;
    if (partyId >= 0) {
      DataManager *dataManager = DataManager::get();
      if (dataManager->unknown10758[partyId].unknown104_0) {
        int spSlot = dataManager->unknown10758[partyId].unknown101;
        if (spSlot >= 0 && isSpAttackAction(actionId, unknown11e3_1)) {
          BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
          if (blade->IsActBladeArts(spSlot, false) >= 0 && !blade->CheckInvalidSpAttack()) {
            CharacterManager *characterManager = CharacterManager::get();
            gf::GF_OBJ_HANDLE *target = characterManager->GetCharacterConst(driverHandle)->unknown120;
            if (!isInput && m_player) {
              const BattleCharacter *enemy = characterManager->GetCharacterConst(target);
              if (enemy != nullptr) {
                int attribute = parameter->GetAttribute();
                if (enemy->unknown180.GetNextElementalComboID(attribute, true, false) != 0 &&
                    !enemy->unknown180.IsEnableElementalCombo(attribute, static_cast<u8>(spSlot) == SP_ATTACK_SLOT ? 100 : spSlot + 1, true, false)) {
                  return false;
                }
              }
            }
            bool isHeight = IsEnableArtsHeight(false);
            if (isCheck || !isHeight) {
              return isHeight;
            }
            gf::GF_OBJ_HANDLE *registrant = IsBlade() ? dataManager->unknown10758[partyId].unknown00 : driverHandle;
            bool isRegistered;
            if (static_cast<u8>(spSlot) == SP_ATTACK_SLOT) {
              ARTS_DATA data;
              GetSlotArtsData(data, SP_ATTACK_SLOT, false, -1);
              isRegistered = SpAttackManager::get()->RegisterSpAttack(driverHandle, bladeHandle, target, data.unknownb8_3.unknown2b_3, false);
            } else {
              isRegistered = BladeArtsManager::get()->RegisterBladeArts(registrant, bladeHandle, target, -1, false, false);
            }
            if (!isRegistered) {
              return rejectSpAttack(false, isInput);
            }
            if (unknown10d0 > 0.0f) {
              SuccessChain(SP_ATTACK_SLOT, false);
            }
            if (isInput) {
              UIManager::get()->NotifyInput(UIManager::INPUT_TYPE_SPECIAL_GAUGE, 0);
            }
            return true;
          }
        }
      }
    }
  }
  return rejectSpAttack(isCheck, isInput);
}

bool BattleCharacter::AI_Attack(ACTION_ID actionId, bool isEnable) {
  if (IsBlade()) {
    return false;
  }
  if (!m_player && (!IsDriver() || m_driverType != 0)) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(false)) {
    return false;
  }
  if (unknown1178 == AI_STATE_ACTIVE && unknown1160.unknown00 != ACTION_ID_IDLE) {
    return false;
  }
  if (GetCharacterParameterConst(true)->IsBuff(13)) {
    return false;
  }
  int slot;
  switch (actionId) {
  case ACTION_ID_IDLE:
    if (!IsControlCharacter()) {
      if (IsBlade()) {
        return false;
      }
      if (m_player) {
        if (!BattleGlobal::get()->unknown65e0_6) {
          return false;
        }
        if (!Utility::AI_CheckState(unknown120, Utility::CHECK_STATE_UNKNOWN_0, 0) && unknown120 != BattleGlobal::get()->unknown10) {
          return false;
        }
      }
    }
    slot = 0;
    break;
  case ACTION_ID_ATTACK: {
    if (!isEnable || !unknown11e3_0) {
      return false;
    }
    gf::GfComAsm *asmComponent = GetObject()->getComponent<gf::GfComAsm>();
    if (asmComponent != nullptr && !asmComponent->isEnd(static_cast<gf::AnimLayer>(0))) {
      return false;
    }
    if (unknown11e2_0 == 2) {
      return false;
    }
    if (unknown128 != unknown120 || CharacterManager::get()->IsCharacterDead(unknown128)) {
      return false;
    }
    slot = unknown11e2_0 < 2 ? unknown11e2_0 + 1 : 0;
    break;
  }
  default:
    return false;
  }
  f32 distance;
  if (!IsInAttackRange(slot, &distance)) {
    return false;
  }
  SetAction(ACTION_ID_ATTACK, true, false, slot, 0.0f);
  return true;
}

bool BattleCharacter::IsProcAI(bool isIgnoreBuff) const {
  if (!m_battle) {
    return false;
  }
  if (!m_player && gf::GfGameManager::isStopEnemyAttack()) {
    return false;
  }
  if (!BattleGlobal::get()->IsEnableBattle() || unknownf8e_5) {
    return false;
  }
  int isLockArtsPalette = BattleGlobal::get()->unknown65de_0;
  if (unknownf8d_1) {
    if (!isLockArtsPalette) {
      return false;
    }
  }
  if (unknownf8f_1 || unknownf8e_7) {
    return false;
  }
  if (m_player && !IsBlade()) {
    if (unknown120 == gf::unknown020 || gf::GfObjUtil::getObjType(unknown120) != gf::OBJECT_TYPE_ENEMY) {
      return false;
    }
  }
  if (IsBanOperate()) {
    return false;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return false;
  }
  int partyId = parameter->unknown1c;
  if (partyId >= 0) {
    if (!DataManager::get()->unknown10758[partyId].unknown105_5) {
      return false;
    }
    if (m_player && partyId == DataManager::get()->unknown132a0) {
      return false;
    }
    if (BladeChangeManager::get()->IsRegister(unknown118) && (IsBlade() || !unknown11e3_1)) {
      return false;
    }
    if (BladeArtsManager::get()->IsRegister(unknown118) || SpAttackManager::get()->IsRegister(unknown118)) {
      return false;
    }
  }
  if (ChainAttackManager::get()->IsProc(false) || IsDead(0) || unknown11cc > 0.0f) {
    return false;
  }
  if (!isIgnoreBuff && parameter->IsBuff(IsBlade() ? 0xe : 0xd)) {
    return false;
  }
  if (m_player) {
    return !GetObject()->getComponent<gf::GfComPropertyPc>()->unknown110.unknown110_7;
  }
  return true;
}

inline int BattleCharacter::SetAnimation(ANIM_ID animId, bool isSkipSame, int number, int sub, bool isUnknown, bool isState) {
  if (isSkipSame && unknownf7c == animId) {
    return 2;
  }
  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    const char *command = GetAnimationCommandName(animId, number, sub);
    if (command != nullptr && isSkipSame) {
      const char *current = comAsm->getStateName();
      if (current != nullptr && strcmp(command + 2, current + 2) == 0) {
        return 2;
      }
    }
    if (command != nullptr && comAsm->execCmd(command)) {
      SetAnimationCallback(animId, number, sub, command);
      return 0;
    }
    if (isState) {
      gf::GfComAsm *stateAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (stateAsm != nullptr) {
        const char *state = GetAnimationStateName(animId, number, sub);
        if (stateAsm->setState(state)) {
          SetAnimationCallback(animId, number, sub, state);
          return 0;
        }
      }
    }
  }
  return 1;
}

// Inferred role: adds an achievement condition for the character, or for the driver of a blade; original name unknown.
static void unknown015(const BattleCharacter *character, Utility::BTL_ACHIEVE_COND condition) {
  gf::GF_OBJ_HANDLE *const *handle = &character->unknown118;
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    handle = parameter->unknown5df_6 ? nullptr : &parameter->unknown10;
  }
  if (handle != nullptr) {
    Utility::AchieveCondition(condition, *handle, 0);
  }
}

void BattleCharacter::ActionKizunaMax() {
  int phase = unknown107e;
  switch (phase) {
  case 0:
    if (SetAnimation(static_cast<ANIM_ID>(11), true, 0, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknown066(false, false);
    phase = 1;
    break;
  case 1: {
    gf::GfComAsm *asmComponent = GetObject()->getComponent<gf::GfComAsm>();
    if (asmComponent == nullptr || asmComponent->getLocalTime(static_cast<gf::AnimLayer>(0)) * FRAME_RATE < 30.0f) {
      break;
    }

    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    DataManager *dataManager = DataManager::get();
    GROUP_BLADE_DATA *blade = dataManager->unknown10758[parameter->unknown1c].unknown001(-1);
    blade->unknown19_0 = true;
    blade->SetGauge(1000.0f, false);
    if (m_player) {
      unknown015(this, static_cast<Utility::BTL_ACHIEVE_COND>(3));
    }
    if (!parameter->unknown5df_6) {
      BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr) {
        if (buddy->GetCharacterParameterConst(true) != nullptr) {
          buddy->SatisfyEnhanceCondition(251, 0, 0.0f, nullptr, true);
        }
        buddy->SatisfyEnhanceCondition(285, 0, 0.0f, nullptr, true);
      }
    }
    if (m_player) {
      u32 point = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_TRUST_UP), "Point", 2, 2));
      if (point != 0) {
        const CharacterParameter *own = GetCharacterParameterConst(true);
        if (own != nullptr) {
          int partyId = own->unknown1c;
          if (DataManager::get()->unknown001(partyId)) {
            u32 id = DataManager::get()->unknown10758[partyId].unknown001(-1)->unknown24;
            if (id - 1001 <= 999) {
              gf::SCOM_ADD_TRUST::create(id, point);
            }
          }
        }
      }
    }
    unknownf92_6 = true;
    phase = 2;
    break;
  }
  case 2: {
    gf::GfComAsm *asmComponent = GetObject()->getComponent<gf::GfComAsm>();
    if (asmComponent != nullptr && !asmComponent->isEnd(static_cast<gf::AnimLayer>(0)) && !unknownf91_1) {
      break;
    }
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  }
  unknown107e = phase;
}

void BattleCharacter::UpdateHateRingData() {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    return;
  }

  int index = -1;
  if (m_player) {
    mm::Vec3 position = unknown10;
    position.y += 0.3f;
    const gf::EnviromentSensor *sensor = GetEnviromentSensor();
    if (sensor->unknown24_1) {
      f32 waterHeight = sensor->m_verticalData.unknown70.unknown00 + 0.1f;
      position.y = position.y > waterHeight ? position.y : waterHeight;
    }
    int partyId = GetCharacterParameterConst(true)->unknown1c;
    HateRingManager::get()->UpdateRing(partyId, position, unknown50);
    return;
  }

  if (m_battle) {
    const CharacterParameter *enemy = GetCharacterParameterConst(true);
    if (!enemy->IsInvalidTarget() && !IsDead(0)) {
      if (CheckAttackAction(static_cast<ACTION_ID>(unknown107c), true) && !unknown11e3_1) {
        gf::GF_OBJ_HANDLE *handle = unknown128;
        const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
        if (target != nullptr) {
          if (!target->m_player) {
            return;
          }
          const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
          if (targetParameter != nullptr) {
            index = targetParameter->unknown1c;
          }
        }
      }
      if (index < 0) {
        index = static_cast<const EnemyParameter *>(enemy)->GetHateTarget();
      }
    }
  }
  HateRingManager::get()->SetData(unknownf7d, unknown118, index);
}

void BattleCharacter::Update() {
  AIUpdate();

  bool isSelect = false;
  if (IsPause()) {
    if (!ChainAttackManager::get()->IsSelectAction()) {
      return;
    }
    if (!IsControlCharacter()) {
      int party = ChainAttackManager::get()->GetGroupIndex();
      if (party < 0) {
        party = Misc::GetPartyID(Utility::GetLeader());
      }
      if (GetCharacterParameterConst(true)->unknown1c != party) {
        return;
      }
    }
    isSelect = true;
  }

  if (unknownf8f_3 && !unknownf8f_4 && unknownf90_1 && unknownf90_3 && !GetEnviromentSensor()->unknown24_1) {
    unknownf8f_4 = true;
  }

  ActionProc();
  AttackUpdate();
  EnhanceTimerProc();
  if (isSelect) {
    return;
  }

  AnimationSpecialProc();
  ModifyDirection();

  bool isMove = unknownf91_3;
  bool isMoveVertical = unknownf91_4;
  if (!isMoveVertical) {
    unknownf91_7 = false;
  }
  if (!isMove && !isMoveVertical) {
    return;
  }

  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm != nullptr) {
    anm::QsTransform locomotion = comAsm->getLocomotion();
    mm::Vec3 move(0.0f, 0.0f, 0.0f);
    if (isMove) {
      move.x = locomotion.unknown00.x;
      move.z = locomotion.unknown00.z * unknowncdc;
    }
    if (isMoveVertical) {
      move.y = locomotion.unknown00.y * unknownce0;
      unknownf8e_3 = move.y > 0.0f;
      if (move.y != 0.0f) {
        if (comAsm->isInterpolate(gf::ANIM_LAYER_UNKNOWN_0)) {
          unknownf91_6 = true;
        } else if (unknownf92_0) {
          unknownf91_7 = true;
        }
      }
    }
    gf::GfObjAcc acc(unknown118);
    mm::Quat rotation = acc.getWorldTransform().unknown10;
    f32 angle = Misc::CalcAngle(unknown50, unknown60, true);
    if (unknownd94 != 0.0f) {
      angle -= unknownd94;
    }
    rotation.unknown012(angle * 0.5f);
    rotation.unknown006(move, move);
    unknownb0 += move;
  }
  unknownf92_0 = true;
}

bool BattleCharacter::AI_Order(ACTION_ID) {
  if (unknowncc8 == 9 || unknowncc8 == 7 || (unknowncc8 == 1 && unknownf7f == 17)) {
    return false;
  }
  bool isOrder = false;
  if (!ChainAttackManager::get()->IsProc(false)) {
    // Declared in the enclosing block, or jump threading copies the cleanup of the list.
    bool isInput = IsInputButton(gf::pc::INPUT_ID_UNKNOWN_20);
    if (isInput) {
      mm::mtl::FixedVector<u8, 90> list;
      if (Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF) <= 0) {
        return false;
      }
      BattleGlobal::get()->unknown65d9 |= 1;
      TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(23), 0, 0);
      isOrder = true;
    }
  }
  return isOrder;
}

bool BattleCharacter::AI_ChainAttack(ACTION_ID) {
  if (ChainAttackManager::get()->IsProc(false) || !IsInputButton(gf::pc::INPUT_ID_UNKNOWN_17)) {
    return false;
  }
  if (DataManager::get()->GetPartyGauge() >= 300 && Utility::IsSatisfyCondition(2) && !IsDead(0) && unknownf90_1 &&
      !(m_player && GetObject()->getComponent<gf::GfComPropertyPc>()->unknown110.unknown110_7)) {
    int permitParty = DataManager::get()->unknown132a0;
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    int partyId = parameter != nullptr ? parameter->unknown1c : -1;
    if (permitParty != partyId && !IsBanOperate()) {
      gf::GF_OBJ_HANDLE *targetHandle = unknown120;
      const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(targetHandle);
      if (target != nullptr && target->m_battle && !target->unknownf8e_4 && !unknownf8e_5 && !target->unknownf8f_1 && !target->IsDead(0) &&
          !(gf::GfGameInsideBattleLock::get()->unknown20 && !gf::GfGameInsideBattleLock::isInside(targetHandle))) {
        const CharacterParameter *ownParameter = GetCharacterParameterConst(true);
        bool isBuddyReady = ownParameter->unknown5df_6;
        if (!isBuddyReady) {
          const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(ownParameter->unknown10);
          isBuddyReady = buddy != nullptr && buddy->m_battle;
        }
        if (isBuddyReady) {
          FluctuatePartyGauge(10001);
          TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_UNKNOWN_36, 0, 0);
          f32 healRate = 0.0f;
          {
            mm::mtl::FixedVector<u8, 90> list;
            if (unknown076(this, list) > 0) {
              CharacterManager *characterManager = CharacterManager::get();
              for (u8 id : list) {
                healRate += characterManager->GetCharacterConst(id)->SatisfyEnhanceCondition(192, 0, 0.0f, nullptr, true);
              }
            }
          }
          if (healRate > 0.0f) {
            HealFriendHpRate(NextFloat(static_cast<f32>(healRate)), 0xc, nullptr);
          }
          ChainAttackManager::get()->Start(targetHandle);
          PlaySE(BTL_SE_HIT, 57, nullptr, true);
          return true;
        }
      }
    }
  }
  BattleGlobal::get()->PlayErrorSE();
  return false;
}

// Inferred role: whether a turn plays an animation, per turn type and angle range; original name unknown.
static const bool unknown012[4][5] = {{false, false, false, false, false}, {false, false, false, true, true}, {false, false, true, true, true}, {false, true, true, true, true}};

// Inferred role: degrees to radians, not folded in a static initializer (both tables of angles of the game are filled behind a guard); original name unknown.
static inline f32 unknown014(f32 degree) { return degree * mm::DEG_TO_RAD; }

void BattleCharacter::TurnDirection(const mm::Vec3 &direction, bool isImmediate, bool isTurnAnimation) {
  if (!isImmediate && isTurnAnimation && unknownd8c > 0.0f) {
    if (unknowndb4 >= 0) {
      unknownda4 = direction.x;
      unknownda8 = direction.z;
      unknowndb5 = 1;
      return;
    }
    static f32 angles[] = {unknown014(15.0f), unknown014(30.0f), unknown014(60.0f), unknown014(90.0f), unknown014(360.0f)};
    f32 angle = Misc::CalcAngle(unknown50, direction, true);
    int range = -1;
    for (int i = 0; i < 5; i++) {
      if (fabsf(angle) < angles[i]) {
        range = i;
        break;
      }
    }
    if (unknown012[unknownf76_3][range]) {
      unknownf8f_5 = false;
      unknownf8f_6 = false;
      unknownd9c = direction.x;
      unknownda0 = direction.z;
      unknowndb4 = 0;
      unknowndac = angle;
      return;
    }
  }
  unknown019(direction, isImmediate);
}

void BattleCharacter::TurnProc() {
  int state = unknowndb4;
  switch (state) {
  case 0: {
    f32 angle = unknowndac;
    f32 absAngle = fabsf(angle);
    bool isShort = unknownd8c == unknownd90 || absAngle <= unknownd8c + (unknownd90 - unknownd8c) * 0.25f;
    ANIM_ID animId = isShort ? (angle >= 0.0f ? ANIM_ID_C_BTTURNLA : ANIM_ID_C_BTTURNRA) : (angle >= 0.0f ? ANIM_ID_C_BTTURNLB : ANIM_ID_C_BTTURNRB);
    if (SetAnimation(animId, false, 0, 0, true, true) == 1) {
      unknownd90 = 0.0f;
      unknownd8c = 0.0f;
      unknowndb4 = -1;
      TurnDirection(unknowndb5 ? mm::Vec3(unknownda4, 0.0f, unknownda8) : mm::Vec3(unknownd9c, 0.0f, unknownda0), false, true);
      return;
    }
    unknownf91_3 = true;
    unknownf91_4 = false;
    const f32 &speed = isShort ? unknownd8c : unknownd90;
    unknowndb0 = speed < 0.000001f ? 1.0f : absAngle / speed;
    unknowndb6 = angle >= 0.0f;
    unknowndb7 = isShort;
    state = 1;
    break;
  }
  case 1: {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      mm::Vec3 euler;
      mm::unknown018(comAsm->getLocomotion().unknown10, euler);
      unknownd94 = euler.y * unknowndb0;
    }
    bool turnReady = IsAnimationEnd();
    bool restoreIdle = true;
    if (!turnReady) {
      turnReady = IsAnimationLoop();
      restoreIdle = !turnReady;
    }
    if (turnReady) {
      unknown60 = mm::Vec3(unknownd9c, 0.0f, unknownda0);
      unknowndb4 = -1;
      if (unknowndb5) {
        mm::Vec3 direction(unknownda4, 0.0f, unknownda8);
        unknowndb5 = 0;
        TurnDirection(direction, false, true);
      }
      if (restoreIdle) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
        unknownf91_3 = false;
        unknownf91_4 = false;
      }
      return;
    }
    unknown60 = unknown50;
    break;
  }
  }
  unknowndb4 = state;
}

// Inferred role: ends the send power state; original name unknown.
inline void BattleCharacter::unknown013() {
  unknown10a0 = -1;
  unknown10a4 = 1.0f;
  unknown10a8 = 0.0f;
}

void BattleCharacter::SendPowerProc() {
  int next = unknown10a0;
  switch (unknown10a0) {
  case -1:
    return;
  case 0: {
    TurnObject(unknown002(this)->unknown10, false, true);
    int result = SetAnimation(static_cast<ANIM_ID>(17), true, 0, 0, false, true);
    if (result == 1) {
      next = -1;
      break;
    }
    if (result == 0) {
      unknown066(false, false);
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm != nullptr) {
        comAsm->setVariable("V_turn", 0.0f);
      }
    }
    next = 1;
    break;
  }
  case 1:
    if (unknownf7c != 17) {
      unknown013();
      break;
    }
    if (!IsAnimationState("S_send_01")) {
      break;
    }
    next = 2;
    // fallthrough
  case 2: {
    if (unknownf7c != 17) {
      unknown013();
      break;
    }
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown002(this)->unknown10);
    bool isFinish = character == nullptr;
    if (!isFinish) {
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm != nullptr) {
        f32 frame = GetSyncCount(true);
        mm::Vec3 direction;
        Misc::CalcDirectionXZ(unknown10, character->unknown10, direction);
        f32 angle = Misc::CalcAngle(unknown50, direction, true);
        f32 turn = angle * (100.0f / (90.0f * mm::DEG_TO_RAD));
        f32 current;
        if (comAsm->getVariable("V_turn", &current)) {
          static f32 speed = unknown014(2.0f) * (100.0f / (90.0f * mm::DEG_TO_RAD));
          f32 step = frame * speed;
          turn = mm::clamp(turn - current, -step, step) + current;
        }
        comAsm->setVariable("V_turn", mm::clamp(turn, -100.0f, 100.0f));
        if (fabsf(angle) < 80.0f * mm::DEG_TO_RAD) {
          unknown10a8 = 0.0f;
        } else {
          unknown10a8 += frame;
          isFinish = unknown10a8 >= 15.0f;
        }
      }
    }
    if (isFinish || unknown10c9_2 || !character->m_battle) {
      unknown10a4 = 1.0f;
      next = 3;
    }
    break;
  }
  case 3:
    if (unknownf7c == 17 && SetAnimation(static_cast<ANIM_ID>(18), true, 0, 0, false, true) != 1) {
      SetAnimationSpeed(unknown10a4);
      next = 4;
    } else {
      unknown013();
    }
    break;
  case 4:
    if (unknownf7c != 18) {
      unknown013();
      break;
    }
    if (IsAnimationEnd()) {
      if (SetAnimation(static_cast<ANIM_ID>(0), true, 0, 0, true, true) == 1) {
        SetAnimation(static_cast<ANIM_ID>(1), true, 0, 0, true, true);
      }
      unknown066(false, false);
      unknown013();
      return;
    }
    break;
  }
  if (unknown10a0 >= 0) {
    unknown10a0 = next;
  }
}

void BattleCharacter::SetFightCombo(int combo, int unknown, bool isReaction, int reaction, const mm::Vec3 *position, u32 attribute) {
  const CharacterParameter *current = GetCharacterParameterConst(false);
  if (current != nullptr && current->m_invalidTarget) {
    return;
  }
  if (ChainAttackManager::get()->IsProc(true)) {
    return;
  }

  CharacterParameter *parameter = GetCharacterParameter(false);
  if (combo == 0) {
    parameter->unknownc0.unknown001();
    return;
  }

  bool isSet = false;
  bool isHit = false;
  bool isDone = false;
  if (isReaction) {
    reaction = 0;
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
    u8 id = Bdat::getValCheck(bdat, "Reaction", combo, 1);
    if (id != 0) {
      u8 level = Bdat::getValCheck(bdat, "ReactionLv", combo, 1);
      if (level) {
        RACTION_FCOMBO_DATA data = {combo, unknown, attribute};
        isSet = SetReaction(id, level, nullptr, true, &reaction, &data);
        isHit = reaction != 0;
        isDone = true;
      }
    }
  } else {
    isSet = true;
    isDone = reaction != 0;
  }
  if (!isDone) {
    parameter->SetFightCombo(combo, unknown, attribute);
  }
  if (!isSet && !isHit) {
    return;
  }

  if (IsDead(0)) {
    return;
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
  u8 name = Bdat::getValCheck(bdat, "Name", combo, 1);
  if (name) {
    u32 textId = name;
    gf::GfMenuObjDamageBuff::OpenParam param;
    param.unknown00 = 2;
    param.unknown1c = static_cast<u16>(Bdat::getValCheck(bdat, "Icon", combo, 2));
    param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHTCOMBO_MS);
    param.unknown18 = textId;
    switch (reaction) {
    case 1:
      param.unknown05 = 1;
      break;
    case 2:
      param.unknown04 = 1;
      break;
    }
    if (position != nullptr) {
      param.unknown20 = *position;
    } else {
      param.unknown20 = unknown10;
      param.unknown20.y += unknown002(this)->unknown38;
    }
    gf::GfMenuObjDamageBuff::open(param);
  }
}

void BattleCharacter::FluctuateIdea(int type, int level, int levelDiff) {
  if (!m_player || level < 0 || level > 8) {
    return;
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_DR_IDEA_UP_TYPE);
  const char *const colors[] = {"Blue", "Red", "White", "Black"};
  int row = level + 1;
  int idea;
  {
    mm::mtl::FixStr<32> name;
    int rate = ml::mtRandf1(100.0f);
    int total = 0;
    for (idea = 0; idea < 4; idea++) {
      total += static_cast<u8>(Bdat::getValCheck(bdat, name.format("Idea%s", colors[idea]).c_str(), row, 1));
      if (rate <= total) {
        break;
      }
    }
  }
  if (idea == 4) {
    idea = ml::mtRand(0, 4);
  }

  u32 point = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_DR_IDEA_UP), "Point", type, 2));
  if (point == 0) {
    return;
  }

  mm::mtl::FixedVector<u8, 90> list;
  Utility::GetCharacterList(list, unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
  CharacterManager *manager = CharacterManager::get();
  for (int index : list) {
    BattleCharacter *character = manager->GetCharacterConst(index);
    if (levelDiff >= 0) {
      const CharacterParameter *parameter = character->GetCharacterParameterConst(false);
      if (parameter == nullptr || static_cast<int>(parameter->GetLevel()) - BtlSystemBalanceAccess::get()->unknownea > levelDiff) {
        continue;
      }
    }
    character->AddIdea(idea, point);
  }
}

bool BattleCharacter::StartArts(int arts, bool isMove, bool isForce) {
  int result = IsEnableArts(-1, arts, 0, gf::unknown020);
  if (isForce) {
    if ((result & ~0x7a0) != 0) {
      return false;
    }
  } else if (result == 0x80 && isMove) {
    mm::Vec3 direction;
    if (GetTargetDirection(direction, true, true, gf::unknown020)) {
      DeleteRegisterCommand(ActionCommand::COMMAND_TYPE_MOVE_DIR_RATE);
      ActionCommand *command = GetFreeCommand();
      if (command != nullptr) {
        static_cast<act_cmd::MOVE_DIR_RATE *>(command)->Initialize(direction, 1.0f, false);

        ARTS_DATA data;
        GetSlotArtsData(data, arts, false, -1);
        f32 distance = GetArtsAttackDistance(data);
        if (!data.unknown2d_3) {
          distance *= unknown002(this)->unknown28;
        }

        AI_MOVE_TARGET_PARAM param;
        param.unknown34 = ACTION_ID_ARTS;
        param.unknown38 = arts;
        param.unknown30 = distance;
        param.unknown3c = 3.5f;
        param.unknown00 = unknown120;
        param.unknown10 = mm::Vec3::zero;
        param.unknown20 = mm::Vec3::unitZ;
        SetAiMoveTarget(param);
        return true;
      }
    }
  } else if (result != 0) {
    return false;
  }
  SetAction(ACTION_ID_ARTS, true, false, arts, 0.0f);
  return true;
}

f32 BattleCharacter::GetLandHeight() const {
  if (unknownf4 != FLT_MAX) {
    return unknownf4;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  int type = parameter != nullptr ? parameter->GetFightComboDataConst()->unknown00 : 0;
  const gf::EnviromentSensor *sensor = GetEnviromentSensor();
  bool isDown = type == 4 || unknownf90_0;
  f32 height;
  if (isDown || (IsBlade() && BladeArtsManager::get()->IsRegister(unknown118)) || SpAttackManager::get()->IsRegister(unknown118) || (IsBlade() && unknowncc8 == 1003)) {
    f32 ground = sensor->unknown24_0 ? sensor->m_verticalData.unknown00.y : Misc::GetLandHeight(unknown10, 0.5f, false);
    if (sensor->unknown24_1) {
      height = sensor->m_verticalData.unknown70.unknown00;
    } else {
      parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        f32 distance = parameter->unknown30 + 1.0f;
        height = Misc::GetLandHeight(unknown10, distance, true);
      } else {
        height = unknown10.y - 3000.0f;
      }
    }
    height = isDown ? height - 0.05f : height - unknownf0;
    height = ground > height ? ground : height;
  } else if (unknownf90_3) {
    if (sensor->unknown24_1) {
      height = sensor->m_verticalData.unknown70.unknown00 - unknownf0;
    } else {
      parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        f32 distance = parameter->unknown30 + 1.0f;
        height = Misc::GetLandHeight(unknown10, distance, true) - unknownf0;
      } else {
        height = unknown10.y - 3000.0f;
      }
    }
    if (sensor->unknown24_0) {
      height = height < sensor->m_verticalData.unknown00.y ? sensor->m_verticalData.unknown00.y : height;
    }
  } else if (sensor->unknown24_0 && (!sensor->unknown24_2 || sensor->m_verticalData.unknown00.y != sensor->m_verticalData.unknownb0.unknown00.y)) {
    height = sensor->m_verticalData.unknown00.y;
  } else {
    height = Misc::GetLandHeight(unknown10, 0.5f, false);
  }
  if (unknownf8 != FLT_MAX) {
    height = height > unknownf8 ? height : unknownf8;
  }
  unknownf4 = height;
  return unknownf4;
}

// Inferred role: enhances run on a timer, with the interval in seconds of the ones which do not take it from the enhance; original name unknown.
static const struct {
  u16 unknown00; // Inferred role: enhance; original member name unknown.
  u8 unknown02;  // Inferred role: interval in seconds, 0xff to take it from the enhance; original member name unknown.
} unknown022[7] = {{171, 1}, {333, 0xff}, {166, 1}, {277, 0xff}, {292, 1}, {317, 1}, {346, 0xff}};

void BattleCharacter::EnhanceTimerProc() {
  if (IsBlade()) {
    InitializeEnhanceProcData(IsDead(0));
    return;
  }
  CharacterParameter *parameter = GetCharacterParameter(true);
  if (parameter == nullptr || IsDead(0)) {
    InitializeEnhanceProcData(true);
    return;
  }
  bool isEnableKakusei;
  bool isKakusei;
  IsKakuseiEffect(isEnableKakusei, isKakusei);
  f32 dt = GetDt(false, true);
  for (int i = 0; i < 7; i++) {
    CharacterParameter::ENHANCE_DATA data;
    bool isEnable = parameter->GetEnhanceEffect(data, unknown022[i].unknown00);
    auto isStopped = [&]() {
      switch (i) {
      case 0:
        if (unknown107c == ACTION_ID_MOVE) {
          break;
        }
        switch (unknownf7c) {
        case ACTION_ID_MOVE:
        case ACTION_ID_UNKNOWN_5:
        case ACTION_ID_ATTACK:
          return false;
        }
        return true;
      case 5:
        return parameter->GetHPRate() > data.unknown04 * 0.01f;
      case 3:
        return GetKizunaStage(nullptr) != KIZUNA_STAGE_MAX;
      }
      return false;
    };
    if ((!isEnable && (i != 2 || !isKakusei)) || isStopped()) {
      unknown1108[i] = 0.0f;
      continue;
    }
    unknown1108[i] += dt;
    f32 interval = unknown022[i].unknown02 == 0xff ? data.unknown04 * (1.0f / FRAME_RATE) : static_cast<f32>(unknown022[i].unknown02);
    if (unknown1108[i] < interval) {
      continue;
    }
    unknown1108[i] -= interval;
    switch (i) {
    case 0:
    case 1:
    case 3:
    case 5: {
      f32 rate = NextFloat(data.unknown00);
      if (data.unknown00 > 0.0f) {
        if (i == 3) {
          HealFriendHpRate(rate, 0xc, this);
        } else {
          HealHpRate(rate, 0xc, this);
        }
      }
    } break;
    case 2:
      if (isEnable) {
        parameter->AddSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_2, data.unknown00);
      }
      if (isKakusei) {
        CharacterParameter::ENHANCE_DATA kakuseiData;
        if (parameter->GetEnhanceEffect(kakuseiData, 0x14b)) {
          parameter->AddSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_2, kakuseiData.unknown04);
        }
      }
      break;
    case 4:
      parameter->AddSpecialEnhanceRate(CharacterParameter::SPECIAL_ENHANCE_TYPE_UNKNOWN_2, data.unknown04);
      break;
    case 6:
      HealHpRate(data.unknown00, 0xc, this);
      break;
    }
    if (isEnable) {
      DispEnhanceName(data);
    }
  }
}

void BattleCharacter::InitializeAiData(bool isReset) {
  int action = unknown107c;
  if (unknown1178 == AI_STATE_ACTIVE) {
    if (action != ACTION_ID_MOVE) {
      unknown016();
    }
  } else {
    unknown016();
  }
  unknown11e3_0 = false;
  unknown11e3_1 = false;
  if (isReset) {
    unknown016();
    unknown11a4 = FLT_MAX;
    unknown1190 = 0.0f;
    unknown119c = 0.0f;
    unknown11cc = 0.0f;
    unknown11d0 = 0.0f;
    unknown11d4 = 0.0f;
    unknown11d8 = 0;
    unknown11dc = 0;
    unknown11de = 0;
    unknown11df_0 = 15;
    unknown11df_5 = 0;
    ResetBladeSupportConditionFlag();
    unknown11e2_0 = 3;
    unknown11e2_4 = 3;
    unknown11e3_2 = true;
    unknown11e3_3 = false;
    unknown11e3_4 = false;
    unknown11e3_5 = false;
    unknown11e3_6 = false;
    unknown11e3_7 = false;
    for (int i = 0; i < 9; i++) {
      unknown11a8[i] = 0.0f;
    }
  } else if (action == ACTION_ID_IDLE) {
    unknown11e2_0 = 3;
  }
  unknown1194 = 0.0f;
  unknown1198 = 0.0f;
  unknown11a0 = 0.0f;
}

// Ruling 8: the idle start is written out in cases 0/1 and 4. With one copy behind the switch the function gives 268 instructions
// against 266, with a member or lambda helper 190 (not inlined). With case 4 falling through into case 1 it gives 267, or 266 with
// the store of case 0 in front of the switch, where the game has it behind the jump table.
void BattleCharacter::ActionIdle() {
  if (unknowndb4 >= 0) {
    unknown107e = 0;
    return;
  }

  int phase = unknown107e;
  switch (phase) {
  case 0:
    unknown1094_f32 = 10.0f;
    // fallthrough
  case 1: {
    int reaction = unknown108c;
    if ((reaction >> 16) != 0 && SetReaction(reaction >> 16, reaction & 0xffff, nullptr, false, nullptr, nullptr)) {
      return;
    }
    if (unknownf8d_3) {
      unknownf8e_4 = true;
      return;
    }

    int result;
    if (reaction == 1) {
      result = SetAnimationNoComplement(ANIM_ID_C_BTIDLE, 0, 0, true);
      unknown108c = 0;
    } else {
      result = SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
    }
    if (result == 1) {
      SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
    }
    unknownf91_3 = false;
    unknownf91_4 = false;
    unknown1090 = 0.0f;
    phase = 2;
    break;
  }
  case 2: {
    if (ChainAttackManager::get()->IsProc(true) && m_player) {
      mm::Vec3 position;
      if (Misc::GetObjectTransform(unknown120, position, Misc::TRANS_TYPE_POSITION)) {
        unknownf8c_5 = false;
        mm::Vec3 direction;
        if (Misc::CalcDirectionXZ(unknown10, position, direction)) {
          TurnDirection(direction, false, true);
        }
      }
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && IsBlade() && !parameter->unknown5df_6) {
      const u16 flag = (DataManager::get()->unknown10758 + parameter->unknown1c)->unknown104 & 0x100;
      const bool isEnable = flag;
      if (unknown10a0 >= 0) {
        unknown1090 = 0.0f;
        unknown1094_f32 = 30.0f;
        if (!flag || parameter->IsBuff(14)) {
          ExitSendPowerProc(1.0f);
        }
      } else if (unknowndb4 < 0) {
        const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
        if (driver != nullptr && driver->m_battle) {
          unknown1090 += GetSyncCount(true);
          const bool isWait = !(unknown1090 >= unknown1094_f32) || !isEnable;
          if (!isWait && !(unknown10c9_2 || parameter->IsBuff(14))) {
            unknown1090 = 0.0f;
            unknown10a0 = 0;
            unknown10c9_2 = false;
          }
        }
      }
    }
    phase = 2;
    break;
  }
  case 4: {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr && !comAsm->isEnd(gf::ANIM_LAYER_UNKNOWN_0) && !unknownf91_1) {
      phase = 4;
      break;
    }

    int reaction = unknown108c;
    if ((reaction >> 16) != 0 && SetReaction(reaction >> 16, reaction & 0xffff, nullptr, false, nullptr, nullptr)) {
      return;
    }
    if (unknownf8d_3) {
      unknownf8e_4 = true;
      return;
    }

    int result;
    if (reaction == 1) {
      result = SetAnimationNoComplement(ANIM_ID_C_BTIDLE, 0, 0, true);
      unknown108c = 0;
    } else {
      result = SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
    }
    if (result == 1) {
      SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
    }
    unknownf91_3 = false;
    unknownf91_4 = false;
    unknown1090 = 0.0f;
    phase = 2;
    break;
  }
  case 3:
    if (SetAnimation(static_cast<ANIM_ID>(29), true, 0, 0, false, true) == 1) {
      phase = 2;
    } else {
      unknownf91_3 = false;
      unknownf91_4 = false;
      phase = 4;
    }
    break;
  }
  unknown107e = phase;
}

void BattleCharacter::ActionRescue() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0: {
    if (DataManager::get()->GetPartyGauge() < 100) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(unknown108c);
    BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
    if (target != nullptr) {
      if (!target->IsDead(0)) {
        SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
        return;
      }
      mm::Vec3 direction;
      direction.x = target->unknown10.x - unknown10.x;
      direction.y = target->unknown10.y - unknown10.y;
      direction.z = target->unknown10.z - unknown10.z;
      Misc::NormalizeXZ(direction);
      if (fabsf(Misc::CalcAngle(unknown60, direction, true)) > 50.0f * mm::DEG_TO_RAD) {
        TurnDirection(direction, false, false);
      }
      TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(12), target->unknowncc8, 0);
    }
    SetAnimation(static_cast<ANIM_ID>(0x26), true, 0, 0, true, true);
    unknown066(false, false);
    phase = 1;
    break;
  }
  case 2:
    if (unknownf91_1 || IsAnimationEnd()) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    break;
  case 1: {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm == nullptr || comAsm->getLocalTime(gf::ANIM_LAYER_UNKNOWN_0) * FRAME_RATE < 20.0f) {
      break;
    }
    if (!BattleGlobal::get()->IsGameOver() && DataManager::get()->GetPartyGauge() >= 100) {
      gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(unknown108c);
      if (handle != gf::unknown020) {
        BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
        if (target != nullptr && (!target->m_battle || target->unknownf93_7)) {
          target->ReviveHeal(this);
          FluctuatePartyGauge(10000);
        }
      }
      if (m_player) {
        unknown015(this, static_cast<Utility::BTL_ACHIEVE_COND>(10));
      }
    }
    phase = 2;
    break;
  }
  }
  unknown107e = phase;
}

void BattleCharacter::AddSlotRecast(int slot, f32 recast, bool isRate) {
  if (recast == 0.0f) {
    return;
  }
  const CharacterParameter *current = GetCharacterParameterConst(false);
  if (current != nullptr && current->m_invalidTarget && ChainAttackManager::get()->IsProc(true)) {
    return;
  }

  CharacterParameter *parameter = GetCharacterParameter(false);
  if (!isRate && IsDriver()) {
    int stage = GetKizunaStage(nullptr);
    int id = Misc::CovertKizunaStageToID(stage);
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA);
    f32 rate = (static_cast<u16>(Bdat::getValCheck(bdat, "DArtsRecastRev", id, 2)) - 100) * 0.01f;
    if (stage == 6) {
      rate += SatisfyEnhanceCondition(280, 0, 0.0f, nullptr, true);
    }
    rate += 1.0f;
    if (parameter->IsBuff(4)) {
      rate += parameter->GetBuffEffect(4) * 0.01f;
    }
    recast *= rate + SatisfyEnhanceCondition(361, 0, 0.0f, nullptr, true);
  }

  f32 special = parameter->GetSpecialEnhanceRate(static_cast<CharacterParameter::SPECIAL_ENHANCE_TYPE>(6), nullptr);
  if (special != 0.0f) {
    recast *= special;
  }

  ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(parameter->GetArtsPaletteDataConst(-1));
  bool isFull;
  if (slot >= 0) {
    ARTS_SLOT_DATA *data = palette->unknown001(slot, false);
    data->AddRecast(recast, isRate);
    isFull = data->unknown04 >= 1.0f;
  } else {
    isFull = palette->AddArtsRecast(recast, isRate, slot <= SLOT_ALL ? -1 : ~slot);
  }
  if (isFull && (recast < 1.0f || !isRate)) {
    SetBladeSupportCondition(2);
  }
}

void BattleCharacter::SetSpAttackRecastByLevel(int level, bool isReset) {
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (parameter == nullptr || !parameter->m_invalidTarget || !m_battle) {
    return;
  }
  int partyId = parameter->unknown1c;
  if (partyId < 0) {
    return;
  }
  DataManager *dataManager = DataManager::get();
  if (!dataManager->unknown10758[partyId].unknown105_5) {
    return;
  }

  if (level > 0 && GetKizunaStage(nullptr) == 0) {
    SetKizunaStage(1);
    if (GetKizunaStage(nullptr) == 0) {
      return;
    }
  }

  int slot = dataManager->unknown10758[partyId].unknown101;
  int maxLevel = slot < 0 ? 0 : slot > 2 ? 4 : slot + 1;
  if (maxLevel < level) {
    const CharacterParameter *current = GetCharacterParameterConst(false);
    if (current == nullptr) {
      return;
    }
    const ARTS_PALETTE_DATA *palette = current->GetArtsPaletteDataConst(-1);
    for (int i = 1; i <= level; i++) {
      int index = i - 1;
      if (i >= 4) {
        index = SP_ATTACK_LEVEL_4_SLOT;
        if (!IsEnableRecastSpAttack()) {
          ARTS_SLOT_DATA *data = palette->unknown001(index, false);
          if (data->unknown00_0 != 0) {
            data->ResetRecast(false, true);
          }
          continue;
        }
      }
      ARTS_SLOT_DATA *data = palette->unknown001(index, false);
      if (data->unknown00_0 != 0 && data->unknown04 < 1.0f) {
        data->AddRecast(1.0f, true);
      }
    }
  } else if (isReset) {
    const CharacterParameter *current = GetCharacterParameterConst(false);
    if (current == nullptr) {
      return;
    }
    const ARTS_PALETTE_DATA *palette = current->GetArtsPaletteDataConst(-1);
    if (level <= 3) {
      ARTS_SLOT_DATA *data = palette->unknown001(SP_ATTACK_LEVEL_4_SLOT, false);
      if (data->unknown00_0 != 0 && data->unknown04 > 0.0f) {
        data->ResetRecast(false, true);
      }
    }
    for (int i = level; i < 3; i++) {
      ARTS_SLOT_DATA *data = palette->unknown001(i, false);
      if (data->unknown00_0 != 0) {
        if (data->unknown04 <= 0.0f) {
          return;
        }
        data->ResetRecast(false, true);
      }
    }
  }
}

void BattleCharacter::InitializeActionData(ACTION_ID actionId) {
  unknown107d = unknown107c;
  unknown107c = actionId;
  unknown107e = 0;
  unknown1078 = 0;
  unknown10c8 = -1;
  unknown10c6_0 = 0;
  memset(&unknown1080, 0, 0x20);
  unknown10c9_0 = false;
  unknown10c9_1 = false;
  unknownf91_7 = false;
  unknownf92_0 = false;
  unknownf92_1 = true;
  if (unknown10c9_4) {
    unknown10c9_4 = false;
    unknowndd8[16].unknown10 = 0.0f;
    unknowndd8[16].unknown0c = 0.0f;
    unknowndd8[16].unknown04 = 1.0f;
    unknowndd8[16].unknown08 = 1.0f;
    unknowndd8[16].unknown00 = 1.0f;
    AlphaAnimation(static_cast<ALPHA_PROC_ID>(16));
  }
  if (actionId != ACTION_ID_UNKNOWN_0E) {
    if (actionId == ACTION_ID_UNKNOWN_0) {
      unknownfa0 = mm::Vec3::zero;
      ResetActionCommand();
      unknown10c4_0 = 0;
      unknown10a0 = -1;
      unknown10a4 = 1.0f;
      unknown10a8 = 0.0f;
      unknown017();
      unknown10b8 = 0.0f;
      unknown10bc = 0.0f;
      unknown10c0 = 0;
      unknown10c5_3 = 0;
      unknown10c6_5 = 0;
      unknown10c7 = -1;
      unknown10c9_2 = false;
      unknown10c9_3 = false;
      unknown10c9_5 = false;
      unknown10c9_6 = false;
      unknown10c9_7 = false;
    }
    unknown10b4 = FLT_MAX;
  }
}

void BattleCharacter::ReflectAnimationSpeed() {
  f32 speed = unknownf93_6 ? 0.0f : m_animationSpeed * unknownf58;
  gf::GfObj *obj = GetObject();
  if (obj != nullptr) {
    gf::GfComAsm *comAsm = obj->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      comAsm->setSpeed(speed, gf::ANIM_LAYER_UNKNOWN_0);
    }
  }
  if (!unknownf92_2) {
    return;
  }

  gf::GfWeapon *weapon = GetWeaponInfo();
  if (weapon == nullptr) {
    return;
  }
  for (int i = 0; i < 2; i++) {
    gf::GF_OBJ_HANDLE *handle = weapon->getCurrentHandles()[i];
    if (handle != gf::unknown020) {
      gf::GfObj *weaponObj = gf::GfObjUtil::getObj(handle);
      if (obj != nullptr && weaponObj != nullptr) {
        obj->unknown009<gf::MsgObjectSetAsmPlaybackSpeed>(weaponObj, 0.0f, speed);
      }
    }
  }
}

void BattleCharacter::FullBurstProc() {
  int step = unknown10ac;
  if (step == -1) {
    return;
  }
  switch (step) {
  case 0: {
    if (ChainAttackManager::get()->IsTargetDead()) {
      unknown017();
      return;
    }
    f32 sync = GetSyncCount(true);
    if (unknown10b0 > sync) {
      unknown10b0 -= sync;
      step = 0;
      break;
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter == nullptr) {
      unknown017();
      return;
    }

    const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
    int slots[3];
    int num = 0;
    for (int i = 0; i < 3; i++) {
      const ARTS_SLOT_DATA *slot = &palette->GetSlotDataConst(i, false);
      if (slot->unknown00_0 != 0) {
        ARTS_DATA data;
        slot->GetArtsData(data);
        switch (data.unknown03_0) {
        case 1:
        case 2:
        case 5:
          slots[num++] = i;
          break;
        }
      }
    }
    if (num < 1) {
      return;
    }
    StartArts(num == 1 ? slots[0] : slots[ml::mtRand(num)], false, true);
  }
  case 1:
    if (unknown107c == ACTION_ID_ARTS) {
      step = 2;
    } else {
      step = 1;
      if (unknown107c == ACTION_ID_IDLE) {
        if (ChainAttackManager::get()->IsTargetDead()) {
          unknown017();
          return;
        }
        step = 3;
      }
    }
    break;
  case 2:
    if (unknown11e3_1 || unknown107c == ACTION_ID_IDLE) {
      if (ChainAttackManager::get()->IsTargetDead()) {
        unknown017();
        return;
      }
      step = 3;
    } else {
      step = 2;
    }
    break;
  case 3: {
    if (ChainAttackManager::get()->IsTargetDead()) {
      unknown017();
      return;
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(false);
    if (parameter->unknown5df_6) {
      unknown017();
      return;
    }
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (buddy == nullptr || !buddy->m_battle) {
      unknown017();
      return;
    }
    switch (unknown10ae) {
    case 0:
      switch (buddy->unknowncc8) {
      case gf::BLADE_HIKARI:
        if (BattleGlobal::get()->unknown65df_1) {
          StartBladeArts(15, false, false);
        } else {
          StartBladeArts(2, false, false);
        }
        break;
      case gf::BLADE_HOMURI:
        if (Utility::IsSatisfyCondition(15)) {
          StartBladeArts(15, false, false);
        } else {
          StartBladeArts(2, false, false);
        }
        break;
      default:
        StartBladeArts(15, false, false);
        break;
      }
      break;
    case 2:
      StartBladeArts(1, false, false);
      break;
    case 1:
      StartBladeArts(2, false, false);
      break;
    default:
      unknown017();
      return;
    }
    step = 4;
    break;
  }
  case 4:
    if (unknown10ae != 0) {
      if (!BladeArtsManager::get()->IsRegister(unknown118)) {
        unknown017();
        return;
      }
    } else if (!SpAttackManager::get()->IsRegister(unknown118)) {
      unknown017();
      return;
    }
    step = 4;
    break;
  }
  unknown10ac = step;
}

void BattleCharacter::UpdateCustomVoiceEndFlag() {
  u32 flags = unknownf60;
  if (flags == 0) {
    return;
  }
  if (!BattleGlobal::get()->unknown65de_0) {
    unknownf60 = 0;
    return;
  }

  u32 clear = 0x7eba;
  if (flags & (1 << 2)) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    const BattleCharacter *buddy = nullptr;
    if (parameter != nullptr && !parameter->unknown5df_6) {
      buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    }
    if (buddy == nullptr || !buddy->unknown180.IsFullElementalValue(-1)) {
      clear |= 1 << 2;
    }
  }
  if (flags & (1 << 6)) {
    bool isClear = true;
    const CUSTOM_VOICE_DATA *voice = GetCustomVoiceData(6, nullptr);
    if (voice != nullptr) {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr && !parameter->unknown5df_6) {
        gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
        const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(handle);
        if (buddy != nullptr && buddy->unknown1102 >= voice->unknown01) {
          isClear = false;
        }
      }
    }
    if (isClear) {
      clear |= 1 << 6;
    }
  }
  if (flags & (1 << 15)) {
    bool isClear = true;
    if (DataManager::get()->GetPartyGauge() >= 100) {
      mm::mtl::FixedVector<u8, 90> list;
      Utility::GetCharacterList(list, unknown118, static_cast<Utility::CHECK_CHR_NUM_MODE>(1), 25);
      CharacterManager *manager = CharacterManager::get();
      for (int index : list) {
        if (manager->GetCharacterConst(index)->IsDead(0)) {
          isClear = false;
          break;
        }
      }
    }
    if (isClear) {
      clear |= 1 << 15;
    }
  }
  if (flags & (1 << 16)) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    bool isClear = true;
    if (parameter != nullptr) {
      const ARTS_SLOT_DATA *slot = &parameter->GetArtsPaletteDataConst(-1)->GetSlotDataConst(2, false);
      if (slot->unknown00_0 != 0 && slot->unknown04 >= 1.0f) {
        isClear = false;
      }
    }
    if (isClear) {
      clear |= 1 << 16;
    }
  }
  unknownf60 &= ~clear;
}

f32 BattleCharacter::GetPosLandHeight(const mm::Vec3 &position, f32 distance, f32 depth) const {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  int type = parameter != nullptr ? parameter->GetFightComboDataConst()->unknown00 : 0;
  bool isDown = type == 4 || unknownf90_0;
  f32 height;
  if (isDown || (IsBlade() && BladeArtsManager::get()->IsRegister(unknown118)) || SpAttackManager::get()->IsRegister(unknown118) || (IsBlade() && unknowncc8 == 1003)) {
    f32 under = Misc::GetLandHeight(position, distance, true);
    height = isDown ? under - 0.05f : under - unknownf0;
    f32 ground = Misc::GetLandHeight(position, distance, false);
    height = ground > height ? ground : height;
  } else if (unknownf90_3) {
    mm::Vec3 pos = position;
    pos.y += unknownf0;
    f32 under = Misc::GetLandHeight(pos, distance, true) - unknownf0;
    mm::Vec3 underPos = position;
    underPos.y = under;
    f32 ground = Misc::GetLandHeight(underPos, distance, false);
    height = under < ground ? position.y - 3000.0f : under;
  } else {
    height = Misc::GetLandHeight(position, distance, false);
  }

  if (depth >= 0.0f && !(height > position.y - 2999.0f)) {
    height = GetPosLandHeight(position, depth, -1.0f);
  }

  if (unknowne8 != FLT_MAX) {
    height = height > unknowne8 ? height : unknowne8;
  } else if (IsInvalidDead(true)) {
    const gf::EnviromentSensor *sensor = GetEnviromentSensor();
    if (sensor->unknown24_2) {
      f32 deadHeight = sensor->m_verticalData.unknownb0.unknown00.y + 1.5f;
      height = height > deadHeight ? height : deadHeight;
    }
  }
  return height;
}

bool BattleCharacter::GetObjectNearPosition(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *target, mm::Vec3 &position, mm::Vec3 *targetPosition, mm::Vec3 *directionOut) const {
  mm::Vec3 first;
  if (!Misc::GetObjectTransform(handle, first, Misc::TRANS_TYPE_POSITION)) {
    return false;
  }
  mm::Vec3 second;
  if (!Misc::GetObjectTransform(target, second, Misc::TRANS_TYPE_POSITION)) {
    return false;
  }

  const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
  GetObjectNearPosition(first, second, unknown002(character)->unknown2c, position, directionOut);
  if (targetPosition != nullptr) {
    *targetPosition = second;
  }
  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build
// gives a symbol. Role: the special action type of a row of the kizuna link table, used by BattleCharacter::NotifyBattleStart (0x7100020040); four forms
// without it (u8 local, casts in the switch, uVal local) compare the whole register.
static u8 getSpActType(u8 *bdat, int link) { return Bdat::getValCheck(bdat, "SpActType", link, 1); }

void BattleCharacter::NotifyBattleStart(bool isStart) {
  int flag = (unknownf82 >> 1) & 1;
  CharacterParameter *parameter = GetCharacterParameter(true);
  parameter->BattleStart(flag);
  m_battle = true;
  if (unknownf8d_2 && !isStart) {
    const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
    if (!IsBlade()) {
      for (int i = 0; i < 16; i++) {
        ARTS_SLOT_DATA *slot = palette->unknown001(i, false);
        if (slot->unknown00_0 != 0) {
          if (SatisfyEnhanceCondition(i + 197, 0, 0.0f, nullptr, true) > 0.0f) {
            slot->AddRecast(1.0f, true);
          } else {
            slot->ResetRecast(true, false);
          }
        }
      }
    } else if (!BladeChangeManager::get()->IsRegister(unknown118)) {
      f32 rate = BtlSystemBalanceAccess::get()->unknownee * 0.01f;
      for (int i = 0; i < 3; i++) {
        ARTS_SLOT_DATA *slot = const_cast<ARTS_SLOT_DATA *>(palette->GetSupportSlotDataConst(i));
        if (slot->unknown00_0 != 0) {
          slot->AddRecast(rate, true);
        }
      }
      if (!Utility::IsSatisfyCondition(1) && !IsControlCharacterGroup()) {
        ARTS_SLOT_DATA *slot = palette->unknown001(0, false);
        if (slot->unknown00_0 != 0) {
          slot->AddRecast(0.9f, true);
        }
      }
    }
  }

  if (unknown170 != nullptr && unknownf8c_6) {
    mm::Vec3 position = unknown50 * 3.0f;
    position += unknown10;
    unknown80 = position;
    unknownf8c_4 = true;
    unknown170->setBeginPos(unknown10);
    unknown170->setEndPos(position);
    unknown170->unknown10 |= 2;
    unknownf8c_5 = false;
  }
  unknown050();
  unknowndb4 = -1;
  unknowndb5 = 0;
  unknowndc0_0 = 0;
  unknownf8e_1 = false;
  ResetAnimationMoveDistance();
  InitializeEnhanceProcData(true);
  unknown104 = 0.05f;

  gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
  fw::ColiObject *coli = collider->unknown001();
  if (coli != nullptr) {
    unknown104 = coli->getAdsorption();
    if (unknown104 <= 0.0f) {
      unknown104 = 0.05f;
      coli->setAdsorption(0.05f);
    }
    coli->setState(static_cast<fw::ColiState>(3));
  }
  unknownf90_6 = true;
  DataManager::get()->InitializeComboRequestUI();

  bool isAlive = false;
  if (m_player && !IsBlade()) {
    if (!IsControlCharacter()) {
      isAlive = true;
    } else if (!IsDead(0)) {
      isAlive = true;
    }
  }
  unknownf93_7 = isAlive;
  int unitClass;
  if (m_player && !IsBlade() && (unitClass = parameter->GetClass()) != 0) {
    unknown11e3_5 = Bdat::getFlagVal(gf::GfDataBdat::getFP(gf::BDAT_BTL_CLASS), "Flag", unitClass, "Pot") != 0;
  } else {
    unknown11e3_5 = false;
  }
  ResetDelayVoice();
  unknown10d4 = -1.0f;
  unknown10db = 0;
  unknown60 = unknown50;
  unknownfc = FLT_MAX;
  unknown100 = 0.0f;
  unknownf48 = -1.0f;
  unknown11d0 = 0.0f;
  unknowncd0 = 0.0f;
  unknownf77_1 = 0;
  unknownf8d_1 = false;
  unknownf8d_3 = isStart;
  unknown1106_5 = 0;
  unknownf8b_3 = 7;
  unknownf8e_4 = false;
  unknownf8e_5 = false;
  unknownf8e_6 = false;
  unknownf8e_7 = false;
  unknownf8f_0 = false;
  unknownf8f_1 = false;
  unknownf8f_2 = false;
  unknownf8f_4 = false;
  unknownf92_6 = false;
  unknownf93_3 = false;
  unknownf93_4 = false;
  unknownf94_7 = false;
  unknownf95_3 = false;
  unknownf95_4 = false;

  if (!IsBlade()) {
    unknownf84 = parameter->GetArtsPaletteDataConst(-1)->unknown233_0;
  } else {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_KIZUNA_LINK);
    u16 link = unknown002(this)->unknown5a0;
    switch (getSpActType(bdat, link)) {
    case 3:
      switch (static_cast<u8>(Bdat::getValCheck(bdat, "StandDir", link, 1))) {
      case 1:
        unknown11df_0 = 3;
        break;
      case 3:
        unknown11df_0 = 10;
        break;
      default:
        unknown11df_0 = 15;
        break;
      }
      break;
    default:
      unknown11df_0 = 15;
      break;
    }
    unknown11de = 0;
    unknownf94_2 = false;
  }

  gf::GfComSound *sound = unknown005(this);
  if (sound != nullptr) {
    sound->setAttributeVariable(parameter->GetAttribute());
  }

  if (m_player) {
    if (IsControlCharacter()) {
      BattleGlobal::get()->unknown65e0_7 = false;
    }
    if (unknowncc8 == 1) {
      gf::DataParamAcc acc(unknown118);
      int bladeSet = acc.getBladeSet(false);
      BattleGlobal *global = BattleGlobal::get();
      global->unknown65e1_2 = bladeSet == 3 || gf::GfDataBlade::isHikariCurrent();
      BattleGlobal::get()->unknown65e1_3 = bladeSet == 4;
      UIManager::get()->unknown42 = bladeSet == 4 ? 2 : BattleGlobal::get()->unknown65e1_2;
    }
    unknownf92_5 = IsDriver();
  } else {
    f32 height = FLT_MAX;
    u32 enemy = unknowncc8;
    if (BtlSystemBalanceAccess::get()->IsSpForceLandEnemy(enemy)) {
      const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(Utility::GetControlCharacterHandle());
      if (character != nullptr) {
        height = character->GetLandHeight() + unknownec - 5.0f;
      }
    }
    unknowne8 = height;
    if (IsDriver() && m_driverType < 2) {
      gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_1);
      gf::GfObjUtil::resetWeaponMotion(unknown118, gf::OPTMNT_UNKNOWN_FFFFFFFF);
    }
    if (IsDriver()) {
      unknownf92_5 = true;
    } else {
      u32 lineEnemy = unknowncc8;
      if (BtlSystemBalanceAccess::get()->IsSpKizunaLineEnemy(lineEnemy)) {
        unknownf92_5 = true;
      }
    }
    Utility::RegisterEnemyBook(static_cast<Utility::ENBOOK_TYPE>(0), unknown118, 0);
  }
}

void BattleCharacter::NotifyBattleEnd() {
  CharacterParameter *parameter = GetCharacterParameter(true);
  parameter->BattleEnd();
  m_battle = false;
  if (unknown170 != nullptr) {
    unknown170->unknown10 &= ~2;
  }

  gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
  fw::ColiObject *coli = collider->unknown001();
  if (coli != nullptr) {
    coli->clearState(static_cast<fw::ColiState>(3));
    coli->setAdsorption(unknown104);
  }

  if (m_player) {
    if (!IsBlade() && gf::GfMountManager::getMountType(unknown118, gf::GFATTACH_UNKNOWN_0) != gf::OPTMNT_UNKNOWN_2) {
      gf::GfMountManager::execMount(unknown118, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_2);
      gf::GfObjUtil::resetWeaponMotion(unknown118, gf::OPTMNT_UNKNOWN_FFFFFFFF);
      unknownf92_4 = true;
    }
    unknownf48 = 1.0f;
  }
  unknownf8e_6 = false;

  DeleteKizunaLinkEffect();
  DeleteKizunaAuraEffect();
  SetAction(ACTION_ID_UNKNOWN_0, false, false, 0, 0.0f);
  unknowndb4 = -1;
  unknowndb5 = 0;
  unknowndc0_0 = 0;
  unknownf7c = ANIMATION_INVALID;
  ResetDelayVoice();
  unknownc60 = "";
  unknown10d4 = -1.0f;
  unknown10db = 0;

  u32 limit = 0;
  if (parameter->unknown5a4 != 0) {
    limit = parameter->GetMaxHP() * (parameter->unknown5a4 * 0.01f);
  }
  gf::GfObjUtil::setLimitHP(unknown118, limit);

  if (unknownf77_1 == 3) {
    gf::GF_OBJ_HANDLE *blade = unknown002(this)->unknown10;
    int type = unknown018();
    BladeChangeManager::get()->StartBladeChange(unknown118, blade, type, 5, false);
  }

  if (IsControlCharacter() && !BattleGlobal::get()->unknown65de_0) {
    TalkManager::get()->unknown1577 = false;
  }
  unknown11d0 = 0.0f;
  unknowncd0 = 0.0f;
  unknownf8d_3 = false;
  unknownf93_4 = false;
  unknownf93_7 = false;
  unknownf94_7 = false;
  unknownf95_3 = false;
  unknownf77_1 = 0;
  unknownf82 = 0;
  unknown1106_3 = 0;
  unknown1106_5 = 0;
  unknown1107_4 = 0;
  unknownf95_4 = false;
  ResetAlphaAnimation();
  for (f32 &rate : unknownf2c) {
    rate = 1.0f;
  }
  ResetHateRingData();
  CancelButtonChallenge();
  unknownccc = 0.0f;
  unknownf93_6 = false;
  SetAnimationSpeed(1.0f);
  ReflectAnimationSpeed();
}

bool BattleCharacter::StartBladeArts(int arts, bool isUnknown, bool isForce) {
  if (!IsDriver()) {
    return false;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  if (!isForce && unknown10c9_1) {
    return false;
  }
  if (!parameter->unknown5df_1) {
    return false;
  }

  if (arts < 0) {
    int partyId = parameter->unknown1c;
    if (partyId < 0) {
      return false;
    }
    arts = DataManager::get()->unknown10758[partyId].unknown101;
    if (arts < 0) {
      return false;
    }
  }

  gf::GF_OBJ_HANDLE *blade = parameter->unknown10;
  gf::GfObjAcc acc(blade);
  if (gf::GfDataBlade::isDummyBlade(acc.getBdatId())) {
    return false;
  }
  if (gf::GfObjUtil::getObj(blade) == nullptr) {
    return false;
  }

  if (arts == SP_ATTACK_SLOT) {
    ARTS_DATA data;
    GetSlotArtsData(data, SP_ATTACK_SLOT, false, -1);
    if (!SpAttackManager::get()->RegisterSpAttack(unknown118, blade, unknown120, data.unknownb8_3.unknown2b_3, isUnknown)) {
      return false;
    }
  } else if (!BladeArtsManager::get()->RegisterBladeArts(unknown118, blade, unknown120, arts, isUnknown, isForce)) {
    return false;
  }

  if (!ChainAttackManager::get()->IsProc(true) && unknown10d0 > 0.0f) {
    SuccessChain(15, false);
  }
  return true;
}

bool BattleCharacter::SetReaction(int reaction, int level, BattleCharacter *attacker, bool isFightCombo, int *result, const RACTION_FCOMBO_DATA *combo) {
  if (result != nullptr) {
    *result = 0;
  }
  if (!m_battle) {
    return false;
  }

  bool isBlade = IsBlade();
  if (level <= 0) {
    return false;
  }
  if (reaction == 0 || isBlade) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(false)) {
    return false;
  }
  if (!IsPriorityReaction(reaction, -1)) {
    return false;
  }

  CharacterParameter *parameter = GetCharacterParameter(false);
  if (parameter == nullptr) {
    return false;
  }

  if (m_player) {
    int effect = DataManager::get()->unknown132a3;
    if (reaction == 2 && effect == 3) {
      if (attacker != nullptr) {
        attacker->DispElementalEffectUI(effect);
      }
      return false;
    }
  }

  int resist = CheckResistReaction(reaction, attacker, isFightCombo);
  if (result != nullptr) {
    *result = resist;
  }

  if (resist == 0 && m_battle) {
    if (combo != nullptr) {
      parameter->SetFightCombo(combo->unknown00, combo->unknown04, combo->unknown08);
    }

    int param = level | reaction << 16;
    switch (reaction) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6: {
      if ((reaction == 1 || reaction == 2) && attacker != nullptr) {
        mm::Vec3 position;
        if (Misc::GetObjectTransform(attacker->unknown118, position, Misc::TRANS_TYPE_POSITION)) {
          mm::Vec3 direction;
          Misc::CalcDirectionXZ(unknown10, position, direction);
          TurnDirection(direction, false, false);
        }
      }

      f32 horizontal;
      f32 vertical;
      if (GetReactionBlowParam(reaction, level, horizontal, vertical)) {
        mm::Vec3 direction = unknown60;
        direction.x = -direction.x;
        direction.z = -direction.z;
        SetBlow(direction, horizontal, vertical, -1.0f);
      }

      SetAction(reaction == 1 ? ACTION_ID_UNKNOWN_15 : ACTION_ID_UNKNOWN_0E, true, false, param, 0.0f);
      SetBladeSupportCondition(5);

      switch (reaction) {
      case 4:
        DropHeadPotTrigger(DROP_HEALPOT_TRIGGER_UNKNOWN_1);
        break;
      case 5:
        DropHeadPotTrigger(DROP_HEALPOT_TRIGGER_UNKNOWN_2);
        break;
      }
      break;
    }
    case 3:
      SetAction(ACTION_ID_UNKNOWN_16, true, false, param, 0.0f);
      SetBladeSupportCondition(5);
      break;
    default:
      return false;
    }

    TalkManager::get()->NotifyTrigger(unknownf7d, TalkManager::TRIGGER_UNKNOWN_4, reaction, 0);
  }

  DispReactionUI(reaction, resist, nullptr);
  return resist == 0;
}

void BattleCharacter::InitializeArtsEffect(const ARTS_SLOT_DATA &slot, const ARTS_DATA &data) {
  CharacterParameter *parameter = GetCharacterParameter(false);
  int effect = data.unknown0d_4;
  parameter->SetArtsEffect(effect);
  if (effect == 16) {
    UIManager::get()->DispSystemMessageUI(this, 6, true);
  }
  parameter->unknown5a7Data.unknown5a9_5 = data.unknown18_0;

  int enhance;
  if (!IsBlade() && data.unknown02_6 == ARTS_DATA::DATA_TYPE_BLADE_SPECIAL && !data.unknownb8_3.unknown2b_3) {
    ARTS_DATA buddyData;
    gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(handle);
    if (buddy != nullptr && buddy->GetCharacterParameterConst(false) != nullptr) {
      buddy->GetArtsSlotData(slot.unknown01_6, false, -1).GetArtsData(buddyData);
      const bool isEmpty = buddyData.unknown00_0 == 0;
      const int level = slot.unknown02_5;
      if (!isEmpty) {
        enhance = Utility::GetArtsEnhance(buddyData, level);
      } else {
        enhance = Utility::GetArtsEnhance(data, level);
      }
    } else {
      enhance = Utility::GetArtsEnhance(data, slot.unknown02_5);
    }
  } else {
    enhance = Utility::GetArtsEnhance(data, slot.unknown02_5);
  }
  parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_HP_RATE, enhance);

  if (m_player && (slot.unknown01_3 | 2) == 3) {
    GetCharacterParameterConst(false);
    u32 index = mm::min(2u, static_cast<u32>(slot.unknown01_6));
    gf::DataParamAcc acc(unknown118);
    parameter->SetAdditionalEnhance(CharacterParameter::ADD_ENHANCE_TYPE_ETHER_POWER_RATE, acc.getBladeArtsEnhance(index, false));
  }

  if (data.unknown2d_0) {
    SatisfyEnhanceCondition(315, 0, 0.0f, nullptr, true);
    switch (slot.unknown01_3) {
    case 0:
    case 2:
      SatisfyEnhanceCondition(170, parameter->GetMaxHP(), 0.0f, nullptr, true);
      SatisfyEnhanceCondition(312, 0, 0.0f, nullptr, true);
      if (m_player) {
        SatisfyEnhanceCondition(187, 0, 0.0f, nullptr, true);
      }
      break;
    case 1:
    case 3:
      SatisfyEnhanceCondition(318, 0, 0.0f, nullptr, true);
      break;
    }
  }

  if (data.unknown03_0 == 11) {
    CharacterParameter::unknown009 value;
    value.valueU32 = slot.unknown01_6;
    parameter->SetBuff(22, value.valueF32, 1.0f, nullptr);
  }
  if (data.unknown2e_6) {
    SetChrCollisionFlag(false);
  }
  unknown112c = 1;
}

void BattleCharacter::SpeakArtsVoice(const ARTS_DATA &data) {
  int reaction = data.unknown0c_3;
  if (reaction != 0) {
    const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown128);
    if (target == nullptr || !target->IsPriorityReaction(reaction, -1)) {
      reaction = 0;
    } else if (static_cast<u32>(reaction - 3) < 4) {
      const CharacterParameter *parameter = target->GetCharacterParameterConst(false);
      if (parameter == nullptr) {
        reaction = 0;
      } else {
        int fightCombo = -1;
        switch (reaction) {
        case 3:
          fightCombo = 1;
          break;
        case 4:
          fightCombo = 2;
          break;
        case 5:
          fightCombo = 3;
          break;
        case 6:
          fightCombo = 4;
          break;
        }
        reaction = fightCombo >= 0 && parameter->GetFightComboDataConst()->unknown00 == static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO), "PreCombo", fightCombo, 1))
                       ? reaction
                       : 0;
      }
    }
  }
  RegisterDelayVoice(DELAY_VOICE_TYPE_NORMAL, static_cast<f32>(static_cast<u32>(data.unknown1a_5)), 17, reaction, data.unknown0e_2);
}

void BattleCharacter::CalcDownAnimationStepFrame(f32 height) {
  f32 gravity = unknowne4 * 9.80665f;
  mm::Vec3 velocity = unknownd0;
  if (height < 1000.0f) {
    f32 frame = (height * (-1.0f / FRAME_RATE) + velocity.y) / gravity * FRAME_RATE;
    frame = fmaxf(frame, 0.001f);
    f32 current = GetAnimationFrame();
    m_animationSpeed = fmaxf((GetAnimationLengthFrame() - current) / frame, 0.000001f);
  } else {
    f32 landHeight = GetLandHeight();
    if (landHeight > unknown10.y + LAND_HEIGHT_NONE) {
      const f32 heightDifference = landHeight - unknown10.y;
      f32 frame = (velocity.y + sqrtf(velocity.y * velocity.y - 2.0f * gravity * heightDifference)) / gravity * FRAME_RATE;
      frame = fmaxf(frame, 0.001f);
      f32 current = GetAnimationFrame();
      m_animationSpeed = fmaxf((GetAnimationLengthFrame() - current) / frame, 0.000001f);
    }
  }
}

// Inferred role: gets the driver of a blade which follows it, else the character; original name unknown.
static inline const BattleCharacter *unknown051(const BattleCharacter *character) {
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget && !parameter->unknown5df_6) {
    const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (driver != nullptr) {
      return driver;
    }
  }
  return character;
}

void BattleCharacter::SetAction(ACTION_ID actionId, bool isForce, bool, int value, f32 time) {
  bool isSameAction = unknown107c == actionId && !isForce;
  if (isSameAction) {
    return;
  }

  int reaction;
  ACTION_ID action = actionId;
  switch (action) {
  case ACTION_ID_UNKNOWN_16:
    reaction = 3;
    break;
  case ACTION_ID_UNKNOWN_0E:
    reaction = value >> 16;
    break;
  case ACTION_ID_UNKNOWN_15:
    reaction = 1;
    break;
  case ACTION_ID_PUT_AWAY_WEAPON:
    if (unknownf8e_6) {
      unknownf8e_4 = true;
      action = ACTION_ID_IDLE;
    }
    // fallthrough
  default:
    reaction = 0;
    break;
  }

  int reactionState = unknown10c6_5;
  if (reactionState != 0 && ChainAttackManager::get()->IsProc(false)) {
    unknown10c6_5 = 0;
    reactionState = 0;
  }
  if (reaction == 0 && reactionState != 0 && action != ACTION_ID_UNKNOWN_0 && action != ACTION_ID_UNKNOWN_17) {
    switch (reactionState) {
    case 1:
      if (action != ACTION_ID_BLADE_ARTS) {
        ReturnBladeArts();
        return;
      }
      break;
    case 2:
      if (action != ACTION_ID_BLADE_CHANGE) {
        ReturnBladeChange();
        return;
      }
      break;
    }
  }

  ACTION_ID prevAction = static_cast<ACTION_ID>(unknown107c);
  int prevPhase = unknown107e;
  int intData[4];
  f32 floatData[4];
  memcpy(intData, &unknown1080, sizeof(intData));
  memcpy(floatData, &unknown1090, sizeof(floatData));
  InitializeActionData(action);
  unknown108c = value;
  unknown109c = time;
  unknown10c9_0 = true;
  unknown10c6_0 = reaction;

  if (IsBlade()) {
    if (unknown10a0 < 0) {
      unknown10c9_2 = false;
      unknown013();
    } else if (action == ACTION_ID_UNKNOWN_12 || action == ACTION_ID_UNKNOWN_2 || reaction != 0 || BladeChangeManager::get()->IsRegister(unknown118)) {
      unknown10c9_2 = false;
      unknown013();
    } else {
      unknown10c9_2 = true;
      ExitSendPowerProc(CheckAttackAction(action, true) ? 4.0f : action == ACTION_ID_MOVE ? 2.0f : 1.0f);
    }
    DispBladeLine(false, 1.0f);
  }

  if (unknown112c != 0) {
    FinalizeArtsEffect(!IsBlade() || prevAction != ACTION_ID_SP_ATTACK);
  }

  CharacterParameter *parameter = GetCharacterParameter(false);
  if (reactionState != 2) {
    parameter->unknown5df_3 = true;
  }

  InitializeAttackData(false);
  unknownf8e_1 = false;
  unknownf8e_2 = false;
  unknownf85 &= ~1;

  if (action == ACTION_ID_IDLE || prevAction == ACTION_ID_UNKNOWN_0) {
    unknown10c7 = -1;
    unknown10c9_7 = false;
    if (unknowndd8[14].unknown08 < 1.0f && unknowndd8[14].unknown08 >= 0.0f) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(14), 1.0f, 1.0f / FRAME_RATE, false);
    }
  }

  InitializeAiData(action == ACTION_ID_UNKNOWN_0);

  bool isKeepTarget = action == ACTION_ID_UNKNOWN_13 || (action == ACTION_ID_ATTACK && prevAction == ACTION_ID_ATTACK);
  if (!isKeepTarget) {
    SetAttackTarget(gf::unknown020, false);
  }

  switch (prevAction) {
  case ACTION_ID_PUT_AWAY_WEAPON:
    unknownf8e_7 = false;
    break;
  case ACTION_ID_BLADE_ARTS:
    if (IsDriver()) {
      if (!(reactionState == 1 && BladeArtsManager::get()->IsBladeStart(unknown118))) {
        BladeArtsManager::get()->FinishBladeArts(unknown118);
        ResetRequestPermit();
        CancelButtonChallenge();
        unknownf82 &= ~4;
        if (m_driverType != 2 && m_battle) {
          gf::SCOM_EXEC_MOUNT::create(unknown118, gf::OPTMNT_UNKNOWN_1);
        }
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 1.0f, 4.0f / FRAME_RATE, false);
      }
    } else {
      if (!m_player && unknown051(this)->m_driverType == 2) {
        unknownf92_2 = false;
      }
      ResetRequestPermit();
      unknownf82 &= ~4;
      if (intData[1] != 0) {
        ElementalComboDirectionFinalize(intData, floatData);
      }
    }
    if (unknowncc8 == 1039) {
      gf::GfGameUtil::setKosmosArts3EnableBothWeapon(unknown118, false);
    }
    break;
  case ACTION_ID_BLADE_CHANGE:
    if (IsBlade()) {
      unknownf82 &= ~2;
    } else if (reactionState != 2) {
      BladeChangeManager::get()->FinishBladeChange(unknown118);
      unknownf82 &= ~2;
      if (m_battle) {
        gf::SCOM_EXEC_MOUNT::create(unknown118, gf::OPTMNT_UNKNOWN_1);
      }
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(12), 1.0f, 4.0f / FRAME_RATE, false);
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 1.0f, 4.0f / FRAME_RATE, false);
    }
    if (IsDriver()) {
      unknownf84 = parameter->GetArtsPaletteDataConst(-1)->unknown233_0;
    }
    break;
  case ACTION_ID_UNKNOWN_0E:
    DeleteSlow(static_cast<SLOW_PROC_ID>(0));
    FinishLaunchRotate();
    break;
  case ACTION_ID_SP_ATTACK:
    SetChrCollisionFlag(true);
    if (IsDriver()) {
      ResetRequestPermit();
    }
    CancelButtonChallenge();
    unknownf82 &= ~8;
    break;
  }

  bool isIdle = false;
  switch (action) {
  case ACTION_ID_IDLE:
    isIdle = !unknownf8d_3 && !unknown10c9_2;
    if (reaction == 0) {
      unknown10c6_5 = 0;
    }
    break;
  case ACTION_ID_BLADE_CHANGE:
    if (IsDriver()) {
      unknown10c6_5 = 2;
      int index = BladeChangeManager::get()->GetChangeBladeIndex(unknown118);
      unknownf84 = parameter->GetArtsPaletteDataConst(index)->unknown233_0;
    }
    break;
  case ACTION_ID_UNKNOWN_0E:
  case ACTION_ID_UNKNOWN_15:
  case ACTION_ID_UNKNOWN_16:
    unknowndb4 = -1;
    unknowndb5 = 0;
    break;
  case ACTION_ID_UNKNOWN_17:
    if (value != 0 || prevAction == ACTION_ID_UNKNOWN_0) {
      unknown1080 = 3;
    } else if (!IsBlade() && !unknownf93_1) {
      if (prevAction == ACTION_ID_UNKNOWN_0E) {
        if (prevPhase <= 99) {
          unknown1080 = 1;
        } else if (prevPhase <= 149) {
          unknown1080 = 2;
        }
      } else if (unknownf90_0 || !unknownf90_1) {
        unknown1080 = 1;
      }
    }
    unknowndb4 = -1;
    unknowndb5 = 0;
    if (IsBlade() && unknownf92_2) {
      gf::SCOM_EXEC_MOUNT::create(unknown118, gf::OPTMNT_UNKNOWN_1);
    }
    unknown10c6_5 = 0;
    break;
  default:
    break;
  }

  if (reaction != 0 || (prevAction != action && CheckAttackAction(prevAction, true))) {
    gf::OPTMNT type = gf::OPTMNT_UNKNOWN_0;
    if (unknownf92_2) {
      type = gf::OPTMNT_UNKNOWN_FFFFFFFF;
    } else if (IsBlade() && !m_player && unknown051(this)->m_driverType == 2) {
      type = gf::OPTMNT_UNKNOWN_3;
    }
    if (type != gf::OPTMNT_UNKNOWN_0 && unknown118 != gf::unknown020) {
      gf::GfObjUtil::resetWeaponMotion(unknown118, type);
    }
  }

  if (CheckAttackAction(prevAction, true)) {
    gf::GfComAsm *comAsm = gf::GfObjUtil::getObj(unknown118)->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr && !comAsm->isEnd(gf::ANIM_LAYER_UNKNOWN_0)) {
      gf::GfComEffectCaster *caster = GetEffectCaster();
      if (caster != nullptr) {
        gf::GfComProperty *property = GetComPropertyConst();
        if (property != nullptr) {
          gf::MsgFxForceCancel message;
          gf::GfObj *obj = static_cast<gf::GfObj *>(property->unknown08);
          caster->recieveMessage(obj, message);
        }
      }
    }
  }

  BTL_SE se = static_cast<BTL_SE>(unknown10c4_0);
  s16 number = unknown10c5_3;
  if (se != 0 && number != 0) {
    StopSE(se, number);
  }
  ResetChangeActionStopSeData();
  unknownf8f_7 = unknownf90_0;
  unknownf90_7 = true;
  unknowne0 = 1.0f;
  ResetCollisionPriority();
  if (IsControlCharacter()) {
    BattleGlobal::get()->unknown65e0_1 = false;
  }
  unknownfa0 = unknown10;
  SetActionCallback(prevAction);
  if (isIdle) {
    if (SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true) == 1) {
      SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
    }
    unknown066(false, false);
  }
}

// Inferred role: starts the cheer command of the action state machine; original name unknown.
static inline bool unknown054(BattleCharacter *character) {
  gf::GfComAsm *comAsm = character->GetObject()->getComponent<gf::GfComAsm>();
  if (comAsm == nullptr || !comAsm->execCmd("C_cheer", gf::ANIM_LAYER_UNKNOWN_0)) {
    return false;
  }
  character->SetAnimationCallback(BattleCharacter::ANIM_ID_C_CHEER, 0, 0, "C_cheer");
  return true;
}

void BattleCharacter::AttackUpdate() {
  if (IsDead(0)) {
    if (!IsBlade() && !unknown1106_6) {
      gf::MsgObjectNotifyDead message(0, nullptr);
      message.unknown08 = 7;
      gf::GfObj *obj = gf::GfObjUtil::getObj(unknown118);
      obj->sendMessage(obj, message);
    }
    DeadProc();
  } else {
    unknown1106_6 = 0;
    unknown1106_7 = 0;
  }

  if (unknown10fe >= 0) {
    if (unknown1100 > 1) {
      unknown1100--;
    } else {
      unknown1100 = 0;
      unknown10fe = -1;
    }
  }

  if (IsDriver()) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter->unknown10 != gf::unknown020) {
      BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr) {
        unknown002(buddy)->GetArtsPaletteDataConst(-1);
        DataManager *dataManager = DataManager::get();
        GROUP_DATA &group = dataManager->unknown10758[parameter->unknown1c];
        if ((group.unknown104 & 6) == 6 && StartBladeArts(-1, false, false)) {
          group.unknown104 |= 8;
        }
      }
    }
  }

  if (unknown10d4 > 0.0f) {
    unknown10d4 -= GetDt(true, true);
    if (unknown10d4 <= 0.0f) {
      gf::GF_OBJ_HANDLE *handle = unknown128;
      const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
      if (target != nullptr && !target->IsDead(0)) {
        int slotIndex = unknown10d8;
        bool isTalent = unknown10da != 0;
        const ARTS_SLOT_DATA &slot = GetArtsSlotData(slotIndex, isTalent, -1);
        ARTS_DATA data;
        slot.GetArtsData(data);
        unknown10db = 1;
        AttackProc(slot, data, unknown10d9, handle, nullptr, nullptr, 0, true);
      }
      unknown10d4 = -1.0f;
      unknown10db = 0;
    }
  }
}

void BattleCharacter::PostManagerUpdate(const fw::UpdateInfo &updateInfo) {
  if (!unknownf93_6) {
    if (unknownccc > 0.0f) {
      unknownf93_6 = true;
    }
  } else if (unknownccc <= 0.0f || unknownccc <= m_systemDt) {
    StopEnd();
  } else {
    unknownccc -= m_systemDt;
  }

  if (unknownf8d_5) {
    gf::GfComTransform *transform = GetObject()->getComponent<gf::GfComTransform>();
    fw::Transform &world = transform->unknown10->unknown003();
    world.unknown00 = unknown20;
    if (unknownf8d_7) {
      world.unknown10 = unknowna0;
      mm::Vec3 direction;
      Misc::GetPostureDirection(unknowna0, direction);
      unknown019(direction, true);
    }
    unknown050();
    unknownb0 = mm::Vec3::zero;
    unknown11d0 = 0.0f;
    unknown11dc = 0;
    unknownf8d_5 = false;
    unknownf8d_6 = false;
    unknownf8d_7 = false;
    unknownf8e_0 = false;
    unknown11e3_6 = false;
  }

  if (!m_player) {
    gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
    fw::ColiObject *coli = collider->unknown001();
    if (coli != nullptr) {
      coli->setAdsorption(unknownf90_6 ? unknown104 : 0.0f);
    }
  }

  SetupPosDir();

  if (!m_battle) {
    ResetActionCommand();
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && !parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020) {
      if (unknownf92_4) {
        gf::GfObjUtil::resetWeaponMotion(unknown118, gf::OPTMNT_UNKNOWN_FFFFFFFF);
        unknownf92_4 = false;
      }
      unknownf92_2 = true;
      if (unknownf48 >= 0.0f) {
        unknownf48 -= m_systemDt;
        if (unknownf48 <= 0.0f) {
          unknownf48 = -1.0f;
          unknownf2c[6] = -1.0f;
        }
      }
    }
  } else {
    WeaponMountProc();
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->m_invalidTarget && IsControlCharacterGroup() && gf::GfGameManager::isPlayerFinishBattleState()) {
      const CharacterParameter *own = GetCharacterParameterConst(true);
      if (own != nullptr && !own->unknown5df_6) {
        const BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(own->unknown10);
        if (buddy != nullptr && !buddy->m_battle) {
          unknownf8e_4 = true;
        }
      }
    }
  }

  if (IsControlCharacter()) {
    BattleGlobal::get()->unknown08 = unknown128 != gf::unknown020 ? unknown128 : unknown120;
  }

  if (m_player && unknowncc8 == 1) {
    gf::DataParamAcc acc(unknown118);
    int bladeSet = acc.getBladeSet(false);
    int request = 0;
    BattleGlobal *global = BattleGlobal::get();
    if (bladeSet != global->unknown65dc) {
      switch (bladeSet) {
      case 3:
        request = 1;
        break;
      case 4:
        request = 2;
        break;
      default:
        if (global->unknown65e1_3) {
          request = 2;
        } else {
          request = global->unknown65e1_2;
        }
        break;
      }
    }
    UIManager::get()->unknown42 = request;
  }

  if (unknownf95_5 != unknownf95_6) {
    gf::GfObj *obj = GetObject();
    if (obj != nullptr) {
      gf::GfComDynamics *dynamics = obj->getComponent<gf::GfComDynamics>();
      if (dynamics != nullptr) {
        dynamics->unknownec = unknownf95_6;
      }
    }
    unknownf95_5 = unknownf95_6;
  }
  unknownf95_6 = false;

  UpdateCulling();
  UpdateEffect();
  UpdateCustomVoiceEndFlag();
  unknown10fc = -1;
}

bool BattleCharacter::IsImmortal(bool isEnhance, bool *isEnhanceUsed) {
  if (isEnhanceUsed != nullptr) {
    *isEnhanceUsed = false;
  }
  if (IsInvalidDead(false)) {
    return true;
  }
  gf::GF_OBJ_HANDLE *handle = unknown118;
  if (SpAttackManager::get()->IsRegister(handle)) {
    return true;
  }

  if (m_player) {
    if (unknownf94_3 || BattleGlobal::get()->unknown65de_10) {
      return true;
    }
    if (!unknownf94_2 && BattleGlobal::get()->unknown65df_4 && (IsDriver() ? unknowncc8 == 1 : unknowncc8 == 1003)) {
      unknownf94_2 = true;
      unknownf94_3 = true;
      return true;
    }
  } else if (ChainAttackManager::get()->IsProc(false) && handle == ChainAttackManager::get()->unknown08) {
    bool isImmortal = !ChainAttackManager::get()->IsProc(true);
    if (isImmortal || !isEnhance) {
      return isImmortal;
    }
  }

  if (isEnhance && !unknownf94_1 && CheckRandSatisfyEnhanceCondition(178, 0, 0.0f, nullptr)) {
    if (isEnhanceUsed != nullptr) {
      *isEnhanceUsed = true;
    }
    unknownf94_1 = true;
    return true;
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves;
// rename if a sibling build gives a symbol. Whether the blade which leaves after its arts still waits before it warps. User:
// BattleCharacter::ActionBladeArts (0x710003a34c). Only a helper with a reference to the rate merges the two tests, as the branch weights of
// the game show. Forms tried without it: the two tests in the condition, with IsDisp(), mm::max for the time, helpers which take the character
// by reference (with IsDisp() too) and two returns (6).
static inline bool isWarpWait(const f32 &time, const f32 &rate) { return time <= 0.5f && rate > 0.0f; }

void BattleCharacter::ElementalComboDirectionFinalize(int *intData, f32 *floatData) {
  if (intData[2] != 0) {
    BattleGlobal::get()->DeleteSlow(intData[2]);
  }
  BattleGlobal::get()->DeleteElementalComboCamera();
  unknownf83 &= 0xfd;
  BattleGlobal::get()->unknown65df_0 = false;
  int group = unknown002(this)->unknown1c;
  DataManager *dataManager = DataManager::get();
  dataManager->unknown10758[group].unknown105_2 = false;
  DeleteEffect(4, 0);
  // The second slot of the float data holds the UI id, which ActionBladeArts stores as an integer.
  CharacterParameter::unknown009 directionUI;
  directionUI.valueF32 = floatData[1];
  UIManager::get()->ExitElementalComboDirectionUI(directionUI.valueU32);
}

void BattleCharacter::ActionBladeArts() {
  int slot = unknown108c;
  int step = 0;
  bool isEndAction = false;
  bool isAttack = false;
  int phase = unknown107e;
  f32 time = unknown109c;
  int *intData = &unknown1080;
  f32 *floatData = &unknown1090;

  switch (phase) {
  case 0: {
    gf::GF_OBJ_HANDLE *target = BladeArtsManager::get()->GetTargetHandle(unknown118);
    if (target == gf::unknown020) {
      if (DataManager::get()->unknown132a0 == GetGroupIndex()) {
        target = DataManager::get()->unknown13298;
      }
      if (target == gf::unknown020) {
        if (IsDriver()) {
          target = unknown120;
        } else {
          const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(unknown002(this)->unknown10);
          target = driver->unknown128;
          if (target == gf::unknown020) {
            target = driver->unknown120;
          }
        }
      }
    }

    if (IsDriver()) {
      if (m_driverType != 2) {
        unknown055(this);
      }
      SetAttackTarget(target, false);
    } else {
      {
        const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
        ARTS_DATA arts;
        slotData.GetArtsData(arts);
        SetAttackTarget(target, arts.unknown03_5 == 0 || arts.unknown03_5 == 4);
      }
      unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
      unknown10c9_6 = false;
    }

    if (m_player) {
      s8 party = DataManager::get()->unknown132a0;
      if (GetGroupIndex() == party && DataManager::get()->unknown132a2 == 3 && DataManager::get()->unknown13298 == target) {
        int combo = DataManager::get()->unknown132a1;
        unknown1084 = 1;
        unknown1090_s32 = combo;
        BattleGlobal::get()->SetElementalComboImmortal(target);
      }
    }

    if (!ChainAttackManager::get()->IsProc(true)) {
      if (IsBlade() || unknown1084 != 0) {
        SetUpperCollisionPriority(700);
      }
    }

    unknown10fa = slot;
    unknown1106_0 = false;
    phase = 1;
  }
  case 1:
    if (unknowndb4 >= 0) {
      break;
    }
    if (IsDriver()) {
      if (!(time < 0.0f)) {
        if (m_player || m_driverType != 2) {
          if (SetAnimation(ANIM_ID_C_BLADEARTS, false, 0, 0, true, true) == 1 && unknownf7c != ANIM_ID_C_BTIDLE) {
            SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
            break;
          }
          unknown066(false, false);
        }
        TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(15), 0, 0);
        PlaySE(BTL_SE_HIT, 72, nullptr, false);
      }
      phase = 2;
    } else {
      const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
      if (!ChainAttackManager::get()->IsProc(true) && !CheckRandSatisfyEnhanceCondition(302, 0, 0.0f, nullptr)) {
        ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(unknown008(this, -1));
        palette->ResetArtsRecast(false);
        palette->unknown1d0.ResetRecast(false, false);
      }
      ARTS_DATA arts;
      slotData.GetArtsData(arts);
      unknown10c9_4 = arts.unknown2e_7;
      if (SetAnimation(ANIM_ID_UNKNOWN_20, false, arts.unknown08_0 - 1, 0, true, true) == 1 && unknownf7c != ANIM_ID_C_BTIDLE) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
        break;
      }
      unknown066(true, true);
      u32 attack = BattleGlobal::get()->CreateAttackData(unknown128);
      unknown10cc = attack;
      if (unknown1107_4) {
        BattleGlobal::get()->SetJustDistanceAttack(attack);
      }
      if (!arts.unknown2d_6) {
        CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
      }
      CheckPermitArts(attack);
      bool isCombo = unknown1084 != 0;
      if (!isCombo && slot == 2) {
        DispBladeLine(true, 1.5f);
      }
      InitializeArtsEffect(slotData, arts);
      if (slotData.unknown01_6 <= 2) {
        FluctuateTrust(slotData.unknown01_6 + 3, -1);
      }
      if (isCombo || IsControlCharacterGroup()) {
        BladeArtsManager::get()->StartButtonChallenge(unknown118);
      }
      AchieveCondition(Utility::BTL_ACHIEVE_COND_BLADE_ARTS, slotData.unknown00_0);
      unknownf8e_2 = true;
      PlayArtsSE(arts.unknown1d_4);
      if (slot == 2 && unknowncc8 == 1039) {
        gf::GfGameUtil::setKosmosArts3EnableBothWeapon(unknown118, true);
      }
      if (!m_player) {
        if (unknown051(this)->m_driverType == 2) {
          unknownf92_2 = true;
          unknownf92_3 = true;
          gf::GfObjUtil::resetWeaponMotion(unknown118, static_cast<gf::OPTMNT>(3));
        }
      }
      phase = 12;
    }
    break;
  case 2:
    if (!(time < 0.0f) && (m_player || m_driverType != 2)) {
      if (!IsAnimationEnd() && unknownf2c[6] > 0.0f) {
        break;
      }
    }
    if (m_driverType != 2) {
      if (unknownf2c[6] > 0.0f) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 0.0f, 0.0f, false);
      }
      gf::SCOM_EXEC_MOUNT::create(unknown118, static_cast<gf::OPTMNT>(3));
    }
    if (time < 0.0f) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(12), 1.0f, 0.0f, false);
    }
    phase = 3;
    break;
  case 3:
    if (m_driverType != 2 && unknownf92_2) {
      gf::SCOM_EXEC_MOUNT::create(unknown118, static_cast<gf::OPTMNT>(3));
      if (++unknown1088 < 10) {
        break;
      }
    }
    unknown1088 = 0;
    phase = 5;
  case 5:
    if (!BladeArtsManager::get()->NotifyProgress(unknown118, BladeArtsManager::PROGRESS_ID_NONE)) {
      break;
    }
    phase = 4;
  case 4:
    if (m_player || m_driverType != 2) {
      if (time < 0.0f) {
        if (unknownf7c != ANIM_ID_C_CHEER && !unknown054(this)) {
          break;
        }
      } else if (!IsAnimationEnd() && !unknown054(this)) {
        break;
      }
    }
    phase = 6;
  case 6:
  case 7:
    if (SetAnimation(ANIM_ID_C_CHEER, true, 0, 0, true, true) == 1) {
      if (!m_player && m_driverType == 2) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
      } else {
        SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
      }
    }
    unknown066(false, false);
    if (phase == 6) {
      if (IsControlCharacter() && unknown1084 == 0) {
        unknownf82 &= 0xfb;
      }
      phase = 8;
    } else {
      phase = 9;
    }
    break;
  case 8:
    if (!BladeArtsManager::get()->IsRegister(unknown118)) {
      phase = 9;
    }
    break;
  case 9:
    unknownf82 |= 4;
    if (m_player || m_driverType != 2) {
      gf::SCOM_EXEC_MOUNT::create(unknown118, static_cast<gf::OPTMNT>(1));
      SetAnimation(ANIM_ID_C_BLADEARTS, false, 1, 0, true, true);
      unknown066(false, false);
    }
    unknown10c6_5 = 0;
    unknown11e3_1 = true;
    ResetRequestPermit();
    PlaySE(BTL_SE_HIT, 75, nullptr, false);
    TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(48), 0, 0);
    if (IsControlCharacterGroup()) {
      BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(5), 0, nullptr);
    }
    phase = 10;
    break;
  case 10:
    if (m_player || m_driverType != 2) {
      if (!IsAnimationEnd() && !unknownf91_1) {
        break;
      }
      if (!(unknownf2c[6] > 0.0f)) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 1.0f, 5.0f / 30.0f, false);
      }
    }
    unknown049(this, unknown120);
    unknownf82 &= 0xfb;
    isEndAction = true;
    phase = 10;
    break;
  case 11:
    if (m_driverType != 2 && unknownf92_2) {
      gf::SCOM_EXEC_MOUNT::create(unknown118, static_cast<gf::OPTMNT>(3));
      if (++unknown1088 < 10) {
        break;
      }
    }
    if (BladeArtsManager::get()->NotifyProgress(unknown118, BladeArtsManager::PROGRESS_ID_NONE)) {
      unknown1088 = 0;
      phase = 6;
    }
    break;
  case 12: {
    if (unknown1084 == 1) {
      step = 1;
    } else if (unknown1084 == 2) {
      step = 2;
    }
    if (!IsAnimationEnd()) {
      isAttack = true;
      break;
    }
    if (unknownf76_3 == 0) {
      unknown049(this, unknown120);
    }
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    SetAnimation(ANIM_ID_UNKNOWN_20, false, arts.unknown08_0 - 1, 1, true, true);
    unknown066(true, true);
    if (!arts.unknown2d_6) {
      CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
    }
    SetIKData(arts);
    FluctuateKizuna(3, 1.0f);
    if (unknown1084 == 0) {
      SpeakArtsVoice(arts);
    }
    isAttack = true;
    phase = 13;
    break;
  }
  case 13: {
    CheckAttackTiming(0, -1);
    if (unknown107c != ACTION_ID_BLADE_ARTS) {
      return;
    }
    isAttack = true;
    if (!unknown11e3_1 && unknown1106_2) {
      unknown11e3_1 = true;
    }
    if (unknown1106_1 && !unknown10c9_4 && !unknown10c9_6 && !IsDispWeaponAlpha(13)) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 1.0f, 5.0f / 30.0f, false);
    }
    if (unknownf91_1) {
      if (!unknownf91_2) {
        break;
      }
      if (BattleGlobal::get()->unknown65de_0) {
        ARTS_DATA arts;
        GetSlotArtsData(arts, slot, false, -1);
        u32 loopCount = mm::max(static_cast<u32>(arts.unknown0b_4), 1u);
        if (unknownf80 < loopCount) {
          break;
        }
      }
    } else if (!IsAnimationEnd()) {
      break;
    }
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    int result = SetAnimation(ANIM_ID_UNKNOWN_20, false, arts.unknown08_0 - 1, 2, true, true);
    unknown066(true, true);
    unknown11e3_1 = true;
    isEndAction = result == 1;
    if (unknown1088 != 0) {
      BattleGlobal::get()->DeleteSlow(unknown1088);
    }
    ResetRequestPermit();
    if (arts.unknown03_0 == 10) {
      ResetHate();
    }
    if (unknown1084 != 0) {
      step = 5;
    }
    phase = 14;
    break;
  }
  case 14: {
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    bool isEnd = IsAnimationEnd() || unknownf91_1;
    if (!isEnd) {
      if (unknownf92_2 || !arts.unknownb8_1.unknown1c) {
        break;
      }
      f32 lengthFrame = GetAnimationLengthFrame();
      if (!(GetAnimationFrame() >= lengthFrame - 5.0f)) {
        break;
      }
    }
    ResetCollisionPriority();
    if (unknownf95_0) {
      DispBladeLine(false, 1.0f);
    }
    FinalizeArtsEffect(true);
    if (unknown10c9_4) {
      unknown10c9_4 = false;
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(16), 1.0f, 0.0f, false);
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 0.0f, 0.0f, false);
    }
    if (slot == 2 && unknowncc8 == 1039) {
      gf::GfGameUtil::setKosmosArts3EnableBothWeapon(unknown118, false);
    }
    if (!m_player) {
      if (unknown051(this)->m_driverType == 2) {
        unknownf92_2 = false;
      }
    }
    if (arts.unknownb8_1.unknown1c) {
      if (isEnd) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
      }
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 4.0f / 30.0f, false);
      unknown1098 = 0.0f;
      phase = 101;
    } else {
      if (unknownf2c[6] > 0.0f) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(13), 0.0f, 0.0f, false);
      }
      unknown11e3_1 = false;
      isEndAction = true;
      phase = 14;
    }
    break;
  }
  case 101: {
    unknown1098 += GetDt(true, true);
    if (isWarpWait(unknown1098, unknownf2c[0])) {
      break;
    }
    SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
    SetPosition(unknownfa0, true);
    const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(unknown002(this)->unknown10);
    mm::Vec3 direction;
    if (driver != nullptr && Misc::CalcDirectionXZ(unknown10, driver->unknown10, direction)) {
      SetWarpPostureByDir(direction);
    }
    phase = 102;
    break;
  }
  case 102: {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      const char *state = GetAnimationStateName(static_cast<ANIM_ID>(26), 0, 0);
      if (comAsm->setState(state, gf::ANIM_LAYER_UNKNOWN_0)) {
        SetAnimationCallback(static_cast<ANIM_ID>(26), 0, 0, state);
      }
    }
    unknown066(false, false);
    RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 1.0f, 4.0f / 30.0f, false);
    phase = 103;
    break;
  }
  case 103:
    if (IsAnimationEnd() || unknownf91_1) {
      isEndAction = true;
    }
    phase = 103;
    break;
  }

  if (IsDriver()) {
    if (unknownf7c == ANIM_ID_C_CHEER) {
      mm::Vec3 position;
      Misc::GetObjectTransform(GetCharacterParameterConst(true)->unknown10, position, Misc::TRANS_TYPE_POSITION);
      mm::Vec3 direction;
      Misc::CalcDirectionXZ(unknown10, position, direction);
      TurnDirection(direction, false, true);
    }
    int state = unknown10c6_5;
    if (phase >= 4 && phase <= 8 && state == 0 && BladeArtsManager::get()->IsBladeAttack(unknown118)) {
      unknown10c6_5 = 1;
    }
  } else {
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    ArtsGravityProc(arts, unknowncb4);

    switch (step) {
    case 1:
    case 3: {
      f32 lengthFrame = GetAnimationLengthFrame();
      f32 frame = GetAnimationFrame();
      int index = step == 1 ? 0 : 1;
      if (!(frame >= mm::min(static_cast<f32>(arts.unknownb8_1.unknown10[index].unknown00), lengthFrame - 5.0f))) {
        break;
      }
      const BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
      f32 speed = step == 1 ? balance->unknown4c : balance->unknown4d;
      f32 rate = (mm::min(static_cast<f32>(arts.unknownb8_1.unknown10[index].unknown01), lengthFrame) - frame) / speed;
      unknown1088 = BattleGlobal::get()->RegisterSlow(rate, speed * (1.0f / 30.0f), 0.0f);
      BattleGlobal::get()->SetSlowDynamicsSpeed(unknown1088, unknownf7d, arts.unknownb8_1.unknown18);
      if (arts.unknownb8_1.unknown00[index] != nullptr) {
        mm::mtl::IntrusivePtr<fw::Camera> camera = gf::GimmickCamera::create(arts.unknownb8_1.unknown00[index], unknown118);
        if (camera.get() != nullptr) {
          BattleGlobal::get()->DeleteUniteComboDirection();
          gf::GimmickCamera::unknown001(camera);
          BattleGlobal::get()->RegisterElementalComboCamera(camera, unknown128);
          unknownf83 |= 2;
          int group = unknown002(this)->unknown1c;
          DataManager *dataManager = DataManager::get();
          dataManager->unknown10758[group].unknown105_2 = true;
        }
      }
      BattleGlobal::get()->unknown65df_0 = true;
      if (step == 1) {
        int combo = unknown1090_s32;
        if (combo != 0) {
          mm::mtl::FixStr<32> name;
          name.format("cmn_099_%03d", step);
          unknown130[4] = fw::EffectManager::get()->create(name.c_str(), nullptr, true);
          unknown1094 = UIManager::get()->StartElementalComboDirectionUI(combo);
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(14), 3, 0);
        }
      }
      ++unknown1084;
      break;
    }
    case 2:
    case 4: {
      f32 lengthFrame = GetAnimationLengthFrame();
      f32 frame = GetAnimationFrame();
      int index = step == 2 ? 0 : 1;
      f32 end = mm::min(static_cast<f32>(arts.unknownb8_1.unknown10[index].unknown01), lengthFrame);
      if (step == 2 && !unknownf95_0) {
        f32 rest = (end - frame) * 0.75f;
        DispBladeLine(true, rest * (1.0f / 30.0f));
      }
      if (!(frame >= end) && !IsAnimationEnd()) {
        break;
      }
      int slow = unknown1088;
      if (slow != 0) {
        unknown1088 = 0;
        BattleGlobal::get()->DeleteSlow(slow);
      }
      DeleteEffect(4, 0);
      u32 directionUI = unknown1094;
      UIManager::get()->ExitElementalComboDirectionUI(directionUI);

      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_BL_CAM);
      int row = arts.unknownb8_1.unknown1a;
      int isTarget = Bdat::getFlagVal(bdat, "Flag", row, "EnTarget");
      int count = 0;
      u8 id;
      {
        u8 cameras[7];
        mm::mtl::FixStr<32> name;
        for (int i = 0; i < 7; i++) {
          u8 value = static_cast<u8>(Bdat::getValCheck(bdat, name.format("Camera%d", i + 1).c_str(), row, 1));
          if (!value) {
            break;
          }
          cameras[count] = value;
          count++;
        }
        if (count > 0) {
          id = count > 1 ? cameras[ml::mtRand(count)] : cameras[0];
        }
      }
      if (count > 0) {
        gf::GF_OBJ_HANDLE *handle = isTarget != 0 ? unknown128 : unknown118;
        if (handle != gf::unknown020) {
          mm::mtl::FixStr<32> name;
          name.format("btl_artsbl_cam%03d", id);
          mm::mtl::IntrusivePtr<fw::Camera> camera = gf::GimmickCamera::create(name.c_str(), handle);
          if (camera.get() != nullptr) {
            BattleGlobal::get()->DeleteUniteComboDirection();
            gf::GimmickCamera::unknown001(camera);
            BattleGlobal::get()->RegisterElementalComboCamera(camera, unknown128);
          }
        }
      }
      TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, 2, 0);
      ++unknown1084;
      break;
    }
    case 5:
      ElementalComboDirectionFinalize(intData, floatData);
      break;
    }
  }

  intData[0] = phase == 8;
  if (isAttack) {
    BattleGlobal::get()->UpdateAttackData(unknown10cc);
  }
  unknown107e = phase;
  if (isEndAction) {
    unknown10c4_0 = 0;
    unknown10c5_3 = 0;
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
  }
}

// Inferred role: gives back the extra mesh of the weapon of Homura after her special attack; original name unknown.
static inline void unknown061(BattleCharacter *character) {
  if ((character->unknown1080 & 0x30) == 0x10) {
    gf::GfGameManager::setHomuriWeaponExtraMesh(false, 10.0f * (1.0f / 30.0f));
    character->unknown1080 |= 0x10;
  }
}

// Inferred role: ends the special attack of a driver or a blade; original name unknown.
static inline void unknown062(BattleCharacter *character, bool isThird) {
  unknown061(character);
  if (!isThird && character->IsControlCharacterGroup()) {
    BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(5), 0, nullptr);
  }
  character->SetAction(BattleCharacter::ACTION_ID_IDLE, false, false, 0, 0.0f);
}

// Inferred role: action of the animation of a special arts for the driver, the blade or the third character; original name unknown.
static inline int unknown063(const ARTS_DATA &arts, bool isBlade, bool isThird) {
  if (!isBlade) {
    return arts.unknownb8_3.unknown24_0;
  }
  return isThird ? arts.unknownb8_3.unknown24_4 : arts.unknownb8_3.unknown24_2;
}

static inline int unknown063(const BattleCharacter *character, const ARTS_DATA &arts, bool isThird) {
  if (!character->IsBlade()) {
    return arts.unknownb8_3.unknown24_0;
  }
  return isThird ? arts.unknownb8_3.unknown24_4 : arts.unknownb8_3.unknown24_2;
}

// Inferred role: fills the parameter of the button challenge of a special arts; original name unknown.
static inline void unknown064(ButtonChallenge::BUTTON_CHALLENGE_PARAM &param, const BattleCharacter *character, const ARTS_DATA &arts, u16 id, u16 challenge) {
  param.unknown00_0 = id;
  param.unknown01_6 = challenge;
  param.unknown03_4 = ButtonChallenge::TYPE_DRIVER;
  param.unknown06_0 = arts.unknown03_0;
  param.unknown04_0 = character->unknown1107_4;
  param.unknown08 = CharacterManager::get()->SearchCharacter(character->unknown128);
  param.unknown0c = character->unknownf7d;
}

// Inferred role: button challenge of the special arts of the blade for its driver; original name unknown.
static inline void unknown065(int driverId, const ARTS_DATA &arts, int &id, int &challenge) {
  id = 0;
  challenge = 0;
  if (arts.unknown00_0 != 0) {
    switch (driverId) {
    case 2:
      challenge = arts.unknownb8_3.unknown1e_5;
      break;
    case 3:
      challenge = arts.unknownb8_3.unknown20_0;
      break;
    case 6:
      challenge = arts.unknownb8_3.unknown21_3;
      break;
    }
    if (challenge == 0) {
      challenge = arts.unknownb8_3.unknown1d_2;
    }
    if (challenge != 0) {
      id = arts.unknownb8_3.unknown1c_0;
    }
  }
}

void BattleCharacter::ActionSpAttack() {
  gf::GF_OBJ_HANDLE *handle = unknown118;
  int slot = SpAttackManager::get()->GetSpAttackSlot(handle);
  bool isThird = Utility::IsThirdCharacter(handle);
  bool isSeparate = unknown1080 & 1;
  int phase = unknown107e;
  bool isTransWeapon = false;

  switch (phase) {
  case 0: {
    unknown10fa = slot;
    unknown1106_0 = false;
    unknown10cc = unknown108c;
    bool isPermit = CheckPermitArts(unknown108c);
    const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
    ARTS_DATA arts;
    slotData.GetArtsData(arts);
    unknown10c9_4 = arts.unknown2e_7;
    SetIKData(arts);
    unknownf8e_2 = true;
    if (!ChainAttackManager::get()->IsProc(true)) {
      SetUpperCollisionPriority(700);
    }
    isSeparate = arts.unknownb8_3.unknown2b_3;
    if (isSeparate) {
      unknown1080 |= 1;
      if (arts.unknownb8_3.unknown2b_4) {
        unknown1080 |= 3;
      }
    }

    if (IsDriver()) {
      bool isNotify = arts.unknown03_5 == 0 || arts.unknown03_5 == 4;
      gf::GF_OBJ_HANDLE *target = SpAttackManager::get()->GetTargetHandle(unknown118);
      if (target == gf::unknown020) {
        if (isPermit) {
          target = DataManager::get()->unknown13298;
        }
        if (target == gf::unknown020) {
          target = unknown120;
        }
      }
      SetAttackTarget(target, isNotify);

      int id = 0;
      int challenge = 0;
      if (IsControlCharacter()) {
        ARTS_DATA driverArts;
        gf::GF_OBJ_HANDLE *driverHandle = unknown002(this)->unknown10;
        BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
        if (driver != nullptr && driver->GetCharacterParameterConst(true) != nullptr) {
          driver->GetSlotArtsData(driverArts, slot, false, -1);
        }
        unknown065(unknowncc8, driverArts, id, challenge);
      }

      if (isSeparate) {
        if (unknownf7c != ANIM_ID_C_BTIDLE) {
          SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
          unknown066(false, false);
        }
        if (challenge > 0) {
          unknown1084 = challenge | id << 16;
        } else {
          unknown1084 = 0;
        }
        unknown10c9_5 = unknownf92_2;
      } else {
        SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_0, 0, true, true);
        unknown066(true, true);
        if (!arts.unknown2d_6) {
          CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
        }
        if (challenge > 0) {
          ButtonChallenge::BUTTON_CHALLENGE_PARAM param;
          unknown064(param, this, arts, id, challenge);
          param.unknown0d = isPermit;
          unknown10c0 = BattleGlobal::get()->unknown5e8.Start(param);
        }
      }

      unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
      if (m_player && unknowncc8 == 1) {
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        if (parameter != nullptr) {
          const BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
          if (blade != nullptr && blade->unknowncc8 == 1003) {
            unknown1080 |= 8;
          }
        }
      }
      phase = isSeparate ? 2 : 7;
    } else {
      if (!isThird && !ChainAttackManager::get()->unknown19e4_2 && !CheckRandSatisfyEnhanceCondition(302, 0, 0.0f, nullptr)) {
        ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(unknown008(this, -1));
        palette->ResetArtsRecast(false);
        palette->unknown1d0.ResetRecast(false, false);
      }
      gf::GF_OBJ_HANDLE *target = SpAttackManager::get()->GetTargetHandle(unknown118);
      if (target == gf::unknown020) {
        if (isPermit) {
          target = DataManager::get()->unknown13298;
        }
        if (target == gf::unknown020) {
          gf::GF_OBJ_HANDLE *driverHandle = unknown002(this)->unknown10;
          const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
          target = driver->unknown128;
          if (target == gf::unknown020) {
            target = driver->unknown120;
          }
        }
      }
      SetAttackTarget(target, false);

      if (isSeparate) {
        if (isThird) {
          RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 0.0f, false);
          RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(0), 1.0f, 0.0f, false);
        } else {
          RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 4.0f / 30.0f, false);
        }
      } else {
        unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
        SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_2, 0, true, true);
        unknown066(true, true);
        DispBladeLine(true, 1.5f);
      }

      if (!isThird) {
        if (m_player) {
          u32 point = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_TRUST_UP), "Point", 6, 2));
          if (point != 0) {
            AddTrust(point, -1);
          }
        }
        if (m_player) {
          AchieveCondition(Utility::BTL_ACHIEVE_COND_BLADE_ARTS_SP, slotData.unknown00_0);
        }
      }
      unknown10c9_6 = false;
      phase = isSeparate ? 1 : 11;
    }

    if (!isSeparate) {
      InitializeArtsEffect(slotData, arts);
    }
    break;
  }
  case 1:
    if (!(unknownf2c[0] > 0.0f)) {
      WarpMirrorCopy();
      if (unknownf90_4) {
        unknownf90_4 = false;
        unknownf90_5 = true;
        WriteBackChrCollisionFlag();
      }
      SpAttackManager::get()->NotifyProgress(handle, static_cast<SpAttackManager::PROGRESS_ID>(0));
      phase = 2;
    }
    break;
  case 3: {
    const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
    ARTS_DATA arts;
    slotData.GetArtsData(arts);
    bool isBlade = IsBlade();
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, unknown063(arts, isBlade, isThird), 0, true, true);
    if (!isBlade) {
      unknown066(true, true);
    } else {
      if (!isThird) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 1.0f, 4.0f / 30.0f, false);
      }
      if (arts.unknownb8_3.unknown2b_4 == 0) {
        unknown066(false, false);
      } else {
        unknown066(true, true);
      }
      PlayArtsSE(arts.unknown1d_4);
      DispBladeLine(true, 1.5f);
      WarpMirrorCopy();
    }
    if (IsControlCharacter()) {
      int challenge = unknown1084 & 0xffff;
      if (challenge != 0) {
        ButtonChallenge::BUTTON_CHALLENGE_PARAM param;
        unknown064(param, this, arts, unknown1084 >> 16, challenge);
        param.unknown0d = BattleGlobal::get()->IsPermitArts(unknown10cc);
        unknown10c0 = BattleGlobal::get()->unknown5e8.Start(param);
      }
    }
    InitializeArtsEffect(slotData, arts);
    phase = 4;
    break;
  }
  case 4: {
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    isTransWeapon = arts.unknownb8_3.unknown2b_5;
    if (IsBlade()) {
      if (!arts.unknownb8_3.unknown2b_4 || (isThird && !(unknownf2c[0] > 0.0f))) {
        WarpMirrorCopy();
      }
    }
    if (!IsAnimationEnd()) {
      phase = 4;
      break;
    }
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, unknown063(this, arts, isThird), 1, true, true);
    if (IsBlade()) {
      if (arts.unknownb8_3.unknown2b_4) {
        unknown066(true, true);
      } else {
        unknown066(false, false);
      }
    } else {
      unknown066(true, true);
      if (!arts.unknown2d_6) {
        CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
      }
    }
    if (IsDriver()) {
      AddUseWeapon();
    }
    phase = 5;
    break;
  }
  case 5: {
    if (IsDriver()) {
      CheckAttackTiming(0, -1);
      if (unknown107c != ACTION_ID_SP_ATTACK) {
        return;
      }
    }
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    isTransWeapon = arts.unknownb8_3.unknown2b_5;
    bool isEnd = IsAnimationEnd();
    bool isBlade = IsBlade();
    if (!isEnd) {
      if (isBlade) {
        if (!arts.unknownb8_3.unknown2b_4 || (isThird && !(unknownf2c[0] > 0.0f))) {
          WarpMirrorCopy();
        }
      }
      phase = 5;
    } else {
      SetAnimation(ANIM_ID_C_DEATHBLOW, false, unknown063(arts, isBlade, isThird), 2, true, true);
      unknown066(true, true);
      if (IsBlade() && !isThird) {
        ResetRequestPermit();
      }
      if (IsDriver()) {
        SpAttackManager::get()->FinishUpdateAttackData(handle);
        if (arts.unknownb8_3.unknown2b_7 || !TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(20), 0, 0)) {
          Utility::SomebodyPraise(unknownf7d, true, false);
        }
        if (arts.unknown03_0 == 10 && !m_player) {
          ResetHate();
        }
      }
      phase = 6;
    }
    break;
  }
  case 6: {
    if (IsBlade()) {
      ARTS_DATA arts;
      GetSlotArtsData(arts, slot, false, -1);
      isTransWeapon = arts.unknownb8_3.unknown2b_5;
    }
    if (!IsAnimationEnd() && !unknownf91_1) {
      break;
    }
    ResetCollisionPriority();
    FinalizeArtsEffect(true);
    if (IsBlade()) {
      ARTS_DATA arts;
      GetSlotArtsData(arts, slot, false, -1);
      if (isThird) {
        RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 4.0f / 30.0f, false);
      } else {
        if (arts.unknownb8_3.unknown2b_6) {
          SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
          RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 4.0f / 30.0f, false);
          unknown1098 = 0.0f;
          phase = 15;
          break;
        }
        if (!unknownf90_4) {
          unknownf90_4 = true;
          unknownf90_5 = true;
          WriteBackChrCollisionFlag();
        }
      }
      if (unknownf95_0) {
        DispBladeLine(false, 1.0f);
      }
    }
    unknown10c4_0 = 0;
    unknown10c5_3 = 0;
    unknown062(this, isThird);
    return;
  }
  case 7: {
    bool isAttack = CheckAttackTiming(0, 7);
    if (unknown107c != ACTION_ID_SP_ATTACK) {
      return;
    }
    if (isAttack) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(15), 1.0f, 3.0f * (1.0f / 30.0f), false);
    }
    if (!IsAnimationEnd()) {
      phase = 7;
      break;
    }
    unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_0, 1, true, true);
    unknown066(true, true);
    gf::SCOM_EXEC_MOUNT::create(handle, static_cast<gf::OPTMNT>(3));
    SpAttackManager::get()->NotifyProgress(handle, static_cast<SpAttackManager::PROGRESS_ID>(2));
    phase = 8;
    break;
  }
  case 9: {
    unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_0, 2, true, true);
    unknown066(true, true);
    BattleGlobal::get()->unknown5e8.ProgressSeparately();
    if (!arts.unknown2d_6) {
      CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
    }
    phase = 10;
    break;
  }
  case 10: {
    bool isAttack = CheckAttackTiming(8, 15);
    if (unknown107c != ACTION_ID_SP_ATTACK) {
      return;
    }
    if (isAttack) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(15), 1.0f, 3.0f * (1.0f / 30.0f), false);
    }
    if (!IsAnimationEnd() && !unknownf91_1) {
      phase = 10;
      break;
    }
    unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    FinalizeArtsEffect(true);
    ResetCollisionPriority();
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    ResetRequestPermit();
    if (arts.unknownb8_3.unknown2b_7 || !TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(20), 0, 0)) {
      Utility::SomebodyPraise(unknownf7d, true, false);
    }
    if (arts.unknown03_0 == 10 && !m_player) {
      ResetHate();
    }
    unknown062(this, isThird);
    return;
  }
  case 12: {
    unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_2, 1, true, true);
    unknown066(true, true);
    PlayArtsSE(arts.unknown1d_4);
    BattleGlobal::get()->unknown5e8.ProgressSeparately();
    if (!arts.unknown2d_6) {
      CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
    }
    phase = 13;
    break;
  }
  case 13: {
    bool isAttack = CheckAttackTiming(0, -1);
    if (unknown107c != ACTION_ID_SP_ATTACK) {
      return;
    }
    if (isAttack && !unknown10c9_4 && !unknown10c9_6) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(15), 1.0f, 3.0f * (1.0f / 30.0f), false);
    }
    if (!IsAnimationEnd()) {
      phase = 13;
      break;
    }
    unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    SetAnimation(ANIM_ID_C_DEATHBLOW, false, arts.unknownb8_3.unknown24_2, 2, true, true);
    unknown066(true, true);
    gf::SCOM_EXEC_MOUNT::create(handle, static_cast<gf::OPTMNT>(1));
    SpAttackManager::get()->NotifyProgress(handle, static_cast<SpAttackManager::PROGRESS_ID>(3));
    FinalizeArtsEffect(false);
    phase = 14;
    break;
  }
  case 14: {
    if (!IsAnimationEnd() && !unknownf91_1) {
      phase = 14;
      break;
    }
    ResetCollisionPriority();
    if (unknownf95_0) {
      DispBladeLine(false, 1.0f);
    }
    ARTS_DATA arts;
    GetSlotArtsData(arts, slot, false, -1);
    if (arts.unknownb8_3.unknown2b_6) {
      SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 0.0f, 4.0f / 30.0f, false);
      unknown1098 = 0.0f;
      phase = 15;
      break;
    }
    unknown10c4_0 = 0;
    unknown10c5_3 = 0;
    unknown061(this);
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  case 15:
    unknown1098 += GetDt(true, true);
    if (isWarpWait(unknown1098, unknownf2c[0])) {
      phase = 15;
      break;
    }
    SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
    SetPosition(unknownfa0, true);
    {
      const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(unknown002(this)->unknown10);
      if (driver != nullptr) {
        mm::Vec3 direction;
        if (Misc::CalcDirectionXZ(unknown10, driver->unknown10, direction)) {
          SetWarpPostureByDir(direction);
        }
      }
    }
    phase = 16;
    break;
  case 16: {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    if (comAsm != nullptr) {
      const char *state = GetAnimationStateName(static_cast<ANIM_ID>(26), 0, 0);
      if (comAsm->setState(state, gf::ANIM_LAYER_UNKNOWN_0)) {
        SetAnimationCallback(static_cast<ANIM_ID>(26), 0, 0, state);
      }
    }
    unknown066(false, false);
    RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(6), 1.0f, 4.0f / 30.0f, false);
    phase = 17;
    break;
  }
  case 17: {
    if (!IsAnimationEnd() && !unknownf91_1) {
      phase = 17;
      break;
    }
    unknown061(this);
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  }

  if (!isSeparate || IsDriver()) {
    const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
    ARTS_DATA arts;
    slotData.GetArtsData(arts);
    ArtsGravityProc(arts, unknowncb4);
  }

  if (isSeparate && (unknown1080 & 2) != 0) {
    if (!unknownf90_4) {
      const f32 time = unknownf2c[0];
      if (phase >= 4 && time > 0.0f) {
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        if (parameter != nullptr) {
          BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
          if (driver != nullptr) {
            const CharacterParameter *driverParameter = driver->GetCharacterParameterConst(true);
            if (driverParameter != nullptr) {
              fw::PrimCapsule capsule;
              mm::Vec3 position = unknownf8d_5 ? unknown20 : unknown10;
              mm::Vec3 top = position;
              top.y += parameter->unknown30;
              capsule.setup(position, top, parameter->unknown2c);
              fw::PrimCapsule driverCapsule;
              mm::Vec3 driverPosition = driver->unknown10;
              mm::Vec3 driverTop = driverPosition;
              driverTop.y += driverParameter->unknown30;
              driverCapsule.setup(driverPosition, driverTop, driverParameter->unknown2c);
              bool isHit = capsule.isCollide(driverCapsule);
              if (!isHit) {
                if (isThird) {
                  isHit = true;
                  const BattleCharacter *third = CharacterManager::get()->GetCharacterConst(driverParameter->unknown10);
                  if (third != nullptr) {
                    const CharacterParameter *thirdParameter = third->GetCharacterParameterConst(true);
                    if (thirdParameter != nullptr) {
                      mm::Vec3 thirdPosition = third->unknown10;
                      mm::Vec3 thirdTop = thirdPosition;
                      thirdTop.y += thirdParameter->unknown30;
                      fw::PrimCapsule thirdCapsule;
                      thirdCapsule.setup(thirdPosition, thirdTop, thirdParameter->unknown2c);
                      isHit = capsule.isCollide(thirdCapsule);
                    }
                  }
                }
                if (!isHit && !unknownf90_4) {
                  unknownf90_4 = true;
                  unknownf90_5 = true;
                  WriteBackChrCollisionFlag();
                }
              }
            }
          }
        }
      }
    }
    if (!isThird && isTransWeapon && unknownf92_2) {
      if (!unknown10c9_5) {
        if (unknownf2c[6] > 0.0f) {
          unknown10c9_5 = true;
        }
      } else if (!(unknownf2c[6] > 0.0f)) {
        gf::SCOM_EXEC_MOUNT::create(handle, static_cast<gf::OPTMNT>(IsBlade() ? 1 : 3));
        unknown10c9_5 = false;
      }
    }
  }

  if ((unknown1080 & 8) != 0) {
    if ((unknown1080 & 0x10) == 0) {
      int action = unknowncb4;
      f32 frame;
      if (action > BtlSystemBalanceAccess::get()->unknown61 || (action == BtlSystemBalanceAccess::get()->unknown61 && (frame = GetAnimationFrame()) >= BtlSystemBalanceAccess::get()->unknown62)) {
        gf::GfGameManager::setHomuriWeaponExtraMesh(true, 10.0f * (1.0f / 30.0f));
        unknown1080 |= 0x10;
      }
    } else if ((unknown1080 & 0x20) == 0) {
      int action = unknowncb4;
      if (action > BtlSystemBalanceAccess::get()->unknown63 || (action == BtlSystemBalanceAccess::get()->unknown63 && GetAnimationFrame() >= BtlSystemBalanceAccess::get()->unknown64)) {
        gf::GfGameManager::setHomuriWeaponExtraMesh(false, 10.0f * (1.0f / 30.0f));
        unknown1080 |= 0x20;
      }
    }
  }
  unknown107e = phase;
}

void BattleCharacter::ActionDead() {
  if (IsBlade() && unknowncc8 == 1003 && !BattleGlobal::get()->unknown65de_10) {
    if (!BladeChangeManager::get()->IsRegister(unknown118)) {
      gf::GF_OBJ_HANDLE *driver = unknown002(this)->unknown10;
      int type = unknown018();
      BladeChangeManager::get()->StartBladeChange(driver, unknown118, type, 5, false);
    }
    return;
  }

  int downType = unknown1080;
  unknownf82 = 0;

  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 1:
    if (IsAnimationEnd()) {
      phase = 100;
    }
    break;
  case 0: {
    if (downType == 0) {
      phase = 1;
      if (SetAnimation(ANIM_ID_C_DEAD, true, 0, 0, true, true) == 1) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
        phase = 100;
      }
      break;
    }
    unknownf8f_7 = false;
    if (downType == 3) {
      if (SetAnimation(ANIM_ID_C_DOWNPOSE, true, 0, 0, true, true) == 1) {
        SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
      }
      phase = 100;
      break;
    }
    mm::Vec3 direction = unknown50;
    direction.x = -direction.x;
    direction.y = -direction.y;
    direction.z = -direction.z;
    if (downType == 1) {
      SetBlow(direction, 0.09f, 4.5f, -1.0f);
    } else {
      SetBlow(direction, 0.09f, 1.5f, -1.0f);
    }
    unknown108c = 7 << 16;
  }
  case 2: {
    s16 current = unknown107e;
    unknown107e = unknown1084;
    ActionDown();
    s16 down = unknown107e;
    unknown107e = current;
    unknown1084 = down;
    phase = 100;
    if (down != 0 && down != 101) {
      unknown1098 += GetDt(true, true);
      if (unknown1098 >= 1.5f) {
        unknownf93_4 = true;
      }
      phase = 2;
    }
    break;
  }
  case 100:
    CreateDeadEffect();
    phase = 101;
    break;
  case 101:
    if (!BattleGlobal::get()->IsGameOver()) {
      if (IsDead(1)) {
        unknownf93_4 = true;
        if (m_player && !BattleGlobal::get()->unknown65de_0) {
          DIRECT_DAMAGE_DATA data;
          data.unknown00 = nullptr;
          data.unknown11 = 0;
          data.unknown12 = 0;
          data.unknown08 = 8;
          data.unknown0c = 1;
          data.unknown10 = 1;
          NotifyDirectDamage(data);
        }
      } else {
        if (IsPlayAnimation(ANIM_ID_C_BTIDLE, 0, 0)) {
          SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
          return;
        }
        unknownd0.z = 0.0f;
        unknownd0.x = 0.0f;
        SetAnimation(ANIM_ID_C_RISE, true, 0, 0, true, true);
        DeleteEffect(0, 0);
        phase = 102;
      }
    }
    break;
  case 102:
    if (!IsAnimationEnd() && !unknownf91_1) {
      if (!IsEnableCancelReaction() || unknownf8d_3) {
        break;
      }
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm == nullptr || !comAsm->execCmd("C_btidle", gf::ANIM_LAYER_UNKNOWN_0)) {
        break;
      }
      SetAnimationCallback(ANIM_ID_C_BTIDLE, 0, 0, "C_btidle");
    }
    if (unknownf8d_3) {
      unknownf8e_4 = true;
      phase = 104;
      break;
    }
  case 103:
    unknownf8f_7 = unknownf90_0;
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }
  unknown107e = phase;
}

void BattleCharacter::BeforeUpdate(const fw::UpdateInfo &updateInfo) {
  if (unknownf93_3) {
    if (IsDead(0)) {
      unknownf93_3 = false;
    } else {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (parameter != nullptr && !IsNoDamage(false) && !IsInvalidDead(false)) {
        u32 limit = 0;
        if (parameter->unknown5a4 != 0) {
          f32 maxHp = parameter->GetMaxHP();
          f32 rate = static_cast<f32>(parameter->unknown5a4) * 0.01f;
          limit = static_cast<u32>(maxHp * rate);
        }
        if (limit == 0) {
          gf::GfObjUtil::setInvincible(unknown118, false, true);
          gf::GfObjUtil::setLimitHP(unknown118, 0);
          gf::MsgObjectDamage message(parameter->GetMaxHP(), 1);
          gf::GfObj *obj = gf::GfObjUtil::getObj(unknown118);
          obj->sendMessage(obj, message);
        }
      }
    }
  }

  if (!BattleGlobal::get()->unknown65e2_0) {
    unknowncc0 = updateInfo.unknown04;
  } else {
    unknowncc0 = 0.0f;
  }
  SetupPosDir();
  unknown80 = mm::Vec3::zero;
  unknownf8c_4 = false;
  if (unknownf91_1) {
    gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
    f32 time = comAsm != nullptr ? comAsm->getLocalTime(gf::ANIM_LAYER_UNKNOWN_0) : 0.0f;
    if (!(time >= unknowncbc)) {
      if (unknownf80 != 255) {
        unknownf80++;
      }
      unknownf91_2 = true;
    } else {
      unknownf91_2 = false;
    }
    unknowncbc = time;
  }

  if (m_player) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && !parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020) {
      const GROUP_DATA *group = DataManager::get()->unknown10758 + parameter->unknown1c;
      int bladeSet;
      {
        gf::DataParamAcc acc(unknown118);
        bladeSet = acc.getBladeSet(false);
      }
      bool isFirstDriver = unknowncc8 == 1;
      int num = isFirstDriver ? 4 : 3;
      int type = BattleGlobal::get()->unknown65dc;
      for (int i = 0; i < num; i++) {
        if (i == bladeSet) {
          continue;
        }
        if (isFirstDriver && ((bladeSet == 3 && i == type) || (bladeSet == type && i == 3))) {
          continue;
        }
        if (ChainAttackManager::get()->IsStopTime()) {
          continue;
        }
        bool isEnd = group->GetBladeDataConst(i).IsCoolTimeEnd();
        const_cast<ARTS_PALETTE_DATA *>(parameter->GetArtsPaletteDataConst(i))->AddArtsRecast(isEnd ? 1.0f : -1.0f, true, -1);
      }
    }
  }

  if (!BattleGlobal::get()->unknown65de_0) {
    return;
  }
  unknownf8d_1 = true;
  if (unknownf8d_2 && !unknownf8d_3) {
    unknownf8d_2 = false;
  }
  if (IsDead(0)) {
    return;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  int stage = GetKizunaStage(nullptr);
  bool isMax = stage == KIZUNA_STAGE_MAX;
  if (!isMax) {
    unknownf92_6 = false;
  }

  if (m_battle) {
    bool isProc = ChainAttackManager::get()->IsProc(true);
    if (IsBlade()) {
      if (stage == 0) {
        if (parameter != nullptr) {
          const_cast<ARTS_PALETTE_DATA *>(parameter->GetArtsPaletteDataConst(-1))->ResetAllRecast();
        }
      } else {
        ARTS_SLOT_DATA &spSlot = const_cast<ARTS_SLOT_DATA &>(GetArtsSlotData(SP_ATTACK_SLOT, false, -1));
        bool isReset = true;
        if (IsEnableRecastSpAttack()) {
          if (!parameter->unknown5df_6) {
            const ARTS_SLOT_DATA &slot = GetArtsSlotData(2, false, -1);
            if (slot.unknown00_0 != 0 && slot.unknown04 >= 1.0f) {
              gf::GF_OBJ_HANDLE *handle = parameter->unknown10;
              if (handle != gf::unknown020) {
                const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(handle);
                if (driver != nullptr) {
                  if (((1 << driver->unknown107c) & ((1 << ACTION_ID_IDLE) | (1 << ACTION_ID_MOVE) | (1 << ACTION_ID_ATTACK))) != 0) {
                    mm::Vec3 position;
                    Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION);
                    f32 rate = 1.0f;
                    if (IsControlCharacterGroup()) {
                      f32 range = spSlot.unknown04 <= 0.0f ? BtlSystemBalanceAccess::get()->unknown54 : BtlSystemBalanceAccess::get()->unknown58;
                      rate = (position - unknown10).unknown007() <= range ? 1.0f : -1.0f;
                    }
                    spSlot.AddRecast(rate * GetSyncCount(true), false);
                  }
                  isReset = false;
                }
              }
            }
          } else if (unknown107c == ACTION_ID_MOVE || unknown107c == ACTION_ID_IDLE) {
            AddSlotRecast(SLOT_ALL, GetSyncCount(true) * (1.0f / 519.0f), true);
          }
        }
        if (isReset && spSlot.unknown00_0 != 0) {
          spSlot.ResetRecast(false, false);
        }
        if (!isProc && (unknown107c == ACTION_ID_MOVE || unknown107c == ACTION_ID_IDLE)) {
          for (int i = 0; i < 3; i++) {
            const_cast<ARTS_SLOT_DATA &>(GetSupportSlotData(i)).AddRecast(GetSyncCount(true), false);
          }
        }
      }
    } else if (!isProc) {
      if (!m_player) {
        AddRecast(GetSyncCount(true), false, unknown10fa);
      } else if (parameter != nullptr) {
        int partyId = parameter->unknown1c;
        if (DataManager::get()->IsPouchBuffTiming(partyId)) {
          f32 recast = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_4, partyId);
          if (recast != 0.0f) {
            AddRecast(recast, false, -1);
          }
          f32 driverRecast = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_9, partyId);
          if (driverRecast != 0.0f) {
            BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
            if (driver != nullptr) {
              driver->AddRecast(driverRecast, false, -1);
            }
          }
        }
      }
    }
  }

  if (parameter != nullptr) {
    bool isDriver = m_player && !IsBlade();
    int paletteNum = parameter->GetArtsPaletteNum();
    for (int i = 0; i < paletteNum; i++) {
      ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(parameter->GetArtsPaletteDataConst(i));
      for (int j = 0; j < 16; j++) {
        ARTS_SLOT_DATA *slot = palette->unknown001(j, false);
        if (slot->unknown00_0 != 0) {
          slot->unknown02_5 = slot->unknown02_2 + isMax;
        }
      }
      if (isDriver) {
        for (int j = 0; j < 3; j++) {
          ARTS_SLOT_DATA *slot = palette->unknown001(j, true);
          if (slot->unknown00_0 != 0) {
            slot->unknown02_5 = slot->unknown02_2 + isMax;
          }
        }
      }
    }
  }
}

void BattleCharacter::AIUpdate() {
  ACTION_ID action = static_cast<ACTION_ID>(unknown107c);
  if (CheckForceExit(action) || unknownf8d_3) {
    return;
  }

  bool isChain = ChainAttackManager::get()->IsProc(false);
  if (isChain) {
    unknown11e2_4 = 3;
    if (IsControlCharacter() && ChainAttackManager::get()->IsSelectAction()) {
      int slot = -1;
      if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_7)) {
        slot = 0;
      } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_8)) {
        slot = 1;
      } else if (IsInputButton(gf::pc::INPUT_ID_UNKNOWN_9)) {
        slot = 2;
      }
      if (slot >= 0) {
        int bladeSet = gf::GfMenuReference::getBladeSetIDFromParty(unknown002(this)->unknown1c, slot);
        if (bladeSet >= 0) {
          unknown11e2_4 = bladeSet;
        }
      }
      if (unknowncc8 == 1) {
        int bladeSet;
        {
          gf::DataParamAcc acc(unknown118);
          bladeSet = acc.getBladeSet(false);
        }
        BattleGlobal *global = BattleGlobal::get();
        if ((bladeSet == 4 || global->unknown65df_4) && unknown11e2_4 != global->unknown65dc) {
          unknown11e2_4 = 3;
        }
      }
    }
  }

  f32 dt = GetDt(true, true);
  unknown1190 -= dt;
  unknown1198 -= dt;
  unknown11cc -= dt;
  unknown11a4 -= dt;
  if (!BattleGlobal::get()->unknown65de_0 || IsControlCharacter() || BattleGlobal::get()->unknown65e1_5 || isChain || BladeArtsManager::get()->IsRegister(unknown118) ||
      SpAttackManager::get()->IsRegister(unknown118) || unknownf8d_3 || IsDead(0) || unknownf8e_5) {
    unknown11d0 = 0.0f;
  } else if (!BladeChangeManager::get()->IsRegister(unknown118)) {
    ACTION_ID current = static_cast<ACTION_ID>(unknown107c);
    if (current == ACTION_ID_UNKNOWN_2 || current == ACTION_ID_PUT_AWAY_WEAPON) {
      unknown11d0 = 0.0f;
    } else {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      if (IsBlade()) {
        int partyId = GetCharacterParameterConst(true)->unknown1c;
        if (partyId >= 0 && DataManager::get()->unknown10758[partyId].unknown105_5 && DataManager::get()->unknown10758[partyId].unknown105_0) {
          unknown11d0 = 0.0f;
        } else if (unknown10a0 >= 0) {
          unknown11d0 = 0.0f;
        } else if ((current == ACTION_ID_MOVE || current == ACTION_ID_IDLE) && !parameter->IsBuff(14) && !parameter->IsBuff(12) && GetKizunaStage(nullptr) != 0) {
          unknown11d0 += dt;
        }
      } else if (current == ACTION_ID_ATTACK || current == ACTION_ID_ARTS) {
        unknown11d0 = 0.0f;
      } else if ((current == ACTION_ID_IDLE || (current == ACTION_ID_MOVE && unknownf86 <= 152)) && unknown107c != ACTION_ID_RESCUE && !IsMoveHealPot() && !IsRescue() && !parameter->IsBuff(13)) {
        unknown11d0 += dt;
      }
    }
  }

  if (unknown1178 == AI_STATE_ACTIVE) {
    if ((unknown1180 & 8) != 0 || unknownf89 != 0) {
      unknown11dc = mm::min<int>(unknown11dc + static_cast<int>(dt * 4096.0f), BtlSystemBalanceAccess::get()->unknown9c << 12);
    } else {
      unknown11dc = 0;
    }
  }

  if (!unknown11e3_4) {
    if (BattleGlobal::get()->unknown65de_0 && unknownf8d_1) {
      const BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown120);
      if (target != nullptr && target->IsPlayer() != IsPlayer()) {
        unknown11e3_3 = true;
        unknown11e3_4 = true;
      }
    }
  } else if (!BattleGlobal::get()->unknown65de_0) {
    unknown11e3_3 = false;
    unknown11e3_4 = false;
  }

  if (IsBlade()) {
    for (f32 &timer : unknown11a8) {
      if (timer <= 0.0f) {
        continue;
      }
      timer = fmaxf(timer - dt, 0.0f);
    }
    if (unknown119c != 0.0f) {
      f32 time = unknown119c;
      if (time < 0.0f) {
        time += dt;
        if (time > 0.0f) {
          time = 0.0f;
        }
      } else {
        time -= dt;
        if (time < 0.0f) {
          time = 0.0f;
        }
      }
      unknown119c = time;
    }
  } else if (IsDriver()) {
    SetBladeSupportCondition(7);
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter->unknown5df_7 && !parameter->IsBuff(14)) {
      SetBladeSupportCondition(6);
    }
  }

  bool isControl = IsControlCharacter();
  bool isDead = IsDead(0);
  if (!isControl && isDead) {
    return;
  }
  if (AI_Exit(action)) {
    unknown11d4 = 0.0f;
    return;
  }
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return;
  }
  if (unknownf8e_5 || (!BattleGlobal::get()->unknown65de_0 && unknownf8d_1) || unknownf8f_1 || unknownf8e_7 || IsOnSlide() || unknown107c == ACTION_ID_PUT_AWAY_WEAPON) {
    return;
  }
  if (!IsControlCharacter()) {
    if (AI_Warp(action)) {
      return;
    }
  } else {
    if (CheckRequestPermit() || AI_Order(action) || AI_ChainAttack(action)) {
      return;
    }
    LeverReduceProc();
  }
  if (IsBanOperate()) {
    if (IsControlCharacter()) {
      static const gf::pc::InputID paletteInputs[] = {gf::pc::INPUT_ID_UNKNOWN_7,
                                                      gf::pc::INPUT_ID_UNKNOWN_8,
                                                      gf::pc::INPUT_ID_UNKNOWN_9,
                                                      gf::pc::INPUT_ID_UNKNOWN_16,
                                                      gf::pc::INPUT_ID_UNKNOWN_10,
                                                      gf::pc::INPUT_ID_UNKNOWN_11,
                                                      gf::pc::INPUT_ID_UNKNOWN_12};
      static const gf::pc::InputID inputs[] = {gf::pc::INPUT_ID_UNKNOWN_20, gf::pc::INPUT_ID_UNKNOWN_17, gf::pc::INPUT_ID_UNKNOWN_14, gf::pc::INPUT_ID_UNKNOWN_15};
      auto isInput = [this](gf::pc::InputID input) { return IsInputButtonDirect(input); };
      if ((UIManager::get()->unknown45_0 && std::any_of(std::begin(paletteInputs), std::end(paletteInputs), isInput)) || std::any_of(std::begin(inputs), std::end(inputs), isInput)) {
        BattleGlobal::get()->PlayErrorSE();
      }
    }
    return;
  }
  if (isDead) {
    return;
  }

  if (unknown1178 != 0) {
    unknown117c += GetSyncCount(true);
  }
  gf::GF_OBJ_HANDLE *handle = unknown118;
  if (!isChain && !BladeArtsManager::get()->IsRegister(handle) && !SpAttackManager::get()->IsRegister(handle) && !(IsBlade() && BladeChangeManager::get()->IsRegister(handle))) {
    if (isControl) {
      if (AI_Rescue(action, -1) || AI_BladeChange(action, -1) || AI_SpAttack(action, false, true) || AI_Arts(action, -1) || AI_Attack(action, true)) {
        return;
      }
    } else if (IsProcAI(false)) {
      if (AI_KizunaMax(action)) {
        return;
      }
      if (m_player && (AI_Rescue(action, -1) || AI_PickupHealPot(action) || AI_BladeChange(action, -1))) {
        return;
      }
      if (AI_SpAttack(action, false, true) || AI_Attack(action, true) || AI_Support(action)) {
        return;
      }
    }
  }
  AI_Move(action, true, nullptr);
}

void BattleCharacter::AfterUpdate() {
  if (unknownf8e_4) {
    SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
    SetBattleFace(false, 0.2f);
  }
  ReflectAnimationSpeed();

  if (m_player) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && !parameter->m_invalidTarget && parameter->unknown10 != gf::unknown020 && unknowncc8 == 1) {
      int bladeSet;
      {
        gf::DataParamAcc acc(unknown118);
        bladeSet = acc.getBladeSet(false);
      }
      bool isEnable = Utility::IsEnableKakusei(unknownf7d);
      bool isKakusei = BattleGlobal::get()->unknown65df_4 || bladeSet == 4;
      f32 rate;
      if (!isKakusei || unknownf77_1 != 3 || unknowncd0 <= 0.0f) {
        rate = 0.0f;
      } else {
        rate = unknowncd0 / BtlSystemBalanceAccess::get()->unknownb0;
      }
      UIManager::get()->SetKakuseiData(isEnable, isKakusei, rate);
    }
  }

  if (unknownf93_6 || unknowncc0 * unknownf58 <= 0.000001f) {
    return;
  }
  bool isForce = ExternalForceProc();
  bool isModify = ModifyMoveData();
  unknownf90_2 = isModify;
  if (isModify) {
    unknownd0.y = 0.0f;
    unknowne4 = 1.0f;
  }
  unknownf90_6 = !isModify && !unknownf8f_7 && unknownf90_7 && !(unknownf8f_3 && unknownf90_3) && (isForce || (!(unknownf8e_3 || unknownd0.y > 0.0f) && unknownf90_1));
  AimIKProc();
  unknownfc = unknown10.y + unknownb0.y;
  unknown100 = Misc::CalcLengthXZ(unknownb0);
  unknown40 = unknown10;

  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->m_invalidTarget) {
    int stage = GetKizunaStage(nullptr);
    int trigger = 52;
    int saved = unknownf8b_3;
    if (saved <= 6 && stage != saved) {
      if (IsControlCharacterGroup()) {
        int se;
        if (stage == 6) {
          se = 32;
          trigger = 34;
        } else if (stage == 0) {
          se = 33;
          trigger = 35;
        } else if (stage > saved) {
          se = 34;
          trigger = 32;
        } else {
          se = 35;
          trigger = 33;
        }
        PlaySE(BTL_SE_HIT, se, nullptr, true);
      }
      if (stage != 6) {
        unknownf94_5 = false;
      }
    }
    unknownf8b_3 = stage;

    const CharacterParameter *own = GetCharacterParameterConst(true);
    if (own != nullptr) {
      const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(own->unknown10);
      if (driver != nullptr) {
        const CharacterParameter *driverParameter = driver->GetCharacterParameterConst(true);
        if (driverParameter != nullptr && driverParameter->unknown5df_4 && !driverParameter->unknown5df_5) {
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(29), 0, 0);
          driverParameter->unknown5df_5 = true;
        }
      }
      int voice = 52;
      if ((unknowncc8 == gf::BLADE_HOMURA || unknowncc8 == gf::BLADE_HIKARI) && !unknownf94_5) {
        voice = Utility::IsEnableKakusei(driver->unknownf7d) ? 41 : 52;
      }
      int id = voice > 51 ? trigger : voice;
      if (id <= 51) {
        if (TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(id), 0, 0) && id == 41) {
          unknownf94_5 = true;
        }
      }
    }

    if (unknownf5c != 0) {
      if (IsCustomVoice(2)) {
        const CharacterParameter *blade = GetCharacterParameterConst(true);
        if (blade != nullptr && !blade->unknown5df_6) {
          const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(blade->unknown10);
          if (driver != nullptr && driver->unknown180.IsFullElementalValue(-1)) {
            PlayCustomVoice(2);
          }
        }
      }
      if (IsCustomVoice(8)) {
        const CUSTOM_VOICE_DATA *data = GetCustomVoiceData(8, nullptr);
        if (data != nullptr) {
          mm::mtl::FixedVector<u8, 90> list;
          if (Utility::GetCharacterList(list, unknown118, static_cast<Utility::CHECK_CHR_NUM_MODE>(0), 0xb) >= data->unknown01) {
            PlayCustomVoice(8);
          }
        }
      }
      if (m_player && IsCustomVoice(15) && DataManager::get()->GetPartyGauge() >= 100) {
        mm::mtl::FixedVector<u8, 90> list;
        Utility::GetCharacterList(list, unknown118, static_cast<Utility::CHECK_CHR_NUM_MODE>(1), 0x19);
        CharacterManager *manager = CharacterManager::get();
        for (u8 id : list) {
          if (manager->GetCharacterConst(id)->IsDead(0)) {
            PlayCustomVoice(15);
            break;
          }
        }
      }
      if (IsCustomVoice(16)) {
        const CharacterParameter *blade = GetCharacterParameterConst(true);
        if (blade != nullptr) {
          const ARTS_SLOT_DATA *slot = &blade->GetArtsPaletteDataConst(-1)->GetSlotDataConst(2, false);
          if (slot->unknown00_0 != 0 && slot->unknown04 >= 1.0f) {
            PlayCustomVoice(16);
          }
        }
      }
    }
  }

  DelayVoiceProc();
  UpdateInvincible();

  if (unknown170 != nullptr && (unknown170->unknown10 & 2)) {
    mm::Vec3 position;
    if (!unknownf8c_4) {
      position = unknown60 * 3.0f;
      position += unknown10;
      position.y = GetPosLandHeight(position, 3.5f, -1.0f);
    } else {
      position = unknown80;
    }
    unknown170->setBeginPos(unknown10);
    unknown170->setEndPos(position);
    unknownf8c_5 = false;
  }

  gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
  unknownf91_1 = comAsm != nullptr && comAsm->isLoop(static_cast<gf::AnimLayer>(0));

  gf::GfComCollider *collider = GetObject()->getComponent<gf::GfComCollider>();
  fw::ColiObject *coli = collider->unknown001();
  if (coli != nullptr) {
    if (IsSlide(false)) {
      coli->setState(static_cast<fw::ColiState>(3));
    } else {
      coli->clearState(static_cast<fw::ColiState>(3));
    }
  }
}

bool BattleCharacter::ExternalForceProc() {
  if (!IsDisp() || unknownf8d_5) {
    return false;
  }

  mm::Vec3 force = unknownd0;
  mm::Vec3 move = mm::Vec3::zero;
  if (Misc::CalcLengthXZ(force) > 0.0f) {
    f32 count = GetSyncCount(true);
    int num = static_cast<int>(count);
    f32 fraction = count - num;
    f32 rate;
    if (unknownf90_1 && !(force.y > 0.0f)) {
      rate = 0.8f;
    } else {
      rate = unknownf8f_7 ? 0.87f : 0.98f;
    }
    for (int i = 0; i < num; i++) {
      move.x += force.x;
      move.z += force.z;
      force.x *= rate;
      force.z *= rate;
    }
    if (fraction > 0.000001f) {
      move.x += fraction * force.x;
      move.z += fraction * force.z;
      f32 lastRate = 1.0f - fraction * (1.0f - rate);
      force.x *= lastRate;
      force.z *= lastRate;
    }
    if (unknownf91_0) {
      f32 damping = powf(0.98f, fraction);
      force.x *= damping;
      force.z *= damping;
    }
    fw::ColiObject *coli = GetObject()->getComponent<gf::GfComCollider>()->unknown001();
    if (coli != nullptr && coli->isContactWall()) {
      force.x *= 0.85f;
      force.z *= 0.85f;
    }
    if (Misc::CalcLengthXZ(force) <= 0.0001f) {
      force.z = 0.0f;
      force.x = 0.0f;
    }
  }

  f32 vertical = 0.0f;
  if (unknownf90_7 && !unknownf8f_7 && !unknownf91_6 && !(unknownf91_7 && unknownf92_1) && !(IsBlade() && BladeChangeManager::get()->IsRegister(unknown118)) && !(force.y == 0.0f && unknownf90_1)) {
    f32 dt = GetDt(true, true);
    f32 gravity = unknowne4;
    move.y += gravity * (-9.80665f * 0.5f) * dt * dt + force.y * dt;
    vertical = force.y + gravity * -9.80665f * dt;
  }
  force.y = vertical;

  bool isUnder = false;
  if (!move.unknown003()) {
    mm::Vec3 position(unknown10.x + move.x, unknown10.y + move.y, unknown10.z);
    position.z += move.z;
    f32 radius = fmaxf(Misc::CalcLengthXZ(move), 0.5f);
    f32 height = GetPosLandHeight(position, radius, -1.0f);
    isUnder = position.y < height;
  }
  unknownb0 += move;
  unknownd0 = force;
  return isUnder;
}

void BattleCharacter::ActionBladeChange() {
  int phase = unknown107e;
  if (phase == 0) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->m_invalidTarget) {
      phase = unknown108c == 0 ? 7 : 9;
    } else {
      phase = 1;
    }
  }

  int isCheer = 0;
  switch (phase) {
  case 1:
  case 2: {
    if (!ChainAttackManager::get()->IsProc(true)) {
      SetAnimation(static_cast<ANIM_ID>(23), true, 0, 0, true, true);
      unknown066(false, false);
    } else {
      const CharacterParameter *parameter = GetCharacterParameterConst(true);
      mm::Vec3 position;
      Misc::GetObjectTransform(parameter->unknown10, position, Misc::TRANS_TYPE_POSITION);
      mm::Vec3 direction;
      Misc::CalcDirectionXZ(unknown10, position, direction);
      TurnDirection(direction, false, true);
      SetAnimation(static_cast<ANIM_ID>(19), false, 0, 0, true, true);
      unknown066(false, false);
      PlaySE(BTL_SE_HIT, 72, nullptr, false);
    }
    GetCharacterParameter(true)->unknown5df_3 = false;
    int index = BladeChangeManager::get()->GetChangeBladeIndex(unknown118);
    int partyId = GetCharacterParameterConst(true)->unknown1c;
    if (IsControlCharacter()) {
      const GROUP_BLADE_DATA *blade = &DataManager::get()->unknown10758[partyId].GetBladeDataConst(index);
      if (blade->unknown28_1 || blade->unknown28_2) {
        BattleGlobal::get()->unknown65e0_1 = true;
      }
    }
    RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(12), 0.0f, 8.0f * (1.0f / FRAME_RATE), false);
    unknown10c6_5 = 2;
    ResetAnimationMoveDistance();
    if (phase == 1) {
      if (index == 4) {
        TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(42), 0, 0);
      } else {
        int type = BladeChangeManager::get()->GetBladeChangeType(unknown118);
        if (type != 3 && type != 4) {
          gf::DataParamAcc acc(gf::GfGameParty::getHandleBlade(partyId, index));
          int voice = atoi(acc.getVoiceStr());
          int num = voice == 0 ? 0 : voice + 10;
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(11), voice, num);
        }
      }
    }
  }
  case 3:
    if (ChainAttackManager::get()->IsProc(true)) {
      phase = 3;
      isCheer = 1;
      break;
    }
    if (BladeChangeManager::get()->IsRegister(unknown118) && !BladeChangeManager::get()->IsReceiveLater(unknown118)) {
      phase = 3;
      break;
    }
  case 4: {
    if (ChainAttackManager::get()->IsProc(true)) {
      isCheer = 1;
    } else {
      SetAnimation(static_cast<ANIM_ID>(24), true, 0, 0, true, true);
      m_animationSpeed = BtlSystemBalanceAccess::get()->unknowna4 * 0.01f;
      unknown066(false, false);
      isCheer = 0;
    }
    unknown10c6_5 = 0;
    unknown11e3_1 = true;
    f32 time = BtlSystemBalanceAccess::get()->unknown68 * (1.0f / FRAME_RATE);
    f32 rate = SatisfyEnhanceCondition(327, 0, 0.0f, nullptr, true);
    if (rate > 0.0f) {
      time += time * rate;
    }
    unknownf82 &= ~2;
    unknown10d0 = time;
    GetCharacterParameter(true)->unknown5df_3 = true;
    if (IsControlCharacter()) {
      BattleGlobal::get()->unknown65e0_1 = false;
    }
    phase = 5;
    break;
  }
  case 5: {
    int isEnd = 0;
    if (!ChainAttackManager::get()->IsProc(true)) {
      if (!IsAnimationEnd() && !unknownf91_1) {
        break;
      }
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      isEnd = 1;
    } else {
      isCheer = 1;
    }
    GetCharacterParameter(true)->unknown5df_3 = true;
    if (isEnd != 0) {
      unknownf82 &= ~2;
      return;
    }
    break;
  }
  case 6:
    SetAnimation(ANIM_ID_C_BTIDLE, true, 0, 0, true, true);
    phase = 2;
    break;
  case 7:
    if (BladeChangeManager::get()->GetBladeChangeType(unknown118) == 1) {
      if (SetAnimation(ANIM_ID_C_CHANGE, true, 0, 0, true, true) == 1) {
        SetAnimation(static_cast<ANIM_ID>(25), true, 0, 0, true, true);
      }
    } else {
      SetAnimation(static_cast<ANIM_ID>(25), true, 0, 0, true, true);
      m_animationSpeed = BtlSystemBalanceAccess::get()->unknowna4 * 0.01f;
    }
    unknown066(false, false);
    phase = 8;
    break;
  case 10: {
    int type = BladeChangeManager::get()->GetBladeChangeType(unknown118);
    if (type == 1) {
      if (SetAnimation(ANIM_ID_C_CHANGE, true, 1, 0, true, true) == 1) {
        SetAnimationNoComplement(static_cast<ANIM_ID>(26), 0, 0, false);
      }
      unknown066(false, false);
    } else {
      SetAnimationNoComplement(static_cast<ANIM_ID>(26), 0, 0, false);
      m_animationSpeed = BtlSystemBalanceAccess::get()->unknowna4 * 0.01f;
      unknown066(false, false);
    }
    int voice;
    if (type == 2) {
      voice = -1;
    } else if (type == 3) {
      voice = -2;
    } else if (type == 4 || type == 5) {
      voice = 0;
    } else {
      gf::DataParamAcc acc(unknown118);
      voice = acc.getPersonality();
    }
    if (voice != 0) {
      TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(30), voice, 0);
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    for (int i = 1; i < 23; i++) {
      if (parameter->IsBuff(i)) {
        CreateBuffEffect(i, true);
      }
    }
    if (ChainAttackManager::get()->IsProc(true)) {
      m_animationSpeed = 2.0f;
    }
    phase = 11;
    break;
  }
  case 11:
    if (!IsAnimationEnd() && !unknownf91_1 && !(ChainAttackManager::get()->IsProc(true) && unknownf2c[0] > 0.0f)) {
      break;
    }
    if (!(unknownf2c[0] > 0.0f)) {
      RegisterAlphaAnimation(static_cast<ALPHA_PROC_ID>(0), 1.0f, 3.0f * (1.0f / FRAME_RATE), false);
    }
    unknownf94_5 = false;
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }

  if (isCheer != 0 && unknownf7c != ANIM_ID_C_CHEER) {
    if (unknownf7c == ANIM_ID_C_IDLE) {
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm != nullptr && comAsm->execCmd("C_cheer", gf::ANIM_LAYER_UNKNOWN_0)) {
        SetAnimationCallback(ANIM_ID_C_CHEER, 0, 0, "C_cheer");
      }
    } else if (IsAnimationEnd()) {
      gf::GfComAsm *comAsm = GetObject()->getComponent<gf::GfComAsm>();
      if (comAsm != nullptr && comAsm->execCmd("C_cheer", gf::ANIM_LAYER_UNKNOWN_0)) {
        SetAnimationCallback(ANIM_ID_C_CHEER, 0, 0, "C_cheer");
      } else {
        SetAnimation(ANIM_ID_C_IDLE, true, 0, 0, true, true);
      }
    }
  }
  unknown107e = phase;
}

void BattleCharacter::ActionSupport() {
  int phase = static_cast<s16>(unknown107e);
  switch (phase) {
  case 0: {
    int index = unknown108c;
    if (index != 11 && GetSupportSlotData(index).unknown00_0 == 0) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    SetAnimation(ANIM_ID_C_INCULDE, true, 0, 0, true, true);
    unknown066(false, false);
    f32 frame = GetAnimationLengthFrame();
    unknown1090 = frame < 35.0f ? fmaxf(frame - 2.0f, 0.0f) : 35.0f;
    phase = 1;
    break;
  }
  case 1:
    if (!(GetAnimationFrame() < unknown1090 - 5.0f)) {
      int index = unknown108c;
      if (index == 11) {
        TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(25), 11, 0);
      } else {
        int id = GetSupportSlotData(index).unknown00_0;
        if (id != 0) {
          int voiceNum = static_cast<u8>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF), "VoiceNum", id, 1));
          int voice = id - 1;
          if (voice == 8) {
            voice = unknowncc8 == 1023 ? 10 : 8;
          }
          TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(25), voice, voiceNum);
        }
      }
      phase = 2;
    }
    break;
  case 2: {
    if (GetAnimationFrame() < unknown1090) {
      break;
    }
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    gf::GF_OBJ_HANDLE *driver = parameter->unknown10;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(driver);
    int index = unknown108c;
    if (index == 11) {
      character->HealHpRate(BtlSystemBalanceAccess::get()->unknownb1 * 0.01f, 13, this);
    } else {
      ARTS_SLOT_DATA &slot = const_cast<ARTS_SLOT_DATA &>(GetSupportSlotData(index));
      int id = slot.unknown00_0;
      bool isSet = false;
      if (id != 0) {
        mm::Vec3 position = character->unknown10;
        position.y += unknown002(character)->unknown38;
        int partyId = parameter->unknown1c;
        f32 rate = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_UNKNOWN_10, partyId) * 0.01f + 1.0f;
        f32 time = SatisfyEnhanceCondition(250, 0, 0.0f, nullptr, true) + 1.0f;
        time += SatisfyEnhanceCondition(357, 0, 0.0f, nullptr, true);
        character->GetCharacterParameter(true)->SetBuff(id, rate, time, &position);
        isSet = true;
      }
      slot.ResetRecast(false, false);
      index = id - 1;
      u32 interval = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF), "Interval", id, 2));
      unknown11a8[index] = interval * (1.0f / 30.0f);
      int byte = index >> 3;
      unknown11e0[byte] &= ~(1 << (index & 7));
      if (!isSet) {
        phase = 3;
        break;
      }
    }
    AchieveCondition(Utility::BTL_ACHIEVE_COND_BLADE_N_ARTS, 0);
    if (index == 1 && IsControlCharacterGroup()) {
      BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(6), 0, nullptr);
    }
    phase = 3;
    break;
  }
  case 3:
    if (IsAnimationEnd() || unknownf91_1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    break;
  }
  unknown107e = phase;
}

bool BattleCharacter::SetFallDead() {
  if (!m_player) {
    if (!IsBlade()) {
      unknownf93_2 = true;
      return true;
    }
    const BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(GetCharacterParameterConst(true)->unknown10);
    if (driver != nullptr) {
      const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        mm::Vec3 driverPosition = driver->unknown10;
        mm::Vec3 position = driverPosition;
        position.y = driver->GetLandHeight();
        f32 radius = parameter->unknown2c;
        if (!SetWarp(position, false, radius)) {
          position = driverPosition;
          position.y += parameter->unknown30 + 2.0f;
          {
            mm::Vec3 random;
            Misc::RandomVectorXZ(random);
            random *= fmaxf(radius * 0.42f, 0.5f);
            position.x = random.x + position.x;
            position.z = random.z + position.z;
          }
          SetWarpDirect(position);
        }
      }
    }
    return false;
  }

  bool isImmortal = IsInvalidDead(false);
  if (isImmortal && (!IsControlCharacter() || BattleGlobal::get()->unknown65df_7)) {
    return false;
  }
  bool isDead = IsDead(0);
  if (!IsBlade()) {
    const CharacterParameter *parameter = GetCharacterParameterConst(true);
    if (parameter->GetHP() != 0 || IsControlCharacter()) {
      gf::GfObjUtil::setInvincible(unknown118, false, false);
      gf::GfObjUtil::setLimitHP(unknown118, 0);
      gf::MsgObjectDamage message(parameter->GetMaxHP(), 4);
      message.unknown2e = true;
      message.unknown2f = false;
      gf::GfObj *obj = gf::GfObjUtil::getObj(unknown118);
      obj->sendMessage(obj, message);
      DeadProc();
    }
  }
  if (!isDead) {
    SetAction(ACTION_ID_UNKNOWN_17, true, false, 1, 0.0f);
  }
  if (isImmortal) {
    return false;
  }
  if (IsControlCharacter()) {
    return true;
  }
  const BattleCharacter *control = CharacterManager::get()->GetControlCharacter();
  if (control != nullptr) {
    mm::Vec3 position;
    if (control->unknownf8d_5) {
      position = control->unknown20;
    } else {
      position = control->unknown10;
    }
    position.y = GetPosLandHeight(position, 0.5f, -1.0f);
    CHECK_VALID_POS_DATA data(position, 2.0f);
    mm::Vec3 cameraPosition = fw::CameraManager::get()->unknown20[0].getCameraPosition();
    mm::Vec3 direction;
    if (Misc::CalcDirectionXZ(position, cameraPosition, direction)) {
      if (m_player) {
        mm::Vec3 cross;
        Misc::GetCrossDirection(direction, cross, Misc::CROSS_MODE_RIGHT);
        const CharacterParameter *parameter = GetCharacterParameterConst(true);
        if (parameter != nullptr && parameter->unknown1c == 1) {
          Misc::TurnDirectionAngle(direction, cross, mm::DEG_TO_RAD * 25.0f, true);
        } else {
          Misc::TurnDirectionAngle(direction, cross, mm::DEG_TO_RAD * -25.0f, true);
        }
      }
      data.unknown30 = direction;
      data.unknown59 = true;
    }
    if (CheckValidPosition(data)) {
      position = data.unknown00;
    }
    SetPosition(position, true);
  }
  return true;
}

bool BattleCharacter::ModifyMoveData() {
  if (unknownf8d_5) {
    return false;
  }

  ModifyMoveData_FlyHeight();
  ModifyMoveData_AttackTarget();
  ModifyMoveData_CheckFall();
  ModifyMoveData_FloatWater();
  ModifyMoveData_NotOnLandHorz();

  mm::Vec3 move = unknownb0;
  if (move.y <= 0.0f) {
    mm::Vec3 position = unknown10;
    position.x = move.x + unknown10.x;
    position.z = move.z + unknown10.z;
    f32 height = GetPosLandHeight(position, 5.0f, -1.0f);
    if (height < position.y && height > position.y + LAND_HEIGHT_NONE) {
      f32 length = Misc::CalcLengthXZ(move);
      f32 drop = position.y - height;
      if (drop <= length) {
        unknownb0.y = -drop;
      }
    }
  }

  bool isLanding = false;
  if (unknownf8 != FLT_MAX && unknown10.y + unknownb0.y <= unknownf8) {
    unknownb0.y = unknownf8 - unknown10.y;
    isLanding = true;
  }
  f32 limit = BattleGlobal::get()->unknown5b74;
  unknownb0.y = unknownb0.y > limit ? unknownb0.y : limit;
  return isLanding;
}

void BattleCharacter::KizunaLinkEffectProc() {
  if (!unknownf92_5) {
    return;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  gf::GF_OBJ_HANDLE *handle = gf::unknown020;
  int level;
  if (m_battle && !BladeChangeManager::get()->IsRegister(unknown118) && !SpAttackManager::get()->IsRegister(unknown118) && !ChainAttackManager::get()->IsProc(true) &&
      !gf::GfGameManager::isPlayEvent()) {
    int partyId = parameter->unknown1c;
    if (partyId >= 0) {
      const GROUP_DATA &group = DataManager::get()->unknown10758[partyId];
      if (group.unknown105_0 && !group.unknown104_7 && !group.unknown105_2) {
        handle = parameter->unknown10;
        level = GetKizunaStage(nullptr);
      }
    } else {
      u32 enemy = unknowncc8;
      if (BtlSystemBalanceAccess::get()->IsSpKizunaLineEnemy(enemy)) {
        mm::mtl::FixedVector<u8, 90> list;
        Utility::GetCharacterList(list, unknown118, static_cast<Utility::CHECK_CHR_NUM_MODE>(1), 0x1a);
        CharacterManager *manager = CharacterManager::get();
        for (u8 id : list) {
          BattleCharacter *character = manager->GetCharacterConst(id);
          const CharacterParameter *found = character->GetCharacterParameterConst(true);
          if (found != nullptr && found->IsInvalidTarget()) {
            handle = character->unknown118;
            break;
          }
        }
        level = 1;
      }
    }
  }
  if (handle == gf::unknown020) {
    DeleteKizunaLinkEffect();
    return;
  }

  fw::EffectManager *manager = fw::EffectManager::get();
  if (unknown130[EFFECT_ID_KIZUNA_LINK] == 0) {
    unknown130[EFFECT_ID_KIZUNA_LINK] = manager->createKizunaLine();
    if (unknown130[EFFECT_ID_KIZUNA_LINK] != 0) {
      PlaySE(BTL_SE_HIT, 0x24, nullptr, true);
    }
  }
  if (unknown130[EFFECT_ID_KIZUNA_LINK] != 0) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character == nullptr) {
      DeleteKizunaLinkEffect();
      return;
    }
    mm::Vec3 start;
    if (!Misc::GetNodePosition(unknown118, unknownc30.c_str(), start)) {
      start = unknown10;
      start.y += parameter->unknown38;
    }
    mm::Vec3 end;
    bool isNode = false;
    gf::GfComEffectCaster *caster = gf::GfObjUtil::getObj(character->unknown118)->getComponent<gf::GfComEffectCaster>();
    if (caster != nullptr) {
      mm::Mat44 matrix = mm::Mat44::identity;
      const char *name = caster->getEfpData("EFP_SYS_100", matrix);
      if (name != nullptr) {
        gf::GfObjAcc acc(character->unknown118);
        int bone = acc.getBoneIdx(name);
        if (bone >= 0) {
          fw::Transform transform;
          acc.getBoneTransform(transform, bone);
          mm::Mat44 world;
          transform.unknown001(world);
          matrix = matrix * world;
          end = matrix.unknown004();
          isNode = true;
        }
      }
    }
    if (!isNode) {
      end = character->unknown10;
      end.y += character->GetCharacterParameterConst(true)->unknown38;
    }
    manager->updateKizunaLine(unknown130[EFFECT_ID_KIZUNA_LINK], start, end, level);
    if (level == 6) {
      unknownf7a |= 1;
      character->unknownf7a |= 1;
    } else {
      unknownf7a &= 0xfffe;
      character->unknownf7a &= 0xfffe;
    }
  }
}

// Ruling 8: calling GetSlotArtsData instead of GetArtsSlotData and GetArtsData at any of the three sites that do not use the slot gives 530 instructions against 530 with different code.
void BattleCharacter::ActionAttack() {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->IsBuff(13)) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }

  int phase = unknown107e;
  switch (phase) {
  case 0: {
    int number = unknown108c;
    phase = number == 0 ? 1 : number == 1 ? 6 : 11;
    if (number == 0) {
      gf::GF_OBJ_HANDLE *target = unknown120;
      if (unknown10c8 >= 0) {
        const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10c8);
        if (character != nullptr) {
          target = character->unknown118;
        }
        unknown10c8 = -1;
      }
      unknown128 = target;
      if (target != gf::unknown020) {
        unknown1101 = CheckAttackPosition(target, true, nullptr);
        CheckWeaponDistance(target);
      } else {
        unknown1101 = 0;
      }
    }
    u32 attack = BattleGlobal::get()->CreateAttackData(unknown120);
    unknown10cc = attack;
    if (unknown1107_4) {
      BattleGlobal::get()->SetJustDistanceAttack(attack);
    }
    unknown10fa = number;
    unknown1106_0 = true;
    unknownf8e_1 = true;
    unknownf8e_2 = true;
  }
  case 1:
  case 6:
  case 11:
    TurnObject(unknown128, false, true);
    phase++;
  case 2:
  case 7:
  case 12: {
    if (unknowndb4 >= 0) {
      BattleGlobal::get()->UpdateAttackData(unknown10cc);
      break;
    }
    if (IsControlCharacter()) {
      BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(1), 0, nullptr);
    }
    const ARTS_SLOT_DATA &slot = GetArtsSlotData(unknown10fa, true, -1);
    ARTS_DATA data;
    slot.GetArtsData(data);
    int number = phase == 2 ? 0 : phase == 7 ? 1 : 2;
    unknown11e2_0 = number;
    if (SetAnimation(ANIM_ID_C_ATTACK, false, number, 0, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    f32 speed = data.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER ? data.unknownb8_0.unknown00 : 1.0f;
    m_animationSpeed = speed + SatisfyEnhanceCondition(309, 0, 0.0f, nullptr, true);
    unknown10c9_4 = data.unknown2e_7;
    if (!data.unknown2d_6) {
      CalcLocomotionMoveRate(data.unknown29 * 0.1f + 1.0f);
    }
    SetIKData(data);
    AddUseWeapon();
    InitializeArtsEffect(slot, data);
    TalkManager::get()->NotifyTrigger(unknownf7d, static_cast<TalkManager::TRIGGER>(16), unknownf8b_0, 0);
    unknown11e3_0 = true;
    phase++;
  }
  case 3:
  case 8:
  case 13: {
    CheckAttackTiming(0, -1);
    if (unknown107c != ACTION_ID_ATTACK) {
      return;
    }
    if (!unknown11e3_1 && unknown1106_2) {
      unknown11e3_1 = true;
    }
    bool isEnd = false;
    if (!unknownf91_1) {
      isEnd = IsAnimationEnd();
    } else if (unknownf91_2) {
      isEnd = true;
      if (BattleGlobal::get()->unknown65de_0) {
        const ARTS_SLOT_DATA &slot = GetArtsSlotData(unknown10fa, true, -1);
        ARTS_DATA data;
        slot.GetArtsData(data);
        int count = data.unknown0b_4;
        if (unknownf80 < (count == 0 ? 1 : count)) {
          isEnd = false;
        }
      }
    }
    if (isEnd) {
      const ARTS_SLOT_DATA &slot = GetArtsSlotData(unknown10fa, true, -1);
      ARTS_DATA data;
      slot.GetArtsData(data);
      if (data.unknown03_0 == 10) {
        ResetHate();
      }
      FinalizeArtsEffect(true);
      unknown11e3_0 = false;
      phase++;
      unknown11e3_1 = true;
    }
    BattleGlobal::get()->UpdateAttackData(unknown10cc);
    break;
  }
  case 4:
  case 9:
  case 14: {
    if (SetAnimation(ANIM_ID_C_ATTACK, false, unknown108c, 1, true, true) == 1) {
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    unknown066(true, true);
    const ARTS_SLOT_DATA &slot = GetArtsSlotData(unknown10fa, true, -1);
    ARTS_DATA data;
    slot.GetArtsData(data);
    f32 speed = data.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER ? data.unknownb8_0.unknown00 : 1.0f;
    m_animationSpeed = speed + SatisfyEnhanceCondition(309, 0, 0.0f, nullptr, true);
    phase++;
  }
  case 5:
  case 10:
  case 15:
    if (IsAnimationEnd() || unknownf91_1) {
      unknown11e3_1 = false;
      SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
      return;
    }
    break;
  }
  unknown107e = phase;
}

// Inferred role: the drivers whose arts turn them to the target at the start of the action.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: BattleCharacter::ActionArts (0x71000393f0). Written out as two tests or as (driver | 2) == 3, the byte mask of the game is missing (904 instructions against 906).
static inline bool isStartTurnDriver(u8 driver) { return driver == 1 || driver == 3; }

// Inferred role: the drivers which turn to the target after their arts.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: BattleCharacter::ActionArts (0x71000393f0). Written out as two tests or as (driver | 1) == 3, the byte mask of the game is missing (904 instructions against 906).
static inline bool isEndTurnDriver(u8 driver) { return driver == 2 || driver == 3; }

// Inferred role: applies the gravity of the arts and updates its attack data; original name unknown.
static inline void unknown074(BattleCharacter *character, const ARTS_DATA &arts) {
  character->ArtsGravityProc(arts, character->unknowncb4);
  BattleGlobal::get()->UpdateAttackData(character->unknown10cc);
}

// Inferred role: plays a step of the arts animation and, unless it ends at once, lets it move the character; original name unknown.
inline bool BattleCharacter::unknown067(const ARTS_DATA &arts, int step) {
  if (SetAnimation(ANIM_ID_UNKNOWN_13, false, arts.unknown08_0 - 1, step, true, true) == 1) {
    return false;
  }
  unknown066(true, true);
  return true;
}

// Ruling 8: moving the m_animationSpeed assignment after each animation step into unknown067 gives 905 instructions against 906.
void BattleCharacter::ActionArts() {
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter != nullptr && parameter->IsBuff(13)) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    return;
  }

  int slot = unknown108c;
  const ARTS_SLOT_DATA &slotData = GetArtsSlotData(slot, false, -1);
  ARTS_DATA arts;
  slotData.GetArtsData(arts);
  int phase = unknown107e;
  bool isEndAction = false;

  switch (phase) {
  case 0: {
    bool isNotify = arts.unknown03_5 == 0 || arts.unknown03_5 == 4;
    gf::GF_OBJ_HANDLE *target;
    if (arts.unknown03_0 == 12) {
      target = Utility::AI_GetCharacterHandle(Utility::AI_GetEatTargetCharacterID(unknown118, 999999.0f));
      if (target == gf::unknown020) {
        SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
        return;
      }
    } else {
      target = unknown120;
    }
    SetAttackTarget(target, isNotify);
    if (!ChainAttackManager::get()->unknown19e4_2 && !CheckRandSatisfyEnhanceCondition(302, 0, 0.0f, nullptr)) {
      const_cast<ARTS_SLOT_DATA &>(slotData).ResetRecast(false, false);
    }
    const CharacterParameter *current = GetCharacterParameterConst(true);
    if (current != nullptr && !current->m_invalidTarget && current->unknown10 != gf::unknown020) {
      AddBladeArtsRecast(1, 0.0f);
      int attribute = arts.unknown0a_3;
      if (attribute == 0) {
        const CharacterParameter *own = GetCharacterParameterConst(true);
        attribute = own != nullptr ? own->GetAttribute() : 0;
      }
      const BattleCharacter *enemy = CharacterManager::get()->GetCharacterConst(target);
      const CharacterParameter *other = enemy != nullptr ? enemy->GetCharacterParameterConst(true) : nullptr;
      u32 weak = other != nullptr ? other->GetWeakAttributeFlag() : 0;
      if (weak & (1 << attribute)) {
        AddBladeArtsRecast(9, 0.0f);
      }
    }
    if (ChainAttackManager::get()->IsProc(true) && m_player) {
      BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (driver != nullptr) {
        driver->RecoverNextBladeArtsRecast();
      }
    }
    u32 attack = BattleGlobal::get()->CreateAttackData(target);
    unknown10cc = attack;
    if (unknown1107_4) {
      BattleGlobal::get()->SetJustDistanceAttack(attack);
    }
    unknown10fa = slot;
    unknown1106_0 = false;
    unknownf8e_1 = true;
    unknownf8e_2 = true;

    if (arts.unknown0d_4 == 18) {
      mm::Vec3 start;
      mm::Vec3 end;
      mm::Vec3 direction;
      if (Utility::AI_GetGimmickPoint(start, 2) && Utility::AI_GetGimmickPoint(end, 1) && Misc::CalcDirectionXZ(start, end, direction)) {
        TurnDirection(direction, false, true);
      }
    } else if (m_player || isStartTurnDriver(arts.unknownb8_0.unknown04)) {
      unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    }
    CheckPermitArts(attack);
    CheckPowerCharge(attack);
    if (unknown1103 != 0xff) {
      unknown1103++;
    }
    if (arts.unknown2e_1) {
      unknownf85 |= 1;
    }
    phase = 1;
  }
  case 1: {
    if (unknowndb4 >= 0) {
      unknown074(this, arts);
      break;
    }
    unknown10c9_4 = arts.unknown2e_7;
    if (!unknown067(arts, 0)) {
      unknown074(this, arts);
      isEndAction = true;
      break;
    }
    m_animationSpeed = arts.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER ? arts.unknownb8_0.unknown00 : 1.0f;
    if (!arts.unknown2d_6) {
      CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
    }
    SetIKData(arts);
    InitializeArtsEffect(slotData, arts);

    f32 damageRate = 0.0f;
    bool isOverwrite = false;
    if (unknown10c9_7) {
      if (unknown10c7 >= 0) {
        damageRate = BtlSystemBalanceAccess::get()->addChainRate(damageRate, unknown10c7);
      }
      damageRate += SatisfyEnhanceCondition(177, 0, 0.0f, nullptr, true);
      isOverwrite = unknown1124.unknown07_1;
    }
    if (unknown1103 == 1) {
      damageRate += SatisfyEnhanceCondition(213, 0, 0.0f, nullptr, true);
      isOverwrite = unknown1124.unknown07_1 || isOverwrite;
    }
    if (damageRate != 0.0f) {
      BattleGlobal::get()->MulDamageRate(unknown10cc, damageRate + 1.0f, isOverwrite);
    }
    PlayArtsSE(arts.unknown1d_4);
    SpeakArtsVoice(arts);
    FluctuateKizuna(8, 1.0f);
    phase = 2;
  }
  case 2:
    if (!IsAnimationEnd()) {
      unknown074(this, arts);
      break;
    }
    if (unknownf76_3 == 0) {
      unknown049(this, unknown128 != gf::unknown020 ? unknown128 : unknown120);
    }
    if (!unknown067(arts, 1)) {
      unknown074(this, arts);
      isEndAction = true;
      break;
    }
    m_animationSpeed = arts.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER ? arts.unknownb8_0.unknown00 : 1.0f;
    if (!arts.unknown2d_6) {
      CalcLocomotionMoveRate(arts.unknown29 * 0.1f + 1.0f);
    }
    AddUseWeapon();
    unknown1090 = 0.0f;
    unknown074(this, arts);
    phase = 3;
    break;
  case 4:
    SetBladeSupportCondition(3);
    if (IsAnimationEnd() || unknownf91_1) {
      FinalizeArtsEffect(true);
      ResetChangeActionStopSeData();
      unknown11e3_1 = false;
      ArtsGravityProc(arts, unknowncb4);
      isEndAction = true;
      break;
    }
  default:
    ArtsGravityProc(arts, unknowncb4);
    break;
  // Written after the default: in the order of the phases the two stores of the phase are merged (905 instructions against 906).
  case 3: {
    CheckAttackTiming(0, -1);
    if (unknown107c != ACTION_ID_ARTS) {
      return;
    }
    if (!unknown11e3_1 && unknown1106_2) {
      unknown11e3_1 = true;
      if (arts.unknown03_0 == 11) {
        unknown1105_17 = true;
      } else {
        unknown1107_0 = SatisfyEnhanceCondition(326, 0, 0.0f, nullptr, true) > 0.0f;
      }
    }

    if (!unknownf91_1) {
      if (!IsAnimationEnd()) {
        unknown074(this, arts);
        break;
      }
    } else {
      bool isEnd = false;
      if (!BattleGlobal::get()->unknown65de_0) {
        isEnd = true;
      } else if (arts.unknown03_0 == 11) {
        if (!ChainAttackManager::get()->IsProc(false)) {
          f32 frame = arts.unknown90[mm::max<int>(1, slotData.unknown02_5) - 1].unknown00;
          unknown1090 += unknownf93_6 ? 0.0f : unknowncc0 * unknownf58 * 30.0f;
          isEnd = !(unknown1090 < frame);
        } else {
          isEnd = true;
        }
      } else if (unknownf91_2) {
        isEnd = unknownf80 >= arts.unknown0b_4;
      }
      if (!isEnd) {
        unknown074(this, arts);
        break;
      }
    }
    if (!unknown067(arts, 2)) {
      unknown074(this, arts);
      isEndAction = true;
      break;
    }
    m_animationSpeed = arts.unknown02_6 == ARTS_DATA::DATA_TYPE_DRIVER ? arts.unknownb8_0.unknown00 : 1.0f;
    if (arts.unknown03_0 == 10) {
      ResetHate();
    }
    SetBladeSupportCondition(3);
    unknownf85 &= ~1;
    unknown11e3_1 = true;
    unknown074(this, arts);
    phase = 4;
    break;
  }
  }

  unknown107e = phase;
  if (isEndAction) {
    SetAction(ACTION_ID_IDLE, false, false, 0, 0.0f);
    if (!m_player && isEndTurnDriver(arts.unknownb8_0.unknown04)) {
      unknown049(this, unknown120);
    }
  }
}

void BattleCharacter::SummonProc(int summon, bool isRelative) {
  if (m_player || summon < 1) {
    return;
  }

  if (isRelative) {
    if (DataManager::get()->unknown132a3 == 8) {
      DispElementalEffectUI(8);
      return;
    }
  } else {
    BattleGlobal::get()->unknown5b70 = 2.5f;
  }

  gf::GfSmnEnemyManager::RelSmnInfo info;
  info.m_GF_OBJ_HANDLE = unknown118;
  info.unknown08 = summon;
  gf::GfSmnEnemyManager::execRelSummon(info);
}

void BattleCharacter::JoinProc(f32 rate, bool isScout) {
  if (m_player || rate <= 0.0f) {
    return;
  }

  const CharacterParameter *parameter = GetCharacterParameterConst(false);
  const EnemyParameter *enemy = static_cast<const EnemyParameter *>(parameter);
  f32 scale = parameter->unknown28;
  if (isScout) {
    if (DataManager::get()->unknown132a3 == 8) {
      DispElementalEffectUI(8);
      return;
    }
  } else {
    BattleGlobal::get()->unknown5b70 = 2.5f;
  }

  f32 radius = scale * rate;
  const gf::SDataEnemy *data = enemy->GetEnemyData();
  const gf::GfBdatRsc *rsc = gf::GfBdatRsc::get();
  u32 resource = data->unknown44;
  u32 genus = rsc->isRscEnFlagJoinAll(resource) ? 0 : rsc->getRscEnTypeGenus(resource);
  gf::GfSmnEnemyManager::AbsSmnInfo info = {unknown118, radius, static_cast<u8>(genus)};
  gf::GfSmnEnemyManager::execAbsSummon(info);
}

void BattleCharacter::DropHeadPot(f32 rate, int numMin, int numMax, int lvMin, int lvMax, int num) {
  if (BattleGlobal::get()->unknown65df_4) {
    rate = mm::min(rate * 1.5f, (rate + 1.0f) * 0.5f);
  }
  if (rate >= 1.0f || (rate > 0.0f && ml::mtRandf1() <= rate)) {
    if (numMax > numMin) {
      int range = numMax - numMin + 1;
      num = numMin + (ml::mtRand() >> 3) % range;
    } else {
      num = numMax;
    }
  }
  if (num < 1) {
    return;
  }
  const CharacterParameter *parameter = GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  int type;
  if (parameter->IsInvalidWarp()) {
    type = 3;
  } else {
    CharacterParameter::unknown008 kind = parameter->unknown5a7Data;
    type = kind.unknown5a8_0 == 0 ? 0 : kind.unknown5a8_0 == 1 ? 1 : 2;
  }
  mm::Vec3 position = unknown10;
  position.y += parameter->unknown38;
  f32 angle = 0.0f;
  f32 spread = mm::DEG_TO_RAD * 180.0f;
  if (!m_player) {
    gf::DataParamAcc acc(unknown118);
    bool isFront = false;
    const gf::SDataEnemy *enemy = acc.getSDataEnemy();
    if (gf::GfBdatChrEnArrange::get()->isChrEnArrangeFlagDropFront(enemy->unknown00)) {
      gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
      const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(leader);
      mm::Vec3 direction;
      if (character != nullptr && Misc::CalcDirectionXZ(unknown10, character->unknown10, direction)) {
        angle = Misc::CalcRotY(direction);
        spread = 0.0f;
        isFront = true;
      }
    }
    if (!isFront) {
      angle = (ml::mtRandf1() - 0.5f) * (mm::DEG_TO_RAD * 360.0f);
      if (num > 1) {
        f32 minSpread = num * (mm::DEG_TO_RAD * 30.0f);
        f32 randSpread = ml::mtRandf1() * (mm::DEG_TO_RAD * 180.0f);
        spread = fminf(randSpread > minSpread ? randSpread : minSpread, mm::DEG_TO_RAD * 180.0f);
      }
    }
  }
  if (ChainAttackManager::get()->IsProc(false) && !ChainAttackManager::get()->IsResult()) {
    ChainAttackManager::get()->AddDropHealpotData(unknown118, num, lvMin, lvMax, type, position, angle, spread);
    return;
  }
  gf::GfFobjDropitem::EmitInfo info;
  info.unknown00 = position;
  info.unknown28.setAllocator(fw::FrameworkMemory::getAllocator(5));
  info.unknown28.reserve(num);
  info.unknown54 = type;
  info.unknown10 = angle;
  info.unknown14 = spread;
  for (int i = 0; i < num; i++) {
    int lv = lvMax > lvMin ? lvMin + (ml::mtRand() >> 2) % (lvMax - lvMin + 1) : lvMax;
    gf::GfDropitemInfo item;
    item.unknown00 = lv >= 1 && lv <= 3 ? 55000 + lv : 55001;
    item.unknown04.unknown00 = 1;
    item.unknown04.unknown01 = 0;
    item.unknown08 = 0;
    item.unknown0c = BattleGlobal::get()->unknown5b60;
    info.unknown28.push_back(item);
  }
  gf::GfFobjDropitem::emitDropitems(info);
  {
    mm::mtl::FixedVector<u8, 90> list;
    Utility::GetCharacterList(list, Utility::GetLeader(), Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE);
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *character = characterManager->GetCharacterConst(id);
      if (character != nullptr) {
        character->NotifyDropHealpot();
      }
    }
  }
  BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(7), 0, nullptr);
}

} // namespace btl
