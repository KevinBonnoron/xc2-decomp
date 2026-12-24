#include "gf/object/component/behavior/mob/gf_mob_state_idle.h"

#include <string.h>

#include "framework/object/updatable_object.h"
#include "fw/fw_update_info.h"
#include "gf/field/gf_field_local_steer.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/gf_com_behavior_mob.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_squad.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"

namespace gf {
namespace mob {

void StateIdle::enter(GfComBehaviorMob *behavior, ai::State *previous) {
  if (previous != nullptr) {
    execEndSchedule(*behavior);
  }

  GfComAsm *comAsm = behavior->unknown08->getComponent<GfComAsm>();
  const char *stateName = nullptr;
  if (comAsm != nullptr) {
    stateName = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
  }

  GfObjSetupMob *setup = GfObjUtil::getObjSetup<GfObjSetupMob>(static_cast<GfObj *>(behavior->unknown08)->unknownf8);
  if (stateName == nullptr || strcmp(setup->unknown6c.c_str(), stateName) != 0) {
    mm::mtl::FixStr<32> command(setup->unknown6c);
    command.unknown002(0) = 'C';
    unknown18.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj *>(behavior->unknown08)->unknownf8, command.c_str()));
  }
}

void StateIdle::leave(GfComBehaviorMob *behavior, ai::State *next) { execEndSchedule(*behavior); }

void StateIdle::update(GfComBehaviorMob *behavior, const fw::UpdateInfo &info) {
  if (unknown18.unknown00 != unknown020 && !unknown18.unknown08.empty()) {
    unknown18.update(info.unknown04);
    if (!unknown18.unknown34) {
      return;
    }

    if (unknown18.unknown35) {
      behavior->init(false);
    }
  }

  gmk::AGmkBase *gmk = behavior->getBindedGmkInst();
  mm::Vec3 home;
  if (gmk != nullptr) {
    home = gmk->m_createBaseInfo.m_xform->unknown00;
  } else {
    home = behavior->getPos();
  }

  // Ruling 8 (P4): as mob::StateMove::update, repeats the statements of GfComBehaviorMob::isSquadMember(), which the game inlines here and calls out of line from
  // StateSquadMember::isCondMatch.
  if (behavior->m_gmkSquadNavi.unknown001() && behavior->m_gmkSquadNavi.unknown28 != 0) {
    reqState(STATE_ID_UNKNOWN_3);
  } else if (behavior->isStateCondMatch(STATE_ID_UNKNOWN_4)) {
    reqState(STATE_ID_UNKNOWN_4);
  } else if (behavior->isStateCondMatch(STATE_ID_UNKNOWN_2)) {
    reqState(STATE_ID_UNKNOWN_2);
  } else if (behavior->isStateCondMatch(STATE_ID_UNKNOWN_1)) {
    mm::Vec3 diff = home - behavior->getPos();
    if (diff.unknown005(diff) > 0.000001f) {
      reqState(STATE_ID_UNKNOWN_1);
    }
  }
}

} // namespace mob
} // namespace gf
