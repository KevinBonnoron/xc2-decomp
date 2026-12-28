#include "ui/plugin/ui_object_offset_plugin.h"

#include "framework/memory/framework_memory.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_object_plugin.h"
#include "ui/ui_util.h"

namespace ui {

UIObjectOffsetPlugin::UIObjectOffsetPlugin() {
  unknown7c.x = 0;
  unknown7c.y = 0;
  unknown80.x = 0xffff;
  unknown80.y = 0xffff;
}

UIObjectOffsetPlugin::~UIObjectOffsetPlugin() { ; }

UIObjectOffsetPlugin *UIObjectOffsetPlugin::create(u32 handle) {
// __LINE__ is the line argument of the operator new call.
#line 42
  UIObjectOffsetPlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectOffsetPlugin();
  plugin->addRef();
  if (!UIObjectPluginUtil::attachPlugin(handle, plugin) && plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

void UIObjectOffsetPlugin::execute(UIObjectAcc &acc) {
  UIObjectPlugin::execute(acc);
  if (acc.isDisp()) {
    mm::Rect<s16> rect;
    acc.getRect(rect, UIObjectAcc::RECT_GLOBAL | UIObjectAcc::RECT_SCALED);
    s16 offsetX = 0;
    if (unknown80.x != 0) {
      s16 deltaX = unknown7c.x - (rect.x + rect.width / 2);
      if (unknown80.x < mm::abs(deltaX)) {
        deltaX = (deltaX < 0 ? -1 : 1) * unknown80.x;
      }
      offsetX = deltaX;
    }
    s16 offsetY = 0;
    if (unknown80.y != 0) {
      s16 deltaY = unknown7c.y - (rect.y + rect.height / 2);
      if (unknown80.y < mm::abs(deltaY)) {
        deltaY = (deltaY < 0 ? -1 : 1) * unknown80.y;
      }
      offsetY = deltaY;
    }
    mm::Pnt<s16> center;
    acc.getPosCenter(center);
    center.x += offsetX;
    center.y += offsetY;
    acc.setPosCenter(center);
    acc.isDebugDraw();
  }
}

const mm::mtl::RTTI *UIObjectOffsetPlugin::getRTTI() const { return &m_rtti; }

bool UIObjectOffsetPlugin::isNeedUpdate(UIObjectAcc &acc) { return true; }

} // namespace ui
