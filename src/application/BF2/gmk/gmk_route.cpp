#include "gmk/gmk_route.h"

#include <math.h>

#include "framework/debug/debug_draw.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "gmk/gmk_map_obj.h"
#include "gmk/gmk_mob/gmk_routed_mob.h"
#include "gmk/gmk_npc/gmk_routed_npc.h"
#include "gmk/gmk_route_navi.h"
#include "gmk/gmk_set.h"
#include "ml/rand.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_line2.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace gmk {

template bool TGmkList<GmkRoute, GmkRoute::BdatInfo, 1448236355u, 5u, GmkRouteGob>::initGmkBdatInfo(GmkRoute::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkRoutePoint, GmkRoutePoint::BdatInfo, 1414550595u, 2u, GmkRoutePointGobCustom>::initGmkBdatInfo(GmkRoutePoint::BdatInfo &, int &, const AGmkBase &);

namespace {

mm::Vec3 getSidePos(const GmkRoutePoint::Data &data, f32 width) {
  mm::Vec3 offset(width * data.unknown10, width * data.unknown14, width * data.unknown18);
  offset.x += data.unknown00.x;
  offset.y += data.unknown00.y;
  offset.z += data.unknown00.z;
  return offset;
}

} // namespace

GmkRoute::GmkRoute() : _48() {}

GmkType GmkRoute::getGmkType() const { return GMK_TYPE; }

// 0x71006060a0, 22 instructions. `return list != nullptr && list->getInstNum() != 0;` is 28: its result is a phi of the false edges and the compare, and the
// null list returns x0; the explicit true return leaves one shared false block for the four failing edges.
bool GmkRoute::isValid() const {
  if (!AGmkBase::isValid()) {
    return false;
  }
  const IGmkList *list = getBindedRoutePointList();
  if (list == nullptr || list->getInstNum() == 0) {
    return false;
  }
  return true;
}

void GmkRoute::create(const CreateInfo &info) { AGmkBase::create(info); }

void GmkRoute::dispose() { AGmkBase::dispose(); }

GmkRouteNavi::CreateInfo::CreateInfo(const GmkRoute *route)
    : unknown00(-1), unknown04(GMK_TYPE_NUM), unknown08(0), unknown0c(0.0f), unknown10(1.0f), unknown14(2.0f), unknown18(16), m_initResult(nullptr) {
  if (route != nullptr) {
    validate(*route);
  }
}

void GmkRouteNavi::CreateInfo::validate(const GmkRoute &route) {
  IGmkList *list = route.m_createBaseInfo.m_ownerGmkEnemyList;
  unknown00 = list->getCreateInfo().m_gmkSet->m_createInfo.unknown04;
  unknown04 = route.getGmkType();
  u32 num = list->getInstNum();
  for (u32 i = 0; i < num; i++) {
    if (list->getInst(i) == &route) {
      unknown08 = i;
    }
  }
}

bool GmkRouteNavi::CreateInfo::isValid() const {
  if (unknown00 <= 0) {
    return false;
  }
  switch (unknown04) {
  case GMK_TYPE_ROUTED_ENEMY:
  case GMK_TYPE_ROUTED_NPC:
  case GMK_TYPE_ROUTED_MAP_OBJ:
  case GMK_TYPE_ROUTED_MOB:
  case GMK_TYPE_ROUTE:
    break;
  default:
    return false;
  }
  return unknown18 != 0;
}

GmkRouteNavi::GmkRouteNavi(const CreateInfo *info)
    : m_createInfo(nullptr), unknown68(1.0f), unknown6c(2.0f), unknown70(nullptr), unknown80(false), unknown90(0.0f, 0.0f, 0.0f), unknowna0(0), unknowna4(false), unknowna8(0), unknownac(0.0f) {
  if (info != nullptr) {
    create(*info);
  }
}

void GmkRouteNavi::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  unknown68 = info.unknown10;
  unknown6c = info.unknown14;
  unknowna0 = 1;
  unknowna8 = 0;
  {
    GmkAcc::CreateInfo accInfo;
    accInfo.unknown00 = info.unknown00;
    accInfo.unknown04 = info.unknown04;
    accInfo.unknown08 = info.unknown08;
    m_gmkAcc.create(accInfo);
  }
  if (isValid()) {
    initIsReverse();
  }
  if (info.m_initResult != nullptr) {
    initAtRandom(*info.m_initResult);
    return;
  }
  unknown70 = &GmkRouteNavi::seqInit;
}

