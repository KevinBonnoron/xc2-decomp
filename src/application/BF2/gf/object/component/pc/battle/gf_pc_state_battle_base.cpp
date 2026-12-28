#include "gf/object/component/pc/battle/gf_pc_state_battle_base.h"

#include <float.h>
#include <math.h>

#include "anm/anm_qs_transform.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/blade_change_manager.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "framework/message/message_object.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_player_camera.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/component/pc/gf_pc_state_util_battle.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/unique_ptr.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;

namespace pc {

StateBattleBase::StateBattleBase() : m_comBehaviorPc(nullptr), unknown21(false) {}

void StateBattleBase::enter(GfComBehaviorPc *behavior, ai::State *previous) {
  m_comBehaviorPc = behavior;
  unknown20 = Enter(behavior, previous);
  m_comBehaviorPc = nullptr;
}

void StateBattleBase::leave(GfComBehaviorPc *behavior, ai::State *next) {
  m_comBehaviorPc = behavior;
  Leave(behavior, next);
  m_comBehaviorPc = nullptr;
}

void StateBattleBase::update(GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  unknown21 = false;
  if (unknown20) {
    m_comBehaviorPc = behavior;
    btl::BattleCharacter *character = GetBattleCharacter();
    BeforeUpdate(character, behavior, info);
    Update(character, behavior, info);
    AfterUpdate(character, behavior, info);
    m_comBehaviorPc = nullptr;
  }
}

btl::BattleCharacter *StateBattleBase::GetBattleCharacter() {
  int id = m_comBehaviorPc->getProperty()->m_battleProperty.unknown08;
  return btl::CharacterManager::get()->GetCharacterConst(id);
}

void StateBattleBase::ChangeState(STATE_ID state, int param) {
  if (m_state != state) {
    m_comBehaviorPc->getProperty()->m_battleProperty.unknown0c = param;
    reqState(state);
    unknown21 = true;
  }
}

GfPropertyBattle *StateBattleBase::GetBattleProperty() { return &GetProperty()->m_battleProperty; }

GfComPropertyPc *StateBattleBase::GetProperty() { return m_comBehaviorPc->unknown08->getComponent<GfComPropertyPc>(); }

const GfComPropertyPc *StateBattleBase::GetPropertyConst() const { return m_comBehaviorPc->unknown08->getComponent<GfComPropertyPc>(); }

const GfPropertyBattle *StateBattleBase::GetBattlePropertyConst() const { return &GetPropertyConst()->m_battleProperty; }

const btl::PlayerParameter *StateBattleBase::GetPlayerParameter() { return GetProperty()->m_battleProperty.GetPlayerParameterConst(); }

const btl::PlayerParameter *StateBattleBase::GetPlayerParameterConst() const { return GetPropertyConst()->m_battleProperty.GetPlayerParameterConst(); }

bool StateBattleBase::IsDriver() const {
  const btl::PlayerParameter *parameter = GetPlayerParameterConst();
  if (!parameter->m_invalidTarget) {
    return parameter->unknown10 != unknown020;
  }

  return false;
}

bool StateBattleBase::IsBlade() const { return GetPlayerParameterConst()->m_invalidTarget; }

bool StateBattleBase::recieveMessage(void *owner, fw::MessageObject *sender, fw::Message &message) {
  if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777271) {
    procMsgObjectNotifyDamage(static_cast<GfComBehaviorPc *>(owner), sender, static_cast<MsgObjectNotifyDamage &>(message));
  } else if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777272) {
    procMsgObjectNotifyDead(static_cast<GfComBehaviorPc *>(owner), sender, static_cast<MsgObjectNotifyDead &>(message));
  } else if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777273) {
    procMsgObjectNotifyHealHp(static_cast<GfComBehaviorPc *>(owner), sender, static_cast<MsgObjectNotifyHealHp &>(message));
  } else {
    return false;
  }

  return true;
}

void StateBattleBase::procMsgObjectNotifyDamage(GfComBehaviorPc *behavior, fw::MessageObject *sender, MsgObjectNotifyDamage &message) {
  bool isOwnerSet = false;
  if (m_comBehaviorPc == nullptr) {
    m_comBehaviorPc = behavior;
    isOwnerSet = true;
  }
  btl::BattleCharacter *character = GetBattleCharacter();
  if (character != nullptr) {
    character->NotifySufferDamage(message);
    if (isOwnerSet) {
      m_comBehaviorPc = nullptr;
    }
  }
}

