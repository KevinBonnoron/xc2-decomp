#pragma once
#include <stddef.h>

#include "cloud/cloud_mdl_list_man.h"
#include "cloud/cloud_obj.h"
#include "cloud/cloud_uniform.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

// A cloud model object. It owns the list of model parts and the two uniform blocks the parts draw
// with; its position vector is handed to every visible part by updateUniform.
class CloudObjMdl : public CloudObj {
public:
  CloudObjMdl();
  ~CloudObjMdl() override;
  void update() override;
  void alphaRender() override;
  void alphaRenderSec() override;
  void updateParams();
  void updateUniform();
  void renderMdl();
  void renderRedOffPoli();
  void renderBaseMdlPoli();
  // Body held back: it matches, but its three shared getTextureLocation lookups make the quality gate report a
  // block fifteen functions on main already share, so it waits on the owner's word and a follow-up PR. renderMdl
  // and alphaRenderSec call the game's symbol here.
  void renderLastPoli();
  void counterRender();

  CloudMdlListMan m_cloudMdlListMan; // Named after the game type (decision 58): the only CloudMdlListMan member of the class.
  CloudUniform unknown30;            // Inferred role: model uniform filled from CloudCalcParams by updateUniform; original member name unknown.
  CloudUniform unknown68;            // Inferred role: model uniform filled by CloudUniform::createMdlPosUniform; original member name unknown.
  mm::Vec3 unknownA0;                // Inferred role: vector handed to CloudMdlParts::createUniform; original member name unknown.
  f32 unknownB0;                     // Inferred role: original member name unknown; initialised to 1.0f, not read by the reconstructed methods.
  f32 unknownB4;                     // Inferred role: original member name unknown; initialised to 2.0f, not read by the reconstructed methods.
};

static_assert(offsetof(CloudObjMdl, m_cloudMdlListMan) == 0x20, "");
static_assert(offsetof(CloudObjMdl, unknown30) == 0x30, "");
static_assert(offsetof(CloudObjMdl, unknown68) == 0x68, "");
static_assert(offsetof(CloudObjMdl, unknownA0) == 0xa0, "");
static_assert(offsetof(CloudObjMdl, unknownB0) == 0xb0, "");
static_assert(offsetof(CloudObjMdl, unknownB4) == 0xb4, "");
static_assert(sizeof(CloudObjMdl) == 0xc0, "");

} // namespace cloud
