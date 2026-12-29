#include "battle/chain_attack_manager.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/talk_manager_battle.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_party.h"
#include "gf/menu/object/gf_menu_obj_chain_attack.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"

namespace btl {

constexpr int DAMAGE_RATE_MIN = 1783;
constexpr int DAMAGE_RATE_MAX = 11782;

ChainAttackManager::ChainAttackManager() {
  unknown1950 = 0;
  unknown194c = 0.0f;
  unknown1948 = 0;
  unknown1940 = nullptr;
  unknown1938 = nullptr;
  unknown1968 = 0;
  unknown1960 = nullptr;
  unknown1958 = nullptr;
  unknown1970 = 0;
  m_chainAttack = nullptr;
  unknown18 = nullptr;
  for (int i = 0; i < 3; i++) {
    unknown1974[i].unknown001();
  }
}

ChainAttackManager::~ChainAttackManager() {}

void ChainAttackManager::Initialize() { Reset(0); }

void ChainAttackManager::Start(gf::GF_OBJ_HANDLE *handle) {
  Reset(1);
  unknown08 = handle;
  BattleGlobal::get()->unknown65de_6 = true;
  unknown19e3 = 0;
  unknown19e1 = 0;
  unknown19e2 = 0;
}

void ChainAttackManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void ChainAttackManager::Finalize() {}

void ChainAttackManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void ChainAttackManager::PreUpdateProc(const fw::UpdateInfo &) { unknown19e4_4 = false; }

void ChainAttackManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void ChainAttackManager::RecoveryRecastAll(f32 recast) {
  int num = unknown19d5;
  for (int i = 0; i < num; i++) {
    u8 group = unknown19d2[i];
    SP_ATTACK_DATA &data = unknown1974[group];
    for (int j = 0; j < 3; j++) {
      if (data.unknown00[j].unknown04 >= 0) {
        data.unknown00[j].unknown00 = mm::clamp(data.unknown00[j].unknown00 + recast, 0.0f, 1.0f);
      }
    }
  }
}

void ChainAttackManager::RecoveryRecastOne(int group, f32 recast) {
  SP_ATTACK_DATA &data = unknown1974[group];
  for (int j = 0; j < 3; j++) {
    if (data.unknown00[j].unknown04 >= 0) {
      data.unknown00[j].unknown00 = mm::clamp(data.unknown00[j].unknown00 + recast, 0.0f, 1.0f);
    }
  }
}

void ChainAttackManager::TurnButtonChllengeResultProc(TURN_BTN_RESULT_TYPE type) {
  if (type == TURN_BTN_RESULT_TYPE_UNKNOWN_0) {
    for (int i = 0; i < 3; i++) {
      unknown1974[i].unknown18 = mm::clamp<int>(unknown1974[i].unknown18 + 1, 1, 3);
    }
    RecoveryRecastAll(0.5f);
  } else if (type == TURN_BTN_RESULT_TYPE_UNKNOWN_1) {
    for (int i = 0; i < 3; i++) {
      unknown1974[i].unknown18 = mm::clamp<int>(unknown1974[i].unknown18 - 1, 1, 3);
    }
  }
}

int ChainAttackManager::GetAttrOrder(int attr) const {
  for (int i = 0; i < 9; i++) {
    u8 order = unknown19d6[i];
    if (order == 0) {
      break;
    }
    if (order == attr) {
      return i;
    }
  }
  return -1;
}

f32 ChainAttackManager::GetBonusRate() const {
  f32 rate = 0.0f;
  if (unknown19ce == STATE_NONE) {
    return rate;
  }
  if (unknown19ce >= STATE_RESULT && unknown192c >= 0.2f) {
    return rate;
  }
  return NextFloat(static_cast<f32>(BtlSystemBalanceAccess::get()->unknown76) * 0.01f);
}

void ChainAttackManager::AddDamageRate(int rate) {
  if (rate != 0 && unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown19cc = mm::clamp<int>(unknown19cc + rate, DAMAGE_RATE_MIN, DAMAGE_RATE_MAX);
  }
}

void ChainAttackManager::ModifyPositionDriver(gf::GF_OBJ_HANDLE *driver) {
  BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
  if (driverCharacter == nullptr || !driverCharacter->IsBattle()) {
    return;
  }
  driverCharacter->ResetAlphaRate(-1);
  driverCharacter->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(17), 1.0f, 0.00333333365f, true);
  mm::Vec3 driverPos = driverCharacter->unknown10;
  const CharacterParameter *driverParameter = driverCharacter->GetCharacterParameterConst(true);
  if (driverParameter == nullptr) {
    return;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown08);
  if (target == nullptr) {
    return;
  }
  const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
  if (targetParameter == nullptr) {
    return;
  }

