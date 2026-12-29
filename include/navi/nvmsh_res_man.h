#pragma once
#include <stddef.h>

#include "ml/work_event.h"
#include "mm_mtl/fixstr.h"
#include "navi/nvmsh_res_obj.h"
#include "types.h"

namespace mtl {
class ALLOC_HANDLE;
} // namespace mtl

namespace mm {
struct Vec3;
} // namespace mm

namespace ml {
class FileHandleTh;
} // namespace ml

namespace navi {

class NvmshResMemMan;
struct _NaviCalcResInfo;
struct _NaviCalcResTbl;
struct unknown003;

// Entry of the connect resources of the world, read by calcConectInfoUpdate (0x71008efe18); the second layer's is the
// second word. resInfoUpdate (0x71008ef86c) steps through the entries by 0x18 bytes.
struct _NvMhAllWrdConectHead {
  u32 unknown00; // Inferred role: offset of the first layer's connect resource, 0 when absent; original member name unknown.
  u32 unknown04; // Inferred role: offset of the second layer's connect resource, 0 when absent; original member name unknown.
  u8 _08[0x18 - 0x08];
};

static_assert(sizeof(_NvMhAllWrdConectHead) == 0x18, "");

// Header of the way point resource of a world, with the offsets calcNaviInfoUpdate reads; the second layer takes the
// connect cells from 0x20 instead of 0x1c. The original type name is unknown.
struct unknown025 {
  u8 _00[4];
  u32 unknown04; // Inferred role: offset of the way point entries; original member name unknown.
  u32 unknown08; // Inferred role: offset of the way point tree; original member name unknown.
  u8 _0c[4];
  u32 unknown10; // Inferred role: offset of the way point indices; original member name unknown.
  u8 _14[0x1c - 0x14];
  u32 unknown1c; // Inferred role: offset of the first layer's connect cells; original member name unknown.
  u32 unknown20; // Inferred role: offset of the second layer's connect cells; original member name unknown.
};

static_assert(offsetof(unknown025, unknown10) == 0x10, "");
static_assert(offsetof(unknown025, unknown20) == 0x20, "");

// Header of the navigation mesh resource stored by setupResource: the offsets resInfoUpdate (0x71008ef86c) and
// resourceNaviUpdate (0x71008f01e4) read; the original type name is unknown.
struct unknown024 {
  u8 _00[0x04];
  u32 unknown04; // Inferred role: resource version, 0x1013; original member name unknown.
  u32 unknown08; // Inferred role: offset of the _NvMhAllReadObj entries; original member name unknown.
  u8 _0c[4];
  u32 unknown10; // Inferred role: offset of the _NvMhAllWorldHead entries; original member name unknown.
  s32 unknown14; // Inferred role: number of _NvMhAllWorldHead entries; original member name unknown.
  u32 unknown18; // Inferred role: offset of the _NvMhAllWrdConectHead entries, 0 when absent; original member name unknown.
};

static_assert(offsetof(unknown024, unknown08) == 0x08, "");
static_assert(offsetof(unknown024, unknown18) == 0x18, "");

// One world of the navigation mesh resource: the size of its cell grid, the cell size and origin, and the offsets of the
// cell table and the way point resource, as read by resInfoUpdate (0x71008ef86c), calcNaviInfoUpdate (0x71008efb00)
// and resourceNaviUpdate (0x71008f01e4).
struct _NvMhAllWorldHead {
  s32 unknown00; // Inferred role: grid width in cells; original member name unknown.
  s32 unknown04; // Inferred role: grid height in cells; original member name unknown.
  f32 unknown08; // Inferred role: cell size; original member name unknown.
  u8 _0c[0x18 - 0x0c];
  f32 unknown18; // Inferred role: grid origin x; original member name unknown.
  u8 _1c[4];
  f32 unknown20; // Inferred role: grid origin z; original member name unknown.
  u32 unknown24; // Inferred role: offset of the u16 cell table; original member name unknown.
  u8 _28[4];
  s32 unknown2c; // Inferred role: world id compared with the index of resInfoUpdate; original member name unknown.
  u32 unknown30; // Inferred role: offset of the way point resource, 0 when absent; original member name unknown.
  u8 _34[0x40 - 0x34];
};

static_assert(offsetof(_NvMhAllWorldHead, unknown08) == 0x08, "");
static_assert(offsetof(_NvMhAllWorldHead, unknown18) == 0x18, "");
static_assert(offsetof(_NvMhAllWorldHead, unknown20) == 0x20, "");
static_assert(offsetof(_NvMhAllWorldHead, unknown24) == 0x24, "");
static_assert(offsetof(_NvMhAllWorldHead, unknown2c) == 0x2c, "");
static_assert(offsetof(_NvMhAllWorldHead, unknown30) == 0x30, "");
static_assert(sizeof(_NvMhAllWorldHead) == 0x40, "");

// Header of a connect resource, with the offsets calcConectInfoUpdate reads; the original type name is unknown.
struct unknown015 {
  u8 _00[0x08];
  u32 unknown08;
  u8 _0c[4];
  u32 unknown10;
  u8 _14[4];
  u32 unknown18;
  s32 unknown1c; // Inferred role: element count of the bit table; original member name unknown.
  u32 unknown20;
  u8 _24[4];
  u32 unknown28;
  u8 _2c[4];
  u32 unknown30;
  s32 unknown34;
  u32 unknown38;
  s32 unknown3c;
  u8 _40[4];
  u32 unknown44;
  u32 unknown48;
};

static_assert(offsetof(unknown015, unknown08) == 0x08, "");
static_assert(offsetof(unknown015, unknown1c) == 0x1c, "");
static_assert(offsetof(unknown015, unknown3c) == 0x3c, "");
static_assert(offsetof(unknown015, unknown44) == 0x44, "");
static_assert(offsetof(unknown015, unknown48) == 0x48, "");

// Loads and updates the navigation mesh resources and their memory.
class NvmshResMan : public ml::IWorkEvent {
public:
  NvmshResMan(mtl::ALLOC_HANDLE handle, int size1, int size2);
  ~NvmshResMan();
  void setupResource(const u8 *data, const char *name);
  void releaseResource();
  void notResCall(int unknown);
  void calcCheckPiece();
  void tail();
  void resourceUpdate();
  void resourceNaviUpdate();
  void update();
  void resInfoUpdate(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index);
  void calcNaviInfoUpdate(const mm::Vec3 &position, const _NvMhAllWorldHead *world, bool unknown, const mm::Vec3 &previous);
  void calcConectInfoUpdate(const _NvMhAllWorldHead *world, const _NvMhAllWrdConectHead *conect);
  void calcNaviObjUpdate();
  NvmshResData *createNaviDataRead(const _NvMhAllReadObj *readObj, int slot, int cell);
  void updateMemMove(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index);
  bool OnFileEvent(ml::EventFileTh *event) override;

