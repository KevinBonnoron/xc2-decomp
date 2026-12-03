#pragma once
#include <stddef.h>

#include "cloud/cloud_obj.h"
#include "cloud/cloud_uniform.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

// A cloud plane object. It owns six uniform blocks (a definition block and a colour block per plane
// side, plus the two blur blocks), the ten side vectors, the two colours cached from the cloud
// parameters and the plane's render state. updateSide and updateParams compute the sides;
// updateUniform uploads them. Layout from CloudObjPlane::CloudObjPlane (0x71007bad0c),
// ~CloudObjPlane (0x71007baeb0), the vtable for cloud::CloudObjPlane (0x71011b1380, slots D1/D2,
// D0, update, alphaRender and alphaRenderSec at 0x71007baeb0, 0x71007baf58, 0x71007baf7c,
// 0x71007bee38 and 0x71007bee74) and the 0x250-byte allocation of CloudObjMan::createPlane
// (0x71007b8ccc).
class CloudObjPlane : public CloudObj {
public:
  CloudObjPlane();
  ~CloudObjPlane() override;
  void update() override;
  void alphaRender() override;
  void alphaRenderSec() override;
  void updateSide();
  void updateParams();
  void updateUniform();
  void renderFog(u32 mode);
  void renderPlanePoli(u32 mode);
  void renderBlur(u32 mode);
  void renderBoxBlur(u32 mode);
  void renderDepth(u32 mode);
  void renderLastPoli(u32 mode);
  void renderPlaneDef();

  // Read-only data symbols of the game (0x7100f835a4 and 0x7100f835a8, 1.0f and 0.5f); no
  // function reconstructed here reads them yet.
  static f32 FLOW_CYCLE;
  static f32 FLOW_HALF_CYCLE;

  CloudUniform unknown20;  // Inferred role: definition uniform of plane side 0 (createDefUniform); original member name unknown.
  CloudUniform unknown58;  // Inferred role: definition uniform of plane side 1 (createDefUniform); original member name unknown.
  CloudUniform unknown90;  // Inferred role: colour uniform of plane side 0 (createColorUniform); original member name unknown.
  CloudUniform unknownc8;  // Inferred role: colour uniform of plane side 1 (createColorUniform); original member name unknown.
  CloudUniform unknown100; // Inferred role: horizontal blur uniform (createBlurUniform(false)); original member name unknown.
  CloudUniform unknown138; // Inferred role: vertical blur uniform (createBlurUniform(true)); original member name unknown.
  mm::Vec3 unknown170;     // Inferred role: first colour vector, passed to the colour uniform of side 0; original member name unknown.
  mm::Vec3 unknown180;     // Inferred role: second colour vector, passed to the colour uniform of side 1; original member name unknown.
  mm::Vec3 unknown190;     // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1a0;     // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1b0;     // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1c0;     // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1d0;     // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1e0;     // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1f0;     // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown200;     // Inferred role: colour vector of side 1; original member name unknown.
  f32 unknown210;          // Inferred role: phase accumulated by updateParams and wrapped at 1.0f; original member name unknown.
  f32 unknown214;          // Inferred role: second phase, starts at 0.5f; original member name unknown.
  bool unknown218;         // Inferred role: first frame not yet computed; cleared by updateParams; original member name unknown.
  f32 unknown21c;          // Inferred role: rotation passed to createDefUniform, 0.002f when unset; original member name unknown.
  u32 unknown220;          // Inferred role: index into a colour table, passed to the uniform builders; original member name unknown.
  mm::Col4 unknown224;     // Inferred role: colour cached from the parameters by updateParams, white at start; original member name unknown.
  mm::Col4 unknown234;     // Inferred role: colour cached from the parameters by updateParams, white at start; original member name unknown.
  bool unknown244;         // Inferred role: render state cleared by updateSide and read by the render passes; original member name unknown.
  f32 unknown248;          // Inferred role: value passed to every uniform builder; original member name unknown.
};

static_assert(offsetof(CloudObjPlane, unknown20) == 0x20, "");
static_assert(offsetof(CloudObjPlane, unknown58) == 0x58, "");
static_assert(offsetof(CloudObjPlane, unknown90) == 0x90, "");
static_assert(offsetof(CloudObjPlane, unknownc8) == 0xc8, "");
static_assert(offsetof(CloudObjPlane, unknown100) == 0x100, "");
static_assert(offsetof(CloudObjPlane, unknown138) == 0x138, "");
static_assert(offsetof(CloudObjPlane, unknown170) == 0x170, "");
static_assert(offsetof(CloudObjPlane, unknown180) == 0x180, "");
static_assert(offsetof(CloudObjPlane, unknown190) == 0x190, "");
static_assert(offsetof(CloudObjPlane, unknown1a0) == 0x1a0, "");
static_assert(offsetof(CloudObjPlane, unknown1b0) == 0x1b0, "");
static_assert(offsetof(CloudObjPlane, unknown1c0) == 0x1c0, "");
static_assert(offsetof(CloudObjPlane, unknown1d0) == 0x1d0, "");
static_assert(offsetof(CloudObjPlane, unknown1e0) == 0x1e0, "");
static_assert(offsetof(CloudObjPlane, unknown1f0) == 0x1f0, "");
static_assert(offsetof(CloudObjPlane, unknown200) == 0x200, "");
static_assert(offsetof(CloudObjPlane, unknown210) == 0x210, "");
static_assert(offsetof(CloudObjPlane, unknown214) == 0x214, "");
static_assert(offsetof(CloudObjPlane, unknown218) == 0x218, "");
static_assert(offsetof(CloudObjPlane, unknown21c) == 0x21c, "");
static_assert(offsetof(CloudObjPlane, unknown220) == 0x220, "");
static_assert(offsetof(CloudObjPlane, unknown224) == 0x224, "");
static_assert(offsetof(CloudObjPlane, unknown234) == 0x234, "");
static_assert(offsetof(CloudObjPlane, unknown244) == 0x244, "");
static_assert(offsetof(CloudObjPlane, unknown248) == 0x248, "");
static_assert(sizeof(CloudObjPlane) == 0x250, "");

} // namespace cloud
