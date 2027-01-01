#include "gmk/gmk_mob/gmk_mob.h"

#include "bdat.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list_impl.h"        // IWYU pragma: keep
#include "gmk/gmk_mob/gmk_mob_impl.h" // IWYU pragma: keep
#include "gmk/gmk_npc/gmk_npc_manager.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_squad.h"
#include "ml/rand.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"

namespace gmk {

template bool TGmkList<GmkMob, GmkMob::BdatInfo, 4345677u, 2u, GmkMobGob>::initGmkBdatInfo(GmkMob::BdatInfo &, int &, const AGmkBase &);

void GmkMobInsts::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  unknown02 = bdat.getValCheck("Group", id, BDAT_TYPE_UNKNOWN_2);
  unknown04 = bdat.getValCheck("squadId", id, BDAT_TYPE_UNKNOWN_2);
  if (unknown02 == 0) {
    m_scenarioFlagCond = ScenarioFlagCond(bdat, id);
    m_questFlagCond = QuestFlagCond(bdat, id);
    u16 timeRange = bdat.getValCheck("TimeRange", id, BDAT_TYPE_UNKNOWN_2);
    m_timeCond.unknown08 = timeRange;
    unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
  }
  unknown06 = bdat.getValCheck("Mot", id, BDAT_TYPE_UNKNOWN_2);
  unknown08 = static_cast<u16>(bdat.getValCheck("Collision", id, BDAT_TYPE_UNKNOWN_2));
  unknown0a = bdat.getValCheck("ReactionRange", id, BDAT_TYPE_UNKNOWN_2);
  unknown0c = static_cast<u16>(bdat.getValCheck("ReactionPercent", id, BDAT_TYPE_UNKNOWN_2));
  unknown0e = bdat.getValCheck("ReactionMot", id, BDAT_TYPE_UNKNOWN_2);
  unknown10 = bdat.getValCheck("BattleReaction", id, BDAT_TYPE_UNKNOWN_2);
  u16 visibleXZ = bdat.getValCheck("Visible_XZ", id, BDAT_TYPE_UNKNOWN_2);
  u16 visibleY = bdat.getValCheck("Visible_Y", id, BDAT_TYPE_UNKNOWN_2);
  unknown30.set(visibleXZ, visibleY);
  u16 invisibleXZ = DistHvCond::clampDepopDist(bdat.getValCheck("Invisible_XZ", id, BDAT_TYPE_UNKNOWN_2), visibleXZ);
  u16 invisibleY = DistHvCond::clampDepopDist(bdat.getValCheck("Invisible_Y", id, BDAT_TYPE_UNKNOWN_2), visibleY);
  unknown38.set(invisibleXZ, invisibleY);
}

bool GmkMobInsts::BdatInfo::isPopCommonCondMatched(const AGmkBase &gmk) const {
  if (unknown02 != 0) {
    if (!gmk.m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->m_gmkNpcManager.isGroupCondMatched(unknown02)) {
      return false;
    }
  } else {
    if (m_scenarioFlagCond.isEnable() && !m_scenarioFlagCond.isMatch()) {
      return false;
    }
    if (m_questFlagCond.isEnable() && !m_questFlagCond.isMatch()) {
      return false;
    }
    if (m_timeCond.isEnable() && !m_timeCond.isMatch()) {
      return false;
    }
    if (unknown00 != 0 && !gf::GfGameCond::isGameCond(unknown00)) {
      return false;
    }
  }
  if (gf::GfGameManager::isBattle() && unknown10 == 1) {
    return false;
  }
  return true;
}

void GmkMobInsts::BdatInfo::debugDraw(const AGmkBase &gmk) const {}

bool GmkMobInsts::BdatInfo::isMobPopDistCondMatched(const mm::Vec3 &position) const {
  if (!isInterestPosExist()) {
    return false;
  }
  const mm::Vec3 &interestPos = getInterestPos();
  f32 x = interestPos.x - position.x;
  f32 y = interestPos.y - position.y;
  f32 z = interestPos.z - position.z;
  f32 distSq = x * x + y * y + z * z;
  return !(getMobPopDistSq() < distSq);
}

