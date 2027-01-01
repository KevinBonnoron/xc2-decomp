#include "battle/character/elemental_combo_manager.h"

#include <math.h>

#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/misc_battle.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/effect/effect_manager.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/rand.h"
#include "mm_math/mm_line.h"
#include "mm_math/mm_mat33.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_plane.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"

namespace btl {

constexpr u32 ELEMENTAL_EFFECT_TIME_UNKNOWN_34952 = 34952; // Inferred role: one frame in 1/2^20 seconds; original name unknown.
constexpr int ELEMENTAL_BLADE_ID_UNKNOWN_1003 = 1003;      // Inferred role: blade whose element follows the chosen combo; original name unknown.

static const u8 unknown009[ATTRIBUTE_COUNT + 1] = {0, 1, 2, 3, 4, 5, 6, 7, 8}; // Inferred role: elemental effect of each kind; original name unknown.

ElementalComboManager::ElementalComboManager() : unknown08(gf::unknown020), unknown10(-1), unknown14(1.0f), unknown18(0.0f), unknownaa4_4(0), unknownaaf_1(false) {
  for (int i = 0; i <= ATTRIBUTE_COUNT; i++) {
    unknown860[i].unknown38_0 = i;
    unknown860[i].unknown34 = 0;
  }
  unknownaa0.unknown00_0 = 0;
  unknownaa0.unknown00_28 = 0;
  unknownaa6 = 0;
  __builtin_memset(unknownaa7, 0, sizeof(unknownaa7));
  Reset(false);
}

ElementalComboManager::~ElementalComboManager() {
  if (BattleGlobal::get()->unknown5af0.m_elementalComboImmortal == unknown08) {
    BattleGlobal::get()->SetElementalComboImmortal(gf::unknown020);
  }
  if (BattleGlobal::get()->unknown5b28 == unknown08 && !BattleGlobal::get()->unknown5b5f) {
    BattleGlobal::get()->DeleteUniteComboDirection();
  }
  DeleteBallEffect(-1);
}

void ElementalComboManager::Reset(bool isOnce) {
  if (isOnce) {
    if (unknownaaf_1) {
      return;
    }
    unknownaaf_1 = true;
  }
  ResetElement(-1);
  ResetElementalComboData();
}

void ElementalComboManager::ResetElementalComboData() {
  if (BattleGlobal::get()->unknown5af0.m_elementalComboImmortal == unknown08) {
    BattleGlobal::get()->SetElementalComboImmortal(gf::unknown020);
  }
  if (BattleGlobal::get()->unknown5b28 == unknown08 && !BattleGlobal::get()->unknown5b5f) {
    BattleGlobal::get()->DeleteUniteComboDirection();
  }
  for (ELEMENTAL_COMBO_DATA &combo : unknown6b8) {
    if (combo.unknown76 != 0) {
      combo.unknown002();
    }
  }
  unknownaa4_0 = 0;
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character != nullptr) {
    character->SetRimBloom(static_cast<BattleCharacter::RIMBLOOM_ID>(1), false);
    unknownaa4_4 = 0;
  }
  unknownaa0.unknown00_0 = 0;
  unknownaa0.unknown00_28 = 0;
  DeleteBallEffect(-1);
}

void ElementalComboManager::Rub(const ElementalComboManager &other, f32 rate) {
  if (other.unknownaa4_0 == 0) {
    return;
  }

  __builtin_memcpy(unknown6b8, other.unknown6b8, sizeof(unknown6b8));
  unknownaa4_0 = other.unknownaa4_0;
  unknownaa4_4 = unknownaa4_0;
  for (ELEMENTAL_COMBO_DATA &combo : unknown6b8) {
    int id = combo.unknown76;
    if (id != 0) {
      combo.unknown10 = combo.unknown0c * rate;
      combo.unknown14 = 1.0f;
      combo.unknown18 = 0.0f;
      combo.unknown28 = 0.0f;
      combo.unknown78 = other.unknown10;
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO);
      if (unknownaaf_0) {
        combo.unknown1c = Bdat::unknown008(bdat, "DDEn", id) * 0.01f;
        combo.unknown20 = Bdat::unknown008(bdat, "DotEn", id) * 0.01f;
      } else {
        combo.unknown1c = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(bdat, "DD", id, 2))) * 0.01f;
        combo.unknown20 = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(bdat, "Dot", id, 2))) * 0.01f;
      }
      __builtin_memset(combo.unknown7a, 0, sizeof(combo.unknown7a));
      combo.unknown013(unknown10);
      combo.unknown88_0 = false;
    }
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character != nullptr) {
    character->SetRimBloom(static_cast<BattleCharacter::RIMBLOOM_ID>(unknown6b8[unknownaa4_0 - 1].unknown77), true);
  }
}

void ElementalComboManager::AddElement(int character, int attribute, int value, u32 attack, int count) {
  BattleCharacter *source = CharacterManager::get()->GetCharacterConst(character);
  bool isAnyAttribute = false;
  bool isPlayer = true;
  if (source != nullptr) {
    int bladeId = 0;
    if (source->IsBlade()) {
      bladeId = source->unknowncc8;
      isPlayer = source->IsPlayer();
    } else {
      const CharacterParameter *parameter = source->GetCharacterParameterConst(true);
      BattleCharacter *buddy;
      if (parameter != nullptr && !parameter->unknown5df_6 && (buddy = CharacterManager::get()->GetCharacterConst(parameter->unknown10)) != nullptr) {
        bladeId = buddy->unknowncc8;
        isPlayer = source->IsPlayer();
      } else {
        isPlayer = source->IsPlayer();
      }
    }
    if (bladeId == ELEMENTAL_BLADE_ID_UNKNOWN_1003) {
      int combo = UIManager::get()->unknown43;
      if (combo != 0) {
        attribute = BattleGlobal::get()->GetElementalComboFlowData(combo)->unknown01_3;
      }
      isAnyAttribute = true;
    }
  }

  if (static_cast<u32>(attribute - 1) >= ATTRIBUTE_COUNT) {
    return;
  }

  ELEMENTAL_DATA &element = unknown1c[attribute];
  if (element.unknown04 < 1.0f) {
    element.unknown00 += value;
    int current = element.unknown00;
    int maximum = unknownaa5;
    if (current >= maximum) {
      element.unknown00 = maximum;
      element.unknown04 = 1.0f;
    } else if (current < 1 || maximum == 0) {
      element.unknown00 = 0.0f;
      element.unknown04 = 0.0f;
    } else {
      element.unknown04 = element.unknown00 / maximum;
    }

    if (attack != 0) {
      u32 oldestAttack = 0;
      int oldest = -1;
      int i;
      for (i = 0; i < ELEMENTAL_ATTACK_COUNT; i++) {
        u32 registered = element.unknown14[i];
        if (registered == 0) {
          break;
        }
        if (oldest < 1 || registered < oldestAttack) {
          oldestAttack = registered;
          oldest = i;
        }
      }
      if (i < ELEMENTAL_ATTACK_COUNT) {
        element.unknown14[i] = attack;
      } else {
        element.unknownb4 += element.unknown64[oldest];
        element.unknown64[oldest] = 0;
        element.unknown14[oldest] = attack;
      }
    }
  }

  if (!IsFullElementalValue(attribute) || unknownaa4_0 == ELEMENTAL_COMBO_COUNT || unknown18 > 0.0f) {
    return;
  }
  if (GetNextElementalComboID(attribute, false, isAnyAttribute) == 0) {
    return;
  }
  if (count >= 0 && unknownaa4_0 >= count) {
    return;
  }
  if (isPlayer && !BattleGlobal::get()->IsPermitArts(attack) && Utility::IsSatisfyCondition(1)) {
    return;
  }
  Burst(character, attribute, attack, isAnyAttribute);
}

