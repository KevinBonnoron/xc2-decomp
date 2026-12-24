#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "types.h"

namespace navi {

class NvmshResObj;
struct unknown001;

// Adjacency entry of a navigation mesh; only the field read by NvmshUtil is known.
struct _NvMhMeshAdjacency {
  u16 unknown00; // Inferred role: unknown; original member name unknown.
  u16 unknown02; // Inferred role: direction in bits 4-5; original member name unknown.
};

// Navigation mesh geometry helpers.
class NvmshUtil {
public:
  static void getPoliCenter(mm::Vec3 &result, const NvmshResObj *obj, int index);
  static void getPosCenterToLine(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio);
  static void getPosCenterToXZLine(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio);
  static void getPosCenterToXZLineLength(mm::Vec3 &result, const mm::Vec3 &position, const mm::Vec3 &begin, const mm::Vec3 &end, f32 length);
  static void getConectDirXY(int &x, int &y, const _NvMhMeshAdjacency *adjacency);
  static int getConectPriIdx(int x, int y, int z, const u8 *table);
  static bool getLineToLine(mm::Vec3 &result, const mm::Vec3 &begin1, const mm::Vec3 &end1, const mm::Vec3 &begin2, const mm::Vec3 &end2);
  static bool getSubLineToLine(mm::Vec3 &result, const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end);
  static bool getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end);
  static bool getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio);

  static const int NAVI_UTIL_OFFX[4];
  static const int NAVI_UTIL_OFFY[4];
};

// Result of an A* search; the fields are only known through the code that reads them.
struct NvmshAStarResult {
  mm::Vec3 unknown00;          // Inferred role: begin position, copied by NvmshAcObjBase::findPosRoot; original member name unknown.
  mm::Vec3 unknown10;          // Inferred role: end position, copied by NvmshAcObjBase::findPosRoot; original member name unknown.
  _NaviCalcResTbl *unknown20;  // Inferred role: calculation table searched; original member name unknown.
  _NaviCalcResInfo *unknown28; // Inferred role: calculation info of the search; original member name unknown.
  _NaviStMeshId *unknown30;    // Inferred role: root list the search fills; original member name unknown.
  u32 unknown38;               // Inferred role: number of results stored by NvmshUtilSeach::stockResult; original member name unknown.
  u32 unknown3c;               // Inferred role: capacity of the root list; original member name unknown.
  unknown008 *unknown40;       // Inferred role: cells of the grid reached by the search; original member name unknown.
  s32 unknown48;               // Inferred role: number of cells stored in unknown40, cleared by NvmshUtilSeach::seachAStar; original member name unknown.
  _NaviStMeshId unknown4c;     // Inferred role: begin mesh id; original member name unknown.
  _NaviStMeshId unknown50;     // Inferred role: end mesh id; original member name unknown.
};

static_assert(offsetof(NvmshAStarResult, unknown20) == 0x20, "");
static_assert(offsetof(NvmshAStarResult, unknown30) == 0x30, "");
static_assert(offsetof(NvmshAStarResult, unknown38) == 0x38, "");
static_assert(offsetof(NvmshAStarResult, unknown3c) == 0x3c, "");
static_assert(offsetof(NvmshAStarResult, unknown40) == 0x40, "");
static_assert(offsetof(NvmshAStarResult, unknown48) == 0x48, "");
static_assert(offsetof(NvmshAStarResult, unknown4c) == 0x4c, "");
static_assert(offsetof(NvmshAStarResult, unknown50) == 0x50, "");
static_assert(sizeof(NvmshAStarResult) == 0x60, "");

// Frontier entry of a connection search; the original type name is unknown.
struct unknown035 {
  u16 unknown00; // Inferred role: mesh index; original member name unknown.
  s16 unknown02; // Inferred role: connection the mesh was entered by, -1 for the two ends; original member name unknown.
};

static_assert(sizeof(unknown035) == 0x04, "");

// Work area of an NvmshUtilConect search, reached through NvmshConectResult::unknown08. The original type name is unknown.
struct unknown020 {
  u8 _00[0x10];
  s32 unknown10; // Inferred role: byte size of unknown28; original member name unknown.
  u8 _14[4];
  u32 *unknown18;        // Inferred role: bit table of the visited meshes; original member name unknown.
  u16 *unknown20;        // Inferred role: cost of each mesh, bit 15 marking the search that reached it; original member name unknown.
  u32 *unknown28;        // Inferred role: bit table of the connections of the current mesh still to expand; original member name unknown.
  unknown035 *unknown30; // Inferred role: first frontier list; original member name unknown.
  unknown035 *unknown38; // Inferred role: second frontier list; original member name unknown.
};

