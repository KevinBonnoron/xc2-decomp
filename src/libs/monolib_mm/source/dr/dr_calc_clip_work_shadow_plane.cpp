#include "dr/dr_calc_clip_work_shadow_plane.h"

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_mat44_dbl.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_dbl.h"

namespace ml {

DrCalcClipWorkShadowPlane::DrCalcClipWorkShadowPlane() { unknown08 = 0; }

DrCalcClipWorkShadowPlane::~DrCalcClipWorkShadowPlane() {}

// The setMatrix functions of the three plane clip works repeat this body: as one helper for the part after the inverse it gives 497 instructions against 493 (Plane).
void DrCalcClipWorkShadowPlane::setMatrix(const mm::Mat44 &matrix) {
  static const mm::Vec3d corners[8] = {mm::Vec3d(-1.0, -1.0, -1.0),
                                       mm::Vec3d(1.0, -1.0, -1.0),
                                       mm::Vec3d(1.0, 1.0, -1.0),
                                       mm::Vec3d(-1.0, 1.0, -1.0),
                                       mm::Vec3d(-1.0, -1.0, 1.0),
                                       mm::Vec3d(1.0, -1.0, 1.0),
                                       mm::Vec3d(1.0, 1.0, 1.0),
                                       mm::Vec3d(-1.0, 1.0, 1.0)};
  static const u16 planeCorners[4][3] = {{5, 2, 1}, {0, 3, 4}, {1, 0, 4}, {6, 3, 2}};
  mm::Mat44d inverse;
  // Not a Mat44d member: the loop would be unrolled before inlining (445 instructions against 493).
  const f32 *source = &matrix.rows[0][0];
  for (int i = 0; i < 16; i++) {
    inverse.values[i] = source[i];
  }
  inverse.unknown012();
  mm::Vec3d points[8];
  for (int i = 0; i < 8; i++) {
    inverse.unknown017(points[i], corners[i]);
  }
  // Arrays, not locals of the loop body: they stay in memory until after the reassociation pass, which gives the operand order of the game's products and sums (locals differ in 9 instructions).
  mm::Vec3d normals[4];
  mm::Vec3 origins[4];
  for (int i = 0; i < 4; i++) {
    normals[i] = mm::Vec3d::unknown002(points[planeCorners[i][1]] - points[planeCorners[i][0]], points[planeCorners[i][2]] - points[planeCorners[i][0]]);
    mm::Vec3d::unknown001(normals[i]);
    const mm::Vec3d &origin = points[planeCorners[i][0]];
    origins[i] = mm::Vec3(origin.x, origin.y, origin.z);
    unknown10[i].set(origins[i], mm::Vec3(normals[i].x, normals[i].y, normals[i].z));
  }
}

bool DrCalcClipWorkShadowPlane::clipTest(const mm::Vec3 &position, f32 radius) const {
  for (int i = 0; i < 4; i++) {
    if (position.unknown005(unknown10[i].normal) + unknown10[i].distance > radius) {
      return false;
    }
  }
  return true;
}

int DrCalcClipWorkShadowPlane::clipTypeTest(const mm::Vec3 &position, f32 radius) const {
  f32 diameter = radius + radius;
  int type = 1;
  for (int i = 0; i < 4; i++) {
    f32 distance = position.unknown005(unknown10[i].normal) + unknown10[i].distance;
    if (distance > radius) {
      return 0;
    }
    if (radius - distance < diameter) {
      type = 2;
    }
  }
  return type;
}

} // namespace ml