void ElementalComboManager::Update(f32 time) {
  CheckCharacterID();
  if (unknown10 < 0) {
    return;
  }

  unknownaaf_1 = false;
  for (int i = 0; i <= ATTRIBUTE_COUNT; i++) {
    UpdateElement(unknown1c[i], time);
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character != nullptr) {
    CharacterParameter *parameter = character->GetCharacterParameter(true);
    if (parameter != nullptr) {
      int combo = GetElementalComboID(false);
      if (combo != parameter->unknown5a5) {
        int id = -1;
        if (combo != 0) {
          int member = unknown6b8[unknownaa4_0 - 1].unknown78;
          if (member != 0xff) {
            id = member;
          }
        }
        parameter->SetElementalComboID(combo, id);
      }
    }
  }

  UpdateElementalComboEffect(time);
  ElementalEffectProc();
  if (unknown18 > 0.0f) {
    unknown18 -= time;
  }
}

// Inferred role: whether this combo receives the slow effect; original name unknown.
static bool unknown015(BattleGlobal *global, gf::GF_OBJ_HANDLE *handle) { return global->unknown5af0.unknown5af0 == handle; }

void ElementalComboManager::UpdateElement(ELEMENTAL_DATA &element, f32 time) {
  bool isStop = ChainAttackManager::get()->IsStopTime();
  if (element.unknown10 != 0 && !fw::EffectManager::get()->isExist(element.unknown10)) {
    element.unknown10 = 0;
  }
  if (isStop) {
    time = 0.0f;
  }
  if (unknownaa5 != 0) {
    if (element.unknown00 <= 0.0f) {
      return;
    }
  } else {
    element.unknown04 = 1.0f;
  }

  int state = element.unknown0c;
  if (state < 4) {
    for (int i = 0; i < ELEMENTAL_ATTACK_COUNT; i++) {
      if (element.unknown14[i] != 0) {
        int damage = BattleGlobal::get()->GetAttackDamage(element.unknown14[i]);
        if (damage >= 0) {
          if (static_cast<u32>(damage) > element.unknown64[i]) {
            element.unknown64[i] = damage;
          }
        } else {
          element.unknownb4 += element.unknown64[i];
          element.unknown14[i] = 0;
          element.unknown64[i] = 0;
        }
      }
    }
  }

  switch (state) {
  case 0:
    if (element.unknown04 < 1.0f) {
      break;
    }
    state = 1;
    // fallthrough
  case 1:
    if (element.unknown04 < 1.0f) {
      state = 0;
    }
    break;
  case ELEMENTAL_STATE_BURST: {
    bool isSlow = unknown015(BattleGlobal::get(), unknown08);
    if (isSlow) {
      BattleGlobal::get()->RegisterElementalComboSlow();
      TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, 3, 0);
    }
    fw::EffectManager *effectManager = fw::EffectManager::get();
    if (element.unknown10 != 0) {
      effectManager->dead(element.unknown10);
      element.unknown10 = 0;
    }
    mm::mtl::FixStr<32> name;
    name.format("cmn_098_%03d", element.unknownba);
    element.unknown10 = effectManager->create(name.c_str(), nullptr, true);
    if (element.unknown10 != 0) {
      BattleCharacter *owner = CharacterManager::get()->GetCharacterConst(unknown10);
      effectManager->setParam(element.unknown10, owner->unknown10, mm::Vec3::unit);
      if (isSlow) {
        BattleGlobal::get()->RegisterElementalComboInvalidSlowEffect(0, element.unknown10, nullptr);
      }
    }
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      character->PlaySE(BTL_SE_HIT, element.unknownba + 76, nullptr, isSlow);
    }
    BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
    element.unknown08 = balance->unknown4f[element.unknownba - 1];
    state = ELEMENTAL_STATE_DIRECTING;
    break;
  }
  case ELEMENTAL_STATE_DIRECTING: {
    element.unknown08 -= unknown015(BattleGlobal::get(), unknown08) ? 1.0f : time;
    if (element.unknown08 > 0.0f) {
      break;
    }
    element.unknown08 = 0.0f;

    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    u32 effect = 0;
    if (character != nullptr) {
      effect = character->CreateElementalComboEffect(element.unknownb9);
    }
    int stage = element.unknownba;
    int id = element.unknownb9;
    unknownaa4_0 = stage;
    ELEMENTAL_COMBO_DATA &combo = unknown6b8[stage - 1];
    combo.unknown002();
    combo.unknown00 = effect;
    BattleCharacter *burst = nullptr;
    if (element.unknownb8 != 0xff) {
      burst = CharacterManager::get()->GetCharacterConst(element.unknownb8);
    }

    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO);
    u32 damage = element.unknownb4;
    for (int i = 0; i < ELEMENTAL_ATTACK_COUNT; i++) {
      if (element.unknown14[i] != 0) {
        damage += element.unknown64[i];
      }
    }
    combo.unknown04 = damage;
    if (!unknownaaf_0) {
      u32 dot = 0;
      for (int i = 0; i < stage - 1; i++) {
        ELEMENTAL_COMBO_DATA &previous = unknown6b8[i];
        if (previous.unknown76 != 0) {
          if (previous.unknown70 != 0) {
            f32 interval = previous.unknown70;
            f32 rest = previous.unknown10;
            f32 ratio = mm::min(powf(rest, 1.035f), rest * 1.6f) / interval;
            dot += static_cast<u32>(previous.unknown04 * previous.unknown20 * ratio);
          }
          previous.unknown002();
        }
      }
      combo.unknown08 = dot;
    }
    if (unknownaaf_0) {
      combo.unknown1c = Bdat::unknown008(bdat, "DDEn", id) * 0.01f;
      combo.unknown20 = Bdat::unknown008(bdat, "DotEn", id) * 0.01f;
    } else {
      combo.unknown1c = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(bdat, "DD", id, 2))) * 0.01f;
      combo.unknown20 = static_cast<u32>(static_cast<u16>(Bdat::getValCheck(bdat, "Dot", id, 2))) * 0.01f;
    }

    int frameMax = 0;
    int total = 0;
    int count = 0;
    {
      mm::mtl::FixStr<32> name;
      for (int i = 0; i < static_cast<int>(sizeof(combo.unknown30) / sizeof(combo.unknown30[0])); ++i) {
        u16 frame = static_cast<u16>(Bdat::getValCheck(bdat, name.format("DDf%d", i + 1).c_str(), id, 2));
        if (i > 0 && !frame) {
          break;
        }
        unknown012 &hit = combo.unknown30[i];
        hit.unknown00 = frame;
        frameMax = frameMax > frame ? frameMax : frame;
        u32 share = static_cast<u8>(Bdat::getValCheck(bdat, name.format("DmgRt%d", i + 1).c_str(), id, 1));
        share = share > 1 ? share : 1;
        hit.unknown02 = share;
        total += share;
        bool isReaction = static_cast<u8>(Bdat::getValCheck(bdat, name.format("ReAct%d", i + 1).c_str(), id, 1));
        hit.unknown03 = isReaction;
        ++count;
      }
    }
    combo.unknown72 = total < 1 ? 1 : total;
    combo.unknown86 = count;
    combo.unknown87 = 0;
    combo.unknown24 = 1.0f;
    if (burst != nullptr) {
      combo.unknown24 += burst->SatisfyEnhanceCondition(38, 0, 0.0f, nullptr, true);
    }
    combo.unknown70 = Bdat::getValCheck(bdat, "Interval", id, 2);
    combo.unknown28 = 0.0f;
    combo.unknown76 = id;
    combo.unknown77 = element.unknownbb;
    combo.unknown78 = element.unknownb8;
    combo.unknown79_0 = Bdat::getValCheck(bdat, "Reaction", id, 1);
    combo.unknown79_4 = Bdat::getValCheck(bdat, "ReactionLv", id, 1);

    if (character != nullptr) {
      mm::Vec3 position = character->unknown10;
      u32 range = static_cast<u8>(Bdat::getValCheck(bdat, "Range", id, 1));
      combo.unknown013(unknown10);
      if (range != 0) {
        mm::mtl::FixedVector<u8, 90> characters;
        Utility::GetCharacterList(
            characters, unknown08, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE | Utility::CHARACTER_LIST_EXCLUDE_SELF);
        for (u8 targetId : characters) {
          BattleCharacter *target = CharacterManager::get()->GetCharacterConst(targetId);
          const CharacterParameter *parameter = target->GetCharacterParameter(true);
          mm::Vec3 node;
          if (!Misc::GetNodePosition(target->unknown118, target->unknownc30.c_str(), node)) {
            node = target->unknown10;
            if (parameter != nullptr) {
              node.y += parameter->unknown38;
            }
          }
          f32 radius = 3.0f;
          if (parameter != nullptr) {
            radius = parameter->unknown2c * 0.66f;
          }
          f32 limit = range + radius;
          if (Misc::CalcLength(position, node) <= limit) {
            combo.unknown013(targetId);
          }
        }
      }
    }

    f32 restTime;
    if (element.unknownba == ELEMENTAL_COMBO_COUNT) {
      restTime = mm::max<f32>(frameMax + 10, 60.0f);
    } else {
      restTime = static_cast<u16>(Bdat::getValCheck(bdat, "BaseTime", id, 2));
    }
    combo.unknown0c = restTime;
    combo.unknown10 = restTime;
    if (burst != nullptr) {
      burst->FluctuateKizuna(9, 1.0f);
    }
    if (character != nullptr) {
      character->FluctuateKizuna(20, 1.0f);
    }
    if (burst != nullptr) {
      burst->AchieveCondition(6, 0);
      if (element.unknownba == ELEMENTAL_COMBO_COUNT) {
        burst->AchieveCondition(7, 0);
      }
      if (element.unknownba == ELEMENTAL_COMBO_COUNT) {
        burst->FluctuatePartyGauge(2);
      }
      burst->ResetRequestPermit();
    }
    CharacterParameter *parameter = character != nullptr ? character->GetCharacterParameter(true) : nullptr;
    if (parameter != nullptr) {
      if (!unknownaaf_0 && !ChainAttackManager::get()->IsProc(true)) {
        if (element.unknownba == ELEMENTAL_COMBO_COUNT || (burst != nullptr && burst->CheckRandFriendEnhanceRate(370))) {
          int attribute = element.unknownbb;
          if (parameter->IsEnemyParameter()) {
            parameter->unknown59e |= 1 << attribute;
          }
        }
      }
      parameter->SetElementalComboID(id, combo.unknown78);
    }
    TalkManager::get()->NotifyTrigger(unknown10, static_cast<TalkManager::TRIGGER>(7), unknownaa4_0, 0);
    unknownaa6 = 0;
    unknown18 = 0.2f;
    // fallthrough
  }
  case 4: {
    // As in ResetElement, but the game saves and restores the attribute before clearing the attacks (0x710006ffe8). A shared reset gives 732/730 instructions here or 44/43 in ResetElement.
    u8 attribute = element.unknownbb;
    element.unknownb4 = 0;
    element.unknown00 = 0.0f;
    element.unknown04 = 0.0f;
    element.unknown08 = 0.0f;
    element.unknown0c = 0;
    element.unknownb8 = 0xff;
    element.unknownb9 = 0;
    element.unknownba = ELEMENTAL_STAGE_UNKNOWN_3;
    element.unknownbb = attribute;
    element.unknown014();
    state = 0;
    break;
  }
  }
  element.unknown0c = state;
}

