#pragma once
#include <math.h>

#include "mm/mm_std_base.h"
#include "types.h"

namespace mm {

// Name from the game symbols (mm::Vec3d::zero, mm::Vec3d::unit...; also in torna and xc1de). The assertion text of normalize names the original
// header: mm_math/mm_vec3_dbl.h, line 887.
struct alignas(16) Vec3d {
  Vec3d() {}
  Vec3d(f64 x, f64 y, f64 z) : x(x), y(y), z(z) {}

  Vec3d operator-(const Vec3d &vector) const { return Vec3d(x - vector.x, y - vector.y, z - vector.z); }

  // Inferred role: true when every component is within 1e-13 of zero; named after the assertion text "!va.isZero()".
  bool isZero() const { return ::fabs(x) <= 1e-13 && ::fabs(y) <= 1e-13 && ::fabs(z) <= 1e-13; }

  // Inferred role: normalizes va in place; original name unknown. The assertion text and line come from the game (0x710085ea64, 0x71008a6b80).
#line 886
  static void unknown001(Vec3d &va) {
    MM_ASSERT(!va.isZero());
    f64 length = sqrt(va.x * va.x + va.y * va.y + va.z * va.z);
    f64 scale = 1.0 / length;
    va.x = va.x * scale;
    va.y = va.y * scale;
    va.z = va.z * scale;
  }

  // Inferred role: cross product of first and second; original name unknown.
  static Vec3d unknown002(const Vec3d &first, const Vec3d &second) {
    return Vec3d(first.y * second.z - first.z * second.y, first.z * second.x - second.z * first.x, second.y * first.x - first.y * second.x);
  }

  f64 x;
  f64 y;
  f64 z;
};

} // namespace mm
