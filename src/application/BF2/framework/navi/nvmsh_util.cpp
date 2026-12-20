#include "navi/nvmsh_util.h"

#include <string.h>

#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"
#include "navi/nvmsh_res_obj.h"

namespace navi {

const int NvmshUtil::NAVI_UTIL_OFFX[4] = {1, 0, -1, 0};
const int NvmshUtil::NAVI_UTIL_OFFY[4] = {0, 1, 0, -1};

void NvmshUtil::getConectDirXY(int &x, int &y, const _NvMhMeshAdjacency *adjacency) {
  int index = (adjacency->unknown02 >> 4) & 3;
  x = NAVI_UTIL_OFFX[index];
  y = NAVI_UTIL_OFFY[index];
}

// The game computes both branch indices and selects between them; each triangular term is an arithmetic shift
// right by one in the game's code (`asr #1`).
int NvmshUtil::getConectPriIdx(int x, int y, int z, const u8 *table) {
  s32 index;
  if (x > y) {
    index = z * y + (x - y - 1 - ((y * (y + 1)) >> 1));
  } else {
    index = z * x + (y - x - 1 - ((x * (x + 1)) >> 1));
  }

  return table[index] + 1;
}

// Intersects the two segments in the xz plane and writes the point of the first one. Returns false when they are
// parallel or when the intersection lies outside one of them.
bool NvmshUtil::getLineToLine(mm::Vec3 &result, const mm::Vec3 &begin1, const mm::Vec3 &end1, const mm::Vec3 &begin2, const mm::Vec3 &end2) {
  f32 dx = end1.x - begin1.x;
  f32 dy = end1.y - begin1.y;
  f32 dz = end1.z - begin1.z;
  f32 ex = end2.x - begin2.x;
  f32 ez = end2.z - begin2.z;
  f32 denom = dx * ez - dz * ex;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bcx = begin1.x - begin2.x;
  f32 bcz = begin1.z - begin2.z;
  f32 t = (ex * bcz - bcx * ez) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (dx * bcz - dz * bcx) / denom;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  result.x = dx * t;
  result.y = dy * t;
  result.z = dz * t;
  result += begin1;
  return true;
}

bool NvmshUtil::getSubLineToLine(mm::Vec3 &result, const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  result.x = direction.x * t;
  result.y = direction.y * t;
  result.z = direction.z * t;
  result += origin;
  return true;
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < 0.0f || t > 1.0f) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  return !(u < 0.0f) && !(u > 1.0f);
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3 &origin, const mm::Vec3 &direction, const mm::Vec3 &begin, const mm::Vec3 &end, f32 minRatio, f32 maxRatio) {
  f32 ex = end.x - begin.x;
  f32 ez = end.z - begin.z;
  f32 denom = direction.x * ez - ex * direction.z;
  if (denom <= 1e-4f && denom >= -1e-4f) {
    return false;
  }

  f32 bx = origin.x - begin.x;
  f32 bz = origin.z - begin.z;
  f32 t = (ex * bz - ez * bx) / denom;
  if (t < minRatio || t > maxRatio) {
    return false;
  }

  f32 u = (direction.x * bz - direction.z * bx) / denom;
  return !(u < minRatio) && !(u > maxRatio);
}

NvmshUtilConect::NvmshUtilConect() { unknown09 = false; }

void NvmshUtilConect::seachConectAStar(NvmshConectResult *result, bool unknown) {
  unknown00 = result;
  unknown08 = unknown;
  calcConectAStar();
}

void NvmshUtilConect::seachSeamConectAStar(NvmshConectResult *result, bool unknown) {
  unknown00 = result;
  unknown08 = unknown;
  calcSeamAStar();
}

int NvmshUtilConect::stockFastResult(u16 *route, int mesh, int count) {
  const _NaviCalcResTbl *table = unknown00->unknown00;
  const unknown020 *work = unknown00->unknown08;
  const u32 *visited = work->unknown18;
  const u16 *cost = work->unknown20;
  int found = 0;
  for (long index = count; index > 0; index--) {
    long slot = index - 1;
    int best = 1000000;
    if (found != 0) {
      best = cost[mesh] & 0x7fff;
    }
    int connectionCount = table->unknown160[mesh].unknown02;
    if (connectionCount == 0) {
      return found;
    }
    const u32 *connection = table->unknown168 + table->unknown160[mesh].unknown04;
    int next = -1;
    for (int i = 0; i < connectionCount; i++) {
      u32 word = connection[i];
      const unknown019 *element = &table->unknown170[word & 0xfffffff];
      u16 target = element->unknown00[word >> 31].unknown02;
      if ((visited[target >> 5] & (1 << (target & 0x1f))) != 0 && (cost[target] & 0x8000) == 0) {
        int value = cost[target] & 0x7fff;
        if (value < best) {
          best = value;
          next = target;
        }
      }
    }
    if (next == -1) {
      break;
    }
    found++;
    route[slot] = next;
    mesh = next;
  }
  return found;
}

