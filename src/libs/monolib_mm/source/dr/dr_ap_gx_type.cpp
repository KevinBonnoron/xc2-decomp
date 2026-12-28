#include "dr/dr_ap_gx_type.h"

#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_state.h"

namespace ml {

// Inferred role: stencil operations; original name unknown.
static const GrlStencil unknown002[] = {
    GRL_STENCIL_UNKNOWN_1,
    GRL_STENCIL_UNKNOWN_2,
    GRL_STENCIL_UNKNOWN_3,
    GRL_STENCIL_UNKNOWN_4,
    GRL_STENCIL_UNKNOWN_5,
    GRL_STENCIL_UNKNOWN_6,
    GRL_STENCIL_UNKNOWN_7,
    GRL_STENCIL_UNKNOWN_8,
};

// Inferred role: compare functions; original name unknown.
static const GrlCompare unknown003[] = {
    GRL_COMPARE_UNKNOWN_0,
    GRL_COMPARE_UNKNOWN_1,
    GRL_COMPARE_UNKNOWN_2,
    GRL_COMPARE_UNKNOWN_3,
    GRL_COMPARE_UNKNOWN_4,
    GRL_COMPARE_UNKNOWN_5,
    GRL_COMPARE_UNKNOWN_6,
    GRL_COMPARE_UNKNOWN_7,
};

void DrAPGxType::setupScreenQuads(bool isBlend) {
  if (isBlend) {
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  } else {
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  }
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupScreenQuadsWithAlpha() {
  grlib::CGLibColorCtl::setBlendControl(
      GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupAlphaAddMaterial() {
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupBloomAddMaterial(GrlBlendFunc source, GrlBlendFunc destination) {
  grlib::CGLibColorCtl::setBlendControl(source, destination, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::beginOccQuery() {
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibDepthCtl::setDepthControl(true, false, GRL_COMPARE_UNKNOWN_3);
}

void DrAPGxType::endOccQuery() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPGxType::beginMaxBlend() {
  grlib::CGLibColorCtl::setBlendControl(
      GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_5, GRL_LOGIC_TYPE_UNKNOWN_3);
}

void DrAPGxType::endMaxBlend() { grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3); }

void DrAPGxType::beginShadow() { grlib::CGLibColorCtl::setColorBufferOff(); }

void DrAPGxType::endShadow() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPGxType::beginSimpleShadow() { grlib::CGLibColorCtl::setColorChannelMask(false, true, false, false); }

void DrAPGxType::endSimpleShadow() { grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true); }

void DrAPGxType::shadowCacheSetup() {
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_7);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::beginAoBlur() { grlib::CGLibColorCtl::setColorChannelMask(true, false, false, false); }

void DrAPGxType::endAoBlur() { grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true); }

void DrAPGxType::beginColorOff() { grlib::CGLibColorCtl::setColorBufferOff(); }

void DrAPGxType::endColorOff() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPGxType::setupAlphaChanel(bool isAlpha) {
  if (isAlpha) {
    grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true);
  } else {
    grlib::CGLibColorCtl::setColorChannelMask(true, true, true, false);
  }
}

void DrAPGxType::setupCullingOff() { grlib::CGLibPolygon::setCullingOff(); }

void DrAPGxType::setupCullingFront() { grlib::CGLibPolygon::setCullingFront(); }

void DrAPGxType::setupCullingBack() { grlib::CGLibPolygon::setCullingBack(); }

void DrAPGxType::setupStencilPrePassReset() { grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_1); }

void DrAPGxType::setupStencilTest(u8 isTest, u8 isWrite, int compare, u8 isStencil, u32 ref, u32 mask, int stencilCompare, int fail, int depthFail, int pass) {
  grlib::CGLibDepthCtl::setDepthStencilControl(isTest, isWrite, unknown003[compare], isStencil, unknown003[stencilCompare], ref, mask, mask, unknown002[fail], unknown002[depthFail], unknown002[pass]);
}

void DrAPGxType::setupStencilTestWriteMask(u8 isTest, u8 isWrite, int compare, u8 isStencil, u32 ref, u32 mask, u32 writeMask, int stencilCompare, int fail, int depthFail, int pass) {
  grlib::CGLibDepthCtl::setDepthStencilControl(
      isTest, isWrite, unknown003[compare], isStencil, unknown003[stencilCompare], ref, mask, writeMask, unknown002[fail], unknown002[depthFail], unknown002[pass]);
}

void DrAPGxType::setupDepthContl(u8 isTest, u8 isWrite, int compare) { grlib::CGLibDepthCtl::setDepthControl(isTest, isWrite, unknown003[compare]); }

// Arms decoded from the jump table 0x7100f845b8 (1.0.0: 0x71008a44f8, 48 instructions). The cases are in descending order because the game's arms keep their own constants: in ascending order
// (or 20 random orders measured) the arms of cases 2 and 7 share one `orr w1, wzr, #2` tail and the function has 46 instructions.
void DrAPGxType::setupBlend(int blend) {
  switch (blend) {
  case 11:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_7);
    break;
  case 9:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_4, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 8:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 7:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 6:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 5:
  case 10:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 4:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_4, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 3:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 2:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 1:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  default:
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  }
}

void DrAPGxType::getMainScreenSize(int &width, int &height) {
  width = grlib::CGLibState::getMainRenderTarget()->unknownbc;
  height = grlib::CGLibState::getMainRenderTarget()->unknownc0;
}

} // namespace ml
