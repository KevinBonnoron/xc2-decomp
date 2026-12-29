#include "gf/object/component/enemy/gf_enemy_state_field_walk.h"

#include <math.h>
#include <string.h>

#include "anm/anm_qs_transform.h"
#include "bdat.h"
#include "framework/object/updatable_object.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/field/gf_field_exec_cmd_turn.h"
#include "gf/field/gf_field_local_steer.h"
#include "gf/field/gf_field_move_speed.h"
#include "gf/field/gf_field_pitch_roll_controller.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/enemy/gf_behavior_enemy_field.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_enemy_state_id.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_route.h"
#include "gmk/gmk_route_navi.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/rtti.h"

namespace gf {
namespace enemy {

// Inferred role: commands played at a route point, indexed by the type of the route point; original name unknown.
static const struct {
  const char *name[7];
} unknown002 = {{nullptr, nullptr, "C_uniqueA", "C_uniqueB", "C_specialA_00", "C_specialB_00", nullptr}};

// Inferred role: row of BDAT_FLD_WILDCARD_DATA holding the interval between two move speed lotteries; original name unknown.
static const int unknown003 = 0x34;

bool StateFieldWalk::isCondMatch(const GfComBehaviorEnemy &behavior) {
  gmk::AGmkBase *gmkInst = behavior.getBindedGmkInst();
  return gmkInst != nullptr && static_cast<u32>(gmkInst->getGmkType()) <= gmk::GMK_TYPE_ROUTED_ENEMY;
}

void StateFieldWalk::update(GfComBehaviorEnemy *behavior, const fw::UpdateInfo &info) {
  if (behavior->isStateCondMatch(STATE_ID_UNKNOWN_14)) {
    reqState(STATE_ID_UNKNOWN_14);
    return;
  }

  gmk::GmkRouteNavi *navi = behavior->m_behaviorEnemyField.getGmkRouteNavi();
  if (navi != nullptr) {
    unknown84 = navi->unknowna0;
  }

  if (unknown58) {
    (this->*unknown58)(*behavior, info);
  }

  validateMoveSpeed(*behavior);
  if (canLotteryMoveSpeed(*behavior)) {
    unknown9c = info.unknown04 + unknown9c;
    if (unknown98 <= unknown9c) {
      unknown9c = 0.0f;
      u32 stateId = behavior->getNextFieldStateId();
      behavior->m_behaviorEnemyField.applyFieldMoveSpeed((stateId & ~1) == STATE_ID_UNKNOWN_10 ? GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_2 : GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_1, *behavior);
    }
  }
}

void StateFieldWalk::leave(GfComBehaviorEnemy *behavior, ai::State *next) { behavior->unknown54e1 = false; }

bool StateFieldWalk::has_move_fly_ON() const { return (unknown18 >> 5) & 1; }

bool StateFieldWalk::canLotteryMoveSpeed(GfComBehaviorEnemy &behavior) const {
  gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
  bool result = false;
  if (navi != nullptr) {
    if (navi->m_gmkAcc.m_aGmkBase == nullptr) {
      result = false;
    } else {
      result = unknown18 == 0;
    }
  }

  return result;
}

void StateFieldWalk::updateRouteNavi(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
  if (navi != nullptr) {
    const mm::Vec3 &position = behavior.getTransform().unknown00;
    validateGmkRouteNaviConsideringGfLocalSteer(*navi, behavior.m_behaviorEnemyField.m_fieldLocalSteer, position);
    gmk::GmkRouteNavi::UpdateInfo updateInfo;
    updateInfo.position = position;
    navi->update(updateInfo);
    behavior.m_behaviorEnemyField.unknownc0 = navi->unknown90;
  }
}

void StateFieldWalk::enter(GfComBehaviorEnemy *behavior, ai::State *previous) {
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_ENACT_MOVE);
  GfObjSetupEnemy *setup = mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(static_cast<GfObj *>(behavior->unknown08)->unknownf8)->unknown30);
  unknown18 = Bdat::getValCheck(bdat, "actMove_Atr", setup->unknowna8, 1);
  void (StateFieldWalk::*seq)(GfComBehaviorEnemy &, const fw::UpdateInfo &) = &StateFieldWalk::seqInitGoalPos;
  gmk::AGmkBase *gmkInst = behavior->getBindedGmkInst();
  if (gmkInst != nullptr && gmkInst->getGmkType() == gmk::GMK_TYPE_ROUTED_ENEMY) {
    gmk::GmkRoutedEnemy *routedEnemy = static_cast<gmk::GmkRoutedEnemy *>(gmkInst);
    if (!routedEnemy->isClosed() && (routedEnemy->getData()->unknown0c & gmk::GmkRoute::FLAG_UNKNOWN_3)) {
      unknown19 = true;
      gmk::GmkRouteNavi *navi = behavior->m_behaviorEnemyField.getGmkRouteNavi();
      seq = navi != nullptr && routedEnemy->isPopPointRouteEnd(*navi) ? &StateFieldWalk::seqIdleInfinit : &StateFieldWalk::seqInitGoalPos;
    }
  }

