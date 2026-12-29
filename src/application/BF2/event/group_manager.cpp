#include "event/group_manager.h"

#include "event/manager.h"
#include "framework/debug/debug_draw.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"

namespace event {

GroupManager::GroupManager() : unknown10(0), unknown450(mm::Mat44::identity), unknown490(0.0f) {}

void GroupManager::push(const CharaObj *chara) { m_group.push(chara); }

void GroupManager::pop(const CharaObj *chara) { m_group.pop(chara); }

void GroupManager::clear() {
  unknown450 = mm::Mat44::identity;
  unknown490 = 0.0f;
  m_group.clear();
}

void GroupManager::setDisp(bool isDisp) {
  if (isDisp) {
    unknown10 |= DISP_FLAG_UNKNOWN_0;
  } else {
    unknown10 &= ~DISP_FLAG_UNKNOWN_0;
  }
}

bool GroupManager::isDisp() const { return (unknown10 & DISP_FLAG_UNKNOWN_0) != 0; }

void GroupManager::update() {
  if (!m_group.empty()) {
    m_group.update(true);
    unknown450.setRotY(m_group.unknown003());
    // The game adds a literal 0.0 to each component (fadd with the zero register, 0x71000e1b04); Group::unknown001() returns
    // the position by value (a by-reference accessor gives the loads of x, y, z in the other order, measured).
    unknown450.setTrans(m_group.unknown001() + mm::Vec3(0.0f, 0.0f, 0.0f));
    unknown490 = m_group.unknown002();
  }
}

void GroupManager::render() {
  if (!isDisp() || m_group.empty()) {
    return;
  }
  ml::ScnObjCam *cam = Manager::sys()->getScn()->getCam(-1);
  mm::Mat44 matrix;
  matrix.setRotY(m_group.unknown003());
  const mm::Vec3 center = m_group.unknown001();
  matrix.unknown025(mm::Vec3(center.x, center.y, center.z));
  const mm::Col4 color(0.5f, 0.3f, 0.0f, 1.0f);
  fw::debug::drawCircleLine(matrix, m_group.unknown002(), mm::Col4(color));
  fw::debug::drawLine(m_group.unknown001(), m_group.unknown001() + mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, m_group.unknown002())), mm::Col4(color));
  mm::Vec3 screen;
  if (ml::ScnCamUtil::getScreenPos(screen, cam, m_group.unknown001())) {
    // The label uses word stores at 0x71000e1cf8 rather than the two 64-bit stores used for the circle and line.
    mm::Col4 label;
    label.r = color.r;
    label.g = color.g;
    label.b = color.b;
    label.a = color.a;
    fw::debug::drawFontColor(label);
    fw::debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y) - 15, "CENTER");
  }
}

void GroupManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_4:
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_16:
    render();
    break;
  default:
    break;
  }
}

} // namespace event