  f32 attackDistance = 0.0f;
  const ARTS_PALETTE_DATA *palette = driverParameter->GetArtsPaletteDataConst(-1);
  const ARTS_SLOT_DATA *slot = nullptr;
  for (int i = 0; i < 3; i++) {
    slot = &palette->GetSlotDataConst(i, false);
    if (slot->unknown00_0 != 0) {
      break;
    }
    slot = nullptr;
  }
  if (slot != nullptr) {
    ARTS_DATA arts;
    slot->GetArtsData(arts);
    attackDistance = driverCharacter->GetArtsAttackDistance(arts);
  }
  f32 moveDistance = attackDistance * 0.8f + driverParameter->unknown2c * 2.0f;
  mm::Vec3 targetPos = target->unknown10;

  if (Misc::CalcLengthXZ(driverPos, targetPos) <= moveDistance && driverCharacter->unknownf90_1) {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(driverPos, targetPos, turnDirection);
    driverCharacter->TurnDirection(turnDirection, true, false);
    return;
  }

  mm::Vec3 direction;
  direction.x = driverPos.x - targetPos.x;
  direction.y = driverPos.y - targetPos.y;
  direction.z = driverPos.z - targetPos.z;
  if (!Misc::NormalizeXZ(direction)) {
    return;
  }
  mm::Vec3 endPos = direction * moveDistance;
  endPos += targetPos;
  f32 landHeight = driverCharacter->GetPosLandHeight(endPos, 0.5f, -1.0f);
  if (landHeight > endPos.y - 2999.0f) {
    f32 groundHeight = Misc::GetLandHeight(endPos, 5.0f, true);
    endPos.y = landHeight > groundHeight ? landHeight : groundHeight;
  } else {
    endPos.y = targetPos.y;
  }

  BattleCharacter::CHECK_VALID_POS_DATA data(endPos, 0.25f);
  data.unknown20 = targetPos;
  data.unknown40 = 8.5f;
  data.unknown44 = 0.5f;
  data.unknown48 = 0.25f;
  data.unknown4c = 0.25f;
  data.unknown50 = 8;
  data.unknown54 = 6;
  data.unknown58 = true;
  bool isValid = driverCharacter->CheckValidPosition(data);
  if (!isValid) {
    data.unknown10 = targetPos;
    data.unknown20 = targetPos;
    data.unknown40 = 8.5f;
    data.unknown44 = 0.5f;
    data.unknown48 = targetParameter->unknown2c + driverParameter->unknown2c;
    data.unknown4c = 0.25f;
    data.unknown50 = 8;
    data.unknown54 = 6;
    data.unknown58 = false;
    data.unknown30 = direction;
    data.unknown59 = true;
    isValid = driverCharacter->CheckValidPosition(data);
  }
  if (isValid) {
    endPos = data.unknown00;
    driverCharacter->SetPosition(endPos, true);
    mm::Vec3 warpDirection;
    Misc::CalcDirectionXZ(endPos, targetPos, warpDirection);
    driverCharacter->SetWarpPostureByDir(warpDirection);
  } else {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(driverPos, targetPos, turnDirection);
    driverCharacter->TurnDirection(turnDirection, true, false);
  }
  driverCharacter->unknown050();
}

