#pragma once
#include "dr/irrvol.h"
#include <stddef.h>

#include "mm_math/mm_aabb.h"
#include "types.h"

namespace mm {
struct Vec3;
}

namespace grlib {
class CGLibAcc3DTexture;
}

namespace ml {
namespace irrvol {

// Layout from DrIrrVolSector::updateIrrVolByProbe (1.0.0: 0x71007ea8c0): four 16 byte entries at 0x10 (probe + (index << 4) + 0x10), the
// float quadruple at the index is the argument of CGLibAcc3DTexture::setFloat; the other 0x10 bytes are not read there.
struct SLightProbe {
  u8 _00[0x10];
  f32 unknown10[4][4]; // Inferred role: colors; original member name unknown.
};

static_assert(sizeof(SLightProbe) == 0x50, "");

// Inferred role: probe grid of one height layer of a sector; original type name unknown.
struct unknown901 {
  u32 unknown00; // Inferred role: cells per side; original member name unknown.
  u32 unknown04; // Inferred role: first cell in the grid table; original member name unknown.
  s32 unknown08; // Inferred role: first probe; original member name unknown.
};

struct SSectorInfo {
  mm::Aabb unknown00; // Inferred role: bounds, drawn by DrIrrVolResMan::drawDebugInfo; original member name unknown.
  f32 unknown20;      // Inferred role: layer height; original member name unknown.
  u8 _24[0x28 - 0x24];
  const unknown901 *unknown28; // Inferred role: height layers; original member name unknown.
  const u8 *unknown30;         // Inferred role: probe index of each cell; original member name unknown.
  u8 _38[0x40 - 0x38];
  const SLightProbe *m_sLightProbe; // Inferred role: probes; original member name unknown.
};

static_assert(offsetof(SSectorInfo, m_sLightProbe) == 0x40, "");

// One 0x30 byte entry of SGlobalInfo::m_sCascadeInfo: the DrIrrVolCascade constructor keeps a pointer to the entry of its cascade.
// The bounds are an mm::Aabb like SSectorInfo::unknown00: the DrIrrVolCascade constructor (0x71007ea8fc) reads the x and z
// extents (0x00/0x10 and 0x08/0x18) before it stores its first count, which a Vec3 difference of the two corners gives.
struct SCascadeInfo {
  mm::Aabb unknown00; // Inferred role: bounds; original member name unknown.
  f32 unknown20;      // Inferred role: sector parameter, a float step that DrIrrVolMan::updateIrrVol adds to its update position; original member name unknown.
  f32 unknown24;      // Inferred role: sector size; original member name unknown.
  u8 _28[0x30 - 0x28];
};

static_assert(offsetof(SCascadeInfo, unknown20) == 0x20, "");
static_assert(offsetof(SCascadeInfo, unknown24) == 0x24, "");
static_assert(sizeof(SCascadeInfo) == 0x30, "");

// Inferred role: light entry of one key and weather; original type name unknown.
struct unknown900 {
  u8 _00[0x08];
  SHTerms unknown08; // Inferred role: sh terms; original member name unknown.
};

static_assert(sizeof(unknown900) == 0x74, "");

struct SGlobalInfo {
  u8 _00[0x20 - 0x00];
  u32 unknown20; // Inferred role: cascade max; original member name unknown.
  u8 _24[0x28 - 0x24];
  SCascadeInfo *m_sCascadeInfo; // Inferred role: cascades; original member name unknown.
  u8 _30[0x40 - 0x30];
  s32 unknown40;               // Inferred role: key count of the daily cycle; original member name unknown.
  const f32 *unknown48;        // Inferred role: key times; original member name unknown.
  const unknown900 *unknown50; // Inferred role: entries blended into the scaled sh terms, one per key and weather; original member name unknown.
  const unknown900 *unknown58; // Inferred role: entries blended into the unscaled sh terms; original member name unknown.
};

static_assert(offsetof(SGlobalInfo, unknown20) == 0x20, "");
static_assert(offsetof(SGlobalInfo, m_sCascadeInfo) == 0x28, "");
static_assert(offsetof(SGlobalInfo, unknown40) == 0x40, "");
static_assert(offsetof(SGlobalInfo, unknown58) == 0x58, "");

class DrIrrVolSector {
public:
  DrIrrVolSector(const SSectorInfo *sectorInfo, const SCascadeInfo *cascadeInfo);
  ~DrIrrVolSector();
  const SLightProbe *getProbe(int index) const;
  bool searchNearestProbe(const mm::Vec3 &position, int &index) const;
  void updateIrrVolByProbe(u32 x, u32 y, u32 z, u32 index, const SLightProbe &probe, const mm::Vec3 &position, const SHTerms &terms, const mm::Vec3 &direction, grlib::CGLibAcc3DTexture &texture);

  const SSectorInfo *m_sSectorInfo; // Inferred role: sector info; original member name unknown.
  f32 unknown08;                    // Inferred role: sector parameter; original member name unknown.
};

static_assert(offsetof(DrIrrVolSector, unknown08) == 0x08, "");

} // namespace irrvol
} // namespace ml
