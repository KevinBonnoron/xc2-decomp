#include "dr/dr_pixl_shadow_obj_dir.h"

#include <math.h>

#include "dr/dr_calc_clip_work_view_poli.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "grlib/cglib_dbl_uniform_block.h"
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

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: a corner of the clip volume taken back to world space, with the w division; user DrPixlShadowObjDir::debugInfo (0x7100864644).
// The body written in the loop gives 2079 instructions against 2077, a helper taking the corner itself 4 differing rows.
static mm::Vec3d unprojectCorner(const mm::Mat44d &matrix, const mm::Vec3d *corners, int index) {
  const mm::Vec3d &corner = corners[index];
  f64 w = corner.x * matrix.rows[0][3] + corner.y * matrix.rows[1][3] + corner.z * matrix.rows[2][3] + matrix.rows[3][3];
  f64 x = corner.x * matrix.rows[0][0] + corner.y * matrix.rows[1][0] + corner.z * matrix.rows[2][0] + matrix.rows[3][0];
  f64 y = corner.x * matrix.rows[0][1] + corner.y * matrix.rows[1][1] + corner.z * matrix.rows[2][1] + matrix.rows[3][1];
  f64 z = corner.x * matrix.rows[0][2] + corner.y * matrix.rows[1][2] + corner.z * matrix.rows[2][2] + matrix.rows[3][2];
  mm::Vec3d position(x, y, z);
  if (!(::fabs(w) <= 1e-13)) {
    f64 scale = 1.0 / w;
    position.x = scale * position.x;
    position.y = scale * position.y;
    position.z = scale * position.z;
  }
  return position;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: point times matrix, storing z first as in DrCalcClipWorkPlane::setMatrix; user DrPixlShadowObjDir::debugInfo (0x7100864644).
// Mat44::unknown023 assigned to the point gives 48 differing rows.
static void transformPoint(mm::Vec3 &result, const mm::Mat44 &matrix, f32 px, f32 py, f32 pz) {
  const f32 x = px * matrix.rows[0][0] + py * matrix.rows[1][0] + pz * matrix.rows[2][0] + matrix.rows[3][0];
  const f32 y = px * matrix.rows[0][1] + py * matrix.rows[1][1] + pz * matrix.rows[2][1] + matrix.rows[3][1];
  const f32 z = px * matrix.rows[0][2] + py * matrix.rows[1][2] + pz * matrix.rows[2][2] + matrix.rows[3][2];
  result.z = z;
  result.x = x;
  result.y = y;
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
      transformPoint(point, matrix, -half, -half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, -half, half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, half, half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, half, -half, depths[i]);
      debDraw->add(point);
    } else {
      debDraw->begin(3, 5);
      transformPoint(point, matrix, -half, -half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, -half, half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, half, half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, half, -half, depths[i]);
      debDraw->add(point);
      transformPoint(point, matrix, -half, -half, depths[i]);
      debDraw->add(point);
    }
    debDraw->end();
  }
  if (isZ) {
    debDraw->begin(6, 10);
    transformPoint(point, matrix, -half, -half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, -half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, half, -half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, half, -half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, half, half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, half, half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, -half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, -half, depths[1]);
    debDraw->add(point);
  } else {
    debDraw->begin(3, 8);
    transformPoint(point, matrix, -half, -half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, -half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, half, -half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, half, -half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, half, half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, half, half, depths[1]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, half, depths[0]);
    debDraw->add(point);
    transformPoint(point, matrix, -half, half, depths[1]);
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
    const mm::Vec3d position = unprojectCorner(world, corners, i);
    points[i].x = position.x;
    points[i].y = position.y;
    points[i].z = position.z;
  }
  transformPoint(point, unknown2c0, 0.0f, 0.0f, 0.0f);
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
    f32 distance = (position.x * unknown270[0] + position.y * unknown270[1] + position.z * unknown270[2]) + unknown280;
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
  f32 distance = (position.x * unknown290[0] + position.y * unknown290[1] + position.z * unknown290[2]) + unknown2a0;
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

} // namespace ml
