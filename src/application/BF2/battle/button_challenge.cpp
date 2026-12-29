#include "battle/button_challenge.h"

#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/utility_battle.h"
#include "fw/fw_pad.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_party.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_button_challenge2.h"
#include "gf/object/gf_obj_handle.h"
#include "ml/dev_pad.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/reference_object.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

constexpr int CHALLENGE_SEQUENCE = 223;

ButtonChallenge::ButtonChallenge() : unknown08(nullptr), unknown10(nullptr), unknown28(1), unknown2c(0), unknown30(0), unknown34(0), unknown35(false), unknown36(true), unknown37(false) {}

ButtonChallenge::~ButtonChallenge() {
  mm::mtl::safeRelease(unknown08);
  mm::mtl::safeRelease(unknown10);
}

void ButtonChallenge::OpenButtonChallenge(int id, int challenge) {
  if (unknown08 == nullptr) {
    unknown08 = gf::GfMenuCallContext::create();
  } else {
    unknown08->reset();
  }

  if (id == CHALLENGE_SEQUENCE) {
    gf::GfMenuObjButtonChallenge2::openSequence(unknown08, challenge, false, true);
  } else {
    gf::GfMenuObjButtonChallenge2::open(unknown08, challenge, false, true);
  }
  unknown35 = true;
  unknown36 = false;
}

int ButtonChallenge::Start(const BUTTON_CHALLENGE_PARAM &param) {
  if (unknown35) {
    if (param.unknown0d < this->unknown18.unknown0d) {
      return 0;
    }
    if (!unknown36 && this->unknown18.unknown03_4 == TYPE_DRIVER) {
      ResultProc(3);
    }
    CancelProc();
  }

  this->unknown18 = param;
  OpenButtonChallenge(param.unknown00_0, param.unknown01_6);
  FinalizeExProc();
  if (param.unknown03_4 == TYPE_ENEMY) {
    BattleGlobal::get()->SetPause(BattleGlobal::PAUSE_BUTTON_CHALLENGE, true);
  }
  this->unknown18 = param;
  int id = unknown28;
  unknown28 = id == -1 ? 1 : id + 1;
  unknown2c = id;
  return id;
}

void ButtonChallenge::CancelProc() {
  gf::GfMenuCallContext *closing = unknown08;
  if (closing != nullptr) {
    mm::mtl::safeRelease(unknown10);
    unknown08 = nullptr;
    unknown10 = closing;
    gf::GfMenuObjButtonChallenge2::close(closing);
  }
  unknown18 = BUTTON_CHALLENGE_PARAM();
  unknown2c = 0;
  unknown35 = false;
  unknown36 = true;
  unknown37 = false;
}

void ButtonChallenge::FinalizeExProc() {
  DeleteSlow();
  BattleGlobal::get()->SetPause(BattleGlobal::PAUSE_BUTTON_CHALLENGE, false);
}

void ButtonChallenge::Cancel(u32 id) {
  if (unknown2c == id && !unknown36) {
    CancelProc();
  }
}

