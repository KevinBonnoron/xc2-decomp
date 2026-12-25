#pragma once
#include <stddef.h>

#include "types.h"

namespace ssd {

class XorShift128Random {
public:
  virtual void SetSeed(u32 seed) {
    u32 value1 = 1812433253u * (seed ^ (seed >> 30)) + 1;
    u32 value2 = 1812433253u * (value1 ^ (value1 >> 30)) + 2;
    u32 value3 = 1812433253u * (value2 ^ (value2 >> 30)) + 3;
    u32 value4 = 1812433253u * (value3 ^ (value3 >> 30)) + 4;
    unknown08 = value1;
    unknown0c = value2;
    unknown10 = value3;
    unknown14 = value4;
  }
  virtual u32 GetRandom();
  virtual f32 GetF32Random();
  virtual f64 GetF64Random();
  virtual f64 GetAfter() const;

  u32 unknown08; // Inferred role: state; original member name unknown.
  u32 unknown0c; // Inferred role: state; original member name unknown.
  u32 unknown10; // Inferred role: state; original member name unknown.
  u32 unknown14; // Inferred role: state and last random value; original member name unknown.
};

static_assert(offsetof(XorShift128Random, unknown08) == 0x8, "");
static_assert(offsetof(XorShift128Random, unknown14) == 0x14, "");
static_assert(sizeof(XorShift128Random) == 0x18, "");

} // namespace ssd
