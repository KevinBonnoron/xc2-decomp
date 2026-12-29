#include "battle/sp_attack_manager.h"

#include <stdlib.h>
#include <string.h>

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/talk_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "fw/fw_camera.h"
#include "fw/fw_update_info.h"
#include "gf/camera/gimmick/gf_camera_gimmick.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/game/gf_game_arts_movie.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_trinity_attack.h"
#include "gf/game/gf_game_voice.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/object/gf_weapon.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_fade.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/rtti.h"

namespace gf {
enum OPTMNT : u32;
} // namespace gf

namespace btl {

constexpr int SP_ATTACK_SLOT = 15;
constexpr int KIZUNA_STAGE_MAX = 6;

static void unknown001(gf::GF_OBJ_HANDLE *handle) { // Inferred role: clear camera fade disable; original function name unknown.
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character != nullptr) {
    character->unknownf83 &= 0xfb;
  }
}

static bool unknown002(gf::GAME_VOICE_HANDLE *voice) { // Inferred role: whether the voice is still to finish; original function name unknown.
  if (voice == nullptr) {
    return false;
  }
  int result = gf::GfGameVoice::getResult(voice);
  return result != gf::CV_RESULT_UNKNOWN_3 && result != gf::CV_RESULT_UNKNOWN_6;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose
// existence only the match proves; rename if a sibling build gives a symbol.
// Whether a voice line has to wait for the lines still playing. User: VoiceProc (0x7100087a90).
// Written in place the loop differs in 3 blocks; with a result flag it has 271 instructions against 242.
static bool isWaitingVoice(const SpAttackManager::PROC_DATA &data, u8 talker, s16 motionFrame) {
  if (talker != 0) {
    gf::GAME_VOICE_HANDLE *voice0 = data.unknown28[0];
    gf::GAME_VOICE_HANDLE *voice1 = talker == 1 ? data.unknown28[2] : data.unknown28[1];
    int waitNo = 1 - motionFrame;
    if (unknown002(voice0) && (data.unknown5c_0 || data.unknown54.unknown58 <= waitNo)) {
      return true;
    }
    if (unknown002(voice1) && (data.unknown5c_0 || data.unknown54.unknown58 <= waitNo)) {
      return true;
    }
  } else {
    gf::GAME_VOICE_HANDLE *voice0 = data.unknown28[1];
    gf::GAME_VOICE_HANDLE *voice1 = data.unknown28[2];
    int waitNo = 1 - motionFrame;
    if (unknown002(voice0) && (data.unknown5c_0 || data.unknown54.unknown59 <= waitNo)) {
      return true;
    }
    if (unknown002(voice1) && (data.unknown5c_0 || data.unknown54.unknown59 <= waitNo)) {
      return true;
    }
  }
  return false;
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
  unknown10 = gf::unknown020;
  unknown18 = gf::unknown020;
  unknown20 = gf::unknown020;
  unknown50 = 0;
  unknown40 = 0;
  unknown44 = 0;
  unknown48 = 0;
  unknown4a = 0;
  unknown4c = 0;
  unknown5c_0 = 0;
  unknown5c_1 = 0;
  unknown5c_2 = 0;
  unknown5c_4 = 0;
  unknown5c_5 = 0;
  unknown5c_6 = 0;
  for (int i = 0; i < 3; i++) {
    unknown28[i] = nullptr;
  }
  unknown54 = {};
  unknown51 = -1;
  unknown52 = 0;
  unknown53 = 0;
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

SpAttackManager::SpAttackManager() {
  unknown208 = 0;
  unknown20c = 0.0f;
  unknown10 = gf::unknown020;
  unknown18 = gf::unknown020;
  unknown20 = gf::unknown020;
}

SpAttackManager::~SpAttackManager() {}

void SpAttackManager::Create() {
  SpAttackManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SpAttackManager();
  manager->Initialize();
}

void SpAttackManager::Initialize() {
  for (int i = 0; i < 5; i++) {
    unknown28[i].Reset();
  }
  unknown208 = 0;
}

void SpAttackManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void SpAttackManager::Finalize() {}

void SpAttackManager::NotifyMapChange() {
  for (int i = 0; i < 5; i++) {
    unknown28[i].Reset();
  }
  unknown208 = 0;
}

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

void SpAttackManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  bool isNoCamera = BattleGlobal::get()->unknown5af0.unknown5b00.get() == nullptr;
  if (!isNoCamera && unknown08.get() != nullptr) {
    DeleteCamera(false);
  }
  int num = unknown208;
  for (int i = 0; i < num; i++) {
    PROC_DATA &data = unknown28[i];
    if (!isNoCamera && data.unknown5c_1) {
      data.unknown5c_1 = false;
    }
    bool isEnd = data.unknown5c_0 ? MirrorCopyProc(data) : SeparatelyProc(data);
    VoiceProc(data, false);
    SlowProc(data, isEnd);
    if (isEnd) {
      data.Reset();
      data = unknown28[--num];
      unknown208--;
      i--;
    } else if (data.unknown5c_2) {
      BattleGlobal::get()->UpdateAttackData(data.unknown44);
    }
  }

  mm::mtl::IntrusivePtr<fw::Camera> spCamera = unknown08;
  if (spCamera.get() != nullptr) {
    gf::GimmickCamera *gimmick = mm::mtl::dynamicCast<gf::GimmickCamera>(spCamera.get());
    if (gimmick->isPlayEnd()) {
      DeleteCamera(true);
    } else if (!gimmick->unknown100f9) {
      unknown20c += updateInfo.unknown00;
      if (unknown20c >= 1.0f) {
        DeleteCamera(true);
      }
    }
  }
}

bool SpAttackManager::MirrorCopyProc(PROC_DATA &data) {
  if (data.unknown40 == 0) {
    return true;
  }
  if (!MovieProc(data)) {
    return false;
  }

  gf::GF_OBJ_HANDLE *driverHandle = data.unknown10;
  gf::GfObj *driverObj = gf::GfObjUtil::getObj(driverHandle);
  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
  if (data.unknown40 <= 5 &&
      (driverObj == nullptr || driver == nullptr || !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0) || (driver->IsPlayer() && ChainAttackManager::get()->IsStartWait()))) {
    data.unknown40 = 6;
  }
  gf::GF_OBJ_HANDLE *bladeHandle = data.unknown18;
  gf::GfObj *bladeObj = gf::GfObjUtil::getObj(bladeHandle);
  BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
  if (data.unknown40 <= 5 && (bladeObj == nullptr || blade == nullptr || !blade->IsBattle() || blade->unknownf8e_4)) {
    data.unknown40 = 6;
  }

  gf::GF_OBJ_HANDLE *thirdHandle = data.unknown08 != nullptr && data.unknown08->getState() == 2 ? data.unknown08->getBlade() : gf::unknown020;
  BattleCharacter *third = CharacterManager::get()->GetCharacterConst(thirdHandle);
  if (third != nullptr) {
    if (!third->IsBattle()) {
      gf::GfObj *object = gf::GfObjUtil::getObj(thirdHandle);
      gf::MsgPcBattleStart message(1);
      object->sendMessage(object, message);
    }
    if (!data.unknown5c_6) {
      gf::GfObjAcc acc(thirdHandle);
      f32 alpha = acc.getAlphaNormal();
      f32 volume = Misc::GetVolumeFadeAlphaRate(thirdHandle);
      if (alpha > 0.0f && volume > 0.0f) {
        data.unknown5c_6 = true;
      }
    }

    gf::GfWeapon *weapon = data.unknown08->getWeapon();
    if (weapon != nullptr) {
      const CharacterParameter *parameter = third->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        f32 rate = 0.0f;
        if (third->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK && third->unknown107e != 0) {
          rate = third->unknownf2c[0];
        }
        int attribute = parameter->GetAttribute();
        for (int hand = 0; hand < 2; hand++) {
          gf::GF_OBJ_HANDLE *handle = weapon->unknown001(hand);
          if (handle != gf::unknown020 && Misc::GetVolumeFadeAlphaRate(handle) != rate) {
            Misc::SetVolumeFadeRate(handle, rate, attribute, -1);
          }
        }
      }
    }
  }

  bool isEnd = false;
  int step = data.unknown40;
  switch (step) {
  case 1:
    driver->unknownf82 |= 8;
    blade->unknownf82 |= 8;
    if (data.unknown08 != nullptr) {
      data.unknown08->startAttack();
      data.unknown5c_6 = false;
    }
  case 2: {
    if (data.unknown08 != nullptr) {
      data.unknown5c_6 = false;
      if (third == nullptr) {
        step = 2;
        break;
      }
      third->unknownf82 |= 8;
      if (!(third->unknown107c == BattleCharacter::ACTION_ID_IDLE || third->unknown107c == BattleCharacter::ACTION_ID_MOVE || third->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_5 ||
            third->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_11 || third->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_12)) {
        step = 2;
        break;
      }
    }
    if (!(driver->unknown107c == BattleCharacter::ACTION_ID_IDLE || driver->unknown107c == BattleCharacter::ACTION_ID_MOVE || driver->unknown107c == BattleCharacter::ACTION_ID_ATTACK ||
          driver->unknown107c == BattleCharacter::ACTION_ID_ARTS) ||
        !(blade->unknown107c == BattleCharacter::ACTION_ID_IDLE || blade->unknown107c == BattleCharacter::ACTION_ID_MOVE || blade->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_5 ||
          blade->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_11 || blade->unknown107c == BattleCharacter::ACTION_ID_UNKNOWN_12)) {
      step = 2;
      break;
    }
    int frame = data.unknown44;
    driver->SetAction(BattleCharacter::ACTION_ID_SP_ATTACK, false, true, frame, 0.0f);
    blade->SetAction(BattleCharacter::ACTION_ID_SP_ATTACK, false, true, frame, 0.0f);
    if (third != nullptr) {
      third->SetAction(BattleCharacter::ACTION_ID_SP_ATTACK, false, true, frame, 0.0f);
    }
    step = 3;
    break;
  }
  case 4: {
    bool isProgress = driver->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, true) && blade->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, true) &&
                      (third != nullptr ? third->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, true) : true);
    u8 &count = data.unknown54.unknown5b;
    if (isProgress) {
      count = 0;
      driver->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, false);
      blade->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, false);
      if (third != nullptr) {
        third->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 1, false);
      }
      if (data.unknown5c_1) {
        DeleteCamera(false);
        ARTS_DATA arts;
        DataManager::get()->GetArtsData(ARTS_DATA::DATA_TYPE_BLADE_SPECIAL, data.unknown4a, arts);
        if (arts.unknownb8_3.unknown00[0] != nullptr) {
          mm::mtl::IntrusivePtr<fw::Camera> spCamera = gf::GimmickCamera::create(arts.unknownb8_3.unknown00[0], driverHandle);
          if (spCamera.get() != nullptr) {
            BattleGlobal::get()->DeleteUniteComboDirection();
            unknown08 = spCamera;
            unknown20c = 0.0f;
            // Ruling 8: with gf::GimmickCamera::unknown001 here MirrorCopyProc gives 531 instructions against 530.
            fw::CameraManager::get()->unknown20[0].push(spCamera, 0.0f);
            gf::GimmickCamera *gimmick = spCamera.get() != nullptr ? mm::mtl::dynamicCast<gf::GimmickCamera>(spCamera.get()) : nullptr;
            gimmick->setCollision(true);
            gimmick->play();
            unknown210 = arts.unknownb8_3.unknown1b_0;
            driver->unknownf83 |= 4;
            unknown10 = driverHandle;
            blade->unknownf83 |= 4;
            unknown18 = bladeHandle;
            if (third != nullptr) {
              third->unknownf83 |= 4;
              unknown20 = thirdHandle;
            }
          }
        }
      }
      step = 5;
    } else {
      step = ++count > 14 ? 6 : 4;
    }
    break;
  }
  case 5:
    if (third != nullptr) {
      if (!data.unknown5c_6 || third->unknownf2c[0] > 0.0f) {
        step = 5;
        break;
      }
      data.unknown08->endAttack();
    }
    if (driver->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK || blade->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
      step = 5;
      break;
    }
  case 6:
    if (driver != nullptr) {
      if (driver->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
        driver->SetAction(BattleCharacter::ACTION_ID_IDLE, false, true, 0, 0.0f);
      }
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(6), 1.0f, 1.0f / 6.0f, false);
    }
    if (blade != nullptr) {
      if (blade->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
        blade->SetAction(BattleCharacter::ACTION_ID_IDLE, false, true, 0, 0.0f);
      }
      blade->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(6), 1.0f, 1.0f / 6.0f, false);
    }
    if (driver != nullptr) {
      driver->unknownf82 &= ~8;
    }
    if (blade != nullptr) {
      blade->unknownf82 &= ~8;
    }
    isEnd = true;
    if (data.unknown5c_1) {
      DeleteCamera(true);
    }
    step = 6;
    break;
  }
  data.unknown40 = step;

  return isEnd;
}