  unknown98 = gmk::unknown921(unknown003);
  validateMoveSpeed(*behavior);
  unknown58 = seq;
}

void StateFieldWalk::seqIdleInfinit(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) { unknown20.update(info.unknown04); }

// Inferred role: test for either command of a route point motion pair (unique A/B or special A/B); original name unknown.
static inline bool unknown004(u32 type, u32 first) { return type == first || type == first + 1; }

void StateFieldWalk::seqWaitSpecialEndAtRoutePoint(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  if (unknown004(unknown90, 4)) {
    behavior.extractLoco();
  }

  unknown20.update(info.unknown04);
  if (unknown20.unknown34) {
    if (unknown004(unknown90, 4)) {
      unknown58 = &StateFieldWalk::seqWaitSyncLoco;
    } else {
      behavior.execTurnCmdToGoal();
      unknown58 = &StateFieldWalk::seqWaitTurnEnd;
    }
  }
}

void StateFieldWalk::validateMoveSpeed(GfComBehaviorEnemy &behavior) {
  u32 moveSpeed = 1;
  if (has_move_fly_ON()) {
    f32 pitch = behavior.m_behaviorEnemyField.m_fieldPitchRollController.unknown28;
    if (pitch > 5.0f * mm::DEG_TO_RAD) {
      moveSpeed = 3;
    }

    if (pitch < -10.0f * mm::DEG_TO_RAD) {
      moveSpeed = 2;
    }
  }

  if (unknown1c != moveSpeed) {
    unknown1c = moveSpeed;
    switch (moveSpeed) {
    case 1: {
      GfBehaviorEnemyField::MoveSpeed speed = GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_1;
      if ((m_state & ~1) == STATE_ID_UNKNOWN_10) {
        speed = GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_2;
      }

      behavior.m_behaviorEnemyField.applyFieldMoveSpeed(speed, behavior);
      break;
    }
    case 2:
      behavior.m_behaviorEnemyField.applyFieldMoveSpeed(STATE_ID_UNKNOWN_9, behavior);
      break;
    case 3:
      behavior.m_behaviorEnemyField.applyFieldMoveSpeed(STATE_ID_UNKNOWN_11, behavior);
      break;
    }
  }
}

void StateFieldWalk::seqWaitTurnEnd(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  if (behavior.unknown53f0.unknown6c) {
    unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_move"));
    unknown58 = &StateFieldWalk::seqUpdateMove;
    behavior.m_behaviorEnemyField.applyFieldMoveSpeed(
        GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_0, (m_state & ~1) == STATE_ID_UNKNOWN_10 ? GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_2 : GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_1, behavior);
  }
}

