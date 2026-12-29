#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"

#include <math.h>

#include "navi/nvmsh_res_obj.h"
#include "navi/nvmsh_util.h"

namespace navi {

// The vectors are assigned per component: with Vec3 assignments the inlined body is long enough for the base vtable store to escape dead store elimination (memdep scan limit of 100 instructions).
NvmshAcObjBase::NvmshAcObjBase() : unknown28(0), unknown30(nullptr), unknown38(0), unknown54(0), unknown5e(0), unknown65(0) {
  unknowna0[0].m_pos.x = 0.0f;
  unknowna0[0].m_pos.y = 0.0f;
  unknowna0[0].m_pos.z = 0.0f;
  unknowna0[1].m_pos.x = 0.0f;
  unknowna0[1].m_pos.y = 0.0f;
  unknowna0[1].m_pos.z = 1.0f;
  unknown130.x = 0.0f;
  unknown130.y = 0.0f;
  unknown130.z = 1.0f;
  unknown110.x = 0.0f;
  unknown110.y = 0.0f;
  unknown110.z = 0.0f;
  unknown120.x = 0.0f;
  unknown120.y = 0.0f;
  unknown120.z = 0.0f;
  m_moveVec.x = 0.0f;
  m_moveVec.y = 0.0f;
  m_moveVec.z = 1.0f;
  unknown50 = 0;
  unknown52 = 0;
  unknown56 = 0;
  unknown58 = 0;
  unknown5a = 0;
  unknown5f = 0;
  unknown60 = 0;
  unknown61 = 0;
  unknown62 = 0;
  m_meshNum = 0;
  unknown64 = 0;
  unknown5c = 0xffff;
  m_moveSpd = 0.0f;
  unknown0c = 0;
  unknown10 = 0x18;
}

NvmshAcObjBaseDef::NvmshAcObjBaseDef() {}

NvmshAcObjBaseGbl::NvmshAcObjBaseGbl() {}

const mm::Vec3 &NvmshAcObjBase::getMoveVec() const { return m_moveVec; }

void NvmshAcObjBase::setBeginPos(const mm::Vec3 &position) { unknowna0[0].m_pos = position; }

void NvmshAcObjBase::setEndPos(const mm::Vec3 &position) { unknowna0[1].m_pos = position; }

void NvmshAcObjBase::setBeginRadius(f32 radius) { unknowna0[0].m_radius = radius; }

void NvmshAcObjBase::setEndRadius(f32 radius) { unknowna0[1].m_radius = radius; }

void NvmshAcObjBase::setBeginSeachRadius(f32 radius) { unknowna0[0].m_seachRadius = radius; }

void NvmshAcObjBase::setEndSeachRadius(f32 radius) { unknowna0[1].m_seachRadius = radius; }

void NvmshAcObjBase::setBeginHeight(f32 param1, f32 param2) {
  unknowna0[0].m_height[0] = param1;
  unknowna0[0].m_height[1] = param2;
}

void NvmshAcObjBase::setEndHeight(f32 param1, f32 param2) {
  unknowna0[1].m_height[0] = param1;
  unknowna0[1].m_height[1] = param2;
}

void NvmshAcObjBase::setMeshNum(int num) { unknown64 = num > 0; }

int NvmshAcObjBase::getMeshNum() const { return m_meshNum; }

void NvmshAcObjBase::setMoveSpd(f32 speed) { m_moveSpd = speed; }

// Only this statement order gives both the standalone copy (0x71008e8d30) and the copies inlined in NvmshAcMan::releaseList and objectUpdate: the 0xc and 0x10 stores merge in the other orders.
void NvmshAcObjBase::workReset() {
  unknown10 = 0x18;
  unknown28 = 0;
  unknown50 = 0;
  unknown52 = 0;
  unknown54 = 0;
  unknown56 = 0;
  unknown58 = 0;
  unknown5a = 0;
  unknown5e = 0;
  unknown5f = 0;
  unknown60 = 0;
  unknown61 = 0;
  unknown62 = 0;
  m_meshNum = 0;
  unknown64 = 0;
  unknown65 = 0;
  unknown5c = 0xffff;
  unknown0c = 0;
  m_moveVec = mm::Vec3(0.0f, 0.0f, 1.0f);
}

// The game stores these fields in this order.
void NvmshAcObjBase::rootReset() {
  unknown50 = 0;
  unknown52 = 0;
  unknown5e = 0;
  unknown54 = 0;
  unknown5a = 0;
  unknown5c = 0xffff;
}

void NvmshAcObjBase::conectReset() {
  unknown56 = 0;
  unknown58 = 0;
  unknown62 = 0;
}

// The u8 * parameter is fixed by the symbol, and createPosRootReadInfo (0x71008ebd1c) walks the buffer with a 4-byte
// stride (`ldrh ..., [x14], #0x4`), the size of _NaviStMeshId: a raw buffer carved into typed entries rather than a
// resource blob, so the cast goes through void * (decision 40).
void NvmshAcObjBase::setRootListBuff(u8 *buffer, int size) {
  unknown30 = buffer;
  unknown38 = size;
  m_naviStMeshId = static_cast<_NaviStMeshId *>(static_cast<void *>(buffer));
  unknown48 = buffer;
}

// Inferred role: the cached mesh resource of the cell of a mesh id; original name unknown.
static inline const NvmshResObj *unknown095(const _NaviCalcResTbl *resTable, const _NaviStMeshId &id) {
  const unknown003 *grid = resTable->unknown1b8;
  int x = id.unknown02 - grid->unknown48_s16.unknown00;
  int y = id.unknown03 - grid->unknown48_s16.unknown02;
  return resTable->unknown08[y * 5 + x];
}

bool NvmshAcObjBase::isRootToWayPoint(const _NaviCalcResTbl *resTable, const _NaviStMeshId &first, const _NaviStMeshId &second) {
  const NvmshResObj *cell = unknown095(resTable, first);
  const unknown030 *mesh = cell->unknown18 + first.unknown00;
  if ((mesh->unknown01 & 0x20) != 0) {
    const unknown031 *list = cell->unknown38 + mesh->unknown02;
    int count = list->unknown00;
    const unknown032 *entry = cell->unknown40 + list->unknown02;
    for (int i = 0; i < count; i++, entry++) {
      const unknown007 *pair = &resTable->unknown190.unknown10[entry->unknown02];
      const unknown029 *connect = (entry->unknown00 & 1) == 0 ? &pair->unknown00[0] : &pair->unknown00[1];
      if (connect->unknown00 == second.unknown02 && connect->unknown01 == second.unknown03 && connect->unknown02 == second.unknown00) {
        return true;
      }
    }
  }

  return false;
}

void NvmshAcObjBase::calcNextVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  if (unknown52 != unknown50) {
    calcRootMeshVec(resTable, res);
    return;
  }

  calcTargetVecLine(unknown110, unknown120);
}

// Clears bits 0 to 4, 10 to 12, 20, 21 and 23.
void NvmshAcObjBase::resetCache() { unknown28 &= ~0xb01c1f; }

bool NvmshAcObjBase::checkChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6,
                                     f32 param7, bool flag) {
  const unknown003 *header = resTable->unknown1b8;
  int x = endId.unknown02 - static_cast<s16>(header->unknown48);
  int y = endId.unknown03 - static_cast<s16>(header->unknown48 >> 16);
  if (y > 4 || x > 4 || (y | x) < 0) {
    return false;
  }

  if (resTable->unknown08[y * 5 + x] == nullptr) {
    return false;
  }

  return calcChacheRoot(resTable, beginPos, endPos, beginId, endId, param6, param7, flag);
}

// Inferred helper: world position of a mesh vertex. It takes the vertex by value: only then does the game's word load of x and y appear; original name unknown.
static void unknown094(mm::Vec3 &pos, const unknown001 *header, unknown033 vertex) {
  pos = mm::Vec3(vertex.unknown00, vertex.unknown02, vertex.unknown04);
  pos *= header->unknown68;
  pos.x += header->unknown5c;
  pos.y += header->unknown60;
  pos.z += header->unknown64;
}

