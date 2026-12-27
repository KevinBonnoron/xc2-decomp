#include "gmk/gmk_enemy/gmk_routed_enemy.h"

#include <math.h>

#include "framework/debug/debug_draw.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/enemy/gf_behavior_enemy_field.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_gob_event_listener_impl.h" // IWYU pragma: keep
#include "gmk/gmk_list_impl.h"               // IWYU pragma: keep
#include "gmk/gmk_route_navi.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_squad.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

template bool TGmkList<GmkRoutedEnemy, GmkEnemy::BdatInfo, 1296975186u, 8u, GmkRoutedEnemyGobCustom>::initGmkBdatInfo(GmkEnemy::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkRoutedEnemyPoint, GmkRoutedEnemyPoint::BdatInfo, 1347571269u, 4u, GmkRoutedEnemyPointGobCustom>::initGmkBdatInfo(GmkRoutedEnemyPoint::BdatInfo &, int &, const AGmkBase &);

GmkRoutedEnemy::GmkRoutedEnemy() {}

GmkType GmkRoutedEnemy::getGmkType() const { return GMK_TYPE; }

bool GmkRoutedEnemy::isValid() const {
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
  return m_gmkEnemyInsts.m_createInfo.m_aGmkBase != nullptr && m_gmkEnemyInsts.m_createInfo.m_cBdatWrapper.unknown00 != nullptr && m_gmkEnemyInsts.m_createInfo.unknown10 > 0;
}

void GmkRoutedEnemy::create(const CreateInfo &info) {
  if (info.unknown10 != nullptr) {
    AGmkBase::create(info);
    GmkEnemyInsts::CreateInfo createInfo;
    // The game loads the info and the list (0x71005f3938, 0x71005f393c) before the call of getBindedBdatFp.
    const unknown071 *bdatInfo = info.unknown10;
    const GmkRoutedEnemyList *list = static_cast<const GmkRoutedEnemyList *>(m_createBaseInfo.m_ownerGmkEnemyList);
    createInfo.m_aGmkBase = this;
    createInfo.m_cBdatWrapper.unknown00 = list->getBindedBdatFp();
    createInfo.unknown10 = m_createInfo.unknown18;
    list->m_bdatInfo.unknown001(createInfo, *bdatInfo);
    m_gmkEnemyInsts.create(createInfo);
  } else {
    dispose();
  }
}

bool GmkRoutedEnemy::PopXformFinder::isYSnap() const { return false; }

void GmkRoutedEnemy::PopXformFinder::onCreateGobInsts(u32 num) const { m_gmkRoutedEnemy->createRouteNavis(num); }

bool GmkRoutedEnemy::PopXformFinder::getSquadMemberIndex(int &index, gf::GF_OBJ_HANDLE *handle) const {
  gf::GfObjAcc acc(handle);
  gf::GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
    if (behavior != nullptr && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown001()) {
      index = behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown28;
      return index != 0;
    }
  }
  return false;
}

bool GmkRoutedEnemy::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE *handle) const {
  int index;
  if (getSquadMemberIndex(index, handle)) {
    return true;
  }
  GmkRouteNavi *navi = m_gmkRoutedEnemy->findFreeRouteNavi();
  if (navi == nullptr) {
    return false;
  }
  m_gmkRoutedEnemy->bindRouteNavi(handle, *navi);
  return true;
}

void GmkRoutedEnemy::createRouteNavis(u32 num) {
  disposeRouteNavis();
  unknown1d8.setAllocator(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0));
  unknown1d8.reserve(num, 16);
  unknown1d8.resize(num);
  if (!unknown1d8.empty()) {
    for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown1d8.begin(); it != unknown1d8.end(); ++it) {
      it->first = gf::unknown020;
    }
  }
}

void GmkRoutedEnemy::debugDraw() const {
  if (!isValid()) {
    return;
  }
  GmkRoute::debugDraw(m_gmkEnemyInsts.unknown178 & GmkEnemyInsts::unknown004_0);
  f32 repopTime = m_gmkEnemyInsts.unknown170;
  mm::Vec3 position;
  mm::Vec2 screen;
  if (repopTime > 0.0f && getRoutePointPos(position, 0) && toScreenPos(screen, position)) {
    mm::mtl::FixStr<128> text;
    text.format("repop-time=%.1f", repopTime);
    fw::debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y) + 24, mm::Col4::green, text.c_str());
  }
}

void GmkRoutedEnemy::dispose() {
  disposeRouteNavis();
  m_gmkEnemyInsts.dispose();
  AGmkBase::dispose();
}

void GmkRoutedEnemy::disposeRouteNavis() {
  if (!unknown1d8.empty()) {
    unknown1d8.destroy();
  }
}

