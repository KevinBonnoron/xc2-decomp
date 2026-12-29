#include "battle/battle_global.h"

#include <float.h>
#include <math.h>

#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "battle/data_manager_battle.h"
#include "battle/misc_battle.h"
#include "battle/shake_camera_manager.h"
#include "battle/sp_attack_manager.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/dynamics/dynamics_updater.h"
#include "framework/effect/effect_manager.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_update_info.h"
#include "gf/camera/fusion_combo/gf_camera_fusion_combo.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_util.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_slow_attack.h"
#include "gf/game/gf_game_speed.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_dynamics.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/rtti.h"

namespace fw {
enum SoundCategory : int;
}

namespace btl {

constexpr int ELEMENTAL_COMBO_NUM = 50;
constexpr int MAP_DRIVER_REV_NUM = 9;
constexpr int ATTACK_ATTRIBUTE_NONE = 9;

static const int unknown001[8] = {1, 4, 5, 6, 7, 8, 13, 14}; // Inferred role: sound categories silenced by a jingle; original name unknown.
static const u8 unknown002[3] = {25, 50, 100};               // Inferred role: chain count thresholds; original name unknown.

constexpr f32 DAMAGE_RATE_SCALE = 65536.0f;
constexpr u32 SE_COMMON_ERROR = 2;

BattleGlobal::BattleGlobal()
    : unknown08(gf::unknown020), unknown10(gf::unknown020), unknown5e0(nullptr), unknown6b8(0.0f), unknown860(1), unknown864(1), unknown868(0.0f), unknown86c(0.0f), unknown870(1), unknown5ae4(0),
      unknown5b28(gf::unknown020), unknown5b30(gf::unknown020), unknown5b40(0), unknown5b44(0.0f), unknown5b48(0.0f), unknown5b4c(0.0f), unknown5b50(-1), unknown5b52(0), unknown5b54(0),
      unknown5b56(0), unknown5b58_0(0), unknown5b58_5(0), unknown5b58_10(0), unknown5b5a(0), unknown5b5b(0), unknown5b5c(0), unknown5b5d(0), unknown5b5e(0), unknown5b5f(false), unknown5b60(0.0f),
      unknown5b64(0.0f), unknown5b68(-1.0f), unknown5b6c(-1.0f), unknown5b70(-1.0f), unknown5b74(0.0f), unknown5b78(-1), unknown5b7c(0.0f), unknown5b80(0.0f), unknown5b84(0.0f), unknown5b88(0),
      unknown5b8c(0), unknown5b8e(0), unknown65d0(0), unknown65d2(0), unknown65d4(0xff), unknown65d5(0), unknown65d9(0), unknown65da(0), unknown65db(-1), unknown65dc(-1), unknown65dd(0) {
  // The mask at 0x7100004d44 leaves bit 9 (unknown65df_1) untouched.
  unknown65de_0 = false;
  unknown65de_1 = false;
  unknown65de_2 = false;
  unknown65de_3 = false;
  unknown65de_4 = false;
  unknown65de_5 = false;
  unknown65de_6 = false;
  unknown65de_7 = false;
  unknown65df_0 = false;
  unknown65de_10 = false;
  unknown65df_3 = false;
  unknown65df_4 = false;
  unknown65df_5 = false;
  unknown65df_6 = false;
  unknown65df_7 = false;
  unknown65e0_0 = false;
  unknown65e0_1 = false;
  unknown65e0_2 = false;
  unknown65e0_3 = false;
  unknown65e0_4 = false;
  unknown65e0_5 = false;
  unknown65e0_6 = false;
  unknown65e0_7 = false;
  unknown65e1_0 = false;
  unknown65e1_1 = false;
  unknown65e1_2 = false;
  unknown65e1_3 = false;
  unknown65e1_4 = false;
  unknown65e1_5 = false;
  unknown65e1_6 = false;
  unknown65e1_7 = false;
  unknown65e2_0 = false;
  unknown65e2_1 = false;
  unknown65e2_2 = false;
  unknown65e2_3 = false;
  __builtin_memset(unknown18, 0, sizeof(unknown18));
  __builtin_memset(unknown5b90, 0, sizeof(unknown5b90));
  __builtin_memset(unknown65b0, 0, sizeof(unknown65b0));
  unknown65d6[0] = 0;
  unknown65d6[1] = 0;
  unknown65d6[2] = 0;
}
BattleGlobal::~BattleGlobal() {}

void BattleGlobal::Create() {
  // __LINE__ must be 265 as in the original file: its value changes the instruction order.
#line 265
  BattleGlobal *global = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) BattleGlobal();
  global->Initialize();
}

void BattleGlobal::Initialize() {
  unknown6b8 = 0.0f;
  unknown6c0.clear();
  unknown858 = 1.0f;
  unknown85c = 1.0f;
  // __LINE__ must be 297 as in the original file: it is an argument of operator new.
#line 297
  unknown5e0 = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ShakeCameraManager();
  InitializeDebuffFlag();
  InitializeNormalAttackArtsID();
  InitializeElementalComboFlowData();
  InitializeConditionParameter();
}

void BattleGlobal::Destroy() {
  BattleGlobal *global = get();
  global->Finalize();
  if (global != nullptr) {
    delete global;
  }
}

void BattleGlobal::Finalize() {
  if (unknown5e0 != nullptr) {
    delete unknown5e0;
    unknown5e0 = nullptr;
  }
}

void BattleGlobal::AddChainCount(bool isControl) {
  unknown004 &chain = unknown5ae8;
  chain.unknown5ae8++;
  if (!isControl) {
    return;
  }
  if (chain.unknown5aec > 2) {
    return;
  }
  if (chain.unknown5ae8 < unknown002[chain.unknown5aec]) {
    return;
  }
  int next = chain.unknown5aec + 1;
  if (static_cast<u32>(chain.unknown5aec) <= 2) {
    int narrationId = chain.unknown5aec + 5;
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_4, narrationId, 0);
  }
  chain.unknown5aec = next;
}

int BattleGlobal::GetNormalAttackArtsID(int type, int weapon, int index) const {
  u16 arts = unknown5b90[type][weapon][index];
  if (arts == 0) {
    arts = unknown5b90[0][weapon][index];
  }

  return arts;
}

const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA *BattleGlobal::GetElementalComboFlowData(int combo) const { return &unknown56a0[combo >= 0 && combo < ELEMENTAL_COMBO_NUM ? combo : 0]; }

int BattleGlobal::GetElementalComboEffectFlag(int combo) const { return GetElementalComboEffectFlagByFlow(*GetElementalComboFlowData(combo)); }

int BattleGlobal::GetElementalComboEffectFlagByFlow(const ELEMENTAL_COMBO_FLOW_DATA &flow) const {
  const ELEMENTAL_COMBO_FLOW_DATA *stack[3];
  int flags = 0;
  int depth = 0;
  int attr = 1;
  const ELEMENTAL_COMBO_FLOW_DATA *current = &flow;
  while (true) {
    if (current->unknown01_0 > 2) {
      flags |= 1 << current->unknown01_3;
    } else {
      bool found = false;
      for (; attr <= 8; attr++) {
        u8 next = current->unknown02[attr][0];
        if (next != 0) {
          stack[depth] = current;
          depth++;
          current = GetElementalComboFlowData(next);
          attr = 1;
          found = true;
          break;
        }
      }
      if (found) {
        continue;
      }
    }
    if (--depth < 0) {
      break;
    }
    attr = current->unknown01_3 + 1;
    current = stack[depth];
  }
  return flags;
}

int BattleGlobal::GetElementalComboStage(int combo) const { return GetElementalComboFlowData(combo)->unknown01_0; }

int BattleGlobal::GetFirstStageElementalComboData(int combo) const {
  int first;
  bool isFirstStage;
  do {
    first = combo;
    if (first == 0) {
      break;
    }
    const ELEMENTAL_COMBO_FLOW_DATA *flow = GetElementalComboFlowData(first);
    isFirstStage = flow->unknown01_0 == 1;
    combo = flow->unknown00;
  } while (!isFirstStage);
  return first;
}