bool NvmshAcObjBase::calcChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const mm::Vec3 &endPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7,
                                    bool flag) {
  const unknown003 *grid = resTable->unknown1b8;
  mm::Vec3 direction;
  direction.x = endPos.x - beginPos.x;
  direction.y = endPos.y - beginPos.y;
  direction.z = endPos.z - beginPos.z;
  int x = beginId.unknown02 - grid->unknown48_s16.unknown00;
  int y = beginId.unknown03 - grid->unknown48_s16.unknown02;
  x = static_cast<u8>(x);
  y = static_cast<u8>(y);
  if (x < 5 && y < 5 && resTable->unknown08[y * 5 + x] != nullptr) {
    bool isFound = false;
    bool isEnd = false;
    int count = 1;
    _NaviStMeshId start;
    start.unknown00 = beginId.unknown00;
    start.unknown02 = x;
    start.unknown03 = y;
    _NaviStMeshId target;
    target.unknown02 = endId.unknown02 - grid->unknown48;
    target.unknown03 = endId.unknown03 - (static_cast<u32>(grid->unknown48) >> 16);
    target.unknown00 = endId.unknown00;

    _NaviStMeshId idsA[16];
    _NaviStMeshId idsB[16];
    s16 skipsA[16];
    s16 skipsB[16];
    idsA[0] = start;
    skipsA[0] = -1;
    _NaviStMeshId *current = idsA;
    _NaviStMeshId *next = idsB;
    s16 *currentSkips = skipsA;
    s16 *nextSkips = skipsB;
    int nextCount;
    for (int depth = 0; depth < 8; depth++) {
      nextCount = 0;
      for (int i = 0; i < count; i++) {
        const _NaviStMeshId &id = current[i];
        if (target.unknown00_u32 == id.unknown00_u32) {
          isFound = true;
          isEnd = true;
          break;
        }

        const NvmshResObj *cell = resTable->unknown08[id.unknown03 * 5 + id.unknown02];
        const unknown030 *mesh = cell->unknown18 + id.unknown00;
        const unknown033 *vertices = cell->unknown20;
        const u16 *indices = reinterpret_cast<const u16 *>(cell->unknown08 + mesh->unknown04);
        const unknown001 *header = cell->unknown10;
        const int skip = currentSkips[i];
        const _NvMhMeshAdjacency *edges = reinterpret_cast<const _NvMhMeshAdjacency *>(cell->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
        mm::Vec3 begin;
        mm::Vec3 end;
        for (int e = 0; e < mesh->unknown00; e++, edges++) {
          if (skip == e || (edges->unknown02 & 0x4000) == 0) {
            continue;
          }

          unknown094(begin, header, vertices[indices[e]]);
          unknown094(end, header, vertices[indices[(e + 1) % static_cast<int>(mesh->unknown00)]]);
          if (!NvmshUtil::getSubLineToLine(beginPos, direction, begin, end, param6, param7)) {
            continue;
          }

          _NaviStMeshId nextId;
          nextId.unknown00_u32 = id.unknown00_u32;
          if (static_cast<s16>(edges->unknown02) < 0) {
            int dx;
            int dy;
            NvmshUtil::getConectDirXY(dx, dy, edges);
            int cellX = id.unknown02;
            int cellY = dy + id.unknown03;
            cellX += dx;
            if (cellY > 4 || cellX > 4 || (cellY | cellX) < 0 || resTable->unknown08[cellY * 5 + cellX] == nullptr) {
              continue;
            }
            nextId.unknown02 = cellX;
            nextId.unknown03 = cellY;
          }
          nextId.unknown00 = edges->unknown00;

          if (!flag || (mesh->unknown01 & 1) != 0 || (resTable->unknown08[nextId.unknown03 * 5 + nextId.unknown02]->unknown18[nextId.unknown00].unknown01 & 1) == 0) {
            next[nextCount].unknown00 = nextId.unknown00;
            next[nextCount].unknown02 = nextId.unknown02;
            next[nextCount].unknown03 = nextId.unknown03;
            nextSkips[nextCount] = edges->unknown02 & 7;
            nextCount++;
            if (nextCount > 15) {
              i = count;
              break;
            }
          }
        }
      }

      if (isEnd) {
        break;
      }
      if (nextCount == 0) {
        isEnd = true;
        break;
      }

      count = nextCount;
      _NaviStMeshId *ids = current;
      current = next;
      next = ids;
      s16 *skips = currentSkips;
      currentSkips = nextSkips;
      nextSkips = skips;
    }
    return isEnd && isFound;
  }

  return false;
}

bool NvmshAcObjBase::checkChacheRoot(const _NaviCalcResTbl *resTable, const mm::Vec3 &beginPos, const _NaviStMeshId &beginId, const _NaviStMeshId &endId, f32 param6, f32 param7, bool flag) {
  const unknown003 *header = resTable->unknown1b8;
  int x = endId.unknown02 - static_cast<s16>(header->unknown48);
  int y = endId.unknown03 - static_cast<s16>(header->unknown48 >> 16);
  if (y > 4 || x > 4 || (y | x) < 0) {
    return false;
  }

  const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
  if (cell == nullptr) {
    return false;
  }

  mm::Vec3 center;
  NvmshUtil::getPoliCenter(center, cell, endId.unknown00);
  return calcChacheRoot(resTable, beginPos, center, beginId, endId, param6, param7, flag);
}

bool NvmshAcObjBase::checkChacheRoot(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  bool isFailed = false;
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    if ((unknown28 & 0x1000) == 0) {
      calcTargetVecColiAddPos(unknown110, res.unknown20, res.unknown10);
    } else {
      calcTargetVecLine(unknown110, res.unknown20);
    }
  } else if (unknown52 == unknown50) {
    isFailed = !checkChacheRoot(resTable, res.unknown10, res.unknown20, res.unknown30, res.unknown34, 0.0f, 1.0f, false);
    if ((unknown28 & 0x1000) == 0) {
      calcTargetVecColiAddPos(unknown110, res.unknown20, res.unknown10);
    } else {
      calcTargetVecLine(unknown110, res.unknown20);
    }
  } else {
    const _NaviStMeshId &next = m_naviStMeshId[unknown52];
    if (res.unknown30.unknown00_u32 != next.unknown00_u32 && (unknown28 & 0x1000) == 0) {
      isFailed = !checkChacheRoot(resTable, res.unknown10, res.unknown30, next, 0.0f, 1.0f, false);
    }

    if (res.unknown34.unknown00_u32 != m_naviStMeshId[unknown50 - 1].unknown00_u32) {
      isFailed |= !checkChacheRoot(resTable, res.unknown20, res.unknown34, m_naviStMeshId[unknown50 - 1], 0.0f, 1.0f, false);
    }

    calcRootMeshVec(resTable, res);
  }
  return !isFailed;
}

void NvmshAcObjBase::calcCenterMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  mm::Vec3 center;
  NvmshUtil::getPoliCenter(center, unknown095(resTable, res.unknown30), res.unknown30.unknown00);
  calcTargetVecLine(unknown110, center);
}

// As in unknown096 (nvmsh_ac_obj_base.h), the x test is a value of its own: the copy inlined in NvmshAcObjBaseGbl::coliTest (0x71008ee308) tests y first only then.
bool NvmshAcObjBase::checkPosRootReadInfo(const _NaviCalcResTbl *resTable) const {
  for (int i = 0; i < unknown5e; i++) {
    int x = unknown66[i].unknown00 - static_cast<s16>(resTable->unknown1b8->unknown48);
    int y = unknown66[i].unknown01 - (resTable->unknown1b8->unknown48 >> 16);
    const bool isInsideX = x <= 4 && (y | x) >= 0;
    if (y > 4 || !isInsideX || resTable->unknown08[y * 5 + x] == nullptr) {
      return false;
    }
  }

  return true;
}

void NvmshAcObjBase::createColiParmsInfo(const _NaviTempColiResl &res) {
  unknown28 = (res.unknown00 & 4) == 0 ? unknown28 & ~0x1000 : unknown28 | 0x1000;

  bool reset = (unknown28 & 0x1000) != 0;
  if (!reset) {
    if ((unknown28 & 2) == 0) {
      unknown28 |= 2;
      unknown60 = 0;
    } else {
      unknown60++;
      reset = unknown60 >= 0x3d;
    }
  }

  if (reset) {
    unknown60 = 0;
    unknown28 &= ~2;
  }

  unknown28 |= 1;
  unknown28 = (res.unknown00 & 1) == 0 ? unknown28 & ~0x400 : unknown28 | 0x400;
  unknown28 = (res.unknown00 & 2) == 0 ? unknown28 & ~0x800 : unknown28 | 0x800;
  unknowna0[0].unknown00 = res.unknown30;
  unknowna0[1].unknown00 = res.unknown34;
}

void NvmshAcObjBase::createPosRootReadInfo(const _NaviCalcResTbl *resTable) {
  const unknown003 *header = resTable->unknown1b8;
  u32 cells = 0;
  const _NaviStMeshId *id = &m_naviStMeshId[unknown52];
  for (int i = unknown52; i < unknown50; i++, id++) {
    cells |= 1 << ((id->unknown02 - static_cast<s16>(header->unknown48)) + (id->unknown03 - (header->unknown48 >> 16)) * 5);
  }
  int count = 0;
  for (int y = 0; y < 5; y++) {
    for (int x = 0; x < 5; x++) {
      if ((cells & (1 << (y * 5 + x))) != 0) {
        unknown66[count].unknown00 = header->unknown48_s16.unknown00 + x;
        unknown66[count].unknown01 = header->unknown48_s16.unknown02 + y;
        count++;
      }
    }
  }
  unknown5e = count;
}

// Marks the read info for a rebuild when the first root mesh starts at a connect cell, or when the first two roots
// match the two cells of one connect entry.
void NvmshAcObjBase::calcWayPointOptimization(_NaviCalcResTbl *resTable) {
  const _NaviStMeshId *root = m_naviStMeshId;
  const unknown007 *connect = resTable->unknown190.unknown10 + unknown5a;
  if (connect->unknown00[0].unknown00 == root[0].unknown02 && connect->unknown00[0].unknown01 == root[0].unknown02 && connect->unknown00[0].unknown02 == root[0].unknown02) {
    if (connect->unknown00[1].unknown00 == root[1].unknown02 && connect->unknown00[1].unknown01 == root[1].unknown02 && connect->unknown00[1].unknown02 == root[1].unknown02) {
      unknown52 = 1;
      createPosRootReadInfo(resTable);
    }
  } else if (connect->unknown00[0].unknown00 == root[1].unknown02 && connect->unknown00[0].unknown01 == root[1].unknown02 && connect->unknown00[0].unknown02 == root[1].unknown02) {
    unknown52 = 1;
    createPosRootReadInfo(resTable);
  }
}

int NvmshAcObjBase::seachNaviMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info) {
  NvmshColiResult result;
  res.unknown00 = 0;
  result.m_naviCalcResTbl = resTable;
  result.m_naviCalcResInfo = info;
  if (!seachNaviMesh(result, 0)) {
    return 2;
  }

  res.unknown30 = result.unknown70;
  res.unknown10 = result.unknown20;
  res.unknown38 = result.unknown8c;
  if (result.unknown9c != 0) {
    res.unknown00 |= 1;
  }
  if (result.unknown9d != 0) {
    res.unknown00 |= 4;
  }

  if (!seachNaviMesh(result, 1)) {
    return 3;
  }

  res.unknown34 = result.unknown70;
  res.unknown20 = result.unknown20;
  res.unknown3c = result.unknown8c;
  if (result.unknown9c != 0) {
    res.unknown00 |= 2;
  }
  if ((res.unknown00 & 4) != 0 && !stockWayPointMesh(res, resTable)) {
    return 2;
  }
  return 6;
}

