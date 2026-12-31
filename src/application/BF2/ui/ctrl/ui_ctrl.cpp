#include "ui/ctrl/ui_ctrl.h"

#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_method.h"
#include "ui/ui_object.h"

namespace ui {

UICtrl::UICtrl() : unknown08(nullptr), unknown10(0.0f), unknown14(0.0f), unknown18(0.0f), unknown1c(false), unknown20(0), unknown80(1.0f) {}

UICtrl::~UICtrl() { mm::mtl::safeRelease(unknown08); }

void UICtrl::update(f32 deltaTime) {
  if (deltaTime == 0.0f || unknown08 == nullptr) {
    return;
  }
  UICtrlMethod::TimeInfo timeInfo;
  timeInfo.prevTime = unknown10;
  timeInfo.time = unknown80 * deltaTime;
  timeInfo.length = unknown18;
  if (unknown18 == 0.0f && unknown10 == 0.0f) {
    for (Method *it = unknown28.begin(); it != unknown28.end(); ++it) {
      if (it->unknown00 != nullptr) {
        it->unknown00->execute(unknown08, 1.0f, timeInfo);
      }
    }
    unknown10 = 1.0f;
  }
  if (!unknown1c && isFinished()) {
    return;
  }
  unknown10 = timeInfo.time + unknown10;
  bool finished = false;
  if (unknown10 >= unknown18) {
    if (!unknown1c) {
      unknown10 = unknown18;
      finished = true;
    } else {
      unknown10 = unknown10 - unknown18;
      unknown20++;
    }
  }
  for (Method *it = unknown28.begin(); it != unknown28.end(); ++it) {
    f32 rate;
    if (it->unknown08 != nullptr) {
      rate = it->unknown08->calc(unknown10, 0.0f, 1.0f, unknown18);
    } else {
      rate = unknown10 / unknown18;
    }
    if (it->unknown00 != nullptr) {
      it->unknown00->execute(unknown08, rate, timeInfo);
    }
  }
  if (finished) {
    stop();
  }
}

void UICtrl::stop() {
  mm::mtl::safeRelease(unknown08);
  unknown10 = 0.0f;
  unknown18 = 0.0f;
  unknown1c = false;
  unknown20 = 0;
  unknown28.clear();
  unknown80 = 1.0f;
  unknown14 = 0.0f;
}

void UICtrl::start(UIObject *object, f32 duration, const MethodList &methods, bool loop) {
  mm::mtl::safeRelease(this->unknown08);
  this->unknown08 = object;
  object->addRef();
  unknown10 = 0.0f;
  this->unknown18 = duration;
  this->unknown1c = loop;
  unknown20 = 0;
  this->unknown28 = methods;
  unknown80 = 1.0f;
  unknown14 = 0.0f;
}

} // namespace ui