void ElementalComboManager::UpdateElementalComboEffect(f32 time) {
  int top = 0;
  for (int i = ELEMENTAL_COMBO_COUNT; i > 0; i--) {
    ELEMENTAL_COMBO_DATA &combo = unknown6b8[i - 1];
    const bool isLast = i == ELEMENTAL_COMBO_COUNT;
    if (combo.unknown76 == 0) {
      continue;
    }

    BattleCharacter *source = CharacterManager::get()->GetCharacterConst(unknown10);
    f32 frame = -1.0f;
    f32 speed = 0.0f;
    if (source != nullptr) {
      gf::GfComEffectCaster *caster = source->GetEffectCaster();
      if (caster != nullptr) {
        gf::GfComEffectCaster::Param *param = caster->findEffectCasterParam(combo.unknown00);
        if (param != nullptr) {
          frame = param->unknown28 * 30.0f;
          speed = param->unknown30;
        }
      }
    }
    if (frame < 0.0f) {
      if (speed > 0.0f) {
        frame = combo.unknown28 + speed * time;
      } else {
        frame = combo.unknown28 + time;
      }
    }
    combo.unknown28 = frame;

    if (!combo.unknown88_1) {
      const unknown012 *hit = &combo.unknown30[combo.unknown87];
      for (int j = combo.unknown87; !(frame < hit->unknown00); j++, hit++) {
        if (j == 0) {
          if (BattleGlobal::get()->unknown5af0.m_elementalComboImmortal == unknown08) {
            BattleGlobal::get()->SetElementalComboImmortal(gf::unknown020);
          }
          if (BattleGlobal::get()->unknown5b28 == unknown08) {
            BattleGlobal::get()->StartUniteComboDirection();
          }
        }
        f32 rate = hit->unknown02 / static_cast<f32>(combo.unknown72);
        ElementalComboDamage(combo, combo.unknown1c, rate, i, hit->unknown03 != 0, false);
        if (j + 1 >= combo.unknown86) {
          combo.unknown2c = 0.0f;
          combo.unknown88_1 = true;
          if (unknown015(BattleGlobal::get(), unknown08)) {
            BattleGlobal::get()->DeleteDelayElementalComboSlow(1.0f / 3.0f);
          }
          if (isLast && !unknownaaf_0) {
            unknownaa0.unknown00_0 = static_cast<u32>(BtlSystemBalanceAccess::get()->unknown4b * (1.0f / 30.0f) * 1048576.0f);
            unknownaa0.unknown00_28 = combo.unknown77;
          }
          break;
        }
      }
    } else if (combo.unknown70 != 0) {
      f32 interval = combo.unknown70;
      f32 rest = combo.unknown2c + time;
      if (rest >= interval) {
        ElementalComboDamage(combo, combo.unknown20, 1.0f, i, false, true);
        rest -= interval;
      }
      combo.unknown2c = rest;
    }

    bool isEnd = false;
    if (isLast && combo.unknown88_1 && ChainAttackManager::get()->IsSelectAction() && ChainAttackManager::get()->unknown08 == unknown08) {
      combo.unknown10 = 0.0f;
      combo.unknown18 = 10.0f;
      isEnd = true;
    } else if (combo.unknown10 > 0.0f) {
      f32 step = time;
      if (!isLast) {
        f32 speed = combo.unknown74 * 0.0005f;
        if (!unknownaaf_0 && DataManager::get()->IsSpecialEffects(2)) {
          speed *= BtlSystemBalanceAccess::get()->unknown48 * 0.01f;
        }
        if (ChainAttackManager::get()->IsProc(false)) {
          speed *= BtlSystemBalanceAccess::get()->unknown7c * 0.01f;
        }
        step = speed * time;
      }
      combo.unknown10 -= step;
      if (combo.unknown10 <= 0.0f) {
        combo.unknown18 -= combo.unknown10;
        combo.unknown10 = 0.0f;
      }
    } else {
      combo.unknown18 += time;
      if (combo.unknown18 >= 10.0f) {
        isEnd = true;
      }
    }

    if (i == unknownaa4_0 && !isLast &&
        (unknownaa6 != 0 || (BattleGlobal::get()->unknown65e0_1 && BattleGlobal::get()->unknown08 == unknown08) ||
         (DataManager::get()->unknown13298 == unknown08 && DataManager::get()->unknown132a1 != 0))) {
      if (!combo.unknown88_0) {
        combo.unknown14 = CalcRestTimeRatio(combo);
      }
      combo.unknown10 = combo.unknown0c * combo.unknown14;
      combo.unknown88_0 = true;
    } else {
      combo.unknown88_0 = false;
      if (isEnd) {
        combo.unknown002();
        continue;
      }
    }

    if (top == 0) {
      top = i;
    }
  }
  if (top < unknownaa4_0) {
    unknownaa4_0 = 0;
  }

  if (unknownaa4_0 != unknownaa4_4) {
    BattleCharacter *source = CharacterManager::get()->GetCharacterConst(unknown10);
    if (source != nullptr) {
      if (unknownaa4_0 > unknownaa4_4) {
        source->SetRimBloom(static_cast<BattleCharacter::RIMBLOOM_ID>(unknown6b8[unknownaa4_0 - 1].unknown77), true);
        unknownaa4_4 = unknownaa4_0;
      } else {
        source->SetRimBloom(static_cast<BattleCharacter::RIMBLOOM_ID>(1), false);
        unknownaa4_4 = 0;
      }
    }
  }

  u32 flags = 0;
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character != nullptr && !character->IsDead(0)) {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      flags = parameter->unknown59e;
    }
  }

  if (BattleGlobal::get()->unknown08 == unknown08) {
    for (s8 i = 1; i <= ATTRIBUTE_COUNT; i++) {
      BALL_DATA &ball = unknown860[i];
      if (flags & (1 << i)) {
        if (ball.unknown34 == 0) {
          CreateBallEffect(i);
        }
      } else {
        unknownaa7[i - 1] = 0;
        if (ball.unknown34 != 0) {
          ball.unknown3b_7 = true;
          ball.unknown30 = 0.0f;
          DeleteBallEffect(i);
          CreateBreakEffect(i);
        }
      }
      if (ball.unknown34 != 0) {
        MoveBallEffect(i, time);
      }
    }
  } else {
    for (int i = 1; i <= ATTRIBUTE_COUNT; i++) {
      if (!(flags & (1 << i))) {
        unknownaa7[i - 1] = 0;
      }
      BALL_DATA &ball = unknown860[i];
      if (ball.unknown34 != 0) {
        ball.unknown3b_7 = true;
        if (ball.unknown30 <= 0.0f) {
          DeleteBallEffect(i);
        }
        if (ball.unknown34 != 0) {
          MoveBallEffect(i, time);
        }
      }
    }
  }
}

