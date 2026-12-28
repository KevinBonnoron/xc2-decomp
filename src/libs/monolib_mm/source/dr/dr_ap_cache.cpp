#include "dr/dr_ap_cache.h"
#include "mtl/mem_release.h"

#include "dr/dr_man.h"
#include "dr/dr_res_fetch.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_sampler.h"
#include "grlib/cglib_texture_buffer.h"
#include "mm_math/mm_col4.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrAPCache *DrAPCache::s_pIns;

// Inferred role: clamp modes of the sampler table; original name unknown (read-only data 0x7100f66fb0 holds the words 0, 1, 2, 6 and has no symbol:
// file-local data of this unit).
static const GrlTexClamp unknown004[] = {GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_1, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_6};

DrAPCache::DrAPCache() {
  s_pIns = this;
  unknown30 = nullptr;
  createSampler();
  begin();
}

void DrAPCache::createSampler() {
  unknown30 = new (DrMan::getIns()->unknown0c) grlib::CGLibSampler[78];
  // The first 64 samplers are indexed as getSamplerID reads them: mip map on * 32 + filter * 16 + clamp u * 4 + clamp v;
  // the clamp modes come from the table of the game (0x7100f66fb0). The samplers 0x41 to 0x4d are the fixed ones of
  // begin3DTextureSampling to beginBorderDepthMinusMax. The border colors of 0x4c and 0x4d are +8161.0f and -8161.0f
  // in x (game constants 0x45ff0800 and 0xc5ff0800, built at 0x71008a36c8 and 0x71008a36f8).
  int index = 0;
  for (int mipMapOn = 0; mipMapOn < 2; mipMapOn++) {
    for (int filter = 0; filter < 2; filter++) {
      for (int u = 0; u < 4; u++) {
        for (int v = 0; v < 4; v++) {
          grlib::CGLibSampler &sampler = unknown30[index++];
          if (filter == 0) {
            sampler.initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
            if (mipMapOn == 1) {
              sampler.setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_0, GRL_TEX_MIN_FILTER_UNKNOWN_2, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
            } else {
              sampler.setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_0, GRL_TEX_MIN_FILTER_UNKNOWN_0, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
            }
          } else {
            sampler.initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
            if (mipMapOn == 1) {
              sampler.setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, GRL_TEX_MIN_FILTER_UNKNOWN_5, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
            } else {
              sampler.setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, GRL_TEX_MIN_FILTER_UNKNOWN_1, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
            }
          }
          sampler.setClamp(unknown004[u], unknown004[v], GRL_TEX_CLAMP_UNKNOWN_2);
        }
      }
    }
  }
  // Ruling 8: the fixed samplers are one straight run in the game (0x71008a34a0-0x71008a3708, no branch, `unknown30` reloaded for every call), and
  // the init + clamp pairs of 0x41 to 0x48 repeat each other. Measured: a file-local helper (sampler, filter, clamp) does not match (the inlined helper
  // keeps the sampler address in x20 instead of x0, first difference at 0x71008a34a4); a loop over 0x41 to 0x46 with a three-entry clamp table
  // (clamp, repeat, clamp) is unrolled and does match, but it needs a table nothing in the game shows, so the run stays written out (decision 42).
  unknown30[0x41].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x41].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x42].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown30[0x42].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x43].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x43].setClamp(GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0);
  unknown30[0x44].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown30[0x44].setClamp(GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0);
  unknown30[0x45].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x45].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x46].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown30[0x46].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x47].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x47].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x47].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, GRL_TEX_MIN_FILTER_UNKNOWN_5, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
  unknown30[0x48].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown30[0x48].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown30[0x48].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_0, GRL_TEX_MIN_FILTER_UNKNOWN_2, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
  unknown30[0x49].initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x49].setDepthCompare(static_cast<GrlTexCompare>(3));
  unknown30[0x49].setBorderType(GRL_TEX_BORDER_UNKNOWN_2);
  unknown30[0x4a].initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x4a].setBorderType(GRL_TEX_BORDER_UNKNOWN_2);
  unknown30[0x4b].initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x4b].setBorderType(GRL_TEX_BORDER_UNKNOWN_0);
  unknown30[0x4c].initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x4c].setBorderColor(mm::Col4(8161.0f, 0.0f, 0.0f, 0.0f));
  unknown30[0x4d].initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown30[0x4d].setBorderColor(mm::Col4(-8161.0f, 0.0f, 0.0f, 0.0f));
  for (int i = 0; i < 78; i++) {
    unknown30[i].updateData();
  }
}

