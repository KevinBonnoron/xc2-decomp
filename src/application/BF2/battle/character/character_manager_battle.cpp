#include "battle/character/character_manager_battle.h"

#include "battle/battle_global.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/talk_manager_battle.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/object/gf_menu_obj_exp_get.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_math.h"

namespace btl {

constexpr int BOSS_DEAD_STATE_UNKNOWN_2 = 2; // Inferred role: no boss is in its death animation; original name unknown.

CharacterManager::CharacterManager() : unknown65488(CHARACTER_COUNT) {
  for (int i = 0; i < CHARACTER_PLAYER_COUNT; i++) {
    unknown65489[i] = 0xff;
  }

  for (int i = 0; i < CHARACTER_COUNT - CHARACTER_PLAYER_COUNT; i++) {
    unknown6549d[i] = 0xff;
  }
}

CharacterManager::~CharacterManager() {}

void CharacterManager::Create() {
  // __LINE__ must be 71 as in the original file: its value changes the instruction order.
#line 71
  CharacterManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) CharacterManager();
  manager->Initialize();
}

void CharacterManager::Initialize() {}

void CharacterManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void CharacterManager::Finalize() {}

int CharacterManager::SearchCharacter(gf::GF_OBJ_HANDLE *handle) const {
  if (handle == gf::unknown020) {
    return -1;
  }

  int low = 0;
  int high = static_cast<int>(unknown65420.size()) - 1;
  while (low <= high) {
    int middle = (low + high) >> 1;
    u8 id = unknown65420[middle];
    gf::GF_OBJ_HANDLE *middleHandle = unknown20[id].unknown00.unknown118;
    if (middleHandle == handle) {
      return id;
    }

    if (middleHandle > handle) {
      high = middle - 1;
    } else {
      low = middle + 1;
    }
  }

  return -1;
}

int CharacterManager::Register(gf::GF_OBJ_HANDLE *handle, bool isEnemy) {
  int registered = SearchCharacter(handle);
  if (registered >= 0) {
    return registered;
  } else {
    int last = isEnemy ? CHARACTER_COUNT - 1 : CHARACTER_PLAYER_COUNT - 1;
    int first = isEnemy ? CHARACTER_PLAYER_COUNT : 0;
    for (int id = first; id <= last; id++) {
      if (!unknown20[id].unknown11f0) {
        unknown20[id].unknown11f0 = true;
        for (u8 *it = unknown65420.begin(); it != unknown65420.end(); it++) {
          const BattleCharacter *character = GetCharacterConst(*it);
          if (character->unknown118 > handle) {
            unknown65420.insert(it, id);
            unknown20[id].unknown00.Initialize(handle, id);
            return id;
          }
        }
        unknown65420.push_back(id);
        unknown20[id].unknown00.Initialize(handle, id);
        return id;
      }
    }
  }

  return -1;
}

void CharacterManager::Release(gf::GF_OBJ_HANDLE *handle) {
  int id = SearchCharacter(handle);
  if (id >= 0) {
    Release(id, handle);
  }
}

void CharacterManager::Release(int id, gf::GF_OBJ_HANDLE *handle) {
  if (handle != gf::unknown020 && unknown20[id].unknown00.unknown118 != handle) {
    return;
  }

  BattleCharacter &character = unknown20[id].unknown00;
  int aiId = character.unknownf7e;
  if (aiId >= 0) {
    character.unknownf7e = -1;
    SetAiChrTable(-1, aiId, character.IsPlayer());
  }
  character.Initialize(gf::unknown020, -1);
  unknown20[id].unknown11f0 = false;
  for (u8 *it = unknown65420.begin(); it != unknown65420.end(); it++) {
    if (*it == id) {
      unknown65420.erase(it);
      break;
    }
  }
}

void CharacterManager::SetAiChrTable(int id, int aiId, bool isPlayer) {
  u8 value = id < 0 ? -1 : id;
  if (isPlayer) {
    unknown65489[aiId] = value;
  } else {
    unknown6549d[aiId] = value;
  }
}

BattleCharacter *CharacterManager::GetCharacterConst(gf::GF_OBJ_HANDLE *handle) const {
  int id = SearchCharacter(handle);
  if (id < 0) {
    return nullptr;
  }

  return const_cast<BattleCharacter *>(&unknown20[id].unknown00);
}