void ChainAttackManager::ModifyPositionBlade(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade) {
  BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
  BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
  if (bladeCharacter == nullptr) {
    return;
  }
  bladeCharacter->ResetAlphaRate(-1);
  bladeCharacter->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(17), 1.0f, 0.00333333365f, true);
  if (driverCharacter == nullptr || !driverCharacter->IsBattle() || !bladeCharacter->IsBattle()) {
    return;
  }
  mm::Vec3 driverPos;
  if (driverCharacter->unknownf8d_5) {
    driverPos = driverCharacter->unknown20;
  } else {
    driverPos = driverCharacter->unknown10;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown08);
  if (target == nullptr) {
    return;
  }
  mm::Vec3 targetPos = target->unknown10;
  mm::Vec3 direction;
  Misc::CalcDirectionXZ(driverPos, targetPos, direction);
  mm::Vec3 position;
  BattleCharacter::CALC_BLADE_MOVE_POS_PARAM param;
  param.unknown00 = driverCharacter;
  param.unknown08 = bladeCharacter;
  param.unknown10 = &direction;
  param.unknown18 = 0;
  if (bladeCharacter->GetBladeMovePos(position, &param)) {
    bladeCharacter->SetPosition(position, true);
    mm::Vec3 warpDirection;
    Misc::CalcDirectionXZ(position, driverPos, warpDirection);
    bladeCharacter->SetWarpPostureByDir(warpDirection);
  } else {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(bladeCharacter->unknown10, driverPos, turnDirection);
    bladeCharacter->TurnDirection(turnDirection, true, false);
  }
  bladeCharacter->unknown050();
}

void ChainAttackManager::ModifyPosition() {
  int num = unknown19d5;
  for (int i = 0; i < num; i++) {
    u8 group = unknown19d2[i];
    gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(group);
    ModifyPositionDriver(driver);
    ModifyPositionBlade(driver, gf::GfGameParty::getHandleBlade(group, -1));
  }
}

void ChainAttackManager::AddDropData(gf::GF_OBJ_HANDLE *handle, int gold, int goldNum, u32 *items, int itemNum, int type, const mm::Vec3 &position, f32 angle, f32 spread) {
  DROP_ITEM_DATA *drop = nullptr;
  for (DROP_ITEM_DATA &entry : unknown20) {
    if (entry.unknown00 == handle) {
      drop = &entry;
      break;
    }
  }
  DROP_ITEM_DATA data;
  if (drop == nullptr) {
    if (unknown20.size() == 32) {
      return;
    }
    drop = &data;
  }
  drop->unknown00 = handle;
  drop->unknown10 = position;
  drop->unknowna0 = type;
  drop->unknownac = angle;
  drop->unknownb0 = spread;
  for (int i = 0; i < itemNum; i++) {
    if (drop->unknown20.full()) {
      drop->unknown20.pop_front();
    }
    drop->unknown20.push(items[i]);
  }
  drop->unknowna4 += gold;
  drop->unknowna8 = drop->unknowna8 > goldNum ? drop->unknowna8 : goldNum;
  if (drop == &data) {
    unknown20.push_back(data);
  }
}

void ChainAttackManager::AddDropHealpotData(gf::GF_OBJ_HANDLE *handle, int num, int lvMin, int lvMax, int type, const mm::Vec3 &position, f32 angle, f32 spread) {
  DROP_ITEM_DATA *drop = nullptr;
  for (DROP_ITEM_DATA &entry : unknown20) {
    if (entry.unknown00 == handle) {
      drop = &entry;
      break;
    }
  }
  DROP_ITEM_DATA data;
  if (drop == nullptr) {
    if (unknown20.size() == 32) {
      return;
    }
    drop = &data;
  }
  drop->unknown00 = handle;
  drop->unknown10 = position;
  drop->unknowna0 = type;
  drop->unknownac = angle;
  drop->unknownb0 = spread;
  for (int i = 0; i < num; i++) {
    int level = lvMax;
    if (lvMax > lvMin) {
      level = (ml::mtRand() >> 2) % (lvMax - lvMin + 1) + lvMin;
    }
    if (drop->unknown80.full()) {
      drop->unknown80.pop_front();
    }
    drop->unknown80.push(static_cast<u8>(level));
  }
  if (drop == &data) {
    unknown20.push_back(data);
  }
}

void ChainAttackManager::UpdateDropPos() {
  for (DROP_ITEM_DATA &drop : unknown20) {
    Misc::GetObjectTransform(drop.unknown00, drop.unknown10, Misc::TRANS_TYPE_POSITION);
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(drop.unknown00);
    if (character != nullptr) {
      const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        drop.unknown10.y += parameter->unknown38;
      }
    }
  }
}

f32 ChainAttackManager::GetDamageRate() const {
  if (unknown19ce == STATE_NONE) {
    return 1.0f;
  }
  return NextFloat((unknown19cc - DAMAGE_RATE_MIN + 100) * 0.01f);
}

int ChainAttackManager::GetSpAttackLevel(int group) const { return unknown1974[group].unknown18; }

