#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace ui {
class UIObjectAcc;
} // namespace ui

namespace gf {

class GfMenuObjOperationInfo : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjOperationInfo *owner) : _0c(), m_menuObjOperationInfo(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjOperationInfo *m_menuObjOperationInfo; // Inferred role: owner; original member name unknown.
  };

  struct DupItem {
    // Inferred role: displayed action, exchanged as a whole by the sort; original type name unknown.
    struct unknown002 {
      u32 unknown00; // Inferred role: button icon; original member name unknown.
      u32 unknown04; // Inferred role: text; original member name unknown.
      u16 unknown08; // Inferred role: sort key; original member name unknown.
      u8 unknown0a;  // Inferred role: displayed flag; original member name unknown.
    };

    u32 unknown00;        // Inferred role: duplicated item object; original member name unknown.
    unknown002 unknown04; // Inferred role: displayed action; original member name unknown.
  };

  struct InputObj {
    struct unknown001 {
      u32 unknown00; // Inferred role: input action; original member name unknown.
      u32 unknown04; // Inferred role: text index; original member name unknown.
    };

    InputObj() : unknown04(0) {}

    u32 unknown00;                                 // Inferred role: input layer object; original member name unknown.
    u32 unknown04;                                 // Role unknown, copied with the object; original member name unknown.
    mm::mtl::FixedVector<unknown001, 8> unknown08; // Inferred role: text overrides; original member name unknown.
  };

  GfMenuObjOperationInfo(u32 handle);
  ~GfMenuObjOperationInfo() override;
  static void open(u32 handle, u32 unknown0, u32 unknown1, u32 unknown2);
  static void close();
  static void setDisp(bool isDisp);
  static void setGuideText(u32 param0, u32 param1);
  static void setGuideDisp(bool param0);
  static void add(u32 param0, u32 param1, u32 param2, u32 param3);
  static void remove(u32 param0, u32 param1, u32 param2, u32 param3);

  // Inferred role: gives a list its input back together with its operations; original name unknown.
  static void unknown005(const u32 &handle) {
    enableInput(handle);
    add(handle, 0, 0, 0);
  }

  static void changeText(u32 param0, u32 param1, bool param2);
  static void changeText(u32 param0, u32 param1, u32 param2);
  static void setActionEnable(u32 param0, u32 param1, bool param2);
  static void moveGuide(u32 param0, bool param1);
  static void fadeGuide(bool param0);
  static void setupListSub(u32 list, InputObj &input, mm::mtl::FixedVector<DupItem, 16> &dups, u32 &count);
  static void setupList(u32 list, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups);
  static bool exchangeTextRemove(u32 layer, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups, u32 list, u32 action);
  static bool exchangeTextAdd(u32 layer, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups, u32 list, u32 action, u32 value);
  static void dupClose(mm::mtl::FixedVector<DupItem, 16> &table);
  static void setupScreen(u32 handle, mm::mtl::FixedVector<DupItem, 16> &table);
  static void createIconTable(ui::UIObjectAcc &acc, mm::mtl::FixedVector<DupItem, 16> &table);
  static void dispOffIconTable(mm::mtl::FixedVector<DupItem, 16> &table, u32 index);
  static bool setupIconTable(mm::mtl::FixedVector<DupItem, 16> &table, u32 index, u32 key, u32 value, u32 isSecond);
  void initialize() override;
  void finalize() override;
  void update() override;

  u8 _24[0x28 - 0x24];
  mm::mtl::FixedVector<DupItem, 16> unknown28;   // Inferred role: duplicated items; original member name unknown.
  mm::mtl::FixedVector<InputObj, 16> unknown130; // Inferred role: input objects; original member name unknown.
};

static_assert(offsetof(GfMenuObjOperationInfo::MainListener, m_menuObjOperationInfo) == 0x20, "");
static_assert(sizeof(GfMenuObjOperationInfo::MainListener) == 0x28, "");
static_assert(sizeof(GfMenuObjOperationInfo::DupItem) == 0x10, "");
static_assert(offsetof(GfMenuObjOperationInfo::DupItem, unknown04) == 0x04, "");
static_assert(offsetof(GfMenuObjOperationInfo::DupItem::unknown002, unknown08) == 0x08, "");
static_assert(sizeof(GfMenuObjOperationInfo::InputObj) == 0x50, "");
static_assert(offsetof(GfMenuObjOperationInfo::InputObj, unknown08) == 0x08, "");
static_assert(offsetof(GfMenuObjOperationInfo, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjOperationInfo, unknown130) == 0x130, "");
static_assert(sizeof(GfMenuObjOperationInfo) == 0x638, "");

} // namespace gf