void StateFieldWalk::seqInitGoalPos(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  updateRouteNavi(behavior, info);
  if (behavior.m_behaviorEnemyField.isArrivedToGoal()) {
    unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_move"));
    unknown58 = &StateFieldWalk::seqUpdateMove;
  } else {
    behavior.execTurnCmdToGoal();
    unknown58 = &StateFieldWalk::seqWaitTurnEnd;
  }
}

void StateFieldWalk::pollToShiftLandingSeq(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  GfComAsm *comAsm = behavior.unknown08->getComponent<GfComAsm>();
  if (comAsm != nullptr && behavior.isFly()) {
    gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
    if (navi != nullptr && unknown90 == 6 && navi->m_gmkAcc.m_aGmkBase != nullptr) {
      mm::Vec3 position;
      if (navi->getRoute()->getRoutePointPos(position, unknown84)) {
        behavior.m_behaviorEnemyField.unknownc0 = position;
        if (navi->isArrived(position, behavior.getTransform().unknown00)) {
          unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_idle"));
          unknown58 = &StateFieldWalk::seqWaitToIdle;
          behavior.unknown54e1 = true;
        }
      }
    }
  }
}

void StateFieldWalk::seqUpdateMove(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (!unknown20.unknown34) {
    return;
  }

  behavior.execTurnCmdToGoal();
  if (!behavior.unknown53f0.unknown6c) {
    unknown58 = &StateFieldWalk::seqWaitTurnEnd;
    return;
  }

  updateRouteNavi(behavior, info);
  gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
  if (navi != nullptr && unknown84 != navi->unknowna0) {
    const gmk::GmkRoute *route = navi->getRoute();
    if (!unknown19) {
      if (route != nullptr) {
        const gmk::GmkRoutePoint *point = route->getRoutePoint(unknown84);
        if (point != nullptr && (point->getData()->unknown1c & gmk::GmkRoutePoint::FLAG_UNKNOWN_1)) {
          const gmk::GmkRoutePoint::Data *data = point->getData();
          unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_walkend"));
          unknown88 = (data->unknown1c & gmk::GmkRoutePoint::FLAG_UNKNOWN_2) != 0;
          unknown8c = data->unknown20;
          unknown90 = data->unknown28;
          unknown94 = data->unknown24;
          unknown58 = &StateFieldWalk::seqWaitToIdleAtRoutePoint;
        }
      }
    } else {
      if (route != nullptr) {
        int pointNum = route->getRoutePointNum();
        if (unknown84 == 0 || unknown84 == pointNum - 1) {
          unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_walkend"));
          unknown58 = &StateFieldWalk::seqIdleInfinit;
        }
      }
    }
  }

  pollToShiftLandingSeq(behavior, info);
  behavior.m_behaviorEnemyField.moveToGoal(info.unknown04);
}

void StateFieldWalk::seqWaitTurnEndAtRoutePoint(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  if (behavior.unknown53f0.unknown6c) {
    if (unknown90 != 1 && unknown002.name[unknown90] != nullptr) {
      unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, unknown002.name[unknown90]));
    }

    unknown68 = 0.0f;
    unknown58 = &StateFieldWalk::seqPlayMotAtRoutePoint;
  }
}

void StateFieldWalk::seqPlayMotAtRoutePoint(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (!unknown20.unknown34) {
    return;
  }

  if (unknown004(unknown90, 2)) {
    GfComAsm *comAsm = behavior.unknown08->getComponent<GfComAsm>();
    if (comAsm != nullptr) {
      const char *stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
      if (stateName != nullptr && strcmp(stateName, "S_idle") != 0) {
        return;
      }
    }
  } else {
    if (unknown004(unknown90, 4)) {
      behavior.extractLoco();
    }
    if (unknown94 == 0.0f) {
      return;
    }
    unknown68 += info.unknown04;
    if (unknown68 < unknown94) {
      return;
    }
  }

  const char *name = unknown002.name[unknown90];
  if (name != nullptr) {
    unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, name));
    unknown58 = &StateFieldWalk::seqWaitSpecialEndAtRoutePoint;
  } else {
    behavior.execTurnCmdToGoal();
    unknown58 = &StateFieldWalk::seqWaitTurnEnd;
  }
  updateRouteNavi(behavior, info);
}

