#include "battle/blade_change_manager.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/utility_battle.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_param_acc.h"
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
static inline bool unknown001(BattleCharacter *driver) { return !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0) || (driver->IsPlayer() && ChainAttackManager::get()->IsStartWait()); }

// Inferred role: sets bit 11 of the flags of the group of a driver; original name unknown.
static inline void unknown002(BattleCharacter *driver) {
  GROUP_DATA *group = const_cast<GROUP_DATA *>(driver->GetGroupDataConst());
  if (group != nullptr) {
    group->unknown104 |= 0x800;
  }
}

// Inferred role: sets bit 11 of the flags of the group of a character; original name unknown.
static inline void unknown003(const BattleCharacter *character) { DataManager::get()->unknown10758[character->GetCharacterParameterConst(true)->unknown1c].unknown104 |= 0x800; }

// Inferred role: tells an object that a battle starts; original name unknown.
static inline void unknown004(gf::GF_OBJ_HANDLE *handle) {
  gf::MsgPcBattleStart message(1);
  gf::GfObjAcc acc(handle);
  acc.getObj()->sendMessage(acc.getObj(), message);
}

// Inferred role: the driver takes the blade which appears; original name unknown.
static inline void unknown005(const BladeChangeManager::PROC_DATA &proc, gf::GF_OBJ_HANDLE *driverHandle, BattleCharacter *driver) {
  gf::GfGameObj::setupEnterGameObjMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
  gf::GfMountManager::execMount(driverHandle, gf::GFATTACH_UNKNOWN_0, driver->IsBattle() ? gf::OPTMNT_UNKNOWN_1 : gf::OPTMNT_UNKNOWN_2);
  if (!proc.unknown5f) {
    gf::GfMountManager::setAlphaMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
  }
}

// Inferred role: gives the driver the sound of the element of a blade; original name unknown.
static inline void unknown006(BattleCharacter *driver, BattleCharacter *blade) {
  gf::GfComSound *sound = driver->GetObject()->getComponent<gf::GfComSound>();
  if (sound != nullptr) {
    sound->setAttributeVariable(blade->GetCharacterParameterConst(true)->GetAttribute());
  }
}

// Inferred macro name; macros leave no trace in the binary. Keeps the place of the blade which leaves for the set-up of the next one and
// takes it out of the scene. A function is not inlined here: the quaternion to Euler angles conversion makes it too large.
#define LEAVE_BLADE(proc, handle)                                                                                                                                                                      \
  gf::GfObjAcc acc(handle);                                                                                                                                                                            \
  mm::unknown018(acc.getWorldTransform().unknown10, (proc).unknown30);                                                                                                                                 \
  (proc).unknown20 = acc.getWorldTransform().unknown00;                                                                                                                                                \
  gf::GfGameObj::setupLeaveGameObj(handle, 0.0f)

// Inferred role: puts the weapons of the next blade at that place; original name unknown.
static inline void unknown007(const BladeChangeManager::PROC_DATA &proc, gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjUtil::copyTransformToSetup(handle, proc.unknown20, proc.unknown30);
  gf::GfGameObj::enterStayObjectWithVolumeFade(handle);
  gf::GfGameObj::enterStayObjectMountWithVolumeFade(handle, gf::GFATTACH_UNKNOWN_0);
}

// Inferred role: clears the enhances of both characters of a change; original name unknown.
static inline void unknown008(BattleCharacter *driver, BattleCharacter *blade) {
  CharacterParameter *driverParameter = driver->GetCharacterParameter(true);
  CharacterParameter *bladeParameter = blade->GetCharacterParameter(true);
  driverParameter->ResetEnhance(false);
  bladeParameter->ResetEnhance(false);
  driverParameter->unknownb0Data.unknownb4Data.unknownbc_7 = 0;
  bladeParameter->unknownb0Data.unknownb4Data.unknownbc_7 = 0;
}

// Inferred role: fades the driver back in at the end of a change; original name unknown.
static inline void unknown009(BattleCharacter *driver) {
  driver->ResetAlphaRate(driver->GetAlphaSetID(static_cast<BattleCharacter::ALPHA_PROC_ID>(12)));
  driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(12), 1.0f, 4.0f / 30.0f, false);
  if (!driver->IsBattle()) {
    driver->unknownf48 = 0.3f;
  }
}

