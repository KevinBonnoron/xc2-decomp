#include "gf/object/component/behavior/mob/gf_mob_state_move.h"

#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/field/gf_field_exec_cmd_turn.h"
#include "gf/field/gf_field_local_steer.h"
#include "gf/object/component/behavior/gf_com_behavior_mob.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_route_navi.h"
#include "gmk/gmk_squad.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {
namespace mob {

bool StateMove::isCondMatch(const GfComBehaviorMob &behavior) { return behavior.m_gmkRouteNavi != nullptr; }

void StateMove::enter(GfComBehaviorMob *behavior, ai::State *previous) {
  execEndSchedule(*behavior);
  behavior->init(true);
  unknown18.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior->unknown08)->unknownf8, "C_move"));
  unknown50 = &StateMove::seqUpdateMove;
}

void StateMove::leave(GfComBehaviorMob *behavior, ai::State *next) {}

void StateMove::update(GfComBehaviorMob *behavior, const fw::UpdateInfo &info) {
  // Ruling 8 (P4): repeats the statements of GfComBehaviorMob::isSquadMember() (gf_com_behavior_mob.cpp, also called out
  // of line by StateSquadMember::isCondMatch). The game inlines the body here (0x710052ff4c has no call and keeps the
  // incoming x1 and x2 for the seq call); calling it gives a bl and 40 instructions against the game's 41.
  if (behavior->m_gmkSquadNavi.unknown001() && behavior->m_gmkSquadNavi.unknown28 != 0) {
    reqState(STATE_ID_UNKNOWN_3);
  } else if (unknown50) {
    (this->*unknown50)(*behavior, info);
  }
}

void StateMove::seqUpdateMove(GfComBehaviorMob &behavior, const fw::UpdateInfo &info) {
  unknown18.update(info.unknown04);
  if (unknown18.isArmed() && !unknown18.unknown34) {
    return;
  }

  const mm::Vec3 &position = behavior.getPos();
  gmk::GmkRouteNavi *navi = behavior.m_gmkRouteNavi;
  if (navi != nullptr) {
    validateGmkRouteNaviConsideringGfLocalSteer(*navi, behavior.m_fieldLocalSteer, position);
    {
      gmk::GmkRouteNavi::UpdateInfo naviInfo;
      naviInfo.position = position;
      navi->update(naviInfo);
    }
    if (navi->m_createInfo.isValid() && navi->m_gmkAcc.isValid()) {
      behavior.unknown005() = navi->unknown90;
    }
    validateGmkRouteNaviConsideringGfLocalSteer(*navi, behavior.m_fieldLocalSteer, behavior.getPos());
    {
      const mm::Vec3 &next = behavior.getPos();
      gmk::GmkRouteNavi::UpdateInfo nextInfo;
      nextInfo.position = next;
      navi->update(nextInfo);
    }
    if (navi->m_createInfo.isValid() && navi->m_gmkAcc.isValid() && navi->unknown80) {
      behavior.unknown005() = navi->unknown90;
    }
  } else {
    gmk::AGmkBase *gmk = behavior.getBindedGmkInst();
    if (gmk != nullptr) {
      const mm::Vec3 &from = gmk->m_createBaseInfo.m_xform->unknown00;
      behavior.unknown005().x = from.x;
      behavior.unknown005().y = from.y;
      behavior.unknown005().z = from.z;
    }
    mm::Vec3 &goal = behavior.unknown005();
    mm::Vec3 difference = goal - position;
    if (difference.x * difference.x + difference.y * difference.y + difference.z * difference.z < 0.1f) {
      reqState(STATE_ID_UNKNOWN_0);
      GfComTransform *transform = behavior.unknown08->getComponent<GfComTransform>();
      transform->unknown001()->unknown003().unknown00 = goal;
      return;
    }
  }

  behavior.execTurnCmdToGoal();
  if (behavior.unknown250.unknown6c) {
    behavior.moveToGoal(info.unknown04);
  } else {
    behavior.init(false);
    unknown50 = &StateMove::seqWaitTurnEnd;
  }
}

void StateMove::seqWaitTurnEnd(GfComBehaviorMob &behavior, const fw::UpdateInfo &info) {
  if (behavior.unknown250.unknown6c) {
    behavior.init(true);
    unknown18.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior.unknown08)->unknownf8, "C_move"));
    unknown50 = &StateMove::seqUpdateMove;
  }
}

} // namespace mob
} // namespace gf
