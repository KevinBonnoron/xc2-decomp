#include "battle/blade_change_manager.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/utility_battle.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

BladeChangeManager::BladeChangeManager() : unknown470(0), unknown474(false) {}

BladeChangeManager::~BladeChangeManager() {}

void BladeChangeManager::Create() {
  BladeChangeManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeChangeManager();
  manager->Initialize();
}

void BladeChangeManager::Initialize() {
  unknown474 = true;
  for (int i = 0; i < 10; i++) {
    const PROC_DATA data;
    unknown10[i] = data;
  }
  unknown470 = 0;
}

void BladeChangeManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void BladeChangeManager::Finalize() {}

void BladeChangeManager::NotifyMapChange() {
  unknown474 = true;
  for (int i = 0; i < 10; i++) {
    const PROC_DATA data;
    unknown10[i] = data;
  }
  unknown470 = 0;
}

void BladeChangeManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void BladeChangeManager::PreUpdateProc(const fw::UpdateInfo &) {}

void BladeChangeManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void BladeChangeManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  int num = unknown470;
  for (int i = 0; i < num; i++) {
    PROC_DATA &proc = unknown10[i];
    bool isEnd = false;
    switch (proc.unknown5d) {
    case RECEIVE_TYPE_BLADE_CHANGE:
      isEnd = BladeChangeProc(proc, updateInfo.unknown04);
      break;
    case RECEIVE_TYPE_HOMURA_CHANGE:
      isEnd = HomuraChangeProc(proc, updateInfo.unknown04);
      break;
    case RECEIVE_TYPE_NONE:
      isEnd = ForceHikariProc(proc, updateInfo.unknown04);
      break;
    default:
      isEnd = true;
      break;
    }
    if (isEnd) {
      const PROC_DATA data;
      proc = data;
      proc = unknown10[--num];
      i--;
      unknown470--;
    } else {
      UpdateEffect(proc, updateInfo.unknown04);
    }
  }
}

void BladeChangeManager::UpdateEffect(PROC_DATA &proc, f32) {
  if (proc.unknown40 != 0) {
    fw::EffectManager *manager = fw::EffectManager::get();
    if (!manager->isExist(proc.unknown40)) {
      proc.unknown40 = 0;
    } else {
      mm::Vec3 position;
      if (Misc::GetObjectTransform(proc.unknown08, position, Misc::TRANS_TYPE_POSITION)) {
        manager->setParam(proc.unknown40, position, mm::Vec3::unit);
      }
    }
  }
}

// Inferred role: the driver cannot take part in the change any more; original name unknown.
static bool unknown002(BattleCharacter *driver) { return !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0) || (driver->IsPlayer() && ChainAttackManager::get()->IsStartWait()); }

// Inferred role: sets bit 11 of the flags of the group of a driver; original name unknown.
static void unknown001(BattleCharacter *driver) {
  GROUP_DATA *group = const_cast<GROUP_DATA *>(driver->GetGroupDataConst());
  if (group != nullptr) {
    group->unknown104 |= 0x800;
  }
}

