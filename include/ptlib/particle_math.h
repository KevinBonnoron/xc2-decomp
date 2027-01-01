#pragma once
#include <string.h>

#include "types.h"

namespace ptlib {

// Inferred role: two component vector; the name comes from the mangled game symbols of ptlib::math::KeyFrameIP.
struct vec2f {
  f32 unknown00; // Inferred role: x; original member name unknown.
  f32 unknown04; // Inferred role: y; original member name unknown.
};

static_assert(sizeof(vec2f) == 0x08, "");

namespace math {

// Inferred role: value and random range of each of the three components; the name comes from the mangled game symbols of ptlib::emitter::EmitterObj.
struct Vec3r {
  f32 unknown00; // Inferred role: value x; original member name unknown.
  f32 unknown04; // Inferred role: value y; original member name unknown.
  f32 unknown08; // Inferred role: value z; original member name unknown.
  f32 unknown0c; // Inferred role: random range x; original member name unknown.
  f32 unknown10; // Inferred role: random range y; original member name unknown.
  f32 unknown14; // Inferred role: random range z; original member name unknown.
};

static_assert(sizeof(Vec3r) == 0x18, "");

// Inferred role: advances a linear congruential seed and returns a value in [-1, 1); original name unknown.
inline f32 unknown001(u32 &seed) {
  seed = seed * 0x41c64e6d + 0x3039;
  u32 bits = seed & 0x7fffff | 0x40000000;
  f32 value;
  memcpy(&value, &bits, sizeof(value));
  return value - 3.0f;
}

// Inferred role: advances a linear congruential seed and returns a value in [0, 1); original name unknown.
inline f32 unknown008(u32 &seed) {
  seed = seed * 0x41c64e6d + 0x3039;
  u32 bits = seed & 0x7fffff | 0x3f800000;
  f32 value;
  memcpy(&value, &bits, sizeof(value));
  return value - 1.0f;
}

// Inferred role: advances a linear congruential seed and returns it; original name unknown.
inline u32 unknown009(u32 &seed) {
  seed = seed * 0x41c64e6d + 0x3039;
  return seed;
}

// Inferred role: advances a linear congruential seed and returns a value in [-0.5, 0.5); original name unknown.
// Evidence: EmitterObj::calc_range3_full (0x710091e10c) subtracts 1.5 in one fsub; unknown008(seed) - 0.5f gives 435 instructions and
// unknown001(seed) * 0.5f gives 438, against 424.
inline f32 unknown00a(u32 &seed) {
  seed = seed * 0x41c64e6d + 0x3039;
  u32 bits = seed & 0x7fffff | 0x3f800000;
  f32 value;
  memcpy(&value, &bits, sizeof(value));
  return value - 1.5f;
}

f32 fxMath_rsqrt(f32 value);
u32 fxMath_RandI();
f32 randf2();

} // namespace math

} // namespace ptlib
