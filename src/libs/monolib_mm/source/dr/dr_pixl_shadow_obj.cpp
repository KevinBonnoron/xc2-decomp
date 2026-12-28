#include "dr/dr_pixl_shadow_obj.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_shd_pxl_wrk_tex.h"
#include "dr/dr_pixl_man.h"
#include "grlib/cglib_gpu_cache.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_dbl.h"
#include "mm_math/mm_vec3_na.h"

namespace ml {

DrPixlShadowObj::DrPixlShadowObj(DrMan *man, int type, int index)
    : unknown48(index), unknown4a(0), unknown4c(type), unknown50(0), unknown170(5.0f), unknown174(0.0001f), m_drMan(man), m_drPixlShadowObj(nullptr) {}

void DrPixlShadowObj::afterUpdate() {}

bool DrPixlShadowObj::dispChk() { return true; }

void DrPixlShadowObj::renderLight() {}

void DrPixlShadowObj::debugInfo() {}

void DrPixlShadowObj::stockTile() {}

void DrPixlShadowObj::update() {}

bool DrPixlShadowObj::clipChk(const mm::Vec3 &position, f32 value, bool flag) { return true; }

int DrPixlShadowObj::clipTypeChk(const mm::Vec3 &position, f32 value) { return 0; }

bool DrPixlShadowObj::setSptCalcPos(const mm::Vec3 &position, f32 value) { return true; }

const f32 *DrPixlShadowObj::getParmTbl() const { return unknown60.rows[0]; }

void DrPixlShadowObj::createWork(DrLightObj *light, int index, MdoShdPxlWrkTex *work) {
  m_mdoShdPxlWrkTex = work;
  unknown4a = index;
  m_drLightObj = light;
  m_cGLibDblUniformBlock.release();
  if (unknown4c == 1) {
    m_cGLibDblUniformBlock.setup(0x50);
  } else {
    m_cGLibDblUniformBlock.setup(0x40);
  }
}

void DrPixlShadowObj::releaseWork() { m_cGLibDblUniformBlock.release(); }

void DrPixlShadowObj::setInstSelMapShadow(bool value) {
  if (value) {
    unknown50 |= 4;
  } else {
    unknown50 &= ~4;
  }
}

void DrPixlShadowObj::renderSetup() {
  if (!(unknown50 & 1)) {
    m_mdoShdPxlWrkTex->clearDepth(false);
    m_drMan->m_drAPCache->shadowBegin();
    DrAPGxType::beginShadow();
    m_drMan->m_drPixlMan->unknown858 = 0;
    m_mdoShdPxlWrkTex->setRenderTarget();
    m_drMan->m_drCalcMan->m_drCalcViewWork->shadowBegin(unknown60);
    unknown50 |= 1;
  }
}

bool DrPixlShadowObj::renderEnd() {
  if (unknown50 & 1) {
    grlib::CGLibGPUCache::depthInvalidate(*m_mdoShdPxlWrkTex->unknown120);
    DrAPGxType::endShadow();
    m_drMan->m_drCalcMan->shadowEnd();
    return true;
  }
  return false;
}

void DrPixlShadowObj::getScaleTranslateToFit(mm::Mat44 *mat, const mm::Vec3 &max, const mm::Vec3 &min) {
  mat->rows[0][0] = 2.0f / (max.x - min.x);
  mat->rows[1][0] = 0.0f;
  mat->rows[2][0] = 0.0f;
  mat->rows[3][0] = -(max.x + min.x) / (max.x - min.x);
  mat->rows[0][1] = 0.0f;
  mat->rows[1][1] = 2.0f / (max.y - min.y);
  mat->rows[2][1] = 0.0f;
  mat->rows[3][1] = -(max.y + min.y) / (max.y - min.y);
  mat->rows[0][2] = 0.0f;
  mat->rows[1][2] = 0.0f;
  mat->rows[2][2] = 2.0f / (max.z - min.z);
  mat->rows[3][2] = -(max.z + min.z) / (max.z - min.z);
  mat->rows[0][3] = 0.0f;
  mat->rows[1][3] = 0.0f;
  mat->rows[2][3] = 0.0f;
  mat->rows[3][3] = 1.0f;
}

// 1.0.0: 0x710085e754, 179 instructions. `side` and `top` are declared before `forward`: SROA creates the phis of the normalisations in the order of the allocas, which gives the rank of the
// components of `forward` that the game's operand order of the cross product needs (with `forward` declared first the products `up.y * forward.z` and `up.y * forward.x` are swapped).
void DrPixlShadowObj::getLightMatrix(mm::Mat44 &matrix, const mm::Vec3 &position, const mm::Vec3 &target, const mm::Vec3 &up) {
  mm::Vec3 side;
  mm::Vec3 top;
  mm::Vec3 forward = position - target;
  forward.unknown001();
  side.unknown004(up, forward);
  side.unknown001();
  top.unknown004(forward, side);
  top.unknown001();
  matrix.unknown027(side, top, forward, position);
}

void DrPixlShadowObj::getLightMatrix(mm::Mat44d &matrix, const mm::Vec3d &position, const mm::Vec3d &target, const mm::Vec3d &up) {
  mm::Vec3d forward = position - target;
  mm::Vec3d::unknown001(forward);
  mm::Vec3d side = mm::Vec3d::unknown002(up, forward);
  mm::Vec3d::unknown001(side);
  mm::Vec3d top = mm::Vec3d::unknown002(forward, side);
  mm::Vec3d::unknown001(top);
  matrix.rows[0][0] = side.x;
  matrix.rows[0][1] = top.x;
  matrix.rows[0][2] = forward.x;
  matrix.rows[0][3] = 0.0;
  matrix.rows[1][0] = side.y;
  matrix.rows[1][1] = top.y;
  matrix.rows[1][2] = forward.y;
  matrix.rows[1][3] = 0.0;
  matrix.rows[2][0] = side.z;
  matrix.rows[2][1] = top.z;
  matrix.rows[2][2] = forward.z;
  matrix.rows[2][3] = 0.0;
  matrix.rows[3][0] = -(side.x * position.x + side.y * position.y + side.z * position.z);
  matrix.rows[3][1] = -(top.x * position.x + top.y * position.y + top.z * position.z);
  matrix.rows[3][2] = -(forward.x * position.x + forward.y * position.y + forward.z * position.z);
  matrix.rows[3][3] = 1.0;
}

// Inferred role: orthographic projection with the depth origin in the middle; original name unknown.
static void unknown001(mm::Mat44 &matrix, f32 left, f32 right, f32 bottom, f32 top, f32 nearClip, f32 farClip) {
  f32 width = right - left;
  f32 height = top - bottom;
  f32 range = farClip - nearClip;
  matrix.rows[0][0] = 2.0f / width;
  matrix.rows[1][1] = 2.0f / height;
  f32 x = -(right + left) / width;
  f32 y = -(top + bottom) / height;
  f32 z = -1.0f / range;
  matrix.rows[0][1] = 0.0f;
  matrix.rows[0][2] = 0.0f;
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][0] = 0.0f;
  matrix.rows[1][2] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][0] = 0.0f;
  matrix.rows[2][1] = 0.0f;
  matrix.rows[3][0] = x;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][3] = 1.0f;
  matrix.rows[3][2] = 0.0f;
  matrix.rows[3][1] = y;
  matrix.rows[2][2] = z;
}

