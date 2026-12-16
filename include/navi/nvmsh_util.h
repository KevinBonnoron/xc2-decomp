#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace navi {

class NvmshConectResult;
struct _NaviCalcResTbl;
struct _NaviClcMeshId;
struct _NvMhWayPointTree;
struct unknown006;

// Adjacency entry of a navigation mesh; only the field read by NvmshUtil is known.
struct _NvMhMeshAdjacency {
  u16 unknown00; // Inferred role: unknown; original member name unknown.
  u16 unknown02; // Inferred role: direction in bits 4-5; original member name unknown.
};

// Navigation mesh geometry helpers.
class NvmshUtil {
public:
  static void getConectDirXY(int &x, int &y, const _NvMhMeshAdjacency *adjacency);
  static int getConectPriIdx(int x, int y, int z, const u8 *table);
  static bool getLineToLine(mm::Vec3 &result, const mm::Vec3 &begin1, const mm::Vec3 &end1, const mm::Vec3 &begin2, const mm::Vec3 &end2);

  static const int NAVI_UTIL_OFFX[4];
  static const int NAVI_UTIL_OFFY[4];
};

// Result of an A* search; the fields are only known through the code that reads them.
struct NvmshAStarResult {
  u8 _00[0x38];
  u32 unknown38; // Inferred role: number of results stored by NvmshUtilSeach::stockResult; original member name unknown.
  u8 _3c[0x48 - 0x3c];
  u32 unknown48; // Inferred role: cleared by NvmshUtilSeach::seachAStar; original member name unknown.
};

static_assert(offsetof(NvmshAStarResult, unknown38) == 0x38, "");
static_assert(offsetof(NvmshAStarResult, unknown48) == 0x48, "");

// Runs the connection A* searches over the navigation mesh.
class NvmshUtilConect {
public:
  NvmshUtilConect();
  void seachConectAStar(NvmshConectResult *result, bool unknown);
  void seachSeamConectAStar(NvmshConectResult *result, bool unknown);
  void calcConectAStar();
  void calcSeamAStar();

  NvmshConectResult *unknown00; // Inferred role: search result; original member name unknown.
  bool unknown08;               // Inferred role: search parameter; original member name unknown.
  bool unknown09;               // Inferred role: cleared by the constructor; original member name unknown.
};

static_assert(offsetof(NvmshUtilConect, unknown00) == 0x00, "");
static_assert(offsetof(NvmshUtilConect, unknown08) == 0x08, "");
static_assert(offsetof(NvmshUtilConect, unknown09) == 0x09, "");
static_assert(sizeof(NvmshUtilConect) == 0x10, "");

// Runs the mesh A* search.
class NvmshUtilSeach {
public:
  NvmshUtilSeach();
  void seachAStar(NvmshAStarResult *result);
  void calcAStar();
  bool stockResult(const _NaviClcMeshId *param1, const _NaviClcMeshId *param2);
  int stockFastResult(u32 *unknown, const _NaviClcMeshId *param2);
  int stockEndResult(u32 *unknown, const _NaviClcMeshId *param2, int param3);
  void stockGridTbl(const u32 *unknown);

  NvmshAStarResult *unknown00; // Inferred role: search result; original member name unknown.
  u16 unknown08;               // Inferred role: cleared by the constructor; original member name unknown.
};

static_assert(offsetof(NvmshUtilSeach, unknown00) == 0x00, "");
static_assert(offsetof(NvmshUtilSeach, unknown08) == 0x08, "");
static_assert(sizeof(NvmshUtilSeach) == 0x10, "");

// Collision result passed to the NvmshUtilColi tests. Only the members read by NvmshUtilColi::coliWayPoint
// (0x71008f2c58) are known; the layout comes from that function and from NvmshUtilColi::testPointRadius
// (0x71008f0d1c), which stores the argument at NvmshUtilColi::unknown08.
class NvmshColiResult {
public:
  mm::Vec3 unknown00; // Inferred role: position expanded and shrunk by the radius in coliWayPoint; original member name unknown.
  u8 _10[0x70 - 0x10];
  u32 unknown70; // Inferred role: compared with NvmshUtilColi::unknown3c; original member name unknown.
  u8 _74[0xa0 - 0x74];
  const _NaviCalcResTbl *m_naviCalcResTbl; // Inferred role: per-layer navigation calculation table. Named after the game type (decision 58).
};

static_assert(offsetof(NvmshColiResult, unknown70) == 0x70, "");
static_assert(offsetof(NvmshColiResult, m_naviCalcResTbl) == 0xa0, "");
// NvmshAccUtil::testNaviColiRange (0x71008f0b78) keeps one at sp+0x90 in a 0x160 frame whose saved registers start at
// sp+0x140, so the result is 0xb0 bytes and 16-byte aligned.
static_assert(sizeof(NvmshColiResult) == 0xb0, "");

// Collision tests against the navigation mesh.
class NvmshUtilColi {
public:
  void setAttr(bool enable, u32 attr);
  bool coliWayPoint(bool flag);
  bool treeWayPoint(const _NvMhWayPointTree *tree);

  u8 _00[0x08];
  NvmshColiResult *m_nvmshColiResult; // Inferred role: result of the collision tests. Named after the game type (decision 58).
  u8 _10[0x20 - 0x10];
  const unknown006 *unknown20; // Inferred role: way point tables of the result's calculation table; original member name unknown.
  u8 _28[0x3c - 0x28];
  u32 unknown3c;      // Inferred role: compared with the result's mesh id; original member name unknown.
  mm::Vec3 unknown40; // Inferred role: corner of the way point box; original member name unknown.
  mm::Vec3 unknown50; // Inferred role: opposite corner of the way point box; original member name unknown.
  u8 _60[0x70 - 0x60];
  f32 unknown70; // Inferred role: 3.0f; original member name unknown.
  f32 unknown74; // Inferred role: unknown70 squared; original member name unknown.
  int unknown78; // Inferred role: -1; original member name unknown.
  u16 unknown7c; // Inferred role: 0xffff; original member name unknown.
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