NvmshUtilSeach::NvmshUtilSeach() {
  unknown08 = 0;
  unknown09 = 0;
}

bool NvmshUtilSeach::seachAStar(NvmshAStarResult *result) {
  unknown00 = result;
  result->unknown48 = 0;
  return calcAStar();
}

// The mask is four words: the callers zero 16 bytes, and stockGridTbl reads the bit of a mesh index out of
// mask[index >> 5].
bool NvmshUtilSeach::stockResult(const _NaviClcMeshId *param1, const _NaviClcMeshId *param2) {
  u32 mask[4] = {};
  unknown00->unknown38 = 0;
  unknown00->unknown48 = 0;
  int count = stockFastResult(mask, param1);
  count += stockEndResult(mask, param2, count);
  if (count == 0) {
    return false;
  }

  unknown00->unknown38 = count;
  stockGridTbl(mask);
  return true;
}

void NvmshUtilSeach::stockGridTbl(const u32 *mask) {
  for (int y = 0; y < 5; y++) {
    for (int x = 0; x < 5; x++) {
      int bit = y * 5 + x;
      if ((mask[bit >> 5] & (1 << (bit & 0x1f))) != 0) {
        NvmshAStarResult *result = unknown00;
        unknown008 *cell = result->unknown40 + result->unknown48;
        result->unknown48++;
        cell->unknown00 = unknown20->unknown48_s16.unknown00 + x;
        cell->unknown01 = unknown20->unknown48_s16.unknown02 + y;
      }
    }
  }
}

// Ruling 8: stockEndGoalResult (0x71008f6fa0) repeats this body with the two stored ids swapped, 46 instructions each. A
// file-local helper holding the clamp, the id store and the duplicate search gives 49 instructions (the result becomes a
// phi of the false exits and the final compare), for both functions.
bool NvmshUtilSeach::stockFastGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id) {
  if (unknown38 > 4) {
    unknown38 = 4;
  }

  first.unknown00 = id;
  for (int i = 0; i < unknown12c; i++) {
    if (unknown3c[i].unknown00.unknown00 == second.unknown00 && unknown3c[i].unknown0c.unknown00 == id) {
      return false;
    }
    if (unknown3c[i].unknown0c.unknown00 == second.unknown00 && unknown3c[i].unknown00.unknown00 == id) {
      return false;
    }
  }

  unknown3c[unknown12c].unknown00 = second;
  unknown3c[unknown12c].unknown0c = first;
  if (unknown12c++ > 8) {
    return true;
  }
  return false;
}

bool NvmshUtilSeach::stockEndGoalResult(_NaviClcMeshId &first, _NaviClcMeshId &second, int id) {
  if (unknown38 > 4) {
    unknown38 = 4;
  }

  first.unknown00 = id;
  for (int i = 0; i < unknown12c; i++) {
    if (unknown3c[i].unknown00.unknown00 == second.unknown00 && unknown3c[i].unknown0c.unknown00 == id) {
      return false;
    }
    if (unknown3c[i].unknown0c.unknown00 == second.unknown00 && unknown3c[i].unknown00.unknown00 == id) {
      return false;
    }
  }

  unknown3c[unknown12c].unknown00 = first;
  unknown3c[unknown12c].unknown0c = second;
  if (unknown12c++ > 8) {
    return true;
  }
  return false;
}

bool NvmshUtilSeach::isCheckInMesh(const _NaviCalcResTbl *resTable, const _NaviStMeshId &meshId) {
  int x = meshId.unknown02;
  int y = meshId.unknown03;
  const unknown003 *range = resTable->unknown1b8;
  if (x < range->unknown54) {
    return false;
  }
  if (x < range->unknown50) {
    if (y >= range->unknown56 && y < range->unknown52) {
      return resTable->unknown08[(x - range->unknown54) + (y - range->unknown56) * 5] != nullptr;
    }
  }
  return false;
}

// Only the orders with unknown8a (or unknown8b) first, then the three constants, then the other flags and last the attribute pair give the game's stores: 18 of the 5040 orders of the member groups
// match.
NvmshUtilColi::NvmshUtilColi() {
  unknown8a = 0;
  unknown70 = 3.0f;
  unknown78 = -1;
  unknown7c = 0xffff;
  unknown88 = 0;
  unknown89 = 0;
  unknown8b = 0;
  m_attr = 0x80;
  unknown84 = 0;
}

