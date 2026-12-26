#include "battle/sp_attack_manager.h"

#include <stdlib.h>
#include <string.h>

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "fw/fw_camera.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_arts_movie.h"
#include "gf/game/gf_game_trinity_attack.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/fixstr.h"

namespace btl {

constexpr int SP_ATTACK_SLOT_NONE = 15;

static void unknown001(gf::GF_OBJ_HANDLE *handle) { // Inferred role: clear camera fade disable; original function name unknown.
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->unknownf83 &= 0xfb;
  }
}

void SpAttackManager::PROC_DATA::Reset() {
  if (unknown00 != nullptr) {
    gf::GfArtsMovie::destroy();
    unknown00 = nullptr;
  }
  if (unknown08 != nullptr) {
    gf::GfTrinityAttack::destroy();
    unknown08 = nullptr;
  }
  // The assignment order reproduces the game's store schedule.
  unknown5c_0 = 0;
  unknown5c_1 = 0;
  unknown5c_2 = 0;
  unknown5c_4 = 0;
  unknown5c_5 = 0;
  unknown5c_6 = 0;
  unknown50 = 0;
  unknown10 = gf::unknown020;
  unknown18 = gf::unknown020;
  unknown28 = 0;
  unknown30 = 0;
  unknown38 = 0;
  unknown40 = 0;
  unknown44 = 0;
  unknown48 = 0;
  unknown4a = 0;
  unknown4c = 0;
  unknown20 = gf::unknown020;
  memset(&unknown54, 0, sizeof(unknown54));
  unknown53 = 0;
  unknown51 = -1;
  unknown52 = 0;
}

bool SpAttackManager::PROC_DATA::IsRegister(gf::GF_OBJ_HANDLE *handle) const {
  if (unknown10 == handle) {
    return true;
  }

  if (unknown18 == handle) {
    return true;
  }

  if (unknown08 != nullptr && Utility::IsThirdCharacter(handle)) {
    return true;
  }

  return false;
}

SpAttackManager::~SpAttackManager() {}

void SpAttackManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void SpAttackManager::Finalize() {}

void SpAttackManager::DeleteCamera(bool isFade) {
  if (unknown08.get() != nullptr) {
    f32 time = 0.0f;
    if (isFade) {
      time = static_cast<f32>(unknown210) * (1.0f / 30.0f);
    }
    fw::CameraManager::get()->unknown20[0].pop(unknown08, time);
    unknown08 = nullptr;
    unknown20c = 0;
  }

  gf::GF_OBJ_HANDLE *handle = unknown10;
  unknown001(handle);
  unknown10 = gf::unknown020;

  handle = unknown18;
  unknown001(handle);
  unknown18 = gf::unknown020;

  handle = unknown20;
  unknown001(handle);
  unknown20 = gf::unknown020;
}

void SpAttackManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void SpAttackManager::PreUpdateProc(const fw::UpdateInfo &) {}

void SpAttackManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void SpAttackManager::SlowProc(PROC_DATA &data, bool isEnd) {
  if (data.unknown5c_1 && !isEnd) {
    u8 slot = data.unknown50;
    if (slot == 0xff) {
      return;
    }
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(data.unknown10);
    if (character != nullptr) {
      if (character->unknownf7c != 14) {
        return;
      }
      int direction;
      {
        ARTS_DATA arts;
        DataManager::get()->GetArtsData(ARTS_DATA::DATA_TYPE_BLADE_SPECIAL, data.unknown4a, arts);
        direction = arts.unknownda_6;
      }
      if (direction != 0) {
        mm::mtl::FixStr<32> column;
        int no = slot + 1;
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_DIRECTION);
        u16 keep = Bdat::getValCheck(bdat, column.format("Keepf%d", no).c_str(), direction, 2);
        if (keep) {
          const char *state = character->GetNowAnimationStateName();
          int index = strlen(state) - 1;
          int motion = atoi(&state[index]);
          u8 motionNo = Bdat::getValCheck(bdat, column.format("MotionNo%d", no).c_str(), direction, 1);
          if (motionNo <= motion) {
            if (motionNo < motion) {
              slot = no;
            } else if (character->GetAnimationFrame() >= static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, column.format("Startf%d", no).c_str(), direction, 2)))) {
              f32 rate = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, column.format("SlowRate%d", no).c_str(), direction, 2))) * 0.01f;
              f32 time = static_cast<f32>(keep) * (1.0f / 30.0f);
              BattleGlobal::get()->RegisterSlow(rate, time, 0.0f);
              slot = no;
            }
            data.unknown50 = slot;
          }
          return;
        }
      }
    }
    data.unknown50 = 0xff;
  } else if (data.unknown4c != 0) {
    BattleGlobal::get()->DeleteSlow(data.unknown4c);
    data.unknown4c = 0;
  }
}