void GmkRouteNavi::dispose() {
  unknownac = 0.0f;
  unknowna4 = false;
  unknowna0 = 0;
  unknown80 = false;
  m_createInfo = CreateInfo(nullptr);
}

void GmkRouteNavi::initIsReverse() {
  u32 flags = getRoute()->getData()->unknown0c;
  if ((flags & (GmkRoute::FLAG_UNKNOWN_1 | GmkRoute::FLAG_UNKNOWN_2)) == (GmkRoute::FLAG_UNKNOWN_1 | GmkRoute::FLAG_UNKNOWN_2)) {
    unknowna4 = ml::mtRandf1() > 0.5f;
  } else if (flags & GmkRoute::FLAG_UNKNOWN_1) {
    unknowna4 = false;
  } else if (flags & GmkRoute::FLAG_UNKNOWN_2) {
    unknowna4 = true;
  }
}

bool GmkRouteNavi::initAtRandom(InitResult &result) {
  if (!isValid()) {
    return false;
  }
  const GmkRoute *route = getRoute();
  if (route == nullptr) {
    return false;
  }
  u32 pointNum = route->getRoutePointNum();
  if (pointNum <= 1) {
    return false;
  }
  u32 index;
  if (unknowna4) {
    index = ml::mtRand(0, pointNum - 1);
  } else {
    index = ml::mtRand(1, pointNum);
  }
  f32 ratio = ml::mtRandf1();
  if (!route->isClosed() && ((unknowna4 && index == 0) || (!unknowna4 && pointNum - 1 == index))) {
    ratio = 0.0f;
  }
  return init(result, index, ratio);
}

void GmkRouteNavi::seqInit(const UpdateInfo &info) {
  if (!isValid()) {
    return;
  }
  initIsReverse();
  unknown70 = isRouteCurve(unknowna0) ? &GmkRouteNavi::seqUpdateOnCurve : &GmkRouteNavi::seqUpdateOnLine;
  (this->*unknown70)(info);
}

void GmkRouteNavi::seqUpdateOnLine(const UpdateInfo &info) {
  const GmkRoute *route = getRoute();
  unknown80 = false;
  int index = unknowna0;
  int prevIndex = validatePointIndex(unknowna4, index - getPointStep());
  const GmkRoutePoint *prev = route->getRoutePoint(prevIndex);
  const GmkRoutePoint *current = route->getRoutePoint(index);
  if (prev == nullptr || current == nullptr) {
    return;
  }
  unknownac = 0.0f;
  unknown80 = true;
  const GmkRoutePoint::Data &prevData = *prev->getData();
  const GmkRoutePoint::Data &currentData = *current->getData();
  f32 width = getWidthRatio();
  mm::Vec3 start = getSidePos(prevData, width);
  mm::Vec3 end = getSidePos(currentData, width);
  unknown90 = end;
  const GmkRoute::Data *routeData = route->getData();
  if (isRouteCurve(unknowna0)) {
    mm::Vec3 diff = start - end;
    f32 length = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 radius = routeData->unknown08 < length * 0.5 ? routeData->unknown08 : length * 0.5f;
    if (radius > 0.0f) {
      mm::Vec3 toTarget = info.position - unknown90;
      f32 dist = sqrtf(toTarget.x * toTarget.x + toTarget.y * toTarget.y + toTarget.z * toTarget.z);
      if (dist < radius + m_createInfo.unknown10) {
        unknowna8 = 0;
        unknown70 = &GmkRouteNavi::seqUpdateOnCurve;
      }
    }
    return;
  }
  if (isArrived(unknown90, info.position)) {
    updateNextPointIndx();
  }
}

