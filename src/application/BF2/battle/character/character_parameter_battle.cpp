#include "battle/character/character_parameter_battle.h"

#include <float.h>
#include <math.h>
#include <string.h>

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"

namespace btl {

constexpr int ENHANCE_LINK_DISTANCE_BONUS = 258;
constexpr int unknown001 = 5; // Inferred role: damage armor buff id; original name unknown.

CharacterParameter::CharacterParameter() : unknown3f8(), unknown458() { Reset(); }

// The order matters: it keeps the compiler from merging the stores of zero and of all-ones members.
void CharacterParameter::Reset() {
  unknown1c = -1;
  unknown20 = 0;
  unknown59c = 0xffff;
  unknown08 = gf::unknown020;
  unknown10 = gf::unknown020;
  unknown5ae = 0x5a;
  unknown5a7Data.unknown5a7_0 = 0;
  unknown5a7Data.unknown5a8_4 = 15;
  unknown18 = 0xffffffff;
  unknown5a4 = 0;
  unknown54 = 0.0f;
  unknown58 = -1.0f;
  unknown5a0 = 0;
  unknown5a2 = 0;
  unknown5df_0 = false;
  unknown5df_1 = false;
  m_invalidTarget = false;
  unknown5df_3 = true;
  unknown5df_4 = false;
  unknown5df_5 = false;
  unknown5df_6 = false;
  unknown5df_7 = false;
  unknown5e0_0 = false;
  unknown5e0_1 = false;
  unknown5a5 = 0;
  unknown5a6 = 0;
  unknown598 = 0;
  unknown599[0] = 0;
  unknown599[1] = 0;
  unknown599[2] = 0;
  unknown5a7Data.m_perfectAvoid = 0;
  unknown5a7Data.unknown5a9_5 = 0;
  unknown5af = -1;
  unknownb0Data.unknownb0 = 0;
  memset(&unknownb0Data.unknownb4Data, 0, sizeof(unknownb0Data.unknownb4Data));
  unknownc0.unknown001();
  unknownd8.unknown001();
  unknown50 = 0.0f;
  unknown59e = 0;
  ResetEnhance(true);
}

gf::GfObj *CharacterParameter::GetUserObject() const { return gf::GfObjUtil::getObj(unknown08); }

void CharacterParameter::Initialize(gf::GF_OBJ_HANDLE *handle) {
  Reset();
  unknown08 = handle;
  unknown5ae = static_cast<u8>(CharacterManager::get()->SearchCharacter(handle));
  gf::DataParamAcc acc(handle);
  gf::GfObjAcc objAcc(handle);
  unknown5a7Data.unknown5a7_0 = static_cast<u8>(gf::GfObjUtil::getObjType(handle));
  unknown18 = gf::GfObjUtil::getGameObjectID(handle);
  u32 chrId = objAcc.getBdatId();
  unknown24 = chrId;
  // Declared before the branch so the flag word at 0x5a8 gets one read-modify-write; assigning 0 inside the branch instead gives 266 instructions against the game's 264.
  u32 size = 0;
  if (IsEnemyParameter()) {
    const gf::SDataEnemy *enemy = acc.getSDataEnemy();
    if (enemy != nullptr) {
      size = enemy->unknown1e & 0xf;
    }
  }
  unknown5a7Data.unknown5a8_0 = size;

  f32 chestHeight = static_cast<f32>(acc.getChestHeight()) * 0.01f;
  if (IsPlayerParameter()) {
    unknown28 = 1.0f;
    unknown2c = 0.5f;
    unknown3c = 0.5f;
    unknown30 = chestHeight * 1.4285715f;
    unknown34 = chestHeight;
    unknown38 = chestHeight;
    unknown40 = 1.0f / 6.0f;
    unknown44 = 1.0f / 9.0f;
    unknown48 = 7.0f / 27.0f;
    unknown4c = 1.5707964f;
    if (chrId >= 0x3e9) {
      unknown5aa = 0;
      unknown5ab = 0;
      unknown5ac = 0;
      unknown5ad = 0;
    } else {
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_CHR_DR);
      unknown5aa = static_cast<s8>(Bdat::getValCheck(bdat, "RotateX", chrId, 4));
      unknown5ab = static_cast<s8>(Bdat::getValCheck(bdat, "RotateY", chrId, 4));
      unknown5ac = static_cast<s8>(Bdat::getValCheck(bdat, "RotateZ", chrId, 4));
      unknown5ad = static_cast<s8>(Bdat::getValCheck(bdat, "RotateDeg", chrId, 4));
    }
  } else {
    const gf::SDataEnemy *enemy = acc.getSDataEnemy();
    u32 resource = enemy->unknown44;
    gf::GfBdatRsc *rsc = gf::GfBdatRsc::get();
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
    gf::GfComModel *model = obj != nullptr ? obj->getComponent<gf::GfComModel>() : nullptr;
    f32 scale = fmaxf(model == nullptr || model->m_modelScale <= 0.0f ? objAcc.getModelScale() : model->m_modelScale, 0.0001f);
    unknown28 = scale;

    int sizeType = BtlSystemBalanceAccess::get()->IsSpSizeEnemy(resource);
    if (sizeType < 0) {
      unknown2c = fmaxf(static_cast<f32>(rsc->getRscEnEnRadius(resource)) * scale, 0.1f);
    } else if (sizeType == 0) {
      unknown2c = 2.4f;
    } else {
      unknown2c = 1.0f;
    }

    unknown30 = fmaxf(rsc->getRscEnBallHeight(resource) * scale, 0.1f);
    unknown34 = chestHeight * scale;
    unknown38 = scale * (static_cast<f32>(rsc->getRscEnChestHeight2(resource)) * 0.01f);
    unknown3c = fmaxf(rsc->getRscEnBallRadius(resource) * scale, 0.1f);
    unknown40 = scale * static_cast<f32>(enemy->unknown4b) * (1.0f / 108.0f);
    unknown44 = scale * unknown40 * 0.6666666f;
    unknown48 = scale * static_cast<f32>(enemy->unknown4a) * (1.0f / 108.0f);

    u32 frontAngle = rsc->getRscEnFrontAngle(resource);
    unknown4c = frontAngle == 0 ? 1.5707964f : static_cast<f32>(frontAngle) * mm::DEG_TO_RAD;

    unknown5aa = static_cast<s8>(rsc->getRscEnRotateX(resource));
    unknown5ab = static_cast<s8>(rsc->getRscEnRotateY(resource));
    unknown5ac = static_cast<s8>(rsc->getRscEnRotateZ(resource));
    unknown5ad = static_cast<s8>(rsc->getRscEnRotateDeg(resource));
  }

  unknown5df_0 = true;
}

gf::GfObjPropertyCharacter *CharacterParameter::GetCharacterProperty() const {
  gf::GF_OBJ_HANDLE *handle = unknown08;
  gf::GfObjProperty *property = gf::GfObjUtil::getProperty(handle);
  gf::GfObjAcc acc(handle);
  switch (acc.getType()) {
  case 3:
    return &property->getDriver()->unknown88;
  case 4:
    return &property->getBlade()->unknown88;
  case 5:
    return &property->getEnemy()->unknown88;
  default:
    return nullptr;
  }
}

gf::GfObj *CharacterParameter::GetBuddyObject() const { return gf::GfObjUtil::getObj(unknown10); }

void CharacterParameter::InitializeArtsPalette(int index) {
  ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(GetArtsPaletteDataConst(index));
  palette->unknown00 = unknown08;
  palette->unknown230_0 = m_invalidTarget != 0;
  int num = 3;
  if (!m_invalidTarget) {
    num = IsPlayerParameter() ? 3 : 16;
  }
  u8 flags = 0;
  palette->unknown232_3 = 0;
  for (int i = 0; i < num; i++) {
    ARTS_SLOT_DATA *slot = palette->unknown001(i, false);
    u32 arts;
    int level;
    f32 rate = 1.0f;
    {
      gf::DataParamAcc acc(unknown08);
      if (m_invalidTarget) {
        arts = acc.getBladeArts(i, false);
        level = acc.getBladeArtsLevel(i, false);
        rate = static_cast<f32>(acc.getBladeArtsH(i, false)) * 0.01f;
      } else if (IsPlayerParameter()) {
        int weapon = GetWeaponID(index);
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_ITM_PC_WPN);
        int type = 0;
        if (weapon != 0) {
          type = static_cast<u8>(Bdat::getValCheck(bdat, "WpnType", weapon, 1));
        }
        arts = acc.getDriverArts(type, i);
        level = acc.getDriverArtsLevel(arts);
      } else {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM);
        u32 param = acc.getBdatIdEnParam();
        mm::mtl::FixStr<32> column;
        column.format("ArtsNum%d", i + 1);
        arts = static_cast<u16>(Bdat::getValCheck(bdat, column.c_str(), param, 2));
        level = 1;
      }
      level = level > 1 ? level : 1;
    }
    if (arts == 0) {
      slot->unknown002();
      continue;
    }
    if (slot->unknown003(arts)) {
      slot->unknown01_6 = i;
      slot->unknown08 = rate;
      slot->unknown01_3 = m_invalidTarget ? ARTS_DATA::DATA_TYPE_BLADE : IsPlayerParameter() ? ARTS_DATA::DATA_TYPE_DRIVER : ARTS_DATA::DATA_TYPE_ENEMY;
    }
    slot->unknown02_5 = static_cast<u8>(level);
    slot->unknown02_2 = static_cast<u8>(level);
    slot->unknown03_0 = unknown5ae;
    ARTS_DATA data;
    slot->GetArtsData(data);
    u16 *recast = slot->unknown0c;
    for (const ARTS_DATA::LEVEL_DATA &level : data.unknown90) {
      *recast++ = m_invalidTarget ? BtlSystemBalanceAccess::get()->unknown65[i] : level.unknown02;
    }
    if (data.unknown0c_0 != 0) {
      flags |= 1 << data.unknown0c_0;
    }
    palette->unknown232_3 = i;
  }
  palette->unknown233_0 = flags;

  gf::DataParamAcc acc(m_invalidTarget ? unknown08 : unknown10);
  if (m_invalidTarget || unknown10 != gf::unknown020) {
    int extra = 0;
    if (IsPlayerParameter()) {
      gf::DataParamAcc driverAcc(m_invalidTarget ? unknown10 : unknown08);
      extra = driverAcc.getValidDriverId() == 1 ? 2 : 0;
    }
    const u8 slots[] = {SP_ATTACK_LEVEL_4_SLOT, 14, 13};
    for (int i = 0; i <= extra; i++) {
      ARTS_SLOT_DATA *slot = palette->unknown001(slots[i], false);
      u32 arts = 0;
      f32 rate = 1.0f;
      switch (i) {
      case 0:
        if (extra != 0) {
          arts = acc.getBladeArtsEx2(false);
          rate = static_cast<f32>(acc.getBladeArtsEx2H(false)) * 0.01f;
        }
        if (arts == 0) {
          arts = acc.getBladeArtsEx(false);
          rate = static_cast<f32>(acc.getBladeArtsExH(false)) * 0.01f;
        }
        break;
      case 1:
      case 2:
        arts = i;
        break;
      }
      if (arts != 0 && !m_invalidTarget && unknown10 != gf::unknown020) {
        ARTS_DATA data;
        DataManager::get()->GetArtsData(ARTS_DATA::DATA_TYPE_BLADE_SPECIAL, arts, data);
        if (!data.unknownb8_3.unknown2b_3) {
          arts = data.unknownb8_3.unknown24_6;
          switch (unknown24) {
          case 2:
            arts = data.unknownb8_3.unknown26_3;
            break;
          case 6:
            arts = data.unknownb8_3.unknown29_5;
            break;
          case 3:
            arts = data.unknownb8_3.unknown28_0;
            break;
          }
        }
      }
      if (slot->unknown003(arts)) {
        slot->unknown01_3 = ARTS_DATA::DATA_TYPE_BLADE_SPECIAL;
        slot->unknown01_6 = SP_ATTACK_LEVEL_4_SLOT;
        slot->unknown03_0 = unknown5ae;
        slot->unknown08 = rate;
        slot->unknown02_2 = 1;
        slot->unknown02_5 = 1;
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_BL_SP);
        u16 recast = arts != 0 ? static_cast<u16>(Bdat::getValCheck(bdat, "Recast", arts, 2)) : 0xffff;
        for (int j = 0; j < ARTS_LEVEL_COUNT; j++) {
          slot->unknown0c[j] = recast;
        }
      }
    }
  }
  if (m_invalidTarget) {
    for (int i = 0; i < 3; i++) {
      ARTS_SLOT_DATA *slot = const_cast<ARTS_SLOT_DATA *>(palette->GetSupportSlotDataConst(i));
      u32 arts = acc.getBladeArtsN(i, false);
      arts = arts - 1 > 8 ? 0 : arts;
      if (slot->unknown003(arts)) {
        slot->unknown01_3 = ARTS_DATA::DATA_TYPE_UNKNOWN_4;
        slot->unknown01_6 = i;
        slot->unknown03_0 = unknown5ae;
        slot->unknown02_2 = 1;
        slot->unknown02_5 = 1;
        int recast = 0xffff;
        if (arts != 0) {
          u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
          f32 value = static_cast<u16>(Bdat::getValCheck(bdat, "BaseRecast", arts, 2));
          f32 rate = static_cast<f32>(acc.getBladeArtsNH(i, false)) * 0.01f;
          value *= rate;
          recast = value;
        }
        for (int j = 0; j < ARTS_LEVEL_COUNT; j++) {
          slot->unknown0c[j] = recast;
        }
      }
    }
  }
}