BattleCharacter *CharacterManager::GetCharacterConst(int id) const {
  if (id >= 0 && id < CHARACTER_COUNT) {
    return unknown20[id].unknown11f0 ? const_cast<BattleCharacter *>(&unknown20[id].unknown00) : nullptr;
  }

  return nullptr;
}

gf::GF_OBJ_HANDLE *CharacterManager::GetCharacterHandle(int id) const {
  const BattleCharacter *character = GetCharacterConst(id);
  if (character == nullptr) {
    return gf::unknown020;
  }

  return character->unknown118;
}

BattleCharacter *CharacterManager::GetControlCharacter() {
  if (unknown65488 >= CHARACTER_COUNT) {
    return nullptr;
  }

  return unknown20[unknown65488].unknown11f0 ? &unknown20[unknown65488].unknown00 : nullptr;
}

int CharacterManager::GetCharacterIDByAiChrID(int aiId, bool isPlayer) const {
  if (isPlayer) {
    u8 id = unknown65489[aiId];
    return id == 0xff ? -1 : id;
  }
  u8 id = unknown6549d[aiId];
  return id == 0xff ? -1 : id;
}

bool CharacterManager::IsControlCharacter(gf::GF_OBJ_HANDLE *handle) {
  if (unknown65488 >= CHARACTER_COUNT) {
    return false;
  }

  const BattleCharacter *character = unknown20[unknown65488].unknown11f0 ? &unknown20[unknown65488].unknown00 : nullptr;
  return character != nullptr && character->unknown118 == handle;
}

BattleCharacter *CharacterManager::GetBattleEnemyCharacter(bool isAlive, bool isExcludeBlade) {
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    BattleCharacter &character = unknown20[id].unknown00;
    if (!character.IsBattle()) {
      continue;
    }
    if (isExcludeBlade && character.IsBlade()) {
      continue;
    }
    if (isAlive && character.IsDead(0)) {
      continue;
    }
    return &character;
  }

  return nullptr;
}

int CharacterManager::GetAliveBossNum() const {
  int num = 0;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    const BattleCharacter &character = unknown20[id].unknown00;
    const CharacterParameter *parameter = character.GetCharacterParameterConst(true);
    if (parameter == nullptr || !parameter->unknown5df_1 || parameter->m_invalidTarget || character.IsDead(0)) {
      continue;
    }

    num += parameter->IsBoss();
  }

  return num;
}

int CharacterManager::GetBattleEnemyMaxLevel(bool includeNamed) const {
  int maxLevel = 0;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    const BattleCharacter *character = GetCharacterConst(id);
    if (character == nullptr) {
      continue;
    }

    const CharacterParameter *parameter = character->GetCharacterParameterConst(false);
    if (parameter == nullptr || !parameter->unknown5df_1 || character->IsDead(0)) {
      continue;
    }

    int level = parameter->GetLevel();
    if (includeNamed && parameter->IsNamed()) {
      level += 15;
    }
    if (maxLevel <= level) {
      maxLevel = level;
    }
  }

  return maxLevel;
}

bool CharacterManager::IsCharacterDead(int id) const {
  if (id < 0 || id >= CHARACTER_COUNT || !unknown20[id].unknown11f0) {
    return true;
  }

  return unknown20[id].unknown00.IsDead(0);
}

bool CharacterManager::IsCharacterDead(gf::GF_OBJ_HANDLE *handle) const { return IsCharacterDead(SearchCharacter(handle)); }

void CharacterManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void CharacterManager::PreUpdateProc(const fw::UpdateInfo &updateInfo) {
  bool isExist = false;
  for (u8 id : unknown65420) {
    BattleCharacter &character = unknown20[id].unknown00;
    character.PreManagerUpdate(updateInfo);
    bool isEnemy = character.IsEnemy();
    if (!isExist && isEnemy) {
      gf::QuestID quest = gf::GfQuestUtil::getCurrentEnemyWithEvent(character.unknowncc8);
      isExist = quest.empty();
    }
  }
  BattleGlobal::get()->unknown65de_3 = isExist;
}

void CharacterManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void CharacterManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  AssignAiChrID();
  int controlId = -1;
  for (u8 id : unknown65420) {
    BattleCharacter &character = unknown20[id].unknown00;
    character.ManagerUpdate(updateInfo);
    if (controlId < 0 && character.IsControlCharacter()) {
      controlId = id;
    }
  }
  unknown65488 = controlId >= 0 ? controlId : CHARACTER_COUNT;
}

void CharacterManager::AssignAiChrID() {
  bool isBattle = false;
  for (u8 id : unknown65420) {
    if (unknown20[id].unknown00.IsBattle()) {
      isBattle = true;
      break;
    }
  }

  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    BattleCharacter &character = unknown20[id].unknown00;
    int aiId = character.unknownf7e;
    if (isBattle) {
      if (aiId >= 0) {
        continue;
      }
      const CharacterParameter *parameter = character.GetCharacterParameterConst(true);
      if (parameter == nullptr) {
        continue;
      }
      int partyId = parameter->unknown1c;
      if (character.IsBlade()) {
        for (int slot = 0; slot < 5; slot++) {
          if (gf::GfGameParty::getHandleBlade(partyId, slot) == character.unknown118) {
            aiId = partyId * 5 + slot + 3;
            break;
          }
        }
      } else {
        aiId = partyId;
      }
      if (aiId >= 0) {
        character.unknownf7e = aiId;
        SetAiChrTable(id, aiId, true);
      }
    } else if (aiId >= 0) {
      character.unknownf7e = -1;
      SetAiChrTable(-1, aiId, true);
    }
  }

  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    BattleCharacter &character = unknown20[id].unknown00;
    int aiId = character.unknownf7e;
    if (isBattle) {
      if (aiId < 0) {
        character.unknownf7e = id - CHARACTER_PLAYER_COUNT;
        SetAiChrTable(id, id - CHARACTER_PLAYER_COUNT, false);
      }
    } else if (aiId >= 0) {
      character.unknownf7e = -1;
      SetAiChrTable(-1, aiId, false);
    }
  }
}

void CharacterManager::PostUpdate(const fw::UpdateInfo &updateInfo) { get()->PostUpdateProc(updateInfo); }

void CharacterManager::PostUpdateProc(const fw::UpdateInfo &updateInfo) {
  bool isScout = false;
  for (u8 id : unknown65420) {
    BattleCharacter &character = unknown20[id].unknown00;
    character.PostManagerUpdate(updateInfo);
    if (character.IsPlayer()) {
      character.UpdateHateRingData();
    } else if (!isScout) {
      isScout = character.IsScout();
    }
  }
  BattleGlobal::get()->unknown65e0_4 = isScout;
  for (u8 id : unknown65420) {
    if (unknown20[id].unknown00.IsEnemy()) {
      unknown20[id].unknown00.UpdateHateRingData();
    }
  }
}

bool CharacterManager::IsExistAlivePlayer() const {
  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    if (unknown20[id].unknown11f0 && !unknown20[id].unknown00.IsBlade() && !unknown20[id].unknown00.IsDead(0)) {
      return true;
    }
  }

  return false;
}

bool CharacterManager::IsExistEnArrange(u32 enemy) const {
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (unknown20[id].unknown11f0 && static_cast<u32>(unknown20[id].unknown00.unknowncc8) == enemy && unknown20[id].unknown00.IsBattle()) {
      return true;
    }
  }

  return false;
}

bool CharacterManager::IsExistHikariSp() const {
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    const CharacterParameter *parameter = unknown20[id].unknown00.GetCharacterParameterConst(false);
    if (parameter != nullptr && parameter->IsInvalidHikariSp() && parameter->unknown5df_1 && !unknown20[id].unknown00.IsDead(0)) {
      return true;
    }
  }

  return false;
}

bool CharacterManager::IsExistAlwaysKakusei() const {
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    const CharacterParameter *parameter = unknown20[id].unknown00.GetCharacterParameterConst(false);
    if (parameter != nullptr && parameter->IsAlwaysKakusei() && parameter->unknown5df_1 && !unknown20[id].unknown00.IsDead(0)) {
      return true;
    }
  }

  return false;
}

void CharacterManager::BattleEndInitialize() {
  for (u8 id : unknown65420) {
    BattleCharacter &character = unknown20[id].unknown00;
    if (character.IsBlade() || (character.IsEnemy() && character.IsDead(0))) {
      continue;
    }
    character.BattleEndInitialize();
  }
}