void BattleGlobal::InitializeElementalComboFlowData() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_COMBO);
  ELEMENTAL_COMBO_FLOW_DATA *flowPointer = unknown56a0;
  for (int combo = 0; combo < ELEMENTAL_COMBO_NUM; combo++, flowPointer++) {
    ELEMENTAL_COMBO_FLOW_DATA &flow = *flowPointer;
    if (combo == 0) {
      flow.unknown00 = 0;
      flow.unknown01_0 = 0;
      flow.unknown01_3 = 0;
    } else {
      flow.unknown00 = Bdat::getValCheck(bdat, "PreCombo", combo, 1);
      flow.unknown01_0 = Bdat::getValCheck(bdat, "ComboStage", combo, 1);
      flow.unknown01_3 = Bdat::getValCheck(bdat, "Atr", combo, 1);
    }
    for (int next = 0; next < ELEMENTAL_COMBO_NUM; next++) {
      if (next == 0) {
        continue;
      }
      if (static_cast<u8>(Bdat::getValCheck(bdat, "PreCombo", next, 1)) == combo) {
        u8 attribute = Bdat::getValCheck(bdat, "Atr", next, 1);
        flow.unknown02[attribute][0] = next;
        flow.unknown02[attribute][1] = Bdat::getValCheck(bdat, "NeedAtrNum", next, 1);
      }
    }
  }
}

void BattleGlobal::InitializeDebuffFlag() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  u32 flags = 0;
  if (count >= 1) {
    int end = top + count;
    for (int id = top; id < end; id++) {
      if (Bdat::getFlagVal(bdat, "Flag", id, "Buff") == 0) {
        int i = id - top;
        if (i > 0x1f) {
          break;
        }
        flags |= 1u << i;
      }
    }
  }
  unknown5b88 = flags;
}

void BattleGlobal::InitializeNormalAttackArtsID() {
  __builtin_memset(unknown5b90, 0, sizeof(unknown5b90));
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ARTS_DR);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  int end = top + count;
  int size = (end + 6) / 8;
  u8 *bits = static_cast<u8 *>(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0)->allocate(size, 4));
  __builtin_memset(bits, 0, size);
  if (count >= 1) {
    for (int id = top; id < end; id++) {
      if (Bdat::getFlagVal(bdat, "Flag", id, "Normal") == 0) {
        continue;
      }
      if ((bits[id >> 3] & (1 << (id & 7))) != 0) {
        continue;
      }
      u8 driver = static_cast<u8>(Bdat::getValCheck(bdat, "Driver", id, 1));
      u8 weapon = static_cast<u8>(Bdat::getValCheck(bdat, "WpnType", id, 1));
      int current = id;
      int slot = 0;
      while (unknown5b90[driver][weapon][slot] == 0) {
        unknown5b90[driver][weapon][slot] = static_cast<u16>(current);
        bits[current >> 3] |= static_cast<u8>(1 << (current & 7));
        slot++;
        int next = static_cast<u16>(Bdat::getValCheck(bdat, "NextArts", current, 2));
        if (next == 0) {
          break;
        }
        current = next;
      }
    }
  }
  gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0)->deallocate(bits);
}

void BattleGlobal::BattleStartInitialize() {
  unknown65de_0 = true;
  if (unknown65e2_1) {
    DataManager::get()->FluctuatePartyGauge(10003, -1);
    unknown65e2_1 = false;
  }
  unknown5b68 = -1.0f;
  unknown65de_2 = false;
  unknown65df_3 = false;
  unknown65df_4 = false;
  unknown65df_5 = false;
  unknown65df_6 = false;
  unknown65de_10 = CharacterManager::get()->IsExistAlwaysKakusei();
  unknown5ae8.unknown5ae8 = 0;
  unknown5ae8.unknown5aec = 0;
  unknown5b8c = 0;
  unknown5b8e = 0;
  unknown65e1_0 = false;
  unknown65e1_1 = false;
  unknown65e1_6 = false;
  unknown65e1_7 = false;
  unknown868 = 0.0f;
  unknown65d6[1] = 0;
  unknown65d6[2] = 0;
  // The list keeps this call out of line: clang computes the inline cost before unrolling the range-for.
  const BTL_TUTORIAL_COND conditions[] = {static_cast<BTL_TUTORIAL_COND>(0)};
  for (BTL_TUTORIAL_COND condition : conditions) {
    Tutorial(condition, 0, nullptr);
  }
}

bool BattleGlobal::RegisterUniteComboDirection(gf::GF_OBJ_HANDLE *handle, int unite, int combo, int elementalCombo, int id, int damage, int time, int party, int damageNum, int timeNum, int partyNum) {
  if (!BattleGlobal::get()->unknown65de_0 || unknown08 != handle) {
    return false;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(id);
  if (character == nullptr) {
    return false;
  }
  if (unknown65df_0 || unknown5af0.unknown5b00.get() != nullptr) {
    if (unknown5af0.unknown5af0 != handle) {
      return false;
    }
    if (DataManager::get()->unknown132a0 != character->GetGroupIndex()) {
      return false;
    }
  } else if (!character->IsControlCharacterGroup()) {
    return false;
  }
  BattleCharacter *handleCharacter = CharacterManager::get()->GetCharacterConst(handle);
  if (handleCharacter == nullptr || handleCharacter->GetCharacterParameterConst(true) == nullptr) {
    return false;
  }
  DeleteUniteComboDirection();
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_UNITE_COMBO);
  u8 direction = static_cast<u8>(Bdat::getValCheck(bdat, "Direction", unite, 1));
  unknown5b50 = static_cast<s16>(id);
  unknown5b52 = static_cast<u16>(damage);
  unknown5b54 = static_cast<u16>(time);
  unknown5b56 = static_cast<u16>(party);
  unknown5b58_0 = damageNum;
  unknown5b58_5 = timeNum;
  unknown5b58_10 = partyNum;
  unknown5b5c = static_cast<u8>(unite);
  unknown5b5a = static_cast<u8>(combo);
  unknown5b5b = static_cast<u8>(elementalCombo);
  unknown5b5d = direction;
  unknown5b28 = handle;
  return true;
}

void BattleGlobal::StartUniteComboDirection() {
  if (unknown5b5f) {
    return;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5b50);
  if (character == nullptr) {
    DeleteUniteComboDirection();
    return;
  }
  DeleteElementalComboCamera();
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_UCDIRECT);
  u8 direction = unknown5b5d;
  u8 cameraType = static_cast<u8>(Bdat::getValCheck(bdat, "Camera", direction, 1));
  gf::GF_OBJ_HANDLE *cameraHandle = nullptr;
  gf::GF_OBJ_HANDLE *handle = nullptr;
  gf::FusionComboCamera::Mode mode = gf::FusionComboCamera::MODE_UNKNOWN_0;
  bool createCamera = false;
  if (cameraType == 1) {
    cameraHandle = character->unknown118;
    handle = unknown5b28;
    createCamera = true;
  } else if (cameraType == 2) {
    handle = unknown5b28;
    cameraHandle = handle;
    mode = gf::FusionComboCamera::MODE_UNKNOWN_1;
    createCamera = true;
  }
  if (createCamera) {
    mm::mtl::IntrusivePtr<fw::Camera> camera = gf::FusionComboCamera::create(cameraHandle, handle, mode);
    if (camera.get() != nullptr) {
      fw::CameraManager::get()->unknown20[0].push(camera, 0.0f);
      unknown5b38 = camera;
      unknown5b48 = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "Waitf", direction, 1))) * (1.0f / 30.0f);
      BattleCharacter *target = CharacterManager::get()->GetCharacterConst(handle);
      if (target != nullptr) {
        target->unknownf83 |= 1;
        unknown5b30 = handle;
      }
    }
  }
  f32 slow = mm::max(0.01f, static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "Slow", direction, 1))) * 0.01f);
  int slowf = static_cast<u8>(Bdat::getValCheck(bdat, "Slowf", direction, 1));
  s16 time = static_cast<s16>(slowf);
  if (slowf == 0 && unknown5b38.get() == nullptr) {
    slowf = static_cast<u8>(Bdat::getValCheck(bdat, "Waitf", direction, 1));
    time = static_cast<s16>(slowf);
  }
  f32 slowTime = time != 0 ? static_cast<f32>(time) * (1.0f / 30.0f) : -1.0f;
  unknown5b40 = RegisterSlow(slow, slowTime, 0.0f);
  unknown5b5f = true;
}