void CharacterParameter::InitializeAttackParam() {
  unknownb0Data.unknownb0 = 0;
  // The game clears the 9-byte block at 0xb4..0xbc without touching unknownb2.
  memset(&unknownb0Data.unknownb4Data, 0, sizeof(unknownb0Data.unknownb4Data));
  unknownb0Data.unknownb4Data.unknownbc_7 = 1;
}

bool CharacterParameter::InitializeEnhance() const {
  unknown5e0_2 = true;
  return true;
}

void CharacterParameter::BattleStart(int) {
  InitializeArtsPalette(0);
  if (unknown20 != BattleGlobal::get()->unknown864 && !BladeChangeManager::get()->IsRegister(unknown08)) {
    ResetRecast();
  }
  unknown20 = BattleGlobal::get()->unknown864;
  unknown5df_1 = true;
}

void CharacterParameter::BattleEnd() {
  ResetRecast();
  unknown5df_1 = false;
}

void CharacterParameter::ResetSpecialEnhanceRate(bool isAll) {
  int last = SPECIAL_ENHANCE_COUNT - 1;
  if (!isAll) {
    last = BattleGlobal::get()->unknown65de_0 ? SPECIAL_ENHANCE_COUNT - 3 : SPECIAL_ENHANCE_COUNT - 1;
  }
  for (int i = 0; i <= last; i++) {
    SetSpecialEnhanceRate(static_cast<SPECIAL_ENHANCE_TYPE>(i), 0.0f);
  }
}

int CharacterParameter::GetClass() const {
  if (unknown5af < 0) {
    gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
    return acc.getClass(false);
  }

  return unknown5af;
}

f32 CharacterParameter::GetHPRate() const {
  int hp = GetHP();
  int maxHp = GetMaxHP();
  if (hp <= 0 || maxHp <= 0) {
    return 0.0f;
  }

  if (hp >= maxHp) {
    return 1.0f;
  }

  return static_cast<f32>(hp) / static_cast<f32>(maxHp);
}

void CharacterParameter::PostUpdate(const fw::UpdateInfo &) {}

gf::GfStatusProperty *CharacterParameter::GetStatusProperty() const {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
  if (obj != nullptr) {
    gf::GfComProperty *property = obj->getComponent<gf::GfComProperty>();
    if (property != nullptr) {
      return property->unknown10.get();
    }
  }

  return nullptr;
}

void CharacterParameter::SetHP(u32 hp) {
  gf::GfStatusProperty *status = GetStatusProperty();
  if (status != nullptr) {
    status->unknown10 = hp;
  }
}

u32 CharacterParameter::GetHP() const { return gf::GfGameUtil::getNowHp(unknown08, unknown5a7Data.unknown5a7_0, unknown18); }

u32 CharacterParameter::GetMaxHP() const {
  u32 maxHp = gf::GfGameUtil::getMaxHp(unknown08, unknown5a7Data.unknown5a7_0, unknown18);
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_HP, nullptr)) {
    maxHp += static_cast<int>(data.unknown00);
  }

  return maxHp;
}

int CharacterParameter::ApplyStatusEnhance(int value, int rateType, int addType) const {
  ENHANCE_DATA data;
  if (rateType != 0 && GetAdditionalEnhanceEffect(data, rateType, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }
  if (addType != 0 && GetAdditionalEnhanceEffect(data, addType, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }
  return value;
}

bool CharacterParameter::IsBuff(int buff) const {
  if (m_invalidTarget) {
    if (unknown5df_6) {
      return false;
    }

    gf::GF_OBJ_HANDLE *handle = unknown10;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character == nullptr) {
      return false;
    }

    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return false;
    }

    return parameter->IsBuff(buff);
  }

  return (unknown599[buff >> 3] & (1 << (buff & 7))) != 0;
}

void CharacterParameter::CheckDebuff() {
  bool isDebuff = false;
  if (unknown598 != 0) {
    int buff = 1;
    for (u32 flags = BattleGlobal::get()->unknown5b88; flags != 0; flags >>= 1, buff++) {
      if ((flags & 1) && IsBuff(buff)) {
        isDebuff = true;
        break;
      }
    }
  }
  unknown5df_7 = isDebuff;
}

bool CharacterParameter::SetBuff(int buff, f32 rate, f32 time, const mm::Vec3 *position) {
  if ((BattleGlobal::get()->unknown5b88 & (1 << (buff - 1))) != 0) {
    if (IsPlayerParameter() && ChainAttackManager::get()->IsProc(false)) {
      return false;
    }
    if (BattleGlobal::get()->unknown65df_4) {
      const BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5ae);
      if (character != nullptr) {
        bool isEnable;
        bool isKakusei;
        character->IsKakuseiEffect(isEnable, isKakusei);
        if (isKakusei) {
          return false;
        }
      }
    }
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
  switch (buff) {
  case 7: {
    int id = 1;
    for (u32 flags = BattleGlobal::get()->unknown5b88; flags != 0; flags >>= 1, id++) {
      if ((flags & 1) && IsBuff(id)) {
        ClearBuff(id, false);
      }
    }
    break;
  }
  case 9:
    if (IsPlayerParameter()) {
      int baseNum = static_cast<u16>(Bdat::getValCheck(bdat, "BaseNum", buff, 2));
      int num = (static_cast<int>(GetLevel()) * 120 + 1880) * baseNum;
      int index = unknown1c;
      mm::mtl::FixedVector<u8, CHARACTER_COUNT> list;
      Utility::GetCharacterList(list, unknown08, Utility::CHECK_CHR_NUM_MODE_ENEMY, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
      f32 scale = static_cast<f32>(num) * 0.01f;
      f32 hate = scale * rate;
      CharacterManager *manager = CharacterManager::get();
      for (u8 id : list) {
        BattleCharacter *character = manager->GetCharacterConst(id);
        static_cast<EnemyParameter *>(character->GetCharacterParameter(true))->AddHate(index, 1, hate);
      }
    }
    break;
  default: {
    u32 baseNum = Bdat::getValCheck(bdat, "BaseNum", buff, 2);
    if (buff != 11 && buff != 21 && buff != 22) {
      if (buff == 5) {
        if (rate < 0.0f) {
          rate = -rate;
        } else {
          f32 scale = static_cast<f32>(static_cast<u16>(baseNum)) * 0.01f;
          rate *= scale;
        }
        if (IsEnemyParameter()) {
          rate *= 0.2f;
        }
        rate *= GetMaxHP();
      } else {
        rate = static_cast<f32>(static_cast<u16>(baseNum)) * rate;
      }
    }

    BUFF_DATA *data;
    bool isExist = false;
    bool isSet = true;
    if (IsBuff(buff)) {
      if (buff != 11 && buff != 21 && rate < GetBuffEffect(buff)) {
        isSet = false;
      }
      data = const_cast<BUFF_DATA *>(GetBuffDataConst(buff, nullptr));
      if (data == nullptr) {
        return false;
      }
      isExist = true;
    } else {
      if (unknown598 >= 20) {
        return false;
      }
      data = &unknown458[unknown598];
      unknown598++;
    }

    if (buff == 5) {
      time = -1.0f;
    } else {
      if (time >= 10000.0f) {
        time -= 10000.0f;
      } else {
        time *= static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "BaseTime", buff, 2)));
      }
      if (time == 0.0f) {
        time = -1.0f;
      }
    }

    if (!(isExist && time < data->unknown04) && isSet) {
      data->unknown00 = buff;
      data->unknown02 = Bdat::getValCheck(bdat, "Interval", buff, 2);
      data->unknown04 = time;
      data->unknown08 = rate;
      u8 &flags = unknown599[buff >> 3];
      flags |= 1 << (buff & 7);
    }
    break;
  }
  }

  CheckDebuff();
  if (position != nullptr) {
    UIManager::get()->DispBuffUI(*position, buff, false);
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5ae);
  if (character != nullptr) {
    character->NotifyBuffStart(buff);
  }
  character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character != nullptr) {
    character->NotifyBuffStart(buff);
  }
  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: sets the overwrite fight combo of an arts effect. User: CharacterParameter::SetArtsEffect (0x7100065470). Written in the function, a switch which only picks the combo becomes a lookup table
