#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "navi/nvmsh_ac_obj.h"
#include "types.h"

namespace navi {

struct _NvMhAllWorldHead;
struct unknown035;
class NvmshColiResult;
class NvmshResMan;
class NvmshResObj;

// Mesh id as a connection search reads it: the cell is two bit-fields, since the game loads it with one ldrh and splits it with
// and #0xff and lsr #8 (0x71008f4db0). The bytes of _NaviStMeshId stay bytes: stockWayPointMesh stores its two cell bytes
// separately. The original type name is unknown.
struct unknown037 {
  u16 unknown00;     // Inferred role: mesh index; original member name unknown.
  u16 unknown02 : 8; // Inferred role: cache grid x; original member name unknown.
  u16 unknown03 : 8; // Inferred role: cache grid y; original member name unknown.
};

static_assert(sizeof(unknown037) == 0x04, "");

// Mesh id of a navigation mesh cell: the row index, then the cell's x and y in the 5x5 cache grid. The offsets come
// from getGblConectId (0x71008ea564), which takes it by value and reads bytes 2 and 3, and isRootToWayPoint
// (0x71008ed114).
struct _NaviStMeshId {
  union {
    struct {
      u16 unknown00; // Inferred role: mesh index; stockWayPointMesh (0x71008e9720) also uses it as the connect table index. Original member name unknown.
      u8 unknown02;  // Inferred role: cache grid x; original member name unknown.
      u8 unknown03;  // Inferred role: cache grid y; original member name unknown.
    };
    u32 unknown00_u32;        // Inferred role: whole id, compared by NvmshUtilColi::coliWayPoint; original member name unknown.
    unknown037 unknown00_037; // Inferred role: the id as the connection searches read it; original member name unknown.
  };
};

static_assert(offsetof(_NaviStMeshId, unknown02) == 0x02, "");
static_assert(offsetof(_NaviStMeshId, unknown03) == 0x03, "");
static_assert(sizeof(_NaviStMeshId) == 0x04, "");

// Pair of cell coordinates, x then y, as createPosRootReadInfo (0x71008ebd1c) stores them in NvmshAcObjBase::unknown66. The original type name is unknown.
struct unknown008 {
  u8 unknown00; // Inferred role: cell x; original member name unknown.
  u8 unknown01; // Inferred role: cell y; original member name unknown.
};

static_assert(sizeof(unknown008) == 0x02, "");

// Result of the two collision tests of seachNaviMesh (0x71008e914c): flags in bits 0 to 2, then the hit position, mesh id
// and cell of the begin point at 0x10, 0x30 and 0x38 and of the end point at 0x20, 0x34 and 0x3c. The original type name is
// unknown.
struct _NaviTempColiResl {
  u32 unknown00; // Inferred role: flags, bits 0, 1 and 2 are read by createColiParmsInfo (0x71008ebe98); original member name unknown.
  u8 _04[0x10 - 0x04];
  mm::Vec3 unknown10;      // Inferred role: begin hit position; original member name unknown.
  mm::Vec3 unknown20;      // Inferred role: end hit position; original member name unknown.
  _NaviStMeshId unknown30; // Inferred role: begin mesh id; original member name unknown.
  _NaviStMeshId unknown34; // Inferred role: end mesh id; original member name unknown.
  f32 unknown38;           // Inferred role: squared range of the begin hit; original member name unknown.
  f32 unknown3c;           // Inferred role: squared range of the end hit; original member name unknown.
};

static_assert(offsetof(_NaviTempColiResl, unknown10) == 0x10, "");
static_assert(offsetof(_NaviTempColiResl, unknown20) == 0x20, "");
static_assert(offsetof(_NaviTempColiResl, unknown30) == 0x30, "");
static_assert(offsetof(_NaviTempColiResl, unknown34) == 0x34, "");
static_assert(offsetof(_NaviTempColiResl, unknown38) == 0x38, "");
static_assert(sizeof(_NaviTempColiResl) == 0x40, "");

// Cells of the 5x5 cache grid of _NaviCalcResTbl are NvmshResObj: getGblConectId (0x71008ea564) reads the member at
// 0x48 of the one it selects.

// Grid origin of the read range, two halves of the word unknown003::unknown48.
struct unknown013 {
  s16 unknown00; // Inferred role: grid origin x; original member name unknown.
  s16 unknown02; // Inferred role: grid origin y; original member name unknown.
};

static_assert(sizeof(unknown013) == 0x04, "");

// Header of one navigation mesh layer, reached through _NaviCalcResTbl::unknown1b8 and through
// NvmshResMan::unknown16c8, which point to the same object: notResCall (0x71008ef780) stores that pointer into the
// unknown1b8 of both layers it owns. The box at 0x20 to 0x38 is read by NvmshAccUtil::isNaviMeshReadRange
// (0x71008f2138) and written by NvmshResMan::calcNaviInfoUpdate (0x71008efb00), which also reads the 0x44 scale, writes
// the 0x4c and 0x4e cells and reads unknown48; getGblConectId (0x71008ea564) reads the pointer at 0x00 and unknown48.
// The original type name is unknown.
struct unknown003 {
  const _NvMhAllWorldHead *unknown00; // Inferred role: world of the resource, stored by resInfoUpdate (0x71008ef86c); original member name unknown.
  u8 _08[0x10 - 0x08];
  mm::Vec3 unknown10; // Inferred role: position the layer was built for, stored by calcNaviInfoUpdate; original member name unknown.
  mm::Vec3 unknown20; // Inferred role: maximum corner of the range; original member name unknown.
  mm::Vec3 unknown30; // Inferred role: minimum corner of the range; original member name unknown.
  f32 unknown40;      // Inferred role: cell size of the world; original member name unknown.
  f32 unknown44;      // Inferred role: scale applied to the position offsets by calcNaviInfoUpdate, the inverse of unknown40; original member name unknown.
  // Inferred role: grid origin, x in the low s16 and y in the high s16. checkChacheRoot reads the packed word and
  // createPosRootReadInfo (0x71008ebd1c) reads each half; original member names unknown.
  union {
    s32 unknown48;
    unknown013 unknown48_s16;
  };
  // Inferred role: grid cell of the previous position, x in the low s16 and y in the high s16; calcNaviInfoUpdate
  // stores each half and reads the packed word; original member names unknown.
  union {
    s32 unknown4c;
    unknown013 unknown4c_s16;
  };
  // Cell window read by NvmshUtilSeach::isCheckInMesh (0x71008f7b48): x in [unknown54, unknown50), y in [unknown56,
  // unknown52). The original member names are unknown.
  s16 unknown50;
  s16 unknown52;
  s16 unknown54;
  s16 unknown56;
  u8 _58[0x60 - 0x58];
};

static_assert(offsetof(unknown003, unknown10) == 0x10, "");
static_assert(offsetof(unknown003, unknown20) == 0x20, "");
static_assert(offsetof(unknown003, unknown30) == 0x30, "");
static_assert(offsetof(unknown003, unknown40) == 0x40, "");
static_assert(offsetof(unknown003, unknown44) == 0x44, "");
static_assert(offsetof(unknown003, unknown48) == 0x48, "");
static_assert(offsetof(unknown003, unknown4c) == 0x4c, "");
static_assert(offsetof(unknown003, unknown50) == 0x50, "");
static_assert(offsetof(unknown003, unknown52) == 0x52, "");
static_assert(offsetof(unknown003, unknown54) == 0x54, "");
static_assert(offsetof(unknown003, unknown56) == 0x56, "");
static_assert(offsetof(unknown003, unknown00) == 0x00, "");
static_assert(sizeof(unknown003) == 0x60, "");

// Connect cell: NvmshAcObjBase::stockWayPointMesh (0x71008e9720) compares its three fields with three different fields
// of a mesh id, unknown00 with _NaviStMeshId::unknown02, unknown01 with unknown03 and unknown02 with unknown00, which
// gives the layout (x, y, mesh index). NvmshAcObjBase::calcWayPointOptimization (0x71008ed5c8) compares all three fields
// with the one byte root[i].unknown02, so it gives them no role of their own. The original type name is unknown.
struct unknown029 {
  u8 unknown00;  // Inferred role: cell x; original member name unknown.
  u8 unknown01;  // Inferred role: cell y; original member name unknown.
  u16 unknown02; // Inferred role: mesh index; original member name unknown.
};

static_assert(sizeof(unknown029) == 0x04, "");

// Element of _NaviCalcResTbl::unknown190.unknown10: two connect cells; isRootToWayPoint (0x71008ed114) selects one by
// bit 0 of a way point entry.
struct unknown007 {
  unknown029 unknown00[2];
};

static_assert(sizeof(unknown007) == 0x08, "");

// Node of the way point tree walked by NvmshUtilColi::treeWayPoint (0x71008f48b8): a box (minimum corner, then maximum
// corner), then the offset of its way point indices in unknown006::unknown20, their count and the count of child nodes;
// the children are entries of unknown006::m_nvMhWayPointTree, 0x1c bytes each. The original member names are unknown.
struct _NvMhWayPointTree {
  f32 unknown00; // Inferred role: minimum x of the box; original member name unknown.
  f32 unknown04; // Inferred role: minimum y of the box; original member name unknown.
  f32 unknown08; // Inferred role: minimum z of the box; original member name unknown.
  f32 unknown0c; // Inferred role: maximum x of the box; original member name unknown.
  f32 unknown10; // Inferred role: maximum y of the box; original member name unknown.
  f32 unknown14; // Inferred role: maximum z of the box; original member name unknown.
  u16 unknown18; // Inferred role: offset of the way point indices in unknown006::unknown20; original member name unknown.
  u8 unknown1a;  // Inferred role: number of way point indices; original member name unknown.
  u8 unknown1b;  // Inferred role: number of child nodes; original member name unknown.
};

static_assert(offsetof(_NvMhWayPointTree, unknown14) == 0x14, "");
static_assert(sizeof(_NvMhWayPointTree) == 0x1c, "");

// Node of the mesh tree walked by NvmshUtilColi::treePointRay (0x71008f2a60): a box of 16-bit coordinates scaled by
// unknown001::unknown24 (minimum corner, then maximum corner), the offset of its mesh indices, their count and the
// count of child nodes, which are 0x10-byte entries of NvmshResObj::unknown30. The original member names are unknown.
struct _NvMhMeshTree {
  s16 unknown00; // Inferred role: minimum x of the box; original member name unknown.
  s16 unknown02; // Inferred role: minimum y of the box; original member name unknown.
  s16 unknown04; // Inferred role: minimum z of the box; original member name unknown.
  s16 unknown06; // Inferred role: maximum x of the box; original member name unknown.
  s16 unknown08; // Inferred role: maximum y of the box; original member name unknown.
  s16 unknown0a; // Inferred role: maximum z of the box; original member name unknown.
  u16 unknown0c; // Inferred role: offset of the mesh indices; original member name unknown.
  u8 unknown0e;  // Inferred role: number of mesh indices; original member name unknown.
  u8 unknown0f;  // Inferred role: number of child nodes; original member name unknown.
};

static_assert(sizeof(_NvMhMeshTree) == 0x10, "");

// Way point entry of unknown006::unknown08, read by NvmshUtilColi::checkWayPoint (0x71008f4a0c): a flag word whose bits 0
// to 2 tell, per axis, which of the two points is the minimum, then the two end points of the segment. The original type
// name is unknown.
struct unknown016 {
  u16 unknown00; // Inferred role: bit n set when the first point holds the maximum of axis n; original member name unknown.
  u8 _02[2];
  mm::Vec3NA unknown04; // Inferred role: first point; original member name unknown.
  mm::Vec3NA unknown10; // Inferred role: second point; original member name unknown.
};

static_assert(sizeof(unknown016) == 0x1c, "");

// Entry of the connect mesh table _NaviCalcResTbl::unknown160, read by NvmshUtilConect::stockFastResult (0x71008f5e18)
// and calcConectAStar (0x71008f4d6c): the number of connections of a mesh, the index of its first one in
// _NaviCalcResTbl::unknown168 and an offset into _NaviCalcResTbl::unknown178. The original type name is unknown.
struct unknown017 {
  u8 unknown00; // Inferred role: cell x of the mesh; original member name unknown.
  u8 unknown01; // Inferred role: cell y of the mesh; original member name unknown.
  u8 unknown02; // Inferred role: number of connections; original member name unknown.
  u8 _03;
  u32 unknown04; // Inferred role: index of the first connection in _NaviCalcResTbl::unknown168; original member name unknown.
  u32 unknown08; // Inferred role: offset into _NaviCalcResTbl::unknown178; original member name unknown.
};

static_assert(offsetof(unknown017, unknown02) == 0x02, "");
static_assert(offsetof(unknown017, unknown04) == 0x04, "");
static_assert(offsetof(unknown017, unknown08) == 0x08, "");
static_assert(sizeof(unknown017) == 0x0c, "");

// Half of an unknown019: the game reads the second u16 of it as a mesh index. The original type name is unknown.
struct unknown018 {
  u16 unknown00; // Inferred role: unknown; original member name unknown.
  u16 unknown02; // Inferred role: target mesh index of a connection; original member name unknown.
};

static_assert(sizeof(unknown018) == 0x04, "");

// Element of _NaviCalcResTbl::unknown170: a connection word of _NaviCalcResTbl::unknown168 selects the element by its
// low 28 bits and the half by its bit 31. The original type name is unknown.
struct unknown019 {
  unknown018 unknown00[2]; // Inferred role: the two halves of a connection; original member name unknown.
};

static_assert(sizeof(unknown019) == 0x08, "");

// Way point tables of one _NaviCalcResTbl layer. NvmshResMan::calcNaviInfoUpdate (0x71008efd94) fills the pointers
// from the offsets 0x04, 0x1c, 0x08 and 0x10 of the world header; NvmshUtilColi::unknown20 points at their start.
struct unknown006 {
  const u8 *unknown00;                         // Inferred role: world header base; original member name unknown.
  const unknown016 *unknown08;                 // Inferred role: way point entries; original member name unknown.
  const unknown007 *unknown10;                 // Inferred role: connect cells; original member name unknown.
  const _NvMhWayPointTree *m_nvMhWayPointTree; // Inferred role: root way point tree. Named after the game type (decision 58).
  const u16 *unknown20;                        // Inferred role: way point indices; original member name unknown.
};

static_assert(offsetof(unknown006, unknown08) == 0x08, "");
static_assert(offsetof(unknown006, unknown10) == 0x10, "");
static_assert(offsetof(unknown006, m_nvMhWayPointTree) == 0x18, "");
static_assert(offsetof(unknown006, unknown20) == 0x20, "");
static_assert(sizeof(unknown006) == 0x28, "");

// Work area of one search, reached through NvmshColiResult::m_naviCalcResInfo, NvmshAStarResult::unknown28 and
// NvmshConectResult::unknown08, where NvmshAccUtil::checkNaviFindPos (0x71008f1ce8) puts an element of
// NvmshResMan::m_naviCalcResInfo. The collision tests read unknown18, the connection searches the members from unknown10;
// the NvmshResMan constructor (0x71008eeb90) carves the two entries and their work areas. The original type name is
// unknown.
struct _NaviCalcResInfo {
  NvmshResMan *unknown00; // Inferred role: owner; original member name unknown.
  s32 unknown08;          // Inferred role: byte size of unknown18; original member name unknown.
  s32 unknown0c;          // Inferred role: byte size of unknown20; original member name unknown.
  s32 unknown10;          // Inferred role: byte size of unknown28; original member name unknown.
  s32 unknown14;          // Inferred role: byte size of each frontier list; original member name unknown.
  u32 *unknown18;         // Inferred role: bit table of the meshes tested or visited; original member name unknown.
  u16 *unknown20;         // Inferred role: cost of each mesh, bit 15 marking the search that reached it; original member name unknown.
  u32 *unknown28;         // Inferred role: bit table of the connections of the current mesh still to expand; original member name unknown.
  unknown035 *unknown30;  // Inferred role: first frontier list; original member name unknown.
  unknown035 *unknown38;  // Inferred role: second frontier list; original member name unknown.
};

static_assert(offsetof(_NaviCalcResInfo, unknown18) == 0x18, "");
static_assert(offsetof(_NaviCalcResInfo, unknown20) == 0x20, "");
static_assert(sizeof(_NaviCalcResInfo) == 0x40, "");

struct unknown015;

// Per-agent navigation calculation table. The 5x5 cell cache at 0x08 and the grid header at 0x1b8 are the members
// checkChacheRoot reads; calcNaviInfoUpdate (0x71008efd94) fills the way point tables at 0x190. The offsets at 0x140,
// 0x150, 0x158, 0x180 and 0x188 are visible in getGblConectId (0x71008ea564) and stay opaque here; calcConectInfoUpdate
// (0x71008efe18) fills the connect tables at 0x13c to 0x188.
struct _NaviCalcResTbl {
  u32 unknown00; // Inferred role: bit n set once cell n of unknown08 is filled; original member name unknown.
  u8 _04[4];
  const NvmshResObj *unknown08[25]; // Inferred role: 5x5 grid cell cache; original member name unknown.
  u32 unknownd0[25];                // Inferred role: first bit of each cell in the visited bit table; original member name unknown.
  u32 unknown134;                   // Inferred role: bits of the visited bit table used by the filled cells; original member name unknown.
  u32 unknown138;                   // Inferred role: byte size of the visited bit table; original member name unknown.
  u32 unknown13c;                   // Inferred role: byte size of the connect bit table rounded up to 32; original member name unknown.
  const NvmshResObj *unknown140;    // Inferred role: first data block of the cell holding the previous position, tested by resourceNaviUpdate (0x71008f01e4) and stored by calcNaviObjUpdate
                                    // (0x71008effa4); original member name unknown.
  const unknown015 *unknown148;     // Inferred role: header of the connect resource; original member name unknown.
  const u16 *unknown150;            // Inferred role: connect table of u16 values; original member name unknown.
  const u16 *unknown158;            // Inferred role: connect table of u16 values; original member name unknown.
  const unknown017 *unknown160;     // Inferred role: connect table, one entry per mesh; original member name unknown.
  const u32 *unknown168;            // Inferred role: connect table, one word per connection; original member name unknown.
  const unknown019 *unknown170;     // Inferred role: connect table, two connection halves per element; original member name unknown.
  const u8 *unknown178;             // Inferred role: connect table; original member name unknown.
  const u16 *unknown180;            // Inferred role: optional connect table; original member name unknown.
  const u16 *unknown188;            // Inferred role: optional connect table; original member name unknown.
  unknown006 unknown190;            // Inferred role: way point tables; original member name unknown.
  const unknown003 *unknown1b8;     // Inferred role: grid header; original member name unknown.
};

static_assert(offsetof(_NaviCalcResTbl, unknown08) == 0x08, "");
static_assert(offsetof(_NaviCalcResTbl, unknown13c) == 0x13c, "");
static_assert(offsetof(_NaviCalcResTbl, unknown140) == 0x140, "");
static_assert(offsetof(_NaviCalcResTbl, unknown148) == 0x148, "");
static_assert(offsetof(_NaviCalcResTbl, unknown188) == 0x188, "");
static_assert(offsetof(_NaviCalcResTbl, unknown190) == 0x190, "");
static_assert(offsetof(_NaviCalcResTbl, unknown1b8) == 0x1b8, "");
// The stride of the per-layer array in NvmshAccUtil::testNaviColiRange (0x71008f0c68) and NvmshResMan::calcNaviInfoUpdate.
static_assert(sizeof(_NaviCalcResTbl) == 0x1c0, "");

// Inferred helper: the cached mesh resource of a cell given by its grid offsets, or unknown140 outside the 5x5 cache; original name unknown. The x test is a value of its own: the game's
// y-first compare and sign test in getGblConectId (0x71008ea564, 41 instructions) need it. Without it one instruction differs there; with separate sign tests there are 39 or 40.
static inline const NvmshResObj *unknown096(const _NaviCalcResTbl *resTable, int x, int y) {
  const NvmshResObj *cell = nullptr;
  const bool isInsideX = x <= 4 && (y | x) >= 0;
  if (y <= 4 && isInsideX) {
    cell = resTable->unknown08[y * 5 + x];
  }
  if (cell == nullptr) {
    cell = resTable->unknown140;
  }
  return cell;
}

// Search parameters of one end of the agent's path, begin then end: seachNaviMesh (0x71008e9260) indexes them with a
// stride of 0x30 from NvmshAcObjBase::unknowna0. The member names come from the accessors setBeginPos, setBeginHeight,
// setBeginRadius and setBeginSeachRadius and their End counterparts. The original type name is unknown.
struct unknown027 {
  _NaviStMeshId unknown00; // Inferred role: mesh id of the last collision result, stored by createColiParmsInfo; original member name unknown.
  u8 _04[0x10 - 0x04];
  mm::Vec3 m_pos;
  // Two floats because setBeginHeight takes two values and the game stores them adjacently.
  f32 m_height[2];
  f32 m_radius;
  f32 m_seachRadius;

