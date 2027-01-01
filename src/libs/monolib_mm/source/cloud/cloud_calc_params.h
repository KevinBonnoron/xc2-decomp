#pragma once
#include <stddef.h>

#include "grlib/cglib_dbl_uniform_block.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace grlib {
class CGLibDepthBuffer;
class CGLibDepthTarget;
class CGLibRenderTarget;
} // namespace grlib

namespace ml {
class IDrDrawWorkInfo;
} // namespace ml

namespace cloud {

enum CldTileType {
  CLD_TILE_TYPE_UNKNOWN_0 = 0, // Inferred role: reduction pass (alphaFastRender); original enumerator name unknown.
  CLD_TILE_TYPE_UNKNOWN_1 = 1, // Inferred role: plane pass; original enumerator name unknown.
  CLD_TILE_TYPE_UNKNOWN_2 = 2,
};

class CloudCalcParams {
public:
  // One tiled-cache state per (buffer, tile type); beginTile/endTile select [unknown498][type].
  // Inferred role: tiled cache state; original type name unknown.
  struct unknown001 {
    u32 unknown00; // Inferred role: tile width; original member name unknown.
    u32 unknown04; // Inferred role: tile height; original member name unknown.
    u8 unknown08;  // Inferred role: tiled cache enabled; original member name unknown.
    u8 _09[0x0c - 0x09];
  };

  static_assert(offsetof(unknown001, unknown08) == 0x08, "");
  static_assert(sizeof(unknown001) == 0x0c, "");

  // Inferred plane parameters; original type and member names unknown. renderPlanePoli (0x71007bdc48)
  // selects +0x1b8 or +0x254, tests +0x78 and reads the shader variant at +0x98.
  struct unknown002 {
    mm::Col3 m_planeCol[2]; // CloudMan::getPlaneCol reads the first plane's pair.
    f32 unknown18;
    f32 unknown1c;
    f32 unknown20;
    f32 unknown24;
    f32 unknown28[20]; // Blended by DrEnvColiParameter::updateCloudParams.
    f32 unknown78[8];  // Copied for version 0x1001.
    u32 unknown98;
  };

  static_assert(offsetof(unknown002, unknown28) == 0x28, "");
  static_assert(offsetof(unknown002, unknown78) == 0x78, "");
  static_assert(offsetof(unknown002, unknown98) == 0x98, "");
  static_assert(sizeof(unknown002) == 0x9c, "");

  CloudCalcParams();
  ~CloudCalcParams();
  void apply(const ml::IDrDrawWorkInfo *workInfo);
  void parmUpdate();
  void end();
  void setMainRenderTarget();
  const f32 *getFogTbl() const;
  f32 getShadowOfs(u32 index) const;
  void *getShadowTex(u32 index);
  const mm::Mat44 &getShadowMatrix(u32 index) const;
  void setMainRenderTargetAndDepth(bool isDepth, bool isSecondDepth);
  void setPlnReductionTarget(bool isDepth);
  void setMdlReductionTarget();
  void setSkyReductionTarget();
  void setMdlZBuffReductionTarget(bool isSky);
  void beginTile(CldTileType type);
  void endTile(CldTileType type);

