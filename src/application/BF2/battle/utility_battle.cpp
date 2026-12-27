#include "battle/utility_battle.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/button_challenge.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "bdat.h"
#include "event/object.h"
#include "framework/object/updatable_object.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gf/scom/gf_scom_enbook.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/unique_ptr.h"

namespace btl {

enum {
  SPECIAL_EFFECT_BENKEI_WEATHER = 2,
};

constexpr int AI_ID_PLAYER_COUNT = 3;
constexpr int BUTTON_CHALLENGE_RESULT_PROC = 0;
constexpr int BUTTON_CHALLENGE_RESULT_SUCCESS = 1;
constexpr int BUTTON_CHALLENGE_RESULT_FAILURE = 2;
constexpr int AI_ID_ENEMY_OFFSET = 100;
constexpr int AI_ID_ENEMY_COUNT = 69;
constexpr f32 FRAME_TO_SECOND = 1.0f / 30.0f;
constexpr int ENHANCE_COOL_TIME_UNKNOWN_256 = 256;
constexpr f32 POS_BACKWARD_DISTANCE = 0.7f;

static const u16 s_weaponSeTypes[gf::WEAPON_TYPE_UNKNOWN_26] = {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30};
static const u16 s_attributeSeTypes[ATTRIBUTE_COUNT] = {4, 5, 6, 7, 8, 9, 10, 11};
static const s8 s_antiAttributes[ATTRIBUTE_COUNT + 1] = {-1, 2, 1, 6, 5, 4, 3, 8, 7};

gf::GF_OBJ_HANDLE *Utility::GetLeader() { return gf::GfGameManager::getPartyLeaderDriver(); }

gf::GF_OBJ_HANDLE *Utility::GetControlCharacterHandle() {
  if (ChainAttackManager::get()->IsProc(false)) {
    int group = ChainAttackManager::get()->GetGroupIndex();
    if (group >= 0) {
      return gf::GfGameParty::getHandleDriver(group);
    }
  }

  return gf::GfGameManager::getPartyLeaderDriver();
}

bool Utility::IsSatisfyCondition(int condition) {
  u16 gameCondition = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_CONDITION), "FLD_CondID", condition, 2);
  return gf::GfGameCond::isGameCond(gameCondition);
}

bool Utility::IsSatisfyConditionFld(int condition) { return gf::GfGameCond::isGameCond(condition); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only
// the match proves; rename if a sibling build gives a symbol.
// Gets the property component of an object. Single user: btl::Utility::IsBattleStart (1.0.0: 0x710000c210), which
// keeps the null test of the component (cbz x20 at 0x710000c248, joining at the flag load at 0x710000c270).
// Forms tried without this helper: reading the component directly after getComponent<GfComPropertyPc>(), through a
// named local, and through a helper taking gf::GfObj *; each drops the cbz (59 instructions against the game's 60).
// The cause is written at UpdatableObject::getComponent.
static gf::GfComPropertyPc *getPropertyComponent(fw::UpdatableObject *obj) { return obj->getComponent<gf::GfComPropertyPc>(); }

// Inferred role: the column suffixes of the eleventh battle table, by rank from 1; original name unknown.
static const char *unknown001[] = {"E", "D", "C", "B", "A", "S", "S1", "S2", "S3", "S4", "S5", "S6", "S7", "S8", "S9", "SS"};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match
// proves; rename if a sibling build gives a symbol.
// Reads the "Target" column of the eleventh battle table. Only an inline function returning u8 gives the 32 bit compare of
// Utility::GetFluctuateKizunaData (0x710000c4b0); a cast, a local of type u8 or int, a union and a switch give a 64 bit one.
static inline u8 getFluctuateTarget(u8 *bdat, int id) { return Bdat::getValCheck(bdat, "Target", id, 1); }

void Utility::GetFluctuateKizunaData(KIZUNA_FLUCTUATE &data, int id, int rank) {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_KIZUNA_UP_DOWN);
  mm::mtl::FixStr<32> column;
  data.unknown00 = static_cast<s16>(Bdat::getValCheck(bdat, column.format("Param%s", unknown001[rank - 1]).c_str(), id, 5));
  data.unknown04 = getFluctuateTarget(bdat, id) == 1;
}

bool Utility::IsEnableKakusei(int party) {
  if (BattleGlobal::get()->IsKakuseiFinished() || DataManager::get()->GetPartyGauge() < 300) {
    return false;
  }
  if (!IsSatisfyCondition(6) || IsSatisfyCondition(3) || IsSatisfyCondition(4)) {
    return false;
  }
  const BattleCharacter *control = CharacterManager::get()->GetControlCharacter();
  if (control->unknowncc8 == 7 || control->unknowncc8 == 9) {
    return false;
  }

  bool isEnable = false;
  bool isDriver = false;
  int last = party >= 0 ? party : 19;
  int first = party >= 0 ? party : 0;
  CharacterManager *manager = CharacterManager::get();
  for (int i = first; i <= last; i++) {
    BattleCharacter *driver = manager->GetCharacterConst(i);
    if (driver != nullptr && driver->IsDriver() && driver->unknowncc8 == 1) {
      isDriver = true;
      if (driver->IsDead(0)) {
        break;
      }
      const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
      if (!parameter->IsBuff(13) && !parameter->IsBuff(14)) {
        gf::DataParamAcc acc(driver->unknown118);
        int bladeSet = acc.getBladeSet(false);
        if (bladeSet == 4) {
          break;
        }
        s8 type = BattleGlobal::get()->unknown65dc;
        if (type < 0) {
          break;
        }
        int stage;
        if (party >= 0) {
          if (bladeSet != 3 && bladeSet != type) {
            break;
          }
          stage = driver->GetKizunaStage(nullptr);
        } else {
          const GROUP_DATA *group = driver->GetGroupDataConst();
          if (group == nullptr) {
            break;
          }
          const GROUP_BLADE_DATA *bladeData = &group->GetBladeDataConst(type);
          if (bladeSet != 3 && bladeSet != type && !bladeData->IsCoolTimeEnd()) {
            break;
          }
          stage = bladeData->GetKizunaStage(nullptr);
        }
        if (stage != 6) {
          break;
        }
        const BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
        isEnable = blade != nullptr && blade->IsBattle();
      }
      break;
    }
  }
  return isDriver && isEnable;
}

