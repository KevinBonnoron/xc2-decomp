#pragma once
#include <math.h>

#include "mm/mm_std_base.h"
#include "mm_math/mm_vec3_dbl.h"
#include "types.h"

namespace mm {

// Name from the game symbol _ZN2mm6Mat44d8identityE (0x7100f76520, 0x80 bytes; also in torna and xc1de). The assertion text of the
// inverse names the original header: mm_math/mm_mat44_dbl.h, line 3043.
struct alignas(16) Mat44d {
  Mat44d() {}

  // Inferred 2x2 minor of rows p and q, columns a and b; original name unknown. Same recipe as Mat44::unknown013.
  static f64 unknown013(const f64 (&m)[4][4], u32 p, u32 q, u32 a, u32 b) { return m[p][a] * m[q][b] - m[q][a] * m[p][b]; }

  // Inferred adjugate/determinant inverse of `source` stored into this; original helper name unknown. The text of Mat44::unknown014 in double.
  // always_inline as there: the game inlines it into the setMatrix functions of the clip works (0x71008a6b80, 493 instructions).
  __attribute__((always_inline)) void unknown014(const Mat44d &source) {
    const auto &m = source.rows;
    Mat44d result;
    result.rows[0][0] = m[1][1] * unknown013(m, 2, 3, 2, 3) - m[1][2] * unknown013(m, 2, 3, 1, 3) + m[1][3] * unknown013(m, 2, 3, 1, 2);
    result.rows[1][0] = -(m[1][0] * unknown013(m, 2, 3, 2, 3) - m[1][2] * unknown013(m, 2, 3, 0, 3) + m[1][3] * unknown013(m, 2, 3, 0, 2));
    result.rows[2][0] = m[1][0] * unknown013(m, 2, 3, 1, 3) - m[1][1] * unknown013(m, 2, 3, 0, 3) + m[1][3] * unknown013(m, 2, 3, 0, 1);
    result.rows[3][0] = -(m[1][0] * unknown013(m, 2, 3, 1, 2) - m[1][1] * unknown013(m, 2, 3, 0, 2) + m[1][2] * unknown013(m, 2, 3, 0, 1));
    f64 det = m[0][0] * result.rows[0][0] + m[0][1] * result.rows[1][0] + m[0][2] * result.rows[2][0] + m[0][3] * result.rows[3][0];
    if (!(::fabs(det) > 1.0e-13)) {
      MMStdBase::mmAssert("mm::abs(det) > MM_DOUBLE_EPSILON", __FILE__, 3043);
    }
    result.rows[0][1] = -(m[0][1] * unknown013(m, 2, 3, 2, 3) - m[0][2] * unknown013(m, 2, 3, 1, 3) + m[0][3] * unknown013(m, 2, 3, 1, 2));
    result.rows[0][2] = m[0][1] * unknown013(m, 1, 3, 2, 3) - m[0][2] * unknown013(m, 1, 3, 1, 3) + m[0][3] * unknown013(m, 1, 3, 1, 2);
    result.rows[0][3] = -(m[0][1] * unknown013(m, 1, 2, 2, 3) - m[0][2] * unknown013(m, 1, 2, 1, 3) + m[0][3] * unknown013(m, 1, 2, 1, 2));
    result.rows[1][1] = m[0][0] * unknown013(m, 2, 3, 2, 3) - m[0][2] * unknown013(m, 2, 3, 0, 3) + m[0][3] * unknown013(m, 2, 3, 0, 2);
    result.rows[1][2] = -(m[0][0] * unknown013(m, 1, 3, 2, 3) - m[0][2] * unknown013(m, 1, 3, 0, 3) + m[0][3] * unknown013(m, 1, 3, 0, 2));
    result.rows[1][3] = m[0][0] * unknown013(m, 1, 2, 2, 3) - m[0][2] * unknown013(m, 1, 2, 0, 3) + m[0][3] * unknown013(m, 1, 2, 0, 2);
    result.rows[2][1] = -(m[0][0] * unknown013(m, 2, 3, 1, 3) - m[0][1] * unknown013(m, 2, 3, 0, 3) + m[0][3] * unknown013(m, 2, 3, 0, 1));
    result.rows[2][2] = m[0][0] * unknown013(m, 1, 3, 1, 3) - m[0][1] * unknown013(m, 1, 3, 0, 3) + m[0][3] * unknown013(m, 1, 3, 0, 1);
    result.rows[2][3] = -(m[0][0] * unknown013(m, 1, 2, 1, 3) - m[0][1] * unknown013(m, 1, 2, 0, 3) + m[0][3] * unknown013(m, 1, 2, 0, 1));
    result.rows[3][1] = m[0][0] * unknown013(m, 2, 3, 1, 2) - m[0][1] * unknown013(m, 2, 3, 0, 2) + m[0][2] * unknown013(m, 2, 3, 0, 1);
    result.rows[3][2] = -(m[0][0] * unknown013(m, 1, 3, 1, 2) - m[0][1] * unknown013(m, 1, 3, 0, 2) + m[0][2] * unknown013(m, 1, 3, 0, 1));
    result.rows[3][3] = m[0][0] * unknown013(m, 1, 2, 1, 2) - m[0][1] * unknown013(m, 1, 2, 0, 2) + m[0][2] * unknown013(m, 1, 2, 0, 1);
    f64 invDet = 1.0 / det;
    result.rows[0][0] *= invDet;
    result.rows[0][1] *= invDet;
    result.rows[0][2] *= invDet;
    result.rows[0][3] *= invDet;
    result.rows[1][0] *= invDet;
    result.rows[1][1] *= invDet;
    result.rows[1][2] *= invDet;
    result.rows[1][3] *= invDet;
    result.rows[2][0] *= invDet;
    result.rows[2][1] *= invDet;
    result.rows[2][2] *= invDet;
    result.rows[2][3] *= invDet;
    result.rows[3][0] *= invDet;
    result.rows[3][1] *= invDet;
    result.rows[3][2] *= invDet;
    result.rows[3][3] *= invDet;
    *this = result;
  }

