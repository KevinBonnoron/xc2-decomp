#pragma once
#include <math.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

struct alignas(16) Vec4 {
  static const Vec4 zero;  // Name from the game symbol _ZN2mm4Vec44zeroE; also in torna and xc1de.
  static const Vec4 unit;  // Name from the game symbol _ZN2mm4Vec44unitE; also in torna and xc1de.
  static const Vec4 unitX; // Name from the game symbol _ZN2mm4Vec45unitXE.
  static const Vec4 unitY; // Name from the game symbol _ZN2mm4Vec45unitYE; also in torna.
  static const Vec4 unitZ; // Name from the game symbol _ZN2mm4Vec45unitZE.

  Vec4() {}
  Vec4(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
  Vec4(const Vec3 &vector, f32 w) : x(vector.x), y(vector.y), z(vector.z), w(w) {}
  // Assigns in the body: a mem-initializer list changes the address order of the Vector copy loops, which the game's code does not have.
  Vec4(const Vec4 &vector) {
    x = vector.x;
    y = vector.y;
    z = vector.z;
    w = vector.w;
  }

  Vec4 &operator=(const Vec4 &vector) {
    x = vector.x;
    y = vector.y;
    z = vector.z;
    w = vector.w;
    return *this;
  }

  // Inferred role: the first three components; original name unknown.
  Vec3 unknown002() const { return Vec3(x, y, z); }
  // Inferred role: the first three components into result; original name unknown.
  void unknown002(Vec3 &result) const {
    result.x = x;
    result.y = y;
    result.z = z;
  }
  Vec4 operator+(const Vec4 &vector) const { return Vec4(x + vector.x, y + vector.y, z + vector.z, w + vector.w); }
  Vec4 operator-(const Vec4 &vector) const { return Vec4(x - vector.x, y - vector.y, z - vector.z, w - vector.w); }
  Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
  Vec4 operator*(const Vec4 &vector) const { return Vec4(x * vector.x, y * vector.y, z * vector.z, w * vector.w); }
  Vec4 operator*(f32 scale) const { return Vec4(x * scale, y * scale, z * scale, w * scale); }
  Vec4 operator/(const Vec4 &vector) const { return Vec4(x / vector.x, y / vector.y, z / vector.z, w / vector.w); }

  // Inferred role: normalizes x, y and z, zero when shorter than 1e-6; original name unknown.
  void unknown001() {
    f32 length = sqrtf(x * x + y * y + z * z);
    if (length <= 0.000001f) {
      Vec3 vector = Vec3::zero;
      x = vector.x;
      y = vector.y;
      z = vector.z;
    } else {
      f32 inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    }
  }

  f32 x;
  f32 y;
  f32 z;
  f32 w;
};

} // namespace mm
