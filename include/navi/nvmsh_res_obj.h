#pragma once
#include <stddef.h>

#include "types.h"

namespace navi {

class NvmshResMemMan;
class NvmshResMemObj;

// Read entry of a loaded .nvmh file; callers index an array of these by 0x10 bytes.
struct _NvMhAllReadObj {
  u32 unknown00; // Inferred role: flags; bit 0 selects the first data block and bit 1 the second; original member name unknown.
  u32 unknown04; // Inferred role: file offset; original member name unknown.
  u32 unknown08; // Inferred role: size; original member name unknown.
  u32 unknown0c; // Inferred role: offset of the second data block; original member name unknown.
};

static_assert(offsetof(_NvMhAllReadObj, unknown04) == 0x04, "");
static_assert(offsetof(_NvMhAllReadObj, unknown08) == 0x08, "");
static_assert(offsetof(_NvMhAllReadObj, unknown0c) == 0x0c, "");
static_assert(sizeof(_NvMhAllReadObj) == 0x10, "");

// Cell of the world grid. The original type name is unknown.
struct unknown090 {
  u16 unknown00; // Inferred role: cell x; original member name unknown.
  u16 unknown02; // Inferred role: cell y; original member name unknown.
};

static_assert(sizeof(unknown090) == 0x04, "");

// Prefix of the .nvmh resource image. NvmshResObj::createNavi reads these offsets from the image, not from the
// _NvMhAllReadObj entries; the original type name is unknown.
struct unknown001 {
  u8 _00[0x08];
  unknown090 unknown08; // Inferred role: cell of the world grid; original member name unknown.
  u8 _0c[0x18 - 0x0c];
  f32 unknown18; // Inferred role: origin x of the mesh tree boxes; original member name unknown.
  f32 unknown1c; // Inferred role: origin y of the mesh tree boxes; original member name unknown.
  f32 unknown20; // Inferred role: origin z of the mesh tree boxes; original member name unknown.
  f32 unknown24; // Inferred role: scale applied to the 16-bit coordinates of the mesh tree nodes; original member name unknown.
  u32 unknown28; // Inferred role: header offset; original member name unknown.
  s32 unknown2c; // Inferred role: byte size of the bit table of the meshes of the resource; original member name unknown.
  u32 unknown30; // Inferred role: header offset; original member name unknown.
  u8 _34[0x40 - 0x34];
  u32 unknown40; // Inferred role: header offset; original member name unknown.
  u8 _44[0x48 - 0x44];
  u32 unknown48; // Inferred role: header offset; original member name unknown.
  u8 _4c[0x50 - 0x4c];
  u32 unknown50; // Inferred role: header offset; original member name unknown.
  u32 unknown54; // Inferred role: header offset; original member name unknown.
  u8 _58[0x5c - 0x58];
  f32 unknown5c; // Inferred role: origin x of the polygon vertices; original member name unknown.
  f32 unknown60; // Inferred role: origin y of the polygon vertices; original member name unknown.
  f32 unknown64; // Inferred role: origin z of the polygon vertices; original member name unknown.
  f32 unknown68; // Inferred role: scale of the polygon vertices; original member name unknown.
  u32 unknown6c; // Inferred role: header offset; original member name unknown.
  u32 unknown70; // Inferred role: unknown; original member name unknown.
  u32 unknown74; // Inferred role: header offset; original member name unknown.
};

static_assert(offsetof(unknown001, unknown08) == 0x08, "");
static_assert(offsetof(unknown001, unknown18) == 0x18, "");
static_assert(offsetof(unknown001, unknown1c) == 0x1c, "");
static_assert(offsetof(unknown001, unknown20) == 0x20, "");
static_assert(offsetof(unknown001, unknown28) == 0x28, "");
static_assert(offsetof(unknown001, unknown2c) == 0x2c, "");
static_assert(offsetof(unknown001, unknown24) == 0x24, "");
static_assert(offsetof(unknown001, unknown30) == 0x30, "");
static_assert(offsetof(unknown001, unknown40) == 0x40, "");
static_assert(offsetof(unknown001, unknown48) == 0x48, "");
static_assert(offsetof(unknown001, unknown50) == 0x50, "");
static_assert(offsetof(unknown001, unknown54) == 0x54, "");
static_assert(offsetof(unknown001, unknown5c) == 0x5c, "");
static_assert(offsetof(unknown001, unknown68) == 0x68, "");
static_assert(offsetof(unknown001, unknown6c) == 0x6c, "");
static_assert(offsetof(unknown001, unknown70) == 0x70, "");
static_assert(offsetof(unknown001, unknown74) == 0x74, "");
static_assert(sizeof(unknown001) == 0x78, "");

// Mesh of the mesh table of a resource, 8 bytes each. The flags (bit 5 marks a mesh with way points) and the way point
// list index are read by NvmshAcObjBase::isRootToWayPoint (0x71008ed114), the polygon by NvmshUtil::getPoliCenter. The
// original type name is unknown.
struct unknown030 {
  u8 unknown00; // Inferred role: number of polygon corners; original member name unknown.
  u8 unknown01; // Inferred role: flags; original member name unknown.
  u8 unknown02; // Inferred role: index into the way point lists; original member name unknown.
  u8 _03;
  u32 unknown04; // Inferred role: offset of the polygon data from the resource data start; original member name unknown.
};

static_assert(sizeof(unknown030) == 0x08, "");

// Way point list of a mesh: the number of entries and the index of the first one in the entry table. The original type
// name is unknown.
struct unknown031 {
  u16 unknown00; // Inferred role: number of entries; original member name unknown.
  u16 unknown02; // Inferred role: index of the first entry; original member name unknown.
};

static_assert(sizeof(unknown031) == 0x04, "");

// Way point entry of a mesh: bit 0 of the flag byte selects which connect cell of the connect element it refers to. The
// original type name is unknown.
struct unknown032 {
  u16 unknown00; // Inferred role: flags; original member name unknown.
  u16 unknown02; // Inferred role: index of the connect element; original member name unknown.
};

static_assert(sizeof(unknown032) == 0x04, "");

// Vertex of the polygon table of a resource, in units of unknown001::unknown68 from its origin. The original type name
// is unknown.
struct unknown033 {
  u16 unknown00; // Inferred role: x; original member name unknown.
  u16 unknown02; // Inferred role: y; original member name unknown.
  u16 unknown04; // Inferred role: z; original member name unknown.
};

static_assert(sizeof(unknown033) == 0x06, "");

// Inferred role: plane gradient of one triangle; original type name unknown. coliMeshPointRay (0x71008f3844) indexes the table at +0x28 with a halfword after the polygon's vertex
// indices and loads two floats at a stride of eight bytes. The two products use base.x - point.x and base.z - point.z, respectively.
struct unknown099 {
  f32 unknown00; // Inferred role: height coefficient for x; original member name unknown.
  f32 unknown04; // Inferred role: height coefficient for z; original member name unknown.
};

static_assert(sizeof(unknown099) == 0x08, "");

// Holds the pointers into one navigation mesh resource file.
class NvmshResObj {
public:
  NvmshResObj();
  ~NvmshResObj();
  void releaseNavi();
  void resetNavi();
  void createNavi(const u8 *data);

