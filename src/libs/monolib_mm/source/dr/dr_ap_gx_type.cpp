#include "dr/dr_ap_gx_type.h"

#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_state.h"

namespace ml {

// Inferred role: stencil operations; original name unknown.
static const GrlStencil unknown002[] = {
    GRL_STENCIL_KEEP,
    GRL_STENCIL_ZERO,
    GRL_STENCIL_REPLACE,
    GRL_STENCIL_INCR,
    GRL_STENCIL_DECR,
    GRL_STENCIL_INVERT,
    GRL_STENCIL_INCR_WRAP,
    GRL_STENCIL_DECR_WRAP,
};

// Inferred role: compare functions; original name unknown.
static const GrlCompare unknown003[] = {
    GRL_COMPARE_NEVER,
    GRL_COMPARE_LESS,
    GRL_COMPARE_EQUAL,
    GRL_COMPARE_LEQUAL,
    GRL_COMPARE_GREATER,
    GRL_COMPARE_NOTEQUAL,
    GRL_COMPARE_GEQUAL,
    GRL_COMPARE_ALWAYS,
};

void DrAPGxType::setupScreenQuads(bool isBlend) {
  if (isBlend) {
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  } else {
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  }
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupScreenQuadsWithAlpha() {
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupAlphaAddMaterial() {
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::setupBloomAddMaterial(GrlBlendFunc source, GrlBlendFunc destination) {
  grlib::CGLibColorCtl::setBlendControl(source, destination, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  grlib::CGLibDepthCtl::setDepthControl(false, false, GRL_COMPARE_ALWAYS);
  grlib::CGLibPolygon::setCullingOff();
}

void DrAPGxType::beginOccQuery() {
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibDepthCtl::setDepthControl(true, false, GRL_COMPARE_LEQUAL);
}

void DrAPGxType::endOccQuery() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPGxType::beginMaxBlend() {
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_MAX, GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_MAX, GRL_LOGIC_TYPE_COPY);
}

void DrAPGxType::endMaxBlend() { grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY); }

void DrAPGxType::beginShadow() { grlib::CGLibColorCtl::setColorBufferOff(); }

void DrAPGxType::endShadow() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPGxType::beginSimpleShadow() { grlib::CGLibColorCtl::setColorChannelMask(false, true, false, false); }

void DrAPGxType::endSimpleShadow() { grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true); }

void DrAPGxType::shadowCacheSetup() {
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_ALWAYS);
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

void DrAPGxType::setupStencilPrePassReset() { grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_LESS); }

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
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_COLOR, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_OR);
    break;
  case 9:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE_MINUS_SRC_COLOR, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 8:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_COLOR, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 7:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 6:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 5:
  case 10:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_ZERO, GRL_BLEND_FUNC_SRC_COLOR, GRL_BLEND_COMBINE_ADD, GRL_BLEND_FUNC_ZERO, GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 4:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_COLOR, GRL_BLEND_FUNC_ONE_MINUS_SRC_COLOR, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 3:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE_MINUS_DST_COLOR, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 2:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  case 1:
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_SRC_ALPHA, GRL_BLEND_FUNC_ONE_MINUS_SRC_ALPHA, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
    break;
  default:
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
    break;
  }
}

void DrAPGxType::getMainScreenSize(int &width, int &height) {
  width = grlib::CGLibState::getMainRenderTarget()->unknownbc;
  height = grlib::CGLibState::getMainRenderTarget()->unknownc0;
}

} // namespace ml