  // Inferred in-place inverse; original helper name unknown. See unknown014.
  __attribute__((always_inline)) void unknown012() { unknown014(*this); }

  // Inferred role: Mat44::unknown023 in double; original name unknown.
  Vec3d unknown015(const Vec3d &point) const {
    return Vec3d((point.x * rows[0][0] + point.y * rows[1][0] + point.z * rows[2][0]) + rows[3][0],
                 (point.x * rows[0][1] + point.y * rows[1][1] + point.z * rows[2][1]) + rows[3][1],
                 (point.x * rows[0][2] + point.y * rows[1][2] + point.z * rows[2][2]) + rows[3][2]);
  }

  // Inferred role: Mat44::unknown031 in double (the clip work setMatrix functions and DrPixlShadowObjDir::debugInfo, where the game stores z first); original name unknown.
  void unknown016(Vec3d &result, const Vec3d &point) const {
    Vec3d value = unknown015(point);
    result.z = value.z;
    result.x = value.x;
    result.y = value.y;
  }

  // Inferred role: unknown016 of a point, divided by w where w is not zero; original name unknown.
  // Users: the clip work setMatrix functions and DrPixlShadowObjDir::debugInfo (which returning the point by value leaves 4 rows off).
  void unknown017(Vec3d &result, const Vec3d &point) const {
    f64 w = point.x * rows[0][3] + point.y * rows[1][3] + point.z * rows[2][3] + rows[3][3];
    unknown016(result, point);
    if (!(::fabs(w) <= 1e-13)) {
      f64 scale = 1.0 / w;
      result.x = scale * result.x;
      result.y = scale * result.y;
      result.z = scale * result.z;
    }
  }

  // Inferred: `values` is the flat view the callers fill from a float matrix; its element addresses decide which elements the game reads again after the assert.
  // DrCalcClipWorkPlane::setMatrix without it: 486 instructions of 493 through a pointer to the first element, 480 with two loops, 445 in a converting constructor.
  // The copy loop stays in those callers: in a member (with or without the inverse) it is unrolled before it is inlined, 445 instructions against 493 and 712 against 753 (ViewPoli).
  union {
    f64 rows[4][4];
    f64 values[16];
  };
};

} // namespace mm