void BattleGlobal::UpdateUniteComboDirection(const fw::UpdateInfo &updateInfo) {
  if (unknown5b28 == gf::unknown020) {
    return;
  }
  if (unknown5b5f) {
    unknown5b44 += updateInfo.unknown00 * 30.0f;
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_UCDIRECT);
    u8 direction = unknown5b5d;
    f32 times[3];
    times[0] = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "UIStartf", direction, 1)));
    times[1] = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "UIEndf", direction, 1)));
    times[2] = static_cast<f32>(static_cast<u8>(Bdat::getValCheck(bdat, "Voicef", direction, 1)));
    times[1] += times[0];
    for (int stage = 0; stage < 3; stage++) {
      u8 mask = static_cast<u8>(1 << stage);
      if ((mask & unknown5b5e) != 0) {
        continue;
      }
      if (unknown5b44 < times[stage]) {
        continue;
      }
      if (stage == 0) {
        u8 cameraType = static_cast<u8>(Bdat::getValCheck(bdat, "Camera", direction, 1));
        if (!cameraType) {
          BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5b28);
          const CharacterParameter *parameter = character != nullptr ? character->GetCharacterParameterConst(true) : nullptr;
          if (parameter != nullptr) {
            mm::Vec3 position;
            Misc::GetObjectTransform(unknown5b28, position, Misc::TRANS_TYPE_POSITION);
            position.y += parameter->unknown38;
            UIManager::get()->DispUniteComboUI(position, unknown5b5a, unknown5b5b);
          }
        } else {
          UIManager::get()->DispUniteComboUI(unknown5b5a, unknown5b5b, unknown5b52, unknown5b54, unknown5b56, unknown5b58_0, unknown5b58_5, unknown5b58_10);
        }
      } else if (stage == 2) {
        TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_1, unknown5b5b, unknown5b5a);
      }
      unknown5b5e |= mask;
    }
    bool deleteDirection = false;
    if (unknown5b38.get() != nullptr) {
      if (!mm::mtl::dynamicCast<gf::FusionComboCamera>(unknown5b38.get())->isPlayEnd()) {
        return;
      }
      unknown5b48 -= updateInfo.unknown00;
      deleteDirection = unknown5b48 <= 0.0f;
    } else {
      deleteDirection = unknown5b40 == 0 || GetSlowProcDataConst(unknown5b40) == nullptr;
    }
    if (!deleteDirection) {
      return;
    }
  } else {
    if (unknown65df_0 || unknown5af0.unknown5b00.get() != nullptr) {
      return;
    }
    unknown5b4c += updateInfo.unknown04;
    if (unknown5b4c >= 6.0f) {
      StartUniteComboDirection();
    }
    return;
  }
  if (unknown5b5c >= 3) {
    Utility::SomebodyPraise(unknown5b50, false, false);
  }
  DeleteUniteComboDirection();
}

void BattleGlobal::DeleteUniteComboDirection() {
  if (unknown5b38.get() != nullptr) {
    fw::CameraManager::get()->unknown20[0].pop(unknown5b38, 0.0f);
    unknown5b38 = nullptr;
  }
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown5b30);
  if (character != nullptr) {
    character->unknownf83 &= 0xfe;
  }
  if (unknown5b40 != 0) {
    DeleteSlow(unknown5b40);
  }
  unknown5b28 = gf::unknown020;
  unknown5b30 = gf::unknown020;
  unknown5b38 = nullptr;
  unknown5b40 = 0;
  unknown5b44 = 0.0f;
  unknown5b48 = 0.0f;
  unknown5b4c = 0.0f;
  unknown5b50 = -1;
  unknown5b52 = 0;
  unknown5b54 = 0;
  unknown5b56 = 0;
  unknown5b58_0 = 0;
  unknown5b58_5 = 0;
  unknown5b58_10 = 0;
  unknown5b5a = 0;
  unknown5b5b = 0;
  unknown5b5c = 0;
  unknown5b5d = 0;
  unknown5b5e = 0;
  unknown5b5f = 0;
}

void BattleGlobal::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void BattleGlobal::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

bool BattleGlobal::IsSlowProc(u32 slow) const { return GetSlowProcDataConst(slow) != nullptr; }

void BattleGlobal::PostUpdate(const fw::UpdateInfo &updateInfo) { get()->PostUpdateProc(updateInfo); }

void BattleGlobal::PreUpdateProc(const fw::UpdateInfo &updateInfo) {
  unknown5b60 = 0.0f;
  unknown65e2_0 = gf::GfGameManager::isExecTutorial();
  unknown65e2_3 = gf::GfGameManager::isRoom();
  {
    // List 8, entry 0: the same ground-search height and margin as in GfBehaviorEnemyField.
    mm::mtl::IntrusivePtr<fw::ParamList> list = fw::ParamManager::get()->unknown408[8];
    const gf::GfComEnvSensor::unknown001 *param = list->unknown007(0).get<gf::GfComEnvSensor::unknown001>();
    if (param != nullptr) {
      unknown5b74 = -(param->unknown04 - 0.1f);
    } else {
      unknown5b74 = -10.0f;
    }
  }
  if (unknown65df_3 || unknown5b68 >= 0.0f) {
    if (Utility::IsEnableKakusei(-1)) {
      if (unknown5b68 >= 0.0f) {
        unknown5b68 -= updateInfo.unknown04;
        if (unknown5b68 <= 0.0f) {
          unknown5b68 = -1.0f;
          unknown65df_3 = true;
        }
      }
    } else {
      unknown5b68 = -1.0f;
      unknown65df_3 = false;
    }
  }
  if (unknown65df_4) {
    unknown5b64 += updateInfo.unknown04;
  } else {
    unknown5b64 = 0.0f;
  }
  if (unknown65e0_4) {
    unknown5b6c = BtlSystemBalanceAccess::get()->unknownac;
    unknown65e0_5 = true;
  } else {
    bool active = false;
    if (unknown5b6c >= 0.0f) {
      unknown5b6c -= updateInfo.unknown04;
      if (unknown5b6c > 0.0f) {
        active = true;
      } else {
        unknown5b6c = -1.0f;
      }
    }
    unknown65e0_5 = active;
  }
  unknown65da = unknown65d9;
  unknown65d9 = 0;
  CharacterManager *manager = CharacterManager::get();
  unknown65df_1 = gf::GfGameManager::isEnableRoomForHikariLv4() && !manager->IsExistHikariSp();
  if (!unknown65de_10) {
    unknown65de_10 = manager->IsExistAlwaysKakusei();
  }
  if (unknown65de_10) {
    unknown65df_4 = true;
    unknown65df_5 = true;
  }
  if (!unknown65e0_6) {
    if (unknown65de_0 || unknown65da) {
      unknown65e0_6 = true;
      BattleCharacter *character = manager->GetControlCharacter();
      if (character != nullptr) {
        unknown10 = character->unknown120;
      }
    } else {
      BattleCharacter *character = manager->GetControlCharacter();
      if (character != nullptr && character->unknown1106_5) {
        unknown65e0_6 = true;
        unknown10 = character->unknown128;
      }
    }
  } else if (!unknown65de_0 && !manager->IsExistBattlePlayer()) {
    unknown65e0_6 = false;
    unknown10 = gf::unknown020;
  } else {
    if (unknown65da) {
      BattleCharacter *character = manager->GetControlCharacter();
      if (character != nullptr) {
        unknown10 = character->unknown120;
      }
    }
    if (unknown10 != gf::unknown020 && manager->SearchCharacter(unknown10) < 0) {
      unknown10 = gf::unknown020;
    }
  }
  if (BattleGlobal::get()->unknown65e2_0 || ChainAttackManager::get()->IsProc(true)) {
    unknown65e1_6 = false;
  } else if (unknown65de_5) {
    unknown65e1_6 = false;
  } else if (!unknown65e1_6) {
    unknown65e1_6 = unknown65e1_7;
  }
}

