#include "gmk/gmk_npc/gmk_npc_manager.h"

#include "bdat.h"
#include "framework/memory/framework_memory.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_time.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_list.h"

namespace gmk {

int GmkNpcManager::getNpcIdInfoIdxFromNpcId(int npcId) {
  u8 *chrDr = gf::GfDataBdat::getFP(gf::BDAT_CHR_DR);
  u8 *chrBl = gf::GfDataBdat::getFP(gf::BDAT_CHR_BL);
  u8 *npcList = gf::GfDataBdat::getFP(gf::BDAT_RSC_NPC_LIST);
  if (Bdat::getIdTop(chrDr) <= npcId && npcId < Bdat::getIdTop(chrDr) + Bdat::getIdCount(chrDr)) {
    return npcId - Bdat::getIdTop(chrDr);
  }
  if (Bdat::getIdTop(chrBl) <= npcId && npcId < Bdat::getIdTop(chrBl) + Bdat::getIdCount(chrBl)) {
    return Bdat::getIdCount(chrDr) + npcId - Bdat::getIdTop(chrBl);
  }
  int drCount = Bdat::getIdCount(chrDr);
  int blCount = Bdat::getIdCount(chrBl);
  int listTop = Bdat::getIdTop(npcList);
  return drCount + npcId + blCount - listTop;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Tells whether the game condition of an NPC group lets it pop, for GmkNpcManager::isGroupCondMatched (1.0.0: 0x71005f87c0), which masks the condition again before GfGameCond::isGameCond
// (0x71005f8944). Forms tried without it: the test written in the function (107 instructions).
static bool isGameCondMatched(u16 condition) { return condition == 0 || gf::GfGameCond::isGameCond(condition); }

bool GmkNpcManager::isGroupCondMatched(u16 group) const {
  CBdatWrapper bdat = {Bdat::getFP("FLD_NpcGroupId")};
  ScenarioFlagCond scenario(bdat.getValCheck("ScenarioFlagMin", group, BDAT_TYPE_UNKNOWN_2), bdat.getValCheck("ScenarioFlagMax", group, BDAT_TYPE_UNKNOWN_2));
  if (scenario.unknown00 <= scenario.unknown02 && scenario.isEnable() && !scenario.isMatch()) {
    return false;
  }
  QuestFlagCond quest;
  quest.set(bdat.getValCheck("QuestFlag", group, BDAT_TYPE_UNKNOWN_2), bdat.getValCheck("QuestFlagMin", group, BDAT_TYPE_UNKNOWN_1), bdat.getValCheck("QuestFlagMax", group, BDAT_TYPE_UNKNOWN_1));
  if (quest.isEnable() && !quest.isMatch()) {
    return false;
  }
  u16 timeRange = bdat.getValCheck("TimeRange", group, BDAT_TYPE_UNKNOWN_2);
  if (timeRange != 0) {
    if (gf::GfFieldTime::get() == nullptr || (gf::GfFieldTime::get()->getTimeRangeBits() & timeRange) == 0) {
      return false;
    }
  }
  u16 condition = bdat.getValCheck("Condition", group, BDAT_TYPE_UNKNOWN_2);
  if (!isGameCondMatched(condition)) {
    return false;
  }
  return true;
}

void GmkNpcIdInfo::addGmkNpc(AGmkNpc *npc) {
  for (mm::mtl::IntrusiveList<AGmkNpc>::iterator position = unknown10->begin(); position != unknown10->end(); ++position) {
    if (position.get()->getBindedBdatId() >= npc->getBindedBdatId()) {
      unknown10->insert(position, npc);
      break;
    }
  }
  if (!npc->intoNode()) {
    unknown10->push_back(npc);
  }
  npc->m_gmkNpcIdInfo = this;
}

// Inferred role: destroys the game object right away and activates the first NPC whose pop condition is matched; original name unknown.
inline void GmkNpcIdInfo::unknown001() {
  m_aGmkNpc->unbindToGameObj(unknown30);
  gf::GfObjUtil::destroy(unknown30);
  unknown30 = gf::unknown020;
  m_aGmkNpc = nullptr;
  for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = unknown10->begin(); it != unknown10->end(); ++it) {
    if (it.get()->isPopCondMatched()) {
      setActiveGmkNpc(it.get());
      break;
    }
  }
}

void GmkNpcIdInfo::dispose() {
  if (unknown30 != gf::unknown020) {
    unknown001();
  }
  setActiveGmkNpc(nullptr);
  if (unknown10 != nullptr) {
    delete unknown10;
    unknown10 = nullptr;
  }
  m_createInfo.unknown00 = 0;
  m_createInfo.m_cBdatWrapper = nullptr;
}

void GmkNpcIdInfo::disposeGobInst(bool isFadeOut) {
  if (unknown30 == gf::unknown020) {
    return;
  }
  if (isFadeOut) {
    gmk::disposeGobInst(unknown30, 1.0f);
  } else {
    unknown001();
  }
}

void GmkNpcIdInfo::update(f32 deltaTime, bool isCreate) {
  if (!unknown002()) {
    return;
  }
  if (!isInterestPosExist()) {
    return;
  }
  {
    gf::GfObjAcc acc(unknown30);
    gf::GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      if (obj->unknown28 == gf::OBJECT_TYPE_ENEMY) {
        if (acc.isBattle()) {
          return;
        }
      } else if (obj->unknown28 == gf::OBJECT_TYPE_NPC) {
        gf::GfComBehaviorNpc *behavior = obj->getComponent<gf::GfComBehaviorNpc>();
        if (behavior != nullptr && behavior->unknown100) {
          return;
        }
      }
    }
  }
  for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = unknown10->begin(); it != unknown10->end(); ++it) {
    if (it.get()->isPopCondMatched()) {
      setActiveGmkNpc(it.get());
      break;
    }
  }
  if (unknown30 == gf::unknown020) {
    if (isCreate && m_aGmkNpc != nullptr && m_aGmkNpc->isPopDistCondMatched()) {
      createGobInst();
    }
  } else if (m_aGmkNpc->isDepopCondMatched() || m_aGmkNpc->isDepopDistCondMatched()) {
    disposeGobInst(true);
  }
}