  unknown027() {
    m_height[0] = 3.0f;
    m_height[1] = 20.0f;
    m_radius = 1.0f;
    m_seachRadius = 3.0f;
  }
};

static_assert(offsetof(unknown027, m_pos) == 0x10, "");
static_assert(offsetof(unknown027, m_height) == 0x20, "");
static_assert(offsetof(unknown027, m_radius) == 0x28, "");
static_assert(offsetof(unknown027, m_seachRadius) == 0x2c, "");
static_assert(sizeof(unknown027) == 0x30, "");

// Inferred role: links of an object in a TNaviListMan; original name unknown. A base class: the constructor of NvmshAcObjBase (0x71008e906c) clears the links apart from the members that follow them.
// The names of the members are their offsets in NvmshAcObjBase.
template <typename T> class unknown038 {
public:
  unknown038() : unknown18(nullptr), unknown20(nullptr) {}

  T *unknown18; // Inferred role: previous object in the list; original member name unknown.
  T *unknown20; // Inferred role: next object in the list; original member name unknown.
};

// Navigation mesh agent object implementation. The game's vtable is at 0x71011b74d0 and its constructor at 0x71008e906c
// initialises the fields below; the destructor slot of the vtable points at NvmshAcObj's.
struct NvmshAStarResult;

class NvmshAcObjBase : public NvmshAcObj, public unknown038<NvmshAcObjBase> {
public:
  // Inferred role: gives a route search its tables and the lists it fills; original name unknown.
  void unknown098(NvmshAStarResult &result, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info);
  // Inferred role: takes over the route a search found; original name unknown.
  void unknown092(const NvmshAStarResult &result);
  NvmshAcObjBase();
  const mm::Vec3 &getMoveVec() const override;
  void setBeginPos(const mm::Vec3 &position) override;
  void setEndPos(const mm::Vec3 &position) override;
  void setBeginRadius(f32 radius) override;
  void setEndRadius(f32 radius) override;
  void setBeginSeachRadius(f32 radius) override;
  void setEndSeachRadius(f32 radius) override;
  void setBeginHeight(f32 param1, f32 param2) override;
  void setEndHeight(f32 param1, f32 param2) override;
  void setMeshNum(int num) override;
  int getMeshNum() const override;
  void setMoveSpd(f32 speed) override;
  virtual void release() = 0;
  virtual bool update(bool &unknown, NvmshResMan *resMan, bool param3) = 0;

