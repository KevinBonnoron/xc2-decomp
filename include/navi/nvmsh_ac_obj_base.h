#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "navi/nvmsh_ac_obj.h"
#include "types.h"

namespace navi {

class NvmshResMan;
struct _NaviTempColiResl;
struct _NvMhWayPointTree;

// Mesh id of a navigation mesh cell: the row index, then the cell's x and y in the 5x5 cache grid. The offsets come
// from getGblConectId (0x71008ea564), which takes it by value and reads bytes 2 and 3, and isRootToWayPoint
// (0x71008ed114).
struct _NaviStMeshId {
  u16 unknown00; // Inferred role: mesh index; stockWayPointMesh (0x71008e9720) also uses it as the connect table index. Original member name unknown.
  u8 unknown02;  // Inferred role: cache grid x; original member name unknown.
  u8 unknown03;  // Inferred role: cache grid y; original member name unknown.
};

static_assert(offsetof(_NaviStMeshId, unknown02) == 0x02, "");
static_assert(offsetof(_NaviStMeshId, unknown03) == 0x03, "");
static_assert(sizeof(_NaviStMeshId) == 0x04, "");

// Cell of the 5x5 cache grid of _NaviCalcResTbl; checkChacheRoot only null-checks it. Its members are visible in
// getGblConectId (0x71008ea564) and isRootToWayPoint (0x71008ed114); the original type name is unknown.
struct unknown002;

// Header of one navigation mesh layer, reached through _NaviCalcResTbl::unknown1b8 and through
// NvmshResMan::unknown16c8, which point to the same object: notResCall (0x71008ef780) stores that pointer into the
// unknown1b8 of both layers it owns. The box at 0x20 to 0x38 is read by NvmshAccUtil::isNaviMeshReadRange
// (0x71008f2138) and written by NvmshResMan::calcNaviInfoUpdate (0x71008efb00), which also reads the 0x44 scale, writes
// the 0x4c and 0x4e cells and reads unknown48; getGblConectId (0x71008ea564) reads the pointer at 0x00 and unknown48.
// The original type name is unknown.
struct unknown003 {
  u8 _00[0x20];
  f32 unknown20; // Inferred role: maximum x of the range; original member name unknown.
  u8 _24[4];
  f32 unknown28; // Inferred role: maximum z of the range; original member name unknown.
  u8 _2c[4];
  f32 unknown30; // Inferred role: minimum x of the range; original member name unknown.
  u8 _34[4];
  f32 unknown38; // Inferred role: minimum z of the range; original member name unknown.
  u8 _3c[0x44 - 0x3c];
  f32 unknown44; // Inferred role: scale applied to the position offsets by calcNaviInfoUpdate; original member name unknown.
  s32 unknown48; // Inferred role: packed grid origin, x in the low s16 and y in the high s16; original member name unknown.
  s16 unknown4c; // Inferred role: grid cell x written by calcNaviInfoUpdate; original member name unknown.
  s16 unknown4e; // Inferred role: grid cell y written by calcNaviInfoUpdate; original member name unknown.
};

static_assert(offsetof(unknown003, unknown20) == 0x20, "");
static_assert(offsetof(unknown003, unknown28) == 0x28, "");
static_assert(offsetof(unknown003, unknown30) == 0x30, "");
static_assert(offsetof(unknown003, unknown38) == 0x38, "");
static_assert(offsetof(unknown003, unknown44) == 0x44, "");
static_assert(offsetof(unknown003, unknown48) == 0x48, "");
static_assert(offsetof(unknown003, unknown4c) == 0x4c, "");
static_assert(offsetof(unknown003, unknown4e) == 0x4e, "");

// Element of _NaviCalcResTbl::unknown190.unknown10: two connect cells of 4 bytes. NvmshAcObjBase::stockWayPointMesh
// (0x71008e9720) compares the three fields of one cell with three different fields of a mesh id, unknown00 with
// _NaviStMeshId::unknown02, unknown01 with unknown03 and unknown02 with unknown00, which gives the layout of a cell
// (x, y, mesh index). NvmshAcObjBase::calcWayPointOptimization (0x71008ed5c8) compares all three fields of a cell with
// the one byte root[i].unknown02, so it gives them no role of their own.
struct unknown007 {
  u8 unknown00;  // Inferred role in stockWayPointMesh: cell x of the first cell; original member name unknown.
  u8 unknown01;  // Inferred role in stockWayPointMesh: cell y of the first cell; original member name unknown.
  u16 unknown02; // Inferred role in stockWayPointMesh: mesh index of the first cell; original member name unknown.
  u8 unknown04;  // Inferred role in stockWayPointMesh: cell x of the second cell; original member name unknown.
  u8 unknown05;  // Inferred role in stockWayPointMesh: cell y of the second cell; original member name unknown.
  u16 unknown06; // Inferred role in stockWayPointMesh: mesh index of the second cell; original member name unknown.
};

static_assert(sizeof(unknown007) == 0x08, "");

// Way point tables of one _NaviCalcResTbl layer. NvmshResMan::calcNaviInfoUpdate (0x71008efd94) fills the pointers
// from the offsets 0x04, 0x1c, 0x08 and 0x10 of the world header; NvmshUtilColi::unknown20 points at their start.
struct unknown006 {
  const u8 *unknown00;                         // Inferred role: world header base; original member name unknown.
  const u8 *unknown08;                         // Inferred role: way point entries of 0x1c bytes; original member name unknown.
  const unknown007 *unknown10;                 // Inferred role: connect cells; original member name unknown.
  const _NvMhWayPointTree *m_nvMhWayPointTree; // Inferred role: root way point tree. Named after the game type (decision 58).
  const u16 *unknown20;                        // Inferred role: way point indices; original member name unknown.
};

static_assert(offsetof(unknown006, unknown08) == 0x08, "");
static_assert(offsetof(unknown006, unknown10) == 0x10, "");
static_assert(offsetof(unknown006, m_nvMhWayPointTree) == 0x18, "");
static_assert(offsetof(unknown006, unknown20) == 0x20, "");
static_assert(sizeof(unknown006) == 0x28, "");

// Per-agent navigation calculation table. The 5x5 cell cache at 0x08 and the grid header at 0x1b8 are the members
// checkChacheRoot reads; calcNaviInfoUpdate (0x71008efd94) fills the way point tables at 0x190. The offsets at 0x140,
// 0x150, 0x158, 0x180 and 0x188 are visible in getGblConectId (0x71008ea564) and stay opaque here.
struct _NaviCalcResTbl {
  u8 _00[0x08];
  const unknown002 *unknown08[25]; // Inferred role: 5x5 grid cell cache; original member name unknown.
  u8 _d0[0x190 - 0xd0];
  unknown006 unknown190;        // Inferred role: way point tables; original member name unknown.
  const unknown003 *unknown1b8; // Inferred role: grid header; original member name unknown.
};

static_assert(offsetof(_NaviCalcResTbl, unknown08) == 0x08, "");
static_assert(offsetof(_NaviCalcResTbl, unknown190) == 0x190, "");
static_assert(offsetof(_NaviCalcResTbl, unknown1b8) == 0x1b8, "");
// The stride of the per-layer array in NvmshAccUtil::testNaviColiRange (0x71008f0c68) and NvmshResMan::calcNaviInfoUpdate.
static_assert(sizeof(_NaviCalcResTbl) == 0x1c0, "");

// Navigation mesh agent object implementation. The game's vtable is at 0x71011b74d0 and its constructor at 0x71008e906c
// initialises the fields below; the destructor slot of the vtable points at NvmshAcObj's.
class NvmshAcObjBase : public NvmshAcObj {
public:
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

