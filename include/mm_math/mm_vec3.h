#pragma once
#include <math.h>

#include "mm/mm_std_base.h"
#include "types.h"

namespace mm {

inline bool isValidFloat(f32 value) {
  u32 bits = *reinterpret_cast<u32 *>(&value);
  return bits != 0xcccccccc && (bits & 0x7f800000) != 0x7f800000;
}

struct Vec3NA;

struct alignas(16) Vec3 {
  static const Vec3 zero;  // Name from the game symbol _ZN2mm4Vec34zeroE; also in torna and xc1de.
  static const Vec3 unit;  // Name from the game symbol _ZN2mm4Vec34unitE; also in torna and xc1de.
  static const Vec3 unitX; // Name from the game symbol _ZN2mm4Vec35unitXE; also in torna and xc1de.
  static const Vec3 unitY; // Name from the game symbol _ZN2mm4Vec35unitYE; also in torna and xc1de.
  static const Vec3 unitZ; // Name from the game symbol _ZN2mm4Vec35unitZE; also in torna and xc1de.

  Vec3() {}
  Vec3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
  // Assigns in the body: a mem-initializer list changes the address order of the Vector copy loops, which the game's code does not have.
  Vec3(const Vec3 &vector) {
    x = vector.x;
    y = vector.y;
    z = vector.z;
  }

  Vec3 &operator=(const Vec3 &vector) {
    x = vector.x;
    y = vector.y;
    z = vector.z;
    return *this;
  }

  Vec3 &operator=(const Vec3NA &vector);

  Vec3 &operator=(Vec3 &&vector) {
    if (this != &vector) {
      x = vector.x;
      y = vector.y;
      z = vector.z;
    }
    return *this;
  }

  Vec3 operator+(const Vec3 &vector) const { return Vec3(x + vector.x, y + vector.y, z + vector.z); }

  Vec3 operator-(const Vec3 &vector) const { return Vec3(x - vector.x, y - vector.y, z - vector.z); }

  Vec3 operator-() const { return Vec3(-x, -y, -z); }
  Vec3 operator*(f32 scale) const { return Vec3(x * scale, y * scale, z * scale); }

  Vec3 &operator+=(const Vec3 &vector) {
    x = x + vector.x;
    y = y + vector.y;
    z = z + vector.z;
    return *this;
  }

  Vec3 &operator-=(const Vec3 &vector) {
    x = x - vector.x;
    y = y - vector.y;
    z = z - vector.z;
    return *this;
  }

  Vec3 &operator*=(f32 scale) {
    x = x * scale;
    y = y * scale;
    z = z * scale;
    return *this;
  }

  bool isError() const { return !isValidFloat(x) || !isValidFloat(y) || !isValidFloat(z); }
  // Name from the assertion texts of anm::FootPlacementIKSolver (for example "m_desc.worldUpWS.isUnit()").
  bool isUnit() const { return fabsf(sqrtf(x * x + y * y + z * z) - 1.0f) <= 0.000001f; }
  // Inferred role: normalizes, zero when shorter than 1e-6; original name unknown.
  void unknown001() {
    f32 length = sqrtf(x * x + y * y + z * z);
    if (length <= 0.000001f) {
      *this = zero;
    } else {
      *this *= 1.0f / length;
    }
  }

  // Inferred role: normalizes through a temporary, zero when shorter than 1e-6; original name unknown.
  // Evidence: inlined in gf::GimmickCamera::getYaw and gf::FusionComboCamera::getYaw.
  void unknown002() {
    f32 length = sqrtf(x * x + y * y + z * z);
    Vec3 result;
    if (length <= 0.000001f) {
      result = Vec3(zero);
    } else {
      result.x = x * (1.0f / length);
      result.y = y * (1.0f / length);
      result.z = z * (1.0f / length);
    }
    *this = result;
  }

  // Inferred role: true when every component is within 1e-6 of zero; original name unknown.
  // Evidence: gmk::GmkRoutedNpc::findPopPosRot (1.0.0: 0x71005fa980) and gmk::getYSnapPosRot (0x71005e472c).
  bool unknown003() const { return fabsf(x) <= 0.000001f && fabsf(y) <= 0.000001f && fabsf(z) <= 0.000001f; }

