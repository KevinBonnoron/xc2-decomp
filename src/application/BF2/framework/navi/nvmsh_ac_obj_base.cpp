#include "navi/nvmsh_ac_obj_base.h"

namespace navi {

const mm::Vec3 &NvmshAcObjBase::getMoveVec() const { return m_moveVec; }

void NvmshAcObjBase::setBeginPos(const mm::Vec3 &position) { m_beginPos = position; }

void NvmshAcObjBase::setEndPos(const mm::Vec3 &position) { m_endPos = position; }

void NvmshAcObjBase::setBeginRadius(f32 radius) { m_beginRadius = radius; }

void NvmshAcObjBase::setEndRadius(f32 radius) { m_endRadius = radius; }

void NvmshAcObjBase::setBeginSeachRadius(f32 radius) { m_beginSeachRadius = radius; }

void NvmshAcObjBase::setEndSeachRadius(f32 radius) { m_endSeachRadius = radius; }

void NvmshAcObjBase::setBeginHeight(f32 param1, f32 param2) {
  m_beginHeight[0] = param1;
  m_beginHeight[1] = param2;
}

void NvmshAcObjBase::setEndHeight(f32 param1, f32 param2) {
  m_endHeight[0] = param1;
  m_endHeight[1] = param2;
}

void NvmshAcObjBase::setMeshNum(int num) { unknown64 = num > 0; }

int NvmshAcObjBase::getMeshNum() const { return m_meshNum; }

void NvmshAcObjBase::setMoveSpd(f32 speed) { m_moveSpd = speed; }

// The game resets these fields in this order.
void NvmshAcObjBase::workReset() {
  unknown0c = 0;
  unknown10 = 0x18;
  unknown28 = 0;
  unknown5c = 0xffff;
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

// Marks the read info for a rebuild when the first root mesh starts at a connect cell, or when the first two roots
// match the two cells of one connect entry.
void NvmshAcObjBase::calcWayPointOptimization(_NaviCalcResTbl *resTable) {
  const _NaviStMeshId *root = m_naviStMeshId;
  const unknown007 *connect = resTable->unknown190.unknown10 + unknown5a;
  if (connect->unknown00 == root[0].unknown02 && connect->unknown01 == root[0].unknown02 && connect->unknown02 == root[0].unknown02) {
    if (connect->unknown04 != root[1].unknown02 || connect->unknown05 != root[1].unknown02 || connect->unknown06 != root[1].unknown02) {
      return;
    }
  } else if (connect->unknown00 != root[1].unknown02 || connect->unknown01 != root[1].unknown02 || connect->unknown02 != root[1].unknown02) {
    return;
  }

  unknown52 = 1;
  createPosRootReadInfo(resTable);
}

void NvmshAcObjBaseDef::release() { unknown10 = 0; }

NvmshAcObjBaseDef::~NvmshAcObjBaseDef() { release(); }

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