void GmkMobInsts::PopInfo::create(CBdatWrapper bdat, int id) {
  // Inferred role: mob id columns of FLD_MobGroupList; original name unknown.
  static const char *const unknown001[] = {"MOBID1", "MOBID2", "MOBID3", "MOBID4", "MOBID5", "MOBID6", "MOBID7", "MOBID8"};
  dispose();
  unknown00 = bdat.getValCheck("ScaleMin", id, BDAT_TYPE_UNKNOWN_1);
  unknown01 = bdat.getValCheck("ScaleMax", id, BDAT_TYPE_UNKNOWN_1);
  unknown02 = bdat.getValCheck("MotSpeedMin", id, BDAT_TYPE_UNKNOWN_1);
  unknown03 = bdat.getValCheck("MotSpeedMax", id, BDAT_TYPE_UNKNOWN_1);
  unknown04 = bdat.getValCheck("Group", id, BDAT_TYPE_UNKNOWN_2);
  unknown0c = bdat.getValCheck("Mot", id, BDAT_TYPE_UNKNOWN_2);
  unknown0e = bdat.getValCheck("MountPoint", id, BDAT_TYPE_UNKNOWN_2);
  unknown10 = bdat.getValCheck("MountObject", id, BDAT_TYPE_UNKNOWN_2);
  unknown12 = bdat.getValCheck("MountPoint2", id, BDAT_TYPE_UNKNOWN_2);
  unknown14 = bdat.getValCheck("MountObject2", id, BDAT_TYPE_UNKNOWN_2);
  unknown44 = static_cast<u16>(bdat.getValCheck("squadId", id, BDAT_TYPE_UNKNOWN_2));
  if (unknown04 != 0) {
    unknown08 = static_cast<u8>(Bdat::getValCheck(Bdat::getFP("FLD_NpcGroupId"), "memberNum", unknown04, BDAT_TYPE_UNKNOWN_1));
  }
  u16 mobId = bdat.getValCheck("MobID", id, BDAT_TYPE_UNKNOWN_2);
  u16 mobGroupId = bdat.getValCheck("MOBGroupID", id, BDAT_TYPE_UNKNOWN_2);
  if (!mobId) {
    if (mobGroupId != 0) {
      u8 *groupList = Bdat::getFP("FLD_MobGroupList");
      for (u32 i = 0; i < 8; i++) {
        u16 mob = Bdat::getValCheck(groupList, unknown001[i], mobGroupId, BDAT_TYPE_UNKNOWN_2);
        if (mob) {
          unknown18.push_back(mob);
        }
      }
    } else {
      unknown18.push_back(0);
    }
  } else {
    unknown18.push_back(mobId);
  }
  u32 popMin = static_cast<u8>(bdat.getValCheck("PopMin", id, BDAT_TYPE_UNKNOWN_1));
  u32 popMax = static_cast<u8>(bdat.getValCheck("PopMax", id, BDAT_TYPE_UNKNOWN_1));
  unknown40 = ml::mtRand(popMin, popMax + 1);
}

void GmkMobInsts::PopInfo::dispose() {
  unknown40 = 0;
  unknown18.clear();
}

GmkMobInsts::GmkMobInsts() : unknowna0(true), unknowna8(nullptr), m_gmkSquad(nullptr), unknownb8(0), unknownc0(nullptr) {}

void GmkMobInsts::validateDisp(gf::GF_OBJ_HANDLE *handle) const {
  AGmkBase *gmk = getBindedGmkInst(handle);
  if (gmk == nullptr) {
    return;
  }
  bool isDisp = debugIsDispGmkType(gmk->getGmkType()) && unknowna0;
  setEventDisp(handle, isDisp);
}

bool GmkMobInsts::isPopFinished() const {
  if (!isGfObjNumFull(gf::OBJECT_TYPE_MOB) && (unknownb8 & UNKNOWN002_UNKNOWN_0) && (unknownb8 & UNKNOWN002_UNKNOWN_1)) {
    u32 num = unknowna8->size();
    return m_popInfo.unknown40 == num;
  }
  return true;
}

bool GmkMobInsts::isValid() const {
  bool valid = false;
  if (unknowna8 != nullptr) {
    if (m_bdatInfo.unknown04 == 0 || (m_gmkSquad != nullptr && m_gmkSquad->isValid())) {
      valid = true;
    }
  }
  return valid;
}