  u32 unknown00; // Inferred role: flags, bit 0 set once the resource is created; original member name unknown.
  u8 _04[4];
  const u8 *unknown08;         // Inferred role: resource data start; original member name unknown.
  const unknown001 *unknown10; // Inferred role: world header; original member name unknown.
  const unknown030 *unknown18; // Inferred role: mesh table; original member name unknown.
  const unknown033 *unknown20; // Inferred role: polygon vertex table; original member name unknown.
  const unknown099 *unknown28; // Inferred role: triangle gradients from the header offset at 0x54; original member name unknown.
  const u8 *unknown30;         // Inferred role: read from the header offset at 0x48; original member name unknown.
  const unknown031 *unknown38; // Inferred role: way point lists, read from the header offset at 0x6c; original member name unknown.
  const unknown032 *unknown40; // Inferred role: way point entries, read from the header offset at 0x74; original member name unknown.
  const u8 *unknown48;         // Inferred role: read from the header offset at 0x40; original member name unknown.
  const u8 *unknown50;         // Inferred role: read from the header offset at 0x50; original member name unknown.
};

static_assert(offsetof(NvmshResObj, unknown08) == 0x08, "");
static_assert(offsetof(NvmshResObj, unknown10) == 0x10, "");
static_assert(offsetof(NvmshResObj, unknown18) == 0x18, "");
static_assert(offsetof(NvmshResObj, unknown20) == 0x20, "");
static_assert(offsetof(NvmshResObj, unknown28) == 0x28, "");
static_assert(offsetof(NvmshResObj, unknown30) == 0x30, "");
static_assert(offsetof(NvmshResObj, unknown38) == 0x38, "");
static_assert(offsetof(NvmshResObj, unknown40) == 0x40, "");
static_assert(offsetof(NvmshResObj, unknown48) == 0x48, "");
static_assert(offsetof(NvmshResObj, unknown50) == 0x50, "");
static_assert(sizeof(NvmshResObj) == 0x58, "");

// Holds the state of one loaded navigation mesh resource: two embedded NvmshResObj blocks, the read entry and the
// allocated memory object. The constructor, createNavi, resetNavi and releaseNavi operate on both blocks.
class NvmshResData {
public:
  NvmshResData();
  // Inferred names; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a sibling build gives a symbol. User:
  // NvmshResMan::calcNaviObjUpdate (0x71008effa4). With the members read in place, one of the two or both, the address of the first block is shared by both arms (129 instructions, 100 differing).
  bool isCreated() const { return unknown10[0].unknown08 != nullptr; }
  const unknown001 *getHeader() const { return unknown10[0].unknown10; }
  ~NvmshResData();
  void createNavi();
  void resetNavi();
  void setReadData(const _NvMhAllReadObj *readData, int offset);
  void releaseCall();
  void update(NvmshResMemMan *memMan);
  void releaseNavi(NvmshResMemMan *memMan);

  u32 unknown00; // Inferred role: state flags; createNavi sets bit 0 and bit 4, releaseCall sets bit 2 and update
                 // clears bit 4; original member name unknown.
  s16 unknown04; // Inferred role: update counter; after a release request 4 updates release the resource, otherwise 16
                 // consecutive updates with bit 4 clear request it; original member name unknown.
  u8 _06[2];
  const _NvMhAllReadObj *m_readData; // Name from setReadData; original member name unknown.
  // An array: the constructor does not merge the zero of unknownc0 into the second block's memset, which it does with two members.
  NvmshResObj unknown10[2]; // Inferred role: the two data blocks; original member name unknown.
  int unknownc0;            // Inferred role: read data offset; original member name unknown.
  u8 _c4[4];
  NvmshResMemObj *unknownc8; // Inferred role: allocated memory object; original member name unknown.
};

static_assert(offsetof(NvmshResData, unknown04) == 0x04, "");
static_assert(offsetof(NvmshResData, m_readData) == 0x08, "");
static_assert(offsetof(NvmshResData, unknown10) == 0x10, "");
static_assert(offsetof(NvmshResData, unknownc0) == 0xc0, "");
static_assert(offsetof(NvmshResData, unknownc8) == 0xc8, "");
static_assert(sizeof(NvmshResData) == 0xd0, "");

} // namespace navi