bool SpAttackManager::SeparatelyProc(PROC_DATA &data) {
  if (data.unknown40 == 0) {
    return true;
  }
  if (!MovieProc(data)) {
    return false;
  }

  gf::GF_OBJ_HANDLE *driverHandle = data.unknown10;
  gf::GfObj *driverObj = gf::GfObjUtil::getObj(driverHandle);
  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(driverHandle);
  if (data.unknown40 <= 8 &&
      (driverObj == nullptr || driver == nullptr || !driver->IsBattle() || driver->unknownf8e_4 || driver->IsDead(0) || (driver->IsPlayer() && ChainAttackManager::get()->IsStartWait()))) {
    data.unknown40 = 9;
  }
  gf::GF_OBJ_HANDLE *bladeHandle = data.unknown18;
  gf::GfObj *bladeObj = gf::GfObjUtil::getObj(bladeHandle);
  BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle);
  if (data.unknown40 <= 8 && (bladeObj == nullptr || blade == nullptr || !blade->IsBattle() || blade->unknownf8e_4)) {
    data.unknown40 = 9;
  }

  bool isEnd = false;
  int camera = -1;
  int step = data.unknown40;
  switch (step) {
  case 1:
    driver->unknownf82 |= 8;
    blade->unknownf82 |= 8;
  case 2:
    if (((1 << driver->unknown107c) & ((1 << BattleCharacter::ACTION_ID_IDLE) | (1 << BattleCharacter::ACTION_ID_MOVE) | (1 << BattleCharacter::ACTION_ID_ATTACK) |
                                       (1 << BattleCharacter::ACTION_ID_ARTS) | (1 << BattleCharacter::ACTION_ID_BLADE_CHANGE))) != 0) {
      driver->SetAction(BattleCharacter::ACTION_ID_SP_ATTACK, false, true, data.unknown44, 0.0f);
      camera = 0;
    } else {
      step = 2;
      break;
    }
  case 3:
    if (((1 << blade->unknown107c) & ((1 << BattleCharacter::ACTION_ID_IDLE) | (1 << BattleCharacter::ACTION_ID_MOVE) | (1 << BattleCharacter::ACTION_ID_UNKNOWN_5) |
                                      (1 << BattleCharacter::ACTION_ID_UNKNOWN_11) | (1 << BattleCharacter::ACTION_ID_UNKNOWN_12))) != 0) {
      blade->SetAction(BattleCharacter::ACTION_ID_SP_ATTACK, false, true, data.unknown44, 0.0f);
      step = 4;
    } else {
      step = 3;
    }
    break;
  case 5:
    if (blade->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 2, false)) {
      data.unknown54.unknown5b = 0;
      step = 6;
      camera = 1;
    } else {
      step = ++data.unknown54.unknown5b > 14 ? 9 : 5;
    }
    break;
  case 7:
    if (driver->ProgressActionState(BattleCharacter::ACTION_ID_SP_ATTACK, 3, false)) {
      data.unknown54.unknown5b = 0;
      step = 8;
      camera = 2;
    } else {
      step = ++data.unknown54.unknown5b > 14 ? 9 : 7;
    }
    break;
  case 8:
    if (driver->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK || blade->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
      step = 8;
      break;
    }
  case 9:
    if (driver != nullptr) {
      if (driver->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
        driver->SetAction(BattleCharacter::ACTION_ID_IDLE, false, true, 0, 0.0f);
      }
      gf::SCOM_EXEC_MOUNT::create(driver->unknown118, static_cast<gf::OPTMNT>(1));
      driver->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(15), 1.0f, 1.0f / 6.0f, false);
    }
    if (blade != nullptr && blade->unknown107c == BattleCharacter::ACTION_ID_SP_ATTACK) {
      blade->SetAction(BattleCharacter::ACTION_ID_IDLE, false, true, 0, 0.0f);
    }
    if (driver != nullptr) {
      driver->unknownf82 &= ~8;
    }
    if (blade != nullptr) {
      blade->unknownf82 &= ~8;
    }
    isEnd = true;
    if (data.unknown5c_1) {
      DeleteCamera(true);
    }
    step = 9;
    break;
  }
  data.unknown40 = step;

  if (camera >= 0 && data.unknown5c_1) {
    BattleGlobal::get()->DeleteUniteComboDirection();
    DeleteCamera(false);
    int artsId = camera == 1 ? data.unknown4a : data.unknown48;
    ARTS_DATA arts;
    DataManager::get()->GetArtsData(ARTS_DATA::DATA_TYPE_BLADE_SPECIAL, artsId, arts);
    if (arts.unknownb8_3.unknown00[camera] != nullptr) {
      gf::GF_OBJ_HANDLE *handle = (camera & 1) != 0 ? bladeHandle : driverHandle;
      mm::mtl::IntrusivePtr<fw::Camera> spCamera = gf::GimmickCamera::create(arts.unknownb8_3.unknown00[camera], handle);
      if (spCamera.get() != nullptr) {
        unknown08 = spCamera;
        gf::GimmickCamera::unknown001(spCamera);
        unknown210 = arts.unknownb8_3.unknown1b_0;
        BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
        if (character != nullptr) {
          character->unknownf83 |= 4;
          unknown10 = handle;
        }
      }
    }
  }

  return isEnd;
}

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
        direction = arts.unknownb8_3.unknown22_6;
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether the animation of the blade has reached the start of the movie. User: SpAttackManager::MovieProc (0x710008809c). Tried without it: the same tests in the case, as
// separate ifs with break, nested ifs and one combined condition, 12 forms (169 to 178 instructions against 174).
static bool isMovieTiming(const SpAttackManager::PROC_DATA &data) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(data.unknown18);
  if (character == nullptr) {
    return false;
  }
  if (character->unknowncb4 < data.unknown51) {
    return false;
  }
  if (character->unknowncb4 == data.unknown51) {
    f32 frame = data.unknown52 - 6;
    if (character->GetAnimationFrame() < frame) {
      return false;
    }
  }
  return true;
}