void ButtonChallenge::ProgressSeparately() {
  if (unknown08 != nullptr) {
    gf::GfMenuObjButtonChallenge2::resume(unknown08);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
// ResultProc (0x7100017450): a direct result comparison and a local perfect flag fold the increment path to true.
// Returning the flag or passing the result by value also changes the counter or recast branches.
static inline void playResultVibration(const int &result, bool &resetStreak) {
  if (result >= 1 && result <= 3) {
    // Inferred role: vibration by challenge result; original name unknown.
    static const u32 unknown001[] = {1, 1, 5};
    fw::PadManager::playVibration(ml::PadVibrationInfo(unknown001[result - 1]));
    resetStreak = result != 3;
  } else {
    resetStreak = true;
  }
}

void ButtonChallenge::ResultProc(int result) {
  if (unknown36) {
    return;
  }

  bool resetStreak;
  playResultVibration(result, resetStreak);
  if (resetStreak) {
    unknown34 = 0;
  } else if (unknown34 != 0xff) {
    ++unknown34;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown18.unknown0c);
  if (character->IsBlade()) {
    character = CharacterManager::get()->GetCharacterConst(character->GetCharacterParameterConst(true)->unknown10);
  }

  u8 grade = 0;
  switch (unknown18.unknown03_4) {
  case TYPE_DRIVER: {
    const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown18.unknown08);
      if (target != nullptr && !target->IsDead(0)) {
        int attack = -1;
        switch (unknown18.unknown06_0) {
        case 1:
          attack = parameter->GetSTR();
          break;
        case 2:
          attack = parameter->GetEtherPower();
          break;
        }
        if (attack >= 0) {
          f32 weapon = character->GetWeaponAttack(unknown18.unknown04_0 != 0, false);
          f32 rate = -1.0f;
          switch (result) {
          case 1:
            rate = BtlSystemBalanceAccess::get()->unknown5c * 0.01f;
            break;
          case 2:
            rate = BtlSystemBalanceAccess::get()->unknown5d * 0.01f;
            break;
          case 3:
            rate = BtlSystemBalanceAccess::get()->unknown5e * 0.01f;
            break;
          }
          if (rate >= 0.0f) {
            u32 damage = (attack + weapon) * rate;
            BattleCharacter::DIRECT_DAMAGE_DATA data;
            data.unknown10 = 0;
            const u32 amount = mm::max(1u, damage);
            data.unknown11 = false;
            data.unknown12 = false;
            data.unknown00 = character;
            data.unknown0c = amount;
            switch (result) {
            case 2:
              data.unknown08 = 16;
              break;
            case 3:
              data.unknown08 = 17;
              break;
            default:
              data.unknown08 = 18;
              break;
            }
            target->NotifyDirectDamage(data);
          }
        }
      }
    }

    gf::GF_OBJ_HANDLE *bladeHandle = character->GetCharacterParameterConst(true)->unknown10;
    BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
    if (blade != nullptr) {
      if (result >= 1 && result <= 3) {
        blade->AddBladeArtsRecast(result + 9, 0.0f);
      }
    }
    if (result >= 1 && result <= 3) {
      character->FluctuateKizuna(result + 10, 1.0f);
    }

    switch (result) {
    case 1:
      grade = 1;
      break;
    case 2:
      grade = 2;
      break;
    case 3: {
      f32 rate = character->GetFriendEnhanceRate(185, false);
      if (rate > 0.0f) {
        character->AddPartyGauge(rate);
      }
      grade = 3;
      break;
    }
    }
    break;
  }
  case TYPE_BLADE:
    switch (result) {
    case -1:
      ChainAttackManager::get()->TurnButtonChllengeResultProc(ChainAttackManager::TURN_BTN_RESULT_TYPE_UNKNOWN_1);
      break;
    case 1:
      grade = 1;
      break;
    case 2:
      grade = 2;
      break;
    case 3:
      ChainAttackManager::get()->TurnButtonChllengeResultProc(ChainAttackManager::TURN_BTN_RESULT_TYPE_UNKNOWN_0);
      grade = 3;
      break;
    }
    break;
  case TYPE_ENEMY:
    if (result >= 1 && result <= 3) {
      unknown37 = true;
    } else {
      unknown37 = false;
    }
    // fallthrough
  default:
    if (result == 1) {
      grade = 1;
    } else if (result == 3) {
      grade = 3;
    } else if (result == 2) {
      grade = 2;
    }
    break;
  }

  int voice = 0;
  switch (grade) {
  case 1:
    voice = 1;
    break;
  case 2:
    voice = 2;
    break;
  case 3:
    voice = unknown34 < 3 ? 3 : unknown34 < 6 ? 4 : unknown34 < 10 ? 5 : 6;
    break;
  }
  if (voice != 0) {
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_2, voice, 0);
  }
  if (!resetStreak) {
    character->AchieveCondition(9, 0);
  }
  unknown36 = true;
}

void ButtonChallenge::Update(const fw::UpdateInfo &updateInfo) {
  if (unknown10 != nullptr && unknown10->isTerm()) {
    mm::mtl::safeRelease(unknown10);
  }

  gf::GfMenuCallContext *context = unknown08;
  if (context != nullptr) {
    if (unknown18.unknown03_4 != TYPE_NONE) {
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown18.unknown0c);
      if (character == nullptr || character->IsDead(0) || !character->IsBattle() || BattleGlobal::get()->IsGameOver() ||
          (ChainAttackManager::get()->IsProc(false) && !ChainAttackManager::get()->IsProc(true))) {
        CancelProc();
        return;
      }
    }

    if (unknown35) {
      f32 speed = 0.0f;
      if (!BattleGlobal::get()->unknown65e2_0 && !SpAttackManager::get()->IsMovie()) {
        speed = updateInfo.unknown04 * 30.0f;
        if (unknown18.unknown03_4 == TYPE_DRIVER) {
          gf::GF_OBJ_HANDLE *leaderHandle = Utility::GetLeader();
          if (leaderHandle != gf::unknown020) {
            gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(Misc::GetPartyID(leaderHandle), -1);
            BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
            if (blade != nullptr) {
              speed *= blade->m_animationSpeed * blade->unknownf58;
            }
          }
        }
      }
      gf::GfMenuObjButtonChallenge2::setSpeedFactor(context, speed);
    }

    if (!context->unknown18.empty()) {
      int result = -1;
      do {
        gf::GfMenuCallContext::GfMenuResult menuResult;
        context->popResult(menuResult);
        if (menuResult.unknown04 == 3) {
          result = menuResult.unknown00;
        }
      } while (!context->unknown18.empty());
      if (result >= 0) {
        ResultProc(result);
        FinalizeExProc();
        unknown35 = false;
      }
    }

    if (context->isTerm()) {
      if (unknown35 && unknown18.unknown03_4 != TYPE_NONE) {
        ResultProc(-1);
        unknown35 = false;
      }
      mm::mtl::safeRelease(unknown08);
      unknown18 = BUTTON_CHALLENGE_PARAM();
      unknown2c = 0;
      FinalizeExProc();
    }
  } else {
    unknown35 = false;
    if (unknown18.unknown03_4 != TYPE_NONE) {
      unknown18 = BUTTON_CHALLENGE_PARAM();
    }
  }
}

bool ButtonChallenge::IsProc() const { return unknown35 || unknown18.unknown03_4 != TYPE_NONE; }

void ButtonChallenge::DeleteSlow() {
  if (unknown30 != 0) {
    BattleGlobal::get()->DeleteSlow(unknown30);
    unknown30 = 0;
  }
}

bool ButtonChallenge::IsEnemyChallengeSuccess() {
  bool isSuccess = unknown37;
  unknown37 = false;
  return isSuccess;
}

} // namespace btl
