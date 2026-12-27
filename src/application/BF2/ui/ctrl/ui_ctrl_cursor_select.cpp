#include "ui/ctrl/ui_ctrl_cursor_select.h"

#include "framework/memory/framework_memory.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/reference_object.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

void UICtrlCursorSelect::CursorSetting::setType(int type) {
  switch (type) {
  case 0:
    unknown00 = 0.0f;
    break;
  case 1:
    unknown00 = 0.15f;
    unknown04 = CURVE_TYPE_LINEAR;
    break;
  case 2:
    unknown00 = 0.15f;
    unknown04 = CURVE_TYPE_SIN90;
    break;
  }
}

UICtrlCursorSelect::UICtrlCursorSelect(u32 object) : UICtrlObject(object), unknown30(), unknown58(nullptr), unknown60(0), unknown68(), unknown98(0), unknown9c(0, 0), unknowna0(true) {}

UICtrlCursorSelect::~UICtrlCursorSelect() { mm::mtl::safeRelease(unknown58); }

UICtrlCursorSelect *UICtrlCursorSelect::create(u32 object, const CursorSetting &setting, UISelectObjList *list) {
  if (object == 0 || list == nullptr) {
    return nullptr;
  }
  list->addRef();
// __LINE__ is the line argument of the operator new call.
#line 78
  UICtrlCursorSelect *ctrl = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UICtrlCursorSelect(object);
  if (ctrl == nullptr) {
    return nullptr;
  }
  ctrl->unknown30 = setting;
  ctrl->unknown58 = list;
  ctrl->unknown98 = object;
  ctrl->unknown60 = list->getIndex(false);
  ctrl->setSelIndex(list->getIndex(false), false);
  UIObjectAcc acc(object);
  if (setting.unknown08 != nullptr) {
    acc.startAnimation(setting.unknown08, false);
  }
  return ctrl;
}

// The game never reads the index: the selected object comes from the list. The callers in this file drop the argument because of that.
void UICtrlCursorSelect::setSelIndex(u32 index, bool move) {
  if (unknown98 == 0 || unknown58->getSize() == 0) {
    return;
  }
  UIObjectAcc acc(unknown98);
  u32 current = unknown58->getIndex(false);
  UIObjectAcc target(unknown58->getObject(current));
  mm::Pnt<s16> oldPos;
  mm::Pnt<s16> pos;
  acc.getPos(oldPos);
  switch (unknown30.unknown18) {
  case 6: {
    target.getPosCenter(pos);
    mm::Rect<s16> rect;
    acc.getRect(rect, 2);
    if (unknown30.unknown1e == 0) {
      pos.x -= rect.width / 2;
    }
    if (unknown30.unknown1f == 0) {
      pos.y -= rect.height / 2;
    }
    if (unknown30.unknown1e == 0) {
      pos.x += unknown30.unknown1a;
    }
    if (unknown30.unknown1f == 0) {
      pos.y += unknown30.unknown1c;
    }
    break;
  }
  case 5:
    calcFit(acc, target);
    UIUtil::setDockPos(acc.unknown10, target.unknown10, 0, unknown30.unknown20);
    acc.getPos(pos);
    break;
  default:
    UIUtil::setDockPos(acc.unknown10, target.unknown10, unknown30.unknown18, unknown30.unknown20);
    acc.getPos(pos);
    pos.x += unknown30.unknown1a;
    pos.y += unknown30.unknown1c;
    break;
  }
  acc.setPos(oldPos);
  pos.x = unknown30.unknown1e != 0 ? oldPos.x : pos.x;
  pos.y = unknown30.unknown1f != 0 ? oldPos.y : pos.y;
  if (move && unknown30.unknown00 != 0.0f) {
    UICtrlSimple<2>::Range ranges[2];
    ranges[0].from = oldPos.x;
    ranges[0].to = pos.x;
    ranges[1].from = oldPos.y;
    ranges[1].to = pos.y;
    unknown68.unknown001(ranges, unknown30.unknown00, unknown30.unknown04);
  } else {
    unknown9c = pos;
  }
}

void UICtrlCursorSelect::open(int index) {
  if (unknown58 != nullptr) {
    unknown60 = index;
    unknown58->setIndex(index);
    setSelIndex(index, false);
  }
}