bool Utility::IsBattleStart(gf::GF_OBJ_HANDLE *handle) {
  BattleGlobal *global = BattleGlobal::get();
  if (global == nullptr || !global->IsEnableBattle()) {
    return false;
  }
  gf::GfObj *obj = gf::GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return false;
  }
  gf::GfComPropertyPc *property = getPropertyComponent(obj);
  if (property->unknown110.unknown110_7 || gf::GfObjUtil::getObjType(property->unknown18.get()->handle) != event::OBJTYPE_UNKNOWN_5) {
    return false;
  }
  if (gf::GfGameManager::isDisableBattou()) {
    return false;
  }
  if (UIManager::get()->unknown45_2 || property->unknown60.unknown08.test(gf::pc::INPUT_ID_UNKNOWN_5)) {
    return true;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  // `return parameter != nullptr && parameter->IsBuff(11);` gives 59 instructions (it tail-calls IsBuff); this form
  // keeps the call result (bl IsBuff; tbz; orr w0, #1, 0x710000c2d8).
  if (parameter != nullptr && parameter->IsBuff(11)) {
    return true;
  }
  return false;
}

void Utility::AchieveCondition(BTL_ACHIEVE_COND condition, gf::GF_OBJ_HANDLE *handle, u32 value) {
  switch (condition) {
  case BTL_ACHIEVE_COND_BLADE_ARTS:
    gf::SCOM_ACHIEV_INC::createBladeArts(handle, value);
    break;
  case BTL_ACHIEVE_COND_BLADE_ARTS_SP:
    gf::SCOM_ACHIEV_INC::createBladeArtsSp(handle, value);
    break;
  case BTL_ACHIEVE_COND_BLADE_N_ARTS:
    gf::SCOM_ACHIEV_INC::createBladeNArts(handle);
    break;
  case BTL_ACHIEVE_COND_KIZUNA:
    gf::SCOM_ACHIEV_INC::createKizuna(handle);
    break;
  case BTL_ACHIEVE_COND_FIGHT_COMBO:
    gf::SCOM_ACHIEV_INC::createFightCombo(handle);
    break;
  case BTL_ACHIEVE_COND_FIGHT_COMBO_FINISH:
    gf::SCOM_ACHIEV_INC::createFightComboFinish(handle);
    break;
  case BTL_ACHIEVE_COND_ELEMENTAL_COMBO:
    gf::SCOM_ACHIEV_INC::createElementalCombo(handle);
    break;
  case BTL_ACHIEVE_COND_ELEMENTAL_COMBO_FINISH:
    gf::SCOM_ACHIEV_INC::createElementalComboFinish(handle);
    break;
  case BTL_ACHIEVE_COND_CHAIN_ATTACK:
    gf::SCOM_ACHIEV_INC::createChainAttack(handle);
    break;
  case BTL_ACHIEVE_COND_BUTTON_CHALLENGE:
    gf::SCOM_ACHIEV_INC::createButtonChallenge();
    break;
  case BTL_ACHIEVE_COND_HELP:
    gf::SCOM_ACHIEV_INC::createHelp(handle);
    break;
  case BTL_ACHIEVE_COND_POT_GET:
    gf::SCOM_ACHIEV_INC::createPotGet();
    break;
  case BTL_ACHIEVE_COND_AVOID:
    gf::SCOM_ACHIEV_INC::createAvoid(handle);
    break;
  case BTL_ACHIEVE_COND_GUARD:
    gf::SCOM_ACHIEV_INC::createGuard(handle);
    break;
  case BTL_ACHIEVE_COND_BLADE_CHANGE:
    gf::SCOM_ACHIEV_INC::createBladeChange(handle);
    break;
  case BTL_ACHIEVE_COND_RECOVER:
    gf::SCOM_ACHIEV_INC::createRecover(handle, value);
    break;
  case BTL_ACHIEVE_COND_BACK_ATTACK:
    gf::SCOM_ACHIEV_INC::createBackAttack(handle);
    break;
  }
}

void Utility::GetArtsData(ARTS_DATA::DATA_TYPE type, int id, ARTS_DATA &data) { DataManager::get()->GetArtsData(type, id, data); }

int Utility::GetArtsEnhance(const ARTS_SLOT_DATA &slot) {
  ARTS_DATA data;
  slot.GetArtsData(data);
  return GetArtsEnhance(data, slot.unknown02_5);
}

int Utility::GetArtsEnhance(const ARTS_DATA &data, int level) { return data.unknown90[level - 1].unknown04; }

int Utility::GetSeType(const char *packName) {
  if (packName != nullptr && packName[0] != '\0') {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_SE);
    int top = Bdat::getIdTop(bdat);
    int count = Bdat::getIdCount(bdat);
    for (int id = top; id < top + count; id++) {
      const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "PackName", id, 7));
      if (name != nullptr && __builtin_strcmp(name, packName) == 0) {
        return id;
      }
    }
  }

  return 0;
}

int Utility::GetWeaponSeType(int weaponType) {
  if (weaponType >= 1 && weaponType <= gf::WEAPON_TYPE_UNKNOWN_26) {
    return s_weaponSeTypes[weaponType - 1];
  }

  return 0;
}

int Utility::GetAttrSeType(int attribute) {
  if (attribute >= 1 && attribute <= ATTRIBUTE_COUNT) {
    return s_attributeSeTypes[attribute - 1];
  }

  return 0;
}

int Utility::GetAntiAttribute(u32 attribute) {
  if (attribute > ATTRIBUTE_COUNT) {
    return -1;
  }

  return s_antiAttributes[attribute];
}

int Utility::GetElementalEffectID() { return DataManager::get()->unknown132a3; }

int Utility::GetUniteComboID(int attribute, int combo) {
  if (attribute == 0 || combo == 0) {
    return 0;
  }

  int stage = BattleGlobal::get()->GetElementalComboStage(combo) + attribute;
  return stage < 2 ? 0 : stage - 1;
}