static_assert(offsetof(unknown020, unknown18) == 0x18, "");
static_assert(offsetof(unknown020, unknown20) == 0x20, "");

// Mesh id as a connection search reads it: the cell is two bit-fields, since the game loads it with one ldrh and splits it with
// and #0xff and lsr #8 (0x71008f4db0). _NaviStMeshId itself cannot have bit-fields: stockWayPointMesh stores its two cell bytes
// separately. The original type name is unknown.
struct unknown037 {
  u16 unknown00;     // Inferred role: mesh index; original member name unknown.
  u16 unknown02 : 8; // Inferred role: cache grid x; original member name unknown.
  u16 unknown03 : 8; // Inferred role: cache grid y; original member name unknown.
};

static_assert(sizeof(unknown037) == 0x04, "");

// Result of a connection search.
class NvmshConectResult {
public:
  const _NaviCalcResTbl *unknown00; // Inferred role: calculation table searched; original member name unknown.
  unknown020 *unknown08;            // Inferred role: work area; original member name unknown.
  u8 *unknown10;                    // Inferred role: route buffer, filled from its end; original member name unknown.
  s32 unknown18;                    // Inferred role: byte size of unknown10; original member name unknown.
  s32 unknown1c;                    // Inferred role: number of meshes of the route; original member name unknown.
  u8 _20[4];
  unknown037 unknown24; // Inferred role: begin mesh id; original member name unknown.
  unknown037 unknown28; // Inferred role: end mesh id; original member name unknown.
};

static_assert(offsetof(NvmshConectResult, unknown24) == 0x24, "");

static_assert(offsetof(NvmshConectResult, unknown08) == 0x08, "");

// Runs the connection A* searches over the navigation mesh.
class NvmshUtilConect {
public:
  NvmshUtilConect();
  bool seachConectAStar(NvmshConectResult *result, bool unknown);
  bool seachSeamConectAStar(NvmshConectResult *result, bool unknown);
  bool calcConectAStar();
  bool calcSeamAStar();
  void calcPriTblMeshAStar(u8 *table, int mesh);
  void stockResult(int mesh, const u8 *table, int param3, int param4);
  int stockFastResult(u16 *route, int mesh, int count);
  int stockEndResult(u16 *route, int mesh, int count);

  NvmshConectResult *unknown00; // Inferred role: search result; original member name unknown.
  bool unknown08;               // Inferred role: search parameter; original member name unknown.
  bool unknown09;               // Inferred role: cleared by the constructor; original member name unknown.
};

static_assert(offsetof(NvmshUtilConect, unknown00) == 0x00, "");
static_assert(offsetof(NvmshUtilConect, unknown08) == 0x08, "");
static_assert(offsetof(NvmshUtilConect, unknown09) == 0x09, "");
static_assert(sizeof(NvmshUtilConect) == 0x10, "");

// Mesh id of the A* search; only the first word is known from NvmshUtilSeach::stockFastGoalResult (0x71008f6ee8), which
// copies the whole 12 bytes as a unit.
struct _NaviClcMeshId {
  s32 unknown00; // Inferred role: mesh id compared by the goal tables; original member name unknown.
  u16 unknown04; // Inferred role: mesh index; original member name unknown.
  u16 unknown06; // Inferred role: cache grid cell of the mesh; original member name unknown.
  u8 unknown08;  // Inferred role: cache grid x; original member name unknown.
  u8 unknown09;  // Inferred role: cache grid y; original member name unknown.
  u16 unknown0a; // Inferred role: connection the mesh was entered by; original member name unknown.
};

static_assert(sizeof(_NaviClcMeshId) == 0x0c, "");

// Pair of mesh ids of one goal entry of NvmshUtilSeach; the original type name is unknown.
struct unknown014 {
  _NaviClcMeshId unknown00; // Inferred role: first mesh id; original member name unknown.
  _NaviClcMeshId unknown0c; // Inferred role: second mesh id; original member name unknown.
};

static_assert(sizeof(unknown014) == 0x18, "");