void ElementalComboManager::ElementalEffectProc() {
  int kind = unknownaa0.unknown00_28;
  if (kind == 0 || BattleGlobal::get()->IsPause(-1)) {
    return;
  }

  if (unknownaa0.unknown00_0 > ELEMENTAL_EFFECT_TIME_UNKNOWN_34952) {
    unknownaa0.unknown00_0 -= ELEMENTAL_EFFECT_TIME_UNKNOWN_34952;
    return;
  }

  int effect = unknown009[kind];
  DataManager::get()->SetElementalEffect(effect, unknown10);
  unknownaa0.unknown00_0 = 0;
  unknownaa0.unknown00_28 = 0;
}

// Inferred role: rounds up from 99% of a point; original name unknown.
static u32 unknown010(f32 value) {
  u32 result = static_cast<u32>(value);
  if (value - static_cast<f32>(result) >= 0.99f) {
    result++;
  }
  return result;
}

void ElementalComboManager::ElementalComboDamage(ELEMENTAL_COMBO_DATA &combo, f32 rate, f32 bonus, int type, bool isReaction, bool isSingle) {
  if (rate <= 0.0f) {
    return;
  }

  f32 scale = DataManager::get()->IsSpecialEffects(unknownaaf_0) ? 5.0f : 1.0f;
  if (DataManager::get()->IsSpecialEffects(!unknownaaf_0)) {
    scale *= 0.2f;
  }

  u32 base;
  if (unknownaaf_0) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    const CharacterParameter *parameter = character != nullptr ? character->GetCharacterParameterConst(true) : nullptr;
    if (parameter == nullptr) {
      return;
    }
    base = parameter->GetMaxHP();
  } else {
    base = combo.unknown04;
  }
  f32 damage = base * rate;
  damage *= bonus;
  damage *= combo.unknown24;
  BattleCharacter *source = combo.unknown78 != 0xff ? CharacterManager::get()->GetCharacterConst(combo.unknown78) : nullptr;
  damage *= scale;
  int directType = type + 3;
  u32 value = unknown010(damage);
  if (damage <= 1.0f) {
    value = 1;
  }

  for (int i = 0, first = 0; i < 12; first += 8, i++) {
    int bits = combo.unknown7a[i];
    if (bits == 0) {
      continue;
    }
    for (int j = 0; j < 8; j++) {
      if (bits & (1 << j)) {
        BattleCharacter *target = CharacterManager::get()->GetCharacterConst(first + j);
        if (target != nullptr && !target->IsDead(0)) {
          BattleCharacter::DIRECT_DAMAGE_DATA data;
          u32 amount = value;
          int damageType = directType;
          if (!isSingle) {
            f32 total = damage + combo.unknown08 * bonus;
            amount = total <= 1.0f ? 1 : unknown010(total);
            damageType = type;
          }
          data.unknown08 = damageType;
          data.unknown0c = amount;
          data.unknown10 = 0;
          data.unknown11 = 0;
          data.unknown12 = 0;
          data.unknown00 = source;
          target->NotifyDirectDamage(data);
          if (isReaction) {
            target->SetReaction(combo.unknown79_0, combo.unknown79_4, nullptr, true, nullptr, nullptr);
          }
        } else {
          bits &= ~(1 << j);
        }
      }
    }
    combo.unknown7a[i] = bits;
  }
}