// Inferred role: fades a blade back in; original name unknown.
static inline void unknown010(BattleCharacter *blade, int alpha, bool isGroup) {
  BattleCharacter::ALPHA_PROC_ID id = static_cast<BattleCharacter::ALPHA_PROC_ID>(alpha);
  blade->ResetAlphaRate(blade->GetAlphaSetID(id));
  blade->RegisterAlphaAnimation(id, 1.0f, 4.0f / 30.0f, isGroup);
}

bool BladeChangeManager::BladeChangeProc(PROC_DATA &proc, f32 time) {
  int previous = proc.unknown50;
  if ((proc.unknown62 || !BattleGlobal::get()->IsEnableBattle()) && proc.unknown50 <= 6 && proc.unknown63 != CANCEL_STATE_DISABLE) {
    proc.unknown50 = 8;
  }
  CharacterManager *manager = CharacterManager::get();
  gf::GF_OBJ_HANDLE *driverHandle = proc.unknown00;
  BattleCharacter *driver = manager->GetCharacterConst(driverHandle);
  if (driver != nullptr) {
    if (!proc.unknown5f) {
      proc.unknown5f = unknown001(driver);
    }
  } else if (proc.unknown50 <= 7) {
    proc.unknown50 = 8;
  }
  gf::GF_OBJ_HANDLE *bladeHandle = proc.unknown08;
  BattleCharacter *blade = manager->GetCharacterConst(bladeHandle);
  bool isBlade = blade != nullptr;
  if (!isBlade && proc.unknown50 <= 7) {
    proc.unknown50 = 8;
  }
  int progress = proc.unknown50;

  bool isEnd = false;
  switch (progress) {
  case 0:
    driver->unknownf82 |= 2;
    blade->unknownf82 |= 2;
    blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 0.0f, 8.0f / 30.0f, true);
    gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
    if (proc.unknown5c == 6) {
      proc.unknown40 = fw::EffectManager::get()->create("cmn_006_011", nullptr, true);
      blade->PlaySE(static_cast<BTL_SE>(1), 129, nullptr, false);
    }
    progress = 1;
    break;
  case 1:
    if (!proc.unknown5f && driver->unknownf2c[6] > 0.0f) {
      proc.unknown58 += time;
      if (proc.unknown58 < 1.0f) {
        break;
      }
    }
    proc.unknown58 = 0.0f;
  case 2: {
    if (blade->unknownf2c[0] > 0.0f) {
      proc.unknown58 += time;
      if (proc.unknown58 < 1.0f) {
        progress = 2;
        break;
      }
    }
    proc.unknown58 = 0.0f;
    gf::GfMountManager::execMount(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_0);
    gf::GfGameObj::setupLeaveGameObjMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
    int party = blade->GetCharacterParameterConst(true)->unknown1c;
    DataManager *dataManager = DataManager::get();
    GROUP_BLADE_DATA *oldData = dataManager->unknown10758[party].unknown001(dataManager->unknown10758[party].unknownff);
    GROUP_BLADE_DATA *newData = dataManager->unknown10758[party].unknown001(proc.unknown48);
    if (proc.unknown5e) {
      oldData->InitializeCoolTime(proc.unknown44);
      newData->InitializeCoolTime(0.0f);
      blade->AchieveCondition(14, 0);
    }
    gf::GfGameUtil::setBladeSelect(driverHandle, proc.unknown48);
    dataManager->unknown10758[party].unknown104 |= 0x800;
    blade->unknownf82 &= ~2;
    LEAVE_BLADE(proc, bladeHandle);
    unknown008(driver, blade);
    gf::GF_OBJ_HANDLE *mountHandle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    proc.unknown08 = mountHandle;
    proc.unknown10 = mountHandle;
    unknown007(proc, mountHandle);
    if (BattleGlobal::get()->unknown65de_0) {
      dataManager->unknown10758[party].unknownfc++;
    }
    proc.unknown63 = CANCEL_STATE_DISABLE;
    progress = 3;
    break;
  }
  case 3: {
    proc.unknown58 += time;
    blade->ResetAlphaAnimation();
    blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 0.0f, 0.0f, true);
    gf::GfGameObj::setupEnterGameObj(bladeHandle, 0.0f);
    gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
    blade->unknownf82 |= 2;
    if (!blade->IsBattle()) {
      unknown004(bladeHandle);
    }
    unknown005(proc, driverHandle, driver);
    unknown006(driver, blade);
    {
      gf::DataParamAcc acc(driver->unknown118);
      driver->SetWeaponType(acc.getWeaponType(-1, false));
    }
    unknown003(blade);
    progress = 4;
    break;
  }
  case 4:
    proc.unknown58 += time;
    if (blade->unknown107c == BattleCharacter::ACTION_ID_IDLE) {
      blade->SetAction(BattleCharacter::ACTION_ID_BLADE_CHANGE, true, false, 1, 0.0f);
      if (!ChainAttackManager::get()->IsProc(true)) {
        AppearBuff(proc.unknown5c, driver, blade);
      }
      proc.unknown63 = CANCEL_STATE_ENABLE;
      progress = 5;
    } else {
      unknown003(blade);
      progress = 4;
    }
    break;
  case 5:
    proc.unknown58 += time;
    if (proc.unknown58 < 0.0f || !blade->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_CHANGE, 2, false)) {
      progress = 5;
      break;
    }
    proc.unknown58 = 0.0f;
  case 6:
    if (!proc.unknown5f && !((ChainAttackManager::get()->IsProc(true) || driver->unknownf7c == 23) && driver->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_CHANGE, 1, false))) {
      progress = 6;
      break;
    }
    progress = 7;
    break;
  case 7: {
    bool isDriverEnd = proc.unknown60;
    if (!isDriverEnd && (driver->unknown107c != BattleCharacter::ACTION_ID_BLADE_CHANGE || driver->unknown11e3_1)) {
      driver->unknownf82 &= ~2;
      proc.unknown60 = isDriverEnd = true;
    }
    bool isBladeEnd = proc.unknown61;
    if (!isBladeEnd && blade->unknown107c != BattleCharacter::ACTION_ID_BLADE_CHANGE) {
      blade->unknownf82 &= ~2;
      proc.unknown61 = isBladeEnd = true;
    }
    if (!isDriverEnd || !isBladeEnd) {
      progress = 7;
      break;
    }
  }
  case 8:
    if (blade != nullptr) {
      unknown010(blade, 0, true);
      if (previous <= 6) {
        gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
      }
    }
    if (driver != nullptr) {
      unknown009(driver);
    }
    if (blade != nullptr) {
      unknown010(blade, 12, false);
    }
    if (driver != nullptr) {
      driver->unknownf82 &= ~2;
    }
    if (blade != nullptr) {
      blade->unknownf82 &= ~2;
    }
    progress = 8;
    isEnd = true;
    break;
  }
  proc.unknown50 = progress;
  return isEnd;
}

