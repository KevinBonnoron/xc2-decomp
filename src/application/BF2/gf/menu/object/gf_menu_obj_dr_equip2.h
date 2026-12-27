#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace mm {
namespace mtl {
class ReferenceObject;
} // namespace mtl
} // namespace mm

namespace ui {
class UIObjectAcc;
class UISelectObjList;
} // namespace ui

namespace gf {

class GfMenuCallContext;
class GfMenuDriverList;
class GfMenuItemList;
class GfMenuReferenceItem;

class GfMenuObjDrEquip2 : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjDrEquip2 *owner) : _0c(), m_menuObjDrEquip2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjDrEquip2 *m_menuObjDrEquip2; // Inferred role: owner; original member name unknown.
  };

  class SlotListener : public ui::UIObjectListener {
  public:
    SlotListener(GfMenuObjDrEquip2 *owner) : _0c(), m_menuObjDrEquip2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjDrEquip2 *m_menuObjDrEquip2; // Inferred role: owner; original member name unknown.
  };

  class ItemListListener : public ui::UIObjectListener {
  public:
    ItemListListener(GfMenuObjDrEquip2 *owner) : _0c(), m_menuObjDrEquip2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjDrEquip2 *m_menuObjDrEquip2; // Inferred role: owner; original member name unknown.
  };

  class EquipItemListener : public ui::UIObjectListener {
  public:
    EquipItemListener(GfMenuObjDrEquip2 *owner) : _0c(), m_menuObjDrEquip2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjDrEquip2 *m_menuObjDrEquip2; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjDrEquip2(u32 handle);
  ~GfMenuObjDrEquip2() override;
  static void sendEvent(u32 handle, u32 type, u32 param);
  static int setFadeIn(u32 handle, u32 type);
  static int setFadeOut(u32 handle, u32 type);
  void initialize() override;
  void finalize() override;
  void update() override;
  static void setupEquipItem(ui::UIObjectAcc &acc, GfMenuItemList *list);
  static void updateEquipItemList(GfMenuItemList *list, u32 driverIndex);
  static void setupSlot(ui::UIObjectAcc &acc, GfMenuItemList *list, u32 driverIndex);
  static void setupItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *objects);
  static void refreshItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *objects, GfMenuDriverList *drivers, u32 driverIndex, u32 slot);
  static bool removeItem(ui::UIObjectAcc &acc, GfMenuItemList *equipList, GfMenuItemList *list, ui::UISelectObjList *objects, GfMenuDriverList *drivers, u32 driverIndex, u32 driver, u32 slot,
                         GfMenuCallContext *context);

  u32 unknown24;  // Role and original member name unknown, cleared by the constructor.
  bool unknown28; // Role and original member name unknown, cleared by the constructor.
  u8 _29[0x30 - 0x29];
  GfMenuItemList *unknown30;                            // Inferred role: equipment items; original member name unknown.
  mm::mtl::ReferenceObject *unknown38;                  // Inferred role: reference-counted object; type and original member name unknown.
  GfMenuItemList *unknown40;                            // Inferred role: filtered items; original member name unknown.
  ui::UISelectObjList *unknown48;                       // Inferred role: item objects; original member name unknown.
  mm::mtl::ReferenceObject *unknown50;                  // Inferred role: reference-counted object; type and original member name unknown.
  mm::mtl::IntrusivePtr<GfMenuReferenceItem> unknown58; // Inferred role: reference item; original member name unknown.
  GfMenuCallContext *unknown60;                         // Inferred role: call context; original member name unknown.
  GfMenuDriverList *m_menuDriverList;                   // Inferred role: drivers; original member name unknown.
  GfMenuCallContext *unknown70;                         // Inferred role: call context; original member name unknown.
  u32 unknown78;                                        // Inferred role: kind of the pending dialog; original member name unknown.
  u32 unknown7c;                                        // Role and original member name unknown, cleared by the constructor.
};

static_assert(offsetof(GfMenuObjDrEquip2::MainListener, m_menuObjDrEquip2) == 0x20, "");
static_assert(offsetof(GfMenuObjDrEquip2::SlotListener, m_menuObjDrEquip2) == 0x20, "");
static_assert(offsetof(GfMenuObjDrEquip2::ItemListListener, m_menuObjDrEquip2) == 0x20, "");
static_assert(offsetof(GfMenuObjDrEquip2::EquipItemListener, m_menuObjDrEquip2) == 0x20, "");
static_assert(sizeof(GfMenuObjDrEquip2::SlotListener) == 0x28, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown24) == 0x24, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown38) == 0x38, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown40) == 0x40, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown48) == 0x48, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown50) == 0x50, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown58) == 0x58, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown60) == 0x60, "");
static_assert(offsetof(GfMenuObjDrEquip2, m_menuDriverList) == 0x68, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown70) == 0x70, "");
static_assert(offsetof(GfMenuObjDrEquip2, unknown7c) == 0x7c, "");
static_assert(sizeof(GfMenuObjDrEquip2) == 0x80, "");

} // namespace gf
