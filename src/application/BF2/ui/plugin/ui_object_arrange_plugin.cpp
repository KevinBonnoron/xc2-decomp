#include "ui/plugin/ui_object_arrange_plugin.h"

#include <limits.h>
#include <stdlib.h>

#include "framework/memory/framework_memory.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/vector.h"
#include "ui/object/ui_layout_object.h"
#include "ui/plugin/ui_object_plugin_util.h"
#include "ui/ui_object.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_object_list.h"
#include "ui/ui_util.h"

namespace ui {

namespace {

// Inferred role: one duplicated child and its rectangle; original name unknown. The anonymous namespace gives
// Vector<unknown001>::push_back internal linkage, so it is inlined into execute as in the game; declared in ui, push_back is
// emitted out of line (execute has 1034 instructions against 1081).
struct unknown001 {
  mm::Rect<s16> unknown00; // Inferred role: rectangle; original member name unknown.
  u32 unknown08;           // Inferred role: object handle; original member name unknown.
};

} // namespace

UIObjectArrangePlugin::UIObjectArrangePlugin() : unknown7c(true) {}

UIObjectArrangePlugin::~UIObjectArrangePlugin() { ; }

UIObjectArrangePlugin *UIObjectArrangePlugin::create(u32 handle) {
// __LINE__ is the line argument of the operator new call.
#line 45
  UIObjectArrangePlugin *plugin = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIObjectArrangePlugin();
  plugin->addRef();
  if (!UIObjectPluginUtil::attachPlugin(handle, plugin) && plugin != nullptr) {
    plugin->release();
    plugin = nullptr;
  }
  return plugin;
}

void UIObjectArrangePlugin::execute(UIObjectAcc &acc) {
  UIObjectDispPlugin::execute(acc);
  if (!acc.isDisp()) {
    return;
  }
  u32 handle = acc.unknown10;
  if (handle == 0) {
    return;
  }
  UILayoutObject *layout = UIUtil::getLayoutObject(handle);
  if (layout == nullptr) {
    return;
  }
  UIObjectList *list = layout->unknown108;
  if (list == nullptr) {
    return;
  }
  mm::mtl::Vector<unknown001> items(UIUtil::getProgAllocator());
  items.reserve(list->unknown08.size());
  for (mm::mtl::IntrusiveList<UIObject>::iterator it = list->unknown08.begin(); it != list->unknown08.end(); ++it) {
    UIObjectAcc child(it->unknowne8);
    if (child.isDuplicate()) {
      unknown001 item;
      child.getRect(item.unknown00, UIObjectAcc::RECT_GLOBAL);
      item.unknown08 = it->unknowne8;
      items.push_back(item);
    }
  }
  if (items.size() <= 1) {
    return;
  }
  for (int i = 1; i < items.size(); i++) {
    int count = 0;
    int minX = INT_MAX;
    int maxX = 0;
    int minY = INT_MAX;
    int maxY = 0;
    for (int j = 0; j < i; j++) {
      if (items[i].unknown00.x <= items[j].unknown00.x + items[j].unknown00.width && items[j].unknown00.x <= items[i].unknown00.x + items[i].unknown00.width &&
          items[i].unknown00.y <= items[j].unknown00.y + items[j].unknown00.height && items[j].unknown00.y <= items[i].unknown00.y + items[i].unknown00.height) {
        if (minX > items[j].unknown00.x) {
          minX = items[j].unknown00.x;
        }
        if (minY > items[j].unknown00.y) {
          minY = items[j].unknown00.y;
        }
        if (maxX < items[j].unknown00.x + items[j].unknown00.width) {
          maxX = items[j].unknown00.x + items[j].unknown00.width;
        }
        if (maxY < items[j].unknown00.y + items[j].unknown00.height) {
          maxY = items[j].unknown00.y + items[j].unknown00.height;
        }
        count++;
      }
    }
    if (count > 0) {
      int rightX = maxX - items[i].unknown00.x;
      int leftX = minX - (items[i].unknown00.x + items[i].unknown00.width);
      int moveX = abs(rightX) < abs(leftX) ? rightX : leftX;
      int bottomY = maxY - items[i].unknown00.y;
      int topY = minY - (items[i].unknown00.y + items[i].unknown00.height);
      int moveY = abs(bottomY) < abs(topY) ? bottomY : topY;
      if (moveX == 0) {
        items[i].unknown00.y += moveY;
      } else if (moveY == 0) {
        items[i].unknown00.x += moveX;
      } else if (count == 1) {
        items[i].unknown00.y += moveY;
      } else if (abs(moveX) < abs(moveY)) {
        items[i].unknown00.x += moveX;
      } else {
        items[i].unknown00.y += moveY;
      }
    }
  }
  mm::Pnt<s16> offset(0, 0);
  if (unknown7c) {
    int minX = INT_MAX;
    int minY = INT_MAX;
    int maxX = 0;
    int maxY = 0;
    for (int i = 0; i < items.size(); i++) {
      if (minX > items[i].unknown00.x) {
        minX = items[i].unknown00.x;
      }
      if (minY > items[i].unknown00.y) {
        minY = items[i].unknown00.y;
      }
      if (maxX < items[i].unknown00.x + items[i].unknown00.width) {
        maxX = items[i].unknown00.x + items[i].unknown00.width;
      }
      if (maxY < items[i].unknown00.y + items[i].unknown00.height) {
        maxY = items[i].unknown00.y + items[i].unknown00.height;
      }
    }
    mm::Rect<s16> rect;
    rect.x = minX;
    rect.y = minY;
    rect.width = abs(maxX - minX);
    rect.height = abs(maxY - minY);
    UIUtil::adjustScreen(rect);
    offset.x = rect.x - minX;
    offset.y = rect.y - minY;
  }
  for (unknown001 *item = items.begin(); item != items.end(); ++item) {
    UIObjectAcc child(item->unknown08);
    mm::Pnt<s16> pos(item->unknown00.x + offset.x, item->unknown00.y + offset.y);
    child.setPos(pos);
  }
}

const mm::mtl::RTTI *UIObjectArrangePlugin::getRTTI() const { return &m_rtti; }

bool UIObjectArrangePlugin::isNeedUpdate(UIObjectAcc &acc) { return true; }

} // namespace ui