void BattleGlobal::UpdateProc(const fw::UpdateInfo &updateInfo) {
  bool isBattle = unknown65de_0;
  UpdateMapRev();
  if (isBattle) {
    u32 money = gf::GfDataUtil::getMoney();
    if (money > unknown5b78) {
      f32 base = unknown5b7c;
      if (base > 0.0f) {
        f32 rate = logf(money - unknown5b78) / logf(base);
        rate *= 2.0f;
        rate *= 0.01f;
        rate = unknown5b80 + rate;
        unknown5b80 = rate < unknown5b84 ? rate : unknown5b84;
      }
    }
    unknown5b78 = money;
    unknown868 += updateInfo.unknown00;
    if (unknown5b70 > 0.0f) {
      unknown5b70 -= updateInfo.unknown04;
      if (unknown5b70 <= 0.0f) {
        unknown5b70 = -1.0f;
      }
    }
    if (unknown5a88.unknown16) {
      for (int i = 0; i < 4; i++) {
        unknown5a88.unknown00[i] -= updateInfo.unknown00;
      }
      unknown5a88.unknown14 = unknown5a88.unknown15;
      unknown5a88.unknown15 = 0;
    }
  } else {
    unknown5b78 = -1;
    unknown5b7c = 0.0f;
    unknown5b80 = 0.0f;
    unknown5b84 = 0.0f;
    unknown65e0_7 = false;
    int group = -1;
    int blade = -1;
    for (int i = 0; i < 3; i++) {
      gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(i);
      if (handle != gf::unknown020 && gf::GfObjAcc(handle).getBdatId() == 1) {
        group = i;
        u8 found = false;
        for (int j = 0; j < 3 && !found; j++) {
          if (gf::GfGameParty::getBladeBdatId(group, j) == 1001) {
            blade = j;
            found = true;
          }
        }
        break;
      }
    }
    unknown65db = group;
    unknown65dc = blade;
  }

  if (unknown65d2 != unknown65d0) {
    unknown65d0 = unknown65d2;
    gf::SCOM_BATTLE_BGM::create(unknown65d2);
  }
  if (unknown65dd != 0) {
    if (!(unknown5b70 > 0.0f)) {
      gf::GF_OBJ_HANDLE *leader = Utility::GetLeader();
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(leader);
      if (character != nullptr) {
        int level = character->GetCharacterParameterConst(true)->GetLevel();
        int diff = unknown65dd - level;
        TalkManager::get()->NotifyTrigger(character->unknownf7d, static_cast<TalkManager::TRIGGER>(2), diff, 0);
      }
    }
    unknown65dd = 0;
  }

  u32 delta = static_cast<u32>(updateInfo.unknown04 * DAMAGE_RATE_SCALE);
  for (ATTACK_DAMAGE_DATA *it = unknown878.begin(); it != unknown878.end();) {
    if (it->unknown10_7) {
      it->unknown0c_7 = static_cast<u32>(8.0f * DAMAGE_RATE_SCALE);
      it->unknown10_7 = false;
    }
    if (it->unknown0c_7 <= delta) {
      unknown878.erase(it);
    } else {
      it->unknown0c_7 -= delta;
      ++it;
    }
  }

  if (unknown5e0 != nullptr) {
    unknown5e0->Update(updateInfo);
  }
  unknown5e8.Update(updateInfo);
  UpdateUniteComboDirection(updateInfo);
  if (unknown5af0.unknown5b20 != 0 && !IsSlowProc(unknown5af0.unknown5b20)) {
    DeleteElementalComboSlow();
  }
  UpdateJingle(updateInfo);
  unknown65e2_2 = false;
}

void BattleGlobal::PostUpdateProc(const fw::UpdateInfo &updateInfo) {
  const f32 deltaTime = updateInfo.unknown00;
  f32 speed = 0.0f;
  f32 rate = unknown65d6[0] == 0 ? 1.0f : 0.0f;
  if (unknown6b8 > 0.0f) {
    unknown6b8 -= deltaTime;
    if (unknown6b8 <= 0.0f) {
      unknown6b8 = 0.0f;
      speed = rate;
    }
  } else {
    speed = rate;
  }

  f32 minRate = 1.0f;
  bool isElementalComboSlow = false;
  for (SLOW_PROC_DATA *it = unknown6c0.begin(); it != unknown6c0.end();) {
    it->unknown08 += deltaTime;
    if (it->unknown04 >= 0.0f && it->unknown08 >= it->unknown04) {
      it->Finalize();
      unknown6c0.erase(it);
      continue;
    }
    if (it->unknown08 >= 0.0f) {
      minRate = minRate < it->unknown00 ? minRate : it->unknown00;
      isElementalComboSlow |= unknown5af0.unknown5b20 == it->unknown0c;
    }
    ++it;
  }

  if (minRate < 1.0f) {
    if (unknown85c >= 1.0f) {
      BattleCharacter *control = CharacterManager::get()->GetControlCharacter();
      if (control != nullptr) {
        if (isElementalComboSlow) {
          control->StopSE(BTL_SE_HIT, 130);
          control->PlaySystemSE(BTL_SE_HIT, 131, true, true);
        } else {
          control->StopSE(BTL_SE_HIT, 131);
          control->PlaySystemSE(BTL_SE_HIT, 130, true, true);
        }
      }
    }
  } else if (unknown85c < 1.0f) {
    BattleCharacter *control = CharacterManager::get()->GetControlCharacter();
    if (control != nullptr) {
      control->StopSE(BTL_SE_HIT, 130);
      control->StopSE(BTL_SE_HIT, 131);
    }
  }
  unknown85c = minRate;

  speed = speed < minRate ? speed : minRate;
  if (speed != unknown858) {
    gf::GfGameSpeed::setPlaySpeed(speed);
    unknown858 = speed;
  }
  if (speed != 1.0f && speed > 0.0f) {
    if (gf::GfSlowAttack::get() != nullptr) {
      gf::GfSlowAttack::get()->executeSlow();
    }
  }

  for (LINK_JOIN_DATA *it = unknown620.begin(); it != unknown620.end();) {
    it->unknown08 -= deltaTime;
    if (it->unknown08 <= 0.0f) {
      unknown620.erase(it);
    } else {
      ++it;
    }
  }

  gf::pc::StateUtil::setTargetLock(unknown65de_6);
  unknown65de_5 = unknown65de_6;
  unknown65de_6 = false;
}

// Inferred role: tutorial ids; original name unknown.
static const u8 unknown007[23] = {1, 6, 11, 15, 18, 19, 21, 22, 24, 2, 3, 7, 12, 17, 9, 10, 4, 5, 14, 13, 8, 16, 20};

void BattleGlobal::Tutorial(BTL_TUTORIAL_COND cond, int combo, void *character) {
  if ((unknown65d6[1 + (cond >> 3)] & (1 << (cond & 7))) != 0) {
    return;
  }
  if (cond == static_cast<BTL_TUTORIAL_COND>(10)) {
    if (character == nullptr) {
      return;
    }
    BattleCharacter *chr = static_cast<BattleCharacter *>(character);
    if (chr->unknown180.unknownaa4_0 == 0) {
      return;
    }
    if (GetElementalComboFlowData(combo)->unknown01_0 < 2) {
      return;
    }
    unknown65d6[1 + (cond >> 3)] |= 1 << (cond & 7);
  } else {
    unknown65d6[1 + (cond >> 3)] |= 1 << (cond & 7);
  }
  const u8 *ids = nullptr;
  int num = 0;
  switch (static_cast<int>(cond)) {
  case 0:
    ids = unknown007;
    num = 9;
    break;
  case 1:
    ids = unknown007 + 9;
    num = 1;
    break;
  case 2:
    ids = unknown007 + 10;
    num = 1;
    break;
  case 3:
    ids = unknown007 + 11;
    num = 2;
    break;
  case 4:
    ids = unknown007 + 13;
    num = 1;
    break;
  case 5:
    ids = unknown007 + 14;
    num = 1;
    break;
  case 6:
    ids = unknown007 + 15;
    num = 1;
    break;
  case 7:
    ids = unknown007 + 16;
    num = 1;
    break;
  case 8:
    ids = unknown007 + 17;
    num = 1;
    break;
  case 9:
    ids = unknown007 + 18;
    num = 1;
    break;
  case 10:
    ids = unknown007 + 19;
    num = 1;
    break;
  case 11:
    ids = unknown007 + 20;
    num = 2;
    break;
  case 12:
    ids = unknown007 + 22;
    num = 1;
    break;
  }
  if (static_cast<u32>(cond) < 13) {
    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_MNU_TUTORIAL);
    for (const u8 *it = ids; num != 0; it++, num--) {
      int id = *it;
      int enemy = Bdat::getValCheck(bdat, "param1", id, 3);
      if (enemy != 0 && !CharacterManager::get()->IsExistEnArrange(enemy)) {
        continue;
      }
      f32 time = 1.0f;
      switch (id) {
      case 9:
        break;
      case 11:
        time = 1.2f;
        break;
      case 22:
        time = 1.5f;
        break;
      default:
        time = 0.5f;
        break;
      }
      UIManager::get()->RegisterTutorial(id, time, cond == 0);
    }
  }
}

void BattleGlobal::BattleEndInitialize() {
  unknown65de_0 = false;
  ResetBGM();
  unknown864 = unknown864 == -1 ? 1 : unknown864 + 1;
  unknown5ae8.unknown5ae8 = 0;
  unknown5ae8.unknown5aec = 0;
  unknown5b8e = 0;
  unknown868 = 0.0f;
  unknown5b68 = -1.0f;
  unknown5b70 = -1.0f;
  unknown65df_3 = false;
  unknown65df_4 = false;
  unknown65e0_2 = false;
  unknown65e0_3 = false;
  unknown65e1_0 = false;
  unknown65e1_1 = false;
  unknown65e1_4 = false;
  unknown65e1_5 = false;
  unknown65e1_6 = false;
  unknown65e1_7 = false;
  unknown65e2_1 = false;
  unknown65d6[1] = 0;
  unknown65d6[2] = 0;
  for (SPECIAL_EFFECT_DATA &data : unknown6a8) {
    EndSpecialEffect(data);
  }
  unknown6a8.clear();
  unknown620.clear();
  unknown65df_7 = false;
  if (!unknown5b5f) {
    DeleteUniteComboDirection();
  }
}