// Runs the mesh A* search.
class NvmshUtilSeach {
public:
  NvmshUtilSeach();
  bool seachAStar(NvmshAStarResult *result);
  bool calcAStar();
  bool stockResult(const _NaviClcMeshId *param1, const _NaviClcMeshId *param2);
  int stockFastResult(u32 *mask, const _NaviClcMeshId *start);
  int stockEndResult(u32 *mask, const _NaviClcMeshId *start, int index);
  void stockGridTbl(const u32 *unknown);
  bool stockFastGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id);
  bool stockEndGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id);
  static bool isCheckInMesh(const _NaviCalcResTbl *resTable, const _NaviStMeshId &meshId);

  NvmshAStarResult *unknown00; // Inferred role: search result; original member name unknown.
  u8 unknown08;                // Inferred role: set by findPosRoot from state bit 17; original member name unknown.
  u8 unknown09;                // Inferred role: set by findPosRoot from state bit 18; original member name unknown.
  u8 _0a[0x10 - 0x0a];
  const _NaviCalcResTbl *unknown10; // Inferred role: calculation table searched; original member name unknown.
  _NaviCalcResInfo *unknown18;      // Inferred role: calculation info of the search; original member name unknown.
  const unknown003 *unknown20;      // Inferred role: grid header whose origin the stored cells are relative to; original member name unknown.
  u32 *unknown28;                   // Inferred role: bit table of the meshes reached; original member name unknown.
  u16 *unknown30;                   // Inferred role: cost of each mesh, bit 15 marking the end that reached it; original member name unknown.
  s32 unknown38;                    // Inferred role: clamped to 4 by the two goal stores; original member name unknown.
  unknown014 unknown3c[10];         // Inferred role: goal entries; original member name unknown.
  s32 unknown12c;                   // Inferred role: number of goal entries; original member name unknown.
};

static_assert(offsetof(NvmshUtilSeach, unknown00) == 0x00, "");
static_assert(offsetof(NvmshUtilSeach, unknown08) == 0x08, "");
static_assert(offsetof(NvmshUtilSeach, unknown20) == 0x20, "");
static_assert(offsetof(NvmshUtilSeach, unknown38) == 0x38, "");
static_assert(offsetof(NvmshUtilSeach, unknown3c) == 0x3c, "");
static_assert(offsetof(NvmshUtilSeach, unknown12c) == 0x12c, "");

// Collision result passed to the NvmshUtilColi tests. Only the members read by NvmshUtilColi::coliWayPoint
// (0x71008f2c58) are known; the layout comes from that function and from NvmshUtilColi::testPointRadius
// (0x71008f0d1c), which stores the argument at NvmshUtilColi::unknown08.
class NvmshColiResult {
public:
  // Inferred role: sets the tested position and the range around it; original name unknown.
  void unknown001(const mm::Vec3 &position, f32 height1, f32 height2, f32 radius, f32 seachRadius);
  // Inferred role: clears the best hit and recomputes the squared ranges; original name unknown.
  void unknown002();
  // Inferred role: sets a tested point with no range around it; original name unknown.
  void unknown003(const mm::Vec3 &position, f32 height1, f32 height2);

  mm::Vec3 unknown00;      // Inferred role: position expanded and shrunk by the radius in coliWayPoint; original member name unknown.
  mm::Vec3 unknown10;      // Inferred role: point tested by testPointRay; original member name unknown.
  mm::Vec3 unknown20;      // Inferred role: hit position copied by NvmshAcObjBase::seachNaviMesh; original member name unknown.
  mm::Vec3 unknown30;      // Inferred role: upper corner of the tested box; original member name unknown.
  mm::Vec3 unknown40;      // Inferred role: lower corner of the tested box; original member name unknown.
  mm::Vec3 unknown50;      // Inferred role: upper corner of the search box; original member name unknown.
  mm::Vec3 unknown60;      // Inferred role: lower corner of the search box; original member name unknown.
  _NaviStMeshId unknown70; // Inferred role: mesh id compared with NvmshUtilColi::unknown3c; original member name unknown.
  f32 unknown74;           // Inferred role: height of the tested position; original member name unknown.
  f32 unknown78;           // Inferred role: largest height difference accepted above; original member name unknown.
  f32 unknown7c;           // Inferred role: largest height difference accepted below, negated; original member name unknown.
  f32 unknown80;           // Inferred role: larger of the two heights; original member name unknown.
  f32 unknown84;           // Inferred role: best distance so far; original member name unknown.
  f32 unknown88;           // Inferred role: radius; original member name unknown.
  f32 unknown8c;           // Inferred role: squared range in the xz plane, copied by NvmshAcObjBase::seachNaviMesh; original member name unknown.
  f32 unknown90;           // Inferred role: search radius; original member name unknown.
  f32 unknown94;           // Inferred role: squared distance of the nearest edge so far; original member name unknown.
  u32 unknown98;           // Inferred role: edge the hit position lies on; original member name unknown.
  u8 unknown9c;            // Inferred role: hit flag, bit 0 of the flags of seachNaviMesh; original member name unknown.
  u8 unknown9d;            // Inferred role: bit 2 of the flags of seachNaviMesh; original member name unknown.
  u8 _9e[0xa0 - 0x9e];
  const _NaviCalcResTbl *m_naviCalcResTbl; // Inferred role: per-layer navigation calculation table. Named after the game type (decision 58).
  _NaviCalcResInfo *m_naviCalcResInfo;     // Inferred role: calculation info of the search. Named after the game type (decision 58).
};