void NvmshUtilColi::setAttr(bool enable, u32 attr) {
  if (!enable) {
    m_attr |= attr;
  } else {
    m_attr &= ~attr;
  }
}

// Returns false when the result has no way point tree, or when the radius must not be recomputed.
bool NvmshUtilColi::coliWayPoint(bool flag) {
  const _NaviCalcResTbl *resTable = m_nvmshColiResult->m_naviCalcResTbl;
  unknown20 = &resTable->unknown190;
  if (resTable->unknown190.m_nvMhWayPointTree == nullptr) {
    return false;
  }

  f32 radius = unknown70;
  unknown74 = radius * radius;
  if (flag && unknown8a != 0 && unknown3c.unknown00_u32 == m_nvmshColiResult->unknown70.unknown00_u32) {
    return false;
  }

  const mm::Vec3 &position = m_nvmshColiResult->unknown00;
  unknown40.x = position.x + radius;
  unknown40.y = position.y + radius;
  unknown40.z = position.z + radius;
  unknown50.x = position.x - radius;
  unknown50.y = position.y - radius;
  unknown50.z = position.z - radius;
  return treeWayPoint(resTable->unknown190.m_nvMhWayPointTree);
}

bool NvmshUtilColi::treeWayPoint(const _NvMhWayPointTree *tree) {
  if (!(tree->unknown00 < unknown50.x) && !(tree->unknown0c > unknown40.x) && !(tree->unknown08 < unknown50.z) && !(tree->unknown14 > unknown40.z) && !(tree->unknown04 < unknown50.y) &&
      !(tree->unknown10 > unknown40.y)) {
    const u16 *indices = unknown20->unknown20 + tree->unknown18;
    u32 count = tree->unknown1a;
    u32 childCount;
    if (count == 0) {
      childCount = tree->unknown1b;
    } else {
      int i = 0;
      do {
        if (checkWayPoint(*indices)) {
          return true;
        }
        i++;
        indices++;
      } while (i < (int)count);
      childCount = tree->unknown1b;
    }
    if (childCount != 0) {
      long i = 0;
      do {
        if (treeWayPoint(unknown20->m_nvMhWayPointTree + indices[i])) {
          return true;
        }
        i++;
      } while ((int)i < (int)childCount);
    }
  }
  return false;
}

void NvmshUtilColi::setupGrpInfo() {
  if (unknown84 != 0) {
    const _NaviCalcResTbl *resTable = m_nvmshColiResult->m_naviCalcResTbl;
    int width = resTable->unknown1b8->unknown00->unknown00;
    u32 cell = unknown10->unknown10->unknown08;
    int index = (cell >> 16) * width + (cell & 0xffff);
    u16 offset = resTable->unknown158[resTable->unknown150[index] * 2 - 1];
    unknown30 = resTable->unknown188 + offset;
    unknown28 = unknown10->unknown48;
  }
}

// Ruling 8: the body of setupGrpInfo (0x71008f2a08, 22 instructions) is written out; the inlined call gives 46 instructions with the two
// operands of the `mul` swapped (1 row), because the game's copy reads the grid header before the cell word.
bool NvmshUtilColi::testWideAreaOldMeshPointRay(NvmshColiResult *result, const _NaviStMeshId *meshId) {
  m_nvmshColiResult = result;
  unknown78 = -1;
  const NvmshResObj *object = result->m_naviCalcResTbl->unknown140;
  if (object != nullptr) {
    s32 cell = result->m_naviCalcResTbl->unknown1b8->unknown4c;
    if (static_cast<s16>(cell) == meshId->unknown02 && (cell >> 16) == meshId->unknown03) {
      unknown10 = object;
      if (unknown84 != 0) {
        const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
        const unknown003 *header = resTable->unknown1b8;
        u32 gridCell = unknown10->unknown10->unknown08;
        int index = header->unknown00->unknown00 * (gridCell >> 16) + (gridCell & 0xffff);
        u16 offset = resTable->unknown158[resTable->unknown150[index] * 2 - 1];
        unknown30 = resTable->unknown188 + offset;
        unknown28 = unknown10->unknown48;
      }
      if (coliMeshPointRay(meshId->unknown00)) {
        return true;
      }
    }
  }
  return false;
}