int NvmshAcObjBase::seachWideAreaNaviMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info) {
  NvmshColiResult result;
  res.unknown00 = 0;
  result.m_naviCalcResTbl = resTable;
  result.m_naviCalcResInfo = info;
  if (!seachNaviMesh(result, 0)) {
    return 2;
  }

  res.unknown30 = result.unknown70;
  res.unknown10 = result.unknown20;
  res.unknown38 = result.unknown8c;
  if (result.unknown9c != 0) {
    res.unknown00 |= 1;
  }
  if (result.unknown9d != 0) {
    res.unknown00 |= 4;
  }

  if (!seachWideAreaNaviMesh(result, 1)) {
    return 3;
  }

  res.unknown34 = result.unknown70;
  res.unknown20 = result.unknown20;
  res.unknown3c = result.unknown8c;
  if (result.unknown9c != 0) {
    res.unknown00 |= 2;
  }
  if ((res.unknown00 & 4) != 0 && !stockWayPointMesh(res, resTable)) {
    return 2;
  }
  return 6;
}

bool NvmshAcObjBase::stockWayPointMesh(_NaviTempColiResl &res, _NaviCalcResTbl *resTable) {
  const unknown007 *cell = resTable->unknown190.unknown10 + res.unknown30.unknown00;
  const unknown003 *header = resTable->unknown1b8;
  const _NaviStMeshId &end = res.unknown34;
  if (cell->unknown00[0].unknown00 != end.unknown02 || cell->unknown00[0].unknown01 != end.unknown03 || cell->unknown00[0].unknown02 != end.unknown00) {
    int x = cell->unknown00[0].unknown00 - static_cast<s16>(header->unknown48);
    int y = cell->unknown00[0].unknown01 - (header->unknown48 >> 16);
    if (y <= 4 && x <= 4 && (y | x) >= 0 && resTable->unknown08[y * 5 + x] != nullptr) {
      unknown5a = res.unknown30.unknown00;
      res.unknown30.unknown00 = cell->unknown00[0].unknown02;
      res.unknown30.unknown02 = cell->unknown00[0].unknown00;
      res.unknown30.unknown03 = cell->unknown00[0].unknown01;
      NvmshUtil::getPoliCenter(res.unknown10, resTable->unknown08[y * 5 + x], cell->unknown00[0].unknown02);
      return true;
    }
  }

  if (cell->unknown00[1].unknown00 == end.unknown02 && cell->unknown00[1].unknown01 == end.unknown03 && cell->unknown00[1].unknown02 == end.unknown00) {
    return false;
  }
  int x = cell->unknown00[1].unknown00 - static_cast<s16>(header->unknown48);
  int y = cell->unknown00[1].unknown01 - (header->unknown48 >> 16);
  if (y <= 4 && x <= 4 && (y | x) >= 0 && resTable->unknown08[y * 5 + x] != nullptr) {
    unknown5a = res.unknown30.unknown00;
    res.unknown30.unknown00 = cell->unknown00[1].unknown02;
    res.unknown30.unknown02 = cell->unknown00[1].unknown00;
    res.unknown30.unknown03 = cell->unknown00[1].unknown01;
    NvmshUtil::getPoliCenter(res.unknown10, resTable->unknown08[y * 5 + x], cell->unknown00[1].unknown02);
    return true;
  }
  return false;
}

bool NvmshAcObjBase::seachNaviMesh(NvmshColiResult &result, int index) {
  const unknown027 &param = unknowna0[index];
  result.unknown001(param.m_pos, param.m_height[0], param.m_height[1], param.m_radius, param.m_seachRadius);
  result.unknown002();
  NvmshUtilColi coli;
  // One read for all the flag tests: the game keeps the second index == 0 test on every path.
  const u32 flags = unknown28;
  if (index == 0 && (flags & 0x40000) != 0 && unknown50) {
    const _NaviCalcResTbl *resTable = result.m_naviCalcResTbl;
    if ((flags & 0x1000) == 0) {
      const _NaviStMeshId &first = m_naviStMeshId[unknown52];
      const unknown003 *header = resTable->unknown1b8;
      int x = first.unknown02 - static_cast<s16>(header->unknown48);
      int y = first.unknown03 - (header->unknown48 >> 16);
      if (y <= 4 && x <= 4 && (y | x) >= 0 && resTable->unknown08[y * 5 + x] != nullptr) {
        const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
        const unknown030 *mesh = cell->unknown18 + first.unknown00;
        if ((mesh->unknown01 & 0x20) != 0) {
          bool isSet = false;
          if (unknown50 <= unknown52) {
            unknown5c = unknown5a;
            isSet = true;
          } else {
            // Ruling 8, measured: isRootToWayPoint and calcRootMeshVec walk the same list. One search returning the entry gives 302 against 304 here, 148 against 151 in
            // calcRootMeshVec and other registers in isRootToWayPoint.
            const unknown031 *list = cell->unknown38 + mesh->unknown02;
            int count = list->unknown00;
            const unknown032 *entry = cell->unknown40 + list->unknown02;
            for (int i = 0; i < count; i++, entry++) {
              const unknown007 *pair = &resTable->unknown190.unknown10[entry->unknown02];
              const unknown029 *connect = (entry->unknown00 & 1) == 0 ? &pair->unknown00[0] : &pair->unknown00[1];
              if (connect->unknown00 == m_naviStMeshId[unknown52 + 1].unknown02 && connect->unknown01 == m_naviStMeshId[unknown52 + 1].unknown03 &&
                  connect->unknown02 == m_naviStMeshId[unknown52 + 1].unknown00) {
                coli.unknown7c = entry->unknown02;
                unknown5c = entry->unknown02;
                isSet = true;
                break;
              }
            }
          }
          if (isSet) {
            coli.unknown8b = 1;
            coli.unknown70 = 3.0f;
            coli.unknown7c = unknown5c;
          }
        }
      }
    } else {
      const s16 connect = unknown5c;
      const _NaviStMeshId *id = &m_naviStMeshId[unknown52];
      if (unknown50 > unknown52 + 1) {
        const unknown007 *pair = &resTable->unknown190.unknown10[connect];
        const _NaviStMeshId *next = &m_naviStMeshId[unknown52 + 1];
        if ((pair->unknown00[0].unknown00 == id->unknown02 && pair->unknown00[0].unknown01 == id->unknown03 && pair->unknown00[0].unknown02 == id->unknown00)
                ? (pair->unknown00[1].unknown00 == next->unknown02 && pair->unknown00[1].unknown01 == next->unknown03 && pair->unknown00[1].unknown02 == next->unknown00)
                : (pair->unknown00[1].unknown00 == id->unknown02 && pair->unknown00[1].unknown01 == id->unknown03 && pair->unknown00[1].unknown02 == id->unknown00 &&
                   pair->unknown00[0].unknown00 == next->unknown02 && pair->unknown00[0].unknown01 == next->unknown03 && pair->unknown00[0].unknown02 == next->unknown00)) {
          const _NaviStMeshId start = *next;
          coli.unknown8a = 1;
          coli.unknown3c = start;
        } else {
          const _NaviStMeshId start = *id;
          coli.unknown8a = 1;
          coli.unknown3c = start;
        }
        coli.unknown7c = connect;
        coli.unknown8b = 1;
        coli.unknown70 = 3.0f;
      } else {
        coli.unknown7c = connect;
        coli.unknown3c = *id;
        coli.unknown8a = 1;
        coli.unknown8b = 1;
        coli.unknown70 = 3.0f;
      }
    }
  }
  if (index == 0 && (flags & 8) != 0) {
    coli.unknown38 = unknown100;
    coli.unknown88 = 1;
    if ((flags & 0x10) != 0) {
      coli.unknown60 = mm::Vec3(unknown140, 0.0f, unknown144);
      coli.unknown89 = 1;
    }
  }
  if ((unknown28 & 2) != 0) {
    if (coli.testOldMeshPointRay(&result, &param.unknown00, (unknown28 & (0x400 << index)) != 0)) {
      return true;
    }
    result.unknown002();
  }
  return coli.testPointRadius(&result);
}

bool NvmshAcObjBase::seachWideAreaNaviMesh(NvmshColiResult &result, int index) {
  const unknown027 &param = unknowna0[index];
  result.unknown001(param.m_pos, param.m_height[0], param.m_height[1], param.m_radius, param.m_seachRadius);
  result.unknown002();
  NvmshUtilColi coli;
  if ((unknown28 & 0x40000) != 0) {
    if (index == 0) {
      coli.unknown8b = 1;
      coli.unknown70 = 3.0f;
    } else {
      coli.unknown84 = result.m_naviCalcResTbl->unknown148->unknown44;
      coli.setAttr(true, 0x80);
    }
  }
  if ((unknown28 & 2) != 0) {
    if (coli.testWideAreaOldMeshPointRay(&result, &param.unknown00)) {
      return true;
    }
    result.unknown002();
    if (coli.testOldMeshPointRay(&result, &param.unknown00, (unknown28 & (0x400 << index)) != 0)) {
      return true;
    }
    result.unknown002();
  }
  if (coli.testPointWideArea(&result)) {
    return true;
  }
  result.unknown002();
  return coli.testPointRadius(&result);
}

bool NvmshAcObjBase::seachNaviMesh(NvmshColiResult &result, const _NaviStMeshId &meshId, bool flag, const mm::Vec3 &position, f32 height1, f32 height2, f32 radius, f32 seachRadius) {
  result.unknown001(position, height1, height2, radius, seachRadius);
  result.unknown002();
  NvmshUtilColi coli;
  if ((unknown28 & 2) != 0) {
    if (coli.testOldMeshPointRay(&result, &meshId, flag)) {
      return true;
    }
    result.unknown002();
  }
  return coli.testPointRadius(&result);
}

