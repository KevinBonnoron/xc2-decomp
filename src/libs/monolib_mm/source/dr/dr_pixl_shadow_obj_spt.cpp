#include "dr/dr_pixl_shadow_obj_spt.h"

#include <math.h>

#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

namespace ml {

DrPixlShadowObjSpt::DrPixlShadowObjSpt(DrMan *man) : DrPixlShadowObj(man, 1, 0) {
  m_parmTbl[3] = 1.0f;
  m_parmTbl[2] = 1.0f;
  m_parmTbl[1] = 1.0f;
  m_parmTbl[0] = 1.0f;
  unknown220[0] = 1.0f;
  unknown220[1] = 1.0f;
  unknown220[2] = -1.0f;
  unknown22c = {-1.0f, 4.0f};
}

DrPixlShadowObjSpt::~DrPixlShadowObjSpt() {
  m_cGLibDblUniformBlock.release();
  delete m_drPixlShadowObj;
}

bool DrPixlShadowObjSpt::dispChk() { return (unknown50 & FLAG_UNKNOWN_1) != 0; }

bool DrPixlShadowObjSpt::clipChk(const mm::Vec3 &position, f32 value, bool flag) {
  if (unknown22c.y < value) {
    return false;
  }
  return m_drCalcClipWorkCone.clipTest(position, value);
}

int DrPixlShadowObjSpt::clipTypeChk(const mm::Vec3 &position, f32 value) {
  if (unknown22c.y < value) {
    return 0;
  }
  return m_drCalcClipWorkCone.clipTypeTest(position, value);
}

// 0x7100867b64. The point goes through the light view projection matrix (Mat44::unknown023: `(x * m00 + y * m10 + z * m20) + m30`); the extents are the
// diagonal of unknowne0 (0xe0 and 0xf4) times the radius, divided by |z| when that is above 1. The bit 6 flag is set only when the cone test ran (0x7100867ca4).
bool DrPixlShadowObjSpt::setSptCalcPos(const mm::Vec3 &position, f32 value) {
  if (unknown22c.y < value) {
    return false;
  }
  if (!(unknown50 & FLAG_UNKNOWN_3)) {
    return false;
  }
  if (unknown50 & FLAG_UNKNOWN_5) {
    if (!m_drCalcClipWorkCone.clipTest(position, value)) {
      return false;
    }
    mm::Vec3 pos = unknowna0.unknown023(position);
    f32 extentX = unknowne0.rows[0][0] * value;
    f32 extentY = unknowne0.rows[1][1] * value;
    f32 scale = 1.0f;
    f32 depth = fabsf(pos.z);
    if (depth > 1.0f) {
      scale = 1.0f / depth;
    }
    f32 maxX = (pos.x + extentX) * scale;
    f32 maxY = (pos.y + extentY) * scale;
    f32 minX = (pos.x - extentX) * scale;
    f32 minY = (pos.y - extentY) * scale;
    if (unknown220[0] < maxX) {
      unknown220[0] = maxX;
    }
    if (unknown220[1] < maxY) {
      unknown220[1] = maxY;
    }
    if (unknown220[2] > minX) {
      unknown220[2] = minX;
    }
    if (unknown22c.x > minY) {
      unknown22c.x = minY;
    }
    unknown50 |= FLAG_UNKNOWN_6;
  }
  return true;
}

void DrPixlShadowObjSpt::renderLight() {}

void DrPixlShadowObjSpt::stockTile() {
  // The local places the load of m_drLightObj before the load of m_hybridLight, as the game does (0x7100867ce8); in one expression the
  // call target is loaded first (9 instructions).
  DrLightObjSpt *light = static_cast<DrLightObjSpt *>(m_drLightObj);
  m_drMan->m_drShdMan->m_drShdLgtMan->m_hybridLight->stockSptList(light);
}

const f32 *DrPixlShadowObjSpt::getParmTbl() const { return m_parmTbl; }

// 0x7100867a10. Ruling 2 / P2: the two extents are computed before the stores, as the game does (the two `fsub` at 0x7100867ac4 and 0x7100867ac8 sit
// before the first store of the table); computed where they are used the function is 18 rows off, and with the stores in the order [1] [3] [2] [0]
// the 1/width division moves above them.
void DrPixlShadowObjSpt::afterUpdate() {
  if (unknown50 & FLAG_UNKNOWN_6) {
    unknown50 |= FLAG_UNKNOWN_1;
    f32 *buff = static_cast<f32 *>(m_cGLibDblUniformBlock.getBuff());
    grlib::ShdMat44TransposeMat34(buff, unknown120);
    if (unknown220[0] > 1.0f) {
      unknown220[0] = 1.0f;
    }
    if (unknown220[1] > 1.0f) {
      unknown220[1] = 1.0f;
    }
    if (unknown220[2] < -1.0f) {
      unknown220[2] = -1.0f;
    }
    if (unknown22c.x < -1.0f) {
      unknown22c.x = -1.0f;
    }
    f32 width = unknown220[0] - unknown220[2];
    f32 height = unknown220[1] - unknown22c.x;
    m_parmTbl[0] = 1.0f / unknown170;
    m_parmTbl[1] = -unknown220[2];
    m_parmTbl[2] = -unknown22c.x;
    m_parmTbl[3] = -1.0f;
    m_parmTbl[4] = 1.0f / width * 2.0f;
    m_parmTbl[5] = 1.0f / height * 2.0f;
    grlib::ShdF32SetF32Array(buff + 12, m_parmTbl, 8);
    m_cGLibDblUniformBlock.updateData();
  }
}

} // namespace ml
