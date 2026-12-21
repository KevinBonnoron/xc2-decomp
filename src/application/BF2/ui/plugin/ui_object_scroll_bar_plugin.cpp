#include "ui/plugin/ui_object_scroll_bar_plugin.h"

#include "framework/memory/framework_memory.h"
#include "mm_math/mm_rect.h"
#include "ui/list/ui_list_info.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UIObjectScrollBarPlugin::UIObjectScrollBarPlugin() : unknown20(nullptr), unknown28(0), unknown2c(0), unknown30(0, 0), unknown50(true) {}

UIObjectScrollBarPlugin::~UIObjectScrollBarPlugin() { ; }

UIObjectScrollBarPlugin *UIObjectScrollBarPlugin::create(u32 handle, u32 direction, const UIListInfoBase *list, const char *barName) {
  UIObjectScrollBarPlugin *plugin = nullptr;
  if (list != nullptr && barName != nullptr) {
// __LINE__ is the line argument of the operator new call.
#line 51
    plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectScrollBarPlugin();
    plugin->addRef();
    UIObjectAcc acc(handle);
    if (acc.isValid() && UIObjectPluginUtil::attachPlugin(handle, plugin)) {
      plugin->unknown20 = list;
      plugin->unknown28 = acc.searchSibiling(barName);
      plugin->unknown2c = direction;
      acc.getPos(plugin->unknown30);
      acc.getScale(plugin->unknown40);
    } else if (plugin != nullptr) {
      plugin->release();
      plugin = nullptr;
    }
  }
  return plugin;
}

void UIObjectScrollBarPlugin::setScaleEnable(bool enable) { unknown50 = enable; }

void UIObjectScrollBarPlugin::execute(UIObjectAcc &acc) {
  UIObjectAcc bar(unknown28);
  if (unknown2c == 0) {
    u32 rowSize = unknown20->getRowSize();
    u32 pageRowSize = unknown20->getPageRowSize();
    if (rowSize <= pageRowSize) {
      acc.setDisp(false);
      bar.setDisp(false);
    } else {
      acc.setDisp(true);
      bar.setDisp(true);
      if (unknown50) {
        {
          mm::Vec2 scale(1.0f, ((f32)unknown20->getPageRowSize() / (f32)unknown20->getRowSize()) * unknown40.y);
          acc.setScale(scale);
        }
        mm::Rect<s16> rect;
        acc.getRect(rect, UIObjectAcc::RECT_SCALED);
        if (rect.height <= 1) {
          acc.getRect(rect, 0);
          mm::Vec2 scale(1.0f, (2.0f / (f32)rect.height) * unknown40.y);
          acc.setScale(scale);
        }
      }
      s16 width;
      s16 height;
      acc.getSize(true, width, height);
      s16 barWidth;
      s16 barHeight;
      bar.getSize(true, barWidth, barHeight);
      s32 offset = barHeight - height;
      if (!unknown50) {
        mm::Pnt<s16> barPos;
        bar.getPos(barPos);
        offset = barPos.y + offset - unknown30.y;
      }
      f32 rate = (f32)offset / (f32)(unknown20->getRowSize() - unknown20->getPageRowSize());
      mm::Pnt<s16> pos;
      s16 posY = unknown30.y + (u32)(rate * (f32)unknown20->getRowOffset());
      pos.x = unknown30.x;
      pos.y = posY;
      acc.setPos(pos);
    }
  }
  UIObjectPlugin::execute(acc);
}

const mm::mtl::RTTI *UIObjectScrollBarPlugin::getRTTI() const { return &m_rtti; }

bool UIObjectScrollBarPlugin::isNeedUpdate(UIObjectAcc &acc) { return true; }

} // namespace ui