// and an if chain tests the values in another order: tried 6 orders of the chain, 6 of the switch, locals of 5 types, a return in the default case and a fallthrough (about 40 forms).
static void startOverwriteFightCombo(CharacterParameter *parameter, int effect) {
  int combo;
  switch (effect) {
  case 11:
    combo = 1;
    break;
  case 8:
    combo = 2;
    break;
  case 12:
    combo = 3;
    break;
  default:
    return;
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
  parameter->unknownd8.unknown00 = combo;
  parameter->unknownd8.unknown02 = Bdat::getValCheck(bdat, "BaseNum", combo, 2);
  f32 time = static_cast<u16>(Bdat::getValCheck(bdat, "BaseTime", combo, 2));
  parameter->unknownd8.unknown10 = 1.0f;
  parameter->unknownd8.unknown08 = time;
  parameter->unknownd8.unknown0c = time;
  parameter->unknown5e0_1 = combo != 3;
}

void CharacterParameter::SetArtsEffect(int effect) {
  if (unknown5a7Data.m_perfectAvoid == 16 && effect != 16) {
    unknown50 = 0;
  }
  unknownd8.unknown001();
  unknown5e0_1 = false;
  startOverwriteFightCombo(this, effect);
  unknown5a7Data.m_perfectAvoid = effect;
}

void CharacterParameter::ClearBuff(int buff, bool isEnd) {
  f32 rest = FLT_MAX;
  int count = unknown598;
  for (int i = 0; i < count; i++) {
    if (unknown458[i].unknown00 == buff) {
      rest = unknown458[i].unknown08;
      unknown458[i] = unknown458[count - 1];
      unknown458[count - 1] = BUFF_DATA();
      unknown598--;
      break;
    }
  }
  u8 &flags = unknown599[buff >> 3];
  flags &= ~(1 << (buff & 7));
  CharacterManager *manager = CharacterManager::get();
  BattleCharacter *character = manager->GetCharacterConst(unknown5ae);
  if (character != nullptr) {
    character->NotifyBuffEnd(buff, rest, isEnd);
  }
  character = manager->GetCharacterConst(unknown10);
  if (character != nullptr) {
    character->NotifyBuffEnd(buff, rest, isEnd);
  }
  CheckDebuff();
}

u32 CharacterParameter::CalcDamageArmor(u32 damage) {
  damage = CalcDamageArmorEx(damage);
  if (damage == 0) {
    return 0;
  }
  if (!IsBuff(unknown001)) {
    return damage;
  }
  BUFF_DATA *data = const_cast<BUFF_DATA *>(GetBuffDataConst(unknown001, nullptr));
  if (data == nullptr) {
    return damage;
  }
  u32 armor = static_cast<u32>(data->unknown08);
  u32 rest = damage - armor;
  if (damage > armor) {
    ClearBuff(unknown001, false);
    return rest;
  }
  data->unknown08 = static_cast<f32>(armor - damage);
  return 0;
}

void CharacterParameter::AddEnhance(int enhance) const {
  ENHANCE_EFFECT_DATA data;
  if (DataManager::GetEnhanceData(enhance, data, false)) {
    ENHANCE_EFFECT_DATA *effect = const_cast<ENHANCE_EFFECT_DATA *>(GetEnhanceEffectDataConst(data.unknown00));
    if (effect != nullptr) {
      effect->unknown08 += data.unknown08;
      return;
    }
    unknownf0.push_back(data);
    unknown5b0[data.unknown00 >> 3] |= 1 << (data.unknown00 & 7);
  }
}

bool CharacterParameter::GetAdditionalEnhanceEffect(ENHANCE_DATA &data, int type, int *valueType) const {
  data.unknown001();

  bool isFound = false;
  u32 mask = 0;
  u32 dispMask = 0;
  int kind;
  for (int i = 0; i < ADDITIONAL_ENHANCE_COUNT; i++) {
    const ADDITIONAL_ENHANCE_DATA &additional = unknown3f8[i];
    if (additional.unknown0c == 0 || (i == 0 && unknown5e0_0)) {
      continue;
    }
    const ENHANCE_EFFECT_DATA &effect = additional.m_ENHANCE_EFFECT_DATA;
    if (effect.unknown00 != type) {
      continue;
    }
    if (!effect.unknown06_3) {
      data.unknown00 += effect.unknown08;
    } else {
      f32 current = fabsf(data.unknown00);
      if (effect.unknown08 > current) {
        data.unknown00 = effect.unknown08;
      }
    }
    if (effect.unknown02 > data.unknown04) {
      data.unknown04 = effect.unknown02;
    }
    kind = effect.unknown04;
    if (effect.unknown06_1) {
      dispMask |= 1 << i;
    }
    if (effect.unknown06_2) {
      data.unknown07_2 = 1;
    }
    if (effect.unknown05 != 0) {
      data.unknown06 = effect.unknown05;
      data.unknown07_0 = effect.unknown06_0;
    }
    mask |= 1 << i;
    isFound = true;
  }

  if (!isFound) {
    return false;
  }

  if (valueType != nullptr) {
    *valueType = kind;
  } else {
    switch (kind) {
    case 0:
      data.unknown00 *= 0.01f;
      break;
    case 1:
      break;
    case 2:
      data.unknown00 = 1.0f;
      break;
    default:
      data.unknown00 = 0.0f;
      break;
    }
  }

  if (mask & 7) {
    if (data.unknown07_2) {
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5ae);
      if (character != nullptr) {
        character->FluctuatePartyGauge(4);
      }
    }
    data.unknown07_1 = (dispMask & 7) != 0;
  }

  return true;
}

bool CharacterParameter::SetElementalComboID(int combo, int id) {
  if (unknown5a5 == combo) {
    return false;
  }
  unknown5a5 = combo;
  if (combo == 0) {
    return false;
  }
  bool isUnite = CheckUniteCombo(id, false);
  CharacterManager *manager = CharacterManager::get();
  BattleCharacter *character = manager->GetCharacterConst(id);
  if (character != nullptr) {
    character->NotifyElementalCombo(unknown08, combo, isUnite);
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      BattleCharacter *buddy = manager->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr) {
        buddy->NotifyElementalCombo(unknown08, combo, isUnite);
      }
    }
    int stage = BattleGlobal::get()->GetElementalComboStage(combo);
    int value = stage == 2 ? 11 : -1;
    if (stage == 1) {
      value = 10;
    }
    if (value >= 0) {
      character->FluctuatePartyGauge(value);
    }
  }
  manager->GetCharacterConst(unknown5ae)->NotifySufferElementalCombo(id, combo);
  character = manager->GetCharacterConst(unknown10);
  if (character != nullptr) {
    character->NotifySufferElementalCombo(id, combo);
  }
  if (IsEnemyParameter()) {
    BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND_UNKNOWN_0B, 0, nullptr);
  }
  return isUnite;
}

void CharacterParameter::AddHP(int value) {
  int hp = GetHP() + value;
  int maxHp = GetMaxHP();
  SetHP(mm::clamp(hp, 0, maxHp));
}

u32 CharacterParameter::GetWeakAttributeFlag() const {
  int attribute = Utility::GetAntiAttribute(GetAttribute());
  return attribute >= 0 ? 1 << attribute : 0;
}

const FIGHT_COMBO_DATA *CharacterParameter::GetFightComboDataConst() const {
  if (unknown5e0_1 && unknownd8.unknown00 != 0) {
    return &unknownd8;
  }
  return &unknownc0;
}

u32 CharacterParameter::GetLevel() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getLevel(false);
}

void EnemyParameter::AddHate(int index, int type, f32 hate) {
  if (static_cast<u32>(type) < 2) {
    HATE_DATA &data = unknown820[index >= 0 && index < HATE_COUNT ? index : 0];
    data.Set(type, data.unknown00[type] + hate);
  }
}

f32 CharacterParameter::GetBuffEffect(int buff) const {
  for (int i = 0; i < unknown598; i++) {
    if (unknown458[i].unknown00 == buff) {
      return unknown458[i].unknown08;
    }
  }

  return 0.0f;
}

bool CharacterParameter::IsBuffInfinite(int buff) const {
  for (int i = 0; i < unknown598; i++) {
    if (unknown458[i].unknown00 == buff) {
      return unknown458[i].unknown04 < 0.0f;
    }
  }

  return false;
}

const BUFF_DATA *CharacterParameter::GetBuffDataConst(int buff, int *index) const {
  for (int i = 0; i < unknown598; i++) {
    if (unknown458[i].unknown00 == buff) {
      if (index != nullptr) {
        *index = i;
      }

      return &unknown458[i];
    }
  }

  return nullptr;
}

f32 CharacterParameter::GetBuffRestFrame(int buff) const {
  for (int i = 0; i < unknown598; i++) {
    if (unknown458[i].unknown00 == buff) {
      return unknown458[i].unknown04;
    }
  }

  return 0.0f;
}

f32 CharacterParameter::GetBlowRotSpeed() const { return unknown5ad * mm::DEG_TO_RAD; }

bool CharacterParameter::IsBlowRot() const {
  if (unknown5ad == 0) {
    return false;
  }

  if (unknown5aa == 0 && unknown5ab == 0 && unknown5ac == 0) {
    return false;
  }

  return true;
}

bool CharacterParameter::GetBlowRotAxis(mm::Vec3 &axis) const {
  if ((unknown5aa | unknown5ab | unknown5ac) == 0) {
    return false;
  }

  axis = mm::Vec3(unknown5aa, unknown5ab, unknown5ac);
  f32 length = axis.unknown007();
  if (length <= 1e-06f) {
    axis = mm::Vec3::zero;
  } else {
    axis = axis * (1.0f / length);
  }
  return true;
}

bool CharacterParameter::IsProgressCoolTime() const {
  if (!unknown5df_1) {
    return false;
  }
  if (ChainAttackManager::get()->IsProc(true)) {
    return false;
  }
  return unknown5df_3;
}

void CharacterParameter::SetupLinkDistanceBonus() const {
  f32 bonus = 0.0f;
  ENHANCE_DATA data;
  if (GetEnhanceEffect(data, ENHANCE_LINK_DISTANCE_BONUS)) {
    bonus += data.unknown00;
  }
  unknown5a2 = bonus;
}

const ENHANCE_EFFECT_DATA *CharacterParameter::GetEnhanceEffectDataConst(int enhance) const {
  for (const ENHANCE_EFFECT_DATA &effect : unknownf0) {
    if (effect.unknown00 == enhance) {
      return &effect;
    }
  }

  return nullptr;
}

bool CharacterParameter::GetEnhanceEffect(ENHANCE_DATA &data, int enhance) const {
  if (!unknown5e0_2 && !InitializeEnhance()) {
    data.unknown001();
    return false;
  }
  int valueType = -1;
  f32 value = 0.0f;
  u16 displayValue = 0;
  u8 name = 0;
  bool isNameStyle = false;
  bool isFound = false;
  bool isMax = false;
  bool flag2 = false;
  bool flag1 = false;
  if (unknown5b0[enhance >> 3] & (1 << (enhance & 7))) {
    const ENHANCE_EFFECT_DATA *effect = GetEnhanceEffectDataConst(enhance);
    if (effect != nullptr) {
      isMax = effect->unknown06_3;
      f32 sum = effect->unknown08 + value;
      f32 max = fmaxf(effect->unknown08, value);
      value = isMax == false ? sum : max;
      displayValue = effect->unknown02;
      valueType = effect->unknown04;
      name = effect->unknown05;
      if (name != 0) {
        isNameStyle = effect->unknown06_0;
      }
      isFound = true;
    }
  }
  ENHANCE_DATA additional;
  if (GetAdditionalEnhanceEffect(additional, enhance, &valueType)) {
    if (!isMax) {
      value += additional.unknown00;
    } else {
      value = additional.unknown00 > fabsf(value) ? additional.unknown00 : value;
    }
    if (additional.unknown04 > displayValue) {
      displayValue = additional.unknown04;
    }
    flag2 = flag2 || additional.unknown07_2;
    if (additional.unknown06 != 0) {
      isNameStyle = additional.unknown07_0;
      name = additional.unknown06;
    }
    flag1 = flag1 || additional.unknown07_1;
  } else if (!isFound) {
    data.unknown001();
    return false;
  }
  switch (valueType) {
  case 0:
    value *= 0.01f;
    break;
  case 1:
    break;
  case 2:
    value = 1.0f;
    break;
  default:
    value = 0.0f;
    break;
  }
  data.unknown00 = value;
  data.unknown04 = displayValue;
  data.unknown06 = name;
  data.unknown07_0 = isNameStyle;
  data.unknown07_1 = flag1;
  data.unknown07_2 = flag2;
  if (enhance == 298) {
    BattleGlobal *global = BattleGlobal::get();
    f32 rate = displayValue * 0.01f;
    global->unknown5b7c = value;
    global->unknown5b84 = rate;
  }
  return true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: CharacterParameter::SetAdditionalEnhanceSub (0x7100067218). Tried without it: ENHANCE_EFFECT_DATA(), {}, a local zero object, a memset of the whole struct, a second store of
// the value, and this body written in place (directly, through a reference to the data or to the element, through a pointer).
static void clearEnhanceEffect(ENHANCE_EFFECT_DATA &data) {
  memset(&data, 0, sizeof(data.unknown00_u32));
  data.unknown08 = 0.0f;
}

void CharacterParameter::SetAdditionalEnhance(ADD_ENHANCE_TYPE type, int value) {
  SetAdditionalEnhanceSub(type, value);
  gf::GF_OBJ_HANDLE *handle = unknown10;
  CharacterParameter *parameter = nullptr;
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    parameter = character->GetCharacterParameter(true);
  }
  if (parameter == nullptr) {
    parameter = const_cast<CharacterParameter *>(DataManager::get()->SearchCharacterParameterConst(handle, true));
  }
  if (parameter != nullptr) {
    parameter->SetAdditionalEnhanceSub(type, value);
  }
}

void CharacterParameter::SetAdditionalEnhanceSub(ADD_ENHANCE_TYPE type, int value) {
  if (unknown3f8[type].unknown0c != value) {
    if (value != 0) {
      DataManager::GetEnhanceData(value, unknown3f8[type].m_ENHANCE_EFFECT_DATA, true);
    } else {
      clearEnhanceEffect(unknown3f8[type].m_ENHANCE_EFFECT_DATA);
    }
    unknown3f8[type].unknown0c = value;
  }
}

