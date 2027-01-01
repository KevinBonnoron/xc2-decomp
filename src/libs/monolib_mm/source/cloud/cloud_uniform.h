#pragma once
#include <stddef.h>

#include "grlib/cglib_dbl_uniform_block.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

class CloudMdlParts;
struct CMLObjData;

// Particle record consumed by createParticlesUniform. The layout comes from the uniform copy:
// position at 0x00, three values at 0x20 and one at 0x30, 0x40 bytes apart.
struct CloudWrkParticles {
  mm::Vec3 unknown00; // Inferred role: position transformed by createParticlesUniform; original member name unknown.
  u8 _10[0x20 - 0x10];
  mm::Vec3 unknown20; // Inferred role: three uniform words at +0x14..+0x1c; original member name unknown.
  f32 unknown30;      // Inferred role: uniform word at +0x10; original member name unknown.
  u8 _34[0x40 - 0x34];
};

// Block types of the cloud shaders; only the indices used by the matched functions are known, the
// original enumerator names are unknown.
enum CloudUniformType {
  CLOUD_UNIFORM_TYPE_UNKNOWN_0 = 0,   // Inferred role: block type 0; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_1 = 1,   // Inferred role: block type 1; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_2 = 2,   // Inferred role: CloudCalcParams loads s_nUniformBlockSize + 8; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_6 = 6,   // Inferred role: block type 6; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_7 = 7,   // Inferred role: block type 7; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_8 = 8,   // Inferred role: block type 8; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_9 = 9,   // Inferred role: block type 9; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_10 = 10, // Inferred role: block type 10; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_11 = 11, // Inferred role: block type 11; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_12 = 12, // Inferred role: block type 12; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_14 = 14, // Inferred role: block type 14; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_15 = 15, // Inferred role: block type 15; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_16 = 16, // Inferred role: block type 16; original enumerator name unknown.
  CLOUD_UNIFORM_TYPE_UNKNOWN_17 = 17, // Inferred role: block type 17; original enumerator name unknown.
};

// A double-buffered uniform block of the cloud shaders. The create* functions upload values read
// from CloudCalcParams (CloudMan::get()->unknown50->unknown38) into the mapped buffer of the block.
class CloudUniform : public grlib::CGLibDblUniformBlock {
public:
  CloudUniform();
  ~CloudUniform();
  void createUniform(CloudUniformType type, u32 num);
  void updateData();
  void releaseUniform();

  void createFogUniform();
  void createFlowMdlUniform(f32 speed);
  void createFlowShadow();
  void createMdlColUniform();
  void createMdlPosUniform();
  void createDefUniform(u32 index, u32 side, f32 radius, f32 sideHeight);
  void createBlurUniform(bool horizontal);
  void createColorUniform(const mm::Vec3 &a, const mm::Vec3 &b, const mm::Vec3 &c, const mm::Vec3 &d, const mm::Vec3 &e, f32 f, f32 g, f32 h, u32 index, u32 side, f32 sideHeight);
  void createLightUniform();
  void createDetailUniform(const mm::Vec3 &detail);
  void createGlbFogUniform();
  void createSkyVertexUniform();
  void createSkyUniform(const mm::Vec3 &pos);
  void createParticlesUniform(const CloudWrkParticles *particles, u32 count);
  void createMdlPolyUniform(const CloudMdlParts *parts, const mm::Vec3 &a, const mm::Vec3 &b, const CMLObjData *data);
  void createPartCalcUniform(u32 width, u32 height);
  bool createDownDepthUniform(u32 width, u32 height);
  static f32 gaussianDistribution(f32 x, f32 y, f32 sigma);
  void getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho);
  void getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho);

  static u32 s_nUniformBlockSize[18];
  static f32 s_fPlaneSideRot[2];
};

static_assert(sizeof(CloudUniform) == 0x38, "");

static_assert(offsetof(CloudWrkParticles, unknown00) == 0x00, "");
static_assert(offsetof(CloudWrkParticles, unknown20) == 0x20, "");
static_assert(offsetof(CloudWrkParticles, unknown30) == 0x30, "");
static_assert(sizeof(CloudWrkParticles) == 0x40, "");

} // namespace cloud