bool GmkMobInsts::isGobInstExist() const {
  if (unknowna8 == nullptr) {
    return false;
  }
  size_t num = unknowna8->size();
  for (size_t i = 0; i < num; i++) {
    if ((*unknowna8)[i] != gf::unknown020) {
      return true;
    }
  }
  return false;
}

bool GmkMobInsts::canPopGobInst(const mm::Vec3 &position) const {
  if (isGobInstExist()) {
    return false;
  }
  if (unknownb8 & UNKNOWN002_UNKNOWN_0) {
    return (unknownb8 & UNKNOWN002_UNKNOWN_1) != 0;
  }
  return false;
}

bool GmkMobInsts::canDepopGobInst(const mm::Vec3 &position) const {
  if (!isGobInstExist()) {
    return false;
  }
  if (unknownb8 & UNKNOWN002_UNKNOWN_0) {
    return (unknownb8 & UNKNOWN002_UNKNOWN_2) == 0;
  }
  return true;
}

void GmkMobInsts::removeGobInst(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020 || unknowna8->size() == 0) {
    return;
  }
  for (gf::GF_OBJ_HANDLE **it = unknowna8->begin(); it != unknowna8->end(); ++it) {
    if (*it == handle) {
      unknowna8->erase(it);
      return;
    }
  }
}

void GmkMobInsts::validateDisp() const {
  if (!isValid()) {
    return;
  }
  u32 num = unknowna8->size();
  for (u32 i = 0; i < num; i++) {
    validateDisp((*unknowna8)[i]);
  }
}

void GmkMobInsts::update(const UpdateInfo &info) {
  if (isValid() && unknownc0) {
    (this->*unknownc0)(info);
  }
}

void GmkMobInsts::updatePopDepopCond(const UpdateInfo &info) {
  if (m_bdatInfo.isPopCommonCondMatched(*m_createInfo.m_aGmkBase)) {
    unknownb8 |= UNKNOWN002_UNKNOWN_0;
  } else {
    unknownb8 &= ~UNKNOWN002_UNKNOWN_0;
  }
  const mm::Vec3 &position = *info.unknown08;
  if (m_bdatInfo.unknown30.isMatch(position) && m_bdatInfo.isMobPopDistCondMatched(position)) {
    unknownb8 |= UNKNOWN002_UNKNOWN_1;
  } else {
    unknownb8 &= ~UNKNOWN002_UNKNOWN_1;
  }
  if (m_bdatInfo.unknown38.isMatch(*info.unknown08)) {
    unknownb8 |= UNKNOWN002_UNKNOWN_2;
  } else {
    unknownb8 &= ~UNKNOWN002_UNKNOWN_2;
  }
}

void GmkMobInsts::seqUpdatePopDepop(const UpdateInfo &info) {
  if (!isInterestPosExist()) {
    return;
  }
  updatePopDepopCond(info);
  if (canPopGobInst(*info.unknown08)) {
    createGobInsts();
    u32 num = unknowna8->capacity();
    info.m_iPopXformFinder->onCreateGobInsts(num);
  } else if (canDepopGobInst(*info.unknown08)) {
    disposeGobInsts(true);
  }
  if (unknownb8 & UNKNOWN002_UNKNOWN_1) {
    m_popInfo.update(*this, *unknowna8, *info.m_iPopXformFinder);
  }
}