bool SpAttackManager::MovieProc(PROC_DATA &data) {
  int step = data.unknown53;
  bool isEnd = false;
  switch (step) {
  default:
    isEnd = true;
    break;
  case MOVIE_STEP_WAIT_ANIMATION:
    if (isMovieTiming(data)) {
      gf::SCOM_FADE::create(2, 6, mm::Col4::black);
      step = MOVIE_STEP_CREATE;
    } else {
      isEnd = true;
    }
    break;
  case MOVIE_STEP_CREATE:
    if (!gf::GfGameManager::isFading(-1)) {
      gf::GfArtsMovie *movie = gf::GfArtsMovie::createSiren();
      if (movie == nullptr) {
        return true;
      }
      data.unknown00 = movie;
      mm::mtl::IntrusivePtr<fw::Camera> camera = unknown08;
      if (camera.get() != nullptr) {
        mm::mtl::dynamicCast<gf::GimmickCamera>(camera.get())->setPause(true);
      }
      gf::GfMenuManager::setDispAll(false);
      step = MOVIE_STEP_LOAD;
    }
    break;
  case MOVIE_STEP_LOAD:
    if (data.unknown00->getState() == 2) {
      gf::SCOM_FADE::create(2, 5, mm::Col4(mm::Col3::black.r, mm::Col3::black.g, mm::Col3::black.b, 0.0f));
      step = MOVIE_STEP_PLAY;
    }
    break;
  case MOVIE_STEP_PLAY:
    if (data.unknown00->getState() == 3) {
      gf::GfArtsMovie::destroy();
      data.unknown00 = nullptr;
      mm::mtl::IntrusivePtr<fw::Camera> camera = unknown08;
      if (camera.get() != nullptr) {
        mm::mtl::dynamicCast<gf::GimmickCamera>(camera.get())->setPause(false);
      }
      gf::GfMenuManager::setDispAll(true);
      isEnd = true;
      step = MOVIE_STEP_END;
    }
    break;
  }
  data.unknown53 = step;
  return isEnd;
}

