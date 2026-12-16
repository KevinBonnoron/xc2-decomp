#include "event/group_manager.h"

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
