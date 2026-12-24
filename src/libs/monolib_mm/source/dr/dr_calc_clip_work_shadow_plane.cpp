#include "dr/dr_calc_clip_work_shadow_plane.h"

#include <math.h>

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
  const f32 *source = &matrix.rows[0][0];
  for (int i = 0; i < 16; i++) {
    inverse.values[i] = source[i];
  }
  inverse.unknown012();
  mm::Vec3d points[8];
  for (int i = 0; i < 8; i++) {
    const mm::Vec3d &corner = corners[i];
    f64 w = corner.x * inverse.rows[0][3] + corner.y * inverse.rows[1][3] + corner.z * inverse.rows[2][3] + inverse.rows[3][3];
    const f64 x = corner.x * inverse.rows[0][0] + corner.y * inverse.rows[1][0] + corner.z * inverse.rows[2][0] + inverse.rows[3][0];
    const f64 y = corner.x * inverse.rows[0][1] + corner.y * inverse.rows[1][1] + corner.z * inverse.rows[2][1] + inverse.rows[3][1];
    const f64 z = corner.x * inverse.rows[0][2] + corner.y * inverse.rows[1][2] + corner.z * inverse.rows[2][2] + inverse.rows[3][2];
    // The game stores z first.
    points[i].z = z;
    points[i].x = x;
    points[i].y = y;
    if (!(::fabs(w) <= 1e-13)) {
      f64 scale = 1.0 / w;
      points[i].x = scale * points[i].x;
      points[i].y = scale * points[i].y;
      points[i].z = scale * points[i].z;
    }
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
    if (position.x * unknown10[i].normal.x + position.y * unknown10[i].normal.y + position.z * unknown10[i].normal.z + unknown10[i].distance > radius) {
      return false;
    }
  }
  return true;
}

int DrCalcClipWorkShadowPlane::clipTypeTest(const mm::Vec3 &position, f32 radius) const {
  f32 diameter = radius + radius;
  int type = 1;
  for (int i = 0; i < 4; i++) {
    f32 distance = position.x * unknown10[i].normal.x + position.y * unknown10[i].normal.y + position.z * unknown10[i].normal.z + unknown10[i].distance;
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