void ElementalComboManager::ApplyElementalComboBonus(int combo, int damageRate, int restTime) {
  int restValue = restTime;
  if (restValue < 0) {
    restValue = -restValue;
  }
  int damageValue = damageRate;
  if (damageValue < 0) {
    damageValue = -damageValue;
  }
  f32 restScale = restValue * 0.01f;
  f32 damageScale = damageValue * 0.01f;
  for (int i = 0; i < ELEMENTAL_COMBO_COUNT; i++) {
    ELEMENTAL_COMBO_DATA &data = unknown6b8[i];
    if (combo >= 0 ? data.unknown76 != combo : data.unknown76 == 0) {
      continue;
    }
    if (damageValue != 0) {
      if (damageRate >= 0) {
        data.unknown24 += damageScale;
      } else {
        data.unknown24 *= damageScale + 1.0f;
      }
    }
    if (restTime != 0 && i != ELEMENTAL_COMBO_COUNT - 1) {
      if (restTime >= 0) {
        data.unknown10 += restScale * static_cast<u32>(static_cast<u16>(Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO), "BaseTime", data.unknown76, 2)));
      } else {
        data.unknown10 += static_cast<f32>(restValue);
      }
      data.unknown0c = data.unknown0c > data.unknown10 ? data.unknown0c : data.unknown10;
      data.unknown14 = CalcRestTimeRatio(data);
    }
  }
}

void ElementalComboManager::CreateBallEffect(int attribute) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character == nullptr) {
    return;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr || parameter->m_invalidTarget) {
    return;
  }
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager == nullptr) {
    return;
  }

  BALL_DATA &ball = unknown860[attribute];
  ball.unknown34 = effectManager->createComboBall(attribute);
  ball.unknown30 = 0.01f;
  ball.unknown3b_7 = false;
  ball.unknown24 = ml::mtRandf1() * 6.2831855f;
  f32 radius = parameter->unknown3c + 1.0f;
  f32 scaled = parameter->unknown3c * 1.35f;
  ball.unknown2c = radius > scaled ? radius : scaled;

  {
    f32 angles[ATTRIBUTE_COUNT + 1] = {};
    angles[0] = atanf(parameter->unknown38 / ball.unknown2c);
    for (int i = 1; i <= ATTRIBUTE_COUNT; i++) {
      if (i != attribute && unknown860[i].unknown34 != 0) {
        angles[i] = angles[0] < unknown860[i].unknown20 ? angles[0] : unknown860[i].unknown20;
      }
    }
    for (int i = 1; i < ATTRIBUTE_COUNT + 1; i++) {
      f32 value = angles[i];
      int index = i - 1;
      while (index >= 0 && angles[index] > value) {
        angles[index + 1] = angles[index];
        index--;
      }
      angles[index + 1] = value;
    }

    f32 upper = angles[1];
    f32 lower = angles[0];
    f32 gap = -1.0f;
    for (int i = 0; i < ATTRIBUTE_COUNT; i++) {
      f32 width = angles[i + 1] - angles[i];
      if (width > gap) {
        lower = angles[i];
        upper = angles[i + 1];
        gap = width;
      }
    }
    ball.unknown20 = lower + (upper - lower) * ml::mtRandf1(0.35f, 0.65f);
  }

  f32 latitude = ball.unknown20 + 1.5707964f;
  mm::Vec3 axis;
  Misc::RandomVectorXZ(axis);
  axis.y = sinf(latitude);
  if (character->IsEnemy()) {
    axis.y = -axis.y;
  }
  f32 cosine = cosf(latitude);
  axis.x *= cosine;
  axis.z *= cosine;
  Misc::Normalize(axis);
  ball.unknown10 = axis;

  BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
  f32 minimum = balance->unknown3c;
  f32 speed = mm::clamp<f32>(balance->unknown38 / ball.unknown2c, minimum, 8.0f * mm::DEG_TO_RAD);
  f32 value = speed * ml::mtRandf1(0.9f, 1.05f);
  if (ml::mtRandf1() <= 0.5f) {
    value = -value;
  }
  ball.unknown28 = value;
}