  const ml::IDrDrawWorkInfo *unknown00; // Inferred role: draw work info; original member name unknown.
  mm::Mat44 unknown10;                  // Inferred role: inverse view matrix; original member name unknown.
  mm::Mat44 unknown50;                  // Inferred role: view matrix; original member name unknown.
  mm::Mat44 unknown90;                  // Inferred role: view matrix without translation; original member name unknown.
  mm::Mat44 unknownd0;                  // Inferred role: sky projection; original member name unknown.
  mm::Mat44 unknown110;                 // Inferred role: inverse projection for fog; original member name unknown.
  // createSkyUniform (0x71007bf61c) copies all 16 bytes at 0x150. createColorUniform (0x71007bd264) and createDefUniform (0x71007bc5cc) transform it as one Vec3: read from a float array
  // they give 26 and 4 differing rows. calcSamplingPos (0x71007b7884) snaps all three components at 0x180.
  mm::Vec3 unknown150; // Inferred role: camera position; original member name unknown.
  mm::Vec3 unknown160; // Inferred role: view direction copied from IDrDrawWorkInfo +0xc0; original member name unknown.
  f32 unknown170;      // Inferred role: cloud density; original member name unknown.
  u8 _174[0x180 - 0x174];
  mm::Vec3 unknown180; // Inferred role: flow sampling position; original member name unknown.
  f32 unknown190;      // Inferred role: original member name unknown.
  f32 unknown194;      // Inferred role: height; original member name unknown.
  f32 unknown198;      // Inferred role: original member name unknown.
  u32 unknown19c;      // Inferred role: cld num; original member name unknown.
  bool unknown1a0;     // Inferred role: original member name unknown.
  u8 _1a1[0x1a4 - 0x1a1];
  f32 unknown1a4; // Inferred role: horizontal blur offset scale; original member name unknown.
  f32 unknown1a8; // Inferred role: vertical blur offset scale; original member name unknown.
  u8 _1ac[0x1b4 - 0x1ac];
  u32 unknown1b4;        // Inferred role: free alpha memory; original member name unknown.
  unknown002 unknown1b8; // Inferred role: first plane; original member name unknown.
  unknown002 unknown254; // Inferred role: second plane; original member name unknown.
  f32 unknown2f0[3];     // Inferred role: cloud colors blended by updateCloudParams; original member name unknown.
  f32 unknown2fc;        // Inferred role: sky color; original member name unknown.
  f32 unknown300;        // Inferred role: sky color; original member name unknown.
  f32 unknown304;        // Inferred role: sky color; original member name unknown.
  f32 unknown308;        // Inferred role: sky color; original member name unknown.
  f32 unknown30c;        // Inferred role: sky color; original member name unknown.
  f32 unknown310;        // Inferred role: sky color; original member name unknown.
  f32 unknown314;        // Inferred role: sky color copied by updateCloudParams (version 0x1001); original member name unknown.
  f32 unknown318;        // Inferred role: sky height; original member name unknown.
  f32 unknown31c;        // Inferred role: sky height range; original member name unknown.
  f32 unknown320;        // Inferred role: sky color blended by updateCloudParams; original member name unknown.
  f32 unknown324;        // Inferred role: sky color blended by updateCloudParams; original member name unknown.
  f32 unknown328;        // Inferred role: sky color blended by updateCloudParams; original member name unknown.
  f32 unknown32c;        // Inferred role: detail uniform color; original member name unknown.
  f32 unknown330;        // Inferred role: detail uniform color; original member name unknown.
  f32 unknown334;        // Inferred role: detail uniform color; original member name unknown.
  f32 unknown338;        // Inferred role: sky parameter blended by updateCloudParams; original member name unknown.
  f32 unknown33c;        // Inferred role: sky parameter blended by updateCloudParams; original member name unknown.
  f32 unknown340;        // Inferred role: sky scale; original member name unknown.
  f32 unknown344;        // Inferred role: sky scale; original member name unknown.
  f32 unknown348;        // Inferred role: sky parameter; original member name unknown.
  f32 unknown34c;        // Inferred role: sky parameter; original member name unknown.
  f32 unknown350;        // Inferred role: sky parameter blended by updateCloudParams; original member name unknown.
  f32 unknown354;        // Inferred role: sky parameter blended by updateCloudParams; original member name unknown.
  s32 unknown358;        // Inferred role: detail render target size, copied to CloudObjSky::unknown4b8; original member name unknown.
  u32 unknown35c;        // Inferred role: sky shader variant passed to setShader by renderSkyPoli; original member name unknown.
  f32 unknown360;        // Inferred role: model color; original member name unknown.
  f32 unknown364;        // Inferred role: model color; original member name unknown.
  f32 unknown368;        // Inferred role: model color; original member name unknown.
  f32 unknown36c;        // Inferred role: model color; original member name unknown.
  f32 unknown370;        // Inferred role: model color; original member name unknown.
  f32 unknown374;        // Inferred role: model color; original member name unknown.
  f32 unknown378;        // Inferred role: model color blended by updateCloudParams; original member name unknown.
  f32 unknown37c;        // Inferred role: model color blended by updateCloudParams; original member name unknown.
  f32 unknown380;        // Inferred role: original member name unknown.
  f32 unknown384;        // Inferred role: original member name unknown.
  // The constructor (0x71007b68b4) sets two triples to (1,1,1) and (0,0,0), leaving +0x3a4..+0x3ab untouched.
  // Inferred grouping; original member names unknown.
  f32 unknown388[3];
  f32 unknown394[3];
  f32 unknown3a0;
  u8 _3a4[0x3ac - 0x3a4];
  f32 unknown3ac;
  f32 unknown3b0; // Inferred role: particle uniform fourth component; original member name unknown.
  u32 unknown3b4; // Inferred role: reduction width; original member name unknown.
  u32 unknown3b8; // Inferred role: reduction height; original member name unknown.
  u32 unknown3bc; // Inferred role: screen width; original member name unknown.
  u32 unknown3c0; // Inferred role: screen height; original member name unknown.
  f32 unknown3c4; // Inferred role: screen aspect ratio; original member name unknown.
  f32 unknown3c8; // Inferred role: field of view; original member name unknown.
  f32 unknown3cc; // Inferred role: near clip distance; original member name unknown.
  f32 unknown3d0; // Inferred role: far clip distance; original member name unknown.
  u8 _3d4[0x3e0 - 0x3d4];
  // apply (0x71007b6d60) copies two 12-byte colors from IDrDrawWorkInfo +0x244 and +0x250.
  // Six scalar assignments give 363 instructions instead of 361.
  mm::Col3 unknown3e0; // Inferred role: ambient light color; original member name unknown.
  mm::Col3 unknown3ec; // Inferred role: sun light color; original member name unknown.
  u8 _3f8[0x400 - 0x3f8];
  mm::Vec3 unknown400;                  // Inferred role: direction of the sun; original member name unknown.
  f32 unknown410;                       // Inferred role: reduction width scale; original member name unknown.
  f32 unknown414;                       // Inferred role: reduction height scale; original member name unknown.
  f32 unknown418;                       // Inferred role: reduction width factor; original member name unknown.
  f32 unknown41c;                       // Inferred role: reduction height factor; original member name unknown.
  grlib::CGLibRenderTarget *unknown420; // Inferred role: main render target; original member name unknown.
  grlib::CGLibDepthTarget *unknown428;  // Inferred role: reduction depth target; original member name unknown.
  grlib::CGLibDepthTarget *unknown430;  // Inferred role: reduction second depth target; original member name unknown.
  grlib::CGLibDepthBuffer *unknown438;  // Inferred role: main depth buffer; original member name unknown.
  grlib::CGLibRenderTarget *unknown440; // Inferred role: second render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown448; // Inferred role: refraction map; original member name unknown.
  grlib::CGLibRenderTarget *unknown450; // Inferred role: reduced depth target; original member name unknown.
  grlib::CGLibRenderTarget *unknown458; // Inferred role: third render target; original member name unknown.