// Inferred helper: the mesh tree walk shared by treePointRay, treeRadiusRay and treeRangeRay, which differ only in the mesh test; original name unknown.
template <bool (NvmshUtilColi::*Mesh)(int), bool (NvmshUtilColi::*Tree)(const _NvMhMeshTree *)> static inline bool unknown021(NvmshUtilColi *coli, const _NvMhMeshTree *tree) {
  const unknown001 *header = coli->unknown18;
  f32 scale = header->unknown24;
  if (scale * tree->unknown00 < coli->unknown50.x) {
    return false;
  }
  if (scale * tree->unknown06 > coli->unknown40.x) {
    return false;
  }
  if (scale * tree->unknown04 < coli->unknown50.z) {
    return false;
  }
  if (scale * tree->unknown0a > coli->unknown40.z) {
    return false;
  }
  if (scale * tree->unknown02 < coli->unknown50.y) {
    return false;
  }
  if (scale * tree->unknown08 > coli->unknown40.y) {
    return false;
  }

  const u16 *indices = reinterpret_cast<const u16 *>(coli->unknown10->unknown08 + (static_cast<u64>(tree->unknown0c) * 2 + header->unknown50));
  bool found = false;
  u32 count = tree->unknown0e;
  u32 childCount;
  if (count == 0) {
    childCount = tree->unknown0f;
  } else {
    int i = 0;
    do {
      u32 index = *indices;
      if ((coli->unknown00[index >> 5] & (1u << (index & 0x1f))) == 0) {
        found |= (coli->*Mesh)(index);
        index = *indices;
        coli->unknown00[index >> 5] |= 1u << (index & 0x1f);
      }
      i++;
      indices++;
    } while (i < static_cast<int>(count));
    childCount = tree->unknown0f;
  }
  if (childCount != 0) {
    int i = 0;
    do {
      found |= (coli->*Tree)(reinterpret_cast<const _NvMhMeshTree *>(coli->unknown10->unknown30) + *indices++);
      i++;
    } while (i < static_cast<int>(childCount));
  }
  return found;
}

bool NvmshUtilColi::testPointRay(NvmshColiResult *result) {
  m_nvmshColiResult = result;
  const _NaviCalcResTbl *resTable = result->m_naviCalcResTbl;
  const unknown003 *grid = resTable->unknown1b8;
  const mm::Vec3 &point = result->unknown10;
  if (grid->unknown20.x < point.x) {
    return false;
  }
  if (grid->unknown30.x > point.x) {
    return false;
  }
  if (grid->unknown20.z < point.z) {
    return false;
  }
  if (grid->unknown30.z > point.z) {
    return false;
  }

  bool found = false;
  f32 x = (point.x - grid->unknown30.x) * grid->unknown44;
  f32 z = (point.z - grid->unknown30.z) * grid->unknown44;
  unknown00 = result->m_naviCalcResInfo->unknown18;
  unknown78 = -1;
  if (x >= 0.0f && z >= 0.0f) {
    if (x < 5.0f && z < 5.0f) {
      const NvmshResObj *cell = resTable->unknown08[static_cast<int>(x) + static_cast<int>(z) * 5];
      if (cell != nullptr) {
        unknown10 = cell;
        unknown18 = cell->unknown10;
        if (unknown84 != 0) {
          const _NaviCalcResTbl *table = result->m_naviCalcResTbl;
          const unknown003 *header = table->unknown1b8;
          u32 gridCell = unknown10->unknown10->unknown08;
          int index = header->unknown00->unknown00 * (gridCell >> 16) + (gridCell & 0xffff);
          u16 offset = table->unknown158[table->unknown150[index] * 2 - 1];
          unknown30 = table->unknown188 + offset;
          unknown28 = unknown10->unknown48;
        }
        int size = unknown10->unknown10->unknown2c;
        int padding = 0;
        if ((size & 0x1f) != 0) {
          padding = 0x20 - (size & 0x1f);
        }
        memset(unknown00, 0, padding + size);
        const NvmshColiResult *current = m_nvmshColiResult;
        unknown40 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown30.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        unknown50 = mm::Vec3(current->unknown10.x - unknown18->unknown18, current->unknown40.y - unknown18->unknown1c, current->unknown10.z - unknown18->unknown20);
        found = treePointRay(reinterpret_cast<const _NvMhMeshTree *>(unknown10->unknown30));
      }
    }
  }

  if (unknown8b != 0) {
    found |= coliWayPoint(found);
  }
  return found;
}

bool NvmshUtilColi::treePointRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshPointRay, &NvmshUtilColi::treePointRay>(this, tree); }

bool NvmshUtilColi::treeRadiusRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshRangeAddRay, &NvmshUtilColi::treeRadiusRay>(this, tree); }

bool NvmshUtilColi::treeRangeRay(const _NvMhMeshTree *tree) { return unknown021<&NvmshUtilColi::coliMeshRangeRay, &NvmshUtilColi::treeRangeRay>(this, tree); }

} // namespace navi
