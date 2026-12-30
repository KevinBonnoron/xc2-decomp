#pragma once
#include <math.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

// Evidence: the game symbol _ZN2mm5Mat348identityE (0x7100f76440) is a 0x30 byte read-only object holding three rows of four floats: (1, 0, 0, 0),
// (0, 1, 0, 0) and (0, 0, 1, 0); effect::SystemManager::updateCam copies it with one 0x30 byte memcpy. Member name unknown.
// Element [i][j] of the 3x3 part is element [i][j] of the rotation of Mat44; column 3 is the translation. Evidence for the four helpers: the camera
// shake of event::ShakerUpdater::Update::update (0x71000ec7f4).
struct alignas(16) Mat34 {
  static const Mat34 identity; // Name from the game symbol _ZN2mm5Mat348identityE.

  // Inferred helper: rotation about X without translation, the 3x3 part of Mat44::unknown016; original name unknown.
  void unknown001(f32 rotX) {
    f32 sinX = sinf(rotX);
    f32 cosX = cosf(rotX);
    rows[0][0] = 1.0f;
    rows[0][1] = 0.0f;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = cosX;
    rows[1][2] = sinX;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = -sinX;
    rows[2][2] = cosX;
    rows[2][3] = 0.0f;
  }

  // Inferred helper: rotation about Y without translation, the 3x3 part of Mat44::setRotY; original name unknown.
  void unknown002(f32 rotY) {
    f32 sinY = sinf(rotY);
    f32 cosY = cosf(rotY);
    rows[0][0] = cosY;
    rows[0][1] = 0.0f;
    rows[0][2] = -sinY;
    rows[0][3] = 0.0f;
    rows[1][0] = 0.0f;
    rows[1][1] = 1.0f;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = sinY;
    rows[2][1] = 0.0f;
    rows[2][2] = cosY;
    rows[2][3] = 0.0f;
  }

  // Inferred helper: rotation about Z without translation, the 3x3 part of Mat44::unknown017; original name unknown.
  // Evidence: ptlib::emitter::ParticleObj::move_field_clip (0x7100929e0c) with the angle 0.
  void unknown004(f32 rotZ) {
    f32 sinZ = sinf(rotZ);
    f32 cosZ = cosf(rotZ);
    rows[0][0] = cosZ;
    rows[0][1] = sinZ;
    rows[0][2] = 0.0f;
    rows[0][3] = 0.0f;
    rows[1][0] = -sinZ;
    rows[1][2] = 0.0f;
    rows[1][3] = 0.0f;
    rows[2][0] = 0.0f;
    rows[2][1] = 0.0f;
    rows[1][1] = cosZ;
    rows[2][2] = 1.0f;
    rows[2][3] = 0.0f;
  }

  // Inferred helper: affine product of two matrices, the last column being a's rotation of b's translation plus a's translation; original name unknown.
  Mat34 operator*(const Mat34 &b) const {
    Mat34 result;
    result.rows[0][0] = rows[0][0] * b.rows[0][0] + rows[0][1] * b.rows[1][0] + rows[0][2] * b.rows[2][0];
    result.rows[0][1] = rows[0][0] * b.rows[0][1] + rows[0][1] * b.rows[1][1] + rows[0][2] * b.rows[2][1];
    result.rows[0][2] = rows[0][0] * b.rows[0][2] + rows[0][1] * b.rows[1][2] + rows[0][2] * b.rows[2][2];
    result.rows[0][3] = rows[0][0] * b.rows[0][3] + rows[0][1] * b.rows[1][3] + rows[0][2] * b.rows[2][3] + rows[0][3];
    result.rows[1][0] = rows[1][0] * b.rows[0][0] + rows[1][1] * b.rows[1][0] + rows[1][2] * b.rows[2][0];
    result.rows[1][1] = rows[1][0] * b.rows[0][1] + rows[1][1] * b.rows[1][1] + rows[1][2] * b.rows[2][1];
    result.rows[1][2] = rows[1][0] * b.rows[0][2] + rows[1][1] * b.rows[1][2] + rows[1][2] * b.rows[2][2];
    result.rows[1][3] = rows[1][0] * b.rows[0][3] + rows[1][1] * b.rows[1][3] + rows[1][2] * b.rows[2][3] + rows[1][3];
    result.rows[2][0] = rows[2][0] * b.rows[0][0] + rows[2][1] * b.rows[1][0] + rows[2][2] * b.rows[2][0];
    result.rows[2][1] = rows[2][0] * b.rows[0][1] + rows[2][1] * b.rows[1][1] + rows[2][2] * b.rows[2][1];
    result.rows[2][2] = rows[2][0] * b.rows[0][2] + rows[2][1] * b.rows[1][2] + rows[2][2] * b.rows[2][2];
    result.rows[2][3] = rows[2][0] * b.rows[0][3] + rows[2][1] * b.rows[1][3] + rows[2][2] * b.rows[2][3] + rows[2][3];
    return result;
  }

  // Inferred helper: point rotated by the 3x3 part as a row vector (as Mat44::unknown023) and moved by the last column; original name unknown.
  Vec3 unknown003(const Vec3 &point) const {
    return Vec3(rows[0][0] * point.x + rows[1][0] * point.y + rows[2][0] * point.z + rows[0][3],
                rows[0][1] * point.x + rows[1][1] * point.y + rows[2][1] * point.z + rows[1][3],
                rows[0][2] * point.x + rows[1][2] * point.y + rows[2][2] * point.z + rows[2][3]);
  }

  f32 rows[3][4];
};

static_assert(sizeof(Mat34) == 0x30, "");

} // namespace mm
