#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace gf {
class GfMenuCallContext;

class GfMenuObjBladeChange : public GfMenuObject {
public:
  // The listener is allocated with 0x28 bytes and constructed inline in GfMenuObjBladeChange::initialize (0x71003f44c4): the game zeroes 0x0c..0x1c with two 64-bit stores and stores the owner at
  // 0x20.
  class BladeListener : public ui::UIObjectListener {
  public:
    BladeListener(GfMenuObjBladeChange *owner) : unknown0c(0), unknown10(0), _14(), m_menuObjBladeChange(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: state, 3 while the chain attack is shown; original member name unknown.
    int unknown10; // Inferred role: group up button shown flag; original member name unknown.
    u8 _14[0x1c - 0x14];
    GfMenuObjBladeChange *m_menuObjBladeChange; // Inferred role: owner; original member name unknown.
  };

  // Inferred role: state of a blade face; original name unknown.
  struct unknown004 {
    unknown004() : unknown00(-1), unknown04(0) {}

    int unknown00; // Inferred role: unused, -1 at start; original member name unknown.
    u32 unknown04; // Inferred role: face flags; original member name unknown.
  };

  GfMenuObjBladeChange(u32 handle);
  ~GfMenuObjBladeChange() override;
  static void close();
  static void startChainAttack(GfMenuCallContext *context);
  static void exitChainAttack();
  static void open();
  static void pushGroupUp();
  void initialize() override;
  void ctrlAwakening(bool isAwakening);
  void ctrlHomuri(bool isHomuri);
  void finalize() override;
  void update() override;
  void updateFace(u32 index);
  static void enableAwakening(bool);
  static void pushBladeChange(unsigned int blade);
  static void dispInfo(bool isDisp);

  int unknown24;           // Inferred role: awakening control, -1 when idle; original member name unknown.
  int unknown28;           // Inferred role: unused, -1 at start; original member name unknown.
  bool unknown2c;          // Inferred role: awakening; original member name unknown.
  bool unknown2d;          // Inferred role: unused; original member name unknown.
  bool unknown2e;          // Inferred role: chain attack; original member name unknown.
  unknown004 unknown30[3]; // Inferred role: face states; original member name unknown.
  int unknown48;           // Inferred role: unused, -1 at start; original member name unknown.
  int unknown4c;           // Inferred role: unused, -1 at start; original member name unknown.
  int unknown50;           // Inferred role: unused, -1 at start; original member name unknown.
  int unknown54;           // Inferred role: unused, -1 at start; original member name unknown.
};

static_assert(offsetof(GfMenuObjBladeChange, unknown24) == 0x24, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown2c) == 0x2c, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown2d) == 0x2d, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown2e) == 0x2e, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown48) == 0x48, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown4c) == 0x4c, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown50) == 0x50, "");
static_assert(offsetof(GfMenuObjBladeChange, unknown54) == 0x54, "");
static_assert(sizeof(GfMenuObjBladeChange) == 0x58, "");

} // namespace gf