void GmkRouteNavi::seqUpdateOnCurve(const UpdateInfo &info) {
  const GmkRoute *route = getRoute();
  unknown80 = false;
  int index = unknowna0;
  int prevIndex = validatePointIndex(unknowna4, index - getPointStep());
  int nextIndex = validatePointIndex(unknowna4, index + getPointStep());
  const GmkRoutePoint *prev = route->getRoutePoint(prevIndex);
  const GmkRoutePoint *current = route->getRoutePoint(index);
  const GmkRoutePoint *next = route->getRoutePoint(nextIndex);
  if (prev == nullptr || current == nullptr || next == nullptr) {
    return;
  }
  unknown80 = true;
  const GmkRoutePoint::Data &prevData = *prev->getData();
  const GmkRoutePoint::Data &currentData = *current->getData();
  const GmkRoutePoint::Data &nextData = *next->getData();
  f32 width = getWidthRatio();
  mm::Vec3 prevPos = getSidePos(prevData, width);
  mm::Vec3 currentPos = getSidePos(currentData, width);
  mm::Vec3 nextPos = getSidePos(nextData, width);
  mm::Vec3 incoming = currentPos - prevPos;
  mm::Vec3 outgoing = nextPos - currentPos;
  f32 incomingLength = sqrtf(incoming.x * incoming.x + incoming.y * incoming.y + incoming.z * incoming.z);
  f32 outgoingLength = sqrtf(outgoing.x * outgoing.x + outgoing.y * outgoing.y + outgoing.z * outgoing.z);
  if (unknowna8 == 0) {
    unknownac = 0.0f;
  } else {
    f32 cosAngle = (incoming.x * outgoing.x + incoming.y * outgoing.y + incoming.z * outgoing.z) / (incomingLength * outgoingLength);
    f32 crossY = incoming.z * outgoing.x - incoming.x * outgoing.z;
    f32 angle = mm::acos(cosAngle);
    if (crossY > 0.0f) {
      unknownac = angle;
    } else {
      unknownac = -angle;
    }
  }
  f32 radius = route->getData()->unknown08;
  f32 incomingRadius = radius < incomingLength * 0.5 ? radius : incomingLength * 0.5f;
  f32 outgoingRadius = radius < outgoingLength * 0.5 ? radius : outgoingLength * 0.5f;
  mm::Vec3 curveStart = currentPos - incoming * (incomingRadius / incomingLength);
  mm::Vec3 curveEnd = currentPos + outgoing * (outgoingRadius / outgoingLength);
  f32 ratio = static_cast<f32>(unknowna8) * (1.0f / static_cast<f32>(m_createInfo.unknown18));
  mm::Vec3 from = curveStart + (currentPos - curveStart) * ratio;
  mm::Vec3 to = currentPos + (curveEnd - currentPos) * ratio;
  unknown90 = from + (to - from) * ratio;
  if (isArrived(unknown90, info.position)) {
    unknowna8++;
    if (m_createInfo.unknown18 <= unknowna8) {
      updateNextPointIndx();
      unknowna8 = 0;
      unknown70 = isRouteCurve(unknowna0) ? &GmkRouteNavi::seqUpdateOnCurve : &GmkRouteNavi::seqUpdateOnLine;
    }
  }
}

int GmkRouteNavi::validatePointIndex(bool &isReverse, int index) const {
  isReverse = this->unknowna4;
  const GmkRoute *route = getRoute();
  bool isClosed = route->isClosed();
  int num = route->getRoutePointNum();
  if (index < 0) {
    index %= num;
    if (isClosed) {
      index += num;
    } else {
      index = -index;
      isReverse = (index / num) & 1;
    }
  }
  if (num <= index) {
    if (isClosed) {
      return index % num;
    }
    index = num - 2;
    isReverse = !((index / num) & 1);
  }
  return index;
}

