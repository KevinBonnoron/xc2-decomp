#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace ui {
class UIObjectAcc;
struct EventData;
} // namespace ui

namespace gf {

class GfMenuCallContext;

class GfMenuObjPartyStatus : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjPartyStatus *owner) : unknown0c(0), unknown10(), unknown14(0), unknown18(0), m_menuObjPartyStatus(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: handle returned by openPartyStatus; original member name unknown.
    // Inferred role: state bits, a type of its own as event::AreaeffManager::Flags; original names unknown. The game reads unknown10 and unknown14 with two loads (0x71004aeb50, 0x71004aeb60);
    // as a u32 or read without a method, clang merges them (4 wrong targets).
    struct unknown005 {
      bool unknown006(u32 flag) const { return (unknown00 & flag) != 0; } // Inferred role: tells whether a bit is set; original name unknown.
      u32 unknown007() const { return unknown00; }                        // Inferred role: gives the bits; original name unknown.

      // Inferred role: sets or clears a bit; original name unknown.
      void unknown008(u32 flag, bool isSet) {
        if (isSet) {
          unknown00 |= flag;
        } else {
          unknown00 &= ~flag;
        }
      }

      u32 unknown00; // Inferred role: bits; original member name unknown.
    } unknown10;
    int unknown14;                              // Inferred role: opened; original member name unknown.
    int unknown18;                              // Inferred role: bit set of the slots whose driver is out; original member name unknown.
    GfMenuObjPartyStatus *m_menuObjPartyStatus; // Inferred role: owner; original member name unknown.
  };

  class ComboReqListener : public ui::UIObjectListener {
  public:
    ComboReqListener(GfMenuObjPartyStatus *owner) : unknown0c(0), unknown10(0), _14(), m_menuObjPartyStatus(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c;                              // Role unknown, set to -1 by event 1 of reciveEvent (0x71004aed7c, one 64-bit store with unknown10); original member name unknown.
    u32 unknown10;                              // Inferred role: bit set of the shown combo request slots; original member name unknown.
    u8 _14[0x1c - 0x14];                        // Actively zero-initialized unknown byte range, NOT padding; original name/role unknown.
    GfMenuObjPartyStatus *m_menuObjPartyStatus; // Inferred role: owner; original member name unknown.
  };

  struct RequestParam {
    u16 unknown00; // Inferred role: event parameter; original member name unknown.
    u16 unknown02; // Inferred role: event parameter; original member name unknown.
    u32 unknown04; // Inferred role: event parameter; original member name unknown.
    u8 unknown08;  // Inferred role: event parameter; original member name unknown.
  };

  GfMenuObjPartyStatus(u32 handle);
  ~GfMenuObjPartyStatus() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  static void lock(bool lock);
  static void open(bool isLock);
  static void close(bool isImmediate);
  static void attachComboRequest(GfMenuCallContext *context);
  static void memberChange(u16 member, u32 value);
  static void openComboRequest(u16 index, const RequestParam &param);
  static void closeComboRequest(u16 index, bool isImmediate);
  static void resetComboRequest(u16 index, const RequestParam &param);
  void closePartyStatus(u32 handle, int member);
  int openPartyStatus(u32 handle, int member);
  void reciveHpEvent(u32 handle, const ui::EventData &event, int &flags);
  void setupComboReq(const ui::UIObjectAcc &acc, u16 index, u16 combo, bool isEnable, u16 effect, u32 button);

  u8 _24[0x30 - 0x24];
  int unknown30[3]; // Inferred role: handle of the effect control of each combo request slot, -1 when none; original member name unknown.
  bool unknown3c;   // Role and original member name unknown, cleared by the constructor.
  u8 _3d[0x40 - 0x3d];
  int unknown40[3]; // Inferred role: handle of the fade control of each combo request slot, -1 when none; original member name unknown.
  u8 _4c[0x50 - 0x4c];
};

static_assert(offsetof(GfMenuObjPartyStatus, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjPartyStatus, unknown3c) == 0x3c, "");
static_assert(offsetof(GfMenuObjPartyStatus, unknown40) == 0x40, "");
static_assert(sizeof(GfMenuObjPartyStatus) == 0x50, "");
static_assert(offsetof(GfMenuObjPartyStatus::MainListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjPartyStatus::MainListener, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuObjPartyStatus::MainListener, unknown14) == 0x14, "");
static_assert(offsetof(GfMenuObjPartyStatus::MainListener, unknown18) == 0x18, "");
static_assert(offsetof(GfMenuObjPartyStatus::MainListener, m_menuObjPartyStatus) == 0x20, "");
static_assert(sizeof(GfMenuObjPartyStatus::MainListener) == 0x28, "");
static_assert(offsetof(GfMenuObjPartyStatus::ComboReqListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjPartyStatus::ComboReqListener, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuObjPartyStatus::ComboReqListener, m_menuObjPartyStatus) == 0x20, "");
static_assert(sizeof(GfMenuObjPartyStatus::ComboReqListener) == 0x28, "");

static_assert(offsetof(GfMenuObjPartyStatus::RequestParam, unknown02) == 0x2, "");
static_assert(offsetof(GfMenuObjPartyStatus::RequestParam, unknown04) == 0x4, "");
static_assert(offsetof(GfMenuObjPartyStatus::RequestParam, unknown08) == 0x8, "");
static_assert(sizeof(GfMenuObjPartyStatus::RequestParam) == 0xc, "");

} // namespace gf