bool BladeChangeManager::HomuraChangeProc(PROC_DATA &proc, f32 time) {
  int previous = proc.unknown50;
  if ((proc.unknown62 || !BattleGlobal::get()->IsEnableBattle()) && proc.unknown50 <= 7 && proc.unknown63 != CANCEL_STATE_DISABLE) {
    proc.unknown50 = 9;
  }
  CharacterManager *manager = CharacterManager::get();
  gf::GF_OBJ_HANDLE *driverHandle = proc.unknown00;
  BattleCharacter *driver = manager->GetCharacterConst(driverHandle);
  if (driver != nullptr) {
    if (!proc.unknown5f) {
      proc.unknown5f = unknown001(driver);
    }
  } else if (proc.unknown50 <= 8) {
    proc.unknown50 = 9;
  }
  gf::GF_OBJ_HANDLE *bladeHandle = proc.unknown08;
  BattleCharacter *blade = manager->GetCharacterConst(bladeHandle);
  bool isBlade = blade != nullptr;
  if (!isBlade && proc.unknown50 <= 8) {
    proc.unknown50 = 9;
  }
  int progress = proc.unknown50;

  bool isEnd = false;
  u8 type = proc.unknown5c;
  switch (progress) {
  case 0:
    driver->unknownf82 |= 2;
    blade->unknownf82 |= 2;
    progress = 1;
    break;
  case 1:
    if (((1 << blade->unknown107c) & ((1 << BattleCharacter::ACTION_ID_IDLE) | (1 << BattleCharacter::ACTION_ID_PUT_AWAY_WEAPON) | (1 << BattleCharacter::ACTION_ID_MOVE) |
                                      (1 << BattleCharacter::ACTION_ID_UNKNOWN_5) | (1 << BattleCharacter::ACTION_ID_UNKNOWN_11) | (1 << BattleCharacter::ACTION_ID_UNKNOWN_12))) == 0) {
      proc.unknown58 += time;
      if (proc.unknown58 < 5.0f) {
        break;
      }
    }
    blade->SetAction(BattleCharacter::ACTION_ID_BLADE_CHANGE, false, true, 0, 0.0f);
    progress = 2;
    break;
  case 2:
    if (!proc.unknown5f && driver->unknownf2c[6] > 0.0f) {
      proc.unknown58 += time;
      if (proc.unknown58 < 1.0f) {
        break;
      }
    }
    proc.unknown58 = 0.0f;
  case 3: {
    if (blade->unknownf2c[0] > 0.0f) {
      proc.unknown58 += time;
      if (proc.unknown58 < 1.0f) {
        progress = 3;
        break;
      }
    }
    proc.unknown58 = 0.0f;
    gf::GfMountManager::execMount(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_0);
    gf::GfGameObj::setupLeaveGameObjMount(driverHandle, gf::GFATTACH_UNKNOWN_0, 0.0f);
    gf::GfGameUtil::setBladeSelect(driverHandle, proc.unknown48);
    unknown002(driver);
    blade->unknownf82 &= ~2;
    LEAVE_BLADE(proc, bladeHandle);
    gf::GF_OBJ_HANDLE *mountHandle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    proc.unknown10 = mountHandle;
    unknown007(proc, mountHandle);
    unknown008(driver, blade);
    if (type == CHANGE_TYPE_HOMURI_FIRST || type == CHANGE_TYPE_HOMURI_FIRST + 1) {
      BattleGlobal::get()->unknown65df_4 = false;
    }
    if (proc.unknown48 == 4) {
      driver->StartBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(3));
      BattleGlobal::get()->unknown65df_4 = true;
      BattleGlobal::get()->unknown65df_5 = true;
    }
    proc.unknown63 = CANCEL_STATE_DISABLE;
    progress = 4;
    break;
  }
  case 4: {
    proc.unknown58 += time;
    if (proc.unknown48 == 4) {
      driver->StartBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(3));
    }
    gf::GF_OBJ_HANDLE *handle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    BattleCharacter *next = manager->GetCharacterConst(handle);
    next->ResetAlphaAnimation();
    next->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(0), 0.0f, 0.0f, true);
    gf::GfGameObj::setupEnterGameObj(handle, 0.0f);
    proc.unknown08 = handle;
    gf::SCOM_BC_PARTICLE::create(handle, 0.5f);
    next->unknownf82 |= 2;
    unknown004(handle);
    unknown005(proc, driverHandle, driver);
    unknown006(driver, next);
    {
      gf::DataParamAcc acc(driverHandle);
      driver->SetWeaponType(acc.getWeaponType(-1, false));
    }
    unknown002(driver);
    progress = 5;
    break;
  }
  case 5:
    proc.unknown58 += time;
    if (proc.unknown48 == 4) {
      driver->StartBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(3));
    }
    if (blade->unknown107c == BattleCharacter::ACTION_ID_IDLE) {
      blade->SetAction(BattleCharacter::ACTION_ID_BLADE_CHANGE, true, false, 1, 0.0f);
      if (proc.unknown48 == 4) {
        AppearBuff(type, driver, blade);
        const_cast<ARTS_PALETTE_DATA *>(driver->GetCharacterParameter(true)->GetArtsPaletteDataConst(-1))->AddArtsRecast(1.0f, true, -1);
        ARTS_PALETTE_DATA *palette = const_cast<ARTS_PALETTE_DATA *>(blade->GetCharacterParameter(true)->GetArtsPaletteDataConst(-1));
        for (int i = 0; i < 3; i++) {
          palette->unknown001(i, false)->AddRecast(1.0f, true);
        }
        driver->HealHpRate(1.0f, 12, blade);
        mm::mtl::FixedVector<u8, 90> characters;
        Utility::GetCharacterList(characters, driver->unknown118, Utility::CHECK_CHR_NUM_MODE_FRIEND, Utility::CHARACTER_LIST_ALIVE | Utility::CHARACTER_LIST_EXCLUDE_BLADE);
        for (u8 id : characters) {
          manager->GetCharacterConst(id)->unknown180.ResetElement(-1);
        }
      }
      proc.unknown63 = CANCEL_STATE_ENABLE;
      progress = 6;
    } else {
      unknown002(driver);
      progress = 5;
    }
    break;
  case 6:
    proc.unknown58 += time;
    if (proc.unknown58 < 0.0f || !blade->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_CHANGE, 2, false)) {
      progress = 6;
      break;
    }
    if (proc.unknown48 == 4) {
      driver->StartBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(3));
      BattleGlobal::get()->unknown65df_4 = true;
      BattleGlobal::get()->unknown65df_5 = true;
    }
    proc.unknown58 = 0.0f;
  case 7:
    if (!proc.unknown5f && !(driver->unknownf7c == 23 && driver->ProgressActionState(BattleCharacter::ACTION_ID_BLADE_CHANGE, 1, false))) {
      progress = 7;
      break;
    }
    progress = 8;
    break;
  case 8: {
    bool isDriverEnd = proc.unknown60;
    if (!isDriverEnd && (driver->unknown107c != BattleCharacter::ACTION_ID_BLADE_CHANGE || driver->unknown11e3_1)) {
      driver->unknownf82 &= ~2;
      proc.unknown60 = isDriverEnd = true;
    }
    bool isBladeEnd = proc.unknown61;
    if (!isBladeEnd && blade->unknown107c != BattleCharacter::ACTION_ID_BLADE_CHANGE) {
      blade->unknownf82 &= ~2;
      proc.unknown61 = isBladeEnd = true;
    }
    if (!isDriverEnd || !isBladeEnd) {
      progress = 8;
      break;
    }
  }
  case 9:
    if (blade != nullptr) {
      unknown010(blade, 0, true);
      if (previous <= 7) {
        gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
      }
    }
    if (driver != nullptr) {
      unknown009(driver);
    }
    if (blade != nullptr) {
      unknown010(blade, 12, false);
    }
    if (driver != nullptr) {
      driver->unknownf82 &= ~2;
    }
    if (blade != nullptr) {
      blade->unknownf82 &= ~2;
    }
    progress = 9;
    isEnd = true;
    break;
  }
  proc.unknown50 = progress;
  return isEnd;
}

