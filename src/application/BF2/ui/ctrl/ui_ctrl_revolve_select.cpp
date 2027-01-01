#include "ui/ctrl/ui_ctrl_revolve_select.h"

#include <math.h>
#include <stdlib.h>

#include "framework/memory/framework_memory.h"
#include "fw/fw_update_info.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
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

void UICtrlRevolveSelect::updateObject(f32 angle, const mm::Pnt<s16> &pos) {
  if (unknown60->getSize() == 0) {
    return;
  }
  f32 current = static_cast<f32>(static_cast<int>(unknown5c));
  const f32 step = getAngleStep();
  current += angle;
  for (u32 i = 0; i < unknown60->getSize(); i++) {
    UIObjectAcc acc(unknown60->getObject(i));
    if (!acc.isValid()) {
      continue;
    }
    mm::Vec2 scale;
    acc.getScale(scale);
    // Assigned after the declaration: the game copies the point with one load.
    mm::Pnt<s16> center;
    center = unknown2c.unknown08;
    f32 x = static_cast<f32>(pos.x + center.x);
    f32 y = static_cast<f32>(pos.y + center.y);
    switch (unknown2c.unknown02) {
    case 1:
    case 2: {
      const f32 radians = current * mm::DEG_TO_RAD;
      const f32 sine = sinf(radians);
      if (unknown2c.unknown02 == 2) {
        x -= cosf(radians) * static_cast<f32>(unknown2c.unknown0c);
        y += sine * static_cast<f32>(unknown2c.unknown1c);
      } else {
        y -= cosf(radians) * static_cast<f32>(unknown2c.unknown0c);
        x += sine * static_cast<f32>(unknown2c.unknown1c);
      }
      const f32 span = static_cast<f32>(unknown2c.unknown00) / 360.0f;
      f32 priority = static_cast<f32>(unknown60->getSize()) / (span + span) + static_cast<f32>(unknown2c.unknown20);
      priority += sine * priority;
      acc.setDispPriority(static_cast<u16>(priority));
      const f32 rate = unknown2c.unknown18;
      const f32 fade = (1.0f - sine) * 0.5f;
      scale.x = 1.0f - fade * rate;
      scale.y = scale.x;
      const f32 bright = 1.0f - fade * unknown2c.unknown2c;
      acc.setMulColor(mm::Col3(bright, bright, bright));
      break;
    }
    case 0: {
      const f32 radians = current * mm::DEG_TO_RAD;
      x += cosf(radians) * static_cast<f32>(unknown2c.unknown0c);
      y -= sinf(radians) * static_cast<f32>(unknown2c.unknown0c);
      if (acc.unknown10 == unknown60->getSelectObject()) {
        acc.setMulColor(mm::Col3(1.0f, 1.0f, 1.0f));
      } else {
        const f32 bright = 1.0f - unknown2c.unknown2c;
        acc.setMulColor(mm::Col3(bright, bright, bright));
      }
      break;
    }
    }
    acc.setPosCenter(mm::Pnt<s16>(static_cast<s16>(x), static_cast<s16>(y)));
    acc.setScale(scale);
    acc.setDisp(true);
    current += step;
  }
}

bool UICtrlRevolveSelect::isRolling() const { return unknown78.isBusy(); }

bool UICtrlRevolveSelect::isMoving() const { return unknowna8.isBusy(); }

} // namespace ui
