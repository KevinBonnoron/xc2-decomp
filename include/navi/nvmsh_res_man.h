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
struct _NaviCalcResTbl;
struct unknown003;

// Loads and updates the navigation mesh resources and their memory.
class NvmshResMan {
public:
  bool setupResource(const u8 *data, const char *name);
  void releaseResource();
  void notResCall(int unknown);
  void calcCheckPiece();
  void tail();
  void resourceNaviUpdate();
  void update();
  void updateMemMove(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index);
  // The game has this function as an override of ml::IWorkEvent. The base is not declared because that would make
  // the class polymorphic and require its destructor (0x71008ef01c), which is not reconstructed yet.
  bool OnFileEvent(ml::EventFileTh *event);

  u8 _00[0x08];                        // The game's object holds its ml::IWorkEvent vtable pointer here.
  ml::FileHandleTh *m_fileHandleTh[4]; // Inferred role: file handles cancelled by releaseResource. Named after the game type (decision 58).
  u8 *unknown28[4];                    // Inferred role: cleared together with the matching file handle; original member name unknown.
  NvmshResMemMan *unknown48;           // Inferred role: memory manager; original member name unknown.
  const u8 *unknown50;                 // Inferred role: resource data stored by setupResource; original member name unknown.
  u8 *unknown58;                       // Inferred role: cleared by setupResource and notResCall, stored by resInfoUpdate; original member name unknown.
  u8 *unknown60;                       // Inferred role: cleared by setupResource and notResCall, stored by resInfoUpdate; original member name unknown.
  u8 _68[0xb0 - 0x68];
  // The 26 loaded resource data blocks released by releaseResource (0x71008ef2e0) and re-read by notResCall
  // (0x71008ef780), which indexes them one by one; the constructor inits them in pairs.
  NvmshResData m_nvmshResData[26]; // Inferred role: loaded navigation mesh resources. Named after the game type (decision 58).
  u8 _15d0[0x16a0 - 0x15d0];
  u16 unknown16a0; // Inferred role: cleared by notResCall after its layers are reset; original member name unknown.
  u8 _16a2[0x16a4 - 0x16a2];
  u32 unknown16a4; // Inferred role: flags, bit 1 set once the read range is valid; original member name unknown.
  u8 _16a8[0x16b8 - 0x16a8];
  // The two calculation layers zeroed by notResCall: it clears 0x380 bytes and points the unknown1b8 of both at the read
  // range. calcNaviInfoUpdate (0x71008efb00) fills their way point tables at 0x190 and 0x350.
  _NaviCalcResTbl *m_naviCalcResTbl; // Inferred role: per-layer calculation tables. Named after the game type (decision 58).
  u8 _16c0[0x16c8 - 0x16c0];
  unknown003 *unknown16c8; // Inferred role: read range of the navigation mesh; original member name unknown.
  u8 _16d0[0x16e8 - 0x16d0];
  s16 unknown16e8; // Inferred role: compared with notResCall's argument and stored from it; original member name unknown.
  u16 unknown16ea; // Inferred role: inverse of unknown16ec; original member name unknown.
  u16 unknown16ec; // Inferred role: flipped by tail; original member name unknown.
};

static_assert(offsetof(NvmshResMan, m_fileHandleTh) == 0x08, "");
static_assert(offsetof(NvmshResMan, unknown28) == 0x28, "");
static_assert(offsetof(NvmshResMan, m_nvmshResData) == 0xb0, "");
static_assert(offsetof(NvmshResMan, unknown48) == 0x48, "");
static_assert(offsetof(NvmshResMan, unknown50) == 0x50, "");
static_assert(offsetof(NvmshResMan, unknown58) == 0x58, "");
static_assert(offsetof(NvmshResMan, unknown60) == 0x60, "");
static_assert(offsetof(NvmshResMan, unknown16a0) == 0x16a0, "");
static_assert(offsetof(NvmshResMan, unknown16a4) == 0x16a4, "");
static_assert(offsetof(NvmshResMan, m_naviCalcResTbl) == 0x16b8, "");
static_assert(offsetof(NvmshResMan, unknown16c8) == 0x16c8, "");
static_assert(offsetof(NvmshResMan, unknown16e8) == 0x16e8, "");
static_assert(offsetof(NvmshResMan, unknown16ea) == 0x16ea, "");
static_assert(offsetof(NvmshResMan, unknown16ec) == 0x16ec, "");
static_assert(sizeof(NvmshResMan) == 0x16f0, "");

} // namespace navi
