#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace ui {
class UICtrlCursorSelect;
class UISelectObjList;
class UIObjectAcc;
} // namespace ui

namespace gf {

class GfMenuCallContext;
class GfMenuItemList;
class GfMenuQuestList;
class GfMenuReferenceNumber;
class GfMenuReferenceQuest;

class GfMenuObjQuestList : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class ListListener : public ui::UIObjectListener {
  public:
    ListListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class TabListener : public ui::UIObjectListener {
  public:
    TabListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class TabSelectListener : public ui::UIObjectListener {
  public:
    TabSelectListener(GfMenuObjQuestList *owner) : unknown0c(0), unknown10(0), unknown14(0), _18(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c;
    u32 unknown10;
    u32 unknown14;
    u8 _18[0x1c - 0x18];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class TabOpenListener : public ui::UIObjectListener {
  public:
    TabOpenListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class TaskListener : public ui::UIObjectListener {
  public:
    TaskListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class ThumbListener : public ui::UIObjectListener {
  public:
    ThumbListener(GfMenuObjQuestList *owner) : _0c(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  class DetailListener : public ui::UIObjectListener {
  public:
    DetailListener(GfMenuObjQuestList *owner) : unknown0c(0), _10(), m_menuObjQuestList(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: quest is finished; original member name unknown.
    u8 _10[0x1c - 0x10];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjQuestList *m_menuObjQuestList; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjQuestList(u32 handle);
  ~GfMenuObjQuestList() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  struct OpenParam {
    u32 unknown00; // Role and original member name unknown.
  };

  static void registOpenParam(const OpenParam &param);
  void sendUpdateEvent(u32 handle, int param);
  void sendResumeEvent(u32 handle, int param);
  void sendSuspendEvent(u32 handle, int param);
  void changeView(u32 view);
  bool seqActivateStart();
  bool seqActivateSelect();
  bool seqEnd();
  bool seqActivateError();
  void initializeSub(ui::UIObjectAcc &acc);
  void setupList(u32 quest);
  bool changeThumbPage(int page);

  u8 _24[0x28 - 0x24];
  GfMenuQuestList *unknown28;        // Inferred role: quests; original member name unknown.
  GfMenuQuestList *unknown30;        // Inferred role: quests; original member name unknown.
  ui::UICtrlCursorSelect *unknown38; // Inferred role: cursor; original member name unknown.
  ui::UICtrlCursorSelect *unknown40; // Inferred role: cursor; original member name unknown.
  ui::UICtrlCursorSelect *unknown48; // Inferred role: cursor; original member name unknown.
  u8 _50[0x58 - 0x50];
  u32 unknown58; // Role and original member name unknown, cleared by the constructor.
  u32 unknown5c; // Role and original member name unknown, cleared by the constructor.
  u32 unknown60; // Role and original member name unknown, cleared by the constructor.
  u8 _64[0x68 - 0x64];
  ui::UISelectObjList *unknown68;                          // Inferred role: list objects; original member name unknown.
  ui::UISelectObjList *unknown70;                          // Inferred role: list objects; original member name unknown.
  ui::UISelectObjList *unknown78;                          // Inferred role: list objects; original member name unknown.
  ui::UISelectObjList *unknown80;                          // Inferred role: list objects; original member name unknown.
  ui::UISelectObjList *unknown88;                          // Inferred role: list objects; original member name unknown.
  mm::mtl::IntrusivePtr<GfMenuReferenceNumber> unknown90;  // Inferred role: reference number; original member name unknown.
  mm::mtl::IntrusivePtr<GfMenuReferenceNumber> unknown98;  // Inferred role: reference number; original member name unknown.
  GfMenuCallContext *unknown0a0;                           // Inferred role: call context; original member name unknown.
  GfMenuCallContext *unknown0a8;                           // Inferred role: call context; original member name unknown.
  GfMenuSequence<GfMenuObjQuestList, 8> unknown0b0;        // Inferred role: queued steps; original member name unknown.
  u32 unknown340;                                          // Role and original member name unknown, cleared by the constructor.
  u32 unknown344;                                          // Role and original member name unknown, cleared by the constructor.
  mm::mtl::IntrusivePtr<GfMenuReferenceQuest> unknown348;  // Inferred role: quest reference; original member name unknown.
  mm::mtl::IntrusivePtr<GfMenuReferenceNumber> unknown350; // Inferred role: reference number; original member name unknown.
  GfMenuItemList *m_menuItemList;                          // Inferred role: items; original member name unknown.
  bool unknown360;                                         // Role and original member name unknown, set to true by the constructor.
  u8 _361[0x364 - 0x361];
  u32 unknown364;  // Role and original member name unknown.
  bool unknown368; // Role and original member name unknown.
};

static_assert(offsetof(GfMenuObjQuestList::MainListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::MainListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::ListListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::ListListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::TabListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::TabListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::TabSelectListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::TabSelectListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::TabOpenListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::TabOpenListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::TaskListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::TaskListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::ThumbListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::ThumbListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList::DetailListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjQuestList::DetailListener, m_menuObjQuestList) == 0x20, "");
static_assert(sizeof(GfMenuObjQuestList::DetailListener) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjQuestList, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjQuestList, unknown38) == 0x38, "");
static_assert(offsetof(GfMenuObjQuestList, unknown40) == 0x40, "");
static_assert(offsetof(GfMenuObjQuestList, unknown48) == 0x48, "");
static_assert(offsetof(GfMenuObjQuestList, unknown58) == 0x58, "");
static_assert(offsetof(GfMenuObjQuestList, unknown5c) == 0x5c, "");
static_assert(offsetof(GfMenuObjQuestList, unknown60) == 0x60, "");
static_assert(offsetof(GfMenuObjQuestList, unknown68) == 0x68, "");
static_assert(offsetof(GfMenuObjQuestList, unknown70) == 0x70, "");
static_assert(offsetof(GfMenuObjQuestList, unknown78) == 0x78, "");
static_assert(offsetof(GfMenuObjQuestList, unknown80) == 0x80, "");
static_assert(offsetof(GfMenuObjQuestList, unknown88) == 0x88, "");
static_assert(offsetof(GfMenuObjQuestList, unknown90) == 0x90, "");
static_assert(offsetof(GfMenuObjQuestList, unknown98) == 0x98, "");
static_assert(offsetof(GfMenuObjQuestList, unknown0a0) == 0xa0, "");
static_assert(offsetof(GfMenuObjQuestList, unknown0a8) == 0xa8, "");
static_assert(offsetof(GfMenuObjQuestList, unknown0b0) == 0xb0, "");
static_assert(offsetof(GfMenuObjQuestList, unknown340) == 0x340, "");
static_assert(offsetof(GfMenuObjQuestList, unknown344) == 0x344, "");
static_assert(offsetof(GfMenuObjQuestList, unknown348) == 0x348, "");
static_assert(offsetof(GfMenuObjQuestList, unknown350) == 0x350, "");
static_assert(offsetof(GfMenuObjQuestList, m_menuItemList) == 0x358, "");
static_assert(offsetof(GfMenuObjQuestList, unknown360) == 0x360, "");
static_assert(offsetof(GfMenuObjQuestList, unknown364) == 0x364, "");
static_assert(offsetof(GfMenuObjQuestList, unknown368) == 0x368, "");
static_assert(sizeof(GfMenuObjQuestList) == 0x370, "");

} // namespace gf