f32 DrPixlShadowObj::getNormalMatrix(const mm::Vec3 &direction, const mm::Vec3 &max, const mm::Vec3 &min, f32 nearDistance, f32 farDistance, f32 depth) {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 tanY = sinf(viewWork->unknown4c4 * 0.5f);
  f32 tanX = tanY / viewWork->unknown4c0;
  const mm::Mat44 &view = viewWork->unknown00;
  mm::Vec3 directions[4];
  for (int i = 0; i < 4; i++) {
    f32 scaleX = (i & 1) ? -tanX : tanX;
    f32 scaleY = (i & 2) ? -tanY : tanY;
    f32 x = view.rows[0][0] * scaleX + view.rows[1][0] * scaleY - view.rows[2][0];
    f32 y = view.rows[0][1] * scaleX + view.rows[1][1] * scaleY - view.rows[2][1];
    f32 z = view.rows[0][2] * scaleX + view.rows[1][2] * scaleY - view.rows[2][2];
    directions[i].z = z;
    directions[i].y = y;
    directions[i].x = x;
  }
  mm::Vec3 points[8];
  for (int i = 0; i < 4; i++) {
    points[i] = directions[i] * nearDistance;
    points[i] += viewWork->unknown400;
  }
  for (int i = 0; i < 4; i++) {
    points[i + 4] = directions[i] * farDistance;
    points[i + 4] += viewWork->unknown400;
  }
  mm::Vec3 high(-10000.0f, -10000.0f, -10000.0f);
  mm::Vec3 low(10000.0f, 10000.0f, 10000.0f);
  for (const mm::Vec3 *point = points; point != points + 8; point++) {
    high.x = point->x > high.x ? point->x : high.x;
    low.x = point->x < low.x ? point->x : low.x;
    high.y = point->y > high.y ? point->y : high.y;
    low.y = point->y < low.y ? point->y : low.y;
    high.z = point->z > high.z ? point->z : high.z;
    low.z = point->z < low.z ? point->z : low.z;
  }
  mm::Vec3 hi;
  mm::Vec3 lo;
  hi.x = max.x < high.x ? max.x : high.x;
  lo.x = min.x > low.x ? min.x : low.x;
  hi.y = max.y < high.y ? max.y : high.y;
  lo.y = min.y > low.y ? min.y : low.y;
  hi.z = max.z < high.z ? max.z : high.z;
  lo.z = min.z > low.z ? min.z : low.z;
  mm::Vec3 center = (hi + lo) * 0.5f;
  mm::Vec3 diff = center - hi;
  f32 radius = mm::max(sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z), 1.0f);
  f32 steps = radius * 5.0f;
  f32 whole = static_cast<f32>(static_cast<s32>(steps));
  f32 ceiled = steps > whole ? whole + 1.0f : whole;
  radius = ceiled * 0.2f;
  getLightMatrix(unknown60, center - direction, center, mm::Vec3(0.0f, 0.0f, 1.0f));
  mm::Vec3 origin = unknown60.unknown023(mm::Vec3(0.0f, 0.0f, 0.0f));
  f32 size = radius + radius;
  f32 texel = size / m_mdoShdPxlWrkTex->unknown800;
  mm::Vec3 snapped(
      texel * static_cast<f32>(static_cast<s32>(origin.x / texel)), texel * static_cast<f32>(static_cast<s32>(origin.y / texel)), texel * static_cast<f32>(static_cast<s32>(origin.z / texel)));
  mm::Mat44 inverse;
  inverse = unknown60;
  inverse.unknown012();
  center -= inverse.unknown023(snapped);
  getLightMatrix(unknown60, center - depth * direction, center, mm::Vec3(0.0f, 0.0f, 1.0f));
  unknown001(unknowne0, -radius, radius, -radius, radius, -depth, depth);
  return size;
}

