#pragma once
#include "types.h"
#include <stddef.h>
#include <string.h>

namespace mm {
struct Vec3;
} // namespace mm

namespace effect {
class IEffectCallBack;
} // namespace effect

namespace ptlib {
namespace renderer {

// Layout evidence: getAddr returns by the hidden pointer (its default-return path stores xzr at 0x710093d240
// and wzr at 0x710093d260, the only two fields the constructor initializes). getFramePos places SwtData at
// sp+0x08 through sp+0x37 before the SwtPackData local at sp+0x38 (0x710093c42c and 0x710093c430).
// Original member names unknown.
struct SwtData {
  const u32 *unknown00;      // Inferred role: data pointer returned by SwtPackData::getAddr; original name unknown.
  u32 unknown08;             // Role unknown; getAddr clears it; original name unknown.
  u8 unknown0c[0x30 - 0x0c]; // Role unknown.

  SwtData() : unknown00(nullptr), unknown08(0) {}
};

static_assert(offsetof(SwtData, unknown00) == 0x00, "");
static_assert(offsetof(SwtData, unknown08) == 0x08, "");
static_assert(offsetof(SwtData, unknown0c) == 0x0c, "");
static_assert(sizeof(SwtData) == 0x30, "");

// Layout evidence: getFramePos stores the bind pack pointer at sp+0x38 (0x710093c3a8), its size at
// sp+0x44 (0x710093c3ac), entry count at sp+0x40 (0x710093c3b4), then passes sp+0x38 to getAddr
// (0x710093c430). Original member names unknown.
class SwtPackData {
public:
  const u32 *unknown00; // Inferred role: bind pack data pointer; original member name unknown.
  u32 unknown08;        // Inferred role: number of bind pack entries; original member name unknown.
  u32 unknown0c;        // Inferred role: size of the bind pack in bytes; original member name unknown.

  SwtPackData(const u32 *data, u32 size) : unknown00(data) {
    unknown0c = size;
    unknown08 = data[0];
  }

  // Inferred role: scans the group header data for the state name of type and returns its frame count, or zero.
  // pArrayName is the game's symbol; data[0] is the subentry count, entries start at data+3, each has its frame
  // count at entry[8] and stride 9 + frameSize * 2 words.
  static u32 calcFrameSize(const u32 *data, s16 index) {
    static const char *pArrayName[8] = {
        "locusPoint_armR_00", "locusPoint_armR_01", "locusPoint_armL_00", "locusPoint_armL_01", "locusPoint_footR_01", "locusPoint_footR_00", "locusPoint_footL_01", "locusPoint_footL_00"};
    const u32 *entry = data + 3;
    for (u32 i = 0; i < data[0]; i++) {
      const char *found = strstr(reinterpret_cast<const char *>(entry), pArrayName[index * 2]);
      u32 frameSize = entry[8];
      if (found != nullptr) {
        return frameSize;
      }
      entry = entry + 9 + frameSize * 2;
    }
    return 0;
  }

  SwtData getAddr(f32 &frame, u32 index, s16 type);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // User: getFramePos (0x710093c358, 68 instructions), which zeroes the returned SwtData when no name is found (0x710093c400). Returns getAddr of the
  // first entry whose name contains name; the 0x80-byte names start at word 1.
  // With the loop written out in getFramePos and a direct return from it, the two zero stores for a missing name are gone (67 instructions).
  SwtData findByName(f32 &frame, const char *name, s16 type) {
    for (u32 i = 0; i < unknown08; i++) {
      if (strstr(reinterpret_cast<const char *>(unknown00 + 1) + i * 0x80, name) != nullptr) {
        return getAddr(frame, i, type);
      }
    }
    return SwtData();
  }
};

static_assert(offsetof(SwtPackData, unknown00) == 0x00, "");
static_assert(offsetof(SwtPackData, unknown08) == 0x08, "");
static_assert(offsetof(SwtPackData, unknown0c) == 0x0c, "");
static_assert(sizeof(SwtPackData) == 0x10, "");

bool getSwtPos(const u32 *data, f32 frame, mm::Vec3 &position, bool &isFound);
bool calcFrame(const SwtData &data, f32 frame, mm::Vec3 &first, mm::Vec3 &second, s16 type);
bool getFramePos(mm::Vec3 &first, mm::Vec3 &second, f32 frame, effect::IEffectCallBack *callback, s16 type);

} // namespace renderer
} // namespace ptlib
