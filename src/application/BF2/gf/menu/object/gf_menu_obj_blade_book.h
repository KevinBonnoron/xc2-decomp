#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace ui {
class UICtrlCursorSelect;
class UIObjectAcc;
class UISelectObjList;
} // namespace ui

namespace gf {

class GfMenuBladeList;
struct GAME_VOICE_HANDLE;

class GfMenuObjBladeBook : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjBladeBook *owner) : _0c(), m_menuObjBladeBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjBladeBook *m_menuObjBladeBook; // Inferred role: owner; original member name unknown.
  };

  // The game's constructor (inlined in GfMenuObjBladeBook::initialize, 1.0.0: 0x71003f2078) clears 0x0c..0x1c and stores the owner at 0x20.
  class ListListener : public ui::UIObjectListener {
  public:
    ListListener(GfMenuObjBladeBook *owner) : _0c(), m_menuObjBladeBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjBladeBook *m_menuObjBladeBook; // Inferred role: owner; original member name unknown.
  };

  // The game's constructor (inlined in GfMenuObjBladeBook::initialize, 1.0.0: 0x71003f2078) clears 0x0c..0x1c and stores the owner at 0x20.
  class PreviewListener : public ui::UIObjectListener {
  public:
    PreviewListener(GfMenuObjBladeBook *owner) : _0c(), m_menuObjBladeBook(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjBladeBook *m_menuObjBladeBook; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjBladeBook(u32 handle);
  ~GfMenuObjBladeBook() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  void stopVoice();
  void playVoice(const char *name);
  void getScreenOverSize(u32 handle, f32 scale, s16 &width, s16 &height);
  void setPreviewScale(u32 step);
  void refreshBladeList();
  void refreshBladeInfo(ui::UIObjectAcc &acc, u32 type);
  bool seqOpenImage();
  bool seqEffReleaseA();
  bool seqEffReleaseB();
  bool seqEffReleaseC();
  bool seqEffReleaseD();
  bool seqConfirmBoosterGet();
  bool seqResumeRelease();
  bool seqConfirmRelease();
  bool seqExecRelease();

  u8 _24[0x28 - 0x24];
  GfMenuBladeList *m_menuBladeList;                // Inferred role: blades; original member name unknown.
  ui::UISelectObjList *unknown30;                  // Inferred role: blade objects; original member name unknown.
  ui::UICtrlCursorSelect *unknown38;               // Inferred role: blade cursor; original member name unknown.
  GfMenuSequence<GfMenuObjBladeBook, 8> unknown40; // Inferred role: page steps; original member name unknown.
  bool unknown2d0;                                 // Role and original member name unknown, cleared by the constructor.
  u8 _2d1[0x2d8 - 0x2d1];
  GAME_VOICE_HANDLE *m_GAME_VOICE_HANDLE; // Inferred role: playing voice; original member name unknown.
  mm::Pnt<s16> unknown2e0;                // Role and original member name unknown, cleared by the constructor.
  // Inferred role: preview scale step (0 to 4), read and stored by PreviewListener::reciveEvent (1.0.0: 0x71003f3354); original member name unknown. The game compares it unsigned (`cmp w20, #5;
  // b.lo`, `cset lo` on step + 1) and signed (`cmp w8, #0; b.le`, `cset gt`) in the same function, so the member is u32 and the signed tests are written with an int conversion.
  u32 unknown2e4;
  // Accesses of setPreviewScale (1.0.0: 0x71003f386c): 0x2e8 is the centre of the preview image (a Pnt<s16> read as one word), 0x300 the pointer
  // region it sets up (the Rect<s16> is copied as one 64-bit word) and 0x308 the scale it applies.
  mm::Pnt<s16> unknown2e8; // Inferred role: preview image centre; original member name unknown.
  u8 _2ec[0x2f0 - 0x2ec];
  mm::Vec2 unknown2f0;      // Role and original member name unknown, cleared by the constructor; 16 bytes wide (mm::Vec2).
  mm::Rect<s16> unknown300; // Inferred role: pointer region of the preview; original member name unknown.
  f32 unknown308;           // Inferred role: preview scale; original member name unknown.
  u8 _30c[0x310 - 0x30c];
};

static_assert(offsetof(GfMenuObjBladeBook, m_menuBladeList) == 0x28, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown38) == 0x38, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown40) == 0x40, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown2d0) == 0x2d0, "");
static_assert(offsetof(GfMenuObjBladeBook, m_GAME_VOICE_HANDLE) == 0x2d8, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown2e0) == 0x2e0, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown2e4) == 0x2e4, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown2f0) == 0x2f0, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown2e8) == 0x2e8, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown300) == 0x300, "");
static_assert(offsetof(GfMenuObjBladeBook, unknown308) == 0x308, "");
static_assert(offsetof(GfMenuObjBladeBook::PreviewListener, m_menuObjBladeBook) == 0x20, "");
static_assert(sizeof(GfMenuObjBladeBook::PreviewListener) == 0x28, "");
static_assert(sizeof(GfMenuObjBladeBook) == 0x310, "");

bool isUnuseBlade(u32 blade);

} // namespace gf
