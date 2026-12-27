#include "event/mani_manager.h"

#include "event/i_mani_callback.h"
#include "event/manager.h"
#include "framework/debug/debug_draw.h"
#include "fw/fw_coli_check.h"
#include "ml/attr_transform.h"
#include "ml/dev_graph.h"
#include "ml/event_view.h"
#include "ml/scn.h"
#include "ml/win_view.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "scn/scn_debug.h"

namespace event {

ManiManager::ManiManager()
    : unknown22030(MANI_TYPE_UNKNOWN_1), unknown22040(mm::Mat44::identity), unknown22080(mm::Mat44::identity), unknown220c0(mm::Mat44::identity), unknown22100(mm::Mat44::identity),
      unknown22140(mm::Mat44::identity) {}

void ManiManager::adjestPosY(mm::Vec3 &position) {
  mm::Vec3 result = position;
  mm::Vec3 start;
  start.x = position.x;
  start.y = position.y + 1.0f;
  start.z = position.z;
  if (fw::ColiCheck::getSnapPos(result, start, 6.0f, 0xffffffff)) {
    position = result;
  }
}

// Inferred role: appends the item of a callback and marks the manipulator active; original name unknown.
void ManiManager::unknown905(IManiCallback *callback, const mm::Mat44 &origin, const mm::Mat44 &inverse, const mm::Mat44 &local, const mm::Mat44 &localOrigin) {
  Item item = {callback, origin, inverse, local, localOrigin};
  unknown20.push_back(item);
  unknown18.set(FLAG_UNKNOWN_2);
}

// 0x7100108d40, 2014 instructions. Written through current, the address of the type stays in a register as in the game; the item is appended in each case.
// Ruling 8: the stores after the manipulator is created are written out in the three cases; as a member helper they give 1470 instructions.
void ManiManager::addManipulate(IManiCallback *callback, MANI_TYPE type) {
  if (!unknown18.test(FLAG_UNKNOWN_0) || !unknown1c.test(DEBUG_FLAG_UNKNOWN_0)) {
    return;
  }
  MANI_TYPE &current = unknown22030;
  if (type == MANI_TYPE_UNKNOWN_0 || current == type) {
    type = current;
  } else {
    clearManipulate();
  }
  if (exist(unknown20, callback)) {
    return;
  }
  IManiCallback::StartParam param;
  mm::Mat44 origin;
  mm::Mat44 inverse;
  mm::Mat44 local;
  mm::Mat44 localOrigin;
  switch (type) {
  case MANI_TYPE_UNKNOWN_1: {
    if (!callback->OnManiStartPos(param)) {
      return;
    }
    origin = param.unknown00;
    inverse.unknown014(origin);
    local = param.unknown40;
    localOrigin = local * origin;
    if (unknown20.empty()) {
      ml::AttrTransform transform;
      transform.clear();
      transform.unknown30 = local;
      transform.unknown130 |= ml::AttrTransform::FLAG_UNKNOWN_0;
      transform.update();
      ml::Scn *scn = Manager::get()->getScn();
      scn->m_scnDebug->clrManipulator();
      scn->m_scnDebug->setManipulatorTrans(&origin, nullptr);
      scn->m_scnDebug->getManipulator()->setTrans(transform);
      current = type;
      unknown22040 = origin;
      unknown22080 = local;
      unknown220c0 = local * origin;
      unknown22100.unknown014(unknown220c0);
      unknown22140 = transform.unknown70;
    }
    unknown905(callback, origin, inverse, local, localOrigin);
    break;
  }
  case MANI_TYPE_UNKNOWN_2: {
    if (!callback->OnManiStartRot(param)) {
      return;
    }
    origin = param.unknown00;
    inverse.unknown014(origin);
    local = param.unknown40;
    localOrigin = local * origin;
    if (unknown20.empty()) {
      ml::AttrTransform transform;
      transform.clear();
      transform.unknown30 = local;
      transform.unknown130 |= ml::AttrTransform::FLAG_UNKNOWN_0;
      transform.update();
      ml::Scn *scn = Manager::get()->getScn();
      scn->m_scnDebug->clrManipulator();
      scn->m_scnDebug->setManipulatorRot(&origin, nullptr);
      scn->m_scnDebug->getManipulator()->setTrans(transform);
      current = type;
      unknown22040 = origin;
      unknown22080 = local;
      unknown220c0 = local * origin;
      unknown22100.unknown014(unknown220c0);
      unknown22140 = transform.unknown70;
    }
    unknown905(callback, origin, inverse, local, localOrigin);
    break;
  }
  case MANI_TYPE_UNKNOWN_3: {
    if (!callback->OnManiStartTar(param)) {
      return;
    }
    origin = param.unknown00;
    inverse.unknown014(origin);
    local = param.unknown40;
    localOrigin = local * origin;
    if (unknown20.empty()) {
      ml::AttrTransform transform;
      transform.clear();
      transform.unknown30 = local;
      transform.unknown130 |= ml::AttrTransform::FLAG_UNKNOWN_0;
      transform.update();
      ml::Scn *scn = Manager::get()->getScn();
      scn->m_scnDebug->clrManipulator();
      scn->m_scnDebug->setManipulatorTrans(&origin, nullptr);
      scn->m_scnDebug->getManipulator()->setTrans(transform);
      current = type;
      unknown22040 = origin;
      unknown22080 = local;
      unknown220c0 = local * origin;
      unknown22100.unknown014(unknown220c0);
      unknown22140 = transform.unknown70;
    }
    unknown905(callback, origin, inverse, local, localOrigin);
    break;
  }
  default:
    return;
  }
}

bool ManiManager::exist(mm::mtl::FixedVector<Item, ITEM_UNKNOWN_512> &items, IManiCallback *callback) {
  for (u32 i = 0; i < items.size(); i++) {
    if (items[i].m_iManiCallback == callback) {
      return true;
    }
  }
  return false;
}

void ManiManager::removeManipulate(IManiCallback *callback) {
  if (!unknown18.test(FLAG_UNKNOWN_0) || !unknown1c.test(DEBUG_FLAG_UNKNOWN_0)) {
    return;
  }
  if (!exist(unknown20, callback)) {
    return;
  }
  for (Item *it = unknown20.begin(); it != unknown20.end(); ++it) {
    if (it->m_iManiCallback == callback) {
      unknown20.erase(it);
      break;
    }
  }
  if (unknown20.empty()) {
    clearManipulate();
  }
}

void ManiManager::changeManipulate(MANI_TYPE type) {
  switch (type) {
  case MANI_TYPE_UNKNOWN_0:
    clearManipulate();
    break;
  case MANI_TYPE_UNKNOWN_1: {
    mm::mtl::FixedVector<Item, ITEM_UNKNOWN_512> items = unknown20;
    clearManipulate();
    for (u32 i = 0; i < items.size(); i++) {
      addManipulate(items[i].m_iManiCallback, MANI_TYPE_UNKNOWN_1);
    }
    break;
  }
  case MANI_TYPE_UNKNOWN_2: {
    mm::mtl::FixedVector<Item, ITEM_UNKNOWN_512> items = unknown20;
    clearManipulate();
    for (u32 i = 0; i < items.size(); i++) {
      addManipulate(items[i].m_iManiCallback, MANI_TYPE_UNKNOWN_2);
    }
    break;
  }
  case MANI_TYPE_UNKNOWN_3: {
    mm::mtl::FixedVector<Item, ITEM_UNKNOWN_512> items = unknown20;
    clearManipulate();
    for (u32 i = 0; i < items.size(); i++) {
      addManipulate(items[i].m_iManiCallback, MANI_TYPE_UNKNOWN_3);
    }
    break;
  }
  }
}

void ManiManager::create() {
  if (!unknown18.test(FLAG_UNKNOWN_1)) {
    Manager::get()->getScn()->getView(-1)->attachWorkEvent(this, false);
    unknown18.set(FLAG_UNKNOWN_1);
  }
  unknown20.clear();
}

void ManiManager::clear() {
  clearManipulate();
  if (unknown18.test(FLAG_UNKNOWN_1)) {
    Manager::get()->getScn()->getView(-1)->detachWorkEvent(this);
    unknown18.set(FLAG_UNKNOWN_1, false);
  }
  unknown20.clear();
  unknown18.clear();
}

void ManiManager::update() {
  if (unknown18.test(FLAG_UNKNOWN_0) && unknown1c.test(DEBUG_FLAG_UNKNOWN_0) && unknown18.test(FLAG_UNKNOWN_2)) {
    updateManipulate();
  }
}

void ManiManager::clearManipulate() {
  unknown20.clear();
  unknown22030 = MANI_TYPE_UNKNOWN_1;
  Manager::get()->getScn()->m_scnDebug->clrManipulator();
  unknown18.set(FLAG_UNKNOWN_2, false);
}

void ManiManager::render() {
  if (!unknown18.test(FLAG_UNKNOWN_0) || !unknown1c.test(DEBUG_FLAG_UNKNOWN_0)) {
    return;
  }
  for (Item *it = unknown20.begin(); it != unknown20.end(); ++it) {
    IManiCallback::RenderParam param;
    param.unknown00 = mm::Col4(0.8f, 1.0f, 0.8f, 0.5f);
    it->m_iManiCallback->OnManiRender(param);
  }
  if (unknown20.empty()) {
    return;
  }
  int width = ml::DevGraph::getRootWidth();
  fw::debug::drawSquare2D(mm::Rect<s32>(width - 160, 145, 150, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
  fw::debug::drawLineSquare2D(mm::Rect<s32>(width - 160, 145, 150, 25), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  int textX = width - 155;
  if (unknown22030 == MANI_TYPE_UNKNOWN_1) {
    fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  } else {
    fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
  }
  fw::debug::drawFont(textX, 150, "W:Pos");
  textX = width - 110;
  if (unknown22030 == MANI_TYPE_UNKNOWN_2) {
    fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  } else {
    fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
  }
  fw::debug::drawFont(textX, 150, "E:Rot");
  textX = width - 65;
  if (unknown22030 == MANI_TYPE_UNKNOWN_3) {
    fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  } else {
    fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
  }
  fw::debug::drawFont(textX, 150, "R:Tar");
}

void ManiManager::setEnable(bool isEnable) {
  if (isEnable) {
    unknown18.set(FLAG_UNKNOWN_0, true);
  } else {
    clearManipulate();
    unknown18.set(FLAG_UNKNOWN_0, false);
  }
}

void ManiManager::setAdjestPosEnable(bool isEnable) { unknown18.set(FLAG_UNKNOWN_3, isEnable); }

bool ManiManager::isAdjestPosEnable() const { return unknown18.test(FLAG_UNKNOWN_3); }

void ManiManager::setDebugEnable(bool isEnable) { unknown1c.set(DEBUG_FLAG_UNKNOWN_0, isEnable); }

bool ManiManager::OnKeyDown(ml::EventView *view) {
  if (!unknown18.test(FLAG_UNKNOWN_0) || !unknown1c.test(DEBUG_FLAG_UNKNOWN_0) || !unknown18.test(FLAG_UNKNOWN_2)) {
    return false;
  }
  switch (view->unknown33) {
  case 'E':
    changeManipulate(MANI_TYPE_UNKNOWN_2);
    return true;
  case 'Q':
    clearManipulate();
    return true;
  case 'R':
    changeManipulate(MANI_TYPE_UNKNOWN_3);
    return true;
  case 'W':
    changeManipulate(MANI_TYPE_UNKNOWN_1);
    return true;
  }
  return false;
}

void ManiManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_16:
    render();
    break;
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  default:
    break;
  }
}

bool ManiManager::OnMouseButtonDown(ml::EventView *view) { return false; }

} // namespace event

template void mm::mtl::FixedVector<event::ManiManager::Item, event::ManiManager::ITEM_UNKNOWN_512>::push_back(const event::ManiManager::Item &);
template void mm::mtl::mtl_detail::copy_construct_n<event::ManiManager::Item>(const event::ManiManager::Item *, size_t, event::ManiManager::Item *, mm::mtl::int_to_type<0>);