static_assert(offsetof(NvmshColiResult, unknown20) == 0x20, "");
static_assert(offsetof(NvmshColiResult, unknown70) == 0x70, "");
static_assert(offsetof(NvmshColiResult, unknown8c) == 0x8c, "");
static_assert(offsetof(NvmshColiResult, unknown9c) == 0x9c, "");
static_assert(offsetof(NvmshColiResult, m_naviCalcResTbl) == 0xa0, "");
static_assert(offsetof(NvmshColiResult, m_naviCalcResInfo) == 0xa8, "");
// NvmshAccUtil::testNaviColiRange (0x71008f0b78) keeps one at sp+0x90 in a 0x160 frame whose saved registers start at
// sp+0x140, so the result is 0xb0 bytes and 16-byte aligned.
static_assert(sizeof(NvmshColiResult) == 0xb0, "");

inline void NvmshColiResult::unknown002() {
  unknown9c = unknown88 != 0.0f;
  unknown98 = 0;
  unknown84 = unknown80;
  unknown8c = unknown88 * unknown88;
  unknown94 = unknown90 * unknown90;
  unknown9d = 0;
}

inline void NvmshColiResult::unknown001(const mm::Vec3 &position, f32 height1, f32 height2, f32 radius, f32 seachRadius) {
  unknown88 = radius;
  unknown78 = height1;
  unknown90 = seachRadius;
  unknown8c = radius * radius;
  unknown94 = seachRadius * seachRadius;
  unknown7c = -height2;
  unknown00 = position;
  unknown10 = position;
  unknown74 = position.y;
  unknown10.y += height1;
  unknown30 = unknown10;
  unknown40 = position;
  unknown40.y -= height2;
  unknown50 = unknown10;
  unknown60 = unknown40;
  unknown30 += mm::Vec3(radius, 0.0f, radius);
  unknown40 -= mm::Vec3(radius, 0.0f, radius);
  unknown50 += mm::Vec3(seachRadius, 0.0f, seachRadius);
  unknown60 -= mm::Vec3(seachRadius, 0.0f, seachRadius);
  unknown80 = height1 > height2 ? height1 : height2;
  unknown002();
}

// unknown90 is left unwritten: the unknown002 call reads it for unknown94, and NvmshAccUtil::testNaviRandRange
// (0x71008f208c) and testNaviStraightLine (0x71008f1584) load it with no store anywhere (decision 62). Writing it here
// removes that load.
inline void NvmshColiResult::unknown003(const mm::Vec3 &position, f32 height1, f32 height2) {
  unknown88 = 0.0f;
  unknown98 = 0;
  unknown9c = 0;
  unknown9d = 0;
  unknown78 = height1;
  unknown7c = -height2;
  unknown00 = position;
  unknown10 = position;
  unknown74 = position.y;
  unknown10.y += height1;
  unknown30 = unknown10;
  unknown40 = position;
  unknown40.y -= height2;
  unknown80 = height1 > height2 ? height1 : height2;
  unknown002();
}