bool GmkMob::PopXformFinder::findPosRot(mm::Vec3 &position, mm::Vec3 &rotation) const {
  GmkSquad *squad = m_gmkMob->m_gmkMobInsts.m_gmkSquad;
  bool isPlaced = false;
  if (squad != nullptr) {
    mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *handles = m_gmkMob->m_gmkMobInsts.unknowna8;
    u32 num = handles->size();
    if (num != 0 && num < squad->unknown70) {
      gf::GfObjAcc acc((*handles)[0]);
      if (!acc.isValidTransform()) {
        return false;
      }
      squad->getPosRotY(position, rotation.y, m_gmkMob->m_gmkMobInsts.unknowna8->size());
      rotation.z = 0.0f;
      rotation.x = 0.0f;
      isPlaced = true;
    }
  }
  if (!isPlaced) {
    if (m_gmkMob->m_gmkMobInsts.m_popInfo.unknown40 == 1) {
      position = m_gmkMob->m_createBaseInfo.m_xform->unknown00;
    } else {
      m_gmkMob->getPositionInShape(position, false);
    }
  }
  rotation = m_gmkMob->m_createBaseInfo.m_xform->unknown10;
  if (m_gmkMob->getData()->unknown00 != 0) {
    f32 halfLength = m_gmkMob->getYSnapRayLength() * 0.5f;
    mm::Vec3 start;
    start.x = position.x;
    start.y = halfLength + position.y;
    start.z = position.z;
    if (!getYSnapPos(position, start, halfLength + halfLength)) {
      return false;
    }
  }
  return true;
}

void GmkMob::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE *handle) const {}

void GmkMob::PopXformFinder::onCreateGobInsts(u32 num) const {}

void GmkMobInsts::seqWaitToFadeOutOfGobInst(const UpdateInfo &info) {
  u32 num = unknowna8->size();
  if (num == 0) {
    unknowna8->destroy();
    m_popInfo.dispose();
    unknownc0 = &GmkMobInsts::seqUpdatePopDepop;
  }
}

void GmkMobInsts::disposeGobInsts(bool isFadeOut) {
  if (isGobInstExist()) {
    size_t num = unknowna8->size();
    for (size_t i = 0; i < num; i++) {
      gf::GF_OBJ_HANDLE *handle = (*unknowna8)[i];
      if (handle != gf::unknown020) {
        if (isFadeOut) {
          gmk::disposeGobInst(handle, 1.0f);
        } else {
          m_createInfo.m_aGmkBase->unbindToGameObj(handle);
          gf::GfObjUtil::destroy(handle);
        }
      }
    }
    if (isFadeOut) {
      unknownc0 = &GmkMobInsts::seqWaitToFadeOutOfGobInst;
      return;
    }
    unknowna8->destroy();
    m_popInfo.dispose();
  }
}

void GmkMobInsts::createGobInsts() {
  disposeGobInsts(false);
  CBdatWrapper bdat = {m_createInfo.unknown08};
  m_popInfo.create(bdat, m_createInfo.unknown10);
  unknowna8->destroy();
  unknowna8->setAllocator(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0));
  unknowna8->reserve(m_popInfo.unknown40);
}

void GmkMobInsts::disposeSquad() { mm::mtl::safeRelease(m_gmkSquad); }

void GmkMobInsts::dispose() {
  unknownc0 = nullptr;
  unknownb8 &= ~(UNKNOWN002_UNKNOWN_0 | UNKNOWN002_UNKNOWN_1 | UNKNOWN002_UNKNOWN_2);
  disposeSquad();
  disposeGobInsts(false);
  if (unknowna8 != nullptr) {
    delete unknowna8;
    unknowna8 = nullptr;
  }
  m_createInfo = CreateInfo();
}

bool GmkMob::isValid() const { return AGmkBase::isValid() && m_gmkMobInsts.isValid(); }

void GmkMob::create(const CreateInfo &info) {
  if (info.unknown10 != nullptr) {
    AGmkBase::create(info);
    GmkMobInsts::CreateInfo createInfo;
    createInfo.m_aGmkBase = this;
    createInfo.unknown08 = m_createBaseInfo.m_ownerGmkEnemyList->getBindedBdatFp();
    createInfo.unknown10 = info.unknown18;
    m_gmkMobInsts.create(createInfo);
  }
}

void GmkMob::dispose() {
  m_gmkMobInsts.dispose();
  AGmkBase::dispose();
}

void GmkMobList::onResetUpdateGmkIndex() {
  unknown228++;
  if (unknown228 > 1) {
    unknown228 = 0;
    resetMobPopDistSq();
  }
}

void GmkMob::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3 && handle != gf::unknown020) {
    gf::GfObjAcc acc(handle);
    if (acc.isValid()) {
      acc.setUserData(gf::OBJ_USER_DATA_UNKNOWN_0, 0);
    }
    m_gmkMobInsts.removeGobInst(handle);
  }
}