void StateBattleBase::procMsgObjectNotifyDead(GfComBehaviorPc *behavior, fw::MessageObject *sender, MsgObjectNotifyDead &message) {
  bool isOwnerSet = false;
  if (m_comBehaviorPc == nullptr) {
    m_comBehaviorPc = behavior;
    isOwnerSet = true;
  }
  btl::BattleCharacter *character = GetBattleCharacter();
  if (character != nullptr) {
    int type = message.unknown08;
    if (type == DEAD_TYPE_UNKNOWN_4 && character->IsControlCharacter()) {
      btl::BattleGlobal::get()->unknown65df_7 = true;
    }
    if (!character->IsBlade()) {
      StateUtil::notifyDead(*behavior, message, type == DEAD_TYPE_UNKNOWN_4);
    }
    character->NotifyDead(message);
  }
  if (isOwnerSet) {
    m_comBehaviorPc = nullptr;
  }
}

void StateBattleBase::procMsgObjectNotifyHealHp(GfComBehaviorPc *behavior, fw::MessageObject *sender, MsgObjectNotifyHealHp &message) {
  if (message.unknown10 == 0) {
    StateUtil::notifyRevival(*behavior, message);
    MsgPcFieldRelaySurvive relay(&message);
    StateUtil::sendMessageToBuddy(*behavior, relay);
  }
}

bool StateBattleActionBase::Enter(GfComBehaviorPc *behavior, ai::State *previous) {
  STATE_ID state = static_cast<STATE_ID>(m_state);
  if (StateUtilBattle::IsBattleState(state)) {
    btl::BattleCharacter::ACTION_ID action = StateUtilBattle::ConversionStateToAction(state);
    GfPropertyBattle *property = GetBattleProperty();
    int param;
    if (action == btl::BattleCharacter::ACTION_ID_IDLE || action == btl::BattleCharacter::ACTION_ID_UNKNOWN_17) {
      param = property->unknown0c;
    } else {
      param = 0;
    }
    property->unknown0c = 0;
    GetBattleCharacter()->SetAction(action, false, true, param, 0.0f);
  }

  return true;
}

// Inferred role: the target handle of the character; a blade prefers its own target, then the one of its driver; original name unknown.
static GF_OBJ_HANDLE *unknown030(const btl::BattleCharacter &character) {
  if (character.IsBlade()) {
    if (character.unknown128 != unknown020) {
      return character.unknown128;
    }
    const btl::CharacterParameter *parameter = character.GetCharacterParameterConst(true);
    if (parameter != nullptr && parameter->unknown10 != unknown020) {
      return parameter->unknown10;
    }
  }
  return character.unknown120;
}

// Inferred role: whether the driver looks at its target during the action; original name unknown.
static bool unknown031(u8 action) {
  switch (action) {
  case 1:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 15:
  case 16:
  case 17:
  case 18:
    return true;
  }
  return false;
}

// Inferred role: sets the bit 6 of the flags at 0x110 in both arms; original name unknown.
static inline void unknown032(GfComPropertyPc &property, bool isOn) {
  if (isOn) {
    property.unknown110.unknown110_6 = true;
  } else {
    property.unknown110.unknown110_6 = false;
  }
}

// Inferred role: sets the bit 7 of the flags at 0x111 in both arms; original name unknown.
static inline void unknown034(GfComPropertyPc &property, bool isOn) {
  if (isOn) {
    property.unknown110.unknown111_7 = true;
  } else {
    property.unknown110.unknown111_7 = false;
  }
}