bool GmkRouteNavi::getPosDirOnLine(mm::Vec3 &position, mm::Vec3 &direction, u32 index, f32 ratio) const {
  const GmkRoute *route = getRoute();
  if (route == nullptr) {
    return false;
  }
  bool isReverse;
  int prevIndex = validatePointIndex(isReverse, index - getPointStep());
  const GmkRoutePoint *prev = route->getRoutePoint(prevIndex);
  const GmkRoutePoint *current = route->getRoutePoint(index);
  if (prev == nullptr || current == nullptr) {
    return false;
  }
  const GmkRoutePoint::Data &prevData = *prev->getData();
  const GmkRoutePoint::Data &currentData = *current->getData();
  f32 width = getWidthRatio();
  mm::Vec3 start = getSidePos(prevData, width);
  direction = getSidePos(currentData, width) - start;
  position = start + direction * ratio;
  return true;
}

bool GmkRouteNavi::getPosDirOnCurve(mm::Vec3 &position, mm::Vec3 &direction, u32 index, f32 ratio) const {
  const GmkRoute *route = getRoute();
  if (route == nullptr) {
    return false;
  }
  bool isReverse;
  int prevIndex = validatePointIndex(isReverse, index - getPointStep());
  int nextIndex = validatePointIndex(isReverse, index + getPointStep());
  const GmkRoutePoint *prev = route->getRoutePoint(prevIndex);
  const GmkRoutePoint *current = route->getRoutePoint(index);
  const GmkRoutePoint *next = route->getRoutePoint(nextIndex);
  if (prev == nullptr || current == nullptr || next == nullptr) {
    return false;
  }
  const GmkRoutePoint::Data &prevData = *prev->getData();
  const GmkRoutePoint::Data &currentData = *current->getData();
  const GmkRoutePoint::Data &nextData = *next->getData();
  f32 width = getWidthRatio();
  mm::Vec3 prevPos = getSidePos(prevData, width);
  mm::Vec3 currentPos = getSidePos(currentData, width);
  mm::Vec3 nextPos = getSidePos(nextData, width);
  mm::Vec3 incoming = currentPos - prevPos;
  mm::Vec3 outgoing = nextPos - currentPos;
  f32 incomingLength = sqrtf(incoming.x * incoming.x + incoming.y * incoming.y + incoming.z * incoming.z);
  f32 outgoingLength = sqrtf(outgoing.x * outgoing.x + outgoing.y * outgoing.y + outgoing.z * outgoing.z);
  f32 radius = route->getData()->unknown08;
  f32 incomingRadius = radius < incomingLength * 0.5 ? radius : incomingLength * 0.5f;
  f32 outgoingRadius = radius < outgoingLength * 0.5 ? radius : outgoingLength * 0.5f;
  mm::Vec3 curveStart = currentPos - incoming * (incomingRadius / incomingLength);
  mm::Vec3 curveEnd = currentPos + outgoing * (outgoingRadius / outgoingLength);
  mm::Vec3 from = curveStart + (currentPos - curveStart) * ratio;
  mm::Vec3 to = currentPos + (curveEnd - currentPos) * ratio;
  direction = to - from;
  position = from + direction * ratio;
  return true;
}

u32 GmkRoute::getRoutePointNum() const { return getData()->unknown04 - getData()->unknown00; }

bool GmkRoute::isClosed() const { return (getData()->unknown0c & FLAG_UNKNOWN_0) != 0; }

void GmkRouteNavi::update(const UpdateInfo &info) {
  if (isValid() && unknown70) {
    (this->*unknown70)(info);
  }
}

void GmkRouteNavi::updateNextPos() {
  UpdateInfo info;
  info.position = unknown90;
  update(info);
}

bool GmkRouteNavi::isArrived(const mm::Vec3 &targetPosition, const mm::Vec3 &position) const {
  f32 height = targetPosition.y - position.y;
  if (unknown6c < height) {
    return false;
  }
  f32 x = targetPosition.x - position.x;
  f32 z = targetPosition.z - position.z;
  f32 distSq = x * x + z * z;
  if (unknown68 * unknown68 < distSq) {
    return false;
  }
  return true;
}