void CharacterParameter::SetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value) {
  if (!m_invalidTarget && unknown10 != gf::unknown020) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        parameter->SetSpecialEnhanceRate(type, rate);
      }
    }
    return;
  }
  if (static_cast<u32>(type) < SPECIAL_ENHANCE_COUNT) {
    unknown5c[type] = rate;
    unknown94[value] = value;
  }
}

void CharacterParameter::AddSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value) {
  if (!m_invalidTarget && unknown10 != gf::unknown020) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        parameter->AddSpecialEnhanceRate(type, rate, value);
      }
    }
    return;
  }
  if (static_cast<u32>(type) < SPECIAL_ENHANCE_COUNT && rate != 0.0f) {
    unknown5c[type] += rate;
    unknown94[value] = value;
  }
}

void CharacterParameter::MinSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value) {
  if (!m_invalidTarget && unknown10 != gf::unknown020) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        parameter->MinSpecialEnhanceRate(type, rate, value);
      }
    }
    return;
  }
  if (static_cast<u32>(type) < SPECIAL_ENHANCE_COUNT && rate != 0.0f) {
    f32 current = unknown5c[type];
    unknown5c[type] = current == 0.0f ? rate : (current < rate ? current : rate);
    unknown94[value] = value;
  }
}

void CharacterParameter::MaxSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value) {
  if (!m_invalidTarget && unknown10 != gf::unknown020) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        parameter->MaxSpecialEnhanceRate(type, rate, value);
      }
    }
    return;
  }
  if (static_cast<u32>(type) < SPECIAL_ENHANCE_COUNT && rate != 0.0f) {
    f32 current = unknown5c[type];
    unknown5c[type] = current == 0.0f ? rate : (current > rate ? current : rate);
    unknown94[value] = value;
  }
}

f32 CharacterParameter::GetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, int *value) const {
  if (!m_invalidTarget && unknown10 != gf::unknown020) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        return parameter->GetSpecialEnhanceRate(type, value);
      }
    }
    return 0.0f;
  }
  if (static_cast<u32>(type) < SPECIAL_ENHANCE_COUNT) {
    if (value != nullptr) {
      *value = unknown94[type];
    }
    return unknown5c[type];
  }
  return 0.0f;
}

int CharacterParameter::GetGender() const {
  gf::DataParamAcc acc(unknown08);
  return acc.getGender();
}

int CharacterParameter::GetAttribute() const {
  gf::DataParamAcc acc(unknown08);
  return acc.getAttribute(-1, false);
}

int CharacterParameter::GetBaseSTR() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getStrength(false);
}

int CharacterParameter::GetBaseDEX() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getDex(false);
}

int CharacterParameter::GetBaseAGI() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getAgility(false);
}

int CharacterParameter::GetBaseLUK() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getLuck(false);
}

int CharacterParameter::GetBaseEtherPower() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getPowerEther(false);
}

int CharacterParameter::GetBasePArmor() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getPArmor(false);
}

int CharacterParameter::GetBaseEArmor() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getEArmor(false);
}

int CharacterParameter::GetBaseCriticalPercent() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getCriticalRate(false);
}

int CharacterParameter::GetBaseGuardPercent() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getGuardRate(false);
}

int CharacterParameter::GetBaseResistPowerAttack() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return static_cast<s8>(acc.getResistancePower());
}

int CharacterParameter::GetBaseResistEtherAttack() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return static_cast<s8>(acc.getResistanceEther());
}

void CharacterParameter::GetBaseDamage(u32 &minimum, u32 &maximum) const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  minimum = acc.getNorAtkDmgMin(false);
  maximum = acc.getNorAtkDmgMax(false);
}

int CharacterParameter::GetSTR() const {
  int value = GetBaseSTR();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_STRENGTH_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_STRENGTH, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetDEX() const {
  int value = GetBaseDEX();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_DEX_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_DEX, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetAGI() const {
  int value = GetBaseAGI();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_AGILITY_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_AGILITY, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetLUK() const {
  int value = GetBaseLUK();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_LUCK_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_LUCK, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetEtherPower() const {
  int value = GetBaseEtherPower();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_POWER_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_POWER, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetPArmor() const {
  int value = GetBasePArmor();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_PHYSICAL_ARMOR_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_PHYSICAL_ARMOR, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetEArmor() const {
  int value = GetBaseEArmor();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_ARMOR_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_ARMOR, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetCriticalPercent() const {
  int value = GetBaseCriticalPercent();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_CRITICAL_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_CRITICAL, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetGuardPercent() const {
  int value = GetBaseGuardPercent();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_GUARD_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_GUARD, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetResistPowerAttack() const {
  int value = GetBaseResistPowerAttack();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_PHYSICAL_ARMOR_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_PHYSICAL_ARMOR, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

int CharacterParameter::GetResistEtherAttack() const {
  int value = GetBaseResistEtherAttack();
  ENHANCE_DATA data;
  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_ARMOR_RATE, nullptr)) {
    value += static_cast<int>(value * data.unknown00);
  }

  if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_ETHER_ARMOR, nullptr)) {
    value += static_cast<int>(data.unknown00);
  }

  return value;
}

PlayerParameter::PlayerParameter() : unknown5e8(nullptr), m_artsPaletteNum(0), m_bladeChangeType(0) {}

// Inferred role: puts a normal attack arts into a slot; original name unknown.
inline void CharacterParameter::unknown002(ARTS_SLOT_DATA *slot, int type, int index, int id) {
  if (slot->unknown003(id)) {
    slot->unknown01_3 = type;
    slot->unknown01_6 = index;
  }
  slot->unknown02_2 = 1;
  slot->unknown02_5 = 1;
  slot->unknown03_0 = unknown5ae;
  ARTS_DATA data;
  slot->GetArtsData(data);
  for (int i = 0; i < ARTS_LEVEL_COUNT; i++) {
    slot->unknown0c[i] = data.unknown90[i].unknown02;
  }
}

void PlayerParameter::InitializeArtsPalette(int) {
  int num = m_artsPaletteNum;
  for (int i = 0; i < num; i++) {
    CharacterParameter::InitializeArtsPalette(i);
    if (m_invalidTarget) {
      continue;
    }
    ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(GetArtsPaletteDataConst(i));
    int weapon = GetWeaponID(i);
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_ITM_PC_WPN);
    int type = 0;
    if (weapon != 0) {
      type = static_cast<u8>(Bdat::getValCheck(bdat, "WpnType", weapon, 1));
    }
    if (type != 0) {
      unknown002(palette->unknown001(0, true), ARTS_DATA::DATA_TYPE_DRIVER, 0, BattleGlobal::get()->GetNormalAttackArtsID(unknown24, type, 0));
      unknown002(palette->unknown001(1, true), ARTS_DATA::DATA_TYPE_DRIVER, 1, BattleGlobal::get()->GetNormalAttackArtsID(unknown24, type, 1));
      unknown002(palette->unknown001(2, true), ARTS_DATA::DATA_TYPE_DRIVER, 2, BattleGlobal::get()->GetNormalAttackArtsID(unknown24, type, 2));
    } else {
      for (int j = 0; j < 3; j++) {
        palette->unknown001(j, true)->unknown002();
      }
    }
  }
}

void PlayerParameter::InitializeAttackParam() {
  CharacterParameter::InitializeAttackParam();
  int weapon = GetWeaponID(-1);
  unknownb0Data.unknownb2 = GetEquipAccessory();
  unknownb0Data.unknownb0 = weapon;
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_ITM_PC_WPN);
  int type = 0;
  if (weapon != 0) {
    type = static_cast<u8>(Bdat::getValCheck(bdat, "WpnType", weapon, 1));
  }
  unknownb0Data.unknownb4Data.unknownbc_0 = type;
  if (type != 0) {
    u8 *bdatType = gf::GfDataBdat::getFP(gf::BDAT_ITM_PC_WPN_TYPE);
    unknownb0Data.unknownb4Data.unknownbb_5 = Bdat::getValCheck(bdatType, "EffType", unknownb0Data.unknownb4Data.unknownbc_0, 1);
    unknownb0Data.unknownb4Data.unknownb7 = Bdat::getValCheck(bdatType, "JustRange", unknownb0Data.unknownb4Data.unknownbc_0, 1);
    unknownb0Data.unknownb4Data.unknownb8 = Bdat::getValCheck(bdatType, "JustRange2", unknownb0Data.unknownb4Data.unknownbc_0, 1);
  } else {
    unknownb0Data.unknownb4Data.unknownbb_5 = 0;
  }
  if (weapon != 0) {
    unknownb0Data.unknownb4Data.unknownb4 = Bdat::getValCheck(bdat, "Damage", weapon, 2);
    unknownb0Data.unknownb4Data.unknownb6 = Bdat::getValCheck(bdat, "Stability", weapon, 1);
  } else {
    unknownb0Data.unknownb4Data.unknownb4 = 0;
    unknownb0Data.unknownb4Data.unknownb6 = 0;
  }
  unknownb0Data.unknownb4Data.unknownb9 = ATTACK_PARAM_DATA::unknown006();
  unknownb0Data.unknownb4Data.unknownbb_0 = 0;
}

void PlayerParameter::Initialize(gf::GF_OBJ_HANDLE *handle) {
  CharacterParameter::Initialize(handle);
  unknown1c = Misc::GetPartyID(handle);
  int type = gf::GfObjUtil::getObjType(handle);
  m_invalidTarget = type == 4;
  if (type == 4) {
    unknown5a0 = gf::GfGameUtil::getKizunaLink(unknown24);
  }
  unknown5a7Data.unknown5a7_6 = 0;
  unknown5a7Data.unknown5a8_4 = 4;
  if (type == 4) {
    m_bladeChangeType = 0;
  } else {
    m_bladeChangeType = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_CHR_DR), "Personality", unknown24, 1);
  }
  if (unknown5e8 != nullptr) {
    delete[] unknown5e8;
    unknown5e8 = nullptr;
  }
  m_artsPaletteNum = type == 4 ? 1 : 5;
  // __LINE__ must be 3020 as in the original file: it is an argument of operator new[].
#line 3020
  unknown5e8 = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ARTS_PALETTE_DATA[m_artsPaletteNum];
  unknown660 = -1;
  ResetUseWeapon();
}

PlayerParameter::~PlayerParameter() {
  if (unknown5e8 != nullptr) {
    delete[] unknown5e8;
    unknown5e8 = nullptr;
  }
}

void PlayerParameter::ResetUseWeapon() {
  for (int i = 0; i < gf::WEAPON_TYPE_UNKNOWN_26 + 1; i++) {
    unknown5f0[i] = 0;
  }

  unknown65c = 0;
}

void PlayerParameter::CheckChangeArtsPalette() {
  if (unknown5df_0 && !unknown5df_1 && !BattleGlobal::get()->unknown65de_0) {
    InitializeArtsPalette(0);
  }
}

void PlayerParameter::SetupPouchDamageArmor() {
  if (unknown660 >= 0) {
    return;
  }

  f32 rate = DataManager::get()->GetPouchBuffParam(DataManager::POUCH_BUFF_TYPE_DAMAGE_ARMOR, unknown1c);
  int armor = 0;
  if (!(rate <= 0.0f)) {
    u32 maxHp = gf::GfGameUtil::getMaxHp(unknown08, unknown5a7Data.unknown5a7_0, unknown18);
    ENHANCE_DATA data;
    if (GetAdditionalEnhanceEffect(data, ADD_ENHANCE_TYPE_HP, nullptr)) {
      maxHp += static_cast<int>(data.unknown00);
    }
    f32 hp = maxHp;
    armor = NextFloat(rate * 0.01f * hp);
  }
  unknown660 = armor;
}

bool PlayerParameter::InitializeEnhance() const {
  u32 id;
  if (!m_invalidTarget) {
    id = unknown24;
  } else {
    gf::DataParamAcc acc(unknown10);
    id = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
  }
  if (id == 0) {
    return false;
  }
  mm::mtl::FixedVector<u16, 64> enhances;
  if (gf::GfDataDriver::getValidEnhance(enhances, id)) {
    for (u16 enhance : enhances) {
      AddEnhance(enhance);
    }
  }
  CharacterParameter::InitializeEnhance();
  SetupLinkDistanceBonus();
  return true;
}

void PlayerParameter::Update(const fw::UpdateInfo &updateInfo, bool) {
  if (!unknown5df_0) {
    return;
  }
  int party = Misc::GetPartyID(unknown08);
  if (party == -1) {
    party = unknown1c;
  }
  unknown1c = party;
  gf::GF_OBJ_HANDLE *handle;
  if (m_invalidTarget) {
    handle = gf::GfGameParty::getHandleDriver(party);
  } else {
    int blade = GetBladeIndex();
    if (blade >= 0) {
      handle = gf::GfGameParty::getHandleBlade(party, blade);
    } else {
      handle = gf::unknown020;
    }
    if (unknown24 == 1) {
      int type = BattleGlobal::get()->unknown65dc;
      int from = -1;
      int to = -1;
      if (blade == 3) {
        from = 3;
        to = type;
      } else if (blade == type) {
        from = type;
        to = 3;
      }
      if (from >= 0 && to >= 0) {
        const ARTS_PALETTE_DATA &source = unknown5e8[from];
        ARTS_PALETTE_DATA &destination = unknown5e8[to];
        for (int i = 0; i < 19; i++) {
          const ARTS_SLOT_DATA *sourceSlot = &source.GetSlotDataConst(i, false);
          ARTS_SLOT_DATA *slot = destination.unknown001(i, false);
          slot->unknown04 = sourceSlot->unknown04;
        }
      }
    }
  }
  bool isIgnoreBuddy = true;
  if (handle != gf::unknown020) {
    if (!m_invalidTarget) {
      gf::GfObjAcc acc(handle);
      isIgnoreBuddy = gf::GfDataBlade::isDummyBlade(acc.getBdatId());
    } else {
      gf::DataParamAcc acc(handle);
      isIgnoreBuddy = acc.isScenarioMask();
      if (isIgnoreBuddy) {
        handle = Utility::GetLeader();
      }
    }
  }
  SetBuddy(handle, isIgnoreBuddy);
  CharacterParameter::Update(updateInfo, false);
}

void PlayerParameter::BattleStart(int arg) {
  if (m_invalidTarget) {
    unknown5a0 = gf::GfGameUtil::getKizunaLink(unknown24);
  }
  CharacterParameter::BattleStart(arg);
  SetupPouchDamageArmor();
  ResetUseWeapon();
}

void PlayerParameter::BattleEnd() {
  CharacterParameter::BattleEnd();
  ResetUseWeapon();
}

void PlayerParameter::BattleEndInitialize() {
  CharacterParameter::BattleEndInitialize();
  unknown660 = -1;
}

void PlayerParameter::WritebackRecast(GROUP_DATA *groupData) {
  if (unknown5df_1 && m_invalidTarget) {
    const ARTS_PALETTE_DATA *palette = GetArtsPaletteDataConst(-1);
    for (int i = 0; i < 3; i++) {
      const ARTS_SLOT_DATA *slot = &palette->GetSlotDataConst(i, false);
      bool isValid = slot->unknown00_0 != 0;
      f32 recast = slot->unknown04;
      groupData->unknowne4[i] = isValid ? recast : 0.0f;
    }
  }
}

void PlayerParameter::AddUseWeapon(int weapon) {
  unknown5f0[weapon]++;
  unknown65c++;
}

f32 PlayerParameter::GetUseWeaponRate(int weapon) const {
  if (unknown65c == 0) {
    return weapon == unknownb0Data.unknownb4Data.unknownbc_0 ? 1.0f : 0.0f;
  }

  u32 count = unknown5f0[weapon];
  if (count >= unknown65c) {
    return 1.0f;
  }
  return static_cast<f32>(count) / unknown65c;
}

const ARTS_PALETTE_DATA *PlayerParameter::GetArtsPaletteDataConst(int index) const {
  if (index < 0) {
    index = m_invalidTarget ? 0 : GetBladeIndex();
  }

  return &unknown5e8[index];
}

u32 PlayerParameter::CalcDamageArmorEx(u32 damage) {
  SetupPouchDamageArmor();
  u32 armor = unknown660;
  if (armor != 0) {
    if (armor >= damage) {
      unknown660 = armor - damage;
      damage = 0;
    } else {
      damage -= armor;
      unknown660 = 0;
    }
  }
  return damage;
}

void PlayerParameter::ResetRecast() {
  if (unknown5e8 == nullptr) {
    return;
  }

  u8 num = m_artsPaletteNum;
  for (int i = 0; i < num; i++) {
    const_cast<ARTS_PALETTE_DATA *>(GetArtsPaletteDataConst(i))->ResetAllRecast();
  }
}

int PlayerParameter::GetBladeIndex() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getBladeSet(false);
}

int PlayerParameter::GetWeaponID(int slot) const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getEquipWeapon(slot, false);
}

