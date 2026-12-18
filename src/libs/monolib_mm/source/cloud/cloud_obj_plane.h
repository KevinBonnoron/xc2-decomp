#pragma once
#include <stddef.h>

#include "cloud/cloud_obj.h"
#include "cloud/cloud_uniform.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

// A cloud plane object. It owns six uniform blocks, the ten side vectors, the two colours cached
// from the cloud parameters and the plane's render state. Layout from CloudObjPlane's constructor
// (0x71007bad0c) and destructor (0x71007baeb0).
class CloudObjPlane : public CloudObj {
public:
  CloudObjPlane();
  ~CloudObjPlane() override;
  void update() override;
  void alphaRender() override;
  void alphaRenderSec() override;
  void updateParams();
  void updateUniform();
  void updateSide();
  void renderPlaneDef();
  void renderPlanePoli(u32 index);
  void renderDepth(u32 index);
  void renderLastPoli(u32 index);
  void renderBlur(u32 index);
  void renderBoxBlur(u32 index);
  void renderFog(u32 index);

  static f32 FLOW_CYCLE;
  static f32 FLOW_HALF_CYCLE;

  CloudUniform unknown20[2]; // Inferred role: definition uniforms of plane sides 0 and 1; original member name unknown.
  CloudUniform unknown90[2]; // Inferred role: colour uniforms of plane sides 0 and 1; original member name unknown.
  CloudUniform unknown100;   // Inferred role: horizontal blur uniform; original member name unknown.
  CloudUniform unknown138;   // Inferred role: vertical blur uniform; original member name unknown.
  mm::Vec3 unknown170;       // Inferred role: first colour vector of side 0; original member name unknown.
  mm::Vec3 unknown180;       // Inferred role: second colour vector of side 1; original member name unknown.
  mm::Vec3 unknown190;       // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1a0;       // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1b0;       // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1c0;       // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1d0;       // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown1e0;       // Inferred role: colour vector of side 1; original member name unknown.
  mm::Vec3 unknown1f0;       // Inferred role: colour vector of side 0; original member name unknown.
  mm::Vec3 unknown200;       // Inferred role: colour vector of side 1; original member name unknown.
  f32 unknown210;            // Inferred role: phase accumulated by updateParams; original member name unknown.
  f32 unknown214;            // Inferred role: second phase; original member name unknown.
  bool unknown218;           // Inferred role: cleared by updateParams; original member name unknown.
  f32 unknown21c;            // Inferred role: rotation passed to createDefUniform; original member name unknown.
  u32 unknown220;            // Inferred role: index into a colour table; original member name unknown.
  mm::Col4 unknown224;       // Inferred role: colour cached by updateParams; original member name unknown.
  mm::Col4 unknown234;       // Inferred role: colour cached by updateParams; original member name unknown.
  bool unknown244;           // Inferred role: render state cleared by updateSide; original member name unknown.
  f32 unknown248;            // Inferred role: value passed to the uniform builders; original member name unknown.
};

static_assert(offsetof(CloudObjPlane, unknown20) == 0x20, "");
static_assert(offsetof(CloudObjPlane, unknown90) == 0x90, "");
static_assert(offsetof(CloudObjPlane, unknown100) == 0x100, "");
static_assert(offsetof(CloudObjPlane, unknown138) == 0x138, "");
static_assert(sizeof(CloudObjPlane) == 0x250, "");

} // namespace cloud