bool CharacterManager::IsExistBattleEnemy(bool *isAngry, gf::GF_OBJ_HANDLE *exclude, bool isIncludeAngry) const {
  bool isExist = false;
  bool angry = false;
  bool isCheckAngry = isAngry != nullptr;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    const BattleCharacter &character = unknown20[id].unknown00;
    if (character.unknown118 == exclude) {
      continue;
    }
    const CharacterParameter *parameter = character.GetCharacterParameterConst(false);
    if (parameter == nullptr) {
      continue;
    }
    if (isIncludeAngry ? !parameter->unknown5df_1 || parameter->m_invalidTarget : !parameter->unknown5df_1) {
      continue;
    }

    if (!(isCheckAngry && character.unknown1106_4)) {
      if (character.IsDead(0)) {
        continue;
      }
      isExist = true;
      if (!isCheckAngry) {
        break;
      }
    }
    if (character.unknown1106_3) {
      angry = true;
    }
    isExist = true;
  }

  if (isAngry != nullptr) {
    *isAngry = angry;
  }
  return isExist;
}

void CharacterManager::PlayEnemyWinVoice() {
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    BattleCharacter &character = unknown20[id].unknown00;
    if (!character.IsBattle() || character.IsBlade() || character.IsDead(0)) {
      continue;
    }

    if (TalkManager::get()->NotifyTrigger(id, TalkManager::TRIGGER_ENEMY_WIN, 0, 0)) {
      break;
    }
  }
}

void CharacterManager::SetupBGM() {
  bool isReset = false;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    BattleCharacter &character = unknown20[id].unknown00;
    if (!character.IsBattle() || character.IsDead(0)) {
      continue;
    }

    CharacterParameter *parameter = character.GetCharacterParameter(true);
    if (parameter == nullptr) {
      continue;
    }

    if (!isReset) {
      BattleGlobal::get()->ResetBGM();
    }

    parameter->SetupBGM();
    isReset = true;
  }
}

bool CharacterManager::IsExistHomuri() const {
  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }
    const BattleCharacter &character = unknown20[id].unknown00;
    if (!character.IsBlade()) {
      continue;
    }
    // The game materializes the comparison into a bool before branching.
    bool isHomuri = character.unknowncc8 == gf::BLADE_HOMURI;
    if (isHomuri) {
      return true;
    }
  }
  return false;
}

// Inferred role: value scaled by 1 + bonus + rate, moved by at least one when that rate is not zero; original name unknown.
static inline u32 unknown001(u32 value, f32 bonus, f32 rate) {
  if (value == 0) {
    return 0;
  }

  f32 total = bonus + rate;
  if (total == 0.0f) {
    return value;
  }

  total += 1.0f;
  u32 result = value * total;
  if (result == value) {
    if (total > 1.0f) {
      result++;
    } else {
      result--;
    }
  }

  return result;
}

// Inferred role: driver id of a character, 0 when it is not a driver; original name unknown.
static inline u32 unknown002(gf::GF_OBJ_HANDLE *handle) {
  gf::DataParamAcc param(handle);
  return param.getValidDriverId();
}

// Inferred role: fills the notice of a gain of a party member and opens it; original name unknown.
static inline void unknown003(gf::GfMenuObjExpGet::OpenParam &param, gf::GF_OBJ_HANDLE *handle, int kind, u32 value, u32 base) {
  param.unknown18 = 0;
  param.unknown00.unknown04 = value;
  param.unknown00.unknown00 = kind;
  param.unknown00.unknown08 = value > base;
  param.m_GF_OBJ_HANDLE = handle;
  gf::GfMenuObjExpGet::open(param);
}

