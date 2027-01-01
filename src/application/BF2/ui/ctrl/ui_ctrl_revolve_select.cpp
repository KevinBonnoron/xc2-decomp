#include "ui/ctrl/ui_ctrl_revolve_select.h"

#include <stdlib.h>

#include "framework/memory/framework_memory.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/reference_object.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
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

void UICtrlRevolveSelect::setIndex(int index, bool move) {
  if (unknown60->getSize() == 0) {
    return;
  }
  f32 angle = getAngleStep();
  if (index >= 0) {
    if (move && unknown2c.unknown04 > 0.0f) {
      const f32 from = unknown70;
      f32 target;
      if (unknown2c.unknown00 == 360) {
        const int oldIndex = unknown68;
        const int diff = index - oldIndex;
        const u32 dist = abs(diff);
        const int count = static_cast<int>(unknown60->getSize());
        u32 wrap;
        if (oldIndex > index) {
          wrap = abs(count - (unknown68 - index));
        } else {
          wrap = abs(count - (index - unknown68));
        }
        if (dist <= wrap) {
          target = unknown68 != -1 ? unknown6c - angle * static_cast<f32>(index - unknown68) : -(index * angle);
        } else {
          const u8 direction = unknown2c.unknown03;
          f32 delta = angle * static_cast<f32>(wrap);
          if (direction != 0) {
            delta = unknown68 > index ? -delta : delta;
          } else {
            delta = unknown68 < index ? delta : -delta;
          }
          target = unknown6c + delta;
        }
      } else {
        target = -(index * angle);
      }
      unknown6c = target;
      unknown78.unknown002(from, target, unknown2c.unknown04, unknown2c.unknown24);
      uiEventParam param0;
      uiEventParam param1;
      uiEventParam param2;
      param0.valueF32 = unknown2c.unknown04;
      param1.valueF32 = target;
      param2.valueF32 = target - unknown70;
      sendEvent(0, &param0, &param1, &param2);
    } else {
      unknown6c = -(index * angle);
      unknown70 = unknown6c;
    }
  }
  unknown68 = index;
}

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

void UICtrlRevolveSelect::update(const fw::UpdateInfo &info) {
  if (unknown60 == nullptr) {
    return;
  }

  int index = unknown60->getIndex(false);
  if (index != unknown68) {
    setIndex(index, true);
  } else if (unknown78.isBusy()) {
    unknown78.update(info.unknown04);
    if (!unknown78.isBusy()) {
      sendEvent(1, nullptr, nullptr, nullptr);
    }
    unknown70 = unknown78.values[0];
  }

  if (unknowna8.isBusy()) {
    unknowna8.update(info.unknown04);
    if (!unknowna8.isBusy()) {
      sendEvent(3, nullptr, nullptr, nullptr);
    }
    unknowna0.x = static_cast<s16>(unknowna8.values[0]);
    unknowna0.y = static_cast<s16>(unknowna8.values[1]);
  }
  updateObject(unknown70, unknowna0);

  if (unknown2c.unknown02 == 0) {
    UIObjectAcc acc(unknownd8);
    if (acc.isValid()) {
      mm::Pnt<s16> pos;
      getCenterPos(pos);
      acc.setRot(unknown70 * mm::DEG_TO_RAD);
      acc.setPosCenter(pos);
    }
  }
}

bool UICtrlRevolveSelect::isRolling() const { return unknown78.isBusy(); }

bool UICtrlRevolveSelect::isMoving() const { return unknowna8.isBusy(); }

} // namespace ui