void StateFieldWalk::seqLandingIdle(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown68 = info.unknown04 + unknown68;
  if (!behavior.unknown54e2 && unknown68 < unknown94) {
    return;
  }

  unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_specialA_02"));
  unknown58 = &StateFieldWalk::seqWaitTakeOffEnd;
}

// 0x7100510d68 (181 instructions): when the navi or its route is missing the take-off branch falls into the locomotion update (the game's null tests at 0x7100510e0c and 0x7100510e14 jump to
// 0x7100510edc, with the state name tests at 0x7100510de8 and 0x7100510dfc); the position is `getPosition() + offset` (with `position += offset` the operands of the three fadd are swapped, 7 lines).
void StateFieldWalk::seqWaitTakeOffEnd(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (!unknown20.unknown34) {
    return;
  }

  GfObj *obj = static_cast<GfObj *>(behavior.unknown08);
  GfComAsm *comAsm = obj->getComponent<GfComAsm>();
  const char *stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
  if (stateName != nullptr && strcmp("S_specialA_02", stateName) != 0) {
    gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
    if (navi != nullptr && navi->getRoute() != nullptr) {
      gmk::GmkRouteNavi::InitResult result;
      navi->init(result, navi->unknowna0, 0.0f);
      behavior.m_behaviorEnemyField.unknownc0 = result.position;
      unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_move"));
      unknown58 = &StateFieldWalk::seqUpdateMove;
      behavior.m_behaviorEnemyField.m_fieldPitchRollController.unknown30 = false;
      behavior.unknown54e1 = false;
      behavior.m_behaviorEnemyField.applyFieldMoveSpeed(
          GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_0, (m_state & ~1) == STATE_ID_UNKNOWN_10 ? GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_2 : GfBehaviorEnemyField::MOVE_SPEED_UNKNOWN_1, behavior);
      unknown90 = 0;
      return;
    }
  }

  GfComTransform *transform = obj->getComponent<GfComTransform>();
  const anm::QsTransform &locomotion = comAsm->getLocomotion();
  f32 speed = comAsm->getSpeed(ANIM_LAYER_UNKNOWN_0);
  mm::Vec3 move = transform->getRotation().rotate(mm::Vec3(locomotion.unknown00.x, locomotion.unknown00.y, locomotion.unknown00.z));
  mm::Vec3 offset(speed * move.x, speed * move.y, speed * move.z);
  mm::Vec3 position = transform->getPosition() + offset;
  transform->setPosition(position);
}

void StateFieldWalk::seqWaitSyncLoco(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  behavior.extractLoco();
  GfObjAcc acc(static_cast<GfObj *>(behavior.unknown08)->unknownf8);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    GfComAsm *comAsm = obj->getComponent<GfComAsm>();
    if (comAsm != nullptr) {
      const char *stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
      if (stateName == nullptr) {
        return;
      }

      if (strcmp(stateName, "S_idle") != 0) {
        return;
      }

      gmk::GmkRouteNavi *navi = behavior.m_behaviorEnemyField.getGmkRouteNavi();
      if (navi != nullptr) {
        navi->updateNextPos();
      }
    }
  }

  behavior.execTurnCmdToGoal();
  unknown58 = &StateFieldWalk::seqWaitTurnEnd;
}

void StateFieldWalk::seqWaitToIdle(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (unknown20.unknown34) {
    unknown20.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_specialA_00"));
    unknown58 = &StateFieldWalk::seqMoveToBeginLanding;
    behavior.m_behaviorEnemyField.m_fieldPitchRollController.unknown30 = true;
    behavior.m_behaviorEnemyField.m_enemyFieldMoveSpeed.setSpeedKmph(behavior.m_behaviorEnemyField.m_enemyFieldMoveSpeed.unknown08, 0.0f);
  }
}