int Utility::GetCharacterList(mm::mtl::FixedVector<u8, 90> &list, gf::GF_OBJ_HANDLE *handle, CHECK_CHR_NUM_MODE mode, u32 flags) {
  CharacterManager *characterManager = CharacterManager::get();
  int first = 0;
  int last = CHARACTER_COUNT - 1;
  if (mode != CHECK_CHR_NUM_MODE_ALL) {
    BattleCharacter *character = characterManager->GetCharacterConst(handle);
    if (character == nullptr) {
      return 0;
    }

    bool isPlayer = character->IsPlayer();
    if ((mode == CHECK_CHR_NUM_MODE_FRIEND && isPlayer) || (mode == CHECK_CHR_NUM_MODE_ENEMY && !isPlayer)) {
      last = CHARACTER_PLAYER_COUNT - 1;
    } else if ((mode == CHECK_CHR_NUM_MODE_ENEMY && isPlayer) || (mode == CHECK_CHR_NUM_MODE_FRIEND && !isPlayer)) {
      first = CHARACTER_PLAYER_COUNT;
    }
  }

  for (int id = first; id <= last; id++) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (character == nullptr) {
      continue;
    }

    if ((flags & CHARACTER_LIST_BATTLE) && !character->IsBattle()) {
      continue;
    }

    if ((flags & CHARACTER_LIST_ALIVE) && character->IsDead(0)) {
      continue;
    }

    if ((flags & CHARACTER_LIST_DEAD) && !character->IsDead(0)) {
      continue;
    }

    if ((flags & CHARACTER_LIST_EXCLUDE_BLADE) && character->IsBlade()) {
      continue;
    }

    if ((flags & CHARACTER_LIST_EXCLUDE_SELF) && character->unknown118 == handle) {
      continue;
    }

    list.push_back(id);
  }

  return list.size();
}

int Utility::GetDamageAttackerType(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *attacker, bool isFriendly) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(attacker);
  if (character == nullptr) {
    bool isEnemy = gf::GfObjUtil::getObjType(handle) == gf::OBJECT_TYPE_ENEMY;
    if (isFriendly) {
      return isEnemy ? ATTACKER_TYPE_ENEMY : ATTACKER_TYPE_PLAYER;
    }

    return isEnemy ? ATTACKER_TYPE_PLAYER : ATTACKER_TYPE_ENEMY;
  }

  if (character->IsEnemy()) {
    return ATTACKER_TYPE_ENEMY;
  }

  return character->IsControlCharacterGroup() ? ATTACKER_TYPE_PLAYER : ATTACKER_TYPE_PARTY;
}

int Utility::GetPartyID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      return parameter->unknown1c;
    }
  }

  return -1;
}

f32 Utility::GetDyingHpRate() { return BtlSystemBalanceAccess::get()->unknowndc; }

int Utility::GetResistantAttrMaxHP() { return BtlSystemBalanceAccess::get()->unknown40; }

int Utility::GetTrustRank(int blade) { return gf::GfDataBlade::getTrustRank(blade); }

bool Utility::IsEnableFieldBladeChange() {
  BattleCharacter *leader = CharacterManager::get()->GetCharacterConst(gf::GfGameManager::getPartyLeaderDriver());
  if (leader != nullptr && leader->IsBattle() && leader->unknown107c != BattleCharacter::ACTION_ID_PUT_AWAY_WEAPON) {
    return false;
  }
  return TalkManager::get()->IsEnableFieldBladeChange();
}

bool Utility::IsEnableDeadSequence() { return !TalkManager::get()->IsPlayingEnemyWinVoice(); }

bool Utility::IsThirdCharacter(gf::GF_OBJ_HANDLE *handle) { return gf::GfObjUtil::isTrinityBlade(handle); }

bool Utility::IsBladeArtsBuff(int buff) { return buff >= 1 && buff <= 9; }

void Utility::RegisterEnemyBook(ENBOOK_TYPE type, gf::GF_OBJ_HANDLE *handle, int value) {
  switch (type) {
  case ENBOOK_TYPE_IN_BATTLE:
    gf::SCOM_ENBOOK_IN_BATTLE::create(handle);
    break;
  case ENBOOK_TYPE_BOSS_TIME:
    gf::SCOM_ENBOOK_BOSS_TIME::create(handle, value);
    break;
  case ENBOOK_TYPE_DEFEAT_ENEMY:
    gf::SCOM_ENBOOK_DEFEAT_ENEMY::create(handle);
    break;
  case ENBOOK_TYPE_DEAD_PLAYER:
    gf::SCOM_ENBOOK_DEAD_PLAYER::create(handle);
    break;
  }
}

void Utility::AI_SetResistantAttr(int attribute) {
  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, GetLeader(), CHECK_CHR_NUM_MODE_ENEMY, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE) < 1) {
    return;
  }

  for (u8 id : list) {
    int characterId = id;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(characterId);
    CharacterParameter *parameter = character->GetCharacterParameter(true);
    if (parameter != nullptr && parameter->IsEnemyParameter()) {
      parameter->unknown59e |= 1 << attribute;
    }
  }
}

bool Utility::AI_IsPartyMember(u32 id) {
  mm::mtl::FixedVector<u8, 90> list;
  gf::GF_OBJ_HANDLE *leaderHandle = gf::GfGameManager::getPartyLeaderDriver();
  CharacterManager *characterManager = CharacterManager::get();
  BattleCharacter *leader = characterManager->GetCharacterConst(leaderHandle);
  if (leader == nullptr) {
    return false;
  }

  bool isPlayer = leader->IsPlayer();
  int first = 0;
  int last = CHARACTER_COUNT - 1;
  if (isPlayer) {
    last = CHARACTER_PLAYER_COUNT - 1;
  } else {
    first = CHARACTER_PLAYER_COUNT;
  }
  for (int characterId = first; characterId <= last; characterId++) {
    BattleCharacter *character = characterManager->GetCharacterConst(characterId);
    if (character != nullptr) {
      list.push_back(static_cast<u8>(characterId));
    }
  }

  for (u8 listId : list) {
    int characterId = listId;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(characterId);
    if (character->unknowncc8 == static_cast<int>(id)) {
      return true;
    }
  }

  return false;
}