void GmkRouteNavi::debugDraw() {
  mm::Vec3 position = unknown90;
  mm::Mat44 matrix;
  matrix.rows[0][0] = 1.0f;
  matrix.rows[0][1] = 0.0f;
  matrix.rows[0][2] = 0.0f;
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][0] = 0.0f;
  matrix.rows[1][1] = 1.0f;
  matrix.rows[1][2] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][0] = 0.0f;
  matrix.rows[2][1] = 0.0f;
  matrix.rows[2][2] = 1.0f;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][0] = position.x;
  matrix.rows[3][1] = position.y;
  matrix.rows[3][2] = position.z;
  matrix.rows[3][3] = 1.0f;
  fw::debug::drawAxis(matrix, 1.0f);
}

void GmkRouteNavi::updateNextPointIndx() {
  if (unknowna4) {
    unknowna0 = validatePointIndex(unknowna4, unknowna0 - 1);
  } else {
    unknowna0 = validatePointIndex(unknowna4, unknowna0 + 1);
  }
}

const GmkRoutePoint *GmkRoute::getRoutePoint(u32 index) const {
  const IGmkList *list = getBindedRoutePointList();
  if (list == nullptr) {
    return nullptr;
  }
  u32 pointIndex = getData()->unknown00 + index;
  if (list->getInstNum() > pointIndex) {
    return static_cast<const GmkRoutePoint *>(list->getInst(pointIndex));
  }
  return nullptr;
}

f32 GmkRouteNavi::getWidthRatio() const {
  const GmkRoute *route = getRoute();
  if (route == nullptr) {
    return 0.0f;
  }
  f32 width;
  switch (route->getData()->unknown10) {
  case 0:
    return m_createInfo.unknown0c;
  case 1:
    width = m_createInfo.unknown0c > 0.0f ? m_createInfo.unknown0c : -m_createInfo.unknown0c;
    break;
  case 2:
    width = m_createInfo.unknown0c > 0.0f ? -m_createInfo.unknown0c : m_createInfo.unknown0c;
    break;
  default:
    return 0.0f;
  }
  if (unknowna4) {
    width = -width;
  }
  return width;
}

bool GmkRouteNavi::isRouteCurve(int index) const {
  const GmkRoute *route = getRoute();
  const GmkRoutePoint *point = route->getRoutePoint(index);
  if (point != nullptr && (point->getData()->unknown1c & GmkRoutePoint::FLAG_UNKNOWN_0) != 0) {
    return false;
  }
  if (!route->isClosed() && (index == static_cast<int>(route->getRoutePointNum()) - 1 || index == 0)) {
    return false;
  }
  if (route->getRoutePointNum() < 3) {
    return false;
  }
  if (route->getData()->unknown08 <= 0.0f) {
    return false;
  }
  return true;
}

const GmkRoute *GmkRouteNavi::findGmkRouteByBdatId(GmkType type, int bdatId) {
  const AGmkBase *gmk = GmkManager::get()->findFirstGmkInstByBdatId(type, bdatId);
  if (gmk != nullptr) {
    switch (type) {
    case GMK_TYPE_ROUTED_ENEMY:
      return static_cast<const GmkRoutedEnemy *>(gmk);
    case GMK_TYPE_ROUTED_NPC:
      return static_cast<const GmkRoutedNpc *>(gmk);
    case GMK_TYPE_ROUTED_MAP_OBJ:
      return static_cast<const GmkRoutedMapObj *>(gmk);
    case GMK_TYPE_ROUTED_MOB:
      return static_cast<const GmkRoutedMob *>(gmk);
    case GMK_TYPE_ROUTE:
      return static_cast<const GmkRoute *>(gmk);
    default:
      break;
    }
  }
  return nullptr;
}

bool GmkRoute::getRoutePointPos(mm::Vec3 &position, u32 index) const {
  const GmkRoutePoint *point = getRoutePoint(index);
  if (point == nullptr || !point->isValid()) {
    return false;
  }
  position = point->getData()->unknown00;
  return true;
}

