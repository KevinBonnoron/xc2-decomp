#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_many_objects.h"
#include "gf/menu/gf_menu_object.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"
#include "ui/ui_object_acc.h"

namespace gf {

struct GF_OBJ_HANDLE;

class GfMenuObjExpGet : public GfMenuObject {
public:
  // Layout from open, which reads it, and from the copy the queued ExpGetInfo keeps.
  struct OpenParam {
    // Inferred role: the gain; original type name unknown. A structure of its own because the constructor of ExpGetInfo copies these 16 bytes as
    // one block, its unused tail included (ldr x, ldrb and 4 + 2 + 1 bytes from 9 to 15 in open, 0x71004653f8), before the handle.
    struct unknown001 {
      // Zeroes the first nine bytes (one memset after MemCpyOpt, `strb wzr, [sp, #8]; str xzr, [sp]` in GfGameScene::gevDriverLevel, 0x71003373cc).
      unknown001() : unknown00(0), unknown04(0), unknown08(0) {}

      int unknown00; // Inferred role: kind of gain (0 exp, 1 sp, 2 wp, 3 level up, from setupScreen); original member name unknown.
      int unknown04; // Inferred role: amount, open does nothing when 0; original member name unknown.
      u8 unknown08;  // Inferred role: bonus flag; original member name unknown.
      u8 unknown09[0x10 - 0x09];
    };

    // Decision 2026-11-14 #22: a user-provided constructor (language rule, as GmkDmgPhantom), here the one of the gain. Its proof is the game's
    // Queue<ExpGetInfo>::erase, which copies 28 of the 32 bytes of the element and matches only with it.
    unknown001 unknown00;
    GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle of the character; original member name unknown.
    u32 unknown18;                  // Inferred role: value sent to the object as a 16-bit word; original member name unknown.
  };

  // Queued by GfMenuManyObjects; the game gives it its own vtable, inheriting the dispose of the base. The Queue::push_back
  // instance copies the open parameter in one 32-byte move at 0x10, the Queue::erase instance only its 28 data bytes.
  struct ExpGetInfo : GfMenuManyObjects::InfoType {
    ExpGetInfo() {}
    // Member by member: a whole copy of the parameter takes 32 bytes in one block, open copies 16, 8 and 4.
    ExpGetInfo(u32 handle, const OpenParam &param) : InfoType(handle) {
      m_openParam.unknown00 = param.unknown00;
      m_openParam.m_GF_OBJ_HANDLE = param.m_GF_OBJ_HANDLE;
      m_openParam.unknown18 = param.unknown18;
    }

    OpenParam m_openParam; // Inferred role: open parameter of the queued gain; original member name unknown.
  };

  class ListListener : public ui::UIObjectListener {
  public:
    ListListener(GfMenuObjExpGet *owner) : _0c(), m_menuObjExpGet(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    u8 _1c[0x20 - 0x1c];
    GfMenuObjExpGet *m_menuObjExpGet; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjExpGet(u32 handle);
  ~GfMenuObjExpGet() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  static void closeAll();
  static void close(u32 handle);
  static void close2(u32 handle);
  static void removeObject(ui::UIObjectAcc acc);
  static void removeObject2(ui::UIObjectAcc acc);
  static void removeExpGet(ui::UIObjectAcc acc, ui::UIObjectAcc item, u32 type);
  static void setupPlugin(u32 handle, u32 type);
  static const char *setupScreen(u32 handle, int type, int amount, int, int bonus);
  static void sendOpen(u32 handle, const ExpGetInfo &info);
  static u32 open(const OpenParam &param);
};

static_assert(offsetof(GfMenuObjExpGet::OpenParam, m_GF_OBJ_HANDLE) == 0x10, "");
static_assert(offsetof(GfMenuObjExpGet::OpenParam, unknown18) == 0x18, "");
static_assert(sizeof(GfMenuObjExpGet::OpenParam) == 0x20, "");
static_assert(offsetof(GfMenuObjExpGet::ExpGetInfo, m_openParam) == 0x10, "");
static_assert(sizeof(GfMenuObjExpGet::ExpGetInfo) == 0x30, "");
static_assert(offsetof(GfMenuObjExpGet::ListListener, m_menuObjExpGet) == 0x20, "");
static_assert(sizeof(GfMenuObjExpGet::ListListener) == 0x28, "");

} // namespace gf
