#pragma once
#include <stddef.h>

#include "dr/dr_pixl_post_obj.h"
#include "types.h"

namespace grlib {
class CGLibRenderTarget;
} // namespace grlib

namespace ml {
class DrMan;
class DrPixlMan;
class DrPixlPostMan;

class DrPixlPostObjDepthofField : public DrPixlPostObj {
public:
  DrPixlPostObjDepthofField(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan);
  ~DrPixlPostObjDepthofField();
  void update();
  void render();
  void renderDepthSample();
  void renderDepthAllSample();
  void renderDofScaleDown();
  void renderDofPass();
  void renderCalc();
  void resetColorBuff();
  void releaseColorBuff();

  grlib::CGLibRenderTarget *unknown18; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown20; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown28; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown30; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown38; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown40; // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderTarget *unknown48; // Inferred role: render target; original member name unknown.
  s32 unknown50;                       // Inferred role: dof pixl lv; original member name unknown.
  f32 unknown54;                       // Inferred role: dof pixl scale; original member name unknown.
  bool unknown58;                      // Inferred role: clear request; original member name unknown.
  bool unknown59;                      // Inferred role: color filter trans z; original member name unknown.
  u8 _5a[0x5c - 0x5a];
  f32 unknown5c[12][2]; // Inferred role: sample offsets of the dof passes, pairs around 0.5; original member name unknown.
  u8 _bc[0xc0 - 0xbc];
};

static_assert(offsetof(DrPixlPostObjDepthofField, unknown18) == 0x18, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown38) == 0x38, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown40) == 0x40, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown48) == 0x48, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown50) == 0x50, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown54) == 0x54, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown58) == 0x58, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown59) == 0x59, "");
static_assert(offsetof(DrPixlPostObjDepthofField, unknown5c) == 0x5c, "");
static_assert(sizeof(DrPixlPostObjDepthofField) == 0xc0, "");

} // namespace ml