void StateBattleActionBase::AfterUpdate(btl::BattleCharacter *character, GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  character->AfterUpdate();
  if (info.unknown04 <= 0.000001f) {
    return;
  }
  GfComPropertyPc *property = GetProperty();
  GF_OBJ_HANDLE *handle = character->unknown118;
  GfStatusProperty *status = property->unknown10.get();
  status->unknown1b = btl::BattleGlobal::get()->unknown65df_0 || btl::BattleGlobal::get()->unknown5af0.unknown5b00.get() != nullptr || btl::SpAttackManager::get()->unknown08.get() != nullptr ||
                      btl::ChainAttackManager::get()->IsProc(true);

  const EnviromentSensor *sensor = property->getEnvSensor();
  bool isRunning = false;
  if (!(sensor->unknown24_1 && !(character->unknown10.y > sensor->m_verticalData.unknown70.unknown00 + 3.0f) && !character->unknownf90_1) &&
      (character->CheckAttackAction(static_cast<btl::BattleCharacter::ACTION_ID>(character->unknown107c), false) || btl::BladeChangeManager::get()->IsRegister(handle) ||
       (character->IsBlade() && btl::BladeArtsManager::get()->IsRegister(handle)) || btl::SpAttackManager::get()->IsRegister(handle))) {
    isRunning = true;
  }
  unknown032(*property, isRunning);

  if (character->unknownf94_0) {
    GF_OBJ_HANDLE *target = unknown030(*character);
    if (target != property->unknown18.get()->handle) {
      StateUtil::setTarget(*behavior, target);
    }
  }

  bool isWarpPosture = false;
  if (!character->unknownf8d_5) {
    property->unknown94 = character->unknownd94 * 30.0f;
    mm::Vec3 move;
    character->GetMoveDataPerSec(move);
    property->unknown90 = move.y;
    move.y = 0.0f;
    // The game reads z from move again, after it has stored x and y (0x710053d7a0).
    const mm::Vec3NA velocity = move;
    property->unknown80.x = velocity.x;
    property->unknown80.y = velocity.y;
    property->unknown80.z = move.z;
    property->m_battleProperty.unknown17 = !character->unknownf90_1;
  } else {
    fw::Transform &world = behavior->unknown08->getComponent<GfComTransform>()->unknown10->unknown003();
    world.unknown00 = character->unknown20;
    const mm::Quat &posture = character->unknowna0;
    mm::Quat &rotation = world.unknown10;
    if (character->unknownf8d_7) {
      rotation = posture;
      mm::Vec3 direction;
      btl::Misc::GetPostureDirection(posture, direction);
      character->TurnDirection(direction, true, false);
      isWarpPosture = true;
    } else {
      rotation.unknown012(character->unknownd94 * 0.5f);
    }
    if (character->unknownf8d_6) {
      property->unknown003(world, 2);
    } else {
      property->unknown003(world, 0);
    }
    if (character->IsControlCharacter()) {
      GfGamePlayerCamera::resetCameraBattleWarp();
    }
    character->ResetWarp();
  }
  if (!isWarpPosture && character->unknownf91_5) {
    anm::QsTransform locomotion;
    locomotion.unknown00 = mm::Vec4::zero;
    locomotion.unknown20 = mm::Vec4::unit;
    locomotion.unknown10 = character->unknown90;
    property->setLocomotion(locomotion);
  }

  StateUtil::setEnableGravity(*behavior, character->unknownf90_6);
  unknown034(*property, !character->IsSlide(true));
  StateUtil::setEnableFallDistChecker(*behavior, !character->unknownf90_1);

  if (character->IsControlCharacterGroup()) {
    f32 speed = property->m_battleProperty.unknown10;
    if (btl::BladeArtsManager::get()->IsRegister(handle) || btl::SpAttackManager::get()->IsRegister(handle)) {
      f32 rate = btl::BattleGlobal::get()->unknown858;
      if (rate > 0.000001f && speed != rate) {
        f32 lipSpeed = 1.0f / rate;
        if (lipSpeed > 1.0f) {
          lipSpeed = (lipSpeed - 1.0f) * 0.5f + 1.0f;
        }
        StateUtil::setLipSpeed(*behavior, lipSpeed);
        property->m_battleProperty.unknown10 = rate;
      }
    } else if (speed != 1.0f) {
      StateUtil::setLipSpeed(*behavior, 1.0f);
      property->m_battleProperty.unknown10 = 1.0f;
    }
  }

  u8 action = character->unknownf7c;
  bool isIdle = action == 1;
  StateUtil::setEnableLookIK(*behavior, unknown031(action));
  StateUtil::setEnableSpineIK(*behavior, isIdle || action == 6);
  StateUtil::setEnableDownIK(*behavior, character->unknownf90_1 && character->unknownf90_6 && character->unknownf7c < 2);

  f32 pitch;
  f32 yaw;
  int ikType = character->GetIKData(pitch, yaw);
  if (ikType != 0) {
    switch (ikType) {
    case 1:
      StateUtil::setEnableSpineRotate(*behavior, true, 0.5f);
      break;
    case 3:
      StateUtil::setEnableSpineRotate(*behavior, false, 0.5f);
      break;
    }
    StateUtil::setSpineRotateAngles(*behavior, pitch, yaw);
  }
}

void StateBattleActionBase::BeforeUpdate(btl::BattleCharacter *character, GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  character->BeforeUpdate(info);
  GfComPropertyPc *property = GetProperty();
  property->unknown007();
}