void GmkRoutedEnemy::update(f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid() || gf::GfGameManager::getControlMover() == gf::unknown020) {
    return;
  }
  const mm::Vec3 &playerPosition = gf::GfObjUtil::getObj(gf::GfGameManager::getControlMover())->getComponent<gf::GfComTransform>()->getPosition();
  mm::Vec3 nearestPosition;
  if (getNearestPos(nearestPosition, playerPosition)) {
    GmkEnemyInsts::UpdateInfo info;
    PopXformFinder finder;
    finder.m_gmkRoutedEnemy = this;
    info.unknown00 = deltaTime;
    info.unknown08 = &nearestPosition;
    info.m_iPopXformFinder = &finder;
    m_gmkEnemyInsts.update(info);
  }
}

GmkType GmkRoutedEnemyPoint::getGmkType() const { return GMK_TYPE; }

GmkRoutedEnemyList::GmkRoutedEnemyList(u32 updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), unknown240(0xffffffff) {}

void GmkRoutedEnemyList::create(const CreateInfo &info) {
  if (!m_bdatInfo.create()) {
    dispose();
    return;
  }
  TGmkList::create(info);
}

void GmkRoutedEnemyList::createGmk(void *data) {
  TGmkList::createGmk(data);
  unknown001(unknown240, getCreateInfo());
}

void GmkRoutedEnemyList::dispose() {
  unknown240.dispose();
  TGmkList::dispose();
}

void GmkRoutedEnemyList::update(f32 deltaTime) {
  unknown240.update(deltaTime);
  TGmkList::update(deltaTime);
}

bool GmkRoutedEnemyList::updateImmediate() {
  if (!TGmkList::updateImmediate()) {
    return false;
  }
  return unknown240.updateImmediate();
}

void GmkRoutedEnemyList::setUpdateGmkNumPerFrame(u32 num) {
  TGmkList::setUpdateGmkNumPerFrame(num);
  unknown240.setUpdateGmkNumPerFrame(num);
}

IGmkList *GmkRoutedEnemy::getOwnerGmkEnemyList() const { return m_createBaseInfo.m_ownerGmkEnemyList; }

bool GmkRoutedEnemy::isPopPointRouteEnd(const GmkRouteNavi &navi) const {
  if (navi.isValid()) {
    bool isReverse = navi.unknowna4;
    const Data *data = getData();
    if (data->unknown00 == data->unknown14) {
      if (isReverse && (data->unknown0c & FLAG_UNKNOWN_3)) {
        return true;
      }
    } else if (!isReverse && data->unknown04 - 1 == data->unknown14 && (data->unknown0c & FLAG_UNKNOWN_3)) {
      return true;
    }
  }
  return false;
}

const IGmkList *GmkRoutedEnemy::getBindedRoutePointList() const { return m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_ROUTED_ENEMY_POINT]; }

void GmkRoutedEnemyList::debugDraw() const {
  TGmkList::debugDraw();
  unknown240.debugDraw();
}

void GmkRoutedEnemyList::debugUpdateMmf() {
  TGmkList::debugUpdateMmf();
  unknown240.debugUpdateMmf();
}

void GmkRoutedEnemy::unbindRouteNavi(gf::GF_OBJ_HANDLE *handle, bool isDispose) {
  if (handle == gf::unknown020) {
    return;
  }
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown1d8.begin(); it != unknown1d8.end(); ++it) {
    if (it->first == handle) {
      it->first = gf::unknown020;
      if (isDispose) {
        it->second.dispose();
      }
      break;
    }
  }
}

void GmkRoutedEnemy::bindRouteNavi(gf::GF_OBJ_HANDLE *handle, GmkRouteNavi &navi) {
  unbindRouteNavi(handle, true);
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown1d8.begin(); it != unknown1d8.end(); ++it) {
    if (&it->second == &navi) {
      it->first = handle;
      return;
    }
  }
}

GmkRouteNavi *GmkRoutedEnemy::findFreeRouteNavi() const {
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown1d8.begin(); it != unknown1d8.end(); ++it) {
    if (it->first == gf::unknown020) {
      return &it->second;
    }
  }
  return nullptr;
}

GmkRouteNavi *GmkRoutedEnemy::findRouteNavi(gf::GF_OBJ_HANDLE *handle) const {
  for (std::pair<gf::GF_OBJ_HANDLE *, GmkRouteNavi> *it = unknown1d8.begin(); it != unknown1d8.end(); ++it) {
    if (it->first == handle) {
      return &it->second;
    }
  }
  return nullptr;
}

void GmkRoutedEnemy::onEnemyDead(gf::GF_OBJ_HANDLE *handle) {
  unbindRouteNavi(handle, true);
  m_gmkEnemyInsts.onEnemyDead(handle);
}