void GmkNpcIdInfo::createGobInst() {
  if (unknown30 != gf::unknown020) {
    unknown001();
  }
  unknown30 = gf::GfObjFactory::createGmkNpc({m_aGmkNpc->getBindedBdatFp()}, m_aGmkNpc->getBindedBdatId());
  if (unknown30 != gf::unknown020) {
    m_aGmkNpc->bindToGameObj(unknown30);
    m_aGmkNpc->validateDisp();
    gf::GfObjSetupNpc *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupNpc>(unknown30);
    mm::Vec3 position;
    mm::Vec3 rotation;
    m_aGmkNpc->findPopPosRot(position, rotation);
    setup->unknown20 = position;
    setup->unknown30 = rotation;
  }
}

void GmkNpcManager::update(f32 deltaTime) {
  if (gf::GfGameManager::isFadeout()) {
    updateImmediate(deltaTime);
    return;
  }
  u32 num = unknown08.size();
  if (num <= unknown38) {
    unknown38 = 0;
  }
  u32 updateNum = mm::min(unknown34, num);
  for (u32 i = 0; i < updateNum; i++, unknown38++) {
    if (num <= unknown38) {
      unknown38 = 0;
      return;
    }
    GmkNpcIdInfo &info = unknown08[unknown38];
    if (info.unknown002()) {
      info.update(deltaTime, unknown3c);
    }
  }
}

void GmkNpcManager::updateImmediate(f32 deltaTime) {
  u32 num = unknown08.size();
  for (u32 i = 0; i < num; i++) {
    GmkNpcIdInfo &info = unknown08[i];
    if (info.unknown002()) {
      info.update(deltaTime, unknown3c);
    }
  }
}

