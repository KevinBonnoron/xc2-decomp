#include "ui/plugin/ui_object_fit_plugin.h"

#include "framework/memory/framework_memory.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UIObjectFitPlugin::UIObjectFitPlugin() : unknown1c(0, 0), unknown20(0, 0), unknown24(0, 0), unknown28(0) {}

UIObjectFitPlugin::~UIObjectFitPlugin() { ; }

UIObjectFitPlugin *UIObjectFitPlugin::create(u32 handle, u32 target, u16 marginX, u16 marginY) {
// __LINE__ is the line argument of the operator new call.
#line 52
  UIObjectFitPlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectFitPlugin();
  plugin->addRef();
  if (UIUtil::isValid(handle) && UIObjectPluginUtil::attachPlugin(handle, plugin)) {
    plugin->unknown1c.x = marginX;
    plugin->unknown1c.y = marginY;
    plugin->unknown2c = target;
  } else if (plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

void UIObjectFitPlugin::execute(UIObjectAcc &acc) {
  UIObjectAcc target(unknown2c);
  mm::Rect<s16> rect;
  s16 width;
  s16 height;
  acc.getSize(false, width, height);
  target.getRect(rect, UIObjectAcc::RECT_SCALED);
  u16 marginX = unknown1c.x;
  u16 marginY = unknown1c.y;
  if (unknown28 & FLAG_HALF_SIZE_MARGIN) {
    marginX += static_cast<u16>(width / 2);
    marginY += static_cast<u16>(height / 2);
  }
  rect.x -= marginX;
  rect.y -= marginY;
  rect.width += marginX * 2;
  rect.height += marginY * 2;
  if (rect.width < unknown24.x) {
    rect.x -= (unknown24.x - rect.width) / 2;
    rect.width = unknown24.x;
  }
  if (rect.height < unknown24.y) {
    rect.y -= (unknown24.y - rect.height) / 2;
    rect.height = unknown24.y;
  }
  {
    // The block is needed for the game frame of 0x60 (0x71006e6cac): without it the frame is 112 bytes, and without scaleX/scaleY the function is 128 instructions against 127.
    mm::Vec2 scale;
    acc.getScale(scale);
    f32 scaleX = (unknown28 & FLAG_KEEP_SCALE_X) ? scale.x : static_cast<f32>(rect.width + unknown20.x) / static_cast<f32>(width);
    f32 scaleY = (unknown28 & FLAG_KEEP_SCALE_Y) ? scale.y : static_cast<f32>(rect.height + unknown20.y) / static_cast<f32>(height);
    scale.x = scaleX;
    scale.y = scaleY;
    acc.setScale(scale);
  }
  rect.x += rect.width / 2 + unknown20.x / 2;
  rect.y += rect.height / 2 + unknown20.y / 2;
  acc.setPosCenter(mm::Pnt<s16>(rect.x, rect.y));
  UIObjectPlugin::execute(acc);
}

const mm::mtl::RTTI *UIObjectFitPlugin::getRTTI() const { return &m_rtti; }

bool UIObjectFitPlugin::isNeedUpdate(UIObjectAcc &acc) { return acc.isDisp(); }

} // namespace ui