// Inferred role: moves the value a quarter of the way to the target for each frame of the time; original name unknown.
static void unknown011(f32 &value, f32 target, f32 time) {
  if (value == target) {
    return;
  }

  int count = static_cast<int>(time);
  for (int i = 0; i < count; i++) {
    if (fabsf(target - value) <= 0.01f) {
      value = target;
      return;
    }
    value += (target - value) * 0.25f;
  }

  f32 rest = time - count;
  if (rest > 0.001f) {
    value += rest * ((target - value) * 0.25f);
  }
}

void ElementalComboManager::MoveBallEffect(int attribute, f32 time) {
  BALL_DATA &ball = unknown860[attribute];
  if (ball.unknown34 == 0) {
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character == nullptr) {
    return;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager == nullptr) {
    return;
  }

  f32 speed = ChainAttackManager::get()->IsSelectAction() ? 1.0f : time;
  ball.unknown24 += ball.unknown28 * speed;
  if (!(ball.unknown28 >= 0.0f)) {
    if (ball.unknown24 < 0.0f) {
      ball.unknown24 += 6.2831855f;
    }
  } else if (ball.unknown24 >= 6.2831855f) {
    ball.unknown24 -= 6.2831855f;
  }

  mm::Mat33 matrix;
  matrix.unknown001(ball.unknown10, ball.unknown24);
  mm::Vec3 position;
  matrix.unknown002(position, mm::Vec3(ball.unknown2c, 0.0f, 0.0f));

  mm::Plane plane;
  plane.set(mm::Vec3::zero, ball.unknown10);
  mm::Vec3 start = position - ball.unknown10 * 100.0f;
  mm::Vec3 end = position + ball.unknown10 * 100.0f;
  mm::Line line;
  line.unknown00 = start - end;
  line.unknown00.unknown006();
  line.unknown10 = end;
  mm::Vec3 point;
  if (plane.unknown003(point, line) && (point - start).unknown005(point - end) <= 0.0f) {
    position = point;
  }

  position += character->unknown10;
  position.y += parameter->unknown38;

  f32 scale = ball.unknown30;
  unknown011(scale, ball.unknown3b_7 ? 0.0f : unknown14, speed);
  ball.unknown30 = scale;
  effectManager->updateComboBall(ball.unknown34, position, scale);
  ball.unknown00 = position;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: adds the damage to the resistant attribute, breaks it at the maximum and returns the new total.
// Single user: ResistantAttrBreakDamage (0x710006d6e8). Forms tried: returning int (15 shapes of the body, 368/368, 4 to 7 words), the element by reference (6 shapes, 164
// words or worse).
static u8 addResistantAttrDamage(int total, int attribute, int damage, int maximum, int &flags, CharacterParameter *parameter, int isAll, bool &isDamaged, int &count) {
  int value = total + damage;
  if (value >= maximum) {
    parameter->unknown59e &= ~(1 << attribute);
    flags = parameter->unknown59e;
    ChainAttackManager::get()->ElementalBurst(attribute, !isAll);
    count++;
    value = 0;
  } else {
    isDamaged = true;
  }
  return value;
}

int ElementalComboManager::ResistantAttrBreakDamage(int attribute, BattleCharacter *attacker, bool isChain) {
  int first = attribute;
  int last = attribute;
  int damage = 1;
  bool isEvery = false;
  u8 isAll = 0;
  if (attribute < 0) {
    isAll = 1;
    last = ATTRIBUTE_COUNT;
    damage = 0xffffff;
    isEvery = true;
    first = 1;
  } else if (attribute == ATTRIBUTE_COUNT + 1) {
    last = ATTRIBUTE_COUNT;
    isEvery = true;
    first = 1;
  } else if (isChain) {
    if (static_cast<u32>(attribute) > ATTRIBUTE_COUNT || !ChainAttackManager::get()->IsProc(true)) {
      return 0;
    }
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character == nullptr) {
      return 0;
    }
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter == nullptr) {
      return 0;
    }
    int anti = Utility::GetAntiAttribute(attribute);
    if (anti >= 0) {
      damage = (parameter->unknown59e & (1 << anti)) != 0 ? 2 : 1;
    }
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  CharacterParameter *parameter = character->GetCharacterParameter(true);
  bool isDamaged = false;
  int count = 0;
  int maximum = BtlSystemBalanceAccess::get()->unknown40;
  int flags = parameter->unknown59e;
  for (int i = first; i <= last; i++) {
    int target = i;
    if (!isEvery) {
      if (damage == 2) {
        target = Utility::GetAntiAttribute(i);
      } else {
        if (flags == 0) {
          continue;
        }
        u8 list[ATTRIBUTE_COUNT + 1];
        int num = 0;
        if (attacker->SatisfyEnhanceCondition(366, 0, 0.0f, nullptr, true) > 0.0f) {
          int most = 0;
          for (int k = 1; k <= ATTRIBUTE_COUNT; k++) {
            if ((flags & (1 << k)) != 0) {
              if (unknownaa7[k - 1] != most) {
                if (unknownaa7[k - 1] > most) {
                  list[0] = k;
                  num = 1;
                  most = unknownaa7[k - 1];
                }
              } else {
                list[num] = k;
                num++;
              }
            }
          }
        } else {
          for (int k = 1; k <= ATTRIBUTE_COUNT; k++) {
            if ((flags & (1 << k)) != 0) {
              list[num] = k;
              num++;
            }
          }
        }
        if (num == 1) {
          target = list[0];
        } else {
          target = num >= 1 ? list[ml::mtRand(num)] : 0;
        }
      }
    }
    if (target < 1) {
      continue;
    }

    int amount = damage;
    if (damage == 2 && attacker->SatisfyEnhanceCondition(364, 0, 0.0f, nullptr, true) > 0.0f) {
      amount = maximum;
    }
    if ((flags & (1 << target)) != 0) {
      unknownaa7[target - 1] = addResistantAttrDamage(unknownaa7[target - 1], target, amount, maximum, flags, parameter, isAll, isDamaged, count);
    }
    if (attacker != nullptr && isAll == 0 && attacker->CheckRandSatisfyEnhanceCondition(365, 0, 0.0f, nullptr)) {
      int order = ChainAttackManager::get()->GetAttrOrder(target);
      int other = ChainAttackManager::get()->GetOrderAttr(order - 1);
      if (other != 0 && (flags & (1 << other)) != 0) {
        unknownaa7[other - 1] = addResistantAttrDamage(unknownaa7[other - 1], other, amount, maximum, flags, parameter, isAll, isDamaged, count);
      }
      other = ChainAttackManager::get()->GetOrderAttr(order + 1);
      if (other != 0 && (flags & (1 << other)) != 0) {
        unknownaa7[other - 1] = addResistantAttrDamage(unknownaa7[other - 1], other, amount, maximum, flags, parameter, isAll, isDamaged, count);
      }
    }
  }

  if (isDamaged && ChainAttackManager::get()->IsProc(true) && ChainAttackManager::get()->unknown08 == unknown08) {
    character->PlaySE(BTL_SE_HIT, 133, nullptr, true);
  }
  return count;
}