void GmkNpcIdInfo::removeGmkNpc(AGmkNpc *npc) {
  if (npc == nullptr) {
    return;
  }
  npc->m_gmkNpcIdInfo = nullptr;
  if (m_aGmkNpc == npc) {
    if (unknown30 != gf::unknown020) {
      unknown001();
    }
    m_aGmkNpc = nullptr;
  }
  unknown10->erase(npc);
}

void GmkNpcManager::create() {
  unknown08.setAllocator(fw::FrameworkMemory::getAllocator(5));
  u8 *npcList = gf::GfDataBdat::getFP(gf::BDAT_RSC_NPC_LIST);
  u8 *chrDr = gf::GfDataBdat::getFP(gf::BDAT_CHR_DR);
  u8 *chrBl = gf::GfDataBdat::getFP(gf::BDAT_CHR_BL);
  u32 count = Bdat::getIdCount(npcList) + Bdat::getIdCount(chrDr) + Bdat::getIdCount(chrBl);
  unknown08.reserve(count);
  unknown08.resize(count);
  unknown30 = Bdat::getIdTop(gf::GfDataBdat::getFP(gf::BDAT_RSC_NPC_LIST));
}

void GmkNpcIdInfo::setActiveGmkNpc(AGmkNpc *npc) {
  if (m_aGmkNpc == npc) {
    return;
  }
  BdatInfo bdatInfo;
  bool isMountChanged = false;
  if (npc != nullptr) {
    bdatInfo.create({npc->getBindedBdatFp()}, npc->getBindedBdatId());
    isMountChanged =
        m_bdatInfo.unknown06 != bdatInfo.unknown06 || m_bdatInfo.unknown08 != bdatInfo.unknown08 || m_bdatInfo.unknown0a != bdatInfo.unknown0a || m_bdatInfo.unknown0c != bdatInfo.unknown0c;
  }
  if (m_aGmkNpc != nullptr) {
    m_bdatInfo.dispose();
    if (unknown30 != gf::unknown020) {
      bool isPopChanged = true;
      if (!isMountChanged && npc != nullptr) {
        mm::Vec3 position;
        mm::Vec3 newPosition;
        mm::Vec3 rotation;
        isPopChanged = !m_aGmkNpc->findPopPosRot(position, rotation) || !npc->findPopPosRot(newPosition, rotation) || !((newPosition - position).unknown005(newPosition - position) < 1.0f);
      }
      if (!isPopChanged) {
        m_aGmkNpc->unbindToGameObj(unknown30);
      } else {
        disposeGobInst(true);
        if (npc != nullptr) {
          m_aGmkNpc->unbindToGameObj(unknown30);
        }
      }
    }
  }
  m_aGmkNpc = npc;
  if (m_aGmkNpc != nullptr) {
    u8 *bdat = npc->getBindedBdatFp();
    int id = m_aGmkNpc->getBindedBdatId();
    if (unknown30 != gf::unknown020) {
      u16 motion = Bdat::getValCheck(bdat, "Mot", id, BDAT_TYPE_UNKNOWN_2);
      if (motion) {
        u32 motionId = motion;
        u8 *motionBdat = Bdat::getFP("FLD_NpcMobMotionId");
        gf::GfObjSetupNpc *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupNpc>(unknown30);
        setup->unknown6c = reinterpret_cast<const char *>(Bdat::getValCheck(motionBdat, "cmdName", motionId, BDAT_TYPE_UNKNOWN_7));
        if (!setup->unknown6c.empty()) {
          setup->unknown6c.unknown002(0) = 'S';
        }
      }
      m_aGmkNpc->bindToGameObj(unknown30);
      m_aGmkNpc->validateDisp();
    }
    m_bdatInfo = bdatInfo;
  }
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkNpcIdInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkNpcIdInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkNpcIdInfo>::resize(size_t);
