#include "navi/nvmsh_acc_util.h"

#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_manager.h"
#include "navi/nvmsh_res_man.h"
#include "navi/nvmsh_util.h"
#include "types.h"

namespace navi {

NvmshAccUtil::NvmshAccUtil() {
  unknown00 = mm::mtl::PtrSingleton<NvmshManager>::get();
  m_avoidAttr = false;
}

void NvmshAccUtil::setAvoidAttr(bool value) { m_avoidAttr = value; }

bool NvmshAccUtil::testNaviColi(mm::Vec3 &position, const mm::Vec3 &target, float radius, float height, int layer) { return testNaviColiRange(position, target, 0.01f, radius, height, layer); }

bool NvmshAccUtil::testNaviColiRange(mm::Vec3 &position, const mm::Vec3 &target, float radius, float height, float range, int layer) {
  NvmshColiResult result;
  result.unknown001(target, height, range, radius, 0.0f);
  result.unknown002();
  NvmshResMan *resMan = unknown00->unknown50;
  result.m_naviCalcResTbl = &resMan->m_naviCalcResTbl[layer];
  result.m_naviCalcResInfo = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ec)];
  NvmshUtilColi util;
  if (m_avoidAttr) {
    util.setAttr(false, 1);
  }
  if (util.testPointRadius(&result)) {
    position = result.unknown20;
    return true;
  }
  return false;
}

int NvmshAccUtil::testNaviRandRange(mm::Vec3 &position, const mm::Vec3 &target, float radius, float randRange, float height, float range, int layer) {
  NvmshColiResult result;
  result.unknown003(target, height, range);
  NvmshResMan *resMan = unknown00->unknown50;
  result.m_naviCalcResTbl = &resMan->m_naviCalcResTbl[layer];
  result.m_naviCalcResInfo = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ec)];
  NvmshUtilColi util;
  if (m_avoidAttr) {
    util.setAttr(false, 1);
  }
  util.testPointRay(&result);
  return 0;
}

int NvmshAccUtil::checkNaviFindPos(const mm::Vec3 &position, float height, float range, float radius, float seachRadius, const mm::Vec3 &target, float targetHeight, float targetRange,
                                   float targetRadius, float targetSeachRadius, int layer) {
  NvmshColiResult result;
  NvmshResMan *resMan = unknown00->unknown50;
  _NaviCalcResTbl *tables = resMan->m_naviCalcResTbl;
  _NaviCalcResTbl *resTable = &tables[layer];
  _NaviCalcResInfo *info = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ec)];
  result.m_naviCalcResTbl = resTable;
  result.m_naviCalcResInfo = info;
  result.unknown001(position, height, range, radius, seachRadius);
  result.unknown002();
  NvmshConectResult conect;
  NvmshUtilColi util;
  if (m_avoidAttr) {
    util.setAttr(false, 1);
  }
  if (!util.testPointRadius(&result)) {
    return 4;
  }
  conect.unknown24 = result.unknown70;
  result.unknown001(target, targetHeight, targetRange, targetRadius, targetSeachRadius);
  result.unknown002();
  if (!util.testPointRadius(&result)) {
    return 5;
  }
  conect.unknown28 = result.unknown70;
  if (tables[layer].unknown150 == nullptr || conect.unknown24.unknown00_u32 == conect.unknown28.unknown00_u32) {
    return 3;
  }
  if (NvmshAcObjBase::getGblConectId(resTable, conect.unknown24, false, false) != NvmshAcObjBase::getGblConectId(resTable, conect.unknown28, false, false)) {
    return 6;
  }
  conect.unknown00 = resTable;
  conect.unknown08 = info;
  NvmshUtilConect seach;
  if (seach.seachSeamConectAStar(&conect, false)) {
    return 3;
  }
  return 6;
}

int NvmshAccUtil::testNaviStraightLine(mm::Vec3 &position, const mm::Vec3 &start, const mm::Vec3 &end, float height, float range, int layer) {
  NvmshColiResult result;
  result.unknown003(start, height, range);
  NvmshResMan *resMan = unknown00->unknown50;
  result.m_naviCalcResTbl = &resMan->m_naviCalcResTbl[layer];
  result.m_naviCalcResInfo = &resMan->m_naviCalcResInfo[static_cast<s16>(resMan->unknown16ec)];
  NvmshUtilColi util;
  if (m_avoidAttr) {
    util.setAttr(false, 1);
  }
  if (util.testPointRay(&result)) {
    mm::Vec3 hit;
    switch (util.testMeshVectorRay(hit, &result, result.unknown70, result.unknown20, end)) {
    case 2:
      position = end;
      return 2;
    case 1:
      position = hit;
      return 1;
    default:
      position = start;
      break;
    }
  }
  return 0;
}

// Returns true when the position is inside the axis-aligned read range, whose maximum corner is unknown20 and whose
// minimum corner is unknown30.
bool NvmshAccUtil::isNaviMeshReadRange(const mm::Vec3 &position) {
  NvmshResMan *resMan = unknown00->unknown50;
  if ((resMan->unknown16a4 & 2) == 0) {
    return true;
  }

  const unknown003 *range = resMan->unknown16c8;
  if (range->unknown20.x < position.x) {
    return false;
  }
  if (range->unknown30.x > position.x) {
    return false;
  }
  if (range->unknown20.z < position.z) {
    return false;
  }
  if (range->unknown30.z > position.z) {
    return false;
  }
  return true;
}

bool NvmshAccUtil::isNaviMeshReadCheck(const mm::Vec3 &position) {
  NvmshResMan *resMan = unknown00->unknown50;
  if ((resMan->unknown16a4 & 2) == 0) {
    return true;
  }

  const unknown003 *range = resMan->unknown16c8;
  if (!(range->unknown20.x < position.x) && !(range->unknown30.x > position.x) && !(range->unknown20.z < position.z) && !(range->unknown30.z > position.z)) {
    f32 scaledX = (position.x - range->unknown30.x) * range->unknown44;
    f32 scaledZ = (position.z - range->unknown30.z) * range->unknown44;
    int x = static_cast<int>(scaledX);
    int y = static_cast<int>(scaledZ);
    if (x >= 0 && y >= 0) {
      if (x < 5 && y < 5 && resMan->m_naviCalcResTbl->unknown08[y * 5 + x] != nullptr) {
        return true;
      }
    }
  }
  return false;
}

} // namespace navi