void DrPixlShadowObj::getViewFrustumWorldCoord(mm::Vec3 *corners, const mm::Mat44 &matrix) {
  static mm::Vec3 max(1.0f, 1.0f, 1.0f);
  static mm::Vec3 min(-1.0f, -1.0f, -1.0f);
  corners[0] = mm::Vec3NA(min.x, min.y, min.z);
  corners[1] = mm::Vec3NA(max.x, min.y, min.z);
  corners[2] = mm::Vec3NA(max.x, max.y, min.z);
  corners[3] = mm::Vec3NA(min.x, max.y, min.z);
  corners[4] = mm::Vec3NA(min.x, min.y, max.z);
  corners[5] = mm::Vec3NA(max.x, min.y, max.z);
  corners[6] = mm::Vec3NA(max.x, max.y, max.z);
  corners[7] = mm::Vec3NA(min.x, max.y, max.z);
  for (int i = 0; i < 8; i++) {
    mm::Vec3 &corner = corners[i];
    f32 w = corner.x * matrix.rows[0][3] + corner.y * matrix.rows[1][3] + corner.z * matrix.rows[2][3] + matrix.rows[3][3];
    matrix.unknown031(corner, corner);
    if (!(mm::fabs(w) <= 0.000001f)) {
      corner *= 1.0f / w;
    }
  }
}

} // namespace ml