// Inferred role: u8 column of a row; original name unknown.
static inline u8 unknown002(u8 *bdat, const char *name, int id) { return Bdat::getValCheck(bdat, name, id, 1); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: the "HealUP" bonus of the weapon class of the character; user Utility::PickupHealPot (0x710000c5a4). Without it: the multiplication written in place with rate assigned (6 spellings)
// and a helper returning the rate keep the product in the register of its factor (fmul s0 against s1) or change the registers of the whole function.
static inline void applyHealUp(BattleCharacter *character, f32 &rate) {
  int weaponClass = character->GetCharacterParameterConst(true)->GetClass();
  if (weaponClass != 0) {
    u8 healUp = unknown002(gf::GfDataBdat::getFP(gf::BDAT_BTL_CLASS), "HealUP", weaponClass);
    if (healUp != 0) {
      rate *= healUp * 0.01f + 1.0f;
    }
  }
}

void Utility::PickupHealPot(int potId, gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  int flags = CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE;
  if (character != nullptr && !character->IsPlayer()) {
    flags |= CHARACTER_LIST_BATTLE;
  }

  f32 rate = unknown002(gf::GfDataBdat::getFP(gf::BDAT_BTL_HEAL_POT), "HpRatio", potId) * 0.01f;
  rate = NextFloat(rate);
  bool isCharacter = character != nullptr;
  if (!(rate <= 0.0f) && isCharacter) {
    applyHealUp(character, rate);
  } else if (rate <= 0.0f) {
    return;
  }

  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, CHECK_CHR_NUM_MODE_FRIEND, flags) > 0) {
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      characterManager->GetCharacterConst(id)->HealHpRate(rate, 10, character);
    }
  }
  gf::SCOM_ACHIEV_INC::createPotGet();
  if (character != nullptr) {
    character->FluctuatePartyGauge(12);
    TalkManager::get()->NotifyTrigger(character->unknownf7d, static_cast<TalkManager::TRIGGER>(50), 0, 0);
  }
}

int Utility::AI_GetCharacterID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    return character->unknownf7d;
  }

  return -1;
}

int Utility::AI_GetCharacterAIID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return -1;
  }

  return AI_GetCharacterAIID(character);
}

int Utility::AI_GetCharacterAIID(const BattleCharacter *character) {
  int aiId = character->unknownf7e;
  if (!character->IsPlayer()) {
    aiId += AI_ID_ENEMY_OFFSET;
  }

  return aiId;
}

gf::GF_OBJ_HANDLE *Utility::AI_GetCharacterHandle(int aiId) {
  if (aiId >= 0) {
    int id = AI_ConversionID_AItoBtl(aiId);
    if (id >= 0) {
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
      if (character != nullptr) {
        return character->unknown118;
      }
    }
  }

  return gf::unknown020;
}

int Utility::AI_ConversionID_AItoBtl(int aiId) {
  bool isPlayer;
  if (static_cast<u32>(aiId) < AI_ID_PLAYER_COUNT) {
    isPlayer = true;
  } else if (static_cast<u32>(aiId - AI_ID_ENEMY_OFFSET) < AI_ID_ENEMY_COUNT) {
    aiId -= AI_ID_ENEMY_OFFSET;
    isPlayer = false;
  } else {
    return -1;
  }

  return CharacterManager::get()->GetCharacterIDByAiChrID(aiId, isPlayer);
}

int Utility::AI_ConversionID_BtltoAI(int id) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character == nullptr) {
    return -1;
  }

  return AI_GetCharacterAIID(character);
}

bool Utility::AI_IsValidID(int aiId) { return AI_GetCharacterHandle(aiId) != gf::unknown020; }

void Utility::AI_GetObjectPosition(gf::GF_OBJ_HANDLE *handle, mm::Vec3 &position) { Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION); }

int Utility::AI_GetTargetCharacterID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || character->unknown120 == gf::unknown020) {
    return -1;
  }

  return AI_GetCharacterAIID(character->unknown120);
}

int Utility::AI_GetLinkCharacterID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return -1;
  }

  gf::GF_OBJ_HANDLE *link = BattleGlobal::get()->GetLinkJoinEnemyHandle(character->unknown10);
  if (link == gf::unknown020) {
    return -1;
  }

  return AI_GetCharacterAIID(link);
}

bool Utility::AI_IsFly(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  return character->unknownf8f_7;
}

f32 Utility::AI_GetVertDiff(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *target) {
  mm::Vec3 position;
  mm::Vec3 targetPosition;
  f32 diff = FLT_MAX;
  if (Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION) && Misc::GetObjectTransform(target, targetPosition, Misc::TRANS_TYPE_POSITION)) {
    diff = targetPosition.y - position.y;
  }

  return diff;
}

int Utility::AI_GetEatTargetCharacterID(gf::GF_OBJ_HANDLE *handle, f32 range) {
  mm::Vec3 position;
  if (!Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
    return -1;
  }

  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, CHECK_CHR_NUM_MODE_FRIEND, CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE | CHARACTER_LIST_EXCLUDE_SELF) < 1) {
    return -1;
  }

  CharacterManager *characterManager = CharacterManager::get();
  int nearest = -1;
  f32 nearestDistance = FLT_MAX;
  for (u8 id : list) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->IsEatTarget()) {
      mm::Vec3 targetPosition;
      Misc::GetObjectTransform(character->unknown118, targetPosition, Misc::TRANS_TYPE_POSITION);
      f32 x = targetPosition.x - position.x;
      f32 y = targetPosition.y - position.y;
      f32 z = targetPosition.z - position.z;
      f32 distance = sqrtf(x * x + y * y + z * z) - parameter->unknown2c;
      if (distance > range) {
        continue;
      }

      if (distance < nearestDistance) {
        nearestDistance = distance;
        nearest = id;
      }
    }
  }

  if (nearest < 0) {
    return -1;
  }

  return AI_ConversionID_BtltoAI(nearest);
}

int Utility::AI_GetEnemyNum() {
  int count = 0;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character != nullptr && !character->IsBlade() && !character->IsDead(0) && character->IsBattle()) {
      count++;
    }
  }

  return count;
}

int Utility::AI_GetPlayerNum() {
  int count = 0;
  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character != nullptr && !character->IsBlade() && !character->IsDead(0) && character->IsBattle()) {
      count++;
    }
  }

  return count;
}

int Utility::AI_GetAimCharacterNum(gf::GF_OBJ_HANDLE *handle) {
  mm::mtl::FixedVector<u8, 90> list;
  int count = 0;
  if (GetCharacterList(list, handle, CHECK_CHR_NUM_MODE_ENEMY, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE) > 0) {
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      if (characterManager->GetCharacterConst(id)->unknown120 == handle) {
        count++;
      }
    }
  }

  return count;
}

