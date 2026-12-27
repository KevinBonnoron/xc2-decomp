#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace ui {
class UICtrlCursorSelect;
class UISelectObjList;
} // namespace ui

namespace gf {

class GfMenuIDList;
class GfMenuModelView;
class GfMenuMsgList;

class GfMenuObjEnBook : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class IndexListener : public ui::UIObjectListener {
  public:
    IndexListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class LocationSelListener : public ui::UIObjectListener {
  public:
    LocationSelListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class DetailListener : public ui::UIObjectListener {
  public:
    DetailListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class EnListListener : public ui::UIObjectListener {
  public:
    EnListListener(GfMenuObjEnBook *owner) : unknown0c(0), _10(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u32 unknown0c; // Inferred role: layer of the focus input object to return to; original member name unknown.
    u8 _10[0x1c - 0x10];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class TopListener : public ui::UIObjectListener {
  public:
    TopListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class FamilySelListener : public ui::UIObjectListener {
  public:
    FamilySelListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  class GenusSelListener : public ui::UIObjectListener {
  public:
    GenusSelListener(GfMenuObjEnBook *owner) : _0c(), m_menuObjEnBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjEnBook *m_menuObjEnBook; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjEnBook(u32 handle);
  ~GfMenuObjEnBook() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  void setupFamilyMsgList();
  void refreshFamilyList();
  void setupGenusMsgList();
  void refreshGenusMsgList();
  void setupMapIDList();
  void setupEnBookIDList();
  void refreshEnBookList();
  bool isBattled(u32 id);
  bool isDefeated(u32 id);
  void deleteCurEnemyModel();
  bool seqWaitLoading();
  bool seqStartTop();
  bool seqDeleteEnmey();
  bool seqCreateEnmey();
  bool seqFadeOutEnmey();

  u32 unknown24;                     // Role and original member name unknown, cleared by the constructor.
  u32 unknown28;                     // Role and original member name unknown, cleared by the constructor.
  u32 unknown2c;                     // Role and original member name unknown, cleared by the constructor.
  ui::UISelectObjList *unknown30;    // Inferred role: top menu objects; original member name unknown.
  ui::UICtrlCursorSelect *unknown38; // Inferred role: top menu cursor; original member name unknown.
  GfMenuMsgList *unknown40;          // Inferred role: messages; original member name unknown.
  ui::UISelectObjList *unknown48;    // Inferred role: list objects; original member name unknown.
  GfMenuMsgList *unknown50;          // Inferred role: messages; original member name unknown.
  ui::UISelectObjList *unknown58;    // Inferred role: list objects; original member name unknown.
  GfMenuIDList *unknown60;           // Inferred role: identifiers; original member name unknown.
  GfMenuIDList *unknown68;           // Inferred role: identifiers; original member name unknown.
  ui::UISelectObjList *unknown70;    // Inferred role: list objects; original member name unknown.
  ui::UISelectObjList *unknown78;    // Inferred role: list objects; original member name unknown.
  GfMenuModelView *m_menuModelView;  // Inferred role: model view; original member name unknown.
  u32 unknown88;                     // Role and original member name unknown, cleared by the constructor.
  u8 _8c[0x90 - 0x8c];
  GfMenuSequence<GfMenuObjEnBook, 8> unknown90; // Inferred role: queued steps; original member name unknown.
  bool unknown320;                              // Role and original member name unknown, cleared by the constructor.
  u8 _321[0x328 - 0x321];
};

static_assert(offsetof(GfMenuObjEnBook::DetailListener, m_menuObjEnBook) == 0x20, "");
static_assert(sizeof(GfMenuObjEnBook::DetailListener) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook::EnListListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjEnBook::EnListListener, m_menuObjEnBook) == 0x20, "");
static_assert(sizeof(GfMenuObjEnBook::EnListListener) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook::TopListener, m_menuObjEnBook) == 0x20, "");
static_assert(sizeof(GfMenuObjEnBook::TopListener) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook::FamilySelListener, m_menuObjEnBook) == 0x20, "");
static_assert(sizeof(GfMenuObjEnBook::FamilySelListener) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook::GenusSelListener, m_menuObjEnBook) == 0x20, "");
static_assert(sizeof(GfMenuObjEnBook::GenusSelListener) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook, unknown24) == 0x24, "");
static_assert(offsetof(GfMenuObjEnBook, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjEnBook, unknown2c) == 0x2c, "");
static_assert(offsetof(GfMenuObjEnBook, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjEnBook, unknown38) == 0x38, "");
static_assert(offsetof(GfMenuObjEnBook, unknown40) == 0x40, "");
static_assert(offsetof(GfMenuObjEnBook, unknown48) == 0x48, "");
static_assert(offsetof(GfMenuObjEnBook, unknown50) == 0x50, "");
static_assert(offsetof(GfMenuObjEnBook, unknown58) == 0x58, "");
static_assert(offsetof(GfMenuObjEnBook, unknown60) == 0x60, "");
static_assert(offsetof(GfMenuObjEnBook, unknown68) == 0x68, "");
static_assert(offsetof(GfMenuObjEnBook, unknown70) == 0x70, "");
static_assert(offsetof(GfMenuObjEnBook, unknown78) == 0x78, "");
static_assert(offsetof(GfMenuObjEnBook, m_menuModelView) == 0x80, "");
static_assert(offsetof(GfMenuObjEnBook, unknown88) == 0x88, "");
static_assert(offsetof(GfMenuObjEnBook, unknown90) == 0x90, "");
static_assert(offsetof(GfMenuObjEnBook, unknown320) == 0x320, "");
static_assert(sizeof(GfMenuObjEnBook) == 0x328, "");

} // namespace gf