  grlib::CGLibDblUniformBlock unknown460; // Inferred role: calc uniform; original member name unknown.
  u16 unknown498;                         // Inferred role: tile state index; original member name unknown.
  u8 _49a[0x49c - 0x49a];
  unknown001 unknown49c[2][3]; // Inferred role: tiled cache states; original member name unknown.
};

static_assert(offsetof(CloudCalcParams, unknown00) == 0x00, "");
static_assert(offsetof(CloudCalcParams, unknown10) == 0x10, "");
static_assert(offsetof(CloudCalcParams, unknown50) == 0x50, "");
static_assert(offsetof(CloudCalcParams, unknown90) == 0x90, "");
static_assert(offsetof(CloudCalcParams, unknownd0) == 0xd0, "");
static_assert(offsetof(CloudCalcParams, unknown110) == 0x110, "");
static_assert(offsetof(CloudCalcParams, unknown150) == 0x150, "");
static_assert(offsetof(CloudCalcParams, unknown160) == 0x160, "");
static_assert(offsetof(CloudCalcParams, unknown170) == 0x170, "");
static_assert(offsetof(CloudCalcParams, unknown180) == 0x180, "");
static_assert(offsetof(CloudCalcParams, unknown194) == 0x194, "");
static_assert(offsetof(CloudCalcParams, unknown19c) == 0x19c, "");
static_assert(offsetof(CloudCalcParams, unknown1a4) == 0x1a4, "");
static_assert(offsetof(CloudCalcParams, unknown1a8) == 0x1a8, "");
static_assert(offsetof(CloudCalcParams, unknown1b4) == 0x1b4, "");
static_assert(offsetof(CloudCalcParams, unknown1b8) == 0x1b8, "");
static_assert(offsetof(CloudCalcParams, unknown254) == 0x254, "");
static_assert(offsetof(CloudCalcParams, unknown2f0) == 0x2f0, "");
static_assert(offsetof(CloudCalcParams, unknown314) == 0x314, "");
static_assert(offsetof(CloudCalcParams, unknown320) == 0x320, "");
static_assert(offsetof(CloudCalcParams, unknown324) == 0x324, "");
static_assert(offsetof(CloudCalcParams, unknown328) == 0x328, "");
static_assert(offsetof(CloudCalcParams, unknown338) == 0x338, "");
static_assert(offsetof(CloudCalcParams, unknown33c) == 0x33c, "");
static_assert(offsetof(CloudCalcParams, unknown358) == 0x358, "");
static_assert(offsetof(CloudCalcParams, unknown35c) == 0x35c, "");
static_assert(offsetof(CloudCalcParams, unknown350) == 0x350, "");
static_assert(offsetof(CloudCalcParams, unknown354) == 0x354, "");
static_assert(offsetof(CloudCalcParams, unknown378) == 0x378, "");
static_assert(offsetof(CloudCalcParams, unknown37c) == 0x37c, "");
static_assert(offsetof(CloudCalcParams, unknown2fc) == 0x2fc, "");
static_assert(offsetof(CloudCalcParams, unknown318) == 0x318, "");
static_assert(offsetof(CloudCalcParams, unknown32c) == 0x32c, "");
static_assert(offsetof(CloudCalcParams, unknown340) == 0x340, "");
static_assert(offsetof(CloudCalcParams, unknown360) == 0x360, "");
static_assert(offsetof(CloudCalcParams, unknown380) == 0x380, "");
static_assert(offsetof(CloudCalcParams, unknown384) == 0x384, "");
static_assert(offsetof(CloudCalcParams, unknown388) == 0x388, "");
static_assert(offsetof(CloudCalcParams, unknown394) == 0x394, "");
static_assert(offsetof(CloudCalcParams, unknown3a0) == 0x3a0, "");
static_assert(offsetof(CloudCalcParams, unknown3ac) == 0x3ac, "");
static_assert(offsetof(CloudCalcParams, unknown3b0) == 0x3b0, "");
static_assert(offsetof(CloudCalcParams, unknown3b4) == 0x3b4, "");
static_assert(offsetof(CloudCalcParams, unknown3b8) == 0x3b8, "");
static_assert(offsetof(CloudCalcParams, unknown3bc) == 0x3bc, "");
static_assert(offsetof(CloudCalcParams, unknown3c0) == 0x3c0, "");
static_assert(offsetof(CloudCalcParams, unknown3c4) == 0x3c4, "");
static_assert(offsetof(CloudCalcParams, unknown3c8) == 0x3c8, "");
static_assert(offsetof(CloudCalcParams, unknown3cc) == 0x3cc, "");
static_assert(offsetof(CloudCalcParams, unknown3d0) == 0x3d0, "");
static_assert(offsetof(CloudCalcParams, unknown3e0) == 0x3e0, "");
static_assert(offsetof(CloudCalcParams, unknown3ec) == 0x3ec, "");
static_assert(offsetof(CloudCalcParams, unknown400) == 0x400, "");
static_assert(offsetof(CloudCalcParams, unknown410) == 0x410, "");
static_assert(offsetof(CloudCalcParams, unknown414) == 0x414, "");
static_assert(offsetof(CloudCalcParams, unknown418) == 0x418, "");
static_assert(offsetof(CloudCalcParams, unknown41c) == 0x41c, "");
static_assert(offsetof(CloudCalcParams, unknown420) == 0x420, "");
static_assert(offsetof(CloudCalcParams, unknown428) == 0x428, "");
static_assert(offsetof(CloudCalcParams, unknown430) == 0x430, "");
static_assert(offsetof(CloudCalcParams, unknown438) == 0x438, "");
static_assert(offsetof(CloudCalcParams, unknown440) == 0x440, "");
static_assert(offsetof(CloudCalcParams, unknown448) == 0x448, "");
static_assert(offsetof(CloudCalcParams, unknown450) == 0x450, "");
static_assert(offsetof(CloudCalcParams, unknown458) == 0x458, "");
static_assert(offsetof(CloudCalcParams, unknown460) == 0x460, "");
static_assert(offsetof(CloudCalcParams, unknown498) == 0x498, "");
static_assert(offsetof(CloudCalcParams, unknown49c) == 0x49c, "");
// unknown49c ends at 0x4e4; the alignas(16) Mat44 members round sizeof up to 0x4f0.
static_assert(sizeof(CloudCalcParams) == 0x4f0, "");

} // namespace cloud