int Utility::AI_GetTargetedCharacterID(gf::GF_OBJ_HANDLE *handle) {
  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, CHECK_CHR_NUM_MODE_ENEMY, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE) < 1) {
    return -1;
  }

  mm::Vec3 position;
  if (!Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
    return -1;
  }

  auto end = list.end();
  CharacterManager *characterManager = CharacterManager::get();
  int nearest = -1;
  f32 nearestDistance = FLT_MAX;
  for (auto it = list.begin(); it != end; ++it) {
    u8 id = *it;
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (character->unknown120 == handle) {
      mm::Vec3 attackerPosition;
      Misc::GetObjectTransform(character->unknown118, attackerPosition, Misc::TRANS_TYPE_POSITION);
      f32 distance = Misc::CalcSquareLength(attackerPosition, position);
      if (distance < nearestDistance) {
        nearestDistance = distance;
        nearest = id;
      }
    }
  }

  if (nearest < 0) {
    return -1;
  }

  return AI_ConversionID_BtltoAI(nearest);
}

int Utility::AI_GetAimPlayerCharacterID(gf::GF_OBJ_HANDLE *handle, int aiId) {
  mm::Vec3 position;
  if (!Misc::GetObjectTransform(handle, position, Misc::TRANS_TYPE_POSITION)) {
    return -1;
  }

  int nearest = -1;
  f32 nearestDistance = FLT_MAX;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character == nullptr || character->IsBlade() || character->IsDead(0) || !character->IsBattle() || character->unknown120 == gf::unknown020) {
      continue;
    }

    int targetId = CharacterManager::get()->SearchCharacter(character->unknown120);
    if (targetId < 0) {
      continue;
    }

    BattleCharacter *target = CharacterManager::get()->GetCharacterConst(targetId);
    if (target == nullptr || !target->IsPlayer() || (aiId >= 0 && AI_ConversionID_AItoBtl(aiId) != targetId)) {
      continue;
    }

    mm::Vec3 attackerPosition;
    Misc::GetObjectTransform(character->unknown118, attackerPosition, Misc::TRANS_TYPE_POSITION);
    f32 distance = Misc::CalcSquareLength(attackerPosition, position);
    if (distance < nearestDistance) {
      nearestDistance = distance;
      nearest = character->unknownf7e;
    }
  }

  if (nearest < 0) {
    return -1;
  }

  return AI_ConversionID_BtltoAI(nearest);
}

int Utility::AI_GetFightComboID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return character->GetCharacterParameterConst(true)->GetFightComboDataConst()->unknown00;
}

int Utility::AI_GetElementalComboID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return character->GetCharacterParameterConst(true)->unknown5a5;
}

int Utility::AI_GetReactionID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return character->unknown10c6_0;
}

int Utility::AI_GetStamp(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || character->IsDead(0)) {
    return 0;
  }

  return character->unknown11d8;
}

int Utility::AI_GetStampCharacterID(int stamp) {
  for (int id = 0; id < CHARACTER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character == nullptr || character->IsDead(0)) {
      continue;
    }

    if (character->unknown11d8 == stamp) {
      return AI_GetCharacterAIID(character);
    }
  }

  return -1;
}

f32 Utility::AI_GetHpPercent(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  f32 percent = 0.0f;
  if (character != nullptr && !character->IsDead(0)) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      f32 hp = parameter->GetHP();
      u32 maxHp = parameter->GetMaxHP();
      if (maxHp != 0) {
        percent = hp >= maxHp ? 100.0f : hp / maxHp * 100.0f;
      }
    }
  }

  return percent;
}

u32 Utility::AI_GetLevel(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr && !character->IsDead(0)) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      return parameter->GetLevel();
    }
  }

  return 0;
}

int Utility::AI_GetAttribute(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr && !character->IsDead(0)) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      return parameter->GetAttribute();
    }
  }

  return 0;
}

int Utility::AI_GetRescueTargetCharacterID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    gf::GF_OBJ_HANDLE *target = character->GetRescueTarget();
    if (target != gf::unknown020) {
      return AI_GetCharacterAIID(target);
    }
  }

  return -1;
}

int Utility::AI_GetBackAttackerCharacterID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return -1;
  }

  return AI_ConversionID_BtltoAI(character->unknown10fe);
}

bool Utility::AI_StartActionRescue(gf::GF_OBJ_HANDLE *handle, int aiId) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    int target = AI_ConversionID_AItoBtl(aiId);
    if (target >= 0 && character->IsProcAI(false)) {
      return character->AI_Rescue(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), target);
    }
  }

  return false;
}

void Utility::AI_StartActionEscape(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->StartBackHome();
  }
}

bool Utility::AI_StartActionArts(gf::GF_OBJ_HANDLE *handle, int slot, int aiId) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  int target = -1;
  if (aiId >= 0) {
    target = AI_ConversionID_AItoBtl(aiId);
    if (target < 0) {
      return false;
    }
  }

  if (!character->IsProcAI(false) || !character->AI_Arts(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), slot)) {
    return false;
  }

  character->unknown10c8 = target;
  return true;
}

bool Utility::AI_StartActionArtsByID(gf::GF_OBJ_HANDLE *handle, int arts, int aiId) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  int slot = character->GetArtsSlotIndex(arts);
  if (slot < 0) {
    return false;
  }

  return AI_StartActionArts(handle, slot, aiId);
}

bool Utility::AI_StartActionAttack(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr && character->IsProcAI(false)) {
    return character->AI_Attack(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false);
  }

  return false;
}

bool Utility::AI_StartActionBladeChange(gf::GF_OBJ_HANDLE *handle, int blade) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr && character->IsProcAI(false)) {
    return character->AI_BladeChange(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), blade);
  }

  return false;
}

bool Utility::AI_IsAngry(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  return character != nullptr && character->IsAngry();
}

bool Utility::IsEnableEventStart() {
  if (TalkManager::get()->IsPlayingEnemyVoice()) {
    return false;
  }
  if (BladeArtsManager::get()->unknown198 >= 1) {
    return false;
  }
  if (SpAttackManager::get()->unknown208 >= 1) {
    return false;
  }
  if (BladeChangeManager::get()->IsProcDisableCancel()) {
    return false;
  }

  if (BattleGlobal::get()->unknown5b38.get() != nullptr) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(false)) {
    return false;
  }
  if (BattleGlobal::get()->IsJinglePlaying()) {
    return false;
  }
  if (!BattleGlobal::get()->unknown65de_10 && CharacterManager::get()->IsExistHomuri()) {
    return false;
  }
  return true;
}

