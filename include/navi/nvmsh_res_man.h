#pragma once
#include <stddef.h>

#include "navi/nvmsh_res_obj.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace ml {
class EventFileTh;
class FileHandleTh;
} // namespace ml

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
  // The game has this function as an override of ml::IWorkEvent. The base is not declared because that would make
  // the class polymorphic and require its destructor (0x71008ef01c), which is not reconstructed yet.
  bool OnFileEvent(ml::EventFileTh *event);

  u8 _00[0x08];                   // The game's object holds its ml::IWorkEvent vtable pointer here.
  ml::FileHandleTh *unknown08[4]; // Inferred role: file handles cancelled by releaseResource; original member name unknown.
  u8 *unknown28[4];               // Inferred role: cleared together with the matching file handle; original member name unknown.
  NvmshResMemMan *unknown48;      // Inferred role: memory manager; original member name unknown.
  u8 _50[0xb0 - 0x50];
  // The 26 loaded resource data blocks released by releaseResource (0x71008ef2e0) and re-read by notResCall
  // (0x71008ef780), which indexes them one by one; the constructor inits them in pairs.
  NvmshResData m_nvmshResData[26]; // Inferred role: loaded navigation mesh resources; original member name unknown.
  u8 _15d0[0x16a4 - 0x15d0];
  u32 unknown16a4; // Inferred role: flags, bit 1 set once the read range is valid; original member name unknown.
  u8 _16a8[0x16c8 - 0x16a8];
  unknown004 *unknown16c8; // Inferred role: read range used by isNaviMeshReadRange; original member name unknown.
  u8 _16d0[0x16ea - 0x16d0];
  u16 unknown16ea; // Inferred role: inverse of unknown16ec; original member name unknown.
  u16 unknown16ec; // Inferred role: flipped by tail; original member name unknown.
};

static_assert(offsetof(NvmshResMan, unknown08) == 0x08, "");
static_assert(offsetof(NvmshResMan, unknown28) == 0x28, "");
static_assert(offsetof(NvmshResMan, m_nvmshResData) == 0xb0, "");
static_assert(offsetof(NvmshResMan, unknown48) == 0x48, "");
static_assert(offsetof(NvmshResMan, unknown16a4) == 0x16a4, "");
static_assert(offsetof(NvmshResMan, unknown16c8) == 0x16c8, "");
static_assert(offsetof(NvmshResMan, unknown16ea) == 0x16ea, "");
static_assert(offsetof(NvmshResMan, unknown16ec) == 0x16ec, "");
static_assert(sizeof(NvmshResMan) == 0x16f0, "");

} // namespace navi