bool BladeChangeManager::ForceHikariProc(PROC_DATA &proc, f32 time) {
  int previous = proc.unknown50;
  if ((proc.unknown62 || !BattleGlobal::get()->IsEnableBattle()) && proc.unknown50 <= 4 && proc.unknown63 != CANCEL_STATE_DISABLE) {
    proc.unknown50 = 6;
  }
  CharacterManager *manager = CharacterManager::get();
  gf::GF_OBJ_HANDLE *driverHandle = proc.unknown00;
  BattleCharacter *driver = manager->GetCharacterConst(driverHandle);
  if (driver == nullptr) {
    proc.unknown5f = true;
    if (driverHandle != gf::unknown020 && proc.unknown50 <= 5) {
      proc.unknown50 = 6;
    }
  } else if (!proc.unknown5f) {
    proc.unknown5f = unknown001(driver);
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
    unknown002(driver);
    blade->unknownf82 &= ~2;
    LEAVE_BLADE(proc, bladeHandle);
    gf::GF_OBJ_HANDLE *mountHandle = gf::GfMountManager::getHandle(driverHandle, gf::GFATTACH_UNKNOWN_0, gf::OPTMNT_UNKNOWN_3);
    proc.unknown10 = mountHandle;
    unknown007(proc, mountHandle);
    unknown008(driver, blade);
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
    unknown004(handle);
    unknown005(proc, driverHandle, driver);
    unknown006(driver, next);
    unknown002(driver);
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
      unknown002(driver);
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
      unknown009(driver);
    }
    if (isBlade) {
      unknown010(blade, 0, true);
      if (previous <= 4) {
        gf::SCOM_BC_PARTICLE::create(bladeHandle, 0.5f);
      }
      unknown010(blade, 12, false);
      blade->unknownf82 &= ~2;
    }
    isEnd = true;
    progress = 6;
    break;
  }
  proc.unknown50 = progress;
  return isEnd;
}