void GmkMob::update(f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid()) {
    return;
  }
  GmkMobInsts::UpdateInfo info;
  PopXformFinder finder;
  finder.m_gmkMob = this;
  info.unknown00 = deltaTime;
  info.unknown08 = &m_createBaseInfo.m_xform->unknown00;
  info.m_iPopXformFinder = &finder;
  m_gmkMobInsts.update(info);
}

GmkType GmkMob::getGmkType() const { return GMK_TYPE; }

void GmkMob::debugDraw() const { isValid(); }

void GmkMobInsts::PopInfo::update(GmkMobInsts &insts, mm::mtl::Vector<gf::GF_OBJ_HANDLE *> &handles, const IPopXformFinder &finder) {
  AGmkBase *gmk = insts.m_createInfo.m_aGmkBase;
  if (!gmk->canCreateGameEntity()) {
    return;
  }
  if (isInBattle() && insts.m_bdatInfo.unknown10 == 0) {
    return;
  }
  u32 num = insts.unknowna8->size();
  if (unknown40 == num) {
    return;
  }
  int index = ml::mtRand(0, unknown18.size());
  if (unknown44) {
    if (num == 0) {
      index = 0;
    } else {
      gf::GfObjAcc acc((*insts.unknowna8)[0]);
      if (!acc.isValidTransform()) {
        return;
      }
    }
  }
  u32 id = unknown18[index];
  mm::Vec3 position;
  mm::Vec3 rotation;
  gf::GF_OBJ_HANDLE *handle = gf::unknown020;
  if (id == 0 || finder.findPosRot(position, rotation)) {
    if (id == 0) {
      position = gmk->m_createBaseInfo.m_xform->unknown00;
      rotation = gmk->m_createBaseInfo.m_xform->unknown10;
      handle = gf::GfObjFactory::createMobNull();
    } else {
      handle = gf::GfObjFactory::createGmkMob(id, unknown0e, unknown10, unknown12, unknown14);
    }
    if (handle == gf::unknown020) {
      if (gmk->getGmkType() == GMK_TYPE_MOB && isInterestPosExist()) {
        const mm::Vec3 &interestPos = getInterestPos();
        const mm::Vec3 &mobPos = gmk->m_createBaseInfo.m_xform->unknown00;
        f32 x = interestPos.x - mobPos.x;
        f32 y = interestPos.y - mobPos.y;
        f32 z = interestPos.z - mobPos.z;
        addFailedPopDistSq(x * x + y * y + z * z);
      }
      return;
    }
  }
  if (handle == gf::unknown020) {
    return;
  }
  gf::GfObjSetupMob *setup = gf::GfObjUtil::getObjSetup<gf::GfObjSetupMob>(handle);
  int scale = ml::mtRand(unknown00, unknown01 + 1);
  u8 speed = ml::mtRand(unknown02, unknown03 + 1);
  setup->setInitialScale(setup->unknown40 * (scale * 0.01f));
  setup->unknown90 = speed;
  if (unknown0c != 0) {
    setup->unknown6c = reinterpret_cast<const char *>(Bdat::getValCheck(Bdat::getFP("FLD_NpcMobMotionId"), "cmdName", unknown0c, BDAT_TYPE_UNKNOWN_7));
    if (!setup->unknown6c.empty()) {
      setup->unknown6c.unknown002(0) = 'S';
    }
  } else {
    switch (gmk->getGmkType()) {
    // The same arm as the default: with one shared label the function has 376 instructions against 379.
    case GMK_TYPE_MOB:
      setup->unknown6c = "S_idle";
      break;
    case GMK_TYPE_ROUTED_MOB:
      setup->unknown6c = "S_move";
      break;
    default:
      setup->unknown6c = "S_idle";
      break;
    }
  }
  setup->unknown20 = position;
  setup->unknown30 = rotation;
  handles.push_back(handle);
  if (unknown04 != 0 && unknown08 != 0) {
    gf::GfObjManager::get()->setMultiBind(handle, unknown04, unknown08, false);
  }
  gmk->bindToGameObj(handle);
  insts.validateDisp(handle);
  finder.onPopGob(handle);
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkMob::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMob::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMob::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkMob>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMob>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkMob>::resize(size_t);