int PlayerParameter::GetEquipAccessory() const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  return acc.getEquipAcce(0, false);
}

int PlayerParameter::GetIdeaLevel(int idea) const {
  gf::DataParamAcc acc(m_invalidTarget ? unknown10 : unknown08);
  gf::DataIdeaAcc ideaAcc(acc);
  return ideaAcc.getLevel(idea);
}

EnemyParameter::EnemyParameter()
    : unknown850(-1), unknown854(0), unknown85c(-1.0f), unknown860(0), m_angryAuraID(0), m_angryAttr(0xff), m_overwriteAttr(9), unknown869(9), m_eatNum(0), unknown86b(0), m_angry(false),
      unknown86c_1(false), unknown86c_2(false), m_eatTarget(false), m_child(false), m_invalidHikariSp(false), m_alwaysKakusei(false), m_invalidTarget(false), m_levelDiffDamageCorrect(true),
      m_fallDeadDrop(true) {}

void EnemyParameter::PostUpdate(const fw::UpdateInfo &) {
  if (unknown5df_0 && unknown5df_1) {
    for (int i = 0; i < HATE_COUNT; i++) {
      gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(i);
      if (handle == gf::unknown020) {
        continue;
      }
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
      if (character == nullptr) {
        continue;
      }
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter == nullptr) {
        continue;
      }
      f32 hate = parameter->GetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE_UNKNOWN_2, nullptr);
      if (hate != 0.0f) {
        AddHate(i, 0, hate);
      }
      unknown820[i].unknown08 = parameter->GetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE_UNKNOWN_1, nullptr) + 1.0f;
    }
  }
}

bool EnemyParameter::InitializeEnhance() const {
  const u32 *arrange = &unknown24;
  if (CharacterParameter::m_invalidTarget) {
    gf::GF_OBJ_HANDLE *handle = unknown10;
    const CharacterParameter *parameter = nullptr;
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
    if (character != nullptr) {
      parameter = character->GetCharacterParameterConst(true);
    }
    if (parameter == nullptr) {
      parameter = DataManager::get()->SearchCharacterParameterConst(handle, true);
    }
    if (parameter == nullptr) {
      return false;
    }
    arrange = &parameter->unknown24;
  }
  u32 id = *arrange;
  if (id == 0) {
    return false;
  }
  mm::mtl::FixedVector<u16, 64> enhances;
  if (gf::GfDataEnemy::getValidEnhance(enhances, id)) {
    for (u16 enhance : enhances) {
      AddEnhance(enhance);
    }
  }
  CharacterParameter::InitializeEnhance();
  SetupLinkDistanceBonus();
  return true;
}

void EnemyParameter::Update(const fw::UpdateInfo &updateInfo, bool isUpdateHate) {
  if (!unknown5df_0) {
    return;
  }
  if (IsAngry()) {
    bool isEnd = false;
    if (!unknown5df_1) {
      unknown860 += updateInfo.unknown04;
      if (unknown860 >= 1.0f) {
        isEnd = true;
      }
    } else {
      unknown860 = 0.0f;
    }
    if (unknown85c > 0.0f) {
      unknown85c -= updateInfo.unknown04;
      isEnd |= unknown85c <= 0.0f;
    }
    if (isEnd) {
      SetAngry(false, -1.0f);
    }
  }
  CheckChangeAttr();
  HateProc(updateInfo, isUpdateHate);
  if ((CharacterParameter::m_invalidTarget || unknown10 != gf::unknown020) && unknown5df_6) {
    mm::mtl::FixedVector<u8, CHARACTER_COUNT> list;
    Utility::GetCharacterList(list, unknown08, Utility::CHECK_CHR_NUM_MODE_FRIEND, 0x10);
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *character = characterManager->GetCharacterConst(id);
      const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
      if (parameter != nullptr && parameter->unknown10 == unknown08) {
        SetBuddy(character->unknown118, false);
        break;
      }
    }
  }
  CharacterParameter::Update(updateInfo, false);
}

bool EnemyParameter::SetAngry(bool isAngry, f32 time) {
  int aura = GetAngryAuraID();
  if (aura == 0) {
    return false;
  }

  if (IsAngry() != isAngry) {
    unknown85c = isAngry ? time : -1.0f;
    m_angry = isAngry;
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_AURA);
    {
      mm::mtl::FixStr<32> column;
      for (int i = 0; i < 3; i++) {
        SetAdditionalEnhance(static_cast<ADD_ENHANCE_TYPE>(ADD_ENHANCE_TYPE_DEX_RATE + i), isAngry ? static_cast<u16>(Bdat::getValCheck(bdat, column.format("Enhance%d", i + 1).c_str(), aura, 2)) : 0);
      }
    }
    CharacterManager *manager = CharacterManager::get();
    BattleCharacter *character = manager->GetCharacterConst(unknown5ae);
    if (isAngry) {
      u32 attribute = static_cast<u8>(Bdat::getValCheck(bdat, "ChangeAtr", aura, 1));
      if (attribute == 0xfe) {
        attribute = static_cast<int>(ml::mtRandf1() * 8.0f) + 1;
        mm::clampRef<u32>(attribute, 1u, 8u);
      }
      m_angryAttr = attribute;
      u16 name = Bdat::getValCheck(bdat, "Name", aura, 2);
      if (name) {
        gf::GfMenuObjDamageBuff::OpenParam param;
        u32 textId = name;
        param.unknown00 = 0;
        param.unknown04 = 0;
        param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_AURA_MS);
        param.unknown18 = textId;
        param.unknown20 = character->unknown10;
        param.unknown20.y += unknown38;
        gf::GfMenuObjDamageBuff::open(param);
      }
      {
        ENHANCE_DATA data;
        if (GetAdditionalEnhanceEffect(data, 344, nullptr)) {
          for (int i = 0; i < HATE_COUNT; i++) {
            unknown820[i].unknown001();
          }
        }
        if (GetAdditionalEnhanceEffect(data, 348, nullptr)) {
          character->unknown180.MulRestTimeSpeed(data.unknown00 + 1.0f);
        }
        if (GetAdditionalEnhanceEffect(data, 349, nullptr)) {
          unknown86b += static_cast<int>(data.unknown00);
        }
        if (GetAdditionalEnhanceEffect(data, 351, nullptr)) {
          AngryInfection(data.unknown00);
        }
      }
      character->NotifyAngryStart();
      {
        mm::mtl::FixedVector<u8, CHARACTER_COUNT> list;
        Utility::GetCharacterList(list, unknown08, Utility::CHECK_CHR_NUM_MODE_ENEMY, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE);
        for (u8 id : list) {
          manager->GetCharacterConst(id)->NotifyEnemyAngry(unknown08);
        }
      }
      BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(8), 0, nullptr);
    } else {
      unknown86b = 0;
      character->NotifyAngryEnd();
    }
    return true;
  }

  if (isAngry) {
    if (time < 0.0f) {
      unknown85c = time;
    } else if (unknown85c >= 0.0f) {
      unknown85c = unknown85c > time ? unknown85c : time;
    }
  }
  return false;
}