void SpAttackManager::VoiceProc(PROC_DATA &data, bool) {
  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(data.unknown10);
  if (driver == nullptr) {
    return;
  }
  BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(data.unknown18);
  if (blade == nullptr) {
    return;
  }
  BattleCharacter *third = nullptr;
  if (data.unknown08 != nullptr && data.unknown08->getState() == 2) {
    gf::GF_OBJ_HANDLE *handle = data.unknown08->getBlade();
    third = CharacterManager::get()->GetCharacterConst(handle);
    if (third == nullptr) {
      return;
    }
  }

  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_BL_SP_VO);
  mm::mtl::FixStr<32> column;
  // The game reads it before any store when talker is above 2.
  BattleCharacter *speaker;
  for (int i = 0; i < 2; i++) {
    int direction;
    int no;
    int artsNo;
    int motion;
    f32 frame;
    if (i == 0) {
      direction = data.unknown54.unknown54;
      no = data.unknown54.unknown58;
      artsNo = driver->unknownf7c;
      motion = driver->unknowncb4;
      frame = driver->GetAnimationFrame();
    } else {
      if (data.unknown5c_0) {
        return;
      }
      direction = data.unknown54.unknown56;
      no = data.unknown54.unknown59;
      artsNo = blade->unknownf7c;
      motion = blade->unknowncb4;
      frame = blade->GetAnimationFrame();
    }

    while (no < 9 && artsNo == 14 && direction != 0) {
      u8 motionNum = Bdat::getValCheck(bdat, column.format("MotionNum%d", no).c_str(), direction, 1);
      if (motion < motionNum) {
        break;
      }
      u8 talker = Bdat::getValCheck(bdat, column.format("Talker%d", no).c_str(), direction, 1);
      s16 motionFrame = Bdat::getValCheck(bdat, column.format("Motionf%d", no).c_str(), direction, 5);
      if (motionFrame < 0) {
        if (isWaitingVoice(data, talker, motionFrame)) {
          break;
        }
      } else {
        if (!(motion > motionNum || (motion == motionNum && frame >= motionFrame))) {
          break;
        }
      }

      u16 voice = Bdat::getValCheck(bdat, column.format("VoiceNum%d", no).c_str(), direction, 2);
      if (voice != 0) {
        switch (talker) {
        case 0:
          speaker = driver;
          break;
        case 1:
          speaker = blade;
          break;
        case 2:
          speaker = third;
          break;
        }
        gf::GAME_VOICE_HANDLE *handle = TalkManager::get()->PlayVoice(speaker->unknownf7d, column.format("%s40%04d", speaker->unknownc58.c_str(), voice).c_str());
        switch (talker) {
        case 0:
          data.unknown28[0] = handle;
          break;
        case 1:
          data.unknown28[1] = handle;
          break;
        case 2:
          data.unknown28[2] = handle;
          break;
        }
        no++;
      } else {
        no = 9;
      }

      if (i != 0) {
        data.unknown54.unknown59 = no;
      } else {
        data.unknown54.unknown58 = no;
      }
    }
  }
}

