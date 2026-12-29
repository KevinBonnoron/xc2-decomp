#include "gmk/gmk_foot_print.h"

#include "eflib/effect_send_param.h"
#include "framework/debug/debug_draw.h"
#include "framework/effect/effect_manager.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/field/gf_field_manager.h"
#include "gf/game/gf_game_cond.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "gmk/gmk_set.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"

namespace fw {
class EffectPack;
enum EF_CATEGORY : int;
} // namespace fw

namespace gmk {

template bool TGmkList<GmkRoutedFootPrint, GmkRoutedFootPrint::BdatInfo, 1414547026u, 2u, GmkRoutedFootPrintGobCustom>::initGmkBdatInfo(GmkRoutedFootPrint::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkRoutedFootPrintPoint, GmkRoutedFootPrintPoint::BdatInfo, 1347438162u, 1u, GmkRoutedFootPrintPointGobCustom>::initGmkBdatInfo(GmkRoutedFootPrintPoint::BdatInfo &, int &,
                                                                                                                                                       const AGmkBase &);

void GmkRoutedFootPrint::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  unknown00 = reinterpret_cast<const char *>(bdat.getValCheck("FootEffect", id, BDAT_TYPE_UNKNOWN_7));
  m_scenarioFlagCond = ScenarioFlagCond(bdat, id);
  m_questFlagCond = QuestFlagCond(bdat, id);
  unknown08 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
}

bool GmkRoutedFootPrint::BdatInfo::isPopCondMatched() const {
  if (m_scenarioFlagCond.isEnable() && !m_scenarioFlagCond.isMatch()) {
    return false;
  }
  if (m_questFlagCond.isEnable() && !m_questFlagCond.isMatch()) {
    return false;
  }
  if (unknown08 != 0 && !gf::GfGameCond::isGameCond(unknown08)) {
    return false;
  }
  return true;
}

GmkRoutedFootPrint::GmkRoutedFootPrint() : unknown48(nullptr), unknown50{} {}

GmkType GmkRoutedFootPrint::getGmkType() const { return GMK_TYPE; }

u32 GmkRoutedFootPrint::getRoutePointNum() const { return getData()->unknown10 - getData()->unknown0c; }

const GmkRoutedFootPrintPointList *GmkRoutedFootPrint::getBindedRoutePointList() const {
  return static_cast<const GmkRoutedFootPrintPointList *>(m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_ROUTED_FOOT_PRINT_POINT]);
}

const GmkRoutedFootPrintPoint *GmkRoutedFootPrint::getRoutePoint(u32 index) const {
  const GmkRoutedFootPrintPointList *list = getBindedRoutePointList();
  if (list == nullptr) {
    return nullptr;
  }
  u32 pointIndex = getData()->unknown0c + index;
  if (list->getInstNum() > pointIndex) {
    return static_cast<const GmkRoutedFootPrintPoint *>(list->TGmkList::getInst(pointIndex));
  }
  return nullptr;
}

bool GmkRoutedFootPrint::getRoutePointPos(mm::Vec3 &position, u32 index) const {
  const GmkRoutedFootPrintPoint *point = getRoutePoint(index);
  if (point == nullptr || !point->isValid()) {
    return false;
  }
  position = point->getData()->unknown00;
  return true;
}

void GmkRoutedFootPrint::debugDraw() const {
  AGmkBase::debugDraw();
  if (!isValid()) {
    return;
  }
  debugDrawRoute(mm::Col4::yellow);
}

void GmkRoutedFootPrint::debugDraw(bool isSelected) const {
  if (!isValid()) {
    return;
  }
  mm::Col4 color;
  if (isSelected) {
    color = mm::Col4::yellow;
  } else {
    color = mm::Col4::gray;
  }
  debugDrawRoute(color);
}

void GmkRoutedFootPrint::debugDrawRoute(const mm::Col4 &color) const {
  u32 num = getRoutePointNum();
  for (u32 i = 0; i + 1 < num; i++) {
    mm::Vec3 start;
    mm::Vec3 end;
    if (getRoutePointPos(start, i) && getRoutePointPos(end, i + 1)) {
      fw::debug::drawLine(start, end, color);
    }
  }
}

bool GmkRoutedFootPrint::getNearestPos(mm::Vec3 &nearestPos, const mm::Vec3 &position) const {
  u32 num = getRoutePointNum();
  if (num < 2) {
    return false;
  }
  mm::Vec3 previous;
  if (!getRoutePointPos(previous, 0)) {
    return false;
  }
  mm::Vec3 nearest;
  f32 best = 1.0e12f;
  for (u32 i = 1; i < num; i++) {
    mm::Vec3 current;
    if (!getRoutePointPos(current, i)) {
      return false;
    }
    mm::Line2 line;
    line.unknown001(previous, current);
    f32 distance = line.getNearestPos(nearest, position);
    if (distance < best) {
      nearestPos = nearest;
      best = distance;
    }
    previous = current;
  }
  return true;
}