void BattleGlobal::ResetBGM() {
  unknown65d2 = 0;
  unknown65d4 = 0xff;
}

void BattleGlobal::SetElementalComboImmortal(gf::GF_OBJ_HANDLE *handle) { unknown5af0.m_elementalComboImmortal = handle; }

bool BattleGlobal::IsGameOver() const {
  if (unknown65e0_0) {
    return true;
  }
  return gf::GfGameManager::isPlayerDeadSequence();
}

bool BattleGlobal::IsEnableBattle() const { return !gf::GfGameManager::isBattleStop(); }

void BattleGlobal::NotifyShiftNone() {
  unknown65e1_6 = false;
  unknown65e1_7 = false;
}

void BattleGlobal::NotifyShiftTimeOver() {
  if (UIManager::get()->unknown44_7) {
    unknown65e1_7 = true;
  }
}

int BattleGlobal::GetAttackDamageDataNum() const { return unknown878.size(); }

u32 BattleGlobal::AddAttackDamage(gf::GF_OBJ_HANDLE *handle, u32 attack, u32 damage, bool isForce) {
  mm::mtl::FixedVector<ATTACK_DAMAGE_DATA, 1000> &attacks = unknown878;
  if (!isForce) {
    ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
    if (data != nullptr) {
      if (handle != gf::unknown020 && CharacterManager::get()->GetCharacterHandle(data->unknown13) != handle) {
        return data->unknown04;
      }
      data->unknown04 += damage;
      data->unknown0c_0++;
      data->unknown10_7 = true;
      return data->unknown04;
    }
  }
  if (attacks.size() >= 1000) {
    if (attacks.begin() == attacks.end()) {
      return 0;
    }
    attacks.erase(attacks.begin());
  }
  int id = CharacterManager::get()->SearchCharacter(handle);
  id = id >= 0 ? id : CHARACTER_COUNT;
  ATTACK_DAMAGE_DATA data = {};
  data.unknown00 = attack;
  data.unknown04 = damage;
  data.unknown08_0 = static_cast<u32>(DAMAGE_RATE_SCALE);
  data.unknown0b_3 = ATTACK_ATTRIBUTE_NONE;
  data.unknown0c_0 = 1;
  data.unknown0c_7 = static_cast<u32>(8.0f * DAMAGE_RATE_SCALE);
  data.unknown12 = 0xff;
  data.unknown13 = id;
  attacks.push_back(data);
  return damage;
}

const BattleGlobal::ATTACK_DAMAGE_DATA *BattleGlobal::GetAttackDamageDataConst(u32 attack) const {
  if (attack == 0) {
    return nullptr;
  }

  for (const ATTACK_DAMAGE_DATA &data : unknown878) {
    if (data.unknown00 == attack) {
      data.unknown10_7 = true;
      return &data;
    }
  }

  return nullptr;
}

void BattleGlobal::UpdateAttackData(u32 attack) { GetAttackDamageDataConst(attack); }

u32 BattleGlobal::CreateAttackData(gf::GF_OBJ_HANDLE *handle) {
  u32 attack = unknown870;
  u32 next = attack + 1;
  // Only -1 and 0 enter the loop; advancing them steps through 0 to 1.
  while (next == static_cast<u32>(-1) || next == 0) {
    if (next == static_cast<u32>(-1)) {
      next = 0;
    } else {
      next = 1;
    }
  }
  unknown870 = next;
  AddAttackDamage(handle, attack, 0, true);
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    int character = CharacterManager::get()->SearchCharacter(handle);
    if (character >= 0) {
      data->unknown13 = static_cast<u8>(character);
    }
    data->unknown10_1 = !ChainAttackManager::get()->IsProc(true);
  }
  return attack;
}

int BattleGlobal::GetAttackDamage(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  if (data == nullptr) {
    return -1;
  }

  return data->unknown04;
}

gf::GF_OBJ_HANDLE *BattleGlobal::GetAttackMainTargetHandle(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  if (data == nullptr) {
    return gf::unknown020;
  }

  return CharacterManager::get()->GetCharacterHandle(data->unknown13);
}

void BattleGlobal::SetAttackAttr(u32 attack, int attribute) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown0b_3 = attribute;
  }
}

int BattleGlobal::GetAttackAttr(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  if (data != nullptr) {
    int attribute = data->unknown0b_3;
    if (attribute != ATTACK_ATTRIBUTE_NONE) {
      return attribute;
    }
  }

  return -1;
}

void BattleGlobal::SetEndDropHealPot2(u32 attack) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_5 = true;
  }
}

bool BattleGlobal::IsEndDropHealPot2(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? data->unknown10_5 : false;
}

void BattleGlobal::SetCriticalRecastEnhanceEnd(u32 attack) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_6 = true;
  }
}

bool BattleGlobal::IsEndCriticalRecastEnhance(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? data->unknown10_6 : false;
}

void BattleGlobal::SetJustDistanceAttack(u32 attack) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_0 = true;
  }
}

bool BattleGlobal::IsJustDistanceAttack(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? data->unknown10_0 : false;
}

void BattleGlobal::SetEnableAddElementalBall(u32 attack, bool isEnable) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown12 = (data->unknown12 & ~1) | (isEnable ? 1 : 0);
  }
}

bool BattleGlobal::IsEnableAddElementalBall(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? (data->unknown12 & 1) != 0 : true;
}

void BattleGlobal::SetResistantBreakDamageEnd(u32 attack) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_1 = true;
  }
}

bool BattleGlobal::IsEnableResistantBreakDamage(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? !data->unknown10_1 : false;
}

void BattleGlobal::SetPermitArts(u32 attack) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_2 = true;
  }
}

bool BattleGlobal::IsPermitArts(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? data->unknown10_2 : false;
}

void BattleGlobal::SetShootBullet(u32 attack, bool isShoot) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown10_3 = !isShoot;
  }
}

bool BattleGlobal::IsShootBullet(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? !data->unknown10_3 : true;
}

void BattleGlobal::SetValidAttackRange(u32 attack, bool isValid) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data != nullptr) {
    data->unknown12 = (data->unknown12 & ~2) | ((isValid ? 1 : 0) << 1);
  }
}

bool BattleGlobal::IsValidAttackRange(u32 attack) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  return data != nullptr ? (data->unknown12 & 2) != 0 : true;
}

void BattleGlobal::SetDamageRate(u32 attack, f32 rate, bool isOverwrite) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data == nullptr) {
    return;
  }

  data->unknown08_0 = static_cast<u32>(rate * DAMAGE_RATE_SCALE);
  if (isOverwrite) {
    data->unknown10_4 = true;
  }
}

void BattleGlobal::AddDamageRate(u32 attack, f32 rate, bool isOverwrite) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data == nullptr) {
    return;
  }

  data->unknown08_0 = static_cast<u32>((static_cast<u32>(data->unknown08_0) * (1.0f / DAMAGE_RATE_SCALE) + rate) * DAMAGE_RATE_SCALE);
  if (isOverwrite) {
    data->unknown10_4 = true;
  }
}

void BattleGlobal::MulDamageRate(u32 attack, f32 rate, bool isOverwrite) {
  ATTACK_DAMAGE_DATA *data = const_cast<ATTACK_DAMAGE_DATA *>(GetAttackDamageDataConst(attack));
  if (data == nullptr) {
    return;
  }

  data->unknown08_0 = static_cast<u32>(static_cast<u32>(data->unknown08_0) * (1.0f / DAMAGE_RATE_SCALE) * rate * DAMAGE_RATE_SCALE);
  if (isOverwrite) {
    data->unknown10_4 = true;
  }
}

f32 BattleGlobal::GetDamageRate(u32 attack, bool *isOverwrite) const {
  const ATTACK_DAMAGE_DATA *data = GetAttackDamageDataConst(attack);
  if (data != nullptr) {
    if (isOverwrite != nullptr) {
      *isOverwrite = data->unknown10_4;
    }

    return static_cast<u32>(data->unknown08_0) * (1.0f / DAMAGE_RATE_SCALE);
  }

  if (isOverwrite != nullptr) {
    *isOverwrite = false;
  }

  return 1.0f;
}

