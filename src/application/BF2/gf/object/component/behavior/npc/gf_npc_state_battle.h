#pragma once
#include <new> // IWYU pragma: keep

#include "bdat.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/field/gf_field_exec_cmd.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/component/enemy/gf_enemy_state_battle.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/scom/gf_scom_obj.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ai {
class State;
} // namespace ai

namespace gf {

class GfComAsm;

namespace npc {

template <typename T> class StateBattle : public GfStateBase {
public:
  StateBattle() : unknown18(), unknown50(nullptr), unknown60(0.0f) {}
  static ai::State *create(void *buffer) { return new (buffer) StateBattle; }
  const char *getName() const override { return "StateBattle"; }
  void onEnter(void *owner, ai::State *previous) override;
  void onLeave(void *owner, ai::State *next) override;
  void onStep(void *owner, const void *param) override;
  static bool isCondMatch(const T &behavior);
  static bool findGoalPos(mm::Vec3 &position, const T &behavior);
  void seqApplyBattleMot(T &behavior, const fw::UpdateInfo &info);
  void seqTurnPc(T &behavior, const fw::UpdateInfo &info);
  void seqUpdateBattleMot(T &behavior, const fw::UpdateInfo &info);
  void seqWaitTurnEnd(T &behavior, const fw::UpdateInfo &info);
  void seqUpdateMove(T &behavior, const fw::UpdateInfo &info);

  TFieldExecCmd<GfComAsm> unknown18;                           // Inferred role: asm command; original member name unknown.
  void (StateBattle::*unknown50)(T &, const fw::UpdateInfo &); // Inferred role: sequence; original member name unknown.
  f32 unknown60;                                               // Inferred role: time in the move sequence, destroyed after 2 seconds; original member name unknown.
};

// 1.0.0: 0x710052cb78 (Mob) and 0x710053537c (Npc), 44 instructions. The two arms of the battle reaction test are separate branches with their own copy of the distance test: with one `||` condition
// or early returns the shared `mov w0, wzr` block and the epilogue are laid out after the body (45 instructions).
template <typename T> bool StateBattle<T>::isCondMatch(const T &behavior) {
  if (GfGameManager::isBattle()) {
    if (gmk::isPlayerExist()) {
      if (behavior.unknown008() == 0) {
        GfObjAcc acc(static_cast<GfObj *>(behavior.unknown08)->unknownf8);
        const mm::Vec3 &position = acc.getWorldTransform().unknown00;
        mm::Vec3 delta = gmk::getPlayerPos() - position;
        return !(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 625.0f);
      } else if (behavior.unknown007() != 0) {
        GfObjAcc acc(static_cast<GfObj *>(behavior.unknown08)->unknownf8);
        const mm::Vec3 &position = acc.getWorldTransform().unknown00;
        mm::Vec3 delta = gmk::getPlayerPos() - position;
        return !(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 625.0f);
      }
    }
  }
  return false;
}

template <typename T> void StateBattle<T>::onLeave(void *owner, ai::State *next) {}

template <typename T> void StateBattle<T>::onStep(void *owner, const void *param) {
  unknown18.update(static_cast<const fw::UpdateInfo *>(param)->unknown04);
  if (unknown50) {
    (this->*unknown50)(*static_cast<T *>(owner), *static_cast<const fw::UpdateInfo *>(param));
  }
}

template <typename T> void StateBattle<T>::onEnter(void *owner, ai::State *previous) {
  T &behavior = *static_cast<T *>(owner);
  behavior.init(true);
  u16 motion = behavior.unknown007();
  unknown50 = motion != 0 ? &StateBattle::seqApplyBattleMot : &StateBattle::seqTurnPc;
  if (motion != 0 && behavior.unknown008() != 2) {
    // The game calls it and drops the result, likely the argument of a debug message removed from the release build.
    behavior.getBindedGmkInst();
  }
  unknown60 = 0.0f;
}

template <typename T> void StateBattle<T>::seqApplyBattleMot(T &behavior, const fw::UpdateInfo &info) {
  const char *command = reinterpret_cast<const char *>(Bdat::getValCheck(Bdat::getFP("FLD_NpcMobMotionId"), "cmdName", behavior.unknown007(), gmk::BDAT_TYPE_UNKNOWN_7));
  unknown18.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, command));
  unknown50 = &StateBattle::seqUpdateBattleMot;
}

template <typename T> void StateBattle<T>::seqUpdateBattleMot(T &behavior, const fw::UpdateInfo &info) {
  if (!GfGameManager::isBattle()) {
    reqState(STATE_ID_UNKNOWN_0);
  }
}

// 0x7100538000 to 0x71005382b8 (Npc) and 0x710052eed8 to 0x710052f158 (Mob): the game calls findGoalPos of the Npc state (0x71005380b8) and inlines it, and execTurnCmdToPos, in the Mob state.
template <typename T> bool StateBattle<T>::findGoalPos(mm::Vec3 &position, const T &behavior) {
  if (!gmk::isPlayerExist()) {
    return false;
  }
  const mm::Vec3 &current = behavior.getPos();
  mm::Vec3 direction = current - gmk::getPlayerPos();
  direction.unknown001();
  direction *= 100.0f;
  position = current + direction;
  return true;
}

template <typename T> void StateBattle<T>::seqTurnPc(T &behavior, const fw::UpdateInfo &info) {
  if (gmk::isPlayerExist()) {
    mm::Vec3 goal;
    if (findGoalPos(goal, behavior)) {
      behavior.unknown005() = goal;
      behavior.execTurnCmdToPos(goal);
      unknown50 = &StateBattle::seqWaitTurnEnd;
    }
  }
}

template <typename T> void StateBattle<T>::seqWaitTurnEnd(T &behavior, const fw::UpdateInfo &info) {
  if (behavior.unknown004().unknown6c) {
    unknown18.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_move"));
    unknown50 = &StateBattle::seqUpdateMove;
  }
}

template <typename T> void StateBattle<T>::seqUpdateMove(T &behavior, const fw::UpdateInfo &info) {
  if (!unknown18.unknown34) {
    return;
  }
  if (unknown18.unknown35) {
    behavior.unknown013().setSpeedKmph(behavior.unknown013().unknown0c, 1.0f);
    behavior.init(true);
  }
  if (GfGameManager::isBattle()) {
    if (behavior.unknown008() != 0) {
      return;
    }
    mm::Vec3 goal;
    if (findGoalPos(goal, behavior)) {
      behavior.unknown005() = goal;
    }
    behavior.moveToGoal(info.unknown04);
    unknown60 += info.unknown04;
    if (unknown60 > 2.0f) {
      SCOM_DESTROY_GAME_OBJ::create(static_cast<GfObj *>(behavior.unknown08)->unknownf8, 1.0f, false);
    }
  } else {
    reqState(STATE_ID_UNKNOWN_1);
    behavior.unknown013().setSpeedKmph(behavior.unknown013().unknown08, 1.0f);
  }
}

} // namespace npc
} // namespace gf