  void workReset();
  void rootReset();
  void conectReset();
  void resetCache();
  void setRootListBuff(u8 *buffer, int size);
  void calcNextVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcRootMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res);
  void calcTargetVecLine(const mm::Vec3 &start, const mm::Vec3 &end);
  bool checkChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag);
  bool calcChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag);
  void calcWayPointOptimization(_NaviCalcResTbl *resTable);
  void createPosRootReadInfo(const _NaviCalcResTbl *resTable);

  u32 unknown14;                 // Inferred role: never written by the constructor; original member name unknown.
  NvmshAcObjBase *unknown18;     // Inferred role: previous object in the update list; original member name unknown.
  NvmshAcObjBase *unknown20;     // Inferred role: next object in the update list; original member name unknown.
  u32 unknown28;                 // Inferred role: state flags cleared by resetCache; original member name unknown.
  u32 unknown2c;                 // Inferred role: unknown; original member name unknown.
  u8 *unknown30;                 // Inferred role: root list buffer; original member name unknown.
  u32 unknown38;                 // Inferred role: root list buffer size; original member name unknown.
  u32 unknown3c;                 // Inferred role: unknown; original member name unknown.
  _NaviStMeshId *m_naviStMeshId; // Inferred role: root list of mesh ids, read by createPosRootReadInfo (0x71008ebd30). Named after the game type (decision 58).
  u8 *unknown48;                 // Inferred role: root list buffer; original member name unknown.
  u16 unknown50;                 // Inferred role: unknown; original member name unknown.
  u16 unknown52;                 // Inferred role: compared with unknown50 by calcNextVec; original member name unknown.
  u16 unknown54;                 // Inferred role: unknown; original member name unknown.
  u16 unknown56;                 // Inferred role: unknown; original member name unknown.
  u16 unknown58;                 // Inferred role: unknown; original member name unknown.
  s16 unknown5a;                 // Inferred role: index into the connect table; original member name unknown.
  u16 unknown5c;                 // Inferred role: unknown; original member name unknown.
  u8 unknown5e;                  // Inferred role: unknown; original member name unknown.
  u8 unknown5f;                  // Inferred role: unknown; original member name unknown.
  u8 unknown60;                  // Inferred role: unknown; original member name unknown.
  u8 unknown61;                  // Inferred role: unknown; original member name unknown.
  u8 unknown62;                  // Inferred role: unknown; original member name unknown.
  s8 m_meshNum;
  u8 unknown64; // Inferred role: set from setMeshNum's argument being positive; original member name unknown.
  u8 unknown65; // Inferred role: bit 0 requests a release; original member name unknown.
  u8 _66[0xb0 - 0x66];
  mm::Vec3 m_beginPos;
  // Two floats because setBeginHeight takes two values and the game stores them adjacently.
  f32 m_beginHeight[2];
  f32 m_beginRadius;
  f32 m_beginSeachRadius;
  u8 _d0[0xe0 - 0xd0];
  mm::Vec3 m_endPos;
  // Two floats because setEndHeight takes two values and the game stores them adjacently.
  f32 m_endHeight[2];
  f32 m_endRadius;
  f32 m_endSeachRadius;
  u8 _100[0x110 - 0x100];
  mm::Vec3 unknown110;
  mm::Vec3 unknown120;
  mm::Vec3 unknown130;
  u8 _140[0x150 - 0x140];
  mm::Vec3 m_moveVec;
  f32 m_moveSpd;
};

