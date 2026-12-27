#include "ui/ctrl/ui_ctrl_frame.h"

#include <math.h>

#include "framework/memory/framework_memory.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h" // IWYU pragma: keep
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UICtrlFrame::UICtrlFrame(u32 object)
    : UICtrlObject(object), unknown2a(), unknown34(0), unknown38(0), unknown3c(0), unknown40(0), unknown48(nullptr), unknown50(1.0f), unknown54(), unknown60(), unknown70(), unknown78(),
      unknowna8(0.0f), unknownac(CURVE_TYPE_LINEAR), unknownb0(), unknownd8(0.0f), unknowndc(CURVE_TYPE_LINEAR), unknowne0(-1), unknowne8() {}

UICtrlFrame::~UICtrlFrame() { mm::mtl::safeRelease(unknown48); }

void UICtrlFrame::setScale(f32 scale, bool isImmediate) {
  if (isImmediate && unknownd8 != 0.0f) {
    f32 oldScale = unknown50;
    if (oldScale != scale) {
      unknownb0.startValue(oldScale, scale, unknownd8, unknowndc);
      uiEventParam param0;
      uiEventParam param1;
      uiEventParam param2;
      param0.valueF32 = unknownd8;
      param1.valueF32 = unknown50;
      param2.valueF32 = scale;
      sendEvent(2, &param0, &param1, &param2);
    }
  } else {
    unknown50 = scale;
  }
}

void UICtrlFrame::movePoint(mm::Pnt<s16> position, bool isImmediate) {
  bool isMove = isImmediate;
  if (unknowne0 != -1) {
    s16 x = position.x - unknown2a.x;
    s16 y = position.y - unknown2a.y;
    if (sqrtf(static_cast<f32>(x * x + y * y)) > static_cast<f32>(unknowne0)) {
      isMove = true;
    }
  }
  if (isMove && unknowna8 != 0.0f) {
    if (unknown2a != position) {
      UICtrlSimple<2>::Range ranges[2];
      ranges[0].from = unknown2a.x;
      ranges[0].to = position.x;
      ranges[1].from = unknown2a.y;
      ranges[1].to = position.y;
      unknown78.unknown001(ranges, unknowna8, unknownac);
      uiEventParam param0;
      uiEventParam param1;
      uiEventParam param2;
      param0.valueF32 = unknownd8;
      param1.valuePnt.x = unknown2a.x;
      param1.valuePnt.y = unknown2a.y;
      param2.valuePnt.x = position.x;
      param2.valuePnt.y = position.y;
      sendEvent(2, &param0, &param1, &param2);
    }
  } else {
    unknown2a = position;
  }
}

UICtrlFrame *UICtrlFrame::create(u32 handle, const Setting &setting) {
// __LINE__ is the line argument of the operator new call.
#line 56
  UICtrlFrame *ctrl = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UICtrlFrame(handle);
  if (ctrl == nullptr) {
    return nullptr;
  }
  UIObjectAcc frameAcc(handle);
  if (setting.unknown00 != nullptr) {
    ctrl->unknown34 = frameAcc.searchChild(setting.unknown00);
  }
  if (ctrl->unknown34 != 0) {
    mm::Rect<s16> rect;
    UIObjectAcc(ctrl->unknown34).getRect(rect, 2);
    frameAcc.setLayoutViewport(rect);
  }
  if (setting.unknown08 != nullptr) {
    ctrl->unknown38 = frameAcc.searchChild(setting.unknown08);
    UIObjectAcc acc(ctrl->unknown38);
    acc.getScale(ctrl->unknown60);
    acc.getRect(ctrl->unknown54, 2);
  }
  if (setting.unknown10 != nullptr) {
    ctrl->unknown40 = frameAcc.searchChild(setting.unknown10);
  }
  if (setting.unknown18 != nullptr) {
    ctrl->unknown3c = frameAcc.searchChild(setting.unknown18);
    mm::Rect<s16> rect;
    UIObjectAcc(ctrl->unknown3c).getRect(rect, 2);
    ctrl->unknown70.x = rect.x - ctrl->unknown54.x;
    ctrl->unknown70.y = rect.y - ctrl->unknown54.y;
  }
  ctrl->unknowna8 = setting.unknown24;
  ctrl->unknownd8 = setting.unknown2c;
  ctrl->unknown48 = setting.unknown38;
  if (ctrl->unknown48 != nullptr) {
    u32 size = ctrl->unknown48->getSize();
    ctrl->unknown48->addRef();
    ctrl->unknowne8.setAllocator(UIUtil::getProgAllocator());
    ctrl->unknowne8.reserve(size == 0 ? 4 : size);
  }
  ctrl->unknowne0 = setting.unknown20;
  return ctrl;
}

} // namespace ui

template ui::UICtrlFrame::ObjPosInfo *mm::mtl::Vector<ui::UICtrlFrame::ObjPosInfo>::erase(ui::UICtrlFrame::ObjPosInfo *);
template void mm::mtl::Vector<ui::UICtrlFrame::ObjPosInfo>::expand(size_t, size_t);
