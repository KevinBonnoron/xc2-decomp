#pragma once
#include <stddef.h>

#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/vector.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_object.h"
#include "ui/ctrl/ui_ctrl_simple.h"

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

  UICtrlFrame(u32 object);
  virtual ~UICtrlFrame();
  virtual void update(const fw::UpdateInfo &info);

  static UICtrlFrame *create(u32 handle, const Setting &setting); // 0x71006cc8a4
  void movePoint(mm::Pnt<s16> position, bool isImmediate);
  void setScale(f32 scale, bool isImmediate);

  mm::Pnt<s16> unknown2a;                // Inferred role: requested position; original member name unknown.
  mm::Pnt<s16> unknown2e;                // Inferred role: adjusted frame position written by update; original member name unknown.
  u32 unknown34;                         // Inferred role: frame object; original member name unknown.
  u32 unknown38;                         // Inferred role: base object; original member name unknown.
  u32 unknown3c;                         // Inferred role: item layout object; original member name unknown.
  u32 unknown40;                         // Inferred role: cursor object; original member name unknown.
  UISelectObjList *unknown48;            // Inferred role: item list; original member name unknown.
  f32 unknown50;                         // Inferred role: current scale; original member name unknown.
  mm::Rect<s16> unknown54;               // Inferred role: base object rect; original member name unknown.
  mm::Vec2 unknown60;                    // Inferred role: base object scale; original member name unknown.
  mm::Pnt<s16> unknown70;                // Inferred role: item offset from the base rect; original member name unknown.
  UICtrlSimple<2> unknown78;             // Inferred role: position move (x and y ranges); original member name unknown.
  f32 unknowna8;                         // Inferred role: position move time; original member name unknown.
  CURVE_TYPE unknownac;                  // Inferred role: position move curve; original member name unknown.
  UICtrlSimple<1> unknownb0;             // Inferred role: scale move; original member name unknown.
  f32 unknownd8;                         // Inferred role: scale move time; original member name unknown.
  CURVE_TYPE unknowndc;                  // Inferred role: scale move curve; original member name unknown.
  s32 unknowne0;                         // Inferred role: distance limit, -1 for none; original member name unknown.
  mm::mtl::Vector<ObjPosInfo> unknowne8; // Inferred role: object positions; original member name unknown.
};

static_assert(offsetof(UICtrlFrame::Setting, unknown00) == 0x00, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown08) == 0x08, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown10) == 0x10, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown18) == 0x18, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown20) == 0x20, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown24) == 0x24, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown28) == 0x28, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown2c) == 0x2c, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown30) == 0x30, "");
static_assert(offsetof(UICtrlFrame::Setting, unknown38) == 0x38, "");
static_assert(sizeof(UICtrlFrame::Setting) == 0x40, "");
static_assert(offsetof(UICtrlFrame::ObjPosInfo, unknown00) == 0x00, "");
static_assert(offsetof(UICtrlFrame::ObjPosInfo, unknown04) == 0x04, "");
static_assert(sizeof(UICtrlFrame::ObjPosInfo) == 0x08, "");
static_assert(offsetof(UICtrlFrame, unknown2a) == 0x2a, "");
static_assert(offsetof(UICtrlFrame, unknown2e) == 0x2e, "");
static_assert(offsetof(UICtrlFrame, unknown34) == 0x34, "");
static_assert(offsetof(UICtrlFrame, unknown38) == 0x38, "");
static_assert(offsetof(UICtrlFrame, unknown3c) == 0x3c, "");
static_assert(offsetof(UICtrlFrame, unknown40) == 0x40, "");
static_assert(offsetof(UICtrlFrame, unknown48) == 0x48, "");
static_assert(offsetof(UICtrlFrame, unknown50) == 0x50, "");
static_assert(offsetof(UICtrlFrame, unknown54) == 0x54, "");
static_assert(offsetof(UICtrlFrame, unknown60) == 0x60, "");
static_assert(offsetof(UICtrlFrame, unknown70) == 0x70, "");
static_assert(offsetof(UICtrlFrame, unknown78) == 0x78, "");
static_assert(offsetof(UICtrlFrame, unknowna8) == 0xa8, "");
static_assert(offsetof(UICtrlFrame, unknownac) == 0xac, "");
static_assert(offsetof(UICtrlFrame, unknownb0) == 0xb0, "");
static_assert(offsetof(UICtrlFrame, unknownd8) == 0xd8, "");
static_assert(offsetof(UICtrlFrame, unknowndc) == 0xdc, "");
static_assert(offsetof(UICtrlFrame, unknowne0) == 0xe0, "");
static_assert(offsetof(UICtrlFrame, unknowne8) == 0xe8, "");
static_assert(sizeof(UICtrlFrame) == 0x110, "");

} // namespace ui