void Utility::AI_SetAngry(gf::GF_OBJ_HANDLE *handle, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->SetAngry(true, time);
  }
}

void Utility::AI_EndAngry(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->SetAngry(false, -1.0f);
  }
}

bool Utility::AI_TurnTarget(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || !character->IsEnableTurnAI()) {
    return false;
  }

  character->TurnTarget(false, false, true);
  return true;
}

bool Utility::AI_TurnDirection(gf::GF_OBJ_HANDLE *handle, const mm::Vec3 &direction) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || !character->IsEnableTurnAI()) {
    return false;
  }

  mm::Vec3 normalized = direction;
  Misc::NormalizeXZ(normalized);
  character->TurnDirection(normalized, false, true);
  return true;
}

void Utility::AI_SetUseNavi(gf::GF_OBJ_HANDLE *handle, bool isUseNavi) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->unknown11e3_2 = isUseNavi;
  }
}

bool Utility::AI_StartMovePosition(gf::GF_OBJ_HANDLE *handle, const mm::Vec3 &position, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = 0.0f;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_POSITION;
  param.unknown10 = &position;
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveTarget(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveFront(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_FRONT;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveSide(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_SIDE;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveLeft(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_LEFT;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveRight(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_RIGHT;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveBack(gf::GF_OBJ_HANDLE *handle, int aiId, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_BACK;
  param.unknown18 = AI_GetCharacterHandle(aiId);
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveFriendBack(gf::GF_OBJ_HANDLE *handle, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, CHECK_CHR_NUM_MODE_FRIEND, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE | CHARACTER_LIST_EXCLUDE_SELF) < 1) {
    return false;
  }

  mm::Vec3 position = character->unknown10;
  CharacterManager *characterManager = CharacterManager::get();
  gf::GF_OBJ_HANDLE *friendHandle = gf::unknown020;
  f32 nearestLength = FLT_MAX;
  for (u8 id : list) {
    BattleCharacter *friendCharacter = characterManager->GetCharacterConst(id);
    mm::Vec3 friendPosition;
    Misc::GetObjectTransform(friendCharacter->unknown118, friendPosition, Misc::TRANS_TYPE_POSITION);
    f32 length = Misc::CalcSquareLength(friendPosition, position);
    if (length < nearestLength) {
      nearestLength = length;
      friendHandle = friendCharacter->unknown118;
    }
  }

  if (friendHandle == gf::unknown020) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_BACK;
  param.unknown18 = friendHandle;
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveSatellite(gf::GF_OBJ_HANDLE *handle, bool isClockwise, f32 frame) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = 0.0f;
  param.unknown04 = frame * FRAME_TO_SECOND;
  param.unknown08 = isClockwise ? BattleCharacter::MOVE_TYPE_SATELLITE_CLOCKWISE : BattleCharacter::MOVE_TYPE_SATELLITE_COUNTERCLOCKWISE;
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMoveBackward(gf::GF_OBJ_HANDLE *handle, f32 distance, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = distance;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_BACKWARD;
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

bool Utility::AI_StartMovePosBackward(gf::GF_OBJ_HANDLE *handle, mm::Vec3 &position, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  mm::Vec3 destination;
  if (Misc::CalcDirectionXZ(character->unknown10, position, destination)) {
    destination *= POS_BACKWARD_DISTANCE;
    destination += position;
  } else {
    destination = position;
  }

  BattleCharacter::AI_MOVE_PARAM param;
  param.unknown00 = 0.0f;
  param.unknown04 = time;
  param.unknown08 = BattleCharacter::MOVE_TYPE_BACKWARD;
  param.unknown10 = &destination;
  if (!character->IsProcAI(true)) {
    return false;
  }

  return character->AI_Move(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, &param);
}

void Utility::AI_MoveStop(gf::GF_OBJ_HANDLE *handle, bool isImmediate) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->MoveStop(isImmediate);
  }
}

bool Utility::AI_IsDestruct(gf::GF_OBJ_HANDLE *handle) { return false; }

int Utility::AI_GetTargetDirection(gf::GF_OBJ_HANDLE *handle, gf::GF_OBJ_HANDLE *target) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(target);
  if (character == nullptr) {
    return 0;
  }

  bool isOut;
  u8 position = character->CheckAttackPosition(handle, false, &isOut);
  if (isOut) {
    return 0;
  }

  return position < 4 ? position + 1 : 0;
}

int Utility::AI_CheckCharacterNum(gf::GF_OBJ_HANDLE *handle, int direction, CHECK_CHR_NUM_MODE mode) {
  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, mode, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE | CHARACTER_LIST_EXCLUDE_SELF) < 1) {
    return 0;
  }

  int position = direction >= 1 && direction <= 4 ? direction - 1 : -1;
  CharacterManager *characterManager = CharacterManager::get();
  int count = 0;
  for (u8 id : list) {
    bool isOut;
    u8 attackPosition = characterManager->GetCharacterConst(id)->CheckAttackPosition(handle, false, &isOut);
    if (!isOut && attackPosition == position) {
      count++;
    }
  }

  return count;
}

int Utility::AI_CheckHpRateCharacterNum(gf::GF_OBJ_HANDLE *handle, int percent, CHECK_CHR_NUM_MODE mode) {
  mm::mtl::FixedVector<u8, 90> list;
  if (GetCharacterList(list, handle, mode, CHARACTER_LIST_BATTLE | CHARACTER_LIST_ALIVE | CHARACTER_LIST_EXCLUDE_BLADE) < 1) {
    return 0;
  }

  f32 rate = percent * 0.01f;
  CharacterManager *characterManager = CharacterManager::get();
  int count = 0;
  for (u8 id : list) {
    const CharacterParameter *parameter = characterManager->GetCharacterConst(id)->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      count += parameter->GetHPRate() <= rate;
    }
  }

  return count;
}

int Utility::AI_GetDeadCharacterNum(gf::GF_OBJ_HANDLE *handle, CHECK_CHR_NUM_MODE mode) {
  mm::mtl::FixedVector<u8, 90> list;
  return GetCharacterList(list, handle, mode, CHARACTER_LIST_BATTLE | CHARACTER_LIST_DEAD | CHARACTER_LIST_EXCLUDE_BLADE | CHARACTER_LIST_EXCLUDE_SELF);
}

void Utility::AI_AddKizuna(gf::GF_OBJ_HANDLE *handle, int kizuna) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->AddKizuna(kizuna);
  }
}

