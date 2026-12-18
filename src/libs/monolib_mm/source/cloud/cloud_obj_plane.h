#pragma once
#include "cloud/cloud_obj.h"
#include "types.h"

namespace cloud {

// A cloud plane object. Only the layout is reconstructed so far; the methods are matched separately.
class CloudObjPlane : public CloudObj {
public:
  static f32 FLOW_CYCLE;
  static f32 FLOW_HALF_CYCLE;

  CloudObjPlane();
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

  u8 _20[0x250 - 0x20];
};

static_assert(sizeof(CloudObjPlane) == 0x250, "");

} // namespace cloud
