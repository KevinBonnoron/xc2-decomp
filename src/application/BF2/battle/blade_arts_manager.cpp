#include "battle/blade_arts_manager.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_change_manager.h"
#include "battle/button_challenge.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/sp_attack_manager.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_mount.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

BladeArtsManager::BladeArtsManager() : unknown198(0) {}

BladeArtsManager::~BladeArtsManager() {}

void BladeArtsManager::Create() {
  BladeArtsManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeArtsManager();
  manager->Initialize();
}

void BladeArtsManager::Initialize() {
  for (int i = 0; i < 10; i++) {
    unknown08[i] = PROC_DATA();
  }
  unknown198 = 0;
}

void BladeArtsManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void BladeArtsManager::Finalize() {}

void BladeArtsManager::NotifyMapChange() {
  for (int i = 0; i < 10; i++) {
    unknown08[i] = PROC_DATA();
  }
  unknown198 = 0;
}

void BladeArtsManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void BladeArtsManager::PreUpdateProc(const fw::UpdateInfo &) {}

bool BladeArtsManager::BladeArtsProc(PROC_DATA &proc) {
  if (proc.unknown1c < 5 && !BattleGlobal::get()->IsEnableBattle()) {
    proc.unknown1c = 5;
  }

  gf::GF_OBJ_HANDLE *driverHandle = proc.unknown00;
  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
  if (proc.unknown1c < 5 && (driver == nullptr || !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0) || (driver->IsPlayer() && ChainAttackManager::get()->IsStartWait()))) {
    BattleGlobal *global = BattleGlobal::get();
    if ((!global->unknown65df_0 && global->unknown5af0.unknown5b00.get() == nullptr) || DataManager::get()->unknown132a0 != driver->GetGroupIndex()) {
      proc.unknown1c = 5;
    }
  }

  gf::GF_OBJ_HANDLE *bladeHandle = proc.unknown08;
  BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
  if (proc.unknown1c < 5 && (blade == nullptr || !blade->IsBattle() || blade->unknownf8e_4 || blade->IsDead(0))) {
    proc.unknown1c = 5;
  }

  bool isScenarioMask = gf::DataParamAcc(driverHandle).isScenarioMask();
  bool isEnd = false;
  int state = proc.unknown1c;
  switch (state) {
  case 0:
    driver->unknownf82 |= 4;
    blade->unknownf82 |= 4;
    state = 1;
    break;
  case 1:
    if (isScenarioMask) {
      gf::SCOM_EXEC_MOUNT::create(bladeHandle, gf::OPTMNT_UNKNOWN_3);
      state = 3;
      break;
    }
    if (!(ChainAttackManager::get()->IsProc(true) && !ChainAttackManager::get()->unknown19e4_2)) {
      int action = driver->unknown107c;
      if (action != BattleCharacter::ACTION_ID_IDLE && action != BattleCharacter::ACTION_ID_MOVE && action != BattleCharacter::ACTION_ID_ATTACK && action != BattleCharacter::ACTION_ID_ARTS &&
          action != BattleCharacter::ACTION_ID_BLADE_CHANGE) {
        if (driver->IsEnemy()) {
          break;
        }
        if (action == BattleCharacter::ACTION_ID_UNKNOWN_13 || action == BattleCharacter::ACTION_ID_RESCUE || driver->unknown10c6_0 != 0 || !driver->IsEnableArtsHeight(false)) {
          break;
        }
        const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
        if (!DataManager::get()->unknown004(parameter->unknown1c)) {
          break;
        }
      }
    }
    driver->SetAction(BattleCharacter::ACTION_ID_BLADE_ARTS, false, true, proc.unknown18, proc.unknown24 ? -1.0f : 0.0f);
    state = 2;
    break;
  case 3:
    if (((1 << blade->unknown107c) & 0x1832) != 0) {
      blade->SetAction(BattleCharacter::ACTION_ID_BLADE_ARTS, false, true, proc.unknown18, 0.0f);
      state = 4;
    }
    break;
  case 4: {
    bool isArts = blade->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS && blade->unknown107e < 100;
    if (isArts) {
      break;
    }
    if (isScenarioMask) {
      state = 7;
      break;
    }
  }
    // fallthrough
  case 6:
    if (driver->unknown10c6_5 == 1 && !driver->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_ARTS, 1, false)) {
      state = 6;
    } else {
      state = 5;
    }
    break;
  case 5:
    if (driver != nullptr && driver->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS) {
      driver->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_ARTS, 1, false);
      break;
    }
    if (blade != nullptr && blade->unknown107c == BattleCharacter::ACTION_ID_BLADE_ARTS) {
      break;
    }
    // fallthrough
  case 7:
    if (driver != nullptr) {
      driver->unknownf82 &= ~4;
    }
    if (blade != nullptr) {
      blade->unknownf82 &= ~4;
    }
    if (driver != nullptr) {
      if (!driver->IsBattle()) {
        gf::SCOM_EXEC_MOUNT::create(driver->unknown118, gf::OPTMNT_UNKNOWN_2);
      } else if (!driver->unknownf92_2 && driver->GetDriverType() != 2) {
        gf::SCOM_EXEC_MOUNT::create(driver->unknown118, gf::OPTMNT_UNKNOWN_1);
      }
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(13), 1.0f, 2.0f / 15.0f, false);
      driver->ResetAlphaRate(driver->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(13)));
      if (blade != nullptr) {
        blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(13), 1.0f, 2.0f / 15.0f, false);
        blade->ResetAlphaRate(blade->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(13)));
      }
    }
    if (proc.unknown20 != 0) {
      BattleGlobal::get()->unknown5e8.Cancel(proc.unknown20);
      proc.unknown20 = 0;
    }
    state = 7;
    isEnd = true;
    break;
  }
  proc.unknown1c = state;
  return isEnd;
}