int Utility::AI_GetKizunaStage(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return character->GetKizunaStage(nullptr);
}

int Utility::AI_GetSpAttackLevel(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }
  const GROUP_DATA *group = character->GetGroupDataConst();
  if (group == nullptr) {
    return 0;
  }
  if (!group->unknown105_5) {
    return 0;
  }
  int slot = group->unknown101;
  if (slot < 0) {
    return 0;
  }
  if (slot == SP_ATTACK_LEVEL_4_SLOT) {
    return 4;
  }
  return slot + 1;
}

bool Utility::AI_StartSpAttack(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr && character->IsProcAI(false)) {
    return character->AI_SpAttack(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), false, false);
  }

  return false;
}

bool Utility::AI_IsEnableSpAttack(gf::GF_OBJ_HANDLE *handle, int level) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    if (level != 0 && AI_GetSpAttackLevel(handle) != level) {
      return false;
    }
    if (character->IsProcAI(false)) {
      return character->AI_SpAttack(static_cast<BattleCharacter::ACTION_ID>(character->unknown107c), true, false);
    }
  }

  return false;
}

bool Utility::AI_IsBattleOpening(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  bool isBattleOpening = false;
  if (character != nullptr) {
    isBattleOpening = character->unknown11e3_3;
    character->unknown11e3_3 = false;
  }

  return isBattleOpening;
}

bool Utility::AI_IsInAttackRange(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  return character != nullptr && character->IsInAttackRange(-1, nullptr);
}

void Utility::SomebodyPraise(int id, bool isPartyPraise, bool isSpecialPraise) {
  CharacterManager *characterManager = CharacterManager::get();
  BattleCharacter *character = characterManager->GetCharacterConst(id);
  if (character == nullptr) {
    return;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }

  BattleCharacter *speakers[5];
  int count = 0;
  if (!isPartyPraise && !isSpecialPraise) {
    if (!parameter->unknown5df_6) {
      BattleCharacter *buddy = characterManager->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr && buddy->IsEnableSpeakVoice()) {
        speakers[count++] = buddy;
      }
    }
  }
  if (parameter->IsPlayerParameter()) {
    int partyId = parameter->unknown1c;
    for (int party = 0; party < 3; party++) {
      if (party == partyId) {
        continue;
      }
      BattleCharacter *driver = characterManager->GetCharacterConst(gf::GfGameParty::getHandleDriver(party));
      if (driver != nullptr && driver->IsEnableSpeakVoice()) {
        speakers[count++] = driver;
      }
    }
  }

  if (count != 0) {
    BattleCharacter *speaker = speakers[0];
    if (count != 1) {
      speaker = speakers[ml::mtRand(count)];
    }
    if (isSpecialPraise) {
      TalkManager::get()->NotifyTrigger(speaker->unknownf7d, static_cast<TalkManager::TRIGGER>(0x30), 0, 0);
    } else {
      TalkManager::get()->NotifyTrigger(speaker->unknownf7d, static_cast<TalkManager::TRIGGER>(0x15), 0, 0);
    }
  }
}

bool Utility::AI_CheckState(gf::GF_OBJ_HANDLE *handle, CHECK_STATE state, int value) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  switch (state) {
  case 0:
    return character->IsBattle();
  case 1:
    return character->unknown107c == BattleCharacter::ACTION_ID_ARTS;
  case 2: {
    bool isMatch = character->unknown10c6_0 == value;
    if (!(value > 0)) {
      isMatch = character->unknown10c6_0 != 0;
    }
    return isMatch;
  }
  case 3:
    return character->IsDead(0);
  case 4:
    return BladeChangeManager::get()->IsRegister(handle);
  case 5:
    return character->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS;
  case 6:
    return character->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK;
  case 7:
    return character->IsRescue();
  case 8:
    return ChainAttackManager::get()->IsProc(false);
  case 9:
    return !character->unknowndb4_7;
  case 10:
    return character->IsMove();
  case 11:
    return character->unknownf86 > 0x98;
  case 12: {
    const mm::Vec3 &position = character->unknown10;
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    f32 depth = parameter != nullptr ? parameter->unknown30 * 1.5f : 3.0f;
    return Misc::IsInWater(position, depth);
  }
  case 13:
    return character->unknown10d0 > 0.0f;
  case 14:
    return character->IsProcAI(false);
  case 15:
    return character->IsScout();
  default:
    return false;
  }
}

bool Utility::AI_IsEnableArts(gf::GF_OBJ_HANDLE *handle, int slot, int aiId) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  return character->IsEnableArts(-1, slot, 0, AI_GetCharacterHandle(aiId)) == 0;
}

bool Utility::AI_IsEnableArtsByID(gf::GF_OBJ_HANDLE *handle, int arts, int aiId) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return false;
  }

  int slot = character->GetArtsSlotIndex(arts);
  if (slot < 0) {
    return false;
  }

  return AI_IsEnableArts(handle, slot, aiId);
}

int Utility::AI_SearchVoiceCodeCharacter(int voiceCode) {
  CharacterManager *characterManager = CharacterManager::get();
  for (int id = 0; id < CHARACTER_COUNT; id++) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    if (character != nullptr && atoi(character->unknownc58.c_str()) == voiceCode) {
      return AI_GetCharacterAIID(character);
    }
  }

  return -1;
}

int Utility::AI_GetVoiceCode(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return atoi(character->unknownc58.c_str());
}

void Utility::AI_PlayVoice(gf::GF_OBJ_HANDLE *handle, int voice) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    TalkManager::get()->PlayVoice(character->unknownf7d, voice);
  }
}

int Utility::AI_GetPlayVoiceID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return TalkManager::get()->GetPlayVoiceID(character->unknownf7d);
}

void Utility::AI_AddBladeArtsRecast(gf::GF_OBJ_HANDLE *handle, f32 recast, bool isRate) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return;
  }
  if (character->IsDriver()) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    character = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (character == nullptr) {
      return;
    }
  }
  character->AddRecast(recast, isRate, -1);
}

void Utility::AI_SetBladeArtsRecastByLevel(gf::GF_OBJ_HANDLE *handle, int level, bool isDecrease) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return;
  }
  if (character->IsDriver()) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    character = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
    if (character == nullptr) {
      return;
    }
  }
  character->SetSpAttackRecastByLevel(level, isDecrease);
}

