#include "framework/memory/framework_memory.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "types.h"
#include "ui/plugin/ui_object_dock_plugin.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_object_plugin.h"
#include "ui/ui_util.h"

namespace ui {

UIObjectDockPlugin::UIObjectDockPlugin(u32 target) : unknown1c(target), unknown20(0, 0), unknown24(0), unknown28(0), unknown2c(0), unknown30(0, 0, 0, 0) { UIUtil::isValid(target); }

UIObjectDockPlugin::~UIObjectDockPlugin() { ; }

UIObjectDockPlugin *UIObjectDockPlugin::create(u32 handle, s16 offsetX, s16 offsetY, u32 target) {
// __LINE__ is the line argument of the operator new call.
#line 53
  UIObjectDockPlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectDockPlugin(target);
  plugin->addRef();
  if (UIObjectPluginUtil::attachPlugin(handle, plugin)) {
    plugin->unknown20.x = offsetX;
    plugin->unknown20.y = offsetY;
  } else if (plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

const mm::mtl::RTTI *UIObjectDockPlugin::getRTTI() const { return &m_rtti; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: UIObjectDockPlugin::execute (0x71006e67ec, 206 instructions), which loads the width and the height separately. Tested in place on unknown30: 207 instructions as one condition,
// nested or negated; 206 with one wrong branch target with the height first.
static inline bool hasArea(const mm::Rect<s16> &rect) { return rect.width >= 1 && rect.height >= 1; }

void UIObjectDockPlugin::execute(UIObjectAcc &acc) {
  if (!UIUtil::isValid(unknown1c)) {
    return;
  }
  s16 width;
  // Declared before the target: the order sets the game's stack layout.
  mm::Pnt<s16> pos;
  UIObjectAcc target(unknown1c);
  if (!target.isValid() || !target.isDisp()) {
    return;
  }
  s16 height;
  acc.getSize(true, width, height);
  width = width / 2;
  height = height / 2;
  {
    mm::Rect<s16> rect;
    target.getRect(rect, UIObjectAcc::RECT_SCALED);
    pos.x = rect.x + rect.width / 2;
    pos.y = rect.y + rect.height / 2;
    s16 dir = 1;
    if (unknown2c != 0) {
      dir = -dir;
    }
    switch (unknown24) {
    case 0:
      pos.x = rect.x - width * dir;
      break;
    case 1:
      pos.x = rect.width / 2 + width * dir + pos.x;
      break;
    case 2:
      pos.y = rect.y - height * dir;
      break;
    case 3:
      pos.y = rect.height / 2 + height * dir + pos.y;
      break;
    case 4:
      pos.x = rect.x - width * dir;
      pos.y = rect.y - height * dir;
      break;
    case 5:
      pos.x = rect.x - width * dir;
      pos.y = rect.height / 2 + height * dir + pos.y;
      break;
    case 6:
      pos.x = rect.width / 2 + width * dir + pos.x;
      pos.y = rect.y - height * dir;
      break;
    case 7:
      pos.x = rect.width / 2 + width * dir + pos.x;
      pos.y = rect.height / 2 + height * dir + pos.y;
      break;
    }
    switch (unknown28) {
    case 0:
      pos.x = unknown20.x + pos.x;
      pos.y = unknown20.y + pos.y;
      break;
    case 1:
      pos.x = unknown20.x + pos.x;
      pos.y = pos.y - rect.height / 2 + height;
      break;
    case 2:
      pos.x = unknown20.x + pos.x;
      pos.y = pos.y + rect.height / 2 - height;
      break;
    case 3:
      pos.x = pos.x - rect.width / 2 + width;
      pos.y = unknown20.y + pos.y;
      break;
    case 4:
      pos.x = pos.x + rect.width / 2 - width;
      pos.y = unknown20.y + pos.y;
      break;
    }
    if (hasArea(unknown30)) {
      mm::Rect<s16> area(mm::Pnt<s16>(pos.x - width, pos.y - height), mm::Pnt<s16>(width * 2, height * 2));
      if (UIUtil::adjustRect(area, unknown30)) {
        pos.x = area.x + width;
        pos.y = area.y + height;
      }
    }
  }
  acc.setPosCenter(pos);
  mm::Mat44 matrix;
  target.getMatrix(matrix);
  acc.setMatrix(matrix);
  UIObjectPlugin::execute(acc);
}

bool UIObjectDockPlugin::isNeedUpdate(UIObjectAcc &acc) { return acc.isDisp(); }

} // namespace ui