bool BladeChangeManager::ForceHikariProc(PROC_DATA &proc, f32 time) {
  int previous = proc.unknown50;
  if ((proc.unknown62 || !BattleGlobal::get()->IsEnableBattle()) && proc.unknown50 <= 4 && proc.unknown63 != CANCEL_STATE_DISABLE) {
    proc.unknown50 = 6;
  }
  CharacterManager *manager = CharacterManager::get();
  gf::GF_OBJ_HANDLE *driverHandle = proc.unknown00;
  BattleCharacter *driver = manager->GetCharacterConst(driverHandle);
  if (driver != nullptr) {
    if (!proc.unknown5f) {
      proc.unknown5f = unknown002(driver);
    }
  } else {
    proc.unknown5f = true;
    if (driverHandle != gf::unknown020 && proc.unknown50 <= 5) {
      proc.unknown50 = 6;
    }
  }
  gf::GF_OBJ_HANDLE *bladeHandle = proc.unknown08;
  BattleCharacter *blade = manager->GetCharacterConst(bladeHandle);
  int progress = proc.unknown50;
  bool isBlade = blade != nullptr;
  if (!isBlade && progress <= 5) {
    progress = 6;
    proc.unknown50 = progress;
  }

  bool isEnd = false;
  switch (progress) {
  case 0:
    blade->unknownf82 |= 2;
    blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 0.0f, 0.2f, true);
    gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
    progress = 1;
    break;
  case 1: {
    if (blade->unknownf2c[0] > 0.0f) {
      proc.unknown58 += time;
      if (proc.unknown58 < 1.0f) {
        break;
      }
    }
    proc.unknown58 = 0.0f;
    gf::GfMountManager::execMount(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_0);
    gf::GfGameObj::setupLeaveGameObjMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
    gf::GfGameUtil::setBladeSelect(driverHandle, proc.unknown48);
    unknown001(driver);
    blade->unknownf82 &= ~2;
    gf::GfObjAcc acc(bladeHandle);
    mm::unknown018(acc.getWorldTransform().unknown10, proc.unknown30);
    proc.unknown20 = acc.getWorldTransform().unknown00;
    gf::GfGameObj::setupLeaveGameObj(bladeHandle, 0.0f);
    gf::GF_OBJ_HANDLE *mountHandle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    proc.unknown10 = mountHandle;
    gf::GfObjUtil::copyTransformToSetup(mountHandle, proc.unknown20, proc.unknown30);
    gf::GfGameObj::enterStayObjectWithVolumeFade(mountHandle);
    gf::GfGameObj::enterStayObjectMountWithVolumeFade(mountHandle, gf::GFATTACH_UNKNOWN_0);
    CharacterParameter *driverParameter = driver->GetCharacterParameter(true);
    CharacterParameter *bladeParameter = blade->GetCharacterParameter(true);
    driverParameter->ResetEnhance(false);
    bladeParameter->ResetEnhance(false);
    driverParameter->unknownb0Data.unknownb4Data.unknownbc_7 = 0;
    bladeParameter->unknownb0Data.unknownb4Data.unknownbc_7 = 0;
    progress = 2;
    proc.unknown63 = CANCEL_STATE_DISABLE;
    break;
  }
  case 2: {
    gf::GF_OBJ_HANDLE *handle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    BattleCharacter *next = manager->GetCharacterConst(handle);
    next->ResetAlphaAnimation();
    next->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 0.0f, 0.0f, true);
    gf::GfGameObj::setupEnterGameObj(handle, 0.0f);
    proc.unknown08 = handle;
    gf::SCOM_BC_PARTICLE::create(handle, 0.5f);
    next->unknownf82 |= 2;
    {
      gf::MsgPcBattleStart message(1);
      gf::GfObjAcc acc(handle);
      acc.getObj()->sendMessage(acc.getObj(), message);
    }
    gf::GfGameObj::setupEnterGameObjMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
    gf::GfMountManager::execMount(driverHandle, gf::GFATTACH_UNKNOWN_0, driver->IsBattle() ? gf::OPTMNT_UNKNOWN_1 : gf::OPTMNT_UNKNOWN_2);
    if (!proc.unknown5f) {
      gf::GfMountManager::setAlphaMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
    }
    gf::GfComSound *sound = driver->GetObject()->getComponent<gf::GfComSound>();
    if (sound != nullptr) {
      sound->setAttributeVariable(next->GetCharacterParameterConst(true)->GetAttribute());
    }
    unknown001(driver);
    progress = 3;
    break;
  }
  case 3:
    if (blade->unknown107c == BattleCharacter::ACTION_ID_IDLE) {
      blade->SetAction(BattleCharacter::ACTION_ID_BLADE_CHANGE, true, false, 1, 0.0f);
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(12), 0.0f, 0.0f, false);
      gf::GfObjUtil::resetWeaponMotion(driverHandle, gf::OPTMNT_UNKNOWN_FFFFFFFF);
      AppearBuff(proc.unknown5c, driver, blade);
      proc.unknown63 = CANCEL_STATE_ENABLE;
      progress = 4;
    } else {
      unknown001(driver);
      progress = 3;
    }
    break;
  case 4:
    if (blade->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_CHANGE, 2, false)) {
      driver->StartBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(2));
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(12), 1.0f, 0.2f, false);
      progress = 5;
    }
    break;
  case 5:
    if (blade->unknown107c == BattleCharacter::ACTION_ID_BLADE_CHANGE) {
      break;
    }
    proc.unknown61 = true;
  case 6:
    if (driver != nullptr) {
      driver->ResetAlphaRate(driver->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(12)));
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(12), 1.0f, 4.0f / 30.0f, false);
      if (!driver->IsBattle()) {
        driver->unknownf48 = 0.3f;
      }
    }
    if (isBlade) {
      blade->ResetAlphaRate(blade->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(0)));
      blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 1.0f, 4.0f / 30.0f, true);
      if (previous <= 4) {
        gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
      }
      blade->ResetAlphaRate(blade->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(12)));
      blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(12), 1.0f, 4.0f / 30.0f, false);
      blade->unknownf82 &= ~2;
    }
    isEnd = true;
    progress = 6;
    break;
  }
  proc.unknown50 = progress;
  return isEnd;
}

