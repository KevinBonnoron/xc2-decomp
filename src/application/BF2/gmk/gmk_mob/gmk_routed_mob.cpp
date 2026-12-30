#include "gmk/gmk_mob/gmk_routed_mob.h"

#include <math.h>

#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_list_impl.h"        // IWYU pragma: keep
#include "gmk/gmk_mob/gmk_mob_impl.h" // IWYU pragma: keep
#include "gmk/gmk_route_navi.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_squad.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

template bool TGmkList<GmkRoutedMob, GmkMob::BdatInfo, 1112493394u, 6u, GmkRouteGob>::initGmkBdatInfo(GmkMob::BdatInfo &, int &, const AGmkBase &);

GmkRoutedMob::GmkRoutedMob() {}

GmkType GmkRoutedMob::getGmkType() const { return GMK_TYPE; }

const IGmkList *GmkRoutedMob::getBindedRoutePointList() const { return m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_UNKNOWN_20]; }

void GmkRoutedMob::unbindRouteNavi(gf::GF_OBJ_HANDLE *handle) {
  if (handle == gf::unknown020) {
    return;
  }
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown120.begin(); it != unknown120.end(); ++it) {
    if (it->first == handle) {
      it->first = gf::unknown020;
      it->second.dispose();
      break;
    }
  }
}

void GmkRoutedMob::bindRouteNavi(gf::GF_OBJ_HANDLE *handle, GmkRouteNavi &navi) {
  unbindRouteNavi(handle);
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown120.begin(); it != unknown120.end(); ++it) {
    if (&it->second == &navi) {
      it->first = handle;
      return;
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// GmkRoutedMob::PopXformFinder::findPosRot (0x71006043ec): a local copy with y increased or a three-argument Vec3 changes the return blocks or the stores before getYSnapPos.
static inline mm::Vec3 getSnapStart(const mm::Vec3 &position) {
  mm::Vec3 start = position;
  start.y += 3.0f;
  return start;
}

bool GmkRoutedMob::PopXformFinder::findPosRot(mm::Vec3 &position, mm::Vec3 &rotation) const {
  m_gmkRouteNavi = m_gmkRoutedMob->findFreeRouteNavi();
  if (m_gmkRouteNavi == nullptr) {
    return false;
  }
  GmkSquad *squad = m_gmkRoutedMob->m_gmkMobInsts.m_gmkSquad;
  bool isPlaced = false;
  if (squad != nullptr) {
    mm::mtl::Vector<gf::GF_OBJ_HANDLE *> *handles = m_gmkRoutedMob->m_gmkMobInsts.unknowna8;
    u32 num = handles->size();
    if (num != 0 && num < squad->unknown70) {
      gf::GfObjAcc acc((*handles)[0]);
      if (!acc.isValidTransform()) {
        return false;
      }
      squad->getPosRotY(position, rotation.y, m_gmkRoutedMob->m_gmkMobInsts.unknowna8->size());
      rotation.z = 0.0f;
      rotation.x = 0.0f;
      isPlaced = true;
    }
  }
  if (!isPlaced) {
    GmkRouteNavi::CreateInfo createInfo(m_gmkRoutedMob);
    createInfo.unknown0c = ml::mtRandf1(-1.0f, 1.0f);
    m_gmkRouteNavi->create(createInfo);
    GmkRouteNavi::InitResult result;
    if (!m_gmkRouteNavi->initAtRandom(result)) {
      return false;
    }
    position = result.position;
    rotation.y = atan2f(result.direction.x, result.direction.z);
    rotation.z = 0.0f;
    rotation.x = 0.0f;
  }
  // The condition variable keeps the separate failure return at 0x71006046c8 (P2); a direct return gives 193 instructions instead of 192.
  if (bool isHit = getYSnapPos(position, getSnapStart(position), 6.0f)) {
    return true;
  }
  return false;
}

void GmkRoutedMob::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE *handle) const {
  if (m_gmkRouteNavi != nullptr) {
    m_gmkRoutedMob->bindRouteNavi(handle, *m_gmkRouteNavi);
  }
}

void GmkRoutedMob::PopXformFinder::onCreateGobInsts(u32 num) const { m_gmkRoutedMob->createRouteNavis(num); }

void GmkRoutedMob::debugDraw() const {
  if (isValid()) {
    bool isPopCondMatched = m_gmkMobInsts.unknownb8 & GmkMobInsts::UNKNOWN002_UNKNOWN_0;
    if (isValid()) {
      mm::Col4 color;
      if (isPopCondMatched) {
        color = mm::Col4::yellow;
      } else {
        color = mm::Col4::gray;
      }
      debugDrawRoute(color);
    }
  }
}

void GmkRoutedMob::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3 && handle != gf::unknown020) {
    unbindToGameObj(handle);
    unbindRouteNavi(handle);
    m_gmkMobInsts.removeGobInst(handle);
  }
}

bool GmkRoutedMob::isValid() const {
  if (!AGmkBase::isValid()) {
    return false;
  }
  const IGmkList *list = getBindedRoutePointList();
  if (list == nullptr) {
    return false;
  }
  if (list->getInstNum() == 0) {
    return false;
  }
  return m_gmkMobInsts.isValid();
}

void GmkRoutedMob::create(const CreateInfo &info) {
  if (info.unknown10 != nullptr) {
    AGmkBase::create(info);
    GmkMobInsts::CreateInfo createInfo;
    createInfo.m_aGmkBase = this;
    createInfo.unknown08 = m_createBaseInfo.m_ownerGmkEnemyList->getBindedBdatFp();
    createInfo.unknown10 = info.unknown18;
    m_gmkMobInsts.create(createInfo);
  }
}

void GmkRoutedMob::dispose() {
  disposeRouteNavis();
  m_gmkMobInsts.dispose();
  AGmkBase::dispose();
}

void GmkRoutedMob::disposeRouteNavis() {
  if (!unknown120.empty()) {
    unknown120.destroy();
  }
}

void GmkRoutedMob::createRouteNavis(u32 num) {
  disposeRouteNavis();
  unknown120.setAllocator(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0));
  unknown120.reserve(num, 16);
  unknown120.resize(num);
  if (!unknown120.empty()) {
    for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown120.begin(); it != unknown120.end(); ++it) {
      it->first = gf::unknown020;
    }
  }
}

void GmkRoutedMob::update(f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid() || gf::GfGameManager::getControlMover() == gf::unknown020) {
    return;
  }
  const mm::Vec3 &playerPosition = getPlayerPos();
  mm::Vec3 nearestPosition;
  if (getNearestPos(nearestPosition, playerPosition)) {
    GmkMobInsts::UpdateInfo info;
    PopXformFinder finder;
    finder.m_gmkRouteNavi = nullptr;
    finder.m_gmkRoutedMob = this;
    info.unknown00 = deltaTime;
    info.unknown08 = &nearestPosition;
    info.m_iPopXformFinder = &finder;
    m_gmkMobInsts.update(info);
  }
}

GmkRouteNavi *GmkRoutedMob::findFreeRouteNavi() const {
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown120.begin(); it != unknown120.end(); ++it) {
    if (it->first == gf::unknown020) {
      return &it->second;
    }
  }
  return nullptr;
}

GmkRouteNavi *GmkRoutedMob::findRouteNavi(gf::GF_OBJ_HANDLE *handle) const {
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown120.begin(); it != unknown120.end(); ++it) {
    if (it->first == handle) {
      return &it->second;
    }
  }
  return nullptr;
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkRoutedMob>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedMob>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedMob>::resize(size_t);