void GmkRoute::debugDraw(bool isSelected) const {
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

void GmkRoute::debugDrawRoute(const mm::Col4 &color) const {
  u32 num = getRoutePointNum();
  if (num >= 2) {
    for (u32 i = 0; i + 1 < num; i++) {
      mm::Vec3 start;
      mm::Vec3 end;
      if (getRoutePointPos(start, i) && getRoutePointPos(end, i + 1)) {
        fw::debug::drawLine(start, end, color);
      }
    }
  }
  if (isClosed()) {
    mm::Vec3 start;
    mm::Vec3 end;
    if (getRoutePointPos(start, num - 1) && getRoutePointPos(end, 0)) {
      fw::debug::drawLine(start, end, color);
    }
  }
}

void GmkRoute::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {}

const IGmkList *GmkRoute::getBindedRoutePointList() const { return m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_ROUTE_POINT]; }

void GmkRoute::debugDraw() const {
  AGmkBase::debugDraw();
  if (!isValid()) {
    return;
  }
  debugDrawRoute(mm::Col4::yellow);
}

void GmkRoute::debugUpdateMmf() {}

void GmkRoutePoint::create(const CreateInfo &info) { AGmkBase::create(info); }

void GmkRoutePoint::dispose() { AGmkBase::dispose(); }

void GmkRoutePoint::debugDraw() const {
  isValid();
  if (isValid()) {
    mm::Col4 color;
    color.r = mm::Col3::cyan.r;
    color.g = mm::Col3::cyan.g;
    color.b = mm::Col3::cyan.b;
    color.a = 0.8f;
    const Data *data = getData();
    mm::Vec3 start(data->unknown00.x + data->unknown10, data->unknown00.y + data->unknown14, data->unknown00.z + data->unknown18);
    mm::Vec3 end(data->unknown00.x - data->unknown10, data->unknown00.y - data->unknown14, data->unknown00.z - data->unknown18);
    fw::debug::drawLine(start, end, color);
  }
}

void GmkRoutePoint::debugUpdateMmf() {}

void GmkRoutePointList::createGmk(void *data) {
  TGmkList::createGmk(data);
  unknown004(*this, gmkInsts);
}

bool GmkRoute::getNearestPos(mm::Vec3 &nearestPos, const mm::Vec3 &position) const {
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

} // namespace gmk

// mm::Line2::getNearestPos (1.0.0: 0x7100606464, 109 instructions) is defined in this unit, between GmkRoute::debugUpdateMmf and GmkRoutePoint::create;
// GmkRoute::getNearestPos (0x71005f3d04) calls it out of line. The dot product of the offset and the direction is written out: through
// Vec3::unknown005 the loads of direction come from the inlined member, the reload for the store of `nearestPos.x` is then a second load (Reassociate
// ranks) and the product of the second store has its operands swapped. The cross product is made before the test (the game computes it in the entry
// block).
f32 mm::Line2::getNearestPos(Vec3 &nearestPos, const Vec3 &position) const {
  Vec3 offset = position - start;
  f32 along = offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
  nearestPos.x = direction.x * along;
  nearestPos.y = direction.y * along;
  nearestPos.z = direction.z * along;
  nearestPos += start;
  bool inside = (start - nearestPos).unknown005(end - nearestPos) < 0.0f;
  Vec3 cross;
  cross.unknown004(direction, position - start);
  if (inside) {
    return sqrtf(cross.unknown005(cross));
  }
  f32 startDistance = (position - start).unknown005(position - start);
  f32 endDistance = (position - end).unknown005(position - end);
  if (startDistance > endDistance) {
    nearestPos = end;
    return sqrtf(endDistance);
  }
  nearestPos = start;
  return sqrtf(startDistance);
}

template void mm::mtl::Vector<gmk::GmkRoute::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoute::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoute::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoute>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoute>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoute>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkRoutePoint>::resize(size_t);
template void mm::mtl::Vector<std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi>>::pop_back();
template void mm::mtl::construct_n<std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi>>(std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi> *, size_t);
template void mm::mtl::Vector<std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi>>::expand(size_t, size_t);
template void mm::mtl::Vector<std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi>>::extend(size_t, size_t);
template void mm::mtl::Vector<std::pair<gf::GF_OBJ_HANDLE *, gmk::GmkRouteNavi>>::resize(size_t);