void StateBattleActionBase::Update(btl::BattleCharacter *character, GfComBehaviorPc *behavior, const fw::UpdateInfo &info) {
  character->Update();
  if (info.unknown04 <= 0.000001f) {
    return;
  }

  if (!character->unknownf8e_4 && !(character->unknownf8e_5 && character->unknownf8e_6) && m_state != STATE_ID_UNKNOWN_63) {
    if (GfGameManager::isPlayEvent()) {
      character->SetExitBattle(true, true);
    } else if (character->unknownd0.y <= 0.0f) {
      int isExit = 0;
      if (!character->IsBlade() || (!btl::BladeChangeManager::get()->IsRegister(character->unknown118) && !btl::ChainAttackManager::get()->IsProc(false))) {
        if (behavior->getProperty()->unknown114 == 3) {
          isExit = !character->unknownf90_3;
        }
      }

      GfComPropertyPc *property = GetProperty();
      // `== 1` here and the plain test below: with the plain test twice the game's second test (0x710053d288) is folded away (337 of 339 instructions).
      if (isExit == 1) {
        property->m_battleProperty.unknown18 = false;
      } else {
        bool isFall = property->m_battleProperty.unknown18;
        GfComEnvSensor *envSensor = behavior->unknown08->getComponent<GfComEnvSensor>();
        if (envSensor->m_envSensor.unknown24_2) {
          GfComTransform *transform = behavior->unknown08->getComponent<GfComTransform>();
          f32 height = transform->unknown001()->getSyncedWorldTransform().unknown00.y;
          if (!character->unknownf90_1 && character->unknownd0.y < 0.0f) {
            height += fminf(character->unknownd0.y * 0.25f, -2.0f);
          }
          isFall = height <= envSensor->m_envSensor.getDeadHeight();
        }
        property->m_battleProperty.unknown18 = isFall;

        if (isFall) {
          if (character->IsControlCharacter()) {
            character->SetFallDead();
          } else if (character->IsBlade()) {
            const btl::CharacterParameter *parameter = character->GetCharacterParameterConst(true);
            if (parameter != nullptr) {
              btl::BattleCharacter *buddy = btl::CharacterManager::get()->GetCharacterConst(parameter->unknown10);
              if (buddy != nullptr) {
                mm::Vec3 position(buddy->unknown10.x, buddy->unknown10.y, buddy->unknown10.z);
                f32 height = position.y;
                position.y = buddy->GetLandHeight();
                const f32 limit = parameter->unknown30 * 2.5f;
                if (buddy->unknownf90_1 || (!(height - position.y >= 5.0f) && !(buddy->unknown10c > -FLT_MAX && buddy->unknown10c - height >= limit))) {
                  if (character->SetWarp(position, buddy->IsControlCharacter(), 2.0f)) {
                    GetProperty()->m_battleProperty.unknown18 = false;
                  }
                }
              }
            }
          } else {
            btl::BattleCharacter *control = btl::CharacterManager::get()->GetControlCharacter();
            if ((control != nullptr && control->IsBattle()) || character->IsDead(0)) {
              bool isHigh = false;
              if (!control->unknownf90_1) {
                f32 land = control->GetLandHeight();
                isHigh = control->unknown10.y - land >= 5.0f;
              }
              if (!isHigh) {
                if (character->SetFallDead()) {
                  GetProperty()->m_battleProperty.unknown18 = false;
                }
              }
            } else {
              isExit = 1;
            }
          }
        }
      }

      if (isExit) {
        character->SetExitBattle(true, true);
      }
    }
  }

  if (!character->unknownf8e_4) {
    if (character->unknown10c9_0) {
      ChangeState(StateUtilBattle::ConversionActionToState(static_cast<btl::BattleCharacter::ACTION_ID>(character->unknown107c)), 0);
      GetBattleProperty();
      character->unknown10c9_0 = false;
    }
  } else {
    ChangeState(STATE_ID_UNKNOWN_2, 0);
  }
}

bool StateBattleActionBase::recieveMessage(void *owner, fw::MessageObject *sender, fw::Message &message) {
  if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777279) {
    ProcMessageAsmCallback(static_cast<GfComBehaviorPc *>(owner), sender, static_cast<MsgObjectNotifyAsmCallback &>(message));
  } else if (message.unknown00 == MSG_PC_BATTLE_UNKNOWN_16777227) {
    ProcMessageBattleEnd(static_cast<GfComBehaviorPc *>(owner), sender, static_cast<MsgPcBattleEnd &>(message));
  } else {
    return false;
  }

  return true;
}

void StateBattleActionBase::ProcMessageAsmCallback(GfComBehaviorPc *behavior, fw::MessageObject *sender, MsgObjectNotifyAsmCallback &message) {
  m_comBehaviorPc = behavior;
  GetBattleCharacter()->AsmCallback(message);
  m_comBehaviorPc = nullptr;
}

void StateBattleActionBase::ProcMessageBattleEnd(GfComBehaviorPc *behavior, fw::MessageObject *sender, MsgPcBattleEnd &message) {
  m_comBehaviorPc = behavior;
  GetBattleCharacter()->SetExitBattle(true, false);
  m_comBehaviorPc = nullptr;
}

} // namespace pc
} // namespace gf