inline void NvmshAcObjBase::unknown098(NvmshAStarResult &result, _NaviCalcResTbl *resTable, _NaviCalcResInfo *info) {
  result.unknown20 = resTable;
  result.unknown28 = info;
  result.unknown30 = m_naviStMeshId;
  result.unknown3c = (unknown38 - unknown56 * sizeof(u16)) / sizeof(_NaviStMeshId);
  result.unknown40 = unknown66;
}

inline void NvmshAcObjBase::unknown092(const NvmshAStarResult &result) {
  unknown52 = 0;
  unknown50 = result.unknown38;
  unknown5e = result.unknown48;
  unknown54 = 0;
}

int NvmshAcObjBase::findPosRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res) {
  rootReset();
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    return 1;
  }

  NvmshAStarResult result;
  result.unknown00 = res.unknown10;
  result.unknown10 = res.unknown20;
  result.unknown4c = res.unknown30;
  result.unknown50 = res.unknown34;
  unknown098(result, resTable, info);
  NvmshUtilSeach seach;
  if ((unknown28 & 0x20000) != 0) {
    seach.unknown08 = 1;
  }
  if ((unknown28 & 0x40000) != 0) {
    seach.unknown09 = 1;
  }

  if (!seach.seachAStar(&result)) {
    return 4;
  }

  unknown092(result);
  return 1;
}

// Inferred helper: the connection entry of a mesh from its index and the byte its cell holds for it; original name unknown.
static inline int unknown097(const _NaviCalcResTbl *resTable, int index, int local) { return resTable->unknown158[resTable->unknown150[index] * 2 - 1] + local; }

// Each arm reads the byte itself: the game's address add needs it.
int NvmshAcObjBase::getGblConectId(const _NaviCalcResTbl *resTable, _NaviStMeshId id, bool flag, bool seam) {
  const unknown003 *grid = resTable->unknown1b8;
  int index = id.unknown02 + id.unknown03 * grid->unknown00->unknown00;
  u8 local;
  if (!flag) {
    int x = id.unknown02 - grid->unknown48_s16.unknown00;
    int y = id.unknown03 - grid->unknown48_s16.unknown02;
    local = resTable->unknown08[y * 5 + x]->unknown48[id.unknown00];
  } else {
    int x = id.unknown02 - grid->unknown48_s16.unknown00;
    int y = id.unknown03 - grid->unknown48_s16.unknown02;
    const NvmshResObj *cell = unknown096(resTable, x, y);
    local = cell->unknown48[id.unknown00];
  }
  int entry = unknown097(resTable, index, local);
  if (seam) {
    return resTable->unknown188[entry];
  }
  return resTable->unknown180[entry];
}

int NvmshAcObjBase::findConectPosRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res, bool param4) {
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    rootReset();
    conectReset();
    return 1;
  }

  NvmshAStarResult result;
  result.unknown00 = res.unknown10;
  result.unknown4c = res.unknown30;
  unknown098(result, resTable, info);
  const unknown003 *header = resTable->unknown1b8;
  NvmshUtilSeach seach;
  if ((unknown28 & 0x20000) != 0) {
    seach.unknown08 = 1;
  }
  if ((unknown28 & 0x40000) != 0) {
    seach.unknown09 = 1;
  }

  const bool isSkip = unknown56 < 3 && param4;
  if (unknown56 - unknown58 >= 2 && !isSkip) {
    bool isFound = false;
    const int end = unknown56 - 1 > unknown58 + 2 ? unknown58 + 2 : unknown56 - 1;
    int link = unknown62;
    for (int i = unknown58; i < end; i++) {
      const u16 *route = reinterpret_cast<const u16 *>(unknown48);
      const unknown017 &mesh = resTable->unknown160[route[i]];
      const u32 *connections = resTable->unknown168 + mesh.unknown04;
      const u8 *edges = resTable->unknown178 + mesh.unknown08;
      const unknown019 *elements = resTable->unknown170;
      const u32 connection = connections[link];
      const int entry = edges[link];
      const unknown018 &half = static_cast<s32>(connection) < 0 ? elements[connection & 0xfffffff].unknown00[0] : elements[connection & 0xfffffff].unknown00[1];
      if (unknown56 > i + 2) {
        const unknown017 &next = resTable->unknown160[route[i + 1]];
        const u16 target = route[i + 2];
        const u8 *weights = resTable->unknown178 + (next.unknown02 + next.unknown08);
        const int count = next.unknown02;
        if (count != 0) {
          const u32 *words = resTable->unknown168 + next.unknown04;
          int best = 1000000;
          for (int e = 0; e < count; e++) {
            const u32 word = words[e];
            const unknown019 &other = resTable->unknown170[word & 0xfffffff];
            if (other.unknown00[word >> 31].unknown02 == target) {
              const int priority = NvmshUtil::getConectPriIdx(e, entry, count, weights);
              if (best > priority) {
                best = priority;
                link = e;
              }
            }
          }
        }
      }

      const unknown017 &other = resTable->unknown160[half.unknown02];
      if (res.unknown30.unknown02 == other.unknown00 && res.unknown30.unknown03 == other.unknown01 && res.unknown30.unknown00 == half.unknown00) {
        continue;
      }
      const int x = other.unknown00 - static_cast<s16>(header->unknown48);
      const int y = other.unknown01 - (header->unknown48 >> 16);
      if (y > 4 || x > 4 || (y | x) < 0) {
        break;
      }
      const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
      if (cell == nullptr) {
        continue;
      }

      mm::Vec3 center;
      NvmshUtil::getPoliCenter(center, cell, half.unknown00);
      result.unknown10 = center;
      result.unknown50.unknown00 = half.unknown00;
      result.unknown50.unknown02 = other.unknown00;
      result.unknown50.unknown03 = other.unknown01;
      if (!seach.seachAStar(&result)) {
        return 4;
      }

      unknown092(result);
      unknown58 = i + 1;
      unknown62 = link;
      isFound = true;
      if (unknown50 < 21) {
        continue;
      }
      return 1;
    }

    if (isFound || unknown50 != 0) {
      return 1;
    }
  }

  if ((unknown28 & 0x10000) != 0) {
    const int x = res.unknown34.unknown02 - static_cast<s16>(header->unknown48);
    const int y = res.unknown34.unknown03 - (header->unknown48 >> 16);
    if (y > 4 || x > 4 || (y | x) < 0) {
      return 1;
    }
    rootReset();
    conectReset();
  } else {
    rootReset();
    conectReset();
    const int x = res.unknown34.unknown02 - static_cast<s16>(header->unknown48);
    const int y = res.unknown34.unknown03 - (header->unknown48 >> 16);
    if (y > 4 || x > 4 || (y | x) < 0) {
      return 4;
    }
  }

  result.unknown50 = res.unknown34;
  result.unknown10 = res.unknown20;
  if (!seach.seachAStar(&result)) {
    return 4;
  }

  unknown092(result);
  return 1;
}

bool NvmshAcObjBase::checkConectRoot(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res, bool param4, bool param5) {
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    conectReset();
    return true;
  }

  if (getGblConectId(resTable, res.unknown30, false, (unknown28 & 0x40000) != 0) != getGblConectId(resTable, res.unknown34, (unknown28 & 0x10000) != 0, (unknown28 & 0x40000) != 0)) {
    return false;
  }

  NvmshConectResult result;
  result.unknown24 = res.unknown30;
  result.unknown28 = res.unknown34;
  result.unknown00 = resTable;
  result.unknown08 = info;
  result.unknown10 = unknown30;
  result.unknown18 = unknown38;
  NvmshUtilConect seach;
  if ((unknown28 & 0x40000) != 0) {
    seach.unknown09 = 1;
  }

  bool found = param4 ? seach.seachSeamConectAStar(&result, param5) : seach.seachConectAStar(&result, param5);
  if (!found) {
    conectReset();
    return false;
  }

  if (param5) {
    unknown58 = 0;
    unknown56 = result.unknown1c;
    unknown62 = result.unknown20;
    unknown48 = unknown30 + (unknown38 - unknown56 * sizeof(u16));
  }

  return true;
}

// Inferred role: tells whether next is the mesh of that index in the cell of id; original name unknown. Shared by the two edge walks of calcConectOptimization, whose
// compares read the index, then next, then join the coordinates; unknown084 reads next first.
static inline bool unknown099(int mesh, _NaviStMeshId next, _NaviStMeshId id) {
  id.unknown00 = mesh;
  return next.unknown00_u32 == id.unknown00_u32;
}

