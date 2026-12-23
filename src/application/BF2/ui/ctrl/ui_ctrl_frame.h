#pragma once
#include "mm_math/mm_pnt.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_object.h"

namespace ui {

class UISelectObjList;

class UICtrlFrame : public UICtrlObject {
public:
  struct Setting {
    Setting() : unknown00(nullptr), unknown08(nullptr), unknown10(nullptr), unknown18(nullptr), unknown24(0.0f), unknown28(0.0f), unknown2c(0.0f), unknown30(0.0f), unknown38(nullptr) {}

    const char *unknown00;      // Inferred role: frame object name; original member name unknown.
    const char *unknown08;      // Inferred role: base object name; original member name unknown.
    const char *unknown10;      // Inferred role: cursor object name; original member name unknown.
    const char *unknown18;      // Inferred role: item layout name; original member name unknown.
    u32 unknown20;              // Role and original member name unknown.
    f32 unknown24;              // Role and original member name unknown.
    f32 unknown28;              // Role and original member name unknown.
    f32 unknown2c;              // Role and original member name unknown.
    f32 unknown30;              // Role and original member name unknown.
    UISelectObjList *unknown38; // Inferred role: item list; original member name unknown.
  };

  static UICtrlFrame *create(u32 handle, const Setting &setting);
  void movePoint(mm::Pnt<s16> position, bool isImmediate);
  void setScale(f32 scale, bool isImmediate);
};

static_assert(sizeof(UICtrlFrame::Setting) == 0x40, "");

} // namespace ui
