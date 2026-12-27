#pragma once
#include <stddef.h>

#include "types.h"

namespace ui {

struct EventData {
  // The store order (0x10/0x14 before 0x08/0x0c) is the game's at 0x6d9e3c; a mem-initializer list swaps that pair.
  EventData() {
    unknown00 = 0;
    unknown10 = 0;
    unknown14 = 0;
    unknown08 = 0;
    unknown0c = 0;
  }

  // Inferred from GfMenuObjPopup::seqExecContinue (0x71004b321c), which needs the parameters zeroed in offset order.
  explicit EventData(u16 type) : unknown00(type), unknown08(0), unknown0c(0), unknown10(0), unknown14(0) {}

  u16 unknown00; // Inferred role: type; original member name unknown.
  u8 _02[0x08 - 0x02];
  union {
    u32 unknown08_params[4]; // The four parameter slots as an array, indexed by UICtrlObject::getEventParam (0x71006cfacc); original member name unknown.
    struct {
      union {
        u64 unknown08_u64;   // 64-bit view of the first two parameter slots: stored whole by GfMenuObjBalloon::openEventSelectMoney, GfMenuObjBattleTelop::openUniteCombo and
                             // GfMenuObjButtonChallenge::start; GfMenuObjOpeningTelop's MainListener loads 0x08/0x0c with one 64-bit load; original member name unknown.
        void *unknown08_ptr; // Pointer view of the first two slots: GfMenuObjBalloon's SelMoneyListener and GfMenuObjQuestReward's RewardListener read the parameter pointer their openers store there;
                             // original member name unknown.
        struct {
          union {
            u32 unknown08;     // Inferred role: param0; original member name unknown.
            f32 unknown08_f32; // View of the first parameter slot: read as a float by GfMenuObjZoneTelop's MainListener::reciveEvent; original member name unknown.
            struct {
              u16 unknown08_u16; // Inferred role: param0 low half; original member name unknown.
              u16 unknown0a;     // Inferred role: param0 high half; original member name unknown.
            };
          };
          union {
            u32 unknown0c;        // Inferred role: param1; original member name unknown.
            f32 unknown0c_f32;    // View of the second parameter slot as a float; original member name unknown.
            bool unknown0c_0 : 1; // View of param1 bit 0: the game tests it with ldrb + tbnz (0x71003ee39c).
            struct {
              u16 unknown0c_u16; // Inferred role: param1 low half; original member name unknown.
              u16 unknown0e;     // Inferred role: param1 high half; original member name unknown.
            };
          };
        };
      };
      union {
        u64 unknown10_u64; // 8-aligned 64-bit view of the last parameter slot: the game zeroes it with one str xzr.
        struct {
          union {
            u32 unknown10;     // Inferred role: param2; original member name unknown.
            f32 unknown10_f32; // View of the third parameter slot as a float, read so by GfMenuObjWorldMap's ZoneMapListener::reciveEvent (ldr s8 at 0x71004eb1f4); original member name unknown.
            struct {
              u16 unknown10_u16; // Inferred role: param2 low half; original member name unknown.
              u16 unknown12;     // Inferred role: param2 high half; original member name unknown.
            };
          };
          union {
            u32 unknown14; // Inferred role: param3; original member name unknown.
            struct {
              u16 unknown14_u16; // Inferred role: param3 low half; stored with strh by the CommonText open sender; original member name unknown.
              u16 unknown16;     // Inferred role: param3 high half; written with strh and read with ldrh by the CommonText event senders and listener; original member name unknown.
            };
          };
        };
      };
    };
  };
};

static_assert(offsetof(EventData, unknown08) == 0x08, "");
static_assert(offsetof(EventData, unknown08_u64) == 0x08, "");
static_assert(offsetof(EventData, unknown08_ptr) == 0x08, "");
static_assert(offsetof(EventData, unknown08_f32) == 0x08, "");
static_assert(offsetof(EventData, unknown08_u16) == 0x08, "");
static_assert(offsetof(EventData, unknown0a) == 0x0a, "");
static_assert(offsetof(EventData, unknown0c) == 0x0c, "");
static_assert(offsetof(EventData, unknown0c_f32) == 0x0c, "");
static_assert(offsetof(EventData, unknown0c_u16) == 0x0c, "");
static_assert(offsetof(EventData, unknown0e) == 0x0e, "");
static_assert(offsetof(EventData, unknown10) == 0x10, "");
static_assert(offsetof(EventData, unknown10_f32) == 0x10, "");
static_assert(offsetof(EventData, unknown10_u16) == 0x10, "");
static_assert(offsetof(EventData, unknown12) == 0x12, "");
static_assert(offsetof(EventData, unknown14) == 0x14, "");
static_assert(offsetof(EventData, unknown14_u16) == 0x14, "");
static_assert(offsetof(EventData, unknown16) == 0x16, "");
static_assert(offsetof(EventData, unknown10_u64) == 0x10, "");
static_assert(sizeof(EventData) == 0x18, "");
static_assert(alignof(EventData) == 8, "");

} // namespace ui
