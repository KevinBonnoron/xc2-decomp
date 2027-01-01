#pragma once
#include <stddef.h>

#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/input/ui_input_layer.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {
struct PadData;
}

namespace ui {

class UIInputPad : public UIInputLayer {
public:
  // Copied whole from the setup by the constructor; original type name unknown.
  struct unknown001 {
    bool unknown00; // Inferred role: loop; original member name unknown.
    u16 unknown02;  // Inferred role: repeat; original member name unknown.
    bool unknown04; // Inferred role: shift; original member name unknown.
    u8 _05;
    u16 unknown06; // Inferred role: select pad; original member name unknown.
    u16 unknown08; // Inferred role: select action text; original member name unknown.
    u16 unknown0a; // Inferred role: second pad layout; original member name unknown.
  };

  struct PadSetup : InputSetup {
    unknown001 unknown188; // Role and original member name unknown.
  };

  UIInputPad(u32 handle, u32 priority, const PadSetup &setup);
  static UIInputPad *create(u32 handle, u32 priority, const PadSetup &setup, mm::mtl::IAllocator *allocator);
  virtual ~UIInputPad();
  void setLineSelectionMax(u32 max);
  void setLineSelectLoop(bool loop);
  void setPageSize(u32 size);
  void setLoop(bool loop);
  virtual const EventData *getInputEventExt();
  virtual bool hasEventExt() const;
  virtual void clearExt();
  virtual UIInputPad *castUIInputPad();
  virtual bool updateImpl();
  int moveSelect(const fw::PadData &pad, u32 trigger, int index);
  int fixSelectNo(int index, bool up, bool wrap);

  mm::mtl::FixedVector<InputAction, 27> unknown1e0; // Inferred role: actions; original member name unknown.
  unknown001 unknown368;                            // Inferred role: pad settings; original member name unknown.
  u8 _374[0x378 - 0x374];
  u32 unknown378;  // Role and original member name unknown.
  u32 unknown37c;  // Role and original member name unknown.
  u32 unknown380;  // Role and original member name unknown.
  u32 unknown384;  // Role and original member name unknown.
  u32 unknown388;  // Role and original member name unknown.
  u32 unknown38c;  // Role and original member name unknown.
  u32 unknown390;  // Inferred role: line selection max; original member name unknown.
  int unknown394;  // Inferred role: line count; original member name unknown.
  bool unknown398; // Inferred role: line select loop; original member name unknown.
  u8 unknown399[0x39c - 0x399];
  u32 unknown39c; // Inferred role: page size; original member name unknown.
  u32 unknown3a0; // Role and original member name unknown.
  u8 unknown3a4[0x3a8 - 0x3a4];
  EventData unknown3a8; // Inferred role: input event; original member name unknown.
};

static_assert(sizeof(UIInputPad::unknown001) == 0x0c, "");
static_assert(offsetof(UIInputPad::unknown001, unknown06) == 0x06, "");
static_assert(offsetof(UIInputPad::PadSetup, unknown188) == 0x188, "");
static_assert(offsetof(UIInputPad, unknown1e0) == 0x1e0, "");
static_assert(offsetof(UIInputPad, unknown368) == 0x368, "");
static_assert(offsetof(UIInputPad, unknown378) == 0x378, "");
static_assert(offsetof(UIInputPad, unknown37c) == 0x37c, "");
static_assert(offsetof(UIInputPad, unknown390) == 0x390, "");
static_assert(offsetof(UIInputPad, unknown394) == 0x394, "");
static_assert(offsetof(UIInputPad, unknown398) == 0x398, "");
static_assert(offsetof(UIInputPad, unknown39c) == 0x39c, "");
static_assert(offsetof(UIInputPad, unknown3a8) == 0x3a8, "");
static_assert(sizeof(UIInputPad) == 0x3c0, "");

} // namespace ui