void BattleGlobal::SetPause(int pause, bool isPause) { unknown65d6[pause >> 3] = isPause ? unknown65d6[pause >> 3] | (1 << (pause & 7)) : unknown65d6[pause >> 3] & ~(1 << (pause & 7)); }

bool BattleGlobal::IsPause(int pause) const {
  if (pause >= 0) {
    return (unknown65d6[pause >> 3] & (1 << (pause & 7))) != 0;
  }

  return unknown65d6[0] != 0;
}

void BattleGlobal::RegisterStop(f32 time) { unknown6b8 = unknown6b8 > time ? unknown6b8 : time; }

void BattleGlobal::InitializeConditionParameter() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_CONDITION);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  for (int id = top; id < top + count; id++) {
    unknown65b0[id] = static_cast<u16>(Bdat::getValCheck(bdat, "Param01", id, 2));
  }
}

void BattleGlobal::DeleteElementalComboSlow() {
  DeleteSlow(unknown5af0.unknown5b20);
  unknown5af0.unknown5b20 = 0;
  for (int type = 0; type < 2; type++) {
    u32 effect = unknown5af0.unknown5b18[type];
    if (effect == 0) {
      continue;
    }
    if (unknown5af0.unknown5b08[type] != nullptr) {
      unknown5af0.unknown5b08[type]->setSpeed(effect, 1.0f);
    } else if (fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->setSpeed(effect, 1.0f);
    }
    unknown5af0.unknown5b08[type] = nullptr;
    unknown5af0.unknown5b18[type] = 0;
  }
}

void BattleGlobal::RegisterElementalComboSlow() {
  DeleteElementalComboSlow();
  int slow = BattleGlobal::get()->RegisterSlow(0.01f, 10.0f, 0.0f);
  if (slow == 0) {
    return;
  }

  unknown5af0.unknown5b20 = slow;
  u32 effect = unknown5af0.unknown5b18[0];
  if (effect != 0) {
    if (unknown5af0.unknown5b08[0] == nullptr) {
      if (fw::EffectManager::get() != nullptr) {
        fw::EffectManager::get()->setSpeed(effect, 100.0f);
      }
    } else {
      unknown5af0.unknown5b08[0]->setSpeed(effect, 100.0f);
    }
  }

  effect = unknown5af0.unknown5b18[1];
  if (effect != 0) {
    if (unknown5af0.unknown5b08[1] != nullptr) {
      unknown5af0.unknown5b08[1]->setSpeed(effect, 100.0f);
      return;
    }
    if (fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->setSpeed(effect, 100.0f);
    }
  }
}

void BattleGlobal::RegisterElementalComboInvalidSlowEffect(int type, u32 effect, gf::GfComEffectCaster *caster) {
  if (static_cast<u32>(type) > 1) {
    return;
  }
  if (unknown5af0.unknown5b20 != 0) {
    if (caster != nullptr) {
      caster->setSpeed(effect, 100.0f);
    } else if (fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->setSpeed(effect, 100.0f);
    }
  }
  unknown5af0.unknown5b08[type] = caster;
  unknown5af0.unknown5b18[type] = effect;
}

void BattleGlobal::SLOW_PROC_DATA::Finalize() {
  if (unknown10 < 0x5a) {
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown10);
    if (character != nullptr) {
      gf::GfComDynamics *dynamics = character->GetObject()->getComponent<gf::GfComDynamics>();
      if (dynamics != nullptr) {
        dynamics->unknown10.unknown98 = 1.0f;
      }
    }
  }

  unknown04 = 0.0f;
  unknown08 = 0.0f;
  unknown10 = 0x5a;
}

void BattleGlobal::FinalizeJingle() {
  if (unknown5aa0.m_GF_SE_CATEGORY_HANDLE != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1) && gf::GfSound::get() != nullptr) {
    gf::GfSound::get()->releaseCategoryHandle(unknown5aa0.m_GF_SE_CATEGORY_HANDLE);
    unknown5aa0.m_GF_SE_CATEGORY_HANDLE = reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1);
  }

  unknown5aa0.unknown001();
  unknown65d5 = 0;
}

const BattleGlobal::SLOW_PROC_DATA *BattleGlobal::GetSlowProcDataConst(u32 slow) const {
  if (slow == 0) {
    return nullptr;
  }

  for (const SLOW_PROC_DATA &data : unknown6c0) {
    if (data.unknown0c == slow) {
      return &data;
    }
  }

  return nullptr;
}

int BattleGlobal::RegisterSlow(f32 rate, f32 time, f32 fade) {
  if (unknown6c0.size() >= unknown6c0.capacity()) {
    unknown6c0.begin()->Finalize();
    unknown6c0.erase(unknown6c0.begin());
  }
  SLOW_PROC_DATA data;
  data.unknown00 = rate;
  data.unknown04 = time;
  data.unknown08 = fade > 0.0f ? -fade : 0.0f;
  u32 id = unknown860;
  do {
    unknown860++;
  } while (unknown860 == 0);
  data.unknown0c = id;
  data.unknown10 = 0x5a;
  // Decision 62: push_back copies unknown12, which nothing writes. The game loads the bytes 0x11 to 0x13 of the data from [sp, #0xe] (0x7100009530) and [sp, #0xc] (0x710000953c) and
  // never stores there. Setting unknown12 to 0 gives 100 instructions, to 0xffff 101, `data = {}` 108 and an aggregate initializer of the five known values 101, against 106.
  unknown6c0.push_back(data);
  return id;
}

void BattleGlobal::SetSlowDynamicsSpeed(u32 slow, int characterId, u32 speed) {
  SLOW_PROC_DATA *data = const_cast<SLOW_PROC_DATA *>(GetSlowProcDataConst(slow));
  if (data == nullptr) {
    return;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(characterId);
  if (character == nullptr) {
    return;
  }
  gf::GfComDynamics *dynamics = character->GetObject()->getComponent<gf::GfComDynamics>();
  if (dynamics == nullptr) {
    return;
  }
  dynamics->unknown10.unknown98 = static_cast<f32>(speed) * 0.01f;
  data->unknown10 = static_cast<u8>(characterId);
  data->unknown12 = static_cast<u16>(speed);
}

void BattleGlobal::DeleteDelayElementalComboSlow(f32 delay) {
  SLOW_PROC_DATA *data = const_cast<SLOW_PROC_DATA *>(GetSlowProcDataConst(unknown5af0.unknown5b20));
  if (data == nullptr) {
    return;
  }

  data->unknown04 = delay;
  data->unknown08 = 0.0f;
}

void BattleGlobal::DeleteSlow(u32 slow) {
  if (slow == 0) {
    return;
  }

  for (SLOW_PROC_DATA *it = unknown6c0.begin(); it != unknown6c0.end(); ++it) {
    if (it->unknown0c == slow) {
      it->Finalize();
      unknown6c0.erase(it);
      return;
    }
  }
}

void BattleGlobal::DeleteSlowAll() {
  mm::mtl::FixedVector<SLOW_PROC_DATA, 20> slows;
  slows = unknown6c0;
  for (SLOW_PROC_DATA &data : slows) {
    data.Finalize();
  }
}

bool BattleGlobal::InputLeverGachaButton(LEVER_GACHA_DATA::BUTTON button) {
  if (static_cast<u32>(button) < 4 && !(unknown5a88.unknown00[button] > 0.0f)) {
    for (int i = 0; i < 4; i++) {
      if (i == button) {
        unknown5a88.unknown00[i] = 1.0f / 3.0f;
      } else {
        unknown5a88.unknown00[i] -= (1.0f / 3.0f) * (1.0f / 3.0f);
      }
    }
    unknown5a88.unknown15++;
    unknown5a88.unknown16 = true;
    return true;
  }
  return false;
}

bool BattleGlobal::InputLeverGachaStick(f32 angle) {
  LEVER_GACHA_DATA &lever = unknown5a88;
  s16 value;
  bool isNew = lever.unknown10 == 0xffff;
  if (!isNew && lever.unknown12 != 0xffff) {
    f32 prev = static_cast<f32>(lever.unknown12) * 0.0001f;
    if (fabsf(angle - prev) >= 1.0471976f) {
      f32 wrapped = prev + (prev < angle ? 6.2831855f : -6.2831855f);
      if (fabsf(angle - wrapped) >= 1.0471976f) {
        isNew = true;
      }
    }
  }
  if (isNew) {
    value = static_cast<s16>(angle * 10000.0f);
    lever.unknown12 = value;
  } else {
    f32 base = static_cast<f32>(lever.unknown10) * 0.0001f;
    if (fabsf(angle - base) >= 2.0943952f) {
      f32 wrapped = base + (base < angle ? 6.2831855f : -6.2831855f);
      f32 wrappedDiff = angle - wrapped;
      value = static_cast<s16>(angle * 10000.0f);
      lever.unknown12 = value;
      if (!(fabsf(wrappedDiff) >= 2.0943952f)) {
        return false;
      }
    } else {
      lever.unknown12 = static_cast<s16>(angle * 10000.0f);
      return false;
    }
  }
  lever.unknown10 = value;
  lever.unknown15++;
  lever.unknown16 = true;
  return true;
}

void BattleGlobal::PlayJingle(JINGLE_TYPE jingle) {
  StopJingle(true);
  gf::GfSound *sound = gf::GfSound::get();
  if (sound != nullptr) {
    if (unknown5aa0.m_GF_SE_CATEGORY_HANDLE == reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1)) {
      unknown5aa0.m_GF_SE_CATEGORY_HANDLE = sound->createCategoryHandle();
      if (unknown5aa0.m_GF_SE_CATEGORY_HANDLE == reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1)) {
        return;
      }
    }
    for (int category : unknown001) {
      sound->setCategoryVolume(unknown5aa0.m_GF_SE_CATEGORY_HANDLE, static_cast<fw::SoundCategory>(category), 0.0f, 0.7f);
    }
    unknown5aa0.unknown10 = jingle;
    unknown5aa0.unknown14 = 1;
  }
}

