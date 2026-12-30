#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "ptlib/particle_math.h"
#include "types.h"

namespace mm {
struct Vec3NA;
} // namespace mm

namespace ptlib {

namespace math {

struct EPkey {
  u16 unknown00; // Inferred role: key id of the start key; original member name unknown.
  u16 unknown02; // Inferred role: key id of the end key; original member name unknown.
  u32 unknown04; // Inferred role: random seed of the start key; original member name unknown.
  u32 unknown08; // Inferred role: random seed of the end key; original member name unknown.
};

static_assert(offsetof(EPkey, unknown04) == 0x04, "");
static_assert(sizeof(EPkey) == 0x0c, "");

class KeyFrameIP {
public:
  f32 get_ip1(int index);
  void get_ip2(vec2f *result, int index);
  void get_ip3(mm::Vec3NA *result, int index);
  void get_ip3(mm::Vec3 *result, int index);
  void get_ip3_col(mm::Vec3 *result, int index);
  void mul_ip3(mm::Vec3NA *result, int index);
  void mul_ip3(mm::Vec3 *result, int index);
  void mul_ip3_col(mm::Vec3 *result, int index);
  void setup_keyrand(EPkey *epkey, int count, u32 &rand);
  f32 keyrand_get_ip1(EPkey *epkey, u32 &rand);
  void keyrand_get_ip3(mm::Vec3NA *result, EPkey *epkey, u32 &rand);
  void keyrand_get_ip3(mm::Vec3 *result, EPkey *epkey, u32 &rand);
  void keyrand_mul_ip3(mm::Vec3NA *result, EPkey *epkey, u32 &rand);
  void keyrand_mul_ip3(mm::Vec3 *result, EPkey *epkey, u32 &rand);

  const f32 *unknown00; // Inferred role: start key; original member name unknown.
  const f32 *unknown08; // Inferred role: end key; original member name unknown.
  f32 unknown10;        // Inferred role: blend rate; original member name unknown.
  u32 unknown14;        // Inferred role: random seed of the start key; original member name unknown.
  u32 unknown18;        // Inferred role: random seed of the end key; original member name unknown.
};

static_assert(offsetof(KeyFrameIP, unknown08) == 0x08, "");
static_assert(offsetof(KeyFrameIP, unknown10) == 0x10, "");
static_assert(offsetof(KeyFrameIP, unknown18) == 0x18, "");

// The two key helpers below are shared by particle_keyframe_ip.cpp and particle_emitter_particle.cpp. They are static: with external linkage
// move_common_keyframe_uv1_full (0x710092a990) does not match.
// Inferred role: value of a key with the random range applied; original name unknown.
static inline f32 unknown002(const f32 *key, u32 &seed) { return key[0] + key[1] * unknown001(seed); }

// Inferred role: value of a three component key with the random ranges applied; original name unknown.
static inline void unknown003(mm::Vec3 &result, const Vec3r *key, u32 &seed) {
  result.x = key->unknown00 + key->unknown0c * unknown001(seed);
  result.y = key->unknown04 + key->unknown10 * unknown001(seed);
  result.z = key->unknown08 + key->unknown14 * unknown001(seed);
}

} // namespace math
} // namespace ptlib