// 0x710051084c (289 instructions): the final position update must be `position = getPosition(); position += Vec3(offset * ratio ...); setPosition(position)`; `delta + position`
// (also with the reference dropped or the operands swapped) gives the operands of the last fmul/fadd in the other order (6 lines, then 20).
void StateFieldWalk::seqMoveToBeginLanding(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (!unknown20.unknown34) {
    return;
  }

  if (unknown20.unknown35) {
    GfObj *obj = static_cast<GfObj *>(behavior.unknown08);
    f32 time = 1.0f;
    GfComAsm *comAsm = obj->getComponent<GfComAsm>();
    comAsm->setLocalTime(0.0f, ANIM_LAYER_UNKNOWN_0);
    comAsm->setSpeed(1.0f, ANIM_LAYER_UNKNOWN_0);
    const char *stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
    anm::QsTransform locomotion;
    if (stateName != nullptr) {
      if (comAsm->getPlaybackTime(stateName, &time)) {
        if (time < 0.000001f) {
          time = 1.0f;
        }
      } else {
        time = 1.0f;
      }

      if (!comAsm->getLocomotionReference(stateName, time, &locomotion)) {
        locomotion.unknown00 = mm::Vec4::zero;
        locomotion.unknown10 = mm::Quat::identity;
        locomotion.unknown20 = mm::Vec4::unit;
      }
    }

    GfObjAcc acc(obj);
    mm::Vec3 move = acc.getWorldTransform().unknown10.rotate(mm::Vec3(locomotion.unknown00.x, locomotion.unknown00.y, locomotion.unknown00.z));
    mm::Vec3 remaining = behavior.m_behaviorEnemyField.unknownc0 - behavior.getTransform().unknown00;
    f32 ratioX = 1.0f;
    if (fabsf(move.x) > 0.000001f) {
      ratioX = remaining.x / move.x;
    }
    unknown70.x = ratioX;
    f32 ratioY = 1.0f;
    if (fabsf(move.y) > 0.000001f) {
      ratioY = remaining.y / move.y;
    }
    unknown70.y = ratioY;
    f32 ratioZ = 1.0f;
    if (fabsf(move.z) > 0.000001f) {
      ratioZ = remaining.z / move.z;
    }
    unknown70.z = ratioZ;
  }

  GfObj *obj = static_cast<GfObj *>(behavior.unknown08);
  GfComAsm *comAsm = obj->getComponent<GfComAsm>();
  const char *stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
  if (stateName == nullptr || strcmp("S_specialA_00", stateName) == 0) {
    GfComTransform *transform = obj->getComponent<GfComTransform>();
    const anm::QsTransform &locomotion = comAsm->getLocomotion();
    f32 speed = comAsm->getSpeed(ANIM_LAYER_UNKNOWN_0);
    mm::Vec3 move = transform->getRotation().rotate(mm::Vec3(locomotion.unknown00.x, locomotion.unknown00.y, locomotion.unknown00.z));
    mm::Vec3 offset(speed * move.x, speed * move.y, speed * move.z);
    mm::Vec3 position = transform->getPosition();
    position += mm::Vec3(offset.x * unknown70.x, offset.y * unknown70.y, offset.z * unknown70.z);
    transform->setPosition(position);
  } else {
    unknown68 = 0.0f;
    unknown58 = &StateFieldWalk::seqLandingIdle;
  }
}

void StateFieldWalk::seqWaitToIdleAtRoutePoint(GfComBehaviorEnemy &behavior, const fw::UpdateInfo &info) {
  unknown20.update(info.unknown04);
  if (unknown20.unknown34) {
    if (unknown88) {
      behavior.execTurnCmdAccurately(unknown8c);
    }

    unknown58 = &StateFieldWalk::seqWaitTurnEndAtRoutePoint;
  }
}

} // namespace enemy
} // namespace gf