void ElementalComboManager::DeleteBallEffect(int attribute) {
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager == nullptr) {
    return;
  }

  int first = 0;
  int last = ATTRIBUTE_COUNT;
  if (attribute >= 0) {
    first = attribute;
    last = attribute;
  }
  for (int i = first; i <= last; i++) {
    if (unknown860[i].unknown34 != 0) {
      effectManager->destroyComboBall(unknown860[i].unknown34);
      unknown860[i].unknown34 = 0;
    }
  }
}

void ElementalComboManager::CreateBreakEffect(int attribute) {
  fw::EffectManager *effectManager = fw::EffectManager::get();
  if (effectManager == nullptr) {
    return;
  }

  mm::mtl::FixStr<32> name;
  name.format("cmn_012_%03d", attribute - 1);
  u32 effect = effectManager->create(name.c_str(), nullptr, true);
  if (effect == 0) {
    return;
  }

  effectManager->setParam(effect, unknown860[attribute].unknown00, mm::Vec3::unit);
  if (ChainAttackManager::get()->IsProc(true) && ChainAttackManager::get()->unknown08 == unknown08) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      character->PlaySE(BTL_SE_HIT, 0x1f, nullptr, true);
    }
  }
}

void ElementalComboManager::Burst(int character, int attribute, u32 attack, bool isAnyAttribute) {
  u32 combo;
  if (DataManager::get()->unknown13298 != unknown08 || DataManager::get()->unknown132a1 == 0) {
    combo = GetNextElementalComboID(attribute, false, isAnyAttribute) & 0xff;
  } else {
    combo = DataManager::get()->unknown132a1;
  }

  ELEMENTAL_DATA &element = unknown1c[BattleGlobal::get()->GetElementalComboFlowData(combo)->unknown01_3];
  if (element.unknown04 < 1.0f) {
    return;
  }

  if (attack != 0) {
    bool isRegistered = false;
    for (int i = 0; i < ELEMENTAL_ATTACK_COUNT; i++) {
      bool isSame = element.unknown14[i] == attack;
      isRegistered |= isSame;
      if (isSame) {
        break;
      }
    }
    if (!isRegistered) {
      element.unknown14[ELEMENTAL_ATTACK_COUNT - 1] = attack;
    }
  }

  element.unknownb9 = combo;
  u8 stage = BattleGlobal::get()->GetElementalComboStage(combo);
  element.unknown0c = ELEMENTAL_STATE_BURST;
  element.unknownb8 = character < 0 ? 0xff : character;
  element.unknownba = stage;
  unknownaa6 = element.unknownb9;
}

void ElementalComboManager::Initialize(gf::GF_OBJ_HANDLE *handle) {
  unknown10 = -1;
  this->unknown08 = handle;
  unknownaaf_0 = false;
  CheckCharacterID();
}

void ElementalComboManager::CheckCharacterID() {
  if (unknown10 >= 0 || unknown08 == gf::unknown020) {
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown08);
  if (character == nullptr) {
    return;
  }

  unknown10 = character->unknownf7d;
  unknownaaf_0 = character->IsPlayer();
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  f32 scale = parameter->unknown30 * 0.1f;
  f32 radiusScale = parameter->unknown3c * (1.0f / 6.0f);
  scale = scale > radiusScale ? scale : radiusScale;
  BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
  unknown14 = mm::clamp(scale, balance->unknown41 * 0.01f, balance->unknown42 * 0.01f);
  if (unknownaaf_0) {
    unknownaa5 = BtlSystemBalanceAccess::get()->unknown34;
  } else {
    unknownaa5 = 0;
  }
}

void ElementalComboManager::ResetElement(int attribute) {
  int first = 0;
  int last = ATTRIBUTE_COUNT;
  if (attribute >= 0) {
    first = attribute;
    last = attribute;
  }
  for (int i = first; i <= last; i++) {
    ELEMENTAL_DATA &element = unknown1c[i];
    element.unknownb4 = 0;
    element.unknown00 = 0.0f;
    element.unknown04 = 0.0f;
    element.unknown08 = 0.0f;
    element.unknown0c = 0;
    element.unknownb8 = 0xff;
    element.unknownb9 = 0;
    element.unknownba = ELEMENTAL_STAGE_UNKNOWN_3;
    element.unknown014();
    element.unknownbb = i;
  }
  unknown18 = 0.0f;
  unknownaa6 = 0;
}

