#pragma once
#include <math.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

// Evidence: the game symbol _ZN2mm5Mat338identityE (0x7100f763c0) is a 0x30 byte read-only object holding the words 1, 0, 0, 0, 1, 0, 0, 0, 1,
// and LayerObjFont::updateShaderParms copies it with 64 bit loads, so nine floats are 16-aligned (sizeof 0x30). Member name unknown.
// Layout evidence of the rows: mm::Aabb::transform(const Mat33 &) (1.0.0: 0x71006fc59c) reads nine floats at a row stride of 0xc;
// ptlib::emitter::EmitterObj::tryInverseMat33 (0x710091ef94) takes two of them.
struct alignas(16) Mat33 {
  static const Mat33 identity; // Name from the game symbol _ZN2mm5Mat338identityE.

  // Inferred role: sets the rotation of an angle about a unit axis, through its quaternion; original name unknown. Parameter name from the assertion text.
  // Evidence: inlined in btl::ElementalComboManager::MoveBallEffect (1.0.0: 0x710006ec1c).
  void unknown001(const Vec3 &vAxis, f32 angle) {
    // __LINE__ must be 1648 as in the original header: it is the line argument of the assert.
#line 1648
    MM_ASSERT(vAxis.isUnit());
    f32 half = angle * 0.5f;
    f32 sine = sinf(half);
    f32 cosine = cosf(half);
    f32 x = vAxis.x * sine;
    f32 y = vAxis.y * sine;
    f32 z = vAxis.z * sine;
    f32 x2 = x + x;
    f32 y2 = y + y;
    f32 z2 = z + z;
    f32 xx = x * x2;
    f32 yy = y * y2;
    f32 zz = z * z2;
    f32 xy = x * y2;
    f32 xz = x * z2;
    f32 yz = y * z2;
    f32 wx = cosine * x2;
    f32 wy = cosine * y2;
    f32 wz = cosine * z2;
    rows[0][0] = 1.0f - (yy + zz);
    rows[0][1] = xy + wz;
    rows[0][2] = xz - wy;
    rows[1][0] = xy - wz;
    rows[1][1] = 1.0f - (xx + zz);
    rows[1][2] = yz + wx;
    rows[2][0] = xz + wy;
    rows[2][1] = yz - wx;
    rows[2][2] = 1.0f - (xx + yy);
  }

  // Inferred role: the row vector multiplied by the matrix, into result, which gets z first; original name unknown.
  void unknown002(Vec3 &result, const Vec3 &vector) const {
    Vec3 value(vector.x * rows[0][0] + vector.y * rows[1][0] + vector.z * rows[2][0],
               vector.x * rows[0][1] + vector.y * rows[1][1] + vector.z * rows[2][1],
               vector.x * rows[0][2] + vector.y * rows[1][2] + vector.z * rows[2][2]);
    result.z = value.z;
    result.x = value.x;
    result.y = value.y;
  }

  // Inferred role: multiplies this by the rotation of an angle (radians) about z. No game symbol (inlined). Evidence: ui::UIShapeParticle::update (1.0.0: 0x71006e9de8) copies `identity`, calls
  // sinf before cosf and keeps every product with the zeros of the rotation matrix, which a 2D rotation does not have.
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  void rotateZ(f32 angle) {
    f32 sine = sinf(angle);
    f32 cosine = cosf(angle);
    Mat33 result;
    for (s32 i = 0; i < 3; i++) {
      result.rows[i][0] = rows[i][0] * cosine + rows[i][1] * -sine + rows[i][2] * 0.0f;
      result.rows[i][1] = rows[i][0] * sine + rows[i][1] * cosine + rows[i][2] * 0.0f;
      result.rows[i][2] = rows[i][0] * 0.0f + rows[i][1] * 0.0f + rows[i][2] * 1.0f;
    }
    *this = result;
  }

  f32 rows[3][3];
};

static_assert(sizeof(Mat33) == 0x30, "");

} // namespace mm
