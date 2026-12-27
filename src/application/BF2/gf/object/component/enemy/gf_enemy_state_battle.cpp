#include "gf/object/component/enemy/gf_enemy_state_battle.h"

#include <math.h>

#include "anm/anm_res_asm.h"
#include "battle/battle_global.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/ui_manager_battle.h"
#include "battle/utility_battle.h"
#include "framework/message/message_object.h"
#include "framework/object/component_object.h"
#include "framework/object/updatable_object.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_inside_battle_lock.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_com_property_enemy.h"
#include "gf/object/component/enemy/gf_enemy_asm_callback.h"
#include "gf/object/component/enemy/gf_enemy_battle_property.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"

namespace gf {
struct GF_OBJ_HANDLE;

bool GfStateBase::onEvent(void *owner, void *event) {
  unknown001 *stateEvent = static_cast<unknown001 *>(event);
  return recieveMessage(owner, stateEvent->unknown00, *stateEvent->unknown08);
}

bool GfStateBase::recieveMessage(void *owner, fw::MessageObject *sender, fw::Message &message) { return false; }

namespace enemy {

StateBattleBase::StateBattleBase() : mOwner(nullptr) {}

void StateBattleBase::enter(GfComBehaviorEnemy *behavior, ai::State *previous) {
  mOwner = behavior;
  mIsEntered = Enter(behavior, previous);
  mOwner = nullptr;
}

void StateBattleBase::leave(GfComBehaviorEnemy *behavior, ai::State *next) {
  mOwner = behavior;
  Leave(behavior, next);
  mOwner = nullptr;
}

void StateBattleBase::update(GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) {
  if (mIsEntered) {
    mOwner = behavior;
    btl::BattleCharacter *character = GetBattleCharacter();
    BeforeUpdate(character, behavior, info);
    Update(character, behavior, info);
    AfterUpdate(character, behavior, info);
    mOwner = nullptr;
  }
}

btl::BattleCharacter *StateBattleBase::GetBattleCharacter() {
  int id = mm::mtl::dynamicCast<GfComPropertyEnemy>(static_cast<GfComBehaviorEnemy *>(mOwner)->unknown08->unknown38[GfComPropertyEnemy::COMPONENT_INDEX])->m_battleProperty._10;
  return btl::CharacterManager::get()->GetCharacterConst(id);
}

GfComPropertyEnemy *StateBattleBase::GetProperty() { return static_cast<GfComBehaviorEnemy *>(mOwner)->unknown08->getComponent<GfComPropertyEnemy>(); }

const GfComPropertyEnemy *StateBattleBase::GetPropertyConst() const { return static_cast<GfComBehaviorEnemy *>(mOwner)->unknown08->getComponent<GfComPropertyEnemy>(); }

GfEnemyBattleProperty *StateBattleBase::GetBattleProperty() { return &GetProperty()->m_battleProperty; }

const GfEnemyBattleProperty *StateBattleBase::GetBattlePropertyConst() const { return &GetPropertyConst()->m_battleProperty; }

const btl::EnemyParameter *StateBattleBase::GetEnemyParameter() { return GetProperty()->m_battleProperty.GetEnemyParameterConst(); }

const btl::EnemyParameter *StateBattleBase::GetEnemyParameterConst() const { return GetPropertyConst()->m_battleProperty.GetEnemyParameterConst(); }

bool StateBattleBase::IsDriver() const {
  const btl::EnemyParameter *parameter = GetEnemyParameterConst();
  if (!parameter->btl::CharacterParameter::m_invalidTarget) {
    return parameter->unknown10 != unknown020;
  }

  return false;
}

bool StateBattleBase::IsBlade() const { return GetEnemyParameterConst()->btl::CharacterParameter::m_invalidTarget; }

void StateBattleActionBase::BeforeUpdate(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) { character->BeforeUpdate(info); }

void StateBattleActionBase::Update(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) { character->Update(); }

void StateBattleActionBase::AfterUpdate(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) {
  character->AfterUpdate();
  if (info.unknown04 <= 0.000001f) {
    return;
  }
  GfComPropertyEnemy *property = GetProperty();
  if (character->unknownf94_0 && property->unknown18) {
    property->unknown18->handle = character->unknown120;
  }
  if (character->unknownf91_5) {
    behavior->rotProc(character->unknown90);
  }
  if (!character->unknownf8d_5) {
    f32 speed = character->unknownd94 * 30.0f;
    speed *= info.unknown04;
    behavior->rotProc(speed);
    mm::Vec3 move;
    character->GetMoveDataPerSec(move);
    behavior->unknown54d0 = move;
    move *= info.unknown04;
    behavior->moveProc(move);
  }
}

bool StateBattleActionBase::recieveMessage(void *owner, fw::MessageObject *sender, fw::Message &message) {
  if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777279) {
    ProcMessageAsmCallback(static_cast<GfComBehaviorEnemy *>(owner), sender, static_cast<MsgObjectNotifyAsmCallback &>(message));
    return true;
  }