void GmkRoutedEnemy::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE *handle) {
  AGmkBase::onGobEvent(event, handle);
  if (event == gf::IGfObjListener::OBJEVT_UNKNOWN_3) {
    unbindRouteNavi(handle, false);
    m_gmkEnemyInsts.removeGobInst(handle);
  }
}

void GmkRoutedEnemyPointList::createGmk(void *data) {
  TGmkList::createGmk(data);
  unknown004(*this, gmkInsts);
}

bool GmkRoutedEnemy::PopXformFinder::findPosRot(mm::Vec3 &position, mm::Vec3 &rotation, gf::GF_OBJ_HANDLE *handle, const GmkEnemyInsts::PopInfo::PopEnemyInfo &info) const {
  GmkRouteNavi *navi = m_gmkRoutedEnemy->findFreeRouteNavi();
  if (navi == nullptr) {
    return false;
  }
  int index;
  if (getSquadMemberIndex(index, handle)) {
    u32 num = m_gmkRoutedEnemy->m_gmkEnemyInsts.m_popInfo.unknown001();
    if (num == 0) {
      return false;
    }
    u32 i = 0;
    for (;;) {
      gf::GfObjAcc acc(m_gmkRoutedEnemy->m_gmkEnemyInsts.getGobInst(i));
      gf::GfObj *obj = acc.getObj();
      if (obj != nullptr) {
        gf::GfComBehaviorEnemy *behavior = obj->getComponent<gf::GfComBehaviorEnemy>();
        if (behavior != nullptr && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown001() && behavior->m_behaviorEnemyField.m_gmkSquadNavi.unknown28 == 0 && acc.isValidTransform()) {
          m_gmkRoutedEnemy->m_gmkEnemyInsts.m_gmkSquad->getPosRotY(position, rotation.y, index);
          break;
        }
      }
      i++;
      if (i >= num) {
        return false;
      }
    }
  } else {
    GmkRouteNavi::CreateInfo createInfo(m_gmkRoutedEnemy);
    createInfo.unknown0c = ml::mtRandf1(-1.0f, 1.0f);
    navi->create(createInfo);
    if (!navi->isValid()) {
      return false;
    }
    GmkRouteNavi::InitResult result;
    const GmkRoutedEnemy::Data *data = m_gmkRoutedEnemy->getData();
    int popIndex = data->unknown14;
    if (popIndex < 0) {
      if (!navi->initAtRandom(result)) {
        return false;
      }
    } else {
      // Read once here (decision 61): with data->unknown00 in the call to init, or getData() again, the load comes later and 25 words differ.
      int firstIndex = data->unknown00;
      if (!m_gmkRoutedEnemy->isPopPointRouteEnd(*navi)) {
        if (!navi->init(result, popIndex - firstIndex, 0.0f)) {
          return false;
        }
      }
      if (!(data->unknown0c & GmkRoute::FLAG_UNKNOWN_0)) {
        bool isReverse = navi->unknowna4;
        int from;
        int to;
        bool isFrom = isReverse;
        if (data->unknown00 == data->unknown14 || data->unknown04 - 1 == data->unknown14) {
          if (data->unknown00 == data->unknown14) {
            isFrom = !isReverse;
            if (isFrom) {
              from = data->unknown00;
              to = data->unknown00 + 1;
            } else {
              from = data->unknown00 + 1;
              to = data->unknown00;
            }
          } else {
            from = data->unknown14;
            to = data->unknown14 - 1;
            if (!isReverse) {
              from = data->unknown14 - 1;
              to = data->unknown14;
            }
          }
          mm::Vec3 fromPosition;
          mm::Vec3 toPosition;
          if (!m_gmkRoutedEnemy->getRoutePointPos(fromPosition, from - data->unknown00) || !m_gmkRoutedEnemy->getRoutePointPos(toPosition, to - data->unknown00)) {
            return false;
          }
          result.position = isFrom ? fromPosition : toPosition;
          result.direction = toPosition - fromPosition;
          if (!result.direction.unknown003()) {
            result.direction.unknown001();
          }
        }
      }
    }
    position = result.position;
    rotation.y = atan2f(result.direction.x, result.direction.z);
  }
  rotation.z = 0.0f;
  rotation.x = 0.0f;
  if (info.unknown0c != 0) {
    mm::Vec3 start = position;
    start.y += 3.0f;
    if (!getYSnapPos(position, start, 6.0f)) {
      return false;
    }
    if (!isNaviMeshExist(position)) {
      return false;
    }
  }
  return true;
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemyPoint>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemy>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedEnemy>::resize(size_t);