void GmkRoutedFootPrint::update(f32 deltaTime) {
  AGmkBase::update(deltaTime);
  if (!isValid()) {
    return;
  }
  bool isMatch = getBdatInfo()->isPopCondMatched();
  u32 num = getRoutePointNum();
  bool isEven = true;
  for (u32 i = 0; i < num; i++, isEven = !isEven) {
    GmkRoutedFootPrintPoint *point = const_cast<GmkRoutedFootPrintPoint *>(getRoutePoint(i));
    if (point == nullptr || !point->isValid()) {
      continue;
    }
    void *data = unknown50[isEven ? 0 : 1];
    if (data == nullptr) {
      continue;
    }
    if (isMatch) {
      point->updateConcrete(data, deltaTime);
    } else {
      point->disposeEffInst(false);
    }
  }
}

void GmkRoutedFootPrint::create(const CreateInfo &info) {
  AGmkBase::create(info);
  if (info.unknown10 == nullptr) {
    dispose();
    return;
  }
  const BdatInfo *bdatInfo = getBdatInfo();
  if (bdatInfo->unknown00 != nullptr && bdatInfo->unknown00[0] != '\0') {
    fw::EffectPack *pack = gf::GfFieldManager::getEffectPack();
    if (pack != nullptr) {
      mm::mtl::FixStr<32> effectName = bdatInfo->unknown00;
      unknown50[0] = fw::EffectManager::get()->search(effectName.c_str(), pack);
      effectName[effectName.length() - 1]++;
      unknown50[1] = fw::EffectManager::get()->search(effectName.c_str(), pack);
    }
  }
}

void GmkRoutedFootPrint::dispose() {
  AGmkBase::dispose();
  unknown50[0] = nullptr;
  unknown50[1] = nullptr;
}

GmkRoutedFootPrintPoint::GmkRoutedFootPrintPoint() : unknown50(0), unknown54(true) {
  DistHvCond cond;
  cond.set(30.0f, 10.0f);
  m_distHvCond = cond;
}

GmkType GmkRoutedFootPrintPoint::getGmkType() const { return GMK_TYPE; }

bool GmkRoutedFootPrintPoint::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

void GmkRoutedFootPrintPoint::applyEffectParam(bool isDisp) const {
  if (unknown50 == 0) {
    return;
  }
  effect::SendParam param;
  const Data *data = getData();
  const mm::Vec3 &point = data->unknown00;
  mm::Vec3 position;
  mm::Quat rotation;
  mm::Vec3 start = mm::Vec3::unitY * 2.0f + point;
  if (!getYSnapPosRot(position, rotation, start, 4.0f)) {
    position = point;
    rotation = mm::Quat::identity;
  }
  param.unknown00.setRotY(data->unknown0c);
  mm::Mat44 transform;
  mm::unknown001(transform, rotation);
  mm::Mat44 result;
  result.unknown001(param.unknown00, transform);
  param.unknown00 = result;
  param.unknown00.unknown025(position);
  param.unknowna3 = unknown54 && debugIsDispGmkType(getGmkType());
  fw::EffectManager::get()->setParam(unknown50, &param);
}

void GmkRoutedFootPrintPoint::validateDisp() const {
  if (unknown50 == 0) {
    return;
  }
  bool isDisp = unknown54 && debugIsDispGmkType(getGmkType());
  fw::EffectManager::get()->setDisp(unknown50, isDisp);
}

void GmkRoutedFootPrintPoint::createEffInst(void *data) {
  const GmkSet *set = m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet;
  if (set != nullptr && set->m_createInfo.unknown24) {
    return;
  }
  if (unknown50 != 0) {
    fw::EffectManager::get()->dead(unknown50);
    unknown50 = 0;
  }
  unknown50 = fw::EffectManager::get()->create(data, true);
  fw::EffectManager::get()->setCategory(unknown50, static_cast<fw::EF_CATEGORY>(1));
  applyEffectParam(false);
}

void GmkRoutedFootPrintPoint::updateConcrete(void *data, f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid()) {
    return;
  }
  u32 effect = unknown50;
  bool isCondMatched = m_distHvCond.isMatch(getData()->unknown00);
  if (effect == 0) {
    if (isCondMatched) {
      createEffInst(data);
    }
  } else if (!isCondMatched) {
    disposeEffInst(false);
  }
}

void GmkRoutedFootPrintPoint::disposeEffInst(bool isFadeOut) {
  if (unknown50 != 0) {
    fw::EffectManager::get()->dead(unknown50);
    unknown50 = 0;
  }
}

void GmkRoutedFootPrintPoint::dispose() {
  disposeEffInst(false);
  m_createInfo.unknown00 = 0;
  m_createInfo.unknown08 = nullptr;
  m_createInfo.unknown10 = nullptr;
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkRoutedFootPrint::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrint>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrint>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrint>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrintPoint::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrintPoint::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrintPoint::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrintPoint>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrintPoint>::extend(size_t, size_t);

template void mm::mtl::Vector<gmk::GmkRoutedFootPrint::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutedFootPrint::BdatInfo>::resize(size_t);