bool SpAttackManager::RegisterSpAttack(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade, gf::GF_OBJ_HANDLE *target, bool isReturn, bool) {
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return false;
  }
  if (driver == gf::unknown020 || blade == gf::unknown020 || target == gf::unknown020) {
    return false;
  }
  if (IsRegister(driver) || IsRegister(blade)) {
    return false;
  }

  if (gf::GfObjUtil::getObj(driver) == nullptr) {
    return false;
  }
  BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
  if (driverCharacter == nullptr || !driverCharacter->IsBattle() || driverCharacter->unknownf8e_4) {
    return false;
  }
  if (gf::GfObjUtil::getObj(blade) == nullptr) {
    return false;
  }
  BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
  if (bladeCharacter == nullptr || !bladeCharacter->IsBattle() || bladeCharacter->unknownf8e_4) {
    return false;
  }

  bool isTrinity = false;
  int slot = SP_ATTACK_SLOT;
  if (isReturn && driverCharacter->IsPlayer() && driverCharacter->unknowncc8 == 1 && Utility::IsSatisfyCondition(11) && !ChainAttackManager::get()->IsProc(true)) {
    int bladeId = bladeCharacter->unknowncc8;
    int pairId = bladeId == gf::BLADE_HOMURA ? gf::BLADE_UNKNOWN_1011 : bladeId == gf::BLADE_UNKNOWN_1011 ? gf::BLADE_HOMURA : 0;
    if (pairId != 0) {
      const GROUP_DATA *group = driverCharacter->GetGroupDataConst();
      if (group != nullptr) {
        for (int i = 0; i < 5; i++) {
          const GROUP_BLADE_DATA *bladeData = &group->GetBladeDataConst(i);
          if (bladeData->unknown28_3 && bladeData->unknown24 == pairId) {
            if (bladeData->GetKizunaStage(nullptr) == KIZUNA_STAGE_MAX) {
              isTrinity = true;
              slot = bladeId == gf::BLADE_HOMURA ? 14 : 13;
            }
            break;
          }
        }
      }
    }
  }

  const ARTS_SLOT_DATA &driverSlot = driverCharacter->GetArtsSlotData(slot, false, -1);
  int driverArtsId = driverSlot.unknown00_0;
  if (driverArtsId == 0) {
    return false;
  }
  u16 driverVoice;
  int lastHit;
  {
    ARTS_DATA arts;
    driverSlot.GetArtsData(arts);
    driverVoice = arts.unknown0e_2;
    lastHit = arts.unknown18_3;
  }
  const ARTS_SLOT_DATA &bladeSlot = bladeCharacter->GetArtsSlotData(slot, false, -1);
  int bladeArtsId = bladeSlot.unknown00_0;
  if (bladeArtsId == 0) {
    return false;
  }
  u16 bladeVoice;
  {
    ARTS_DATA arts;
    bladeSlot.GetArtsData(arts);
    bladeVoice = arts.unknown0e_2;
  }

  bool isCamera = false;
  if (driverCharacter->IsControlCharacter()) {
    const CharacterParameter *parameter = driverCharacter->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      isCamera = DataManager::get()->isFreeOfPermit(parameter->unknown1c);
    }
  }
  bool isLast = lastHit > 7 || isReturn;

  if (gf::GfObjUtil::getObj(blade) == nullptr) {
    return false;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(blade);
  if (character == nullptr || !character->IsBattle()) {
    return false;
  }
  {
    gf::GfObjAcc acc(blade);
    if (gf::GfDataBlade::isDummyBlade(acc.getBdatId())) {
      return false;
    }
  }
  if (BladeArtsManager::get()->IsRegister(driver) || BladeArtsManager::get()->IsRegister(blade)) {
    return false;
  }
  if ((BladeChangeManager::get()->IsRegister(driver) || BladeChangeManager::get()->IsRegister(blade)) && !driverCharacter->unknown11e3_1) {
    return false;
  }

  int num = unknown208;
  if (num >= 5) {
    return false;
  }
  PROC_DATA &data = unknown28[num];
  data.unknown10 = driver;
  data.unknown18 = blade;
  data.unknown20 = target;
  data.unknown40 = 1;
  data.unknown44 = BattleGlobal::get()->CreateAttackData(target);
  data.unknown4c = 0;
  data.unknown50 = 0;
  data.unknown48 = driverArtsId;
  data.unknown4a = bladeArtsId;
  data.unknown54.unknown5a = slot;
  data.unknown54.unknown5b = 0;
  data.unknown5c_0 = isReturn;
  data.unknown5c_1 = isCamera;
  data.unknown5c_2 = true;
  data.unknown5c_3 = isLast;
  data.unknown28[0] = nullptr;
  data.unknown28[1] = nullptr;
  data.unknown54.unknown54 = driverVoice;
  data.unknown54.unknown56 = bladeVoice;
  data.unknown54.unknown58 = 1;
  data.unknown54.unknown59 = 1;
  if (isCamera && character->unknowncc8 == 1003) {
    data.unknown51 = BtlSystemBalanceAccess::get()->unknown5f;
    data.unknown52 = BtlSystemBalanceAccess::get()->unknown60;
    data.unknown53 = MOVIE_STEP_WAIT_ANIMATION;
  }
  if (isTrinity) {
    data.unknown08 = gf::GfTrinityAttack::create();
  }
  unknown208++;
  return true;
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
    return SP_ATTACK_SLOT;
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
