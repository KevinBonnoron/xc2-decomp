#pragma once
#include <stddef.h>

#include "cloud/cloud_obj.h"
#include "cloud/cloud_uniform.h"
#include "grlib/cglib_render_target.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

// A sky object. It owns the two sky uniform blocks, the detail uniform block and the detail render
// target; updateUniform fills them from CloudCalcParams and alphaRender draws the detail, sky and last
// passes.
class CloudObjSky : public CloudObj {
public:
  CloudObjSky();
  ~CloudObjSky() override;
  void update() override;
  void alphaRender() override;
  void updateParams();
  void updateUniform();
  void renderDetailPoli();
  void renderSkyPoli();
  void renderLastPoli();

  CloudUniform unknown20;                       // Inferred role: sky vertex uniform of createSkyVertexUniform; original member name unknown.
  CloudUniform unknown58;                       // Inferred role: sky uniform of createSkyUniform; original member name unknown.
  CloudUniform unknown90;                       // Inferred role: detail uniform; original member name unknown.
  grlib::CGLibRenderTarget m_cGLibRenderTarget; // Named after the game type (decision 58); detail render target.
  mm::Vec3 unknown490;                          // Inferred role: sky position passed to createSkyUniform; original member name unknown.
  mm::Vec3 unknown4a0;                          // Inferred role: detail offset; original member name unknown.
  f32 unknown4b0;                               // Inferred role: value copied from CloudCalcParams::unknown334; original member name unknown.
  bool unknown4b4;                              // Inferred role: height not yet applied; original member name unknown.
  bool unknown4b5;                              // Inferred role: detail target needs a clear; original member name unknown.
  u8 _4b6[0x4b8 - 0x4b6];
  s32 unknown4b8; // Inferred role: detail target size copied from CloudCalcParams; original member name unknown.
  u8 _4bc[0x4c0 - 0x4bc];
};

static_assert(offsetof(CloudObjSky, unknown20) == 0x20, "");
static_assert(offsetof(CloudObjSky, unknown58) == 0x58, "");
static_assert(offsetof(CloudObjSky, unknown90) == 0x90, "");
static_assert(offsetof(CloudObjSky, m_cGLibRenderTarget) == 0xc8, "");
static_assert(offsetof(CloudObjSky, unknown490) == 0x490, "");
static_assert(offsetof(CloudObjSky, unknown4a0) == 0x4a0, "");
static_assert(offsetof(CloudObjSky, unknown4b0) == 0x4b0, "");
static_assert(offsetof(CloudObjSky, unknown4b4) == 0x4b4, "");
static_assert(offsetof(CloudObjSky, unknown4b5) == 0x4b5, "");
static_assert(offsetof(CloudObjSky, unknown4b8) == 0x4b8, "");
static_assert(sizeof(CloudObjSky) == 0x4c0, "");

} // namespace cloud