void UICtrlCursorSelect::setIndex(u32 index) {
  if (unknown58 != nullptr) {
    unknown58->setIndex(index);
  }
}

bool UICtrlCursorSelect::inputChange(u32 index) {
  if (unknown58 == nullptr) {
    return false;
  }
  UIObjectAcc acc(unknown98);
  if (acc.isValid()) {
    if (index != 0xffffffff && unknown58->getSize() != 0) {
      if (unknown58 != nullptr) {
        unknown58->setIndex(index);
      }
      if (unknowna0) {
        acc.setDisp(true);
      }
      return true;
    }
    acc.setDisp(false);
  }
  return false;
}

void UICtrlCursorSelect::setDisp(bool disp) {
  UIObjectAcc acc(unknown98);
  if (acc.isValid()) {
    acc.setDisp(disp);
    unknowna0 = disp;
  }
}

void UICtrlCursorSelect::update(const fw::UpdateInfo &info) {
  if (unknown58 == nullptr || unknown58->getSize() == 0) {
    return;
  }
  UIObjectAcc acc(unknown98);
  s32 index = unknown58->getIndex(false);
  if (index != unknown60) {
    setSelIndex(index, true);
    uiEventParam param;
    param.valuePnt.x = index;
    param.valuePnt.y = unknown60;
    sendEvent(0, &param, nullptr, nullptr);
    unknown60 = index;
    if (unknown30.unknown00 == 0.0f) {
      uiEventParam endParam;
      endParam.valuePnt.x = index;
      sendEvent(1, &endParam, nullptr, nullptr);
    } else if (unknown30.unknown10 != nullptr) {
      acc.startAnimation(unknown30.unknown10, false);
    }
  }
  if (unknown68.isBusy()) {
    unknown68.update(info.unknown04);
    unknown9c.x = unknown68.values[0];
    unknown9c.y = unknown68.values[1];
    if (!unknown68.isBusy()) {
      uiEventParam param;
      param.valuePnt.x = index;
      sendEvent(1, &param, nullptr, nullptr);
      if (unknown30.unknown08 != nullptr) {
        acc.startAnimation(unknown30.unknown08, false);
      }
    }
  }
  updateObjectPos(unknown9c);
}

void UICtrlCursorSelect::updateObjectPos(mm::Pnt<s16> pos) {
  if (unknown98 == 0) {
    return;
  }
  UIObjectAcc acc(unknown98);
  acc.setPos(pos);
  if (unknown58 != nullptr && unknown58->getSize() != 0) {
    u32 index = unknown58->getIndex(false);
    UIObjectAcc target(unknown58->getObject(index));
    if (target.isValid()) {
      setSelIndex(index, false);
      if (unknown30.unknown18 == 5) {
        calcFit(acc, target);
      }
    }
  }
}

void UICtrlCursorSelect::calcFit(UIObjectAcc &acc, UIObjectAcc &target) {
  mm::Rect<s16> rect;
  s16 width;
  s16 height;
  acc.getSize(false, width, height);
  target.getRect(rect, 2);
  rect.x -= unknown30.unknown1a;
  rect.y -= unknown30.unknown1c;
  rect.width += unknown30.unknown1a * 2;
  rect.height += unknown30.unknown1c * 2;
  mm::Vec2 scale(static_cast<f32>(rect.width) / width, static_cast<f32>(rect.height) / height);
  acc.setScale(scale);
}

void UICtrlCursorSelect::setAddColor(const char *name) {
  UIObjectAcc acc(unknown98);
  if (acc.isValid()) {
    if (name == nullptr) {
      mm::Col3 black(0.0f, 0.0f, 0.0f);
      acc.setAddColor(black);
    } else {
      acc.setAddColor(name);
    }
  }
}

void UICtrlCursorSelect::setMulColor(const char *name) {
  UIObjectAcc acc(unknown98);
  if (acc.isValid()) {
    if (name == nullptr) {
      acc.setMulColor("white");
    } else {
      acc.setMulColor(name);
    }
  }
}

void UICtrlCursorSelect::setAlpha(f32 alpha) {
  UIObjectAcc acc(unknown98);
  if (acc.isValid()) {
    acc.setAlpha(alpha);
  }
}

} // namespace ui