  return false;
}

void StateBattleActionBase::ProcMessageAsmCallback(GfComBehaviorEnemy *behavior, fw::MessageObject *sender, MsgObjectNotifyAsmCallback &message) {
  mOwner = behavior;
  GetBattleCharacter()->AsmCallback(message);
  mOwner = nullptr;
}

bool StateBattle::Enter(GfComBehaviorEnemy *behavior, ai::State *previous) {
  btl::BattleCharacter *character = GetBattleCharacter();
  character->NotifyBattleStart(false);
  character->SetAction(btl::BattleCharacter::ACTION_ID_UNKNOWN_2, false, true, 0, 0.0f);
  GfEnemyBattleProperty *property = GetBattleProperty();
  {
    mm::Vec3 position;
    btl::Misc::GetObjectTransform(character->GetObject(), position, btl::Misc::TRANS_TYPE_POSITION);
    property->unknown00 = position;
  }

  {
    DataParamAcc dataParam(static_cast<GfObj *>(behavior->unknown08)->unknownf8);
    const SDataEnemy *data = dataParam.getSDataEnemy();
    u32 arrangeId = data->unknown00;
    GfBdatChrEnArrange *arrange = GfBdatChrEnArrange::get();
    property->unknown1c = arrange->getChrEnArrangeBatAreaType(arrangeId);
    u32 area = arrange->getChrEnArrangeBatArea(arrangeId);
    property->unknown14 = area == 0 ? 60.0f : static_cast<f32>(area);
    u32 interval = arrange->getChrEnArrangeBatInterval(arrangeId);
    property->unknown18 = interval == 0 ? 40.0f : static_cast<f32>(interval);
    property->unknown1d = GfBdatRsc::get()->getRscEnActType(data->unknown44);
  }

  CheckInvalidTarget(character, behavior);
  unknown24 = 0.0f;
  return true;
}

void StateBattle::CheckInvalidTarget(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior) {
  GfObjAcc acc(static_cast<GfObj *>(behavior->unknown08)->unknownf8);
  if (acc.getBdatId() == 0xc0) {
    static_cast<GfObj *>(behavior->unknown08)->unknown110 &= ~4;
  }
}

void StateBattle::Leave(GfComBehaviorEnemy *behavior, ai::State *next) {
  GetBattleCharacter()->NotifyBattleEnd();
  GfObjAcc acc(static_cast<GfObj *>(behavior->unknown08));
  acc.setFlag(OBJ_FLAG_UNKNOWN_23, true);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Whether the position is too far from its home, horizontally or in height. Single user: StateBattle::CheckReturnHome (1.0.0: 0x710050c8fc), which keeps the flag over the CalcLengthXZ call.
static bool isOutOfHomeRange(const mm::Vec3 &home, const mm::Vec3 &position, f32 distance, bool isIgnoreHeight, bool isBalance) {
  f32 length = btl::Misc::CalcLengthXZ(home, position);
  if (!isIgnoreHeight) {
    if (length >= distance) {
      return true;
    }
    f32 height = fabsf(home.y - position.y);
    f32 limit = distance * (1.0f / 3.0f);
    if (!(limit > 20.0f) && !isBalance) {
      limit = 20.0f;
    }
    if (height >= limit) {
      return true;
    }
  } else if (length >= distance) {
    return true;
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Whether height is above base by the limit of the system balance or more. Single user: StateBattle::CheckReturnHome (1.0.0: 0x710050c8fc); the game loads base before height.
static bool isAboveHeightLimit(f32 base, f32 height) { return height - base >= btl::BtlSystemBalanceAccess::get()->unknowna8 * 0.01f; }

bool StateBattle::CheckReturnHome(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior) {
  if (!GfGameManager::isPlayEvent()) {
    if (!btl::BattleGlobal::get()->IsEnableBattle() || btl::BattleGlobal::get()->IsGameOver()) {
      return false;
    }
    if (character->IsDead(0)) {
      return false;
    }
    if (btl::ChainAttackManager::get()->IsProc(false)) {
      return false;
    }
    if (!character->unknownf8e_4) {
      if (character->unknownf8f_1) {
        if (!character->IsEnableBackHome()) {
          return false;
        }
      } else {
        if (character->IsBlade()) {
          return false;
        }
        GF_OBJ_HANDLE *handle = static_cast<GfObj *>(behavior->unknown08)->unknownf8;
        if (GfGameManager::isEnemyChangeBattleOK()) {
          GF_OBJ_HANDLE *leaderHandle = btl::Utility::GetLeader();
          btl::BattleCharacter *leader = btl::CharacterManager::get()->GetCharacterConst(leaderHandle);
          if (leader != nullptr) {
            if (!character->unknownf8f_7 && !character->unknownf90_1) {
              return false;
            }
            if (leader->IsDead(0)) {
              return false;
            }
            GfComPropertyEnemy *property = GetProperty();
            if (GfGameInsideBattleLock::get()->unknown20) {
              if (!character->unknownf8d_4 && !GfGameInsideBattleLock::isInside(handle)) {
                character->StartBackHome();
              }
              return false;
            }
            if (behavior->isOtherMemberHome()) {
              character->StartBackHome();
              return false;
            }
            if ((property->m_battleProperty.unknown1d == 0 || property->m_battleProperty.unknown1d == 2) && character->unknownf90_1 &&
                (character->unknown107c == 1 || character->unknown107c == 4 || character->unknown107c == 6)) {
              GfComPropertyEnemy *enemy = behavior->unknown08->getComponent<GfComPropertyEnemy>();
              if (enemy != nullptr) {
                const btl::CharacterParameter *parameter = character->GetCharacterParameterConst(true);
                f32 height = parameter->unknown34;
                GfComEnvSensor *sensor = enemy->unknown08->getComponent<GfComEnvSensor>();
                f32 surface = sensor->m_envSensor.unknown24_1 ? sensor->m_envSensor.m_verticalData.unknown70.unknown00 : btl::Misc::GetLandHeight(character->unknown10, height + 10.0f, true);
                if (height + character->unknown10.y <= surface) {
                  character->StartBackHome();
                  return false;
                }
              }
            }
            u8 areaType = property->m_battleProperty.unknown1c;
            if (areaType == 1) {
              return false;
            }
            if (areaType == 2 && character->unknownf94_7) {
              character->StartBackHome();
              return false;
            }
            mm::Vec3 position = character->unknown10;
            bool isBalance = btl::BattleGlobal::get()->unknown65e0_5;
            if (isBalance) {
              mm::Vec3 current;
              btl::Misc::GetObjectTransform(character->GetObject(), current, btl::Misc::TRANS_TYPE_POSITION);
              property->m_battleProperty.unknown00 = current;
            }
            mm::Vec3 home = property->m_battleProperty.unknown00;
            f32 distance = property->m_battleProperty.GetReturnHomeDistance();
            if (isOutOfHomeRange(home, position, distance, character->unknownf90_0, isBalance)) {
              character->StartBackHome();
              return false;
            }
            if (areaType == 3) {
              return false;
            }
            f32 characterDistance = property->m_battleProperty.GetReturnHomeCharacterDistance();
            if (btl::Misc::CalcLengthXZ(position, leader->unknown10) >= characterDistance) {
              character->StartBackHome();
              return false;
            }
            if (!character->unknownf90_0 && isAboveHeightLimit(leader->unknown10.y, position.y)) {
              character->StartBackHome();
            }
            return false;
          }
        }
      }
    }
  }
  character->ResetAllEffect();
  reqState(13);
  return true;
}

void StateBattle::Update(btl::BattleCharacter *character, GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) {
  character->Update();
  if (!CheckReturnHome(character, behavior)) {
    if (character->unknowncc8 == 0x51c) {
      if (!btl::DataManager::get()->IsSpecialEffects(2)) {
        unknown24 = 0.0f;
      } else if (btl::BattleGlobal::get()->unknown5af0.unknown5b00.get() == nullptr && btl::SpAttackManager::get()->unknown08.get() == nullptr && !btl::ChainAttackManager::get()->IsProc(true)) {
        unknown24 -= info.unknown04;
        if (unknown24 <= 0.0f) {
          unknown24 += 4.0f;
          btl::UIManager::get()->DispSystemMessageUI(character, 7, true);
        }
      }
    }
  } else if (character->IsDriver()) {
    const btl::CharacterParameter *parameter = character->GetCharacterParameterConst(true);
    if (parameter != nullptr) {
      btl::BattleCharacter *buddy = btl::CharacterManager::get()->GetCharacterConst(parameter->unknown10);
      if (buddy != nullptr) {
        buddy->StartBackHome();
      }
    }
  }
}

void registerAsmCallbackField(GF_OBJ_HANDLE *handle, anm::ResASM *resAsm) { resAsm->sortAnnotation(1); }

} // namespace enemy
} // namespace gf