int ElementalComboManager::GetNextElementalComboID(int attribute, bool isIncludeBurst, bool isAnyAttribute) const {
  int current = GetElementalComboID(isIncludeBurst);
  const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA *flow = BattleGlobal::get()->GetElementalComboFlowData(current);
  if (isAnyAttribute) {
    int selected = UIManager::get()->unknown43;
    if (selected != 0) {
      for (int i = 0; i <= ATTRIBUTE_COUNT; i++) {
        if (flow->unknown02[i][0] == selected) {
          return selected;
        }
      }
    }
    int next = flow->unknown02[7][0];
    bool isFound = next != 0;
    if (!isFound) {
      for (int i = 0; i <= ATTRIBUTE_COUNT; i++) {
        if (flow->unknown02[i][0] != 0) {
          next = flow->unknown02[i][0];
          isFound = true;
          break;
        }
      }
    }
    if (isFound) {
      // The game selects the fallback although a found combo is never 0.
      return next == 0 ? selected : next;
    }
  }
  return flow->unknown02[attribute][0];
}

int ElementalComboManager::GetResistantAttrBreakDamage(int attribute) const {
  if (static_cast<u32>(attribute) > ATTRIBUTE_COUNT || !ChainAttackManager::get()->IsProc(true)) {
    return 0;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
  if (character == nullptr) {
    return 0;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return 0;
  }
  int anti = Utility::GetAntiAttribute(attribute);
  if (anti < 0) {
    return 1;
  }
  return parameter->unknown59e & (1 << anti) ? 2 : 1;
}

int ElementalComboManager::GetResistantAttrBreakTotalDamage(int attribute) const {
  if (static_cast<u32>(attribute - 1) < ATTRIBUTE_COUNT) {
    return unknownaa7[attribute - 1];
  }
  return 0;
}

bool ElementalComboManager::IsEnableElementalCombo(int attribute, int stage, bool isIncludeBurst, bool isAnyAttribute) const {
  if (!IsFullElementalValue(attribute)) {
    return false;
  }
  if (unknownaa4_0 == ELEMENTAL_COMBO_COUNT) {
    return false;
  }
  if (unknown18 > 0.0f) {
    return false;
  }
  int combo = GetNextElementalComboID(attribute, isIncludeBurst, isAnyAttribute);
  if (combo == 0) {
    return false;
  }
  if (stage >= 0) {
    int comboStage = isIncludeBurst ? BattleGlobal::get()->GetElementalComboStage(combo) : unknownaa4_0 + 1;
    if (stage < comboStage) {
      return false;
    }
  }
  return true;
}

bool ElementalComboManager::IsFullElementalValue(int attribute) const {
  int first = 0;
  int last = ATTRIBUTE_COUNT;
  if (attribute >= 0) {
    first = attribute;
    last = attribute;
  }
  for (int i = first; i <= last; i++) {
    if (unknown1c[i].unknown04 >= 1.0f) {
      return true;
    }
  }
  return false;
}

bool ElementalComboManager::IsDirecting(int attribute) const {
  int first = 0;
  int last = ATTRIBUTE_COUNT;
  if (attribute >= 0) {
    first = attribute;
    last = attribute;
  }
  for (int i = first; i <= last; i++) {
    if (unknown1c[i].unknown0c >= ELEMENTAL_STATE_DIRECTING) {
      return true;
    }
  }
  return false;
}

bool ElementalComboManager::IsEnableStartElementalCombo() const {
  if (unknownaa6 != 0) {
    return false;
  }
  if (unknownaa4_0 == ELEMENTAL_COMBO_COUNT) {
    return false;
  }
  return !(unknown18 > 0.0f);
}

int ElementalComboManager::GetElementalComboID(bool isIncludeBurst) const {
  if (isIncludeBurst) {
    if (DataManager::get()->unknown13298 == unknown08) {
      return DataManager::get()->unknown132a1;
    }
    if (unknownaa6 != 0) {
      return unknownaa6;
    }
  }
  if (unknownaa4_0 != 0) {
    return unknown6b8[unknownaa4_0 - 1].unknown76;
  }
  return 0;
}

f32 ElementalComboManager::CalcRestTimeRatio(const ELEMENTAL_COMBO_DATA &combo) const {
  if (combo.unknown10 <= 0.0f || combo.unknown0c <= 0.0f) {
    return 0.0f;
  }
  if (combo.unknown10 >= combo.unknown0c) {
    return 1.0f;
  }
  return combo.unknown10 / combo.unknown0c;
}

void ElementalComboManager::MulRestTimeSpeed(f32 speed) {
  for (int i = 0; i < ELEMENTAL_COMBO_COUNT; i++) {
    ELEMENTAL_COMBO_DATA &combo = unknown6b8[i];
    if (combo.unknown76 != 0) {
      u16 value = static_cast<u16>(static_cast<f32>(combo.unknown74) * 0.0005f * speed * 2000.0f);
      if (value > 64000) {
        value = 64000;
      }
      combo.unknown74 = value;
    }
  }
}

void ElementalComboManager::SetRestTimeSpeed(f32 speed) {
  u16 value = static_cast<u16>(speed * 2000.0f);
  if (value > 64000) {
    value = 64000;
  }
  for (int i = 0; i < ELEMENTAL_COMBO_COUNT; i++) {
    if (unknown6b8[i].unknown76 != 0) {
      unknown6b8[i].unknown74 = value;
    }
  }
}

void ElementalComboManager::SetElementalValue(int attribute, f32 value) {
  if (static_cast<u32>(attribute) > ATTRIBUTE_COUNT) {
    return;
  }

  ELEMENTAL_DATA &element = unknown1c[attribute];
  int maximum = unknownaa5;
  if (static_cast<int>(value) >= maximum) {
    element.unknown00 = maximum;
    element.unknown04 = 1.0f;
  } else if (static_cast<int>(value) < 1 || maximum == 0) {
    element.unknown00 = 0.0f;
    element.unknown04 = 0.0f;
  } else {
    element.unknown00 = value;
    element.unknown04 = value / maximum;
  }
}

f32 ElementalComboManager::GetElementalValue(int attribute) const {
  if (static_cast<u32>(attribute) <= ATTRIBUTE_COUNT) {
    return unknown1c[attribute].unknown00;
  }
  return 0.0f;
}

f32 ElementalComboManager::GetRestTimeRatio(bool &isSuspend) const {
  isSuspend = false;
  if (unknownaa4_0 == 0) {
    return 0.0f;
  }
  const ELEMENTAL_COMBO_DATA &combo = unknown6b8[unknownaa4_0 - 1];
  if (combo.unknown76 == 0) {
    return 0.0f;
  }
  if (combo.unknown88_0) {
    isSuspend = true;
    return combo.unknown14;
  }
  return CalcRestTimeRatio(combo);
}

} // namespace btl