  // Inferred role: sets this to the cross product of first and second; original name unknown. It may alias an operand, so the three components are computed
  // before the first store, which goes z, y, x.
  // Evidence: the same shape is inlined in gf::EnviromentSensor::check (1.0.0: 0x710051dc98), gf::CameraUtilities::getRotateAxis (0x71001e0d24) and
  // ml::DrShdLgtClustered::createPlaneEquation (0x71008925cc).
  void unknown004(const Vec3 &first, const Vec3 &second) {
    f32 cx = first.y * second.z - first.z * second.y;
    f32 cy = first.z * second.x - second.z * first.x;
    f32 cz = second.y * first.x - first.y * second.x;
    z = cz;
    y = cy;
    x = cx;
  }

  // Inferred role: dot product of this and vector; original name unknown.
  // Evidence: inlined in mm::Line2::getNearest (1.0.0: 0x71009b270c, 182 matching instructions): the products load the components in the order of
  // the expression (x, y, z of both operands) and the sums keep the order left to right.
  f32 unknown005(const Vec3 &vector) const { return x * vector.x + y * vector.y + z * vector.z; }

  // Inferred role: length of the vector; original name unknown.
  // Evidence: the same sqrtf of the three squares, x, y and z in this order, is inlined throughout the game's code.
  f32 unknown007() const { return sqrtf(x * x + y * y + z * z); }

  // Inferred role: length of the vector on the xz plane; original name unknown.
  // Evidence: the same sqrtf of the two squares, x then z, is inlined in the pitch and distance computations of the game's code.
  f32 unknown008() const { return sqrtf(x * x + z * z); }

  // Inferred role: true when the x and z components are within 1e-6 of zero; original name unknown.
  bool unknown010() const { return fabsf(x) <= 0.000001f && fabsf(z) <= 0.000001f; }

  // Inferred role: true when every component is within 1e-6 of the one of vector; original name unknown.
  // Evidence: inlined in gf::ChainAttackCameraEntity::setPoint (1.0.0: 0x71001d2920); the difference of the two vectors tested with unknown003 gives 326 instructions against 334.
  bool unknown009(const Vec3 &vector) const { return fabsf(x - vector.x) <= 0.000001f && fabsf(y - vector.y) <= 0.000001f && fabsf(z - vector.z) <= 0.000001f; }

  // Inferred role: normalizes through a temporary assigned from `zero` directly, zero when shorter than 1e-6; original name unknown.
  // Evidence: inlined three times in ml::DrPixlPostObj::getLightMatrix (1.0.0: 0x7100852a1c); unknown002's `Vec3(zero)` copy changes the order of the phis and the operands of the
  // following cross product there (2 rows).
  void unknown006() {
    f32 length = sqrtf(x * x + y * y + z * z);
    Vec3 result;
    if (length <= 0.000001f) {
      result = zero;
    } else {
      result.x = x * (1.0f / length);
      result.y = y * (1.0f / length);
      result.z = z * (1.0f / length);
    }
    *this = result;
  }

  enum { MAX_NUM = 3 };

  // Name of the constant and line from the assertion text of ml::ScnDebugManipuRot::checkMouseButtonDown (1.0.0: 0x7100745be0).
  f32 &operator[](int idx) {
    // clang-format off
#line 549
    MM_ASSERT(idx>=0&&idx<MAX_NUM); // The game's assert string has no spaces.
    // clang-format on
    return (&x)[idx];
  }

  f32 x;
  f32 y;
  f32 z;
};

// Scales a copy in place. Evidence: gf::GfComBehaviorPc::integrateMoveNormal (1.0.0: 0x7100568128); operator* leaves the debug values of its constructor's parameters on the products, which moves
// the z product to another register.
inline Vec3 operator*(f32 scale, const Vec3 &vector) { return Vec3(vector) *= scale; }

} // namespace mm
