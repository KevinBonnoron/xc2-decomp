#include "ui/ctrl/ui_ctrl_revolve_select.h"

#include "framework/memory/framework_memory.h"
#include "mm_mtl/reference_object.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_util.h"

namespace ui {

UICtrlRevolveSelect::UICtrlRevolveSelect(u32 object)
    : UICtrlObject(object), unknown2c(), unknown5c(0), unknown60(nullptr), unknown68(0), unknown6c(0.0f), unknown70(0.0f), unknown78(), unknowna0(0, 0), unknowna8(), unknownd8(0) {}

UICtrlRevolveSelect *UICtrlRevolveSelect::create(u32 object, const RevolveSetting &setting, UISelectObjList *list) {
  if (list == nullptr) {
    return nullptr;
  }
// __LINE__ is the line argument of the operator new call.
#line 52
  UICtrlRevolveSelect *ctrl = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UICtrlRevolveSelect(object);
  if (ctrl == nullptr) {
    return nullptr;
  }
  list->addRef();
  ctrl->unknown2c = setting;
  ctrl->unknown60 = list;
  ctrl->reset();
  switch (setting.unknown02) {
  case 0:
    ctrl->unknown5c = setting.unknown14;
    break;
  case 1:
  case 2:
    ctrl->unknown5c = 90;
    break;
  }
  return ctrl;
}

UICtrlRevolveSelect::~UICtrlRevolveSelect() { mm::mtl::safeRelease(unknown60); }

f32 UICtrlRevolveSelect::getAngleStep() {
  u32 count = unknown60->getSize();
  u16 range = unknown2c.unknown00;
  f32 step;
  if (count < 2) {
    step = range;
  } else if (range == 360) {
    step = static_cast<f32>(range) / static_cast<f32>(unknown60->getSize());
  } else {
    step = static_cast<f32>(range) / static_cast<f32>(unknown60->getSize() - 1);
  }
  return unknown2c.unknown03 == 0 ? -step : step;
}

void UICtrlRevolveSelect::reset() {
  int index = unknown60->getIndex(false);
  if (unknown60->getSize() != 0) {
    f32 angle = getAngleStep();
    if (index >= 0) {
      unknown6c = -(index * angle);
      unknown70 = -(index * angle);
    }
    unknown68 = index;
  }
}

void UICtrlRevolveSelect::resetAngelRange(u16 range) { unknown2c.unknown00 = range; }

void UICtrlRevolveSelect::getCenterPos(mm::Pnt<s16> &pos) const {
  pos.x = unknown2c.unknown08.x + unknowna0.x;
  pos.y = unknown2c.unknown08.y + unknowna0.y;
}

void UICtrlRevolveSelect::moveCenterOffset(const mm::Pnt<s16> &offset, bool move) {
  if (move) {
    UICtrlSimple<2>::Range ranges[2];
    ranges[0].from = unknowna0.x;
    ranges[0].to = offset.x;
    ranges[1].from = unknowna0.y;
    ranges[1].to = offset.y;
    unknowna8.unknown001(ranges, unknown2c.unknown10, unknown2c.unknown28);
    uiEventParam param0;
    uiEventParam param1;
    uiEventParam param2;
    param0.valueF32 = unknown2c.unknown10;
    param1.valuePnt.x = unknown2c.unknown08.x + unknowna0.x;
    param1.valuePnt.y = unknown2c.unknown08.y + unknowna0.y;
    param2.valuePnt.x = unknown2c.unknown08.x + offset.x;
    param2.valuePnt.y = unknown2c.unknown08.y + offset.y;
    sendEvent(2, &param0, &param1, &param2);
  } else {
    unknowna0 = offset;
  }
}

bool UICtrlRevolveSelect::isRolling() const { return unknown78.isBusy(); }

bool UICtrlRevolveSelect::isMoving() const { return unknowna8.isBusy(); }

} // namespace ui