bool NvmshAcObjBase::calcConectOptimization(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res) {
  if (unknown56 != 0 && unknown50 - unknown52 < 20) {
    if ((unknown28 & 0x10000) != 0 && unknown50 - unknown52 >= 4) {
      const _NaviStMeshId *current = &m_naviStMeshId[unknown52];
      const unknown003 *header = resTable->unknown1b8;
      int y = current->unknown03 - header->unknown48_s16.unknown02;
      int x = current->unknown02 - header->unknown48_s16.unknown00;
      mm::Vec3 center;
      NvmshUtil::getPoliCenter(center, resTable->unknown08[y * 5 + x], current->unknown00);
      const f32 deltaX = center.x - res.unknown10.x;
      const f32 deltaZ = center.z - res.unknown10.z;
      const f32 distance = sqrtf(deltaX * deltaX + deltaZ * deltaZ);

      y = current->unknown03 - header->unknown48_s16.unknown02;
      x = current->unknown02 - header->unknown48_s16.unknown00;
      const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
      const unknown030 *mesh = cell->unknown18 + current->unknown00;
      const _NaviStMeshId &nextId = m_naviStMeshId[unknown52 + 1];
      const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(cell->unknown08 + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
      int link = -1;
      for (int i = 0; i < mesh->unknown00; i++, edge++) {
        if ((edge->unknown02 & 0x4000) == 0) {
          continue;
        }

        u8 cellX = current->unknown02;
        u8 cellY = current->unknown03;
        if ((edge->unknown02 & 0x8000) != 0) {
          int dx;
          int dy;
          NvmshUtil::getConectDirXY(dx, dy, edge);
          const int movedX = cellX + dx;
          const int movedY = cellY + dy;
          if (movedY > 4) {
            continue;
          }
          if (movedX > 4 || (movedY | movedX) < 0) {
            continue;
          }
          cellX = movedX;
          cellY = movedY;
        }
        _NaviStMeshId id;
        id.unknown02 = cellX;
        id.unknown03 = cellY;
        if (unknown099(edge->unknown00, nextId, id)) {
          link = edge->unknown02 & 7;
          break;
        }
      }
      int length = static_cast<int>(distance * 4.0f) + 1;
      const int end = unknown50 - 1;
      int index = unknown52 + 1;
      // One test, then a do/while: as a while loop 246 instructions against 243.
      if (link != -1 && index < end) {
        do {
          const _NaviStMeshId *list = m_naviStMeshId;
          const _NaviStMeshId *target = &list[index];
          const int next = index + 1;
          y = target->unknown03 - header->unknown48_s16.unknown02;
          x = target->unknown02 - header->unknown48_s16.unknown00;
          const NvmshResObj *targetCell = resTable->unknown08[y * 5 + x];
          const unknown030 *targetMesh = targetCell->unknown18 + target->unknown00;
          const int count = targetMesh->unknown00;
          const _NvMhMeshAdjacency *edges = reinterpret_cast<const _NvMhMeshAdjacency *>(targetCell->unknown08 + (targetMesh->unknown04 + count * 4 - 4));
          const _NvMhMeshAdjacency *edge = edges;
          bool isFound = false;
          for (int i = 0; i < targetMesh->unknown00; i++, edge++) {
            if ((edge->unknown02 & 0x4000) == 0) {
              continue;
            }

            _NaviStMeshId id = *target;
            if ((edge->unknown02 & 0x8000) != 0) {
              int dx;
              int dy;
              NvmshUtil::getConectDirXY(dx, dy, edge);
              id.unknown02 += dx;
              id.unknown03 += dy;
            }
            if (unknown099(edge->unknown00, list[next], id)) {
              const u8 *lengths = reinterpret_cast<const u8 *>(edges + count);
              length += lengths[NvmshUtil::NAVI_UTIL_ADJTBL[targetMesh->unknown00 - 3][targetMesh->unknown00 * link + i]];
              if (length > 200) {
                return true;
              }
              link = edge->unknown02 & 7;
              index = next;
              isFound = true;
              break;
            }
          }

          if (!isFound) {
            break;
          }
        } while (index < end);
      }
    }

    return findConectPosRoot(resTable, info, res, false) == 1;
  }

  return true;
}

// Inferred helper; original name unknown. Normalizes like mm::Vec3::unknown001 but the game adds z * z in front of the sum of the other two squares (setMoveVec 0x71008ea608, calcTargetVecColi
// 0x71008ea8d4 and calcTargetVecColiAddPos 0x71008eaaa8); the single-expression form computes z * z first.
static inline void unknown028(mm::Vec3 &vector) {
  f32 sum = vector.x * vector.x + vector.y * vector.y;
  f32 length = sqrtf(vector.z * vector.z + sum);
  if (length <= 0.000001f) {
    vector = mm::Vec3::zero;
  } else {
    vector *= 1.0f / length;
  }
}

void NvmshAcObjBase::calcWayPointMeshVec(const _NaviCalcResTbl *resTable) {
  const unknown007 *connect = resTable->unknown190.unknown10 + unknown5a;
  const unknown016 *wayPoint = resTable->unknown190.unknown08 + unknown5a;
  mm::Vec3 near;
  mm::Vec3 far;
  const unknown029 *cell;
  if (connect->unknown00[0].unknown00 == m_naviStMeshId[unknown52].unknown02 && connect->unknown00[0].unknown01 == m_naviStMeshId[unknown52].unknown03 &&
      connect->unknown00[0].unknown02 == m_naviStMeshId[unknown52].unknown00) {
    near = mm::Vec3(wayPoint->unknown04);
    far = mm::Vec3(wayPoint->unknown10);
    cell = &connect->unknown00[0];
  } else if (!(connect->unknown00[1].unknown00 == m_naviStMeshId[unknown52].unknown02 && connect->unknown00[1].unknown01 == m_naviStMeshId[unknown52].unknown03 &&
               connect->unknown00[1].unknown02 == m_naviStMeshId[unknown52].unknown00)) {
    mm::Vec3 toFirst = unknown110 - mm::Vec3(wayPoint->unknown04);
    mm::Vec3 toSecond = unknown110 - mm::Vec3(wayPoint->unknown10);
    _NaviStMeshId id;
    if (!(toFirst.unknown005(toFirst) >= toSecond.unknown005(toSecond))) {
      id.unknown02 = connect->unknown00[0].unknown00;
      id.unknown03 = connect->unknown00[0].unknown01;
      id.unknown00 = connect->unknown00[0].unknown02;
    } else {
      id.unknown02 = connect->unknown00[1].unknown00;
      id.unknown03 = connect->unknown00[1].unknown01;
      id.unknown00 = connect->unknown00[1].unknown02;
    }

    if (id.unknown00_u32 == m_naviStMeshId[unknown52].unknown00_u32) {
      calcAdjMeshVec(resTable, unknown110, id);
    } else {
      calcNextMeshVec(resTable, unknown110, id);
    }
    return;
  } else {
    near = mm::Vec3(wayPoint->unknown10);
    far = mm::Vec3(wayPoint->unknown04);
    cell = &connect->unknown00[1];
  }

  mm::Vec3 diff = unknown110 - near;
  mm::Vec3 closest;
  mm::Vec3 point;
  // The game holds 0x41735c28, the square of 1.3f * 3.0f; 3.9f squared gives 0x41735c2a. The factors are inferred.
  if (!(diff.unknown005(diff) <= (1.3f * 3.0f) * (1.3f * 3.0f))) {
    NvmshUtil::getPosCenterToLine(closest, unknown110, near, far, 0.0f, 1.0f);
    mm::Vec3 dir = near - far;
    f32 length = sqrtf(dir.unknown005(dir));
    dir *= 1.0f / length;
    dir += dir;
    point.x = closest.x + dir.x;
    point.y = dir.y + closest.y;
    point.z = dir.z + closest.z;
    mm::Vec3 rest = point - far;
    if (sqrtf(rest.unknown005(rest)) >= length) {
      calcTargetVecLine(unknown110, near);
    } else {
      calcTargetVecLine(unknown110, point);
    }
  } else {
    _NaviStMeshId id;
    id.unknown02 = cell->unknown00;
    id.unknown03 = cell->unknown01;
    id.unknown00 = cell->unknown02;
    if (id.unknown00_u32 == m_naviStMeshId[unknown50 - 1].unknown00_u32) {
      calcTargetVecLine(unknown110, unknown120);
    } else if (id.unknown00_u32 == m_naviStMeshId[unknown52].unknown00_u32) {
      calcAdjMeshVec(resTable, unknown110, id);
    } else {
      calcNextMeshVec(resTable, unknown110, id);
    }
  }
}

void NvmshAcObjBase::setMoveVec(const mm::Vec3 &vector) {
  f32 dot = m_moveVec.x * vector.x + m_moveVec.z * vector.z;
  static const f32 limit = cosf(0.50265485f);
  if (dot < limit) {
    mm::Vec3 delta = vector * 0.25f;
    m_moveVec.x = delta.x + m_moveVec.x;
    m_moveVec.y = delta.y + m_moveVec.y;
    m_moveVec.z = delta.z + m_moveVec.z;
    unknown028(m_moveVec);
  } else {
    m_moveVec = vector;
  }
}

void NvmshAcObjBase::calcTargetVecLine(const mm::Vec3 &start, const mm::Vec3 &end) {
  mm::Vec3 dir;
  dir.x = end.x - start.x;
  dir.y = end.y - start.y;
  dir.z = end.z - start.z;
  if ((unknown10 & 0x10) == 0) {
    if (fabsf(dir.x) <= 0.001f && fabsf(dir.z) <= 0.001f && fabsf(dir.y) <= 0.001f) {
      dir = mm::Vec3(0.0f, 0.0f, 1.0f);
    } else {
      dir.unknown001();
    }
  } else {
    if (fabsf(dir.x) <= 0.001f && fabsf(dir.z) <= 0.001f) {
      dir = mm::Vec3(0.0f, 0.0f, 1.0f);
    } else {
      dir.y = 0.0f;
      dir.unknown001();
    }
  }
  setMoveVec(dir);
}

// Ruling 8: the direction block (zero-length test, flattened unknown001) is written out in calcTargetVecLine, calcTargetVecColi and calcTargetVecColiAddPos: a helper for it gives 88 instructions
// against 86 in calcTargetVecLine and one differing row (the fadd operand order of the length) in the other two; one helper for the whole body of the two Coli functions, taking the flags and the
// source of the final y, gives 114 and 116 instructions against 117.
void NvmshAcObjBase::calcTargetVecColi(const mm::Vec3 &start, const mm::Vec3 &end) {
  mm::Vec3 dir;
  dir.x = end.x - start.x;
  dir.y = end.y - start.y;
  dir.z = end.z - start.z;
  if (fabsf(dir.x) <= 0.001f && fabsf(dir.z) <= 0.001f) {
    dir = mm::Vec3(0.0f, 0.0f, 1.0f);
  } else {
    dir.y = 0.0f;
    dir.unknown001();
  }

  if ((unknown10 & 0x10) == 0) {
    dir.y = end.y - start.y;
    dir.x = dir.x + dir.x;
    dir.z = dir.z + dir.z;
    unknown028(dir);
  }

  setMoveVec(dir);
}

void NvmshAcObjBase::calcTargetVecColiAddPos(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Vec3 &addPos) {
  mm::Vec3 dir;
  dir.x = end.x - start.x;
  dir.y = end.y - start.y;
  dir.z = end.z - start.z;
  if (fabsf(dir.x) <= 0.001f && fabsf(dir.z) <= 0.001f) {
    dir = mm::Vec3(0.0f, 0.0f, 1.0f);
  } else {
    dir.y = 0.0f;
    dir.unknown001();
  }

  if ((unknown10 & 0x10) == 0) {
    dir.y = addPos.y - start.y;
    dir.x = dir.x + dir.x;
    dir.z = dir.z + dir.z;
    unknown028(dir);
  }

  setMoveVec(dir);
}

// Inferred role: edge of the mesh of current whose connection leads to next, or -1; original name unknown.
static inline int unknown084(const _NaviStMeshId &current, const _NaviStMeshId &next, const _NvMhMeshAdjacency *edges, u16 num) {
  for (int e = 0; e < num; e++, edges++) {
    if ((edges->unknown02 & 0x4000) == 0) {
      continue;
    }

    _NaviStMeshId id = current;
    if ((edges->unknown02 & 0x8000) != 0) {
      int dx;
      int dy;
      NvmshUtil::getConectDirXY(dx, dy, edges);
      id.unknown02 += dx;
      id.unknown03 += dy;
    }
    id.unknown00 = edges->unknown00;
    if (next.unknown00_u32 == id.unknown00_u32) {
      return e;
    }
  }
  return -1;
}

void NvmshAcObjBase::calcAdjMeshVec(const _NaviCalcResTbl *resTable, const mm::Vec3 &position, const _NaviStMeshId &meshId) {
  const _NaviStMeshId &nextId = m_naviStMeshId[unknown52 + 1];
  const NvmshResObj *cell = unknown095(resTable, meshId);
  const unknown030 *mesh = cell->unknown18 + meshId.unknown00;
  const u8 *image = cell->unknown08;
  const int count = mesh->unknown00;
  const _NvMhMeshAdjacency *edge = reinterpret_cast<const _NvMhMeshAdjacency *>(image + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
  int index = 0;
  for (int e = 0; e < count; e++, edge++) {
    if ((edge->unknown02 & 0x4000) != 0 && edge->unknown00 == nextId.unknown00) {
      if ((edge->unknown02 & 0x8000) != 0) {
        int dx;
        int dy;
        NvmshUtil::getConectDirXY(dx, dy, edge);
        if (dx + meshId.unknown02 == nextId.unknown02 && dy + meshId.unknown03 == nextId.unknown03) {
          index = e;
          break;
        }
      } else if (meshId.unknown02 == nextId.unknown02 && meshId.unknown03 == nextId.unknown03) {
        index = e;
        break;
      }
    }
  }
  const u16 *indices = reinterpret_cast<const u16 *>(image + mesh->unknown04);

  const unknown033 *vertices = cell->unknown20;
  const unknown001 *header = cell->unknown10;
  mm::Vec3 begin;
  unknown094(begin, header, vertices[indices[index]]);
  mm::Vec3 end;
  unknown094(end, header, vertices[indices[(index + 1) % count]]);
  mm::Vec3 target;
  NvmshUtil::getPosCenterToXZLineLength(target, position, begin, end, 2.0f);
  if (unknown52 + 2 < unknown50) {
    int next = unknown084(nextId, m_naviStMeshId[unknown52 + 2], reinterpret_cast<const _NvMhMeshAdjacency *>(image + (mesh->unknown04 + mesh->unknown00 * 4 - 4)), count);
    if (next != -1) {
      mm::Vec3 nextBegin;
      mm::Vec3 nextEnd;
      mm::Vec3 nextTarget;
      unknown094(nextBegin, header, vertices[indices[next]]);
      unknown094(nextEnd, header, vertices[indices[(next + 1) % count]]);
      NvmshUtil::getPosCenterToXZLineLength(nextTarget, position, nextBegin, nextEnd, 2.0f);
      nextBegin.x = nextTarget.x - position.x;
      nextBegin.y = nextTarget.y - position.y;
      nextBegin.z = nextTarget.z - position.z;
      if (NvmshUtil::getSubLineToLine(position, nextBegin, begin, end)) {
        target = nextTarget;
      }
    }
  }
  if ((unknown10 & 0x10) == 0 && (unknown28 & 0x1000) == 0) {
    target.y = position.y;
  }
  calcTargetVecColi(unknown110, target);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// World position of a mesh vertex for the centre of calcNextMeshVec (0x71008eb748), which multiplies the scale in front of the vertex, unlike unknown094. Tried without it: written in place (338
// instructions against 340), unknown094 (339), the operator+ of mm::Vec3 (333) and a value helper shaped like the one of NvmshUtil::getPoliCenter (336).
static void getCentroidVertex(mm::Vec3 &pos, const unknown001 *header, unknown033 vertex) {
  const mm::Vec3 local = header->unknown68 * mm::Vec3(vertex.unknown00, vertex.unknown02, vertex.unknown04);
  const mm::Vec3 origin(header->unknown5c, header->unknown60, header->unknown64);
  pos.x = origin.x + local.x;
  pos.y = origin.y + local.y;
  pos.z = origin.z + local.z;
}

void NvmshAcObjBase::calcNextMeshVec(const _NaviCalcResTbl *resTable, const mm::Vec3 &position, const _NaviStMeshId &meshId) {
  const _NaviStMeshId &current = m_naviStMeshId[unknown52];
  const NvmshResObj *cell = unknown095(resTable, current);
  const unknown030 *mesh = cell->unknown18 + current.unknown00;
  const unknown033 *vertices = cell->unknown20;
  const u8 *data = cell->unknown08;
  const u16 *indices = reinterpret_cast<const u16 *>(data + mesh->unknown04);
  const unknown001 *header = cell->unknown10;
  const int num = mesh->unknown00;
  f32 inverse = 1.0f / num;

  mm::Vec3 center;
  getCentroidVertex(center, header, vertices[indices[0]]);
  center *= inverse;
  mm::Vec3 sum = center;
  for (int i = 1; i < num; i++) {
    getCentroidVertex(center, header, vertices[indices[i]]);
    center *= inverse;
    sum += center;
  }

  mm::Vec3 begin;
  mm::Vec3 end;
  mm::Vec3 direction;
  direction.x = sum.x - position.x;
  direction.y = sum.y - position.y;
  direction.z = sum.z - position.z;
  center = sum;
  const _NvMhMeshAdjacency *edges = reinterpret_cast<const _NvMhMeshAdjacency *>(data + (mesh->unknown04 + mesh->unknown00 * 4 - 4));
  int edge = -1;
  // s64: with an int counter the game's compare of e + 1 and the separate extension of next do not appear.
  for (s64 e = 0; e < num; e++, edges++) {
    if ((edges->unknown02 & 0x4000) == 0) {
      continue;
    }

    unknown094(begin, header, vertices[indices[e]]);
    int next = e + 1;
    unknown094(end, header, vertices[indices[e + 1 == num ? 0 : next]]);
    if (NvmshUtil::getSubLineToLine(position, direction, begin, end)) {
      NvmshUtil::getPosCenterToXZLineLength(center, position, begin, end, 2.0f);
      edge = e;
      break;
    }
  }

  if (edge != -1 && unknown52 + 1 < unknown50) {
    const _NaviStMeshId &next = m_naviStMeshId[unknown52 + 1];
    int nextEdge = unknown084(current, next, reinterpret_cast<const _NvMhMeshAdjacency *>(data + (mesh->unknown04 + mesh->unknown00 * 4 - 4)), num);
    if (nextEdge != -1) {
      mm::Vec3 nextBegin;
      unknown094(nextBegin, header, vertices[indices[nextEdge]]);
      mm::Vec3 nextEnd;
      unknown094(nextEnd, header, vertices[indices[(nextEdge + 1) % num]]);
      mm::Vec3 target;
      NvmshUtil::getPosCenterToXZLineLength(target, position, nextBegin, nextEnd, 2.0f);
      direction.x = target.x - position.x;
      direction.y = target.y - position.y;
      direction.z = target.z - position.z;
      if (NvmshUtil::getSubLineToLine(position, direction, begin, end)) {
        NvmshUtilColi coli;
        if (coli.testMeshVectorRay(resTable, meshId, next, position, target)) {
          center = target;
        }
      }
    }
  }

  if ((unknown10 & 0x10) == 0 && (unknown28 & 0x1000) == 0) {
    center.y = position.y;
  }
  calcTargetVecColi(unknown110, center);
}

void NvmshAcObjBase::calcMoveVecRay(_NaviCalcResTbl *resTable, _NaviCalcResInfo *info, const _NaviTempColiResl &res) {
  if (m_moveSpd <= 0.0f) {
    unknown0c = 0;
    return;
  }

  if ((unknown28 & 0x1000) != 0) {
    unknown0c = 1;
    return;
  }

  if ((unknown28 & 0x400) != 0) {
    unknown0c = 0;
    return;
  }

  mm::Vec3 target = m_moveVec * m_moveSpd;
  target.x = res.unknown10.x + target.x;
  target.y = res.unknown10.y + target.y;
  target.z = res.unknown10.z + target.z;
  const _NaviStMeshId &begin = res.unknown30;
  _NaviStMeshId next;
  if (unknown52 == unknown50) {
    next = begin;
  } else {
    _NaviStMeshId root = m_naviStMeshId[unknown52];
    if (begin.unknown00_u32 == root.unknown00_u32) {
      next = m_naviStMeshId[unknown52 + 1];
    } else {
      next = root;
    }
  }

  NvmshUtilColi coli;
  unknown0c = coli.testMeshVectorRay(resTable, begin, next, res.unknown10, target);
}

void NvmshAcObjBase::calcRootMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  if ((unknown28 & 0x1000) != 0) {
    calcWayPointMeshVec(resTable);
    return;
  }

  if ((unknown28 & 0x400) != 0) {
    if (res.unknown38 <= 0.2f * 0.2f) {
      calcCenterMeshVec(resTable, res);
    } else {
      calcTargetVecLine(unknown110, res.unknown10);
    }
    return;
  }

  if ((unknown28 & 0x40000) != 0 && unknown52 + 1 < unknown50) {
    const _NaviStMeshId &first = m_naviStMeshId[unknown52];
    const NvmshResObj *cell = unknown095(resTable, first);
    const unknown030 *mesh = cell->unknown18 + first.unknown00;
    if ((mesh->unknown01 & 0x20) != 0) {
      const unknown031 *list = cell->unknown38 + mesh->unknown02;
      int count = list->unknown00;
      const unknown032 *entry = cell->unknown40 + list->unknown02;
      for (int i = 0; i < count; i++, entry++) {
        const unknown007 *pair = &resTable->unknown190.unknown10[entry->unknown02];
        const unknown029 *connect = (entry->unknown00 & 1) == 0 ? &pair->unknown00[0] : &pair->unknown00[1];
        if (connect->unknown00 == m_naviStMeshId[unknown52 + 1].unknown02 && connect->unknown01 == m_naviStMeshId[unknown52 + 1].unknown03 &&
            connect->unknown02 == m_naviStMeshId[unknown52 + 1].unknown00) {
          const unknown016 *wayPoint = &resTable->unknown190.unknown08[entry->unknown02];
          mm::Vec3 target;
          if ((entry->unknown00 & 1) != 0) {
            target = mm::Vec3(wayPoint->unknown04);
          } else {
            target = mm::Vec3(wayPoint->unknown10);
          }
          calcTargetVecLine(unknown110, target);
          return;
        }
      }
    }
  }

  if (res.unknown30.unknown00_u32 == m_naviStMeshId[unknown52].unknown00_u32) {
    calcAdjMeshVec(resTable, res.unknown10, res.unknown30);
  } else {
    calcNextMeshVec(resTable, res.unknown10, res.unknown30);
  }
}

bool NvmshAcObjBase::checkConectChacheRoot(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  const _NaviStMeshId &beginId = res.unknown30;
  const _NaviStMeshId &endId = res.unknown34;
  bool isFailed = false;
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    if ((unknown28 & 0x1000) != 0) {
      calcTargetVecLine(unknown110, res.unknown20);
    } else {
      calcTargetVecColiAddPos(unknown110, res.unknown20, res.unknown10);
    }
  } else if (unknown56 != 0) {
    const _NaviStMeshId &current = m_naviStMeshId[unknown52];
    if (beginId.unknown00_u32 != current.unknown00_u32 && (unknown28 & 0x1000) == 0) {
      isFailed = !checkChacheRoot(resTable, res.unknown10, beginId, current, 0.0f, 1.0f, false);
    }

    // The connection entry of the end mesh, as getGblConectId computes it.
    // Ruling 8: the first arm is written out: with unknown095, which reads both cell bytes itself and so loads them apart, 262 words differ. A helper for the three lines of local, index and
    // entry which takes the cell and the id gives 165 differing words; only unknown097 is shared.
    const unknown003 *grid = resTable->unknown1b8;
    const NvmshResObj *cell;
    if ((unknown28 & 0x10000) == 0) {
      int x = endId.unknown02 - grid->unknown48_s16.unknown00;
      int y = endId.unknown03 - grid->unknown48_s16.unknown02;
      cell = resTable->unknown08[y * 5 + x];
    } else {
      int x = endId.unknown02 - static_cast<s16>(grid->unknown48);
      int y = endId.unknown03 - (grid->unknown48 >> 16);
      cell = unknown096(resTable, x, y);
    }
    int local = cell->unknown48[endId.unknown00];
    int index = grid->unknown00->unknown00 * endId.unknown03 + endId.unknown02;
    int entry = unknown097(resTable, index, local);
    int last = reinterpret_cast<const u16 *>(unknown48)[unknown56 - 1];
    calcRootMeshVec(resTable, res);
    if (entry != last) {
      isFailed = true;
    }
  } else if (unknown52 == unknown50) {
    isFailed = !checkChacheRoot(resTable, res.unknown10, res.unknown20, beginId, endId, 0.0f, 1.0f, false);
    if ((unknown28 & 0x1000) != 0) {
      calcTargetVecLine(unknown110, unknown120);
    } else {
      calcTargetVecColiAddPos(unknown110, res.unknown20, res.unknown10);
    }
  } else {
    if (beginId.unknown00_u32 != m_naviStMeshId[unknown52].unknown00_u32 && (unknown28 & 0x1000) == 0) {
      isFailed = !checkChacheRoot(resTable, res.unknown10, beginId, m_naviStMeshId[unknown52], 0.0f, 1.0f, false);
    }
    if (endId.unknown00_u32 != m_naviStMeshId[unknown50 - 1].unknown00_u32) {
      isFailed |= !checkChacheRoot(resTable, res.unknown20, endId, m_naviStMeshId[unknown50 - 1], 0.0f, 1.0f, false);
    }
    calcRootMeshVec(resTable, res);
  }
  return !isFailed;
}

void NvmshAcObjBase::calcRootOptimization(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res, bool flag) {
  if ((unknown28 & 0x400) != 0) {
    return;
  }
  if (res.unknown30.unknown00_u32 == res.unknown34.unknown00_u32) {
    rootReset();
    conectReset();
    return;
  }
  if (unknown50 == 0) {
    return;
  }

  if ((unknown28 & 0x1000) != 0) {
    if (unknown52 + 1 < unknown50) {
      const unknown007 *cell = resTable->unknown190.unknown10 + unknown5a;
      const _NaviStMeshId &current = m_naviStMeshId[unknown52];
      const _NaviStMeshId &next = m_naviStMeshId[unknown52 + 1];
      if (cell->unknown00[0].unknown00 == current.unknown02 && cell->unknown00[0].unknown01 == current.unknown03 && cell->unknown00[0].unknown02 == current.unknown00) {
        if (cell->unknown00[1].unknown00 == next.unknown02 && cell->unknown00[1].unknown01 == next.unknown03 && cell->unknown00[1].unknown02 == next.unknown00) {
          unknown52++;
          createPosRootReadInfo(resTable);
        }
      } else if (cell->unknown00[1].unknown00 == current.unknown02 && cell->unknown00[1].unknown01 == current.unknown03 && cell->unknown00[1].unknown02 == current.unknown00 &&
                 cell->unknown00[0].unknown00 == next.unknown02 && cell->unknown00[0].unknown01 == next.unknown03 && cell->unknown00[0].unknown02 == next.unknown00) {
        unknown52++;
        createPosRootReadInfo(resTable);
      }
    }
    return;
  }

  if (flag) {
    bool isFound = false;
    for (unknown54 = 1; unknown54 <= 24; unknown54++) {
      int index = unknown52 + unknown54;
      if (index >= unknown50) {
        if (checkChacheRoot(resTable, res.unknown10, res.unknown20, res.unknown30, res.unknown34, 0.05f, 0.95f, (unknown28 & 0x20000) != 0)) {
          rootReset();
          isFound = false;
        }
        break;
      }
      if ((unknown28 & 0x40000) != 0 && isRootToWayPoint(resTable, m_naviStMeshId[index - 1], m_naviStMeshId[index])) {
        break;
      }
      if (checkChacheRoot(resTable, res.unknown10, res.unknown30, m_naviStMeshId[index], 0.05f, 0.95f, (unknown28 & 0x20000) != 0)) {
        isFound = true;
        unknown52 = index;
      }
    }
    if (isFound) {
      createPosRootReadInfo(resTable);
    }
    unknown54 = 0;
  } else {
    if (++unknown54 > 24) {
      unknown54 = 1;
    }
    int index = unknown52 + unknown54;
    if (index >= unknown50) {
      unknown54 = 0;
      if (checkChacheRoot(resTable, res.unknown10, res.unknown20, res.unknown30, res.unknown34, 0.05f, 0.95f, (unknown28 & 0x20000) != 0)) {
        rootReset();
      }
      return;
    }
    if ((unknown28 & 0x40000) != 0 && isRootToWayPoint(resTable, m_naviStMeshId[index - 1], m_naviStMeshId[index])) {
      unknown54 = 0;
      return;
    }
    if (checkChacheRoot(resTable, res.unknown10, res.unknown30, m_naviStMeshId[index], 0.05f, 0.95f, (unknown28 & 0x20000) != 0)) {
      unknown52 = index;
      createPosRootReadInfo(resTable);
    }
  }
}

void NvmshAcObjBaseDef::release() { unknown10 = 0; }

NvmshAcObjBaseDef::~NvmshAcObjBaseDef() { release(); }

// Inferred helper: sets or clears one state bit of the flags and clears the dependent bits with the mask; original name unknown.
static inline void unknown023(u32 &flags, bool set, u32 bit, u32 mask) {
  if (set) {
    if ((flags & bit) == 0) {
      flags = (flags & mask) | bit;
    }
  } else if ((flags & bit) != 0) {
    flags &= mask;
  }
}

// Each mask is the one of resetCache with the bit of the state it sets cleared as well.
void NvmshAcObjBaseDef::stateUpdate() {
  if (m_meshNum != unknown64) {
    m_meshNum = unknown64;
    resetCache();
  }

  unknown023(unknown28, (unknown10 & 8) != 0, 0x8000, 0xff4f63e0);
  unknown023(unknown28, (unknown10 & 4) != 0, 0x10000, 0xff4ee3e0);
  unknown023(unknown28, (unknown10 & 0x20) != 0, 0x20000, 0xff4de3e0);
  unknown023(unknown28, (unknown10 & 0x40) != 0, 0x40000, 0xff4be3e0);

  if ((unknown28 & 4) != 0) {
    mm::Vec3 diff = unknown130 - unknown110;
    if (diff.unknown005(diff) >= 16.0f) {
      unknown28 &= ~0x901c00;
      unknown5f = 0;
    }
  }
}

void NvmshAcObjBaseDef::calcColiState(bool &unknown1, bool &unknown2, const _NaviTempColiResl &res) {
  if ((unknown28 & 1) != 0 && unknowna0[0].unknown00.unknown00_u32 != res.unknown30.unknown00_u32) {
    unknown1 = true;
  }

  if ((unknown28 & 0x200000) != 0) {
    if (unknowna0[0].unknown00.unknown00_u32 == res.unknown30.unknown00_u32 && unknowna0[1].unknown00.unknown00_u32 == res.unknown34.unknown00_u32) {
      unknown2 = true;
      unknown5f++;
      if (unknown5f >= 0x4a) {
        unknown28 &= ~0x200000;
        unknown5f = 0;
      }
    } else {
      unknown28 &= ~0x200000;
    }
  }

  if ((unknown28 & 4) != 0) {
    mm::Vec3 diff = unknown130 - unknown110;
    if ((unknown28 & 8) == 0) {
      if (diff.unknown005(diff) <= 1.0f) {
        unknown61++;
        if (unknown61 >= 0x1f) {
          unknown61 = 0;
          unknown100 = unknowna0[0].unknown00;
          unknown28 |= 8;
          mm::Vec3 dir(res.unknown10.x - unknown110.x, 0.0f, res.unknown10.z - unknown110.z);
          if (fabsf(dir.x) >= 0.05f || fabsf(dir.z) >= 0.05f) {
            unknown28 |= 0x18;
            dir.unknown001();
            unknown140 = dir.x;
            unknown144 = dir.z;
          } else {
            unknown140 = 0.0f;
            unknown144 = 0.0f;
          }
        } else {
          unknown28 &= ~0x18;
        }
      } else {
        unknown28 &= ~0x18;
        unknown61 = 0;
      }
    } else {
      unknown61++;
      if (unknown61 >= 0x10) {
        unknown28 &= ~0x18;
        unknown61 = 0;
      }
    }
  } else {
    unknown61 = 0;
    unknown28 = (unknown28 & ~0x1c) | 4;
  }

  unknown130 = unknown110;
  createColiParmsInfo(res);
  if ((unknown28 & 0x1000) != 0) {
    unknown1 = true;
  }
}

bool NvmshAcObjBaseDef::update(bool &unknown, NvmshResMan *resMan, bool param3) {
  if ((unknown65 & 1) != 0) {
    unknown65 = 0;
    unknown08 = 0;
    unknown0c = 0;
    return true;
  }
  if ((unknown10 & 2) == 0) {
    unknown08 = 0;
    unknown0c = 0;
    return false;
  }

  unknown110 = unknowna0[0].m_pos;
  unknown120 = unknowna0[1].m_pos;
  if ((resMan->unknown16a4 & 2) == 0) {
    unknown08 = 5;
    resetCache();
    rootReset();
    conectReset();
    unknown5f = 0;
    unknown60 = 0;
    unknown61 = 0;
    unknown0c = 1;
    calcTargetVecLine(unknown110, unknown120);
    return false;
  }

  stateUpdate();
  int layer = getMeshNum();
  _NaviCalcResTbl *resTable = &resMan->m_naviCalcResTbl[layer];
  _NaviCalcResInfo *info = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ea)];
  _NaviTempColiResl res;
  int result;
  if ((unknown28 & 0x10000) == 0) {
    result = seachNaviMesh(res, resTable, info);
  } else {
    result = seachWideAreaNaviMesh(res, resTable, info);
  }
  if (result != 6) {
    resetCache();
    unknown08 = result;
    rootReset();
    conectReset();
    unknown5f = 0;
    unknown60 = 0;
    unknown61 = 0;
    calcTargetVecLine(unknown110, unknown120);
    unknown0c = 0;
    return false;
  }

  bool needsOptimization = false;
  bool endOnly = false;
  calcColiState(needsOptimization, endOnly, res);
  if ((unknown28 & 0x100000) != 0) {
    bool valid = checkPosRootReadInfo(resTable);
    if (valid) {
      if (needsOptimization) {
        calcRootOptimization(resTable, res, true);
      }
      bool found;
      if ((unknown28 & 0x18000) != 0) {
        found = checkConectChacheRoot(resTable, res) && calcConectOptimization(resTable, info, res);
      } else {
        found = checkChacheRoot(resTable, res);
      }
      if (found) {
        if (!needsOptimization) {
          calcRootOptimization(resTable, res, false);
        }
        unknown5f = 0;
        calcMoveVecRay(resTable, info, res);
        unknown08 = 1;
        return false;
      }
      unknown5f++;
      if (unknown5f < 20 || !param3) {
        calcMoveVecRay(resTable, info, res);
        unknown08 = 1;
        return false;
      }
    }
    unknown28 &= ~0x901c00;
    unknown5f = 0;
  }

  if (endOnly) {
    calcTargetVecLine(unknown110, res.unknown20);
    unknown08 = 4;
    unknown0c = 0;
    return false;
  }

  if (!param3) {
    unknown28 &= ~0x901c00;
    unknown5f = 0;
    calcTargetVecLine(unknown110, unknown120);
    unknown08 = 1;
    unknown0c = 0;
    return false;
  }

  unknown = true;
  if ((unknown28 & 0x10000) != 0) {
    if (checkConectRoot(resTable, info, res, false, true)) {
      rootReset();
      if (findConectPosRoot(resTable, info, res, true) == 1) {
        if ((unknown28 & 0x1000) != 0) {
          calcWayPointOptimization(resTable);
        }
        calcNextVec(resTable, res);
        calcMoveVecRay(resTable, info, res);
        unknown28 |= 0x100000;
        unknown08 = 1;
        return false;
      }
    }
  } else if ((unknown28 & 0x8000) != 0) {
    if (checkConectRoot(resTable, info, res, true, true)) {
      rootReset();
      if (findConectPosRoot(resTable, info, res, true) == 1) {
        if ((unknown28 & 0x1000) != 0) {
          calcWayPointOptimization(resTable);
        }
        calcNextVec(resTable, res);
        calcMoveVecRay(resTable, info, res);
        unknown28 |= 0x100000;
        unknown08 = 1;
        return false;
      }
    }
  } else if (checkConectRoot(resTable, info, res, true, false) && findPosRoot(resTable, info, res) == 1) {
    if ((unknown28 & 0x1000) != 0) {
      calcWayPointOptimization(resTable);
    }
    calcNextVec(resTable, res);
    unknown28 |= 0x100000;
    unknown08 = 1;
    calcMoveVecRay(resTable, info, res);
    return false;
  }

  unknown28 |= 0x200000;
  calcTargetVecLine(unknown110, res.unknown20);
  unknown08 = 4;
  unknown0c = 0;
  unknown5f = 0;
  rootReset();
  conectReset();
  return false;
}

