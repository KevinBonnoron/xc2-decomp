#include "dr/dr_pixl_shadow_obj_dir.h"

#include "dr/dr_calc_clip_work_view_poli.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_shd_pxl_wrk_tex.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_man.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/shd_util.h"
#include "ml/cache_draw.h"
#include "ml/scn_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_vec3_dbl.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

// Decision 2026-11-14 #4: unknown338/unknown33c are two floats set in the init list; the game stores 5.0f and 30.0f with one merged
// 64-bit store (`str x9, [x20, #0x338]` at 0x7100863534), 38 instructions.
DrPixlShadowObjDir::DrPixlShadowObjDir(DrMan *man) : DrPixlShadowObj(man, 0, 0), unknown2b0(1.0f), unknown300(0.0f, 0.0f, 0.0f), unknown338(5.0f), unknown33c(30.0f), unknown340(1.0f) {}

DrPixlShadowObjDir::~DrPixlShadowObjDir() {
  m_cGLibDblUniformBlock.release();
  delete m_drPixlShadowObj;
}

void DrPixlShadowObjDir::debugInfo() {
  DebDraw *debDraw = DebDraw::get(-1);
  ScnUtil::setPerspective(DrMan::getIns()->unknown68, debDraw, nullptr);
  debDraw->setCol(mm::Col3(1.0f, 0.0f, 0.0f), 1.0f);
  mm::Mat44 matrix = unknown60;
  matrix.unknown012();
  f32 width = 2.0f / unknowne0.rows[0][0];
  f32 farDepth = 2.0f / unknowne0.rows[2][2];
  f32 depths[2] = {0.0f, farDepth};
  f32 half = width * 0.5f;
  mm::Vec3 point;
  bool isZ = m_drMan->unknown120[m_drMan->unknown1c98]->unknown1027;
  if (isZ) {
    debDraw->setZComp(true);
    debDraw->setZWrite(true);
  } else {
    debDraw->setZComp(false);
    debDraw->setZWrite(false);
  }
  for (int i = 0; i < 2; i++) {
    if (isZ) {
      debDraw->begin(7, 4);
      matrix.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(-half, half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(half, half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(half, -half, depths[i]));
      debDraw->add(point);
    } else {
      debDraw->begin(3, 5);
      matrix.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(-half, half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(half, half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(half, -half, depths[i]));
      debDraw->add(point);
      matrix.unknown031(point, mm::Vec3(-half, -half, depths[i]));
      debDraw->add(point);
    }
    debDraw->end();
  }
  if (isZ) {
    debDraw->begin(6, 10);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, -half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, -half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
  } else {
    debDraw->begin(3, 8);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, -half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, -half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, -half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(half, half, depths[1]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, half, depths[0]));
    debDraw->add(point);
    matrix.unknown031(point, mm::Vec3(-half, half, depths[1]));
    debDraw->add(point);
  }
  debDraw->end();

  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  mm::Mat44 projection;
  projection.unknown022(viewWork->unknown4c4, viewWork->unknown4c0, 0.1f, 200.0f);
  matrix = unknown2c0;
  matrix.unknown012();
  matrix.unknown002(matrix, projection);
  mm::Mat44d world;
  for (int row = 0; row < 4; row++) {
    for (int column = 0; column < 4; column++) {
      world.values[row * 4 + column] = matrix.rows[row][column];
    }
  }
  world.unknown012();
  static const mm::Vec3d corners[4] = {mm::Vec3d(-1.0, -1.0, 1.0), mm::Vec3d(1.0, -1.0, 1.0), mm::Vec3d(1.0, 1.0, 1.0), mm::Vec3d(-1.0, 1.0, 1.0)};
  mm::Vec3 points[4];
  for (int i = 0; i < 4; i++) {
    mm::Vec3d position;
    world.unknown017(position, corners[i]);
    points[i].x = position.x;
    points[i].y = position.y;
    points[i].z = position.z;
  }
  unknown2c0.unknown031(point, mm::Vec3(0.0f, 0.0f, 0.0f));
  if (isZ) {
    debDraw->begin(6, 5);
    debDraw->add(point);
    for (int i = 0; i < 4; i++) {
      debDraw->add(points[i]);
    }
  } else {
    debDraw->begin(3, 6);
    debDraw->add(point);
    for (int i = 0; i < 4; i++) {
      debDraw->add(points[i]);
    }
    debDraw->add(point);
  }
  debDraw->end();
}

bool DrPixlShadowObjDir::dispChk() { return (unknown50 & FLAG_UNKNOWN_1) != 0; }

int DrPixlShadowObjDir::clipTypeChk(const mm::Vec3 &position, f32 value) {
  if ((unknown50 & FLAG_UNKNOWN_3) == 0 || value >= unknown338) {
    return 0;
  }
  return m_drCalcClipWorkPlane.clipTypeTest(position, value);
}

bool DrPixlShadowObjDir::clipChk(const mm::Vec3 &position, f32 value, bool flag) {
  if ((unknown50 & FLAG_UNKNOWN_3) == 0 || value >= unknown338) {
    return false;
  }
  bool isClip = m_drCalcClipWorkPlane.clipTest(position, value);
  if (!flag && isClip) {
    return m_drMan->m_drCalcMan->m_drCalcViewWork->m_drCalcClipWorkViewPoli.clipLineTest(position, unknown300, value);
  }
  return isClip;
}

// 0x7100862590: `!(value >= unknown338)` gives the game's b.ls; `value < unknown338` gives b.le (measured, 39 instructions both ways).
bool DrPixlShadowObjDir::clipAddTypeChk(const mm::Vec3 &position, f32 value) {
  if ((unknown50 & FLAG_UNKNOWN_3) != 0 && !(value >= unknown338) && m_drCalcClipWorkPlane.clipTypeTest(position, value) != 0) {
    f32 distance = position.unknown005(unknown270.normal) + unknown270.distance;
    if (distance < -value) {
      return true;
    }
  }
  return false;
}

bool DrPixlShadowObjDir::setAddObjPos(const mm::Vec3 &position, f32 value) {
  if (value >= unknown338) {
    return false;
  }
  if (m_drCalcClipWorkPlane.clipTypeTest(position, value) == 0) {
    return false;
  }
  f32 distance = position.unknown005(unknown290.normal) + unknown290.distance;
  f32 high = distance + value;
  f32 lowest = distance - value;
  f32 low = !(lowest < 0.1f) ? lowest : 0.1f;
  if (unknown330 > low) {
    if (unknown344 != 0) {
      unknown344 <<= static_cast<s32>(unknown330) - static_cast<s32>(low);
    }
    unknown330 = low;
  }
  if (unknown334 < high) {
    unknown334 = high;
  }
  f32 base = static_cast<f32>(static_cast<s32>(unknown330));
  s32 first = static_cast<s32>(low - base);
  s32 last = static_cast<s32>(high - base);
  if (last > 31) {
    last = 31;
  }
  for (s32 i = first; i <= last; i++) {
    unknown344 |= 1 << i;
  }
  f32 maxX = position.x + value;
  if (unknown310.x < maxX) {
    unknown310.x = maxX;
  }
  f32 minX = position.x - value;
  if (unknown320.x > minX) {
    unknown320.x = minX;
  }
  f32 maxY = position.y + value;
  if (unknown310.y < maxY) {
    unknown310.y = maxY;
  }
  f32 minY = position.y - value;
  if (unknown320.y > minY) {
    unknown320.y = minY;
  }
  f32 maxZ = position.z + value;
  if (unknown310.z < maxZ) {
    unknown310.z = maxZ;
  }
  f32 minZ = position.z - value;
  if (unknown320.z > minZ) {
    unknown320.z = minZ;
  }
  unknown50 |= FLAG_UNKNOWN_3;
  return true;
}

void DrPixlShadowObjDir::calcLgtMat() {
  DrPixlShadowMan *shadowMan = m_drMan->m_drPixlMan->unknown7f0->m_drPixlShadowMan;
  if ((unknown50 & FLAG_UNKNOWN_3) == 0) {
    shadowMan->m_addShadowObj = nullptr;
    return;
  }
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 low = unknown330;
  if (low > unknown334) {
    unknown330 = 0.1f;
    unknown334 = 100.0f;
    low = 0.1f;
  } else if (low < 0.1f) {
    low = 0.1f;
    unknown330 = 0.1f;
  }
  s32 top = 0;
  for (s32 i = 31; i >= 0; i--) {
    if ((unknown344 & (1u << i)) != 0) {
      top = i;
      break;
    }
  }
  f32 high = static_cast<f32>(top + 1) + static_cast<f32>(static_cast<s32>(unknown330));
  if (high - low > 100.0f) {
    high = low + 100.0f;
  }
  unknown334 = high;
  unknown340 = getNormalMatrix(unknown300, unknown310, unknown320, low, high, 30.0f);
  unknown340 = unknown340 / m_mdoShdPxlWrkTex->unknown800;
  f32 texel = 0.5f / m_mdoShdPxlWrkTex->unknown800;
  unknown120 = mm::Mat44(0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, texel + 0.5f, texel + 0.5f, 0.5f, 1.0f);
  mm::Mat44 matrix;
  matrix.unknown009(viewWork->unknown00, unknown60);
  matrix.unknown009(matrix, unknowne0);
  unknown120.unknown009(matrix, unknown120);
  unknowna0.unknown009(unknown60, unknowne0);
  m_drCalcClipWorkPlane.setMatrix(unknowna0);
  grlib::ShdMat44TransposeMat44(static_cast<f32 *>(m_cGLibDblUniformBlock.getBuff()), matrix);
  m_cGLibDblUniformBlock.updateData();
  f32 distance = unknown334 + 0.2f;
  mm::Vec3 point = viewWork->unknown410 * distance + viewWork->unknown400;
  unknown270.set(point, viewWork->unknown410);
  shadowMan->m_addShadowObj = this;
  unknown50 |= FLAG_UNKNOWN_1;
}

void DrPixlShadowObjDir::update() {
  unknown50 &= ~(FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1 | FLAG_UNKNOWN_3 | FLAG_UNKNOWN_4 | FLAG_UNKNOWN_5 | FLAG_UNKNOWN_6);
  unknown344 = 0;
  DrLightObjDir *light = static_cast<DrLightObjDir *>(m_drLightObj);
  f32 x;
  f32 y;
  f32 z;
  if (light->isCacheShadow()) {
    const mm::Vec3 &direction = m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->unknown18790;
    x = direction.x;
    y = direction.y;
    z = direction.z;
  } else {
    x = light->unknown70.x;
    y = light->unknown70.y;
    z = light->unknown70.z;
  }
  unknown300 = mm::Vec3(x, y, z);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  unknown340 = getNormalMatrix(unknown300, mm::Vec3(100000.0f, 100000.0f, 100000.0f), mm::Vec3(-100000.0f, -100000.0f, -100000.0f), 0.1f, unknown33c, 30.0f);
  unknown340 = unknown340 / m_mdoShdPxlWrkTex->unknown800;
  f32 texel = 0.5f / m_mdoShdPxlWrkTex->unknown800;
  unknown120 = mm::Mat44(0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, texel + 0.5f, texel + 0.5f, 0.5f, 1.0f);
  mm::Mat44 matrix;
  matrix.unknown009(viewWork->unknown00, unknown60);
  matrix.unknown009(matrix, unknowne0);
  unknown120.unknown009(matrix, unknown120);
  unknowna0.unknown009(unknown60, unknowne0);
  m_drCalcClipWorkPlane.setMatrix(unknowna0);
  m_drMan->m_drPixlMan->unknown7f0->m_drPixlShadowMan->m_addShadowObj = this;
  if (m_drPixlShadowObj != nullptr) {
    m_drPixlShadowObj->update();
  }
  unknown290.set(viewWork->unknown400, viewWork->unknown410);
  unknown330 = unknown33c;
  unknown334 = 0.1f;
  unknown310.x = -10000.0f;
  unknown310.y = -10000.0f;
  unknown310.z = -10000.0f;
  unknown320.x = 10000.0f;
  unknown320.y = 10000.0f;
  unknown320.z = 10000.0f;
}

} // namespace ml