f32 ChainAttackManager::GetSpAttackRecast(int group, int blade) const {
  for (int i = 0; i < 3; i++) {
    int slotBlade = unknown1974[group].unknown00[i].unknown04;
    if (slotBlade >= 0 && slotBlade == blade) {
      return unknown1974[group].unknown00[i].unknown00;
    }
  }

  return 0.0f;
}

void ChainAttackManager::ElementalBurst(int attribute, bool isBurst) {
  if (unknown19ce == STATE_NONE || unknown19ce == STATE_UNKNOWN_22 || unknown19ce >= STATE_RESULT || attribute == 0) {
    return;
  }
  u16 attrMask = static_cast<u16>(unknown19ca | (1 << attribute));
  unknown19ca = attrMask;
  int attrCount = 0;
  for (int i = 1; i < 9; i++) {
    if (attrMask & (1 << i)) {
      attrCount++;
    }
  }
  if (attrCount < 1) {
    return;
  }
  if (unknown19e0 == 0 && unknown19cf <= 8) {
    gf::GfMenuObjChainAttack::openRoundExtend();
    unknown19e4_7 = true;
  }
  if (unknown19df != 0xff) {
    unknown19df++;
  }
  if (unknown19e0 != 0xff) {
    unknown19e0++;
  }
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BALL_BREAK);
  u16 damageRate = static_cast<u16>(Bdat::getValCheck(bdat, "DamageRate", attrCount, 2));
  if (damageRate != 0 && unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown19cc = mm::clamp<int>(unknown19cc + damageRate, DAMAGE_RATE_MIN, DAMAGE_RATE_MAX);
  }
  u16 fbGauge = static_cast<u16>(Bdat::getValCheck(bdat, "FBGauge", unknown19e0, 2));
  int gauge = unknown19c8 + fbGauge;
  if (gauge > 300) {
    gauge = 300;
  }
  unknown19c8 = static_cast<u16>(gauge);
  unknown19e4_2 = gauge >= 300;
  RecoveryRecastAll(0.5f);
  if (!unknown19e4_4) {
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_3, 2, 0);
    unknown19e4_4 = true;
  }
  if (isBurst) {
    f32 rate = BtlSystemBalanceAccess::get()->unknown7e * 0.01f;
    f32 time = BtlSystemBalanceAccess::get()->unknown7f * (1.0f / 30.0f);
    unknown1934 = BattleGlobal::get()->RegisterSlow(rate, time, 0.0f);
  }
}

int ChainAttackManager::GetOrderAttr(int order) const {
  if (order >= 0 && order <= 8) {
    return unknown19d6[order];
  }

  return 0;
}

bool ChainAttackManager::IsProc(bool isExcludeStartWait) const {
  if (unknown19ce == STATE_NONE) {
    return false;
  }

  if (isExcludeStartWait && IsStartWait()) {
    return false;
  }

  return true;
}

bool ChainAttackManager::IsResult() const { return unknown19ce >= STATE_RESULT; }

void ChainAttackManager::RecoveryKizuna(int partyId) {
  GROUP_DATA *group = &DataManager::get()->unknown10758[partyId];
  for (int i = 0; i < 5; i++) {
    if (group->GetBladeDataConst(i).unknown28_3) {
      GROUP_BLADE_DATA *blade = group->unknown001(i);
      if (blade->unknown00 < 300.0f) {
        blade->SetGauge(300.0f, false);
      }
    }
  }
}

void ChainAttackManager::AddTotalDamage(u32 damage) {
  if (unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown1930 += damage;
  }
}

int ChainAttackManager::GetGroupIndex() const {
  if (unknown19d1 > 2) {
    return -1;
  }

  u8 group = unknown19d2[unknown19d1];
  return group > 2 ? -1 : group;
}

bool ChainAttackManager::IsStartWait() const { return unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_START_WAIT + 3; }

bool ChainAttackManager::IsSelectAction() const { return unknown19ce == STATE_SELECT_ACTION; }

bool ChainAttackManager::IsStopTime() const { return unknown19ce == STATE_SELECT_ACTION; }

bool ChainAttackManager::IsTargetDead() const {
  if (unknown19ce == STATE_NONE) {
    return true;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown08);
  if (character == nullptr) {
    return true;
  }

  return character->IsDead(BattleCharacter::DEAD_CHECK_IGNORE_CHAIN_ATTACK);
}

} // namespace btl