// Collision tests against the navigation mesh.
class NvmshUtilColi {
public:
  NvmshUtilColi();
  void setAttr(bool enable, u32 attr);
  bool testPointRay(NvmshColiResult *result);
  bool testPointRadius(NvmshColiResult *result);
  bool testMeshVectorRay(const _NaviCalcResTbl *resTable, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, const mm::Vec3 &beginPos, const mm::Vec3 &endPos);
  bool coliWayPoint(bool flag);
  bool treeWayPoint(const _NvMhWayPointTree *tree);
  bool checkWayPoint(int index);
  void setupGrpInfo();
  bool testOldMeshPointRay(NvmshColiResult *result, const _NaviStMeshId *meshId, bool flag);
  bool testWideAreaOldMeshPointRay(NvmshColiResult *result, const _NaviStMeshId *meshId);
  bool treePointRay(const _NvMhMeshTree *tree);
  bool coliMeshPointRay(int index);
  bool treeRadiusRay(const _NvMhMeshTree *tree);
  bool treeRangeRay(const _NvMhMeshTree *tree);
  bool coliMeshRangeAddRay(int index);
  bool coliMeshRangeRay(int index);

  u32 *unknown00;                     // Inferred role: bit table of the meshes already tested; original member name unknown.
  NvmshColiResult *m_nvmshColiResult; // Inferred role: result of the collision tests. Named after the game type (decision 58).
  const NvmshResObj *unknown10;       // Inferred role: mesh resource of the result's cell; original member name unknown.
  const unknown001 *unknown18;        // Inferred role: header of that resource; original member name unknown.
  const unknown006 *unknown20;        // Inferred role: way point tables of the result's calculation table; original member name unknown.
  const u8 *unknown28;                // Inferred role: copy of NvmshResObj::unknown48 made by setupGrpInfo; original member name unknown.
  const u16 *unknown30;               // Inferred role: connect table of the result's cell, chosen by setupGrpInfo; original member name unknown.
  _NaviStMeshId unknown38;            // Inferred role: mesh id of the previous result, its cell is compared with the one read by the tests; original member name unknown.
  _NaviStMeshId unknown3c;            // Inferred role: compared with the result's mesh id; original member name unknown.
  mm::Vec3 unknown40;                 // Inferred role: corner of the way point box; original member name unknown.
  mm::Vec3 unknown50;                 // Inferred role: opposite corner of the way point box; original member name unknown.
  mm::Vec3 unknown60;                 // Inferred role: direction an edge normal has to point along; original member name unknown.
  f32 unknown70;                      // Inferred role: 3.0f; original member name unknown.
  f32 unknown74;                      // Inferred role: unknown70 squared; original member name unknown.
  int unknown78;                      // Inferred role: -1; original member name unknown.
  s16 unknown7c;                      // Inferred role: -1; original member name unknown.
  u8 _7e[2];
  u32 m_attr;    // Name from setAttr; original member name unknown.
  u32 unknown84; // Inferred role: unknown; original member name unknown.
  // Four separate bytes: the constructor zeroes them in pairs with strh, and testPointRadius reads each with ldrb.
  u8 unknown88; // Inferred role: unknown; original member name unknown.
  u8 unknown89; // Inferred role: unknown; original member name unknown.
  u8 unknown8a; // Inferred role: read as a flag by coliWayPoint; original member name unknown.
  u8 unknown8b; // Inferred role: unknown; original member name unknown.
};

static_assert(offsetof(NvmshUtilColi, m_nvmshColiResult) == 0x08, "");
static_assert(offsetof(NvmshUtilColi, unknown20) == 0x20, "");
static_assert(offsetof(NvmshUtilColi, unknown3c) == 0x3c, "");
static_assert(offsetof(NvmshUtilColi, unknown40) == 0x40, "");
static_assert(offsetof(NvmshUtilColi, unknown50) == 0x50, "");
static_assert(offsetof(NvmshUtilColi, unknown70) == 0x70, "");
static_assert(offsetof(NvmshUtilColi, unknown74) == 0x74, "");
static_assert(offsetof(NvmshUtilColi, unknown78) == 0x78, "");
static_assert(offsetof(NvmshUtilColi, unknown7c) == 0x7c, "");
static_assert(offsetof(NvmshUtilColi, m_attr) == 0x80, "");
static_assert(offsetof(NvmshUtilColi, unknown84) == 0x84, "");
static_assert(offsetof(NvmshUtilColi, unknown88) == 0x88, "");
static_assert(offsetof(NvmshUtilColi, unknown8a) == 0x8a, "");
// The two Vec3 members make the class 16-byte aligned; NvmshAccUtil::testNaviColiRange (0x71008f0b78) places its
// NvmshColiResult at sp+0x90, so the class is 0x90 bytes.
static_assert(sizeof(NvmshUtilColi) == 0x90, "");

} // namespace navi