void BattleGlobal::UpdateJingle(const fw::UpdateInfo &updateInfo) {
  if (unknown65d5 != 0) {
    const BattleGlobal *global = BattleGlobal::get();
    if (global->unknown5b38.get() == nullptr && !global->unknown65df_0 && global->unknown5af0.unknown5b00.get() == nullptr && SpAttackManager::get()->unknown08.get() == nullptr &&
        (!ChainAttackManager::get()->IsProc(false) || ChainAttackManager::get()->IsResult())) {
      PlayJingle(static_cast<JINGLE_TYPE>(unknown65d5));
      unknown65d5 = 0;
      return;
    }
  }
  if (unknown5aa0.m_GF_SE_CATEGORY_HANDLE == reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1)) {
    return;
  }
  u32 state = unknown5aa0.unknown14;
  switch (state) {
  case 1:
    unknown5aa0.unknown18 = 0.0f;
    // fallthrough
  case 2:
    unknown5aa0.unknown18 += updateInfo.unknown00;
    if (!(unknown5aa0.unknown18 < 0.7f)) {
      unknown5aa0.unknown18 = 0.0f;
      gf::GfSound *sound = gf::GfSound::get();
      if (sound != nullptr) {
        unknown5aa0.m_soundHandle = sound->playBgm(0x71, 1.0f, false, -1, static_cast<fw::SoundCategory>(3));
      }
      CharacterManager::get()->SetupBGM();
      state = 3;
    } else {
      state = 2;
    }
    break;
  case 3:
    if (gf::GfSound::get() != nullptr && gf::GfSound::get()->isPlaying(unknown5aa0.m_soundHandle)) {
      state = 3;
    } else {
      StopJingle(false);
      unknown5aa0.unknown18 = 0.0f;
      state = 4;
    }
    break;
  case 4:
    unknown5aa0.unknown18 += updateInfo.unknown00;
    if (!(unknown5aa0.unknown18 < 0.9f)) {
      gf::GfSound *sound = gf::GfSound::get();
      if (sound != nullptr) {
        sound->releaseCategoryHandle(unknown5aa0.m_GF_SE_CATEGORY_HANDLE);
        unknown5aa0.m_GF_SE_CATEGORY_HANDLE = reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1);
      }
      unknown5aa0.unknown001();
      unknown65d5 = 0;
      return;
    } else {
      state = 4;
    }
    break;
  default:
    break;
  }
  unknown5aa0.unknown14 = state;
}

void BattleGlobal::StopJingle(bool isReset) {
  gf::GfSound *sound = gf::GfSound::get();
  if (sound != nullptr) {
    if (unknown5aa0.m_soundHandle.isValid()) {
      if (sound->isPlaying(unknown5aa0.m_soundHandle)) {
        sound->stopBgm(unknown5aa0.m_soundHandle, 0.13333334f);
      }
      unknown5aa0.m_soundHandle.clear();
      CharacterManager::get()->SetupBGM();
    }
    if (unknown5aa0.m_GF_SE_CATEGORY_HANDLE != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1)) {
      for (int category : unknown001) {
        sound->setCategoryVolume(unknown5aa0.m_GF_SE_CATEGORY_HANDLE, static_cast<fw::SoundCategory>(category), 1.0f, 0.7f);
      }
    }
  }
  if (isReset) {
    unknown5aa0.unknown001();
  }
}

void BattleGlobal::DeleteSpecialEffect(int special) {
  for (SPECIAL_EFFECT_DATA *it = unknown6a8.begin(); it != unknown6a8.end(); ++it) {
    if (it->unknown04 == special) {
      u32 effect = it->unknown00;
      if (effect != 0 && fw::EffectManager::get() != nullptr) {
        fw::EffectManager::get()->dead(effect);
        it->unknown00 = 0;
      }
      special = it->unknown04;
      if (special == 0) {
        DataManager::get()->SetSpecialEffects(2, false);
      }
      it->unknown04 = -1;
      unknown6a8.erase(it);
      return;
    }
  }
}

void BattleGlobal::CreateSpecialEffect(int special) {
  DeleteSpecialEffect(special);
  const char *name = special == 0 ? "cmn_020_007" : nullptr;
  if (special != 0 || !unknown6a8.empty()) {
    return;
  }

  fw::EffectManager *manager = fw::EffectManager::get();
  u32 effect = manager->create(name, nullptr, true);
  if (effect != 0) {
    unknown6a8.push_back(SPECIAL_EFFECT_DATA{effect, special});
    static const mm::Vec3 position(-1122.0f, -493.0f, 0.0f);
    manager->setParam(effect, position, mm::Vec3::unit);
  }
  DataManager::get()->SetSpecialEffects(2, true);
}

void BattleGlobal::SetBGM(u32 bgm) {
  if (bgm == 0) {
    return;
  }

  u8 priority = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_RSC_BGM_CONDITION), "Priority", bgm, 1);
  if (unknown65d4 == 0xff || priority > unknown65d4) {
    this->unknown65d2 = bgm;
    unknown65d4 = priority;
  }
}

void BattleGlobal::RequestJingle(JINGLE_TYPE jingle) { unknown65d5 = jingle; }

bool BattleGlobal::IsJinglePlaying() const { return unknown5aa0.m_GF_SE_CATEGORY_HANDLE != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE *>(-1); }

void BattleGlobal::EndSpecialEffect(SPECIAL_EFFECT_DATA &data) {
  if (data.unknown00 != 0 && fw::EffectManager::get() != nullptr) {
    fw::EffectManager::get()->dead(data.unknown00);
    data.unknown00 = 0;
  }
  if (data.unknown04 == 0) {
    DataManager::get()->SetSpecialEffects(2, false);
  }
  data.unknown04 = -1;
}

void BattleGlobal::PlayErrorSE() {
  if (!unknown65e2_2) {
    gf::GfMenuObjUtil::playSECommon(SE_COMMON_ERROR);
    unknown65e2_2 = true;
  }
}

const BattleGlobal::MAP_DRIVER_REV_DATA *BattleGlobal::GetMapDriverRevData(const BattleCharacter *character) const {
  if (character != nullptr && character->IsPlayer() && character->IsDriver()) {
    return GetMapDriverRevDataByBdatID(character->unknowncc8);
  }

  return nullptr;
}

const BattleGlobal::MAP_DRIVER_REV_DATA *BattleGlobal::GetMapDriverRevDataByBdatID(int driver) const {
  int index = driver - 1;
  return index >= 0 && index < MAP_DRIVER_REV_NUM ? &unknown5ac0[index] : nullptr;
}

int BattleGlobal::GetKizunaMax(const BattleCharacter *character) const {
  const MAP_DRIVER_REV_DATA *data = GetMapDriverRevData(character);
  if (data == nullptr) {
    return 1000;
  }

  return data->unknown00_0;
}

f32 BattleGlobal::GetAttackRate(const BattleCharacter *character) const {
  const MAP_DRIVER_REV_DATA *data = GetMapDriverRevData(character);
  if (data == nullptr) {
    return 1.0f;
  }
  return NextFloat(data->unknown02 * 0.01f);
}

f32 BattleGlobal::GetDefenceRate(const BattleCharacter *character) const {
  const MAP_DRIVER_REV_DATA *data = GetMapDriverRevData(character);
  if (data == nullptr) {
    return 1.0f;
  }
  return NextFloat(data->unknown03 * 0.01f);
}

