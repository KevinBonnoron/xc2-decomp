#include "dr/dr_res_mdo_seam_wrk_light.h"

#include "dr/dr_environment_man.h"
#include "dr/dr_environment_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_mdo_seam_parm_read.h"
#include "dr/dr_res_mdo_seam_res.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/reference_object.h"

namespace ml {

f32 DrResMdoSeamWrkLight::SEAM_LIGHT_READ_CHECK = 5.0f;

DrResMdoSeamWrkLight::DrResMdoSeamWrkLight()
    : unknown08(nullptr), unknown10(nullptr), m_drEnvironmentObj(nullptr), m_drResMdoSeamMemObj(nullptr), unknown30(0), unknown34(0), unknown38(0), unknown3a(0) {}

DrResMdoSeamWrkLight::~DrResMdoSeamWrkLight() { release(); }

void DrResMdoSeamWrkLight::objLgtRelease() { mm::mtl::safeRelease(m_drEnvironmentObj); }

void DrResMdoSeamWrkLight::release() {
  objLgtRelease();
  m_drResMdoSeamMemObj = nullptr;
  unknown3a = 0;
}

void DrResMdoSeamWrkLight::delCall() {
  objLgtRelease();
  unknown3a |= 1;
}

bool DrResMdoSeamWrkLight::update(const DrResMdoSeamParmRead *parmRead, const u32 *gblIdx, bool isOpen) {
  if (unknown3a & 1) {
    return true;
  }
  if (m_drEnvironmentObj == nullptr) {
    unknown38 = 0;
    return false;
  }
  u16 index = m_mdsSeamLgtMapData->unknown20;
  if (isOpen || (index != 0 && ML_BIT_TEST(gblIdx, index))) {
    delCall();
    return false;
  }
  if (unknown38 >= 20) {
    unknown38 = 20;
    delCall();
    return false;
  } else {
    bool isOut = false;
    for (int axis = 0; axis < 3; axis++) {
      if (m_mdsSeamLgtMapData->unknown00[axis] + SEAM_LIGHT_READ_CHECK < (&parmRead->unknown50.x)[axis] ||
          m_mdsSeamLgtMapData->unknown0c[axis] - SEAM_LIGHT_READ_CHECK > (&parmRead->unknown50.x)[axis]) {
        isOut = true;
        break;
      }
    }
    if (isOut) {
      for (int i = 0; i < parmRead->unknown40; i++) {
        int axis;
        for (axis = 0; axis < 3; axis++) {
          if (m_mdsSeamLgtMapData->unknown00[axis] + SEAM_LIGHT_READ_CHECK < (&parmRead->unknown10[i].x)[axis] ||
              m_mdsSeamLgtMapData->unknown0c[axis] - SEAM_LIGHT_READ_CHECK > (&parmRead->unknown10[i].x)[axis]) {
            break;
          }
        }
        if (axis == 3) {
          isOut = false;
          break;
        }
      }
    }
    if (m_drResMdoSeamMemObj->unknown24 & 2) {
      changeMemCall();
    }
    if (isOut) {
      unknown38++;
      return false;
    }
  }
  unknown38 = 0;
  return false;
}

void DrResMdoSeamWrkLight::setupWork(const MdsSeamLgtMapData *data) {
  m_drEnvironmentObj = DrMan::getIns()->m_drEnvironmentMan->createObj(m_drResMdoSeamMemObj->m_buffer);
  m_mdsSeamLgtMapData = data;
  unknown38 = 0;
  unknown3a = 0;
  unknown34 = data->unknown1c;
}

void DrResMdoSeamWrkLight::changeMemCall() {
  if (m_drEnvironmentObj != nullptr) {
    m_drEnvironmentObj->changeMemCall(m_drResMdoSeamMemObj->m_buffer);
  }
}

} // namespace ml