// Inferred role: how the first hate target is chosen, the Hate0Target column of CHR_EnParam; original name unknown.
enum class unknown003 : u8 {
  HATE_TARGET_UNKNOWN_0,
  HATE_TARGET_UNKNOWN_1,
  HATE_TARGET_UNKNOWN_2,
  HATE_TARGET_UNKNOWN_3,
  HATE_TARGET_UNKNOWN_4,
  HATE_TARGET_UNKNOWN_5,
  HATE_TARGET_UNKNOWN_6,
  HATE_TARGET_UNKNOWN_7,
  HATE_TARGET_UNKNOWN_8,
  HATE_TARGET_UNKNOWN_9
};

void EnemyParameter::HateProc(const fw::UpdateInfo &updateInfo, bool isUpdate) {
  if (!unknown5df_1 || CharacterParameter::m_invalidTarget) {
    unknown86c_1 = false;
    for (int i = 0; i < HATE_COUNT; i++) {
      unknown820[i].unknown001();
    }
    unknown850 = -1;
    unknown854 = 0.0f;
    return;
  }

  BattleCharacter *drivers[HATE_COUNT];
  bool isDead[HATE_COUNT];
  for (int i = 0; i < HATE_COUNT; i++) {
    gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(i);
    BattleCharacter *driver = handle != gf::unknown020 ? CharacterManager::get()->GetCharacterConst(handle) : nullptr;
    bool isEnd = driver == nullptr || driver->IsDead(0);
    drivers[i] = driver;
    isDead[i] = isEnd;
  }

  bool isKakusei = false;
  if (BattleGlobal::get()->unknown65df_4) {
    isKakusei = true;
  }
  mm::Vec3 position;
  bool isValid = Misc::GetObjectTransform(unknown08, position, Misc::TRANS_TYPE_POSITION);
  const BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
  int target = -1;
  if (IsInvalidTarget()) {
    unknown86c_1 = false;
    for (int i = 0; i < HATE_COUNT; i++) {
      unknown820[i].unknown001();
    }
    int candidates[HATE_COUNT];
    int num = 0;
    for (int i = 0; i < HATE_COUNT; i++) {
      if (!isDead[i]) {
        candidates[num++] = i;
      }
    }
    if (num == 1) {
      target = candidates[0];
    } else if (num > 0) {
      target = candidates[ml::mtRand(num)];
    }
  } else {
    f32 radius = balance->unknown94;
    f32 best = 0.0f;
    bool isUpdated = unknown86c_1;
    for (int i = 0; i < HATE_COUNT; i++) {
      HATE_DATA &data = unknown820[i];
      BattleCharacter *driver = drivers[i];
      if (isDead[i]) {
        if (!data.unknown0d) {
          f32 rate;
          if (driver != nullptr && (rate = driver->SatisfyEnhanceCondition(371, 0, 0.0f, nullptr, true)) > 0.0f) {
            for (int type = 0; type < 2; type++) {
              MulHate(i, type, rate);
            }
          } else {
            data.unknown001();
          }
          data.unknown0d = true;
        }
      } else {
        data.unknown0d = false;
        CharacterParameter *parameter = driver != nullptr ? driver->GetCharacterParameter(true) : nullptr;
        if (!isUpdated && parameter != nullptr) {
          ENHANCE_DATA enhance;
          if (parameter->GetEnhanceEffect(enhance, 167)) {
            data.unknown00[0] += enhance.unknown00;
          }
        }
        bool isOut = false;
        if (!isKakusei) {
          if (isUpdate) {
            isOut = isValid && !Misc::CheckInRange(position, driver, radius, false);
            if (isOut) {
              f32 hate = data.unknown00[0];
              if (hate > 0.0f && parameter != nullptr) {
                f32 decay = (balance->unknown8c + balance->unknown8e * (static_cast<f32>(parameter->GetLevel()) - 1.0f)) * (1.0f / 30.0f);
                decay = data.unknown08 * decay;
                data.unknown00[0] = hate > decay ? hate - decay : 0.0f;
              }
            }
            if (data.unknown00[1] > 0.0f) {
              f32 decay = balance->unknown8a * data.unknown08;
              if (isOut) {
                decay *= balance->unknown90 * 0.01f;
              }
              data.unknown00[1] = data.unknown00[1] > decay ? data.unknown00[1] - decay : 0.0f;
            }
          }
        }
        f32 hate = 0.0f;
        for (int type = 0; type < 2; type++) {
          hate += data.unknown00[type];
        }
        if (i == unknown850) {
          hate = __builtin_fmaxf(hate, 0.01f);
        }
        if (hate > best) {
          best = hate;
          target = i;
        }
      }
    }
  }
  unknown86c_1 = true;

  if (target < 0 && isValid) {
    unknown003 type;
    {
      gf::DataParamAcc acc(unknown08);
      int param = acc.getBdatIdEnParam();
      type = static_cast<unknown003>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM), "Hate0Target", param, 1));
    }
    const gf::GfBdatChrEnArrange *arrange = gf::GfBdatChrEnArrange::get();
    u32 enemy = unknown24;
    u32 areaType = arrange->getChrEnArrangeBatAreaType(enemy);
    f32 range;
    if (areaType == 1 || areaType == 3) {
      range = FLT_MAX;
    } else {
      u32 interval = arrange->getChrEnArrangeBatInterval(enemy);
      f32 radiusArea = interval == 0 ? 40.0f : interval;
      range = radiusArea * radiusArea;
    }
    int bestValue = 0;
    f32 bestRate = 0.0f;
    for (int i = 0; i < HATE_COUNT; i++) {
      if (isDead[i]) {
        continue;
      }
      BattleCharacter *driver = drivers[i];
      gf::DataParamAcc acc(driver->unknown118);
      if (acc.isScenarioMask()) {
        continue;
      }
      f32 distance = Misc::CalcSquareLengthXZ(position, driver->unknown10);
      if (distance >= range) {
        continue;
      }
      switch (type) {
      case unknown003::HATE_TARGET_UNKNOWN_0:
        if (target < 0) {
          target = i;
        } else {
          if (ml::mtRandf1() < bestRate * -0.1f + 0.5f) {
            target = i;
          }
          bestRate += 1.0f;
        }
        break;
      case unknown003::HATE_TARGET_UNKNOWN_1: {
        int value = driver->GetCharacterParameterConst(true)->GetHP();
        if (value > bestValue) {
          bestValue = value;
          target = i;
        }
        break;
      }
      case unknown003::HATE_TARGET_UNKNOWN_2: {
        int value = driver->GetCharacterParameterConst(true)->GetHP();
        if (bestValue == 0 || value < bestValue) {
          bestValue = value;
          target = i;
        }
        break;
      }
      case unknown003::HATE_TARGET_UNKNOWN_3:
      case unknown003::HATE_TARGET_UNKNOWN_4: {
        const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
        int strength = parameter->GetSTR();
        int ether = parameter->GetEtherPower();
        int weapon = driver->GetWeaponAttack(false, true);
        int value = strength + ether + weapon;
        bool isLess = bestValue == 0 || value < bestValue;
        bool isMore = value > bestValue;
        bool isBetter = type != unknown003::HATE_TARGET_UNKNOWN_3 ? isLess : isMore;
        if (isBetter) {
          bestValue = value;
          target = i;
        }
        break;
      }
      case unknown003::HATE_TARGET_UNKNOWN_5:
      case unknown003::HATE_TARGET_UNKNOWN_6: {
        const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
        int value = parameter->GetPArmor() + parameter->GetEArmor();
        bool isBetter;
        if (type == unknown003::HATE_TARGET_UNKNOWN_5) {
          isBetter = value > bestValue;
        } else {
          isBetter = bestValue == 0 || value < bestValue;
        }
        if (isBetter) {
          bestValue = value;
          target = i;
        }
        break;
      }
      case unknown003::HATE_TARGET_UNKNOWN_7:
        if (bestRate <= 0.0f || distance < bestRate) {
          bestRate = distance;
          target = i;
        }
        break;
      case unknown003::HATE_TARGET_UNKNOWN_8:
        if (distance > bestRate) {
          bestRate = distance;
          target = i;
        }
        break;
      case unknown003::HATE_TARGET_UNKNOWN_9:
        if (target < 0 || driver->IsControlCharacter()) {
          target = i;
        }
        break;
      }
    }
  }

  if (isKakusei) {
    for (int i = 0; i < HATE_COUNT; i++) {
      if (!isDead[i] && drivers[i]->unknowncc8 == 1) {
        unknown850 = i;
        return;
      }
    }
  }
  unknown854 -= updateInfo.unknown04;
  if (target != unknown850 && (unknown854 <= 0.0f || unknown850 < 0 || isDead[unknown850])) {
    unknown850 = target;
    unknown854 = IsInvalidTarget() ? balance->unknowna2 : 1.0f;
  }
}

void EnemyParameter::Initialize(gf::GF_OBJ_HANDLE *handle) {
  CharacterParameter::Initialize(handle);
  bool isEnemyBlade = false;
  {
    gf::GfObjAcc acc(handle);
    if (acc.isEnemyBlade()) {
      CharacterParameter::m_invalidTarget = true;
      isEnemyBlade = true;
    }
  }
  gf::GF_OBJ_HANDLE *buddy = gf::GfMountManager::getHandle(handle, static_cast<gf::GFATTACH>(0), static_cast<gf::OPTMNT>(isEnemyBlade ? 1 : 3));
  bool isIgnoreBuddy = true;
  if (buddy != gf::unknown020) {
    isIgnoreBuddy = !CharacterParameter::m_invalidTarget && unknown10 != gf::unknown020 && gf::GfDataBlade::isDummyBlade(gf::GfBdatChrEnArrange::get()->getChrEnArrangeBladeID(unknown24));
  }
  if (buddy == handle) {
    buddy = gf::unknown020;
    isIgnoreBuddy = true;
  }
  SetBuddy(buddy, isIgnoreBuddy);
  const gf::SDataEnemy *data;
  {
    gf::DataParamAcc acc(unknown08);
    data = acc.getSDataEnemy();
  }
  u32 enemy = unknown24;
  u32 resource = data->unknown44;
  gf::GfBdatRsc *rsc = gf::GfBdatRsc::get();
  unknown5a7Data.unknown5a8_4 = rsc->getRscEnTypeFamily(resource);
  unknown5a7Data.unknown5a7_6 = rsc->getRscEnMaterial(resource);
  gf::GfBdatChrEnArrange *arrange = gf::GfBdatChrEnArrange::get();
  m_invalidTarget = isEnemyBlade || arrange->isChrEnArrangeFlagNoTarget(enemy);
  m_invalidHikariSp = arrange->isChrEnArrangeFlagHikariSP4(enemy);
  m_alwaysKakusei = arrange->isChrEnArrangeFlagHomuri(enemy);
  m_child = arrange->isChrEnArrangeFlagChild(enemy);
  m_invalidWarp = arrange->isChrEnArrangeFlagNoWarp(enemy);
  m_levelDiffDamageCorrect = !arrange->isChrEnArrangeFlagIgnoreLevPow(enemy);
  m_fallDeadDrop = !arrange->isChrEnArrangeFlagSalvage(enemy);
  if (isEnemyBlade) {
    int blade = arrange->getChrEnArrangeBladeID(enemy);
    int set = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_CHR_BL), "BKLSet", blade, 2));
    unknown5a0 = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_BL_KIZUNA_LINK_SET), "KizunaLink1", set, 2);
  }
  {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM);
    gf::DataParamAcc acc(unknown08);
    u16 aura = Bdat::getValCheck(bdat, "Aura", acc.getBdatIdEnParam(), 2);
    unknown85c = -1.0f;
    m_angryAttr = 0xff;
    unknown86b = 0;
    m_angryAuraID = aura;
    m_angry = false;
  }
  m_deadSEID = rsc->getRscEnDeadSeNum(resource);
  m_eatTarget = rsc->isRscEnFlagBait(resource);
  m_overwriteAttr = 9;
}