bool BladeChangeManager::StartBladeChange(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade, int index, int type, bool isCheckChain) {
  bool isHomuri = type >= CHANGE_TYPE_HOMURI_FIRST && type <= CHANGE_TYPE_HOMURI_LAST;
  if (!BattleGlobal::get()->IsEnableBattle() && !isHomuri) {
    return false;
  }
  if (!isHomuri) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(driver);
    if (character == nullptr || !character->IsBattle() || character->unknownf8e_4) {
      return false;
    }
  }
  BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
  if (bladeCharacter == nullptr || !bladeCharacter->IsBattle() || bladeCharacter->unknownf8e_4) {
    return false;
  }
  {
    gf::GfObjAcc acc(blade);
    if (gf::GfDataBlade::isDummyBlade(acc.getBdatId())) {
      return false;
    }
    if (acc.getBladeId() == 1003) {
      BattleGlobal::get()->unknown65df_4 = false;
    }
  }
  int num = unknown470;
  for (int i = 0; i < num; i++) {
    const PROC_DATA &proc = unknown10[i];
    if (proc.unknown00 == driver || proc.unknown08 == driver || proc.unknown00 == blade || proc.unknown08 == blade) {
      return false;
    }
  }
  if (BladeArtsManager::get()->IsRegister(driver) || BladeArtsManager::get()->IsRegister(blade) || SpAttackManager::get()->IsRegister(driver) || SpAttackManager::get()->IsRegister(blade)) {
    return false;
  }
  if (unknown470 >= 10) {
    return false;
  }
  PROC_DATA &proc = unknown10[unknown470];
  proc.unknown00 = driver;
  proc.unknown08 = blade;
  proc.unknown40 = 0;
  proc.unknown44 = bladeCharacter->SatisfyEnhanceCondition(336, 0, 0.0f, nullptr, true);
  proc.unknown48 = index;
  proc.unknown4c = bladeCharacter->unknowncc8;
  proc.unknown50 = 0;
  proc.unknown54 = unknown474;
  proc.unknown58 = 0.0f;
  proc.unknown5c = type;
  proc.unknown5e = isCheckChain && !ChainAttackManager::get()->IsProc(true);
  proc.unknown63 = isHomuri ? CANCEL_STATE_DISABLE : CANCEL_STATE_ENABLE;
  proc.unknown60 = false;
  proc.unknown61 = false;
  switch (type) {
  case 0:
  case 6:
    proc.unknown5d = RECEIVE_TYPE_BLADE_CHANGE;
    break;
  case 1:
    proc.unknown5d = RECEIVE_TYPE_HOMURA_CHANGE;
    break;
  case 2:
  case 5:
    proc.unknown5d = RECEIVE_TYPE_NONE;
    break;
  case 3:
  case 4:
    proc.unknown5d = RECEIVE_TYPE_HOMURA_CHANGE;
    break;
  default:
    return false;
  }
  unknown474 = unknown474 == -1 ? 1 : unknown474 + 1;
  unknown470++;
  if (isHomuri) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(driver);
    if (character != nullptr) {
      character->EndBladeTimer(static_cast<BattleCharacter::BLADE_TIMER_MODE>(3));
    }
    BattleGlobal::get()->unknown65e1_3 = false;
  }
  return true;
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
