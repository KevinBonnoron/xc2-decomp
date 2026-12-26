#include "battle/button_challenge.h"

#include "battle/battle_global.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/utility_battle.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_party.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_button_challenge2.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

constexpr int CHALLENGE_SEQUENCE = 223;

static void unknown001(gf::GfMenuCallContext *&context) { // Inferred role: releaseContext; original function name unknown.
  if (context != nullptr) {
    context->release();
    context = nullptr;
  }
}

ButtonChallenge::ButtonChallenge() : unknown08(nullptr), unknown10(nullptr), unknown28(1), unknown2c(0), unknown30(0), unknown34(0), unknown35(false), unknown36(true), unknown37(false) {}

ButtonChallenge::~ButtonChallenge() {
  unknown001(unknown08);
  unknown001(unknown10);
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
    unknown001(unknown10);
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

void ButtonChallenge::Update(const fw::UpdateInfo &updateInfo) {
  if (unknown10 != nullptr && unknown10->isTerm()) {
    unknown001(unknown10);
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
      unknown001(unknown08);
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
