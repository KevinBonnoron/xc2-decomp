#include "gf/object/component/behavior/npc/gf_npc_state_talk.h"

#include <math.h>

#include "ai/ai_state.h"
#include "bdat.h"
#include "framework/coli/coli_object.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_develop.h"
#include "gf/data/gf_data_map.h"
#include "gf/field/gf_field_exec_cmd_turn.h"
#include "gf/field/gf_field_local_steer.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/game/talk/gf_game_talk.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_achiev.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "mm_math/mm_mat44.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gf {
namespace npc {

// Inferred role: rows of BDAT_FLD_WILDCARD_DATA holding the talk bonus develop points of each develop level; original name unknown.
static const int unknown002[DEVELOP_LEVEL_UNKNOWN_5 + 1] = {70, 46, 47, 48, 49, 50};

enum {
  STATS_UNKNOWN_23 = 23, // Inferred role: stats talk bonus; original name unknown.
};

StateTalk::StateTalk() : unknown18(), unknown50(nullptr), unknown60(false) {}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Used by StateTalk::enter (0x7100538ca0), the only game function that builds a GfSetupPfTalk. The game loads the event, the handle and the object field first and
// then stores the three members next to each other (ldr x9, [x20, #8]; ldrh w8, [x20, #176]; ldr x9, [x9, #248]; str w8, [sp, #8]; str x9, [sp, #16]; str wzr, [sp, #24]).
// Member assignments in the function (all six orders, with and without an object local, aggregate initialisation) interleave the loads and stores; a helper that
// takes the values gives the game's code (59 instructions).
static GfSetupPfTalk makeTalk(int event, GF_OBJ_HANDLE *handle) {
  GfSetupPfTalk talk;
  talk.unknown00 = event;
  talk.m_GF_OBJ_HANDLE = handle;
  talk.unknown10 = 0;
  return talk;
}

void StateTalk::enter(GfComBehaviorNpc *behavior, ai::State *previous) {
  if (previous != nullptr) {
    unknown60 = previous->m_state == npc::STATE_ID_UNKNOWN_0;
  }
  GfComAsm *comAsm = behavior->getComAsm();
  if (comAsm != nullptr) {
    comAsm->execCmd("C_walkend", ANIM_LAYER_UNKNOWN_0);
  }
  gmk::AGmkBase *gmkInst = behavior->getBindedGmkInst();
  if (gmkInst != nullptr) {
    GfSetupPfTalk talk = makeTalk(behavior->m_bdatInfo.unknown18, static_cast<GfObj *>(behavior->unknown08)->unknownf8);
    talk.unknown14 = static_cast<u8>(Bdat::getValCheck(gmkInst->getBindedBdatFp(), "NpcTurn", gmkInst->m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_1));
    if (talk.unknown14 == 0) {
      execEndSchedule(*behavior);
    }
    GfPlayFactory::createTalk(talk);
  }
  setCollideNpcMob(false);
  behavior->init(false);
  unknown50 = &StateTalk::seqWaitTalkEnd;
}

void StateTalk::leave(GfComBehaviorNpc *behavior, ai::State *next) { setCollideNpcMob(true); }

void StateTalk::update(GfComBehaviorNpc *behavior, const fw::UpdateInfo &info) {
  if (unknown50) {
    (this->*unknown50)(*behavior, info);
  }
}

void StateTalk::seqWaitTalkEnd(GfComBehaviorNpc &behavior, const fw::UpdateInfo &info) {
  unknown18.update(info.unknown04);
  if (behavior.unknown100) {
    return;
  }

  if (behavior.m_bdatInfo.isIconTalkBonus()) {
    behavior.m_bdatInfo.setTalkBonusFlag();
    u32 zone = GfGameManager::getMapZoneID();
    int row = unknown002[GfDataDevelop::getLevel(zone)];
    u32 point = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_WILDCARD_DATA), 1, row, gmk::BDAT_TYPE_UNKNOWN_2).valueU16;
    if (point != 0) {
      u8 mapZone = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_MAPLIST), "zone", GfGameManager::getMapID(), gmk::BDAT_TYPE_UNKNOWN_1);
      if (mapZone) {
        SCOM_ADD_DEVELOP::create(zone, point);
      } else {
        for (u32 nation = NATION_UNKNOWN_1; nation <= NATION_UNKNOWN_8; nation++) {
          if (GfDataMap::isArcadiaDestroy() && nation == NATION_UNKNOWN_6) {
            continue;
          }
          SCOM_ADD_DEVELOP::create(nation, point);
        }
      }
    }
    SCOM_ACHIEV_INC::addTotalCount(STATS_UNKNOWN_23, 1);
    SCOM_ACHIEV_INC::create(STATS_UNKNOWN_23, 1, 0);
  }

  if (unknown60) {
    gmk::AGmkBase *gmkInst = behavior.getBindedGmkInst();
    if (gmkInst != nullptr) {
      mm::Mat44 matrix;
      gmkInst->getMatrix(matrix, true);
      behavior.execTurnCmd(atan2f(matrix.rows[2][0], matrix.rows[2][2]));
    }
    unknown50 = &StateTalk::seqWaitTurnEnd;
  } else {
    reqState(STATE_ID_UNKNOWN_0);
  }
}

void StateTalk::setCollideNpcMob(bool isCollide) {
  for (u32 i = 0; i < 3; i++) {
    setCollideNpcMob(GfGameParty::getHandleDriver(i), isCollide);
    setCollideNpcMob(GfGameParty::getHandleBlade(i, -1), isCollide);
  }
}

void StateTalk::setCollideNpcMob(GF_OBJ_HANDLE *handle, bool isCollide) {
  GfObjAcc acc(handle);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    GfComCollider *collider = obj->getComponent<GfComCollider>();
    if (collider != nullptr) {
      for (fw::ColiObject *&coli : collider->unknown18) {
        if (coli != nullptr) {
          u32 flag = coli->getHitMaterialFlag();
          if (isCollide) {
            flag |= 0x40000;
          } else {
            flag &= ~0x40000;
          }
          coli->setHitMaterialFlag(flag);
        }
      }
    }
  }
}

void StateTalk::seqWaitTurnEnd(GfComBehaviorNpc &behavior, const fw::UpdateInfo &info) {
  if (behavior.unknown2e0.unknown6c) {
    reqState(STATE_ID_UNKNOWN_0);
  }
}

} // namespace npc
} // namespace gf
