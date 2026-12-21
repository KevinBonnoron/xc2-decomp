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
    f32 fromX = unknowna0.x;
    f32 toX = offset.x;
    f32 fromY = unknowna0.y;
    f32 toY = offset.y;
    unknowna8.time = 0.0f;
    unknowna8.duration = unknown2c.unknown10;
    unknowna8.speedFactor = 1.0f;
    unknowna8.curve = UIUtil::getCurve(unknown2c.unknown28);
    unknowna8.ranges[0].from = fromX;
    unknowna8.ranges[0].to = toX;
    unknowna8.ranges[1].from = fromY;
    unknowna8.ranges[1].to = toY;
    unknowna8.values[0] = fromX;
    unknowna8.values[1] = fromY;
    unknowna8.loop = false;
    uiEventParam param0;
    param0.valueF32 = unknown2c.unknown10;
    struct unknown001 { // Inferred role: event point coordinates; original name unknown.
      s16 x;
      s16 y;
    };
    union unknown002 { // Inferred role: uiEventParam view of an event point; original name unknown.
      uiEventParam value;
      unknown001 pos;
    };
    unknown002 param1;
    param1.pos.x = unknown2c.unknown08.x + unknowna0.x;
    param1.pos.y = unknown2c.unknown08.y + unknowna0.y;
    unknown002 param2;
    param2.pos.x = unknown2c.unknown08.x + offset.x;
    param2.pos.y = unknown2c.unknown08.y + offset.y;
    sendEvent(2, &param0, &param1.value, &param2.value);
  } else {
    unknowna0 = offset;
  }
}

bool UICtrlRevolveSelect::isRolling() const { return unknown78.isBusy(); }

bool UICtrlRevolveSelect::isMoving() const { return unknowna8.isBusy(); }

} // namespace ui
