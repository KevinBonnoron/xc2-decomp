#include "navi/nvmsh_acc_util.h"

#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_manager.h"
#include "navi/nvmsh_res_man.h"

namespace navi {

NvmshAccUtil::NvmshAccUtil() {
  unknown00 = mm::mtl::PtrSingleton<NvmshManager>::get();
  m_avoidAttr = false;
}

void NvmshAccUtil::setAvoidAttr(bool value) { m_avoidAttr = value; }

bool NvmshAccUtil::testNaviColi(mm::Vec3 &position, const mm::Vec3 &target, float radius, float height, int layer) { return testNaviColiRange(position, target, 0.01f, radius, height, layer); }

// Returns true when the position is inside the axis-aligned read range, whose maximum corner is at 0x20/0x28 and whose
// minimum is at 0x30/0x38.
bool NvmshAccUtil::isNaviMeshReadRange(const mm::Vec3 &position) {
  NvmshResMan *resMan = unknown00->unknown50;
  if ((resMan->unknown16a4 & 2) == 0) {
    return true;
  }

  const unknown003 *range = resMan->unknown16c8;
  if (range->unknown20 < position.x) {
    return false;
  }
  if (range->unknown30 > position.x) {
    return false;
  }
  if (range->unknown28 < position.z) {
    return false;
  }
  if (range->unknown38 > position.z) {
    return false;
  }
  return true;
}

} // namespace navi
