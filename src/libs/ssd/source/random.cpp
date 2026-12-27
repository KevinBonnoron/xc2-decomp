#include "ssd/ssd_random.h"
#include "types.h"

namespace ssd {

u32 XorShift128Random::GetRandom() {
  u32 t = unknown08 ^ (unknown08 << 11);
  unknown08 = unknown0c;
  unknown0c = unknown10;
  unknown10 = unknown14;
  unknown14 = (unknown14 ^ (unknown14 >> 19)) ^ (t ^ (t >> 8));
  return unknown14;
}

f32 XorShift128Random::GetF32Random() { return static_cast<f32>(GetRandom() & 0x7fffffff) * 4.656613e-10f; }

f64 XorShift128Random::GetF64Random() { return static_cast<f64>(GetRandom() & 0x7fffffff) / 2147483647.0; }

f64 XorShift128Random::GetAfter() const { return static_cast<f32>(unknown14 & 0x7fffffff) * 4.656613e-10f; }

} // namespace ssd
