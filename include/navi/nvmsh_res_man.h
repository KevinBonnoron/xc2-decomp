#pragma once
#include <stddef.h>

#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace navi {

class NvmshResMemMan;

// Read range of the navigation mesh, pointed to by NvmshResMan::unknown16c8. Only the fields read by
// NvmshAccUtil::isNaviMeshReadRange (0x71008f2138) are known here; calcNaviInfoUpdate (0x71008efb00) fills the box and
// the constructor gives its initial values. The original type name is unknown.
struct unknown004 {
  u8 _00[0x20];
  f32 unknown20; // Inferred role: maximum x of the range; original member name unknown.
  u8 _24[4];
  f32 unknown28; // Inferred role: maximum z of the range; original member name unknown.
  u8 _2c[4];
  f32 unknown30; // Inferred role: minimum x of the range; original member name unknown.
  u8 _34[4];
  f32 unknown38; // Inferred role: minimum z of the range; original member name unknown.
};

static_assert(offsetof(unknown004, unknown20) == 0x20, "");
static_assert(offsetof(unknown004, unknown28) == 0x28, "");
static_assert(offsetof(unknown004, unknown30) == 0x30, "");
static_assert(offsetof(unknown004, unknown38) == 0x38, "");

// Loads and updates the navigation mesh resources and their memory.
class NvmshResMan {
public:
  bool setupResource(const u8 *data, const char *name);
  void releaseResource();
  void tail();
  void resourceNaviUpdate();
  void update();
  void updateMemMove(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index);

  u8 _00[0x48];
  NvmshResMemMan *unknown48; // Inferred role: memory manager; original member name unknown.
  u8 _50[0x16a4 - 0x50];
  u32 unknown16a4; // Inferred role: flags, bit 1 set once the read range is valid; original member name unknown.
  u8 _16a8[0x16c8 - 0x16a8];
  unknown004 *unknown16c8; // Inferred role: read range used by isNaviMeshReadRange; original member name unknown.
  u8 _16d0[0x16ea - 0x16d0];
  u16 unknown16ea; // Inferred role: inverse of unknown16ec; original member name unknown.
  u16 unknown16ec; // Inferred role: flipped by tail; original member name unknown.
};

static_assert(offsetof(NvmshResMan, unknown48) == 0x48, "");
static_assert(offsetof(NvmshResMan, unknown16a4) == 0x16a4, "");
static_assert(offsetof(NvmshResMan, unknown16c8) == 0x16c8, "");
static_assert(offsetof(NvmshResMan, unknown16ea) == 0x16ea, "");
static_assert(offsetof(NvmshResMan, unknown16ec) == 0x16ec, "");
static_assert(sizeof(NvmshResMan) == 0x16f0, "");

} // namespace navi
