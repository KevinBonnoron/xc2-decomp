#include "ui/plugin/ui_object_pos_plugin.h"

#include "framework/memory/framework_memory.h"
#include "mm_math/mm_rect.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UIObjectPosPlugin::UIObjectPosPlugin() : unknown7c(0, 0), unknown80(false), unknown8c(0), unknown90(false) {
  unknown82 = 0;
  unknown84 = 0;
  unknown86 = 0;
  unknown88 = 0;
}

UIObjectPosPlugin::~UIObjectPosPlugin() { ; }

UIObjectPosPlugin *UIObjectPosPlugin::create(u32 handle, s16 x, s16 y) {
// __LINE__ is the line argument of the operator new call.
#line 49
  UIObjectPosPlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectPosPlugin();
  plugin->addRef();
  if (UIObjectPluginUtil::attachPlugin(handle, plugin)) {
    plugin->unknown7c.x = x;
    plugin->unknown7c.y = y;
  } else if (plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

void UIObjectPosPlugin::execute(UIObjectAcc &acc) {
  UIObjectDispPlugin::execute(acc);
  if (!acc.isDisp()) {
    return;
  }
  mm::Rect<s16> rect;
  mm::Pnt<s16> pos(unknown7c);
  acc.getRect(rect, UIObjectAcc::RECT_SCALED);
  switch (unknown8c) {
  case 1:
    pos.y -= rect.height / 2;
    break;
  case 2:
    pos.y += rect.height / 2;
    break;
  case 3:
    pos.x -= rect.width / 2;
    break;
  case 4:
    pos.x += rect.width / 2;
    break;
  }
  if (unknown80) {
    mm::Rect<s16> adjustRect(rect);
    if (unknown82 != 0 || unknown84 != 0) {
      adjustRect.x = pos.x - rect.width / 2;
      adjustRect.y = pos.y - rect.height / 2;
      adjustRect.x += (rect.width - unknown82) / 2;
      adjustRect.y += (rect.height - unknown84) / 2;
      adjustRect.width = unknown82;
      adjustRect.height = unknown84;
    } else {
      adjustRect.width = unknown86 + rect.width;
      adjustRect.height = unknown88 + rect.height;
      adjustRect.x = pos.x - adjustRect.width / 2;
      adjustRect.y = pos.y - adjustRect.height / 2;
    }
    unknown90 = UIUtil::adjustScreen(adjustRect);
    pos.x = adjustRect.x + adjustRect.width / 2;
    pos.y = adjustRect.y + adjustRect.height / 2;
    acc.setScreenAdjusting(unknown90);
  }
  acc.setPosCenter(pos);
}

const mm::mtl::RTTI *UIObjectPosPlugin::getRTTI() const { return &m_rtti; }

bool UIObjectPosPlugin::isNeedUpdate(UIObjectAcc &acc) { return true; }

} // namespace ui
