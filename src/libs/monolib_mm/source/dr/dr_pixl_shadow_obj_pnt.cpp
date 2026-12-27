#include "dr/dr_pixl_shadow_obj_pnt.h"

#include "dr/dr_light_obj.h"
#include "dr/dr_mdo_shd_pxl_wrk_tex.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

namespace ml {
class DrMan;

DrPixlShadowObjPnt::DrPixlShadowObjPnt(DrMan *man, int index) : DrPixlShadowObj(man, 2, index) {}

DrPixlShadowObjPnt::~DrPixlShadowObjPnt() {
  m_cGLibDblUniformBlock.release();
  delete m_drPixlShadowObj;
}

void DrPixlShadowObjPnt::update() {
  DrLightObjPnt *light = static_cast<DrLightObjPnt *>(m_drLightObj);
  unknown50 &= ~(FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1 | FLAG_UNKNOWN_3 | FLAG_UNKNOWN_4 | FLAG_UNKNOWN_5 | FLAG_UNKNOWN_6);
  getLightMatrix(unknown60, light->m_pos, light->m_pos + mm::Vec3(0.0f, 0.0f, 1.0f), mm::Vec3(0.0f, 1.0f, 0.0f));
  f32 offset = 0.5f / m_mdoShdPxlWrkTex->unknown800 + 0.5f;
  unknown120 = mm::Mat44(0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, offset, offset, 0.0f, 1.0f);
  unknowne0 = unknown60;
  unknowna0 = unknown60;
  unknown120 = unknowna0 * unknown120;
  m_drCalcClipWorkSphere.setSphereWork(light->m_pos, light->m_size, unknown48);
  if (m_drPixlShadowObj != nullptr) {
    m_drPixlShadowObj->update();
  }
}

bool DrPixlShadowObjPnt::dispChk() { return !m_drLightObj->isCullON(); }

bool DrPixlShadowObjPnt::clipChk(const mm::Vec3 &position, f32 value, bool flag) { return m_drCalcClipWorkSphere.clipTest(position, value); }

int DrPixlShadowObjPnt::clipTypeChk(const mm::Vec3 &position, f32 value) { return m_drCalcClipWorkSphere.clipTypeTest(position, value); }

} // namespace ml
