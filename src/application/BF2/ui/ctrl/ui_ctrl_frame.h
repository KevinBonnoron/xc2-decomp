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

  // Name from the symbols Vector<UICtrlFrame::ObjPosInfo>::erase (0x71006cd474) and expand (0x71006cd5e0). The copy constructor assigns in its body: with a member initializer list (or the implicit
  // one) expand uses the source and destination registers the other way round.
  struct ObjPosInfo {
    ObjPosInfo() {}
    ObjPosInfo(const ObjPosInfo &other) : unknown00(other.unknown00) {
      unknown04.x = other.unknown04.x;
      unknown04.y = other.unknown04.y;
    }

    u32 unknown00;          // Inferred role: object handle; original member name unknown.
    mm::Pnt<s16> unknown04; // Inferred role: position; original member name unknown.
  };

  static UICtrlFrame *create(u32 handle, const Setting &setting);
  void movePoint(mm::Pnt<s16> position, bool isImmediate);
  void setScale(f32 scale, bool isImmediate);
};

static_assert(sizeof(UICtrlFrame::Setting) == 0x40, "");
static_assert(sizeof(UICtrlFrame::ObjPosInfo) == 0x08, "");

} // namespace ui
