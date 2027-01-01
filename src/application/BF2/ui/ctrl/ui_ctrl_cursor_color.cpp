#include "ui/ctrl/ui_ctrl_cursor_color.h"

#include "framework/memory/framework_memory.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace ui {

UICtrlCursorColor::UICtrlCursorColor(u32 object) : UICtrlObject(object), unknown30(), unknown50(nullptr), unknown58(0), unknown5c(0) {}

UICtrlCursorColor::~UICtrlCursorColor() { mm::mtl::safeRelease(unknown50); }

UICtrlCursorColor *UICtrlCursorColor::create(u32 object, const CursorSetting &setting, UISelectObjList *list) {
  if (list == nullptr) {
    return nullptr;
  }
  list->addRef();
#line 47
  UICtrlCursorColor *ctrl = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UICtrlCursorColor(object);
  if (ctrl == nullptr) {
    return nullptr;
  }
  ctrl->unknown30 = setting;
  ctrl->unknown50 = list;
  ctrl->unknown58 = list->getIndex(false);
  ctrl->unknown5c = object;
  return ctrl;
}

void UICtrlCursorColor::open(s32 index) {
  if (unknown50 != nullptr) {
    unknown58 = index;
    unknown50->setIndex(index);
  }
}

void UICtrlCursorColor::setIndex(u32 index) {
  if (unknown50 != nullptr) {
    unknown50->setIndex(index);
  }
}

bool UICtrlCursorColor::inputChange(u32 index) {
  // The game reads the member once for this test and again in the loop.
  UISelectObjList *list = unknown50;
  if (index == static_cast<u32>(-1) || list == nullptr || list->getSize() == 0) {
    return false;
  }
  setIndex(index);
  mm::mtl::FixStr<32> name;
  mm::mtl::FixStr<32> buf;
  for (u32 i = 0; i < unknown50->getSize(); i++) {
    UIObjectAcc acc(unknown50->getObject(i));
    if (unknown30.unknown00 != nullptr) {
      bool isSelected = index == i;
      name.format(unknown30.unknown00, i + 1);
      UIObjectAcc child(acc.searchChild(name.c_str()));
      child.setDisp(isSelected);
    }
    if (unknown30.unknown08 != nullptr) {
      name.format(unknown30.unknown08, i + 1);
      UIObjectAcc child(acc.searchChild(name.c_str()));
      const char *colorName = index == i ? unknown30.unknown18 : unknown30.unknown10;
      buf.format("%s_mul", colorName);
      child.setMulColor(buf.c_str());
      buf.format("%s_add", colorName);
      child.setAddColor(buf.c_str());
    }
  }
  return true;
}

void UICtrlCursorColor::setDisp(bool disp) { inputChange(disp ? unknown50->getIndex(false) : unknown50->getSize() + 1); }

void UICtrlCursorColor::update(const fw::UpdateInfo &info) {
  if (unknown50 != nullptr && unknown50->getSize() != 0) {
    s32 index = unknown50->getIndex(false);
    if (index != unknown58) {
      unknown58 = index;
    }
  }
}

} // namespace ui
