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

  Vec3d operator+(const Vec3d &vector) const { return Vec3d(x + vector.x, y + vector.y, z + vector.z); }
  Vec3d operator*(f64 scale) const { return Vec3d(x * scale, y * scale, z * scale); }

  Vec3d &operator+=(const Vec3d &vector) {
    x = x + vector.x;
    y = y + vector.y;
    z = z + vector.z;
    return *this;
  }

  Vec3d &operator*=(f64 scale) {
    x = x * scale;
    y = y * scale;
    z = z * scale;
    return *this;
  }

  // Inferred role: dot product; original name unknown.
  f64 unknown005(const Vec3d &vector) const { return x * vector.x + y * vector.y + z * vector.z; }

  // Inferred role: true when every component is within 1e-13 of zero; named after the assertion text "!va.isZero()".
  bool isZero() const { return ::fabs(x) <= 1e-13 && ::fabs(y) <= 1e-13 && ::fabs(z) <= 1e-13; }

  // Inferred role: writes the unit vector of va to out; original name unknown. The assertion text and line come from the game (0x710085ea64, 0x71008a6b80).
#line 886
  static void unknown001(Vec3d &out, const Vec3d &va) {
    MM_ASSERT(!va.isZero());
    // Reading y before x gives y*y + x*x in the plane normal of ScnUtil::getLine2Point (0x71007551bc).
    const f64 y = va.y;
    const f64 x = va.x;
    const f64 z = va.z;
    f64 length = sqrt(x * x + y * y + z * z);
    f64 scale = 1.0 / length;
    out = va * scale;
  }

  // Inferred role: normalizes va in place; original name unknown.
  static void unknown001(Vec3d &va) { unknown001(va, va); }

  // Inferred role: cross product of first and second; original name unknown.
  static Vec3d unknown002(const Vec3d &first, const Vec3d &second) {
    return Vec3d(first.y * second.z - first.z * second.y, first.z * second.x - second.z * first.x, second.y * first.x - first.y * second.x);
  }

  f64 x;
  f64 y;
  f64 z;
};

} // namespace mm