int BattleGlobal::GetSpLevelMax(const BattleCharacter *character) const {
  const MAP_DRIVER_REV_DATA *data = GetMapDriverRevData(character);
  if (data == nullptr) {
    return 4;
  }

  return data->unknown01_3;
}

bool BattleGlobal::IsEnableSupport(const BattleCharacter *character) const {
  const MAP_DRIVER_REV_DATA *data = GetMapDriverRevData(character);
  if (data == nullptr) {
    return true;
  }

  return data->unknown01_7;
}

bool BattleGlobal::IsKakuseiFinished() const { return unknown65df_5; }

bool BattleGlobal::IsKakuseiOrder(bool isCheckRestTime) const {
  if (unknown65df_3) {
    return true;
  }
  if (isCheckRestTime && unknown5b68 >= 0.0f) {
    return true;
  }
  return false;
}

void BattleGlobal::ApplyBattleCameraAdjustment(mm::Vec3 &position, mm::Vec3 &target) {
  if (unknown5e0 != nullptr) {
    unknown5e0->ApplyShake(position, target);
  }
}

void BattleGlobal::NotifyLinkJoinBattle(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return;
  }

  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr || parameter->m_invalidTarget) {
    return;
  }

  int level = parameter->GetLevel();
  if (parameter->IsNamed()) {
    level += 15;
  }
  if (level > unknown65dd) {
    unknown65dd = level;
  }
  if (unknown620.size() < 8) {
    unknown620.push_back(LINK_JOIN_DATA{handle, 30.0f});
  }
}

gf::GF_OBJ_HANDLE *BattleGlobal::GetLinkJoinEnemyHandle(const mm::Vec3 &position) {
  gf::GF_OBJ_HANDLE *nearest = gf::unknown020;
  f32 nearestLength = FLT_MAX;
  for (const LINK_JOIN_DATA &data : unknown620) {
    mm::Vec3 enemyPosition;
    if (Misc::GetObjectTransform(data.unknown00, enemyPosition, Misc::TRANS_TYPE_POSITION)) {
      f32 length = Misc::CalcSquareLength(enemyPosition, position);
      if (length < nearestLength) {
        nearestLength = length;
        nearest = data.unknown00;
      }
    }
  }
  return nearest;
}

const char *BattleGlobal::GetSeTag(int se) const {
  if (static_cast<u32>(se - 1) < 0xb8) {
    const char *tag = unknown18[se];
    if (tag != nullptr) {
      return tag;
    }

    u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_SE);
    char delivered = static_cast<char>(Bdat::getValCheck(bdat, "delivered", se, 1));
    if (delivered) {
      tag = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "tag", se, 7));
      unknown18[se] = tag;
      return tag;
    }
  }

  return nullptr;
}

void BattleGlobal::DeleteElementalComboCamera() {
  DeleteElementalComboSlow();
  if (unknown5af0.unknown5b00.get() != nullptr) {
    fw::CameraManager::get()->unknown20[0].pop(unknown5af0.unknown5b00, 0.0f);
    unknown5af0.unknown5b00 = nullptr;
  }
  unknown5af0.unknown5af0 = gf::unknown020;
  unknown65df_0 = false;
}

void BattleGlobal::NotifyMapChange() {
  BattleEndInitialize();
  unknown65d0 = 0;
  unknown65d6[0] = 0;
  unknown6b8 = 0.0f;
  DeleteSlowAll();
  DeleteElementalComboCamera();
  unknown5af0.m_elementalComboImmortal = gf::unknown020;
  DeleteUniteComboDirection();
  FinalizeJingle();
  unknown870 = 1;
  unknown878.clear();
  unknown65de_10 = false;
}

void BattleGlobal::RegisterElementalComboCamera(mm::mtl::IntrusivePtr<fw::Camera> camera, gf::GF_OBJ_HANDLE *handle) {
  DeleteElementalComboSlow();
  if (unknown5af0.unknown5b00.get() != nullptr) {
    fw::CameraManager::get()->unknown20[0].pop(unknown5af0.unknown5b00, 0.0f);
    unknown5af0.unknown5b00 = nullptr;
  }
  unknown65df_0 = false;
  unknown5af0.unknown5af0 = handle;
  unknown5af0.unknown5b00 = camera;
}

// Inferred role: names of the Bdat flags that enable the map revision of each driver; original name unknown.
static const char *const unknown003[MAP_DRIVER_REV_NUM] = {"Rex", "Nia", "Sieg", "Tora", "Vandamme", "Melef", "Sin", "Metsu", "Sin2"};

void BattleGlobal::UpdateMapRev() {
  int area = gf::GfGameUtil::getAntiBladeAreaBdatId();
  if (area != unknown5ae4) {
    if (area == 0) {
      for (int i = 0; i < MAP_DRIVER_REV_NUM; i++) {
        MAP_DRIVER_REV_DATA *rev = &unknown5ac0[i];
        rev->unknown00_0 = 1000;
        rev->unknown01_3 = 4;
        rev->unknown01_7 = true;
        rev->unknown02 = 100;
        rev->unknown03 = 100;
      }
      unknown5ae4 = 0;
    } else {
      unknown5ae4 = area;
      u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_MAP_REV);
      mm::mtl::FixStr<32> name;
      for (int i = 0; i < MAP_DRIVER_REV_NUM; i++) {
        int isEnable = Bdat::getFlagVal(bdat, "Flag", area, unknown003[i]);
        MAP_DRIVER_REV_DATA *rev = &unknown5ac0[i];
        if (isEnable == 0) {
          rev->unknown00_0 = 1000;
          rev->unknown01_3 = 4;
          rev->unknown01_7 = true;
          rev->unknown02 = 100;
          rev->unknown03 = 100;
        } else {
          rev->unknown00_0 = Bdat::getValCheck(bdat, "KizunaCap", area, 2);
          rev->unknown01_3 = Bdat::getValCheck(bdat, "ArtSp", area, 1);
          rev->unknown01_7 = Bdat::getFlagVal(bdat, "Flag", area, "nba") == 0;
          rev->unknown02 = Bdat::getValCheck(bdat, name.format("PC%02dAtk", i + 1).c_str(), area, 1);
          rev->unknown03 = Bdat::getValCheck(bdat, name.format("PC%02dDef", i + 1).c_str(), area, 1);
        }
      }
    }
  }
}

void BattleGlobal::ShakeCameraRandom(const SHAKE_CAMERA_RANDOM_PARAM &param) {
  if (unknown5e0 == nullptr) {
    return;
  }
  // __LINE__ must be 3569 as in the original file: it is an argument of operator new.
#line 3569
  ShakeCameraElementRandom *element = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ShakeCameraElementRandom();
  if (element == nullptr) {
    return;
  }
  element->unknown001(param.unknown00, param.unknown04, param.unknown08, param.unknown0c);
  element->unknown002(param.unknown10, param.unknown14, param.unknown18, param.unknown1c);
  unknown5e0->RegisterData(element);
}

void BattleGlobal::ShakeCameraAxis(const SHAKE_CAMERA_AXIS_PARAM &param) {
  if (unknown5e0 == nullptr) {
    return;
  }

  ShakeCameraElement *element;
  if (param.unknown20 == 0) {
    // __LINE__ must be 3595 as in the original file: it is an argument of operator new.
#line 3595
    ShakeCameraElementAxis *axis = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ShakeCameraElementAxis();
    if (axis == nullptr) {
      return;
    }
    axis->unknown003(param.unknown10, param.unknown24, param.unknown28, param.unknown2c);
    element = axis;
  } else {
    ShakeCameraElementCameraAxis::SHAKE_AXIS shakeAxis;
    switch (param.unknown20) {
    case 1:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_RIGHT;
      break;
    case 2:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_LEFT;
      break;
    case 3:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_UP;
      break;
    case 4:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_DOWN;
      break;
    case 5:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_BACK;
      break;
    case 6:
      shakeAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_FRONT;
      break;
    default:
      return;
    }
    // __LINE__ must be 3615 as in the original file: it is an argument of operator new.
#line 3615
    ShakeCameraElementCameraAxis *camera = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ShakeCameraElementCameraAxis();
    if (camera == nullptr) {
      return;
    }
    camera->SetData(shakeAxis, param.unknown24, param.unknown28, param.unknown2c);
    element = camera;
  }
  element->unknown001(param.unknown00, param.unknown04, param.unknown08, param.unknown0c);
  unknown5e0->RegisterData(element);
}

} // namespace btl
