#include "navi/nvmsh_util.h"

#include "navi/nvmsh_ac_obj_base.h"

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

NvmshUtilSeach::NvmshUtilSeach() { unknown08 = 0; }

void NvmshUtilSeach::seachAStar(NvmshAStarResult *result) {
  unknown00 = result;
  result->unknown48 = 0;
  calcAStar();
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
  if (flag && unknown8a != 0 && unknown3c == m_nvmshColiResult->unknown70) {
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

} // namespace navi
