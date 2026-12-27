#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

// Layout from DrResMdoLodParts::calcPixel, calcAutoPixel and calcPos.
struct MdsMdlLodData {
  mm::Vec3 position; // Inferred role: lod position (DrResMdoLodParts::calcPos, 0x710086e690); original member name unknown.
  f32 unknown10;     // Inferred role: pixel size threshold; original member name unknown.
  u8 _14[0x15 - 0x14];
  u8 unknown15; // Inferred role: PIXEL_RATIO index; original member name unknown.
  u8 unknown16; // Inferred role: lod mode, 0 position and 1 pixel ratio; original member name unknown.
};

static_assert(offsetof(MdsMdlLodData, unknown10) == 0x10, "");
static_assert(offsetof(MdsMdlLodData, unknown15) == 0x15, "");
static_assert(offsetof(MdsMdlLodData, unknown16) == 0x16, "");

// Layout from DrResMdoLodParts::calcPixel, calcAutoPixel and calcPos.
struct DrResMdlLodArg {
  const mm::Vec3 *unknown00;  // Inferred role: view position (DrResMdoLodParts::calcPos, 0x710086e750); original member name unknown.
  const mm::Mat44 *unknown08; // Inferred role: matrix that moves the lod position (DrResMdoLodParts::calcPos, 0x710086e68c); original member name unknown.
  bool unknown10;             // Inferred role: lod state reset request; original member name unknown.
  u8 _11[0x14 - 0x11];
  f32 unknown14; // Inferred role: set to 1.0f by DrMdoCtlNom::updateEtcMdl (0x71008076e8); original member name unknown.
  f32 unknown18; // Inferred role: pixel size; original member name unknown.
};

static_assert(offsetof(DrResMdlLodArg, unknown10) == 0x10, "");
static_assert(offsetof(DrResMdlLodArg, unknown18) == 0x18, "");

class DrResMdoLodParts {
public:
  DrResMdoLodParts();
  void setup(const MdsMdlLodData *lodData);
  void calcPixel(const DrResMdlLodArg &arg, bool &isDisp);
  void calcAutoPixel(const DrResMdlLodArg &arg, bool &isDisp);
  bool update(int &count, DrResMdlLodArg &arg);
  void calcPos(const DrResMdlLodArg &arg, bool &isDisp);

  static f32 PIXEL_RATIO[4];

  mm::Vec3 unknown00;                   // Inferred role: lod position moved by the arg matrix (DrResMdoLodParts::calcPos, 0x710086e6fc); original member name unknown.
  f32 unknown10;                        // Inferred role: ratio; original member name unknown.
  u32 unknown14;                        // Inferred role: state; original member name unknown.
  const MdsMdlLodData *m_mdsMdlLodData; // Inferred role: lod data; original member name unknown.
};

static_assert(offsetof(DrResMdoLodParts, unknown00) == 0x00, "");
static_assert(offsetof(DrResMdoLodParts, unknown10) == 0x10, "");
static_assert(offsetof(DrResMdoLodParts, m_mdsMdlLodData) == 0x18, "");
static_assert(sizeof(DrResMdoLodParts) == 0x20, "");

} // namespace ml