void BladeChangeManager::FinishBladeChange(gf::GF_OBJ_HANDLE *handle) {
  int num = unknown470;
  for (int i = 0; i < num; i++) {
    if (unknown10[i].unknown00 == handle || unknown10[i].unknown08 == handle) {
      unknown10[i].unknown62 = true;
    }
  }
}

void BladeChangeManager::NotiryProgress(gf::GF_OBJ_HANDLE *, PROGRESS_ID) {}

int BladeChangeManager::GetChangeBladeIndex(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown00 == handle || unknown10[i].unknown08 == handle) {
      return unknown10[i].unknown48;
    }
  }
  return -1;
}

int BladeChangeManager::GetBaseBladeBdatID(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown00 == handle || unknown10[i].unknown08 == handle) {
      return unknown10[i].unknown4c;
    }
  }
  return 0;
}

int BladeChangeManager::GetBladeChangeType(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown00 == handle || unknown10[i].unknown08 == handle) {
      return unknown10[i].unknown5c;
    }
  }
  return -1;
}

bool BladeChangeManager::IsRegister(gf::GF_OBJ_HANDLE *handle) const {
  for (int i = 0; i < unknown470; i++) {
    const PROC_DATA &proc = unknown10[i];
    if (proc.unknown00 == handle && !proc.unknown60) {
      return true;
    }
    if (proc.unknown08 == handle) {
      return true;
    }
    if (proc.unknown10 == handle && !proc.unknown61) {
      return true;
    }
  }
  return false;
}

bool BladeChangeManager::IsReceiveLater(gf::GF_OBJ_HANDLE *handle) const {
  bool isFound = false;
  bool isLater;
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown00 == handle || unknown10[i].unknown08 == handle) {
      int receive;
      switch (unknown10[i].unknown5d) {
      case RECEIVE_TYPE_BLADE_CHANGE:
        receive = 6;
        break;
      case RECEIVE_TYPE_HOMURA_CHANGE:
        receive = 7;
        break;
      case RECEIVE_TYPE_NONE:
        receive = -1;
        break;
      default:
        receive = -1;
        break;
      }
      isFound = true;
      isLater = unknown10[i].unknown50 > receive;
      break;
    }
  }
  return isFound && isLater;
}

bool BladeChangeManager::IsProcDisableCancel() const {
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown63 != CANCEL_STATE_ENABLE) {
      return true;
    }
  }
  return false;
}

void BladeChangeManager::AppearBuff(int type, BattleCharacter *driver, BattleCharacter *blade) {
  if (driver == nullptr || blade == nullptr) {
    return;
  }
  if (type == 2) {
    mm::mtl::FixedVector<u8, 90> characters;
    Utility::GetCharacterList(
        characters, driver->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_BATTLE | Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
    CharacterManager *manager = CharacterManager::get();
    for (u8 id : characters) {
      BattleCharacter *character = manager->GetCharacterConst(id);
      CharacterParameter *parameter = character->GetCharacterParameter(true);
      if (parameter != nullptr) {
        mm::Vec3 position = character->unknown10;
        position.y += parameter->unknown38;
        parameter->SetBuff(5, 1.0f, 1.0f, &position);
      }
    }
  } else {
    blade->SatisfyEnhanceCondition(257, 0, 0.0f, nullptr, true);
    blade->SatisfyEnhanceCondition(329, 0, 0.0f, nullptr, true);
    f32 value = blade->SatisfyEnhanceCondition(325, 0, 0.0f, nullptr, true);
    if (value > 0.0f) {
      int level = value;
      ARTS_SLOT_DATA slot;
      slot.unknown00_0 = blade->unknown1124.unknown04;
      slot.unknown03_0 = blade->unknownf7d;
      slot.unknown02_2 = level;
      slot.unknown02_5 = level;
      slot.unknown01_3 = ARTS_DATA::DATA_TYPE_BLADE;
      ARTS_DATA arts;
      slot.GetArtsData(arts);
      gf::GF_OBJ_HANDLE *target = driver->unknown128;
      if (target == gf::unknown020) {
        target = driver->unknown120;
      }
      blade->AttackProc(slot, arts, 0, target, nullptr, nullptr, 0, true);
    }
  }
}

bool BladeChangeManager::IsProcHomuriEnd() const {
  for (int i = 0; i < unknown470; i++) {
    if (unknown10[i].unknown5c >= CHANGE_TYPE_HOMURI_FIRST && unknown10[i].unknown5c <= CHANGE_TYPE_HOMURI_LAST && unknown10[i].unknown63 == CANCEL_STATE_DISABLE) {
      return true;
    }
  }
  return false;
}

} // namespace btl