void DrAPCache::begin() {
  unknown10 = DR_AP_CULL_TYPE_UNKNOWN_4;
  unknown08 = -1;
  unknown0c = -1;
  // The four depth stencil values are reset in the parameter order of setupDepthStencil (ref, stencil, depth write, depth
  // test), then the gbuff mask, then the depth compare. The game stores unknown1c = -1 and unknown20 = 0 together (stur
  // x8, [x0, #0x1c] at 1.0.0: 0x71008a3760) and keeps unknown24 and unknown28 as two words (stp w8, w8, [x0, #0x24] at
  // 0x71008a3764); stored one after the other, these two merge into one 64-bit store. 8 of the 720 orders of the six
  // stores match, all with unknown28 last and unknown1c or unknown20 between unknown24 and unknown28.
  unknown14 = -1;
  unknown18 = -1;
  unknown1c = -1;
  unknown24 = -1;
  unknown20 = 0;
  unknown28 = -1;
  unknown40 = 0;
  unknown42 = 0;
  unknown38 = 0;
  unknown3a = 0;
  m_filter = 0;
  m_mipMapOn = 0;
}

void DrAPCache::releaseSampler() { MTL_SAFE_DELETE_ARRAY(unknown30); }

u16 DrAPCache::getSamplerID() {
  if (unknown40 != 0) {
    return unknown40;
  }
  return unknown3a + unknown38 * 4 + m_filter * 16 + m_mipMapOn * 32;
}

void DrAPCache::depthBegin() {
  unknown1c = -1;
  unknown24 = -1;
  unknown14 = -1;
}

void DrAPCache::shadowBegin() {
  unknown1c = 1;
  unknown18 = -1;
  unknown24 = 2;
  unknown08 = 0;
  unknown10 = DR_AP_CULL_TYPE_UNKNOWN_2;
  unknown14 = -1;
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_1);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
}

void DrAPCache::beginZRender() {
  unknown24 = 2;
  unknown1c = 1;
  unknown18 = -1;
  unknown10 = DR_AP_CULL_TYPE_UNKNOWN_2;
  unknown14 = -1;
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_1);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorBufferOff();
}

void DrAPCache::endZRender() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPCache::beginThicknessRenderFirst() {
  unknown24 = 2;
  unknown18 = -1;
  unknown1c = 0;
  unknown10 = DR_AP_CULL_TYPE_UNKNOWN_2;
  unknown14 = -1;
  grlib::CGLibDepthCtl::setDepthControl(true, false, GRL_COMPARE_UNKNOWN_1);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorChannelMask(true, false, false, false);
  grlib::CGLibColorCtl::setBlendControl(
      GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_4, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
}

void DrAPCache::endThicknessRenderFirst() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPCache::beginThicknessRenderSecond() {
  unknown24 = 2;
  unknown1c = 1;
  unknown18 = -1;
  unknown10 = DR_AP_CULL_TYPE_UNKNOWN_2;
  unknown14 = -1;
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_1);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorBufferOff();
}

void DrAPCache::endThicknessRenderSecond() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPCache::beginMdlZRender() {
  unknown24 = 2;
  unknown1c = 1;
  unknown14 = -1;
  unknown18 = -1;
  grlib::CGLibDepthCtl::setDepthControl(true, true, GRL_COMPARE_UNKNOWN_1);
  grlib::CGLibColorCtl::setColorBufferOff();
}

void DrAPCache::endMdlZRender() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrAPCache::setGBuffRender(u32 mask) {
  if (unknown20 == mask) {
    return;
  }
  unknown20 = mask;
  if (mask == 0x77777777) {
    grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true);
  } else if (mask == 0xffffffff) {
    grlib::CGLibColorCtl::setColorChannelMask(true, true, true, false);
  }
}

void DrAPCache::setMrtGBuffRender(u32 mask, u32 layout) {
  if (unknown20 == mask) {
    return;
  }
  u64 first = layout & 1;
  u64 second = first + ((layout >> 1) & 1);
  unknown20 = mask;
  u8 channels[3] = {0, 0, 0};
  if (mask & 1) {
    channels[0] |= 7;
  }
  if (mask & 2) {
    channels[second] |= 3;
  }
  if (mask & 4) {
    channels[first] |= 2;
  }
  if (mask & 8) {
    channels[first] |= 1;
  }
  if (mask & 0x10) {
    channels[first] |= 8;
  }
  if (mask & 0x20) {
    channels[first] |= 4;
  }
  if (mask & 0x40) {
    channels[second] |= 4;
  }
  for (int i = 0; i < 3; i++) {
    if (channels[i] != 0) {
      grlib::CGLibColorCtl::setColorChannelMask(static_cast<grlib::GrlMrtType>(i), channels[i] & 1, (channels[i] >> 1) & 1, (channels[i] >> 2) & 1, (channels[i] >> 3) & 1);
    }
  }
}