void EnemyParameter::InitializeArtsPalette(int index) {
  CharacterParameter::InitializeArtsPalette(index);
  if (CharacterParameter::m_invalidTarget) {
    return;
  }
  int top;
  {
    gf::DataParamAcc acc(unknown08);
    int enemy = acc.getBdatIdEnParam();
    top = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM), "NormalAttackTop", enemy, 2));
  }
  if (top == 0) {
    return;
  }
  const ARTS_PALETTE_DATA *palette = GetArtsPaletteDataConst(index);
  for (int i = 0; i < 3; i++) {
    ARTS_SLOT_DATA *slot = palette->unknown001(i, true);
    unknown002(slot, ARTS_DATA::DATA_TYPE_ENEMY, i, top + i);
  }
}

void EnemyParameter::InitializeAttackParam() {
  CharacterParameter::InitializeAttackParam();
  u32 enParam = gf::DataParamAcc(unknown08).getBdatIdEnParam();
  int weapon = GetWeaponID(-1);
  unknownb0Data.unknownb4Data.unknownbc_0 = 0;
  unknownb0Data.unknownb4Data.unknownbb_5 = 2;
  unknownb0Data.unknownb0 = weapon;
  unknownb0Data.unknownb4Data.unknownb4 = 1;
  unknownb0Data.unknownb4Data.unknownb6 = BtlSystemBalanceAccess::get()->unknown2c;
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM);
  int flags = 0;
  if (Bdat::getFlagVal(bdat, "Flag", enParam, "GrdDirFront")) {
    flags |= 1;
  }
  if (Bdat::getFlagVal(bdat, "Flag", enParam, "GrdDirLeft")) {
    flags |= 2;
  }
  if (Bdat::getFlagVal(bdat, "Flag", enParam, "GrdDirRight")) {
    flags |= 4;
  }
  if (Bdat::getFlagVal(bdat, "Flag", enParam, "GrdDirBack")) {
    flags |= 8;
  }
  unknownb0Data.unknownb4Data.unknownbb_0 = flags;
  unknownb0Data.unknownb4Data.unknownb9.unknown00 = Bdat::getValCheck(bdat, "RstFiCombo", enParam, 2);
  unknownb0Data.unknownb4Data.unknownb9.unknown01 = Bdat::getValCheck(bdat, "IvdFiCombo", enParam, 2);
}

EnemyParameter::~EnemyParameter() { DataManager::get()->ReleaseEnemyGroup(unknown08); }

const gf::SDataEnemy *EnemyParameter::GetEnemyData() const {
  gf::DataParamAcc acc(unknown08);
  return acc.getSDataEnemy();
}

void CharacterParameter::SetBuddy(gf::GF_OBJ_HANDLE *handle, bool isIgnoreBuddy) {
  unknown10 = handle;
  this->unknown5df_6 = isIgnoreBuddy;
}

void EnemyParameter::BattleEnd() {
  CharacterParameter::BattleEnd();
  DataManager::get()->ReleaseEnemyGroup(unknown08);
}

void EnemyParameter::BattleEndInitialize() { CharacterParameter::BattleEndInitialize(); }

void EnemyParameter::MulHate(int index, int type, f32 rate) {
  if (static_cast<u32>(type) < 2) {
    HATE_DATA &data = unknown820[index >= 0 && index < HATE_COUNT ? index : 0];
    data.Set(type, data.unknown00[type] * rate);
  }
}

int EnemyParameter::GetBGMID() const {
  const gf::SDataEnemy *data = GetEnemyData();
  if (data == nullptr) {
    return 0;
  }

  return gf::GfBdatChrEnArrange::get()->getChrEnArrangeBGMID(data->unknown00);
}

void EnemyParameter::SetupBGM() {
  int bgm = GetBGMID();
  BattleGlobal::get()->SetBGM(bgm);
}

int EnemyParameter::GetAttribute() const {
  if (m_overwriteAttr <= ATTRIBUTE_COUNT) {
    return m_overwriteAttr;
  }

  if (IsAngry() && m_angryAttr <= ATTRIBUTE_COUNT) {
    return m_angryAttr;
  }

  gf::DataParamAcc acc(unknown08);
  return acc.getAttribute(-1, false);
}

void EnemyParameter::CheckChangeAttr() {
  if (!unknown5df_1) {
    unknown869 = 9;
    return;
  }

  int attribute = GetAttribute();
  int oldAttribute = unknown869;
  if (oldAttribute < 9 && attribute != oldAttribute) {
    mm::mtl::FixedVector<u8, CHARACTER_COUNT> list;
    Utility::GetCharacterList(list, unknown08, Utility::CHECK_CHR_NUM_MODE_ENEMY, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    CharacterManager *characterManager = CharacterManager::get();
    for (u8 id : list) {
      BattleCharacter *character = characterManager->GetCharacterConst(id);
      character->NotifyChangeAttr(unknown08, attribute, oldAttribute);
    }
  }
  unknown869 = attribute;
}

void EnemyParameter::SetBuddy(gf::GF_OBJ_HANDLE *handle, bool isIgnoreBuddy) {
  unknown10 = handle;
  unknown5df_6 = isIgnoreBuddy;
  gf::GF_OBJ_HANDLE *self = unknown08;
  if (handle == gf::unknown020) {
    DataManager::get()->ReleaseEnemyGroup(self);
    return;
  }

  int group = DataManager::get()->GetEnemyGroupIndex(self);
  if (group < 0) {
    gf::GF_OBJ_HANDLE *leader = CharacterParameter::m_invalidTarget ? handle : self;
    gf::GF_OBJ_HANDLE *member = CharacterParameter::m_invalidTarget ? self : handle;
    group = DataManager::get()->RegisterEnemyGroup(leader, member);
  }
  unknown1c = group < 0 ? -1 : group;
}

void EnemyParameter::AngryInfection(f32 range) {
  mm::mtl::FixedVector<u8, CHARACTER_COUNT> list;
  if (Utility::GetCharacterList(list, unknown08, Utility::CHECK_CHR_NUM_MODE_FRIEND, 0x1a) < 1) {
    return;
  }

  CharacterManager *characterManager = CharacterManager::get();
  BattleCharacter *center = characterManager->GetCharacterConst(unknown5ae);
  mm::Vec3 centerPosition = center->unknown10;
  for (u8 id : list) {
    BattleCharacter *character = characterManager->GetCharacterConst(id);
    CharacterParameter *parameter = character->GetCharacterParameter(true);
    if (Misc::CheckInRange(centerPosition, character, parameter->unknown2c + range, false) && !parameter->IsAngry()) {
      parameter->SetAngry(true, -1.0f);
    }
  }
}

int EnemyParameter::GetWeaponID(int) const {
  gf::DataParamAcc acc(CharacterParameter::m_invalidTarget ? unknown10 : unknown08);
  return acc.getEquipWeapon(0, false);
}

bool EnemyParameter::IsBoss() const {
  const gf::SDataEnemy *data = GetEnemyData();
  return data != nullptr && data->unknown04_1;
}

bool EnemyParameter::IsNamed() const {
  const gf::SDataEnemy *data = GetEnemyData();
  return data != nullptr && data->unknown04_0;
}

bool EnemyParameter::IsBossOrNamed() const {
  const gf::SDataEnemy *data = GetEnemyData();
  return data != nullptr && (data->unknown04_0 | data->unknown04_1);
}

bool EnemyParameter::IsEatTarget() const { return m_eatTarget; }

bool EnemyParameter::IsChild() const { return m_child; }

bool EnemyParameter::IsInvalidHikariSp() const { return m_invalidHikariSp; }

bool EnemyParameter::IsAlwaysKakusei() const { return m_alwaysKakusei; }

bool EnemyParameter::UsePerfectAvoid() const {
  if (unknown86b > 0) {
    unknown86b = unknown86b - 1;
    return true;
  }

  return false;
}

void EnemyParameter::ResetHate(int index, bool isResetTarget) {
  int last;
  if (index >= 0) {
    if (index < HATE_COUNT) {
      last = index;
    } else {
      return;
    }
  } else {
    index = 0;
    if (isResetTarget) {
      unknown86c_1 = false;
    }
    last = HATE_COUNT - 1;
  }
  for (int i = index; i <= last; i++) {
    unknown820[i].unknown001();
  }
}

const EnemyParameter::HATE_DATA *EnemyParameter::GetHateDataConst(int index) const { return &unknown820[index >= 0 && index < HATE_COUNT ? index : 0]; }

void EnemyParameter::HATE_DATA::Set(int type, f32 hate) {
  if (!BattleGlobal::get()->unknown65df_4 && static_cast<u32>(type) < 2) {
    unknown00[type] = hate > 0.0f ? hate : 0.0f;
    unknown0c = false;
  }
}

int EnemyParameter::GetHateTarget() const {
  if (!unknown5df_1) {
    return -1;
  }

  return unknown850;
}

void CharacterParameter::UpdateBuff(const fw::UpdateInfo &updateInfo) {
  if (unknown5df_7) {
    bool isClear = IsPlayerParameter() && ChainAttackManager::get()->IsProc(false);
    if (!isClear && BattleGlobal::get()->unknown65df_4) {
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5ae);
      if (character != nullptr) {
        bool isEffect;
        bool isKakusei;
        character->IsKakuseiEffect(isEffect, isKakusei);
        isClear = isKakusei;
      }
    }
    if (isClear) {
      int buff = 1;
      for (u32 flags = BattleGlobal::get()->unknown5b88; flags != 0; flags >>= 1, buff++) {
        if ((flags & 1) && IsBuff(buff)) {
          ClearBuff(buff, false);
          if (!unknown5df_7) {
            break;
          }
        }
      }
    }
  }
  if (unknown598 != 0) {
    f32 time = updateInfo.unknown04 * 30.0f;
    int ids[20];
    int num = 0;
    int count = unknown598;
    for (int i = 0; i < count; i++) {
      if (unknown458[i].unknown04 >= 0.0f) {
        int id = unknown458[i].unknown00;
        unknown458[i].unknown04 -= time;
        if (unknown458[i].unknown04 <= 0.0f) {
          ids[num++] = id;
        }
      }
    }
    for (int i = 0; i < num; i++) {
      ClearBuff(ids[i], true);
    }
  }
}

bool CharacterParameter::IsSuspendFightComboTimer() const {
  BattleGlobal *global = BattleGlobal::get();
  if ((global->unknown65e0_1 && global->unknown08 == unknown08) || global->unknown65df_0) {
    return true;
  }
  if (global->unknown5af0.unknown5b00.get() != nullptr) {
    return true;
  }
  if (SpAttackManager::get()->unknown08.get() != nullptr) {
    return true;
  }
  return ChainAttackManager::get()->IsStopTime();
}

void CharacterParameter::UpdateFightCombo(const fw::UpdateInfo &updateInfo) {
  if (unknownd8.unknown00 == 3) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5ae);
    if (character != nullptr) {
      if (!unknown5e0_1) {
        if (!character->unknownf90_1 && character->unknown10.y >= character->GetLandHeight() + unknown30 * 0.5f) {
          unknown5e0_1 = true;
        }
      } else if (character->unknownf90_1) {
        unknownd8.unknown001();
        unknown5e0_1 = false;
      }
    } else {
      unknown5e0_1 = false;
    }
  }
  u8 combo = unknownc0.unknown00;
  if (combo == 0) {
    return;
  }
  if (!IsPlayerParameter() || !ChainAttackManager::get()->IsProc(false)) {
    if (IsSuspendFightComboTimer()) {
      return;
    }
    f32 time = updateInfo.unknown04 * 30.0f;
    if (((combo | 1) == 3) && CharacterManager::get()->IsControlCharacter(unknown08) && BattleGlobal::get()->unknown5a88.unknown14 != 0) {
      time += BtlSystemBalanceAccess::get()->unknowne0 * BattleGlobal::get()->unknown5a88.unknown14;
    }
    if (ChainAttackManager::get()->IsProc(false)) {
      time *= BtlSystemBalanceAccess::get()->unknown7c * 0.01f;
    }
    unknownc0.unknown08 -= time;
    if (!(unknownc0.unknown08 <= 0.0f)) {
      return;
    }
  }
  unknownc0.unknown001();
}