bool SpAttackManager::IsRegister(gf::GF_OBJ_HANDLE *handle) const {
  int num = unknown208;
  for (int i = 0; i < num; i++) {
    if (unknown28[i].IsRegister(handle)) {
      return true;
    }
  }

  return false;
}

void SpAttackManager::NotifyProgress(gf::GF_OBJ_HANDLE *handle, PROGRESS_ID progress) {
  PROC_DATA *proc = const_cast<PROC_DATA *>(GetProcDataConst(handle));
  if (proc == nullptr) {
    return;
  }

  int step;
  if (progress == 0) {
    if (proc->unknown08 == nullptr) {
      proc->unknown5c_4 = true;
    } else {
      if (Utility::IsThirdCharacter(handle)) {
        proc->unknown5c_5 = true;
      } else {
        proc->unknown5c_4 = true;
      }
      if (!(proc->unknown5c_4 && proc->unknown5c_5)) {
        return;
      }
    }
    step = 4;
  } else if (progress == 2) {
    step = 5;
  } else if (progress == 3) {
    step = 7;
  } else {
    return;
  }
  proc->unknown40 = step;
}

void SpAttackManager::FinishUpdateAttackData(gf::GF_OBJ_HANDLE *handle) {
  PROC_DATA *proc = const_cast<PROC_DATA *>(GetProcDataConst(handle));
  if (proc != nullptr) {
    proc->unknown5c_2 = false;
  }
}

int SpAttackManager::GetSpAttackSlot(gf::GF_OBJ_HANDLE *handle) const {
  const PROC_DATA *proc = GetProcDataConst(handle);
  if (proc == nullptr) {
    return SP_ATTACK_SLOT_NONE;
  }

  return proc->unknown54.unknown5a;
}

gf::GF_OBJ_HANDLE *SpAttackManager::GetTargetHandle(gf::GF_OBJ_HANDLE *handle) const {
  const PROC_DATA *proc = GetProcDataConst(handle);
  if (proc == nullptr) {
    return gf::unknown020;
  }

  return proc->unknown20;
}

bool SpAttackManager::IsLastAttackDriver(gf::GF_OBJ_HANDLE *handle) const {
  bool isFound = false;
  bool isLastAttackDriver;
  const PROC_DATA *proc = GetProcDataConst(handle);
  if (proc != nullptr) {
    isLastAttackDriver = proc->unknown5c_3;
    isFound = true;
  }

  return isFound & isLastAttackDriver;
}

bool SpAttackManager::IsTrinityAttack(gf::GF_OBJ_HANDLE *handle) const {
  bool isFound = false;
  bool isTrinityAttack;
  const PROC_DATA *proc = GetProcDataConst(handle);
  if (proc != nullptr) {
    isTrinityAttack = proc->unknown08 != nullptr;
    isFound = true;
  }

  return isFound & isTrinityAttack;
}

bool SpAttackManager::IsDispThirdChr() const {
  bool isFound = false;
  bool isDispThirdChr;
  int num = unknown208;
  for (int i = 0; i < num; i++) {
    if (unknown28[i].unknown08 != nullptr) {
      isDispThirdChr = unknown28[i].unknown5c_6;
      isFound = true;
      break;
    }
  }

  return isFound & isDispThirdChr;
}

bool SpAttackManager::IsMovie() const {
  for (int i = 0; i < unknown208; i++) {
    if (unknown28[i].unknown53 == MOVIE_STEP_LOAD || unknown28[i].unknown53 == MOVIE_STEP_PLAY) {
      return true;
    }
  }

  return false;
}

} // namespace btl