void CharacterManager::AddExpWpSp(int level, u32 exp, u32 wp, u32 sp, f32 expRate, f32 wpRate, f32 spRate) {
  f32 bonus = gf::GfGameManager::getOwnerBonus()->unknown00[gf::OWNER_BONUS_UNKNOWN_6] * 0.01f + 1.0f;
  mm::clampRef(bonus, 1.0f, 2.0f);
  f32 totalExp = unknown001(exp, __builtin_fmaxf(bonus - 1.0f, 0.0f), expRate);
  f32 totalWp = unknown001(wp, 0.0f, wpRate);
  f32 totalSp = unknown001(sp, 0.0f, spRate);

  mm::mtl::FixedVector<u16, 16> drivers;
  gf::GfPartySelect::getDriverList(drivers, gf::GfPartySelect::LIST_TYPE_UNKNOWN_0, 0);
  int partyCount = drivers.size();
  gf::GfPartySelect::getDriverList(drivers, gf::GfPartySelect::LIST_TYPE_UNKNOWN_1, 0);

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_LV_REV);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);

  int i = 0;
  for (u16 *it = drivers.begin(); it != drivers.end(); ++it, ++i) {
    u16 driver = *it;
    gf::DataParamAcc acc(gf::OBJECT_TYPE_PC, driver, gf::GIMMICK_TYPE_UNKNOWN_0);
    f32 rev = 0.0f;
    int driverLevel = acc.getLevel(false);
    if (driverLevel >= 1) {
      rev = 1.0f;
      if (driverLevel != level) {
        int diff = driverLevel < level ? level - driverLevel : driverLevel - level;
        int id = mm::clamp(top + diff - 1, top, top + count - 1);
        u16 percent = driverLevel < level ? Bdat::getValCheck(bdat, "ExpRevHigh", id, 2) : Bdat::getValCheck(bdat, "ExpRevLow", id, 2);
        rev = percent * 0.01f;
      }
    }

    gf::GF_OBJ_HANDLE *handle = gf::unknown020;
    if (i < partyCount) {
      for (int j = 0; j < 3; j++) {
        gf::GF_OBJ_HANDLE *member = gf::GfGameParty::getHandleDriver(j);
        if (unknown002(member) == driver) {
          handle = member;
          break;
        }
      }
    }

    if (exp != 0) {
      u32 value = mm::clamp(static_cast<u32>(totalExp * rev), 1u, 99999u);
      gf::SCOM_ADD_EXP::createBattleExp(value, static_cast<u32>(driver));
      if (handle != gf::unknown020) {
        gf::GfMenuObjExpGet::OpenParam param;
        unknown003(param, handle, 0, value, exp);
      }
    }

    if (wp != 0) {
      u32 value = mm::clamp(static_cast<u32>(totalWp * rev), 1u, 99999u);
      u32 flags = 0;
      for (int slot = 0; slot < 3; slot++) {
        u32 type = acc.getWeaponType(slot, false);
        if (type != 0 && !(flags & (1 << (type - 1)))) {
          flags |= 1 << (type - 1);
          gf::SCOM_ADD_WP::createForBdatid(driver, value, type);
        }
      }
      if (handle != gf::unknown020) {
        gf::GfMenuObjExpGet::OpenParam param;
        unknown003(param, handle, 2, value, wp);
      }
    }

    if (sp != 0) {
      u32 value = mm::clamp(static_cast<u32>(totalSp * rev), 1u, 99999u);
      gf::SCOM_ADD_SP::create(static_cast<u32>(driver), value);
      if (handle != gf::unknown020) {
        gf::GfMenuObjExpGet::OpenParam param;
        unknown003(param, handle, 1, value, sp);
      }
    }
  }
}

bool CharacterManager::IsBossDeadAnimation() const {
  int state = BOSS_DEAD_STATE_UNKNOWN_2;
  for (int id = CHARACTER_PLAYER_COUNT; id < CHARACTER_COUNT; id++) {
    if (!unknown20[id].unknown11f0) {
      continue;
    }

    const BattleCharacter &character = unknown20[id].unknown00;
    const CharacterParameter *parameter = character.GetCharacterParameterConst(false);
    if (parameter != nullptr && parameter->IsBossOrNamed() && parameter->unknown5df_1 && character.IsDead(0)) {
      int isDying = !character.unknownf93_4;
      if (isDying) {
        state = isDying;
        break;
      }
    }
  }

  return state != BOSS_DEAD_STATE_UNKNOWN_2;
}

bool CharacterManager::IsExistBattlePlayer() const {
  for (int id = 0; id < CHARACTER_PLAYER_COUNT; id++) {
    if (unknown20[id].unknown11f0 && unknown20[id].unknown00.IsBattle() && !unknown20[id].unknown00.unknownf8d_3) {
      return true;
    }
  }
  return false;
}

} // namespace btl