void CharacterParameter::Update(const fw::UpdateInfo &updateInfo, bool) {
  if (!unknown5df_0) {
    return;
  }
  if (!unknownb0Data.unknownb4Data.unknownbc_7 || (IsPlayerParameter() && (GetWeaponID(-1) != unknownb0Data.unknownb0 || GetEquipAccessory() != unknownb0Data.unknownb2))) {
    InitializeAttackParam();
    InitializeArtsPalette(0);
  }
  if (!BattleGlobal::get()->unknown65de_0) {
    unknown5af = -1;
    if (!unknown5df_1) {
      ResetEnhance(false);
    }
    ClearAllBuff();
    unknownc0.unknown001();
    unknown58 = -1.0f;
    unknown5a5 = 0;
    unknown5a6 = 0;
    unknown59e = 0;
    SetArtsEffect(0);
    unknown5df_4 = false;
    unknown5df_5 = false;
  } else {
    if (unknown5af < 0 && (!m_invalidTarget || unknown10 != gf::unknown020)) {
      unknown5af = GetClass();
    }
    if (!unknown5e0_2) {
      InitializeEnhance();
    }
    UpdateBuff(updateInfo);
    UpdateFightCombo(updateInfo);
    if (unknown58 >= 0.0f) {
      f32 time = unknown58 + updateInfo.unknown04;
      if (time >= 1.0f) {
        time = -1.0f;
        unknown5a6 = 0;
      }
      unknown58 = time;
    }
    bool isDying = GetHPRate() <= 0.3f;
    unknown5df_4 = isDying;
    if (!isDying) {
      unknown5df_5 = false;
    }
  }
  if (unknown5df_1) {
    unknown54 += updateInfo.unknown00;
  } else {
    unknown54 = 0.0f;
  }
}

bool CharacterParameter::CheckUniteCombo(int id, bool isStart) {
  int combo = GetFightComboDataConst()->unknown00;
  int elementalCombo = unknown5a5;
  int unite = Utility::GetUniteComboID(combo, elementalCombo);
  if (unite == 0) {
    return false;
  }
  CharacterManager *manager = CharacterManager::get();
  BattleCharacter *character = manager->GetCharacterConst(unknown5ae);
  if (character == nullptr) {
    return false;
  }

  BattleCharacter *other = manager->GetCharacterConst(id);
  int bonus = 0;
  if (other != nullptr) {
    const CharacterParameter *parameter = other->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      ENHANCE_DATA data;
      if (parameter->GetEnhanceEffect(data, 39)) {
        bonus = mm::max(1, static_cast<int>(data.unknown00));
      }
    }
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_UNITE_COMBO);
  int damage = 0;
  int time = 0;
  int party = 0;
  int damageNum = 0;
  int timeNum = 0;
  int partyNum = 0;
  if (!ChainAttackManager::get()->IsProc(true)) {
    bool isDamage = combo == 4 || !isStart;
    int norDamage = isDamage ? static_cast<u8>(Bdat::getValCheck(bdat, "NorDamageBonus", unite, 1)) : 0;
    int norTime = isStart ? static_cast<u8>(Bdat::getValCheck(bdat, "NorTimeBonus", unite, 1)) : 0;
    int norParty = static_cast<u8>(Bdat::getValCheck(bdat, "NorPartyBonus", unite, 1));
    damageNum = isDamage ? static_cast<u8>(Bdat::getValCheck(bdat, "DamageBonusNum", unite, 1)) : 0;
    timeNum = isStart ? static_cast<u8>(Bdat::getValCheck(bdat, "TimeBonusNum", unite, 1)) : 0;
    partyNum = static_cast<u8>(Bdat::getValCheck(bdat, "PartyBonusNum", unite, 1));
    damage = norDamage + (isDamage ? bonus : 0);
    time = norTime + (isStart ? bonus : 0);
    unknownc0.unknown02 += damage;
    if (isStart) {
      f32 baseTime = static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO), "BaseTime", combo, 2));
      if (baseTime != 0.0f) {
        f32 add = time * 0.01f * baseTime;
        unknownc0.unknown08 += add;
        unknownc0.unknown0c += add;
        unknownc0.unknown10 = unknownc0.unknown0c / baseTime;
      }
    }
    party = norParty + bonus;
    character->unknown180.ApplyElementalComboBonus(elementalCombo, damage, time);
    if (other != nullptr) {
      other->AddPartyGauge(party * 0.01f * 100.0f);
    }
    unknown5a6 = unite;
    unknown58 = 0.0f;
  } else {
    unknown5a6 = 0;
    unknown58 = -1.0f;
  }

  if (BattleGlobal::get()->RegisterUniteComboDirection(unknown08, unite, combo, elementalCombo, id, damage, time, party, damageNum, timeNum, partyNum)) {
    if (isStart) {
      BattleGlobal::get()->StartUniteComboDirection();
    }
  } else {
    mm::Vec3 position;
    Misc::GetObjectTransform(unknown08, position, Misc::TRANS_TYPE_POSITION);
    position.y += unknown38;
    UIManager::get()->DispUniteComboUI(position, combo, elementalCombo);
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_1, elementalCombo, combo);
    if (unite >= 3) {
      Utility::SomebodyPraise(id, false, false);
    }
  }

  if (other != nullptr) {
    mm::mtl::FixedVector<u8, 90> characters;
    Utility::GetCharacterList(
        characters, other->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    for (u8 index : characters) {
      BattleCharacter *member = manager->GetCharacterConst(index);
      u8 stage = Bdat::getValCheck(bdat, "StageSum", unite, 1);
      member->SatisfyEnhanceCondition(297, stage, 0.0f, nullptr, true);
    }
  }

  return true;
}

void CharacterParameter::PreUpdate(const fw::UpdateInfo &) {
  if (!unknown5df_0) {
    return;
  }
  if (IsPlayerParameter() && m_invalidTarget && unknown1c >= 0 && DataManager::get()->unknown10758[unknown1c].unknown105_5) {
    u8 level = DataManager::get()->unknown10758[unknown1c].unknown100;
    ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(GetArtsPaletteDataConst(-1));
    ARTS_SLOT_DATA *slot = palette->unknown001(15, false);
    if (level >= 4) {
      slot->unknown03_7 = false;
    } else {
      slot->unknown03_7 = true;
      slot->ResetRecast(false, false);
    }
    for (int i = 0; i < 3; i++) {
      ARTS_SLOT_DATA *arts = palette->unknown001(i, false);
      if (level > i) {
        slot->unknown03_7 = false;
      } else {
        arts->unknown03_7 = true;
        arts->ResetRecast(false, false);
      }
    }
  }
  ResetSpecialEnhanceRate(false);
}

void CharacterParameter::ClearAllBuff() {
  if (unknown598 != 0) {
    for (int buff = 1; buff < 23; buff++) {
      if (IsBuff(buff)) {
        ClearBuff(buff, false);
        if (unknown598 == 0) {
          break;
        }
      }
    }
    __builtin_memset(unknown458, 0, sizeof(unknown458));
    unknown598 = 0;
    unknown599[0] = 0;
    unknown599[1] = 0;
    unknown599[2] = 0;
  }
}

void CharacterParameter::ResetEnhance(bool isAll) {
  if (isAll || unknown5e0_2) {
    unknownf0.clear();
    __builtin_memset(unknown5b0, 0, sizeof(unknown5b0));
    __builtin_memset(unknown3f8, 0, sizeof(unknown3f8));
    ResetSpecialEnhanceRate(isAll);
    unknown5e0_2 = false;
  }
}

bool CharacterParameter::SetFightCombo(int combo, int id, u32 value) {
  bool isUnite;
  if (combo == 0) {
    unknownc0.unknown001();
    isUnite = false;
  } else if (GetFightComboDataConst()->unknown00 != combo) {
    if (unknown5e0_1) {
      int overwrite = unknownd8.unknown00;
      if (overwrite != 0 && overwrite <= combo) {
        unknownd8.unknown001();
        unknown5e0_1 = false;
      }
    }
    unknownc0.unknown00 = combo;
    unknownc0.unknown01 = id;
    unknownc0.unknown04 = value;
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_FIGHT_COMBO);
    unknownc0.unknown02 = Bdat::getValCheck(bdat, "BaseNum", combo, 2);
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
    if (combo == 4) {
      unknownc0.unknown02 = static_cast<int>(unknownc0.unknown08 * 3.0f) + unknownc0.unknown02;
      if (character != nullptr) {
        unknownc0.unknown02 += static_cast<int>(character->SatisfyEnhanceCondition(54, 0, 0.0f, nullptr, true));
      }
      unknownc0.unknown08 = 1800.0f;
      unknownc0.unknown14 = 0.0f;
    } else {
      f32 time = static_cast<u16>(Bdat::getValCheck(bdat, "BaseTime", combo, 2));
      unknownc0.unknown08 = time;
      unknownc0.unknown14 = time;
      if (character != nullptr) {
        int enhance = combo == 1 ? 71 : combo == 2 ? 72 : 73;
        f32 bonus = character->SatisfyEnhanceCondition(enhance, 0, 0.0f, nullptr, true) * unknownc0.unknown08;
        f32 add = unknownc0.unknown14 > bonus ? bonus : unknownc0.unknown14;
        unknownc0.unknown14 -= add;
        unknownc0.unknown08 += add;
      }
      if (combo == 1 && IsEnemyParameter()) {
        BattleGlobal::get()->Tutorial(static_cast<BTL_TUTORIAL_COND>(12), 0, nullptr);
      }
    }
    unknownc0.unknown0c = unknownc0.unknown08;
    unknownc0.unknown10 = 1.0f;
    if (character != nullptr) {
      character->AchieveCondition(4, 0);
      int gauge = 0;
      switch (combo) {
      case 1:
        gauge = 7;
        break;
      case 2:
        gauge = 8;
        break;
      case 3:
        gauge = 9;
        break;
      case 4:
        character->AchieveCondition(5, 0);
        break;
      }
      if (gauge != 0) {
        character->FluctuatePartyGauge(gauge);
      }
      if (character->IsDriver()) {
        const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
        if (parameter != nullptr) {
          BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10);
          if (buddy != nullptr) {
            buddy->NotifyBuddyFightCombo(unknown08, combo);
          }
        }
      }
    }
    if (!m_invalidTarget && unknown10 != gf::unknown020) {
      BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(unknown10);
      if (buddy != nullptr) {
        buddy->NotifyBuddySufferFightCombo(id, combo);
      }
    }
    isUnite = CheckUniteCombo(id, true);
    bool isNarration = combo == 3 && !isUnite;
    if (isNarration && IsEnemyParameter()) {
      TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, 0, 0);
    }
  } else {
    isUnite = false;
  }
  return isUnite;
}

void CharacterParameter::BattleEndInitialize() {
  ResetEnhance(false);
  unknown5a4 = 0;
}

void EnemyParameter::BattleStart(int arg) {
  CharacterParameter::BattleStart(arg);
  if (IsBoss()) {
    BattleGlobal::get()->unknown65e0_2 = true;
  }
  if (IsNamed()) {
    BattleGlobal::get()->unknown65e0_3 = true;
  }
  gf::GfBdatChrEnArrange *arrange = gf::GfBdatChrEnArrange::get();
  u32 id = unknown24;
  if (arrange->isChrEnArrangeFlagHikari(id)) {
    BattleGlobal::get()->unknown65e1_4 = true;
  }
  if (arrange->isChrEnArrangeFlagPGMax(id)) {
    if (BattleGlobal::get()->unknown65de_0) {
      DataManager::get()->FluctuatePartyGauge(0x2713, -1);
    } else {
      BattleGlobal::get()->unknown65e2_1 = true;
    }
  }
  if (m_invalidWarp) {
    BattleGlobal::get()->unknown65e1_5 = true;
  }
  SetupBGM();
}

} // namespace btl