  ml::FileHandleTh *m_fileHandleTh[4];    // Inferred role: file handles cancelled by releaseResource. Named after the game type (decision 58).
  NvmshResData *unknown28[4];             // Inferred role: resource data being read per slot, cleared together with the matching file handle; original member name unknown.
  NvmshResMemMan *unknown48;              // Inferred role: memory manager; original member name unknown.
  const u8 *unknown50;                    // Inferred role: resource data stored by setupResource; original member name unknown.
  const _NvMhAllWorldHead *unknown58;     // Inferred role: world of the resource, stored by resInfoUpdate and cleared by setupResource and notResCall; original member name unknown.
  const _NvMhAllWrdConectHead *unknown60; // Inferred role: connect heads of the world, stored by resInfoUpdate and cleared by setupResource and notResCall; original member name unknown.
  mm::mtl::FixStr<64> unknown68;          // Inferred role: resource name, the path of the read requests; original member name unknown.
  u8 _ac[0xb0 - 0xac];
  // The 26 loaded resource data blocks released by releaseResource (0x71008ef2e0) and re-read by notResCall
  // (0x71008ef780), which indexes them one by one; the constructor inits them in pairs.
  NvmshResData m_nvmshResData[26]; // Inferred role: loaded navigation mesh resources. Named after the game type (decision 58).
  NvmshResData *unknown15d0[26];   // Inferred role: free entries of m_nvmshResData, used from the end; original member name unknown.
  s16 unknown16a0;                 // Inferred role: number of entries in unknown15d0; original member name unknown.
  u8 _16a2[0x16a4 - 0x16a2];
  u32 unknown16a4; // Inferred role: flags, bit 1 set once the read range is valid; original member name unknown.
  u8 *unknown16a8; // Inferred role: allocation made by the constructor and released by the destructor; original member name unknown.
  u32 unknown16b0; // Inferred role: byte size of the resource memory at the start of unknown16a8; original member name unknown.
  u8 _16b4[0x16b8 - 0x16b4];
  // The two calculation layers zeroed by notResCall: it clears 0x380 bytes and points the unknown1b8 of both at the read
  // range. calcNaviInfoUpdate (0x71008efb00) fills their way point tables at 0x190 and 0x350.
  _NaviCalcResTbl *m_naviCalcResTbl;   // Inferred role: per-layer calculation tables. Named after the game type (decision 58).
  _NaviCalcResInfo *m_naviCalcResInfo; // Inferred role: per-layer search work areas. Named after the game type (decision 58).
  unknown003 *unknown16c8;             // Inferred role: read range of the navigation mesh; original member name unknown.
  u8 *unknown16d0;                     // Inferred role: start of the work memory pool behind the resource memory; original member name unknown.
  u8 *unknown16d8;                     // Inferred role: pool of the agents' root list buffers, read by the NvmshAcMan constructor; original member name unknown.
  int unknown16e0;                     // Inferred role: byte size of the root list pool; original member name unknown.
  int unknown16e4;                     // Inferred role: root list entries per agent, read by the NvmshAcMan constructor; original member name unknown.
  s16 unknown16e8;                     // Inferred role: compared with notResCall's argument and stored from it; original member name unknown.
  u16 unknown16ea;                     // Inferred role: inverse of unknown16ec; original member name unknown.
  u16 unknown16ec;                     // Inferred role: flipped by tail; original member name unknown.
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
static_assert(offsetof(NvmshResMan, unknown16a8) == 0x16a8, "");
static_assert(offsetof(NvmshResMan, m_naviCalcResTbl) == 0x16b8, "");
static_assert(offsetof(NvmshResMan, m_naviCalcResInfo) == 0x16c0, "");
static_assert(offsetof(NvmshResMan, unknown16c8) == 0x16c8, "");
static_assert(offsetof(NvmshResMan, unknown16d8) == 0x16d8, "");
static_assert(offsetof(NvmshResMan, unknown16e4) == 0x16e4, "");
static_assert(offsetof(NvmshResMan, unknown16e8) == 0x16e8, "");
static_assert(offsetof(NvmshResMan, unknown16ea) == 0x16ea, "");
static_assert(offsetof(NvmshResMan, unknown16ec) == 0x16ec, "");
static_assert(sizeof(NvmshResMan) == 0x16f0, "");

} // namespace navi
