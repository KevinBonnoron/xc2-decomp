#pragma once
#include <stddef.h>

#include "dr/dr_calc_clip_work_shadow_plane.h"
#include "dr/dr_pixl_shadow_cache_obj.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_uniform_array.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace grlib {
class CGLibDblUniformBlock;
} // namespace grlib

namespace ml {
class DrPixlMan;

class DrPixlShadowCacheMan {
public:
  class SHCACHE_WORK_TBL {
  public:
    DrPixlShadowCacheObj m_drPixlShadowCacheObj[9]; // Inferred role: shadow cache objects; original member name unknown.
    f32 unknown5850;                                // Inferred role: check range; original member name unknown.
    s32 unknown5854;                                // Inferred role: shadow map size; original member name unknown.
    f32 unknown5858;                                // Inferred role: set by the constructor; original member name unknown.
    f32 unknown585c;                                // Inferred role: set by the constructor; original member name unknown.
    f32 unknown5860;                                // Inferred role: set by the constructor; original member name unknown.
    u8 _5864[0x5870 - 0x5864];
    mm::Mat44 unknown5870; // Inferred role: shadow matrix; original member name unknown.
    mm::Mat44 unknown58b0; // Inferred role: shadow matrix of the draw work info; original member name unknown.
    u8 _58f0[0x5930 - 0x58f0];
    s32 unknown5930;                            // Inferred role: grid position x; original member name unknown.
    s32 unknown5934;                            // Inferred role: grid position y; original member name unknown.
    f32 unknown5938;                            // Inferred role: texture offset x; original member name unknown.
    f32 unknown593c;                            // Inferred role: texture offset y; original member name unknown.
    grlib::CGLibDepthTarget m_cGLibDepthTarget; // Inferred role: shadow direction depth target; original member name unknown.
  };

  static_assert(offsetof(SHCACHE_WORK_TBL, unknown5854) == 0x5854, "");
  static_assert(offsetof(SHCACHE_WORK_TBL, unknown5870) == 0x5870, "");
  static_assert(offsetof(SHCACHE_WORK_TBL, m_cGLibDepthTarget) == 0x5940, "");
  static_assert(sizeof(SHCACHE_WORK_TBL) == 0x6140, "");

  explicit DrPixlShadowCacheMan(DrPixlMan *pixlMan);
  ~DrPixlShadowCacheMan();
  bool isShadowMap() const;
  void callShadowCacheUpdate(bool isAll);
  void callShadowCacheVariance();
  void callFgShadowCacheUpdate();
  void update();
  void shadowCacheRender();
  void fastRender();
  void shadowmapRender(int index);
  void endMode();
  void setShadowDirRenderTarget(int index);
  void setupDirRenderTarget(int index);
  void *getShadowDirUniform(int index);
  void clearShadowMap();
  void clearZeroShadowMap();
  void addShadowCacheUpdate(bool isUpdate);
  void delShadowCacheUpdate();
  void callSelectShadowCacheUpdate(u64 mask);
  bool isShadowCache() const;
  u32 clipDirShadowChk(const mm::Vec3 &position, f32 radius, bool isFirst);
  void debugInfoRender();
  void debugShadowCacheRender();
  void createCacheBuff();
  void resetColorBuff();
  void createShadowTemp();
  void buffUpdate();

  static const f32 SHADOW_CHECK_RANGE_TBL[4]; // Name from the game symbol _ZN2ml20DrPixlShadowCacheMan22SHADOW_CHECK_RANGE_TBLE (16 bytes); read by DrResMdoSeamWrkInst::seachShadowInstMapRender.

  u32 unknown00;                          // Inferred role: flags; original member name unknown.
  DrPixlMan *m_drPixlMan;                 // Inferred role: pixl man; original member name unknown.
  SHCACHE_WORK_TBL m_SHCACHE_WORK_TBL[4]; // Inferred role: shadow cache works; original member name unknown.
  grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock> m_shadowDirUniform;
  u8 _18538[0x18540 - 0x18538];
  DrCalcClipWorkShadowPlane m_drCalcClipWorkShadowPlane[4]; // Inferred role: clip planes per shadow cascade, destroyed by the destructor; original member name unknown.
  mm::Vec3 unknown18780;                                    // Inferred role: view position of the last render; original member name unknown.
  mm::Vec3 unknown18790;                                    // Inferred role: shadow direction used by clipDirShadowChk (0x710085f0e4); original member name unknown.
  s32 unknown187a0;                                         // Inferred role: shadow map count per row; original member name unknown.
  s32 unknown187a4;                                         // Inferred role: shadow cache objects per work table; original member name unknown.
  s32 unknown187a8;                                         // Inferred role: current shadow cache work table; original member name unknown.
  s32 unknown187ac;                                         // Inferred role: shadow cache update count; original member name unknown.
  u64 unknown187b0;                                         // Inferred role: shadow cache select mask; original member name unknown.
  u64 unknown187b8;                                         // Inferred role: cleared by update; original member name unknown.
  s16 unknown187c0;                                         // Inferred role: full update countdown; original member name unknown.
};

static_assert(offsetof(DrPixlShadowCacheMan, m_drPixlMan) == 0x8, "");
static_assert(offsetof(DrPixlShadowCacheMan, m_SHCACHE_WORK_TBL) == 0x10, "");
static_assert(offsetof(DrPixlShadowCacheMan, m_shadowDirUniform) == 0x18510, "");
static_assert(offsetof(DrPixlShadowCacheMan, m_drCalcClipWorkShadowPlane) == 0x18540, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown18780) == 0x18780, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown18790) == 0x18790, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187a0) == 0x187a0, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187a4) == 0x187a4, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187a8) == 0x187a8, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187ac) == 0x187ac, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187b0) == 0x187b0, "");
static_assert(offsetof(DrPixlShadowCacheMan, unknown187c0) == 0x187c0, "");

} // namespace ml