NvmshAcObjBaseGbl::~NvmshAcObjBaseGbl() {}

bool NvmshAcObjBaseGbl::coliTest(mm::Vec3 &position, NvmshResMan *resMan, const mm::Vec3 &beginPos, const mm::Vec3 &endPos) {
  unknown50 = 0;
  _NaviCalcResTbl *resTable = &resMan->m_naviCalcResTbl[getMeshNum()];
  if (resTable->unknown00 == 0) {
    unknown28 &= ~1;
    return false;
  }

  _NaviCalcResInfo *info = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ec)];
  if (!checkPosRootReadInfo(resTable)) {
    unknown28 &= ~1;
  }

  NvmshColiResult result;
  result.m_naviCalcResTbl = resTable;
  result.m_naviCalcResInfo = info;
  if (seachNaviMesh(result, unknowna0[0].unknown00, (unknown28 & 0x400) != 0, beginPos, unknowna0[0].m_height[0], unknowna0[0].m_height[1], unknowna0[0].m_radius, unknowna0[0].m_seachRadius)) {
    unknown28 = result.unknown9c == 0 ? unknown28 & ~0x400 : unknown28 | 0x400;
    unknowna0[0].m_pos = result.unknown20;
    unknowna0[0].unknown00 = result.unknown70;
    if (!seachNaviMesh(result, unknowna0[1].unknown00, (unknown28 & 0x400) != 0, endPos, unknowna0[1].m_height[0], unknowna0[1].m_height[1], unknowna0[1].m_radius, unknowna0[1].m_seachRadius)) {
      unknown28 &= ~1;
      return false;
    }

    unknown28 |= 1;
    unknown28 = result.unknown9c == 0 ? unknown28 & ~0x800 : unknown28 | 0x800;
    unknowna0[1].unknown00 = result.unknown70;
    unknowna0[1].m_pos = result.unknown20;
    position = result.unknown20;
    if (unknowna0[0].unknown00.unknown00 == unknowna0[1].unknown00.unknown00 && unknowna0[0].unknown00.unknown02 == unknowna0[1].unknown00.unknown02 &&
        unknowna0[0].unknown00.unknown03 == unknowna0[1].unknown00.unknown03) {
      return true;
    }

    NvmshAStarResult route;
    unknown098(route, resTable, info);
    route.unknown4c = unknowna0[0].unknown00;
    route.unknown50 = unknowna0[1].unknown00;
    route.unknown00 = unknowna0[0].m_pos;
    route.unknown10 = unknowna0[1].m_pos;
    NvmshUtilSeach seach;
    if ((unknown10 & 0x20) != 0) {
      seach.unknown08 = 1;
    }
    if (seach.seachAStar(&route)) {
      unknown50 = route.unknown38;
    }
    return true;
  }

  unknown28 &= ~1;
  return false;
}

// The game's body is the same as NvmshAcObjBase::workReset.
void NvmshAcObjBaseGbl::release() { workReset(); }

bool NvmshAcObjBaseGbl::update(bool &unknown, NvmshResMan *resMan, bool param3) {
  m_meshNum = unknown64;
  if ((unknown65 & 1) != 0) {
    unknown65 = 0;
    return true;
  }

  return false;
}

} // namespace navi
