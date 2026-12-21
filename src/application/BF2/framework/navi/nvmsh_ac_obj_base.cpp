#include "navi/nvmsh_ac_obj_base.h"

#include <math.h>

#include "navi/nvmsh_res_obj.h"
#include "navi/nvmsh_util.h"

namespace navi {

// The statement order is the one that gives the game's store schedule here and in the copies inlined into the NvmshAcObjBaseDef and NvmshAcObjBaseGbl constructors. The vectors are assigned per
// component: with Vec3 assignments the inlined body is long enough for the base vtable store to escape dead store elimination (memdep scan limit of 100 instructions).
NvmshAcObjBase::NvmshAcObjBase() {
  unknown20 = nullptr;
  unknown28 = 0;
  unknown30 = nullptr;
  unknown38 = 0;
  unknown54 = 0;
  unknown5e = 0;
  unknown65 = 0;
  unknowna0[0].m_height[0] = 3.0f;
  unknowna0[0].m_height[1] = 20.0f;
  unknowna0[0].m_radius = 1.0f;
  unknowna0[0].m_seachRadius = 3.0f;
  unknowna0[1].m_height[0] = 3.0f;
  unknowna0[1].m_height[1] = 20.0f;
  unknowna0[1].m_radius = 1.0f;
  unknowna0[0].m_pos.x = 0.0f;
  unknowna0[0].m_pos.y = 0.0f;
  unknowna0[0].m_pos.z = 0.0f;
  unknowna0[1].m_seachRadius = 3.0f;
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
  unknown18 = nullptr;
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

bool NvmshAcObjBase::isRootToWayPoint(const _NaviCalcResTbl *resTable, const _NaviStMeshId &first, const _NaviStMeshId &second) {
  const unknown003 *header = resTable->unknown1b8;
  int x = first.unknown02 - header->unknown48_s16.unknown00;
  int y = first.unknown03 - header->unknown48_s16.unknown02;
  const NvmshResObj *cell = resTable->unknown08[y * 5 + x];
  const unknown030 *mesh = cell->unknown18 + first.unknown00;
  if ((mesh->unknown01 & 0x20) != 0) {
    const unknown031 *list = cell->unknown38 + mesh->unknown02;
    int count = list->unknown00;
    const unknown032 *entry = cell->unknown40 + list->unknown02;
    for (int i = 0; i < count; i++, entry++) {
      const unknown007 *pair = &resTable->unknown190.unknown10[entry->unknown02];
      const unknown029 *connect = &pair->unknown00[0];
      if ((entry->unknown00 & 1) != 0) {
        connect = &pair->unknown00[1];
      }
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
void NvmshAcObjBase::resetCache() { unknown28 &= 0xff4fe3e0; }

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

void NvmshAcObjBase::calcCenterMeshVec(const _NaviCalcResTbl *resTable, const _NaviTempColiResl &res) {
  const unknown003 *header = resTable->unknown1b8;
  int x = res.unknown30.unknown02 - header->unknown48_s16.unknown00;
  int y = res.unknown30.unknown03 - header->unknown48_s16.unknown02;
  mm::Vec3 center;
  NvmshUtil::getPoliCenter(center, resTable->unknown08[y * 5 + x], res.unknown30.unknown00);
  calcTargetVecLine(unknown110, center);
}

bool NvmshAcObjBase::checkPosRootReadInfo(const _NaviCalcResTbl *resTable) const {
  for (int i = 0; i < unknown5e; i++) {
    int x = unknown66[i].unknown00 - static_cast<s16>(resTable->unknown1b8->unknown48);
    int y = unknown66[i].unknown01 - (resTable->unknown1b8->unknown48 >> 16);
    if (y > 4 || x > 4 || (y | x) < 0 || resTable->unknown08[y * 5 + x] == nullptr) {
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
    if (connect->unknown00[1].unknown00 != root[1].unknown02 || connect->unknown00[1].unknown01 != root[1].unknown02 || connect->unknown00[1].unknown02 != root[1].unknown02) {
      return;
    }
  } else if (connect->unknown00[0].unknown00 != root[1].unknown02 || connect->unknown00[0].unknown01 != root[1].unknown02 || connect->unknown00[0].unknown02 != root[1].unknown02) {
    return;
  }

  unknown52 = 1;
  createPosRootReadInfo(resTable);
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
  result.unknown20 = resTable;
  result.unknown28 = info;
  result.unknown30 = m_naviStMeshId;
  result.unknown3c = (unknown38 - unknown56 * sizeof(u16)) / sizeof(_NaviStMeshId);
  result.unknown40 = unknown66;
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

  unknown52 = 0;
  unknown50 = result.unknown38;
  unknown5e = result.unknown48;
  unknown54 = 0;
  return 1;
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
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z >= 16.0f) {
      unknown28 &= 0xff6fe3ff;
      unknown5f = 0;
    }
  }
}

NvmshAcObjBaseGbl::~NvmshAcObjBaseGbl() {}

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