bool Utility::AI_IsBuff(gf::GF_OBJ_HANDLE *handle, int buff) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    CharacterParameter *parameter = character->GetCharacterParameter(true);
    if (parameter != nullptr) {
      return parameter->IsBuff(buff);
    }
  }

  return false;
}

bool Utility::AI_IsProcSpAttack() { return SpAttackManager::get()->unknown208 > 0; }

int Utility::AI_GetBdatID(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return 0;
  }

  return character->unknowncc8;
}

bool Utility::AI_GetCharacterGimmickPoint(gf::GF_OBJ_HANDLE *handle, mm::Vec3 &position) { return gf::GfGameUtil::getGmkTargetPointPos(position, handle); }

bool Utility::AI_GetGimmickPoint(mm::Vec3 &position, u32 gimmick) { return gf::GfGameUtil::getGmkTargetPointPos(position, gimmick); }

void Utility::AI_SetScout(gf::GF_OBJ_HANDLE *handle, bool isScout) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->SetScout(isScout);
  }
}

void Utility::AI_SetSuperArmor(gf::GF_OBJ_HANDLE *handle, f32 time) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->SetSuperArmorTime(time);
  }
}

bool Utility::AI_IsEnableButtonChallenge() {
  if (!BattleGlobal::get()->unknown65de_0 || !BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }

  if (ChainAttackManager::get()->IsProc(false)) {
    return false;
  }

  if (BladeArtsManager::get()->unknown198 < 1 && SpAttackManager::get()->unknown208 < 1) {
    return !BattleGlobal::get()->unknown5e8.IsProc();
  }
  return false;
}

bool Utility::AI_RegisterButtonChallenge(int challenge, bool isSuccess) {
  if (!BattleGlobal::get()->unknown65de_0 || !BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }

  if (ChainAttackManager::get()->IsProc(false)) {
    return false;
  }

  if (BladeArtsManager::get()->unknown198 >= 1 || SpAttackManager::get()->unknown208 >= 1 || BattleGlobal::get()->unknown5e8.IsProc()) {
    return false;
  }

  ButtonChallenge::BUTTON_CHALLENGE_PARAM param;
  param.unknown00_0 = isSuccess ? 0xdf : 0xde;
  param.unknown01_6 = challenge & 0x3fff;
  param.unknown03_4 = ButtonChallenge::TYPE_ENEMY;
  param.unknown0c = CharacterManager::get()->unknown65488;
  BattleGlobal::get()->unknown5e8.Start(param);
  return true;
}

int Utility::AI_GetButtonChallengeResult() {
  ButtonChallenge &challenge = BattleGlobal::get()->unknown5e8;
  if (challenge.IsProc() && challenge.unknown18.unknown03_4 == ButtonChallenge::TYPE_ENEMY) {
    return BUTTON_CHALLENGE_RESULT_PROC;
  }
  return challenge.IsEnemyChallengeSuccess() ? BUTTON_CHALLENGE_RESULT_SUCCESS : BUTTON_CHALLENGE_RESULT_FAILURE;
}

int Utility::AI_EnemyKillNum() { return BattleGlobal::get()->unknown5b8e; }

bool Utility::AI_IsKillChild() { return BattleGlobal::get()->unknown65e1_0; }

bool Utility::AI_IsBenkeiWeather() { return DataManager::get()->IsSpecialEffects(SPECIAL_EFFECT_BENKEI_WEATHER); }

f32 Utility::GetBladeCoolTime(int blade) {
  gf::DataParamAcc acc(4, blade, gf::GIMMICK_TYPE_UNKNOWN_0);
  f32 coolTime = static_cast<f32>(acc.getCoolTime());
  int trust = gf::GfDataBlade::getTrustRank(blade);
  if (trust != 0) {
    coolTime += static_cast<s16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_IDEA_TABLE), "BladeChangeRev", trust, 5));
  }

  coolTime *= FRAME_TO_SECOND;
  mm::mtl::FixedVector<u16, 64> enhances;
  {
    mm::mtl::FixedVector<u16, 64> orbEnhances;
    gf::GfDataBlade::getEquipOrbEnance(orbEnhances, blade);
    for (const u16 *it = orbEnhances.begin(); it != orbEnhances.end(); ++it) {
      enhances.push_back(*it);
    }
  }

  gf::GfBdatBtl *bdatBtl = gf::GfBdatBtl::get();
  for (int i = 0; i < 3; i++) {
    gf::unknown109 *skill = gf::GfDataBlade::getSkill(blade, i);
    if (skill->unknown03 != 0 && skill->unknown00 != 0) {
      int enhance = bdatBtl->getBTL_Skill_BlEnhance(skill->unknown00, skill->unknown03 - 1);
      if (enhance != 0) {
        enhances.push_back(enhance);
      }
    }
  }

  f32 reduceRate = 0.0f;
  for (u16 enhance : enhances) {
    ENHANCE_EFFECT_DATA data;
    if (DataManager::GetEnhanceData(enhance, data, false) && data.unknown00 == ENHANCE_COOL_TIME_UNKNOWN_256) {
      reduceRate += data.unknown08 * 0.01f;
    }
  }
  if (reduceRate != 0.0f) {
    f32 rate = 1.0f - reduceRate;
    coolTime *= __builtin_fmaxf(rate, 0.0f);
  }
  return coolTime;
}

int Utility::AI_GetArtsEnemyNum() {
  int count = 0;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character != nullptr && !character->IsBlade() && !character->IsDead(0) && character->IsBattle() &&
        (character->unknown107c == BattleCharacter::ACTION_ID_ARTS || character->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS ||
         character->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK)) {
      count++;
    }
  }
  return count;
}

int Utility::AI_GetArtsPlayerNum() {
  int count = 0;
  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (character != nullptr && !character->IsBlade() && !character->IsDead(0) && character->IsBattle() &&
        (character->unknown107c == BattleCharacter::ACTION_ID_ARTS || character->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS ||
         character->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK)) {
      count++;
    }
  }
  return count;
}

int Utility::AI_GetAutoAttackState(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr || character->unknown107c != BattleCharacter::ACTION_ID_ATTACK || !character->unknown1106_0) {
    return 0;
  }
  return mm::clamp(character->unknown10fa + 1, 0, 3);
}

} // namespace btl