void BladeArtsManager::UpdateProc(const fw::UpdateInfo &) {
  int num = unknown198;
  for (int i = 0; i < num; i++) {
    if (BladeArtsProc(unknown08[i])) {
      unknown08[i] = PROC_DATA();
      unknown08[i] = unknown08[--num];
      unknown198--;
      i--;
    }
  }
}

void BladeArtsManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void BladeArtsManager::FinishBladeArts(gf::GF_OBJ_HANDLE *handle) {
  int num = unknown198;
  for (int i = 0; i < num; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      unknown08[i].unknown1c = STATE_FINISH;
    }
  }
}

bool BladeArtsManager::NotifyProgress(gf::GF_OBJ_HANDLE *handle, PROGRESS_ID progress) {
  int num = unknown198;
  if (num <= 0) {
    return true;
  }

  if (progress != PROGRESS_ID_NONE) {
    bool isNotFound = true;
    for (int i = 0; i < num; i++) {
      if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
        isNotFound = false;
      }
    }
    return isNotFound;
  }

  for (int i = 0; i < num; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      unknown08[i].unknown1c = unknown08[i].unknown1c == 2 ? 3 : 6;
      return true;
    }
  }
  return true;
}

gf::GF_OBJ_HANDLE *BladeArtsManager::GetTargetHandle(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown198; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      return unknown08[i].unknown10;
    }
  }
  return gf::unknown020;
}

bool BladeArtsManager::IsRegister(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown198; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      return true;
    }
  }
  return false;
}

bool BladeArtsManager::IsBladeStart(gf::GF_OBJ_HANDLE *handle) const {
  bool isFound = false;
  bool isStart;
  for (int i = 0; i < unknown198; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      isFound = true;
      isStart = unknown08[i].unknown1c >= STATE_ATTACK;
      break;
    }
  }
  return isFound && isStart;
}