void DrAPCache::endGBuffRender() { grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true); }

void DrAPCache::setRefractionRender() { grlib::CGLibColorCtl::setColorChannelMask(false, false, false, false); }

void DrAPCache::endRefractionRender() { grlib::CGLibColorCtl::setColorChannelMask(true, true, true, true); }

void DrAPCache::setupCulling(DrApCullType cullType) {
  if (unknown10 == cullType) {
    return;
  }
  unknown10 = cullType;
  switch (cullType) {
  case DR_AP_CULL_TYPE_UNKNOWN_0:
    grlib::CGLibPolygon::setCullingBack();
    break;
  case DR_AP_CULL_TYPE_UNKNOWN_1:
    grlib::CGLibPolygon::setCullingFront();
    break;
  case DR_AP_CULL_TYPE_UNKNOWN_2:
    grlib::CGLibPolygon::setCullingOff();
    break;
  default:
    grlib::CGLibPolygon::setCullingDispOff();
    break;
  }
}

// Inferred role: depth write flag of DrAPCache::setupDepthStencil indexed by its depthWrite argument; original name unknown.
static const u8 unknown001[] = {0, 1};

void DrAPCache::setupDepthStencil(int ref, int stencil, int depthWrite, int depthTest) {
  if (unknown14 == ref && unknown18 == stencil && unknown1c == depthWrite && unknown24 == depthTest) {
    return;
  }
  unknown14 = ref;
  unknown18 = stencil;
  unknown1c = depthWrite;
  unknown24 = depthTest;
  bool isTest = true;
  GrlCompare compare = GRL_COMPARE_UNKNOWN_1;
  if (depthTest == 0) {
    isTest = false;
  } else if (depthTest == 1) {
    compare = GRL_COMPARE_UNKNOWN_3;
  } else if (depthTest == 3) {
    compare = GRL_COMPARE_UNKNOWN_2;
  }
  bool isStencil = false;
  GrlCompare stencilCompare = GRL_COMPARE_UNKNOWN_7;
  u32 writeMask = 0xff;
  u32 mask = 0xff;
  GrlStencil fail = GRL_STENCIL_UNKNOWN_3;
  switch (stencil) {
  case 0:
    break;
  default:
    isStencil = true;
    if (stencil == 7) {
      writeMask = ref | 4;
      mask = 4;
    }
    break;
  case 2:
    isStencil = true;
    stencilCompare = GRL_COMPARE_UNKNOWN_2;
    fail = GRL_STENCIL_UNKNOWN_1;
    writeMask = ref;
    mask = ref;
    break;
  case 3:
    ref = 0;
    isStencil = true;
    break;
  case 4:
    isStencil = true;
    stencilCompare = GRL_COMPARE_UNKNOWN_5;
    writeMask = ref;
    mask = ref;
    break;
  case 5:
    isStencil = true;
    stencilCompare = GRL_COMPARE_UNKNOWN_2;
    fail = GRL_STENCIL_UNKNOWN_1;
    writeMask = ref | 0x20;
    mask = ref | 0x20;
    break;
  case 6:
    isStencil = true;
    stencilCompare = GRL_COMPARE_UNKNOWN_2;
    writeMask = ref;
    mask = 4;
    break;
  }
  grlib::CGLibDepthCtl::setDepthStencilControl(isTest, unknown001[depthWrite], compare, isStencil, stencilCompare, ref, mask, writeMask, fail, GRL_STENCIL_UNKNOWN_1, GRL_STENCIL_UNKNOWN_1);
}

