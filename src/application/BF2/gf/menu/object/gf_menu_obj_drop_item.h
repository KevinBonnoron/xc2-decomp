#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_many_objects.h"
#include "gf/menu/gf_menu_object.h"
#include "mm_math/mm_vec3.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"
#include "ui/ui_object_acc.h"

namespace gf {

class GfMenuObjDropItem : public GfMenuObject {
public:
  struct OpenParam {
    OpenParam() : unknown00(0), unknown04(0), unknown08(nullptr), unknown10(0) {}

    u32 unknown00;      // Inferred role: drop type (gold, heal, get, sell); original member name unknown.
    u32 unknown04;      // Inferred role: amount; original member name unknown.
    u8 *unknown08;      // Inferred role: bdat of the item text; original member name unknown.
    u32 unknown10;      // Inferred role: text id; original member name unknown.
    mm::Vec3 unknown20; // Inferred role: world position; original member name unknown.
  };

  // Queued by GfMenuManyObjects; the game gives it its own vtable, inheriting the dispose of the base.
  struct DropItemInfo : GfMenuManyObjects::InfoType {
    DropItemInfo() {}
    DropItemInfo(u32 handle) : GfMenuManyObjects::InfoType(handle) {}
  };

  class ListListener : public ui::UIObjectListener {
  public:
    ListListener(GfMenuObjDropItem *owner) : _0c(), m_menuObjDropItem(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjDropItem *m_menuObjDropItem; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjDropItem(u32 handle);
  ~GfMenuObjDropItem() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  static void removeObject(ui::UIObjectAcc acc);
  static void setupPlugin(u32 handle, u32 type);
  static void setupScreen(u32 handle, int type, int number, int item);
  static void close(u32 handle);
  static void closeAll();
  static u32 open(const OpenParam &param);
};

static_assert(sizeof(GfMenuObjDropItem::DropItemInfo) == 0x10, "");
static_assert(offsetof(GfMenuObjDropItem::ListListener, m_menuObjDropItem) == 0x20, "");
static_assert(sizeof(GfMenuObjDropItem::ListListener) == 0x28, "");

} // namespace gf