bool BladeArtsManager::IsBladeAttack(gf::GF_OBJ_HANDLE *handle) const {
  bool isFound = false;
  bool isAttack;
  for (int i = 0; i < unknown198; i++) {
    if (unknown08[i].unknown00 == handle || unknown08[i].unknown08 == handle) {
      isFound = true;
      isAttack = unknown08[i].unknown1c == STATE_ATTACK;
      break;
    }
  }
  return isFound && isAttack;
}

bool BladeArtsManager::RegisterBladeArts(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade, gf::GF_OBJ_HANDLE *target, int arts, bool isUnknown, bool isForce) {
  if (isForce || BattleGlobal::get()->IsEnableBattle()) {
    if (gf::GfObjUtil::getObj(driver) == nullptr) {
      return false;
    }
    if (gf::GfObjUtil::getObj(blade) == nullptr) {
      return false;
    }
    if (gf::GfObjUtil::getObj(target) == nullptr) {
      return false;
    }
    for (int i = 0; i < unknown198; i++) {
      if (unknown08[i].unknown00 == driver || unknown08[i].unknown08 == driver || unknown08[i].unknown00 == blade || unknown08[i].unknown08 == blade) {
        return false;
      }
    }
    if ((isForce || ((!BladeChangeManager::get()->IsRegister(driver) && !BladeChangeManager::get()->IsRegister(blade)) || CharacterManager::get()->GetCharacterConst(driver)->unknown11e3_1)) &&
        !SpAttackManager::get()->IsRegister(driver) && !SpAttackManager::get()->IsRegister(blade)) {
      int id = CharacterManager::get()->GetCharacterConst(blade)->IsActBladeArts(arts, isUnknown);
      if (id < 0) {
        return false;
      }
      if (unknown198 >= 10) {
        return false;
      }
      PROC_DATA &proc = unknown08[unknown198];
      proc.unknown00 = driver;
      proc.unknown08 = blade;
      proc.unknown10 = target;
      proc.unknown18 = id;
      proc.unknown1c = STATE_NONE;
      proc.unknown20 = 0;
      proc.unknown24 = isForce;
      unknown198++;
      return true;
    }
  }
  return false;
}

void BladeArtsManager::StartButtonChallenge(gf::GF_OBJ_HANDLE *handle) {
  PROC_DATA *proc = nullptr;
  for (int i = 0; i < unknown198; i++) {
    PROC_DATA &data = unknown08[i];
    if (data.unknown00 == handle || data.unknown08 == handle) {
      proc = &data;
      break;
    }
  }
  if (proc == nullptr) {
    return;
  }

  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(proc->unknown00);
  if (driver == nullptr || !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0)) {
    return;
  }
  gf::GF_OBJ_HANDLE *bladeHandle = proc->unknown08;
  BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
  if (blade == nullptr || !blade->IsBattle() || blade->unknownf8e_4) {
    return;
  }

  const ARTS_SLOT_DATA &slot = blade->GetArtsSlotData(proc->unknown18, false, -1);
  ARTS_DATA data;
  slot.GetArtsData(data);
  if (data.unknownb8_1.unknown16 == 0) {
    return;
  }

  ButtonChallenge::BUTTON_CHALLENGE_PARAM param;
  param.unknown00_0 = data.unknownb8_1.unknown14;
  param.unknown01_6 = data.unknownb8_1.unknown16;
  param.unknown03_4 = ButtonChallenge::TYPE_DRIVER;
  param.unknown06_0 = data.unknown03_0;
  param.unknown04_0 = driver->unknown1107_4;
  param.unknown08 = CharacterManager::get()->SearchCharacter(driver->unknown128);
  param.unknown0c = driver->unknownf7d;
  const CharacterParameter *parameter = driver->GetCharacterParameterConst(true);
  if (parameter != nullptr && DataManager::get()->unknown004(parameter->unknown1c)) {
    param.unknown0d = 1;
  }
  proc->unknown20 = BattleGlobal::get()->unknown5e8.Start(param);
}

} // namespace btl
