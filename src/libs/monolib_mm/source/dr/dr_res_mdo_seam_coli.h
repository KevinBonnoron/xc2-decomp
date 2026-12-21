#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ml {
class DrResMdoSeamMemObj;

struct MdsSeamColiData {
  f32 unknown00[3]; // Inferred role: box maximum; original member name unknown.
  f32 unknown0c[3]; // Inferred role: box minimum; original member name unknown.
  f32 unknown18[3]; // Inferred role: center; original member name unknown.
  u16 unknown24;    // Inferred role: gbl id hiding the collision; original member name unknown.
  u16 unknown26;    // Inferred role: seam idx; original member name unknown.
  u8 _28[0x38 - 0x28];
  u32 unknown38; // Inferred role: collision memory size; original member name unknown.
  u8 _3c[0x54 - 0x3c];
  u32 unknown54; // Inferred role: collision flags; original member name unknown.

  // Inferred role: squared distance from the center; original name unknown.
  f32 unknown001(const mm::Vec3 &position) const {
    f32 x = position.x - unknown18[0];
    f32 y = position.y - unknown18[1];
    f32 z = position.z - unknown18[2];
    return x * x + y * y + z * z;
  }

  // Inferred role: whether the center is nearer to the position than the squared distance; original name unknown.
  bool unknown002(const mm::Vec3 &position, f32 distance) const { return unknown001(position) < distance; }
};

static_assert(offsetof(MdsSeamColiData, unknown0c) == 0x0c, "");
static_assert(offsetof(MdsSeamColiData, unknown18) == 0x18, "");
static_assert(offsetof(MdsSeamColiData, unknown24) == 0x24, "");
static_assert(offsetof(MdsSeamColiData, unknown26) == 0x26, "");
static_assert(offsetof(MdsSeamColiData, unknown38) == 0x38, "");
static_assert(offsetof(MdsSeamColiData, unknown54) == 0x54, "");

class DrResMdoSeamColi {
public:
  DrResMdoSeamColi(int index);
  virtual ~DrResMdoSeamColi();
  bool update(const mm::Vec3 &position, const u32 *gblIdx, int seamIdx, const MdsSeamColiData *other);
  void createColi(const void *data, const MdsSeamColiData *coliData);
  void release();
  void setCache(DrResMdoSeamMemObj *cache);

  DrResMdoSeamColi *unknown08; // Inferred role: next; original member name unknown.
  DrResMdoSeamColi *unknown10; // Inferred role: prev; original member name unknown.
  DrResMdoSeamMemObj *m_cache;
  const MdsSeamColiData *m_mdsSeamColiData; // Inferred role: collision data; original member name unknown.
  const void *unknown28;                    // Inferred role: collision resource; original member name unknown.
  u8 _30[0x38 - 0x30];
  u32 unknown38; // Inferred role: memory size; original member name unknown.
  u16 unknown3c; // Inferred role: index; original member name unknown.
  s16 unknown3e; // Inferred role: wait count; original member name unknown.
  u16 unknown40; // Inferred role: seam idx; original member name unknown.
  u16 unknown42; // Inferred role: state flags; original member name unknown.
};

static_assert(offsetof(DrResMdoSeamColi, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoSeamColi, unknown28) == 0x28, "");
static_assert(offsetof(DrResMdoSeamColi, unknown38) == 0x38, "");
static_assert(offsetof(DrResMdoSeamColi, unknown42) == 0x42, "");
static_assert(sizeof(DrResMdoSeamColi) == 0x48, "");

} // namespace ml