void DrAPCache::setupAlphaBlend(int blend) {
  if (blend == 0) {
    if (unknown08 != 0) {
      grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
      unknown08 = 0;
    }
  } else if (unknown08 != blend) {
    switch (blend) {
    case 1:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 2:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 3:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 4:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 5:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 6:
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    case 7:
      grlib::CGLibColorCtl::setMrtBlend(1, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    }
    unknown08 = blend;
  }
  unknown0c = -1;
}

void DrAPCache::setupMrtAlphaBlend(int blend) {
  if (unknown0c != blend) {
    switch (blend) {
    case 1:
      grlib::CGLibColorCtl::setMrtBlend(7, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    case 2:
      grlib::CGLibColorCtl::setMrtBlend(7, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    case 3:
      grlib::CGLibColorCtl::setMrtBlend(7, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    case 4:
      grlib::CGLibColorCtl::setMrtBlend(7, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    case 5:
      grlib::CGLibColorCtl::setMrtBlend(7, GRL_LOGIC_TYPE_UNKNOWN_3);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
      break;
    default:
      grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
      break;
    }
    unknown0c = blend;
  }
  unknown08 = -1;
}

void DrAPCache::setupMrtAlphaBlend(int blend, int mrt) {
  switch (blend) {
  case 1:
    grlib::CGLibColorCtl::setMrtBlend(1 << mrt, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlendControl(static_cast<grlib::GrlMrtType>(mrt), GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1);
    break;
  case 2:
    grlib::CGLibColorCtl::setMrtBlend(1 << mrt, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlendControl(static_cast<grlib::GrlMrtType>(mrt), GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
    break;
  case 3:
    grlib::CGLibColorCtl::setMrtBlend(1 << mrt, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlendControl(static_cast<grlib::GrlMrtType>(mrt), GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_COMBINE_UNKNOWN_1);
    break;
  case 4:
    grlib::CGLibColorCtl::setMrtBlend(1 << mrt, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlendControl(static_cast<grlib::GrlMrtType>(mrt), GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1);
    break;
  case 5:
    grlib::CGLibColorCtl::setMrtBlend(1 << mrt, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlendControl(static_cast<grlib::GrlMrtType>(mrt), GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
    break;
  default:
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  }
  unknown08 = -1;
  unknown0c = -1;
}

void DrAPCache::beginTexSampling(int clamp, int filter) {
  unknown40 = 0;
  unknown42 = 0;
  unknown38 = clamp;
  unknown3a = clamp;
  m_filter = filter;
  m_mipMapOn = 0;
}

void DrAPCache::begin3DTextureSampling() {
  unknown40 = 0x41;
  unknown42 = 1;
}

void DrAPCache::begin3DTexturePointSampling() {
  unknown40 = 0x42;
  unknown42 = 1;
}

void DrAPCache::begin3DTextureWarpSampling() {
  unknown40 = 0x43;
  unknown42 = 1;
}

void DrAPCache::begin3DTextureWarpPointSampling() {
  unknown40 = 0x44;
  unknown42 = 1;
}

void DrAPCache::beginCubeTextureSampling(bool isArray) {
  unknown40 = isArray ? 0x47 : 0x45;
  unknown42 = 2;
}

void DrAPCache::beginCubeTexturePointSampling(bool isArray) {
  unknown40 = isArray ? 0x48 : 0x46;
  unknown42 = 2;
}

void DrAPCache::beginDepthCompare() {
  unknown40 = 0x49;
  unknown42 = 0;
}

void DrAPCache::beginBorderWhite() {
  unknown40 = 0x4a;
  unknown42 = 0;
}

void DrAPCache::beginBorderBlack() {
  unknown40 = 0x4b;
  unknown42 = 0;
}

void DrAPCache::beginBorderDepthMax() {
  unknown40 = 0x4c;
  unknown42 = 0;
}

void DrAPCache::beginBorderDepthMinusMax() {
  unknown40 = 0x4d;
  unknown42 = 0;
}

void DrAPCache::texSampClamping(int clampU, int clampV) {
  unknown38 = static_cast<u8>(clampU);
  unknown3a = static_cast<u8>(clampV);
}

void DrAPCache::setMipMapOn(const grlib::CGLibTextureBuffer &texture) { m_mipMapOn = texture.getMipmap() != 0; }

void DrAPCache::setupShader(grlib::CGLibDecShader *shader, DrResFetch *fetch) { grlib::CGLibCtlShader::setShader(*shader, *fetch); }

void DrAPCache::setupShader(grlib::CGLibDecShdExtTbl *shader, DrResFetch *fetch) { grlib::CGLibCtlShader::setShader(*shader, *fetch); }

void DrAPCache::setTexture(const grlib::CGLibTextureBuffer &texture, u32 location) { grlib::CGLibCtlTexture::setTexture(texture, unknown30[getSamplerID()], location); }

void DrAPCache::setTexture(const grlib::CGLibTextureBuffer &texture, const grlib::CGLibSampler &sampler, u32 location) { grlib::CGLibCtlTexture::setTexture(texture, sampler, location); }

} // namespace ml
