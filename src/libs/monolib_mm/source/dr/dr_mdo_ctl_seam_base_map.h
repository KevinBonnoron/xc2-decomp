#pragma once

#include <stddef.h>

#include "dr/dr_mdo_ctl_seam.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ml {
class DrPixlShadowCacheObj;
class DrPixlShadowObj;
class DrResMdoSeamWrkBase;

// Inferred role: base map data of the seam resource; original type name unknown.
struct unknown700 {
  f32 unknown00[3]; // Inferred role: maximum position of the area; original member name unknown.
  f32 unknown0c[3]; // Inferred role: minimum position of the area; original member name unknown.
  // Inferred role: true when the position is outside of the area grown by the radius; original name unknown. The game has this test inlined twice in DrResMdoSeamWrkBase::update
  // (0x710087c9a0): for the position of the parameter (0x710087ca8c) and for each position of its list (0x710087cb08).
  bool unknown001(f32 radius, const mm::Vec3 &position) const {
    return unknown00[0] + radius < position.x || unknown0c[0] - radius > position.x || unknown00[1] + radius < position.y || unknown0c[1] - radius > position.y || unknown00[2] + radius < position.z ||
           unknown0c[2] - radius > position.z;
  }

  f32 unknown18[3]; // Inferred role: position of the sphere of the map; original member name unknown.
  u16 unknown24;    // Inferred role: bit index of the map in the read off collision table; original member name unknown.
  u8 _26[0x28 - 0x26];
  u8 unknown28; // Inferred role: flags, the game reads this byte (ldrb 0x710087cc2c in DrResMdoSeamWrkBase::update); original member name unknown.
  u8 _29[0x30 - 0x29];
  f32 unknown30; // Inferred role: radius of the sphere of the map; original member name unknown.
  u32 unknown34; // Inferred role: data offset; original member name unknown.
  s32 unknown38; // Inferred role: memory size; original member name unknown.
  u8 _3c[0x4c - 0x3c];
};

static_assert(offsetof(unknown700, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown700, unknown18) == 0x18, "");
static_assert(offsetof(unknown700, unknown24) == 0x24, "");
static_assert(offsetof(unknown700, unknown28) == 0x28, "");
static_assert(offsetof(unknown700, unknown30) == 0x30, "");
static_assert(offsetof(unknown700, unknown34) == 0x34, "");
static_assert(offsetof(unknown700, unknown38) == 0x38, "");
static_assert(sizeof(unknown700) == 0x4c, "");

class DrMdoCtlSeamBaseMap : public DrMdoCtlSeam {
public:
  DrMdoCtlSeamBaseMap(int viewNum);
  void updateBaseMap();
  void readBaseMapCheck();
  void updateBaseMapRenderList();
  bool readBaseModelCheck(bool &isRead, const mm::Vec3 &position, bool isFirst);
  void basemapReadCheck();
  void checkBaseMapMode();
  void initBaseMapParts(DrResMdoSeamWrkBase *base);
  void changeMemBaseMapParts(DrResMdoSeamWrkBase *base);
  void callRenderSeamBaseMap();
  void callGBuffRenderSeamBaseMap();
  void callLightPrePassRenderSeamBaseMap();
  void callRefractionRenderSeamBaseMap();
  void callAlphaRenderSeamBaseMap();
  void callSpAlphaRenderSeamBaseMap();
  void renderSeamBaseMap(int renderType);
  void createBaseMapDisplayList();
  void releaseBaseMap();
  DrResMdoSeamWrkBase *seachBaseIdx(int index);
  void releaseFreeSeamBase(DrResMdoSeamWrkBase *base);
  DrResMdoSeamWrkBase *createFreeSeamBase();
  void callShadowCacheBaseUpdate(u64 flags);
  void createBaseZPrePassDisplayList();
  void createBaseThicknesPassDisplayList(bool isFirst);
  void callShadowMapRenderSeamBaseMap(DrPixlShadowObj *shadow);
  void callBaseShadowCacheRender(DrPixlShadowCacheObj &cache);

  // Names from the game symbols _ZN2ml19DrMdoCtlSeamBaseMap27SEAM_BASEMAP_READ_DEN_CHECKE (0x71011b3148) and ...26SEAM_BASEMAP_READ_IN_CHECKE
  // (0x71011b314c); writable data, initial values read from the game's .data (100.0f, 5.0f).
  static f32 SEAM_BASEMAP_READ_DEN_CHECK;
  static f32 SEAM_BASEMAP_READ_IN_CHECK;
};

} // namespace ml