  void workReset();
  void rootReset();
  void conectReset();
  void resetCache();
  void setRootListBuff(u8 *buffer, int size);
  void calcNextVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcRootMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcCenterMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcWayPointMeshVec(const _NaviCalcResTbl *resTable);
  void calcAdjMeshVec(const _NaviCalcResTbl *resTable, const mm::Vec3 &position, const _NaviStMeshId &meshId);
  void calcNextMeshVec(const _NaviCalcResTbl *resTable, const mm::Vec3 &position, const _NaviStMeshId &meshId);
  void setMoveVec(const mm::Vec3 &vector);
  void calcTargetVecLine(const mm::Vec3 &start, const mm::Vec3 &end);
  void calcTargetVecColi(const mm::Vec3 &start, const mm::Vec3 &end);
  void calcTargetVecColiAddPos(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Vec3 &addPos);
  bool checkChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag);
  bool checkChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag);
  bool checkChacheRoot(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  bool calcChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag);
  void calcWayPointOptimization(_NaviCalcResTbl *resTable);
  void createPosRootReadInfo(const _NaviCalcResTbl *resTable);
  bool checkPosRootReadInfo(const _NaviCalcResTbl *resTable) const;
  void createColiParmsInfo(const _NaviTempColiResl &res);
  void calcMoveVecRay(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res);
  int seachNaviMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info);
  bool seachNaviMesh(NvmshColiResult &result, int index);
  bool seachNaviMesh(NvmshColiResult &result, const _NaviStMeshId &meshId, bool flag, const mm::Vec3 &position, f32 height1, f32 height2, f32 radius, f32 seachRadius);
  int seachWideAreaNaviMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info);
  bool seachWideAreaNaviMesh(NvmshColiResult &result, int index);
  bool stockWayPointMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable);
  int findPosRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res);
  bool isRootToWayPoint(const _NaviCalcResTbl *resTable, const _NaviStMeshId &first, const _NaviStMeshId &second);
  bool checkConectRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res, bool param4, bool param5);
  bool checkConectChacheRoot(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcRootOptimization(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res, bool flag);
  int findConectPosRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res, bool param4);
  bool calcConectOptimization(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res);
  static int getGblConectId(const _NaviCalcResTbl *resTable, _NaviStMeshId id, bool flag, bool seam);

  u32 unknown28;                 // Inferred role: state flags cleared by resetCache; original member name unknown.
  u32 unknown2c;                 // Inferred role: unknown; original member name unknown.
  u8 *unknown30;                 // Inferred role: root list buffer; original member name unknown.
  s32 unknown38;                 // Inferred role: root list buffer size; original member name unknown.
  u32 unknown3c;                 // Inferred role: unknown; original member name unknown.
  _NaviStMeshId *m_naviStMeshId; // Inferred role: root list of mesh ids, read by createPosRootReadInfo (0x71008ebd30). Named after the game type (decision 58).
  u8 *unknown48;                 // Inferred role: root list buffer; original member name unknown.
  s16 unknown50;                 // Inferred role: end of the root list; original member name unknown.
  s16 unknown52;                 // Inferred role: current index in the root list, compared with unknown50 by calcNextVec; original member name unknown.
  u16 unknown54;                 // Inferred role: unknown; original member name unknown.
  s16 unknown56;                 // Inferred role: unknown; original member name unknown.
  s16 unknown58;                 // Inferred role: unknown; original member name unknown.
  s16 unknown5a;                 // Inferred role: index into the connect table; original member name unknown.
  u16 unknown5c;                 // Inferred role: unknown; original member name unknown.
  u8 unknown5e;                  // Inferred role: unknown; original member name unknown.
  u8 unknown5f;                  // Inferred role: unknown; original member name unknown.
  u8 unknown60;                  // Inferred role: unknown; original member name unknown.
  u8 unknown61;                  // Inferred role: unknown; original member name unknown.
  u8 unknown62;                  // Inferred role: unknown; original member name unknown.
  s8 m_meshNum;
  u8 unknown64;             // Inferred role: set from setMeshNum's argument being positive; original member name unknown.
  u8 unknown65;             // Inferred role: bit 0 requests a release; original member name unknown.
  unknown008 unknown66[25]; // Inferred role: cells read by the current root list, built by createPosRootReadInfo (0x71008ebd1c); original member name unknown.
  u8 _98[0xa0 - 0x98];
  unknown027 unknowna0[2];  // Inferred role: begin and end search parameters; original member name unknown.
  _NaviStMeshId unknown100; // Inferred role: begin mesh id when the agent was found stopped, stored by calcColiState; original member name unknown.
  u8 _104[0x110 - 0x104];
  mm::Vec3 unknown110;
  mm::Vec3 unknown120;
  mm::Vec3 unknown130;
  f32 unknown140; // Inferred role: x of the direction to the begin hit of a stopped agent; original member name unknown.
  f32 unknown144; // Inferred role: z of that direction; original member name unknown.
  u8 _148[0x150 - 0x148];
  mm::Vec3 m_moveVec;
  f32 m_moveSpd;
};

