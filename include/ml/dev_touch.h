#pragma once
#include <stddef.h>

#include "ml/work_obj.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace ml {

namespace dev_touch_detail {

extern mm::Vec2 s_initPos;

} // namespace dev_touch_detail

struct alignas(16) DevTouchInfo {
  DevTouchInfo();
  void initialize();

  long unknown00; // Inferred role: clock at the start of the contact; original member name unknown.
  // Inferred role: state of a contact; original name unknown. Layout evidence: DevTouch::getPos and getMove (1.0.0) form the address of the id from the one of this pair; with two members of
  // DevTouchInfo they have 40 instructions against 41.
  struct unknown001 {
    bool unknown002() const { return unknown04 != -1; } // Inferred role: the contact is in use; original name unknown.

    f32 unknown00;    // Inferred role: seconds since the start of the contact; original member name unknown.
    s32 unknown04;    // Inferred role: contact id; original member name unknown.
  } unknown08;        // Inferred role: state of the contact; original member name unknown.
  u16 unknown10;      // Inferred role: flags; original member name unknown.
  mm::Vec2 unknown20; // Inferred role: initial position; original member name unknown.
  mm::Vec2 unknown30; // Inferred role: position; original member name unknown.
  mm::Vec2 unknown40; // Inferred role: previous position; original member name unknown.
  mm::Vec2 unknown50; // Inferred role: move; original member name unknown.
};

static_assert(offsetof(DevTouchInfo, unknown08) == 0x08, "");
static_assert(offsetof(DevTouchInfo, unknown10) == 0x10, "");
static_assert(offsetof(DevTouchInfo, unknown20) == 0x20, "");
static_assert(offsetof(DevTouchInfo, unknown50) == 0x50, "");
static_assert(sizeof(DevTouchInfo) == 0x60, "");

class IDevInputTouch {
public:
  virtual ~IDevInputTouch() {}
  virtual void itDown(u32 index, f32 x, f32 y) = 0;
  virtual void itUp(u32 index, f32 x, f32 y) = 0;
  virtual void itMove(u32 index, f32 x, f32 y) = 0;
};

class DevTouch : public WorkObj, public IDevInputTouch, public mm::mtl::PtrSingleton<DevTouch> {
public:
  DevTouch(const char *name, WorkObj *parent);
  ~DevTouch() override {}
  static bool isInitialized();
  static int getTouchCount();
  // The first declared virtual function stays one we define (wkUpdate): it is the key function that places the vtable
  // in this unit. itDown, itUp and itMove follow the order of the game's vtable (slots 0x98, 0xa0, 0xa8).
  void wkUpdate() override;
  bool wkStandbyLogin() override;
  bool wkStandbyLogout() override;
  void itDown(u32 index, f32 x, f32 y) override;
  void itUp(u32 index, f32 x, f32 y) override;
  void itMove(u32 index, f32 x, f32 y) override;
  int getContactIndex(u32 contactId);
  void releseContact(u32 contactId);
  static DevTouchInfo *getInfo(u32 index);
  static bool getPos(u32 index, mm::Vec2 &position);
  static bool getMove(u32 index, mm::Vec2 &move);
  virtual void updateDevice();
  virtual bool createDevice() = 0;
  virtual void releaseDevice() = 0;

  u8 _1b8[0x1c0 - 0x1b8];
  mm::mtl::FixedVector<DevTouchInfo, 16> unknown1c0; // Inferred role: touch contacts; original member name unknown.
};

static_assert(offsetof(DevTouch, unknown1c0) == 0x1c0, "");
static_assert(sizeof(DevTouch) == 0x7d0, "");

} // namespace ml