static_assert(offsetof(NvmshAcObjBase, unknown14) == 0x14, "");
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
static_assert(offsetof(NvmshAcObjBase, m_beginPos) == 0xb0, "");
static_assert(offsetof(NvmshAcObjBase, m_beginHeight) == 0xc0, "");
static_assert(offsetof(NvmshAcObjBase, m_beginRadius) == 0xc8, "");
static_assert(offsetof(NvmshAcObjBase, m_beginSeachRadius) == 0xcc, "");
static_assert(offsetof(NvmshAcObjBase, m_endPos) == 0xe0, "");
static_assert(offsetof(NvmshAcObjBase, m_endHeight) == 0xf0, "");
static_assert(offsetof(NvmshAcObjBase, m_endRadius) == 0xf8, "");
static_assert(offsetof(NvmshAcObjBase, m_endSeachRadius) == 0xfc, "");
static_assert(offsetof(NvmshAcObjBase, unknown110) == 0x110, "");
static_assert(offsetof(NvmshAcObjBase, unknown120) == 0x120, "");
static_assert(offsetof(NvmshAcObjBase, unknown130) == 0x130, "");
static_assert(offsetof(NvmshAcObjBase, m_moveVec) == 0x150, "");
static_assert(offsetof(NvmshAcObjBase, m_moveSpd) == 0x160, "");
static_assert(sizeof(NvmshAcObjBase) == 0x170, "");

// Both classes only override the destructor: their vtables (0x71011b7560 and 0x71011b75f0) hold the
// NvmshAcObjBase slots after it. The class names come from the game symbols, their role is unknown.
class NvmshAcObjBaseDef : public NvmshAcObjBase {
public:
  ~NvmshAcObjBaseDef();
  void release();
  bool update(bool &unknown, NvmshResMan *resMan, bool param3);
};

class NvmshAcObjBaseGbl : public NvmshAcObjBase {
public:
  ~NvmshAcObjBaseGbl();
  void release();
  bool update(bool &unknown, NvmshResMan *resMan, bool param3);
};

static_assert(sizeof(NvmshAcObjBaseDef) == 0x170, "");
static_assert(sizeof(NvmshAcObjBaseGbl) == 0x170, "");

} // namespace navi