static_assert(offsetof(NvmshAcObjBase, unknown18) == 0x18, "");
static_assert(offsetof(NvmshAcObjBase, unknown20) == 0x20, "");
static_assert(offsetof(NvmshAcObjBase, unknown28) == 0x28, "");
static_assert(offsetof(NvmshAcObjBase, unknown2c) == 0x2c, "");
static_assert(offsetof(NvmshAcObjBase, unknown30) == 0x30, "");
static_assert(offsetof(NvmshAcObjBase, unknown38) == 0x38, "");
static_assert(offsetof(NvmshAcObjBase, unknown3c) == 0x3c, "");
static_assert(offsetof(NvmshAcObjBase, m_naviStMeshId) == 0x40, "");
static_assert(offsetof(NvmshAcObjBase, unknown48) == 0x48, "");
static_assert(offsetof(NvmshAcObjBase, unknown50) == 0x50, "");
static_assert(offsetof(NvmshAcObjBase, unknown52) == 0x52, "");
static_assert(offsetof(NvmshAcObjBase, unknown54) == 0x54, "");
static_assert(offsetof(NvmshAcObjBase, unknown56) == 0x56, "");
static_assert(offsetof(NvmshAcObjBase, unknown58) == 0x58, "");
static_assert(offsetof(NvmshAcObjBase, unknown5a) == 0x5a, "");
static_assert(offsetof(NvmshAcObjBase, unknown5c) == 0x5c, "");
static_assert(offsetof(NvmshAcObjBase, unknown5e) == 0x5e, "");
static_assert(offsetof(NvmshAcObjBase, unknown5f) == 0x5f, "");
static_assert(offsetof(NvmshAcObjBase, unknown60) == 0x60, "");
static_assert(offsetof(NvmshAcObjBase, unknown61) == 0x61, "");
static_assert(offsetof(NvmshAcObjBase, unknown62) == 0x62, "");
static_assert(offsetof(NvmshAcObjBase, m_meshNum) == 0x63, "");
static_assert(offsetof(NvmshAcObjBase, unknown64) == 0x64, "");
static_assert(offsetof(NvmshAcObjBase, unknown65) == 0x65, "");
static_assert(offsetof(NvmshAcObjBase, unknown66) == 0x66, "");
static_assert(offsetof(NvmshAcObjBase, unknowna0) == 0xa0, "");
static_assert(offsetof(NvmshAcObjBase, unknown110) == 0x110, "");
static_assert(offsetof(NvmshAcObjBase, unknown120) == 0x120, "");
static_assert(offsetof(NvmshAcObjBase, unknown130) == 0x130, "");
static_assert(offsetof(NvmshAcObjBase, m_moveVec) == 0x150, "");
static_assert(offsetof(NvmshAcObjBase, m_moveSpd) == 0x160, "");
static_assert(sizeof(NvmshAcObjBase) == 0x170, "");

// The vtables of the three classes (0x71011b74d0, 0x71011b7560 and 0x71011b75f0) end with the release and update slots,
// which NvmshAcObjBase leaves pure and the two derived classes define. The class names come from the game symbols,
// their role is unknown.
class NvmshAcObjBaseDef : public NvmshAcObjBase {
public:
  NvmshAcObjBaseDef();
  ~NvmshAcObjBaseDef();
  void release() override;
  bool update(bool &unknown, NvmshResMan *resMan, bool param3) override;
  void stateUpdate();
  void calcColiState(bool &unknown1, bool &unknown2, const _NaviTempColiResl &res);
};

class NvmshAcObjBaseGbl : public NvmshAcObjBase {
public:
  NvmshAcObjBaseGbl();
  ~NvmshAcObjBaseGbl();
  void release() override;
  bool update(bool &unknown, NvmshResMan *resMan, bool param3) override;
  bool coliTest(mm::Vec3 &position, NvmshResMan *resMan, const mm::Vec3 &beginPos, const mm::Vec3 &endPos);
};

static_assert(sizeof(NvmshAcObjBaseDef) == 0x170, "");
static_assert(sizeof(NvmshAcObjBaseGbl) == 0x170, "");

} // namespace navi
