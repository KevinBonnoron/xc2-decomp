#include <math.h>
#include <string.h>

#include "cloud/cloud_man.h"
#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_draw_work_info.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_pixl_deferred.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_occ_query.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj.h"
#include "dr/dr_pixl_post_obj_cube_map_ibl.h"
#include "dr/dr_pixl_post_obj_motion_blur.h"
#include "dr/dr_pixl_post_obj_motion_blur2.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_cube_map_array_mip_map.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_man.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_state.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/cglib_uniform_array.h"
#include "ml/cache_draw.h"
#include "ml/dev_graph.h"
#include "ml/dev_mouse.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

static const s32 unknown003[] = {0, 1, 2, 3, 4, 8, 5, 6, 7, 15, 18}; // Inferred role: pixel objects of the geometry buffers; original name unknown.

// Inferred role: debug shader index of each deferred debug render type (1.0.0: 0x7100f83fa4, read by debugDeferredRender); original name unknown.
static const bool unknown102[26] = {true, true, true, true, true, true, false, false, false, false, true, true, true, true, true, true, true, false, false, true, false, true, true, true, true, true};
static const u8 unknown100[26] = {0, 0, 0, 0, 0, 0, 1, 16, 2, 19, 0, 0, 0, 0, 0, 0, 0, 21, 21, 0, 2, 0, 0, 0, 0, 0};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: debugDeferredRender (0x7100848100, the refraction map texture of entry 14). Forms tried without it: the member read inline in the array initialiser (500 instructions, first
// difference at 0x7100848298 `ldr x9, [x8, #288]`) and a local before the array (499 instructions, 17 differing lines).
static DrPixlRenderTarget *getRefractionMap(DrPixlPostMan *postMan) { return postMan->unknownd0; }

static bool isDblPixlObj(int type) { return (0x27200ULL >> type) & 1; }

// Inferred role: the instance, stored by the constructor (1.0.0: 0x710083bf74, read by get); no game symbol, original name unknown.
static DrPixlMan *unknown202;

DrPixlMan *DrPixlMan::get() { return unknown202; }

DrPixlMan::DrPixlMan(DrMan *drMan) {
  unknown00 = 1.0f;
  m_drMan = drMan;
  m_drPixlShadowCacheMan = nullptr;
  m_drPixlOccQuery = nullptr;
  unknown838 = nullptr;
  unknown830 = nullptr;
  unknown840 = true;
  unknown850 = nullptr;
  m_drPixlShadowObj = nullptr;
  unknown860 = 0;
  unknown202 = this;
  for (int i = 0; i < 4; i++) {
    unknown808[i] = nullptr;
  }
  unknown828[0] = 1;
  unknown828[1] = 1;
  unknown828[2] = 1;
  unknown828[3] = 1;
  memset(unknown10, 0, sizeof(unknown10));
  unknown7f0 = unknown10;
  unknown10[0].unknown18c = 1.0f;
  unknown10[0].unknown190 = 0.0f;
  createColorBuffer();
  unknown858 = 0;
  unknown85c = 0;
}

void DrPixlMan::captureMainFrameBuffer(grlib::CGLibTextureBuffer *buffer, u32 width, u32 height) {
  if (buffer->getWidth() != width || buffer->getHeight() != height || !buffer->isInitialized()) {
    grlib::CGLibTexture::createTextureBuff(*buffer, width, height, GRL_SURFACE_FORMAT_UNKNOWN_37);
  }
  grlib::CGLibRenderTarget renderTarget;
  renderTarget.setTextureInfo(*buffer);
  renderTarget.setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getSelectShdObj(1);
  grlib::CGLibRenderTarget *mainTarget = grlib::CGLibState::getMainRenderTarget();
  shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 1);
  shader->setDeclarationIdx(shader->getDeclarationOfs("MRT_NUM"), 1);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 offset = uniform.unknown001("gScal");
  int location = shader->unknown001()->getTextureLocation("s0");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  f32 mainHeight = static_cast<f32>(mainTarget->unknownc0);
  f32 mainWidth = static_cast<f32>(mainTarget->unknownbc);
  f32 scale[4];
  unknown950(scale, mainWidth, mainHeight);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*mainTarget->unknown70, location);
  uniform.setF32SetVec4(offset, scale);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  grlib::CGLibState::setMainFrameBuffer();
}

void DrPixlMan::setupGodRay() {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_bloomOn && (unknown7f0->m_drPixlPostMan->unknownf8 & DrPixlPostMan::FLAG_UNKNOWN_16)) {
    unknown7f0->unknown00[7][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
}

void DrPixlMan::lastTexRender() {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->unknown001();
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 offset = uniform.unknown001("gScal");
  int location = shader->unknown001()->getTextureLocation("s0");
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  f32 scale[4];
  if (!postParm->m_reduction) {
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    apCache->beginTexSampling(2, 0);
  } else {
    f32 height = static_cast<f32>(unknown7f0->unknown138->unknownc0);
    f32 width = static_cast<f32>(unknown7f0->unknown138->unknownbc);
    unknown950(scale, width, height);
    apCache->beginTexSampling(2, 1);
  }
  apCache->setTexture(*unknown7f0->unknown138->unknown70, location);
  uniform.setF32SetVec4(offset, scale);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

void DrPixlMan::toneMapRender(bool isDepth) {
  DrMan *man = m_drMan;
  DrShdDataList *shdList = man->m_drShdMan->m_drShdDataList;
  DrPixlRenderTarget *downDepth = unknown7f0->m_drPixlPostMan->getDownDepth();
  DrCalcViewWork *viewWork = man->m_drCalcMan->m_drCalcViewWork;
  DrPixlPostParm *postParm = man->unknown120[man->unknown1c98];
  DrAPCache *apCache = man->m_drAPCache;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataObj *shader = shdList->getPostShdObj(2);
  bool isDepthTest = downDepth != nullptr && isDepth;
  if (isDepthTest) {
    DrAPGxType::setupDepthContl(true, true, 7);
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 2);
  } else {
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 1);
  }
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 tone[4];
  tone[0] = unknown7f0->unknown188;
  tone[1] = viewWork->unknown180.rows[2][2];
  tone[2] = viewWork->unknown180.rows[3][2];
  tone[3] = 0.0f;
  uniform.setF32SetVec4(0, tone);
  f32 scale[4];
  if (!postParm->m_reduction || !isDepth) {
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    apCache->beginTexSampling(2, 0);
  } else {
    f32 height = static_cast<f32>(unknown7f0->unknown138->unknownc0);
    f32 width = static_cast<f32>(unknown7f0->unknown138->unknownbc);
    unknown950(scale, width, height);
    apCache->beginTexSampling(2, 1);
  }
  apCache->setTexture(*unknown7f0->unknown138->unknown70, location);
  uniform.setF32SetVec4(0x10, scale);
  if (isDepthTest) {
    f32 depthHeight = static_cast<f32>(downDepth->unknownc0);
    f32 depthWidth = static_cast<f32>(downDepth->unknownbc);
    unknown950(tone, depthWidth, depthHeight);
    uniform.setF32SetVec4(0x20, tone);
    int depthLocation = shader->unknown001()->getTextureLocation("dep");
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*downDepth->unknown70, depthLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
    DrAPGxType::setupDepthContl(false, false, 7);
  } else {
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
  }
}

void DrPixlMan::gammaRender(bool isDepth) {
  DrMan *man = m_drMan;
  DrShdDataList *shdList = man->m_drShdMan->m_drShdDataList;
  DrPixlRenderTarget *downDepth = unknown7f0->m_drPixlPostMan->getDownDepth();
  DrCalcViewWork *viewWork = man->m_drCalcMan->m_drCalcViewWork;
  DrPixlPostParm *postParm = man->unknown120[man->unknown1c98];
  DrAPCache *apCache = man->m_drAPCache;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataObj *shader = shdList->getSelectShdObj(5);
  bool isDepthTest = downDepth != nullptr && isDepth;
  if (isDepthTest) {
    DrAPGxType::setupDepthContl(true, true, 7);
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 2);
  } else {
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 1);
  }
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  f32 tone[4];
  tone[0] = unknown7f0->unknown188;
  tone[1] = viewWork->unknown180.rows[2][2];
  tone[2] = viewWork->unknown180.rows[3][2];
  tone[3] = 0.0f;
  uniform.setF32SetVec4(0, tone);
  f32 scale[4];
  if (!postParm->m_reduction || !isDepth) {
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    apCache->beginTexSampling(2, 0);
  } else {
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    apCache->beginTexSampling(2, 1);
  }
  int location = shader->unknown001()->getTextureLocation("s0");
  apCache->setTexture(*unknown7f0->unknown138->unknown70, location);
  uniform.setF32SetVec4(0x10, scale);
  if (isDepthTest) {
    int depthLocation = shader->unknown001()->getTextureLocation("dep");
    f32 depthHeight = static_cast<f32>(downDepth->unknownc0);
    f32 depthWidth = static_cast<f32>(downDepth->unknownbc);
    unknown950(tone, depthWidth, depthHeight);
    uniform.setF32SetVec4(0x20, tone);
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*downDepth->unknown70, depthLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
    DrAPGxType::setupDepthContl(false, false, 7);
  } else {
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
  }
}

void DrPixlMan::offScreenAlphaRender() {
  DrAPGxType::setupScreenQuads(false);
  unknown7f0->unknown1d0->setRenderTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
  DrAPGxType::setupStencilTest(false, false, 7, false, 0, 0, 7, 0, 0, 0);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x13);
  shdList->unknown002(shader);
  int location0 = shader->unknown001()->getTextureLocation("s0");
  int location1 = shader->unknown001()->getTextureLocation("s1");
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  f32 tone[4];
  tone[0] = unknown7f0->unknown188;
  tone[1] = 0.0f;
  tone[2] = 0.0f;
  tone[3] = 0.0f;
  uniform.setF32SetVec4(0, tone);
  uniform.updateData();
  uniform.setUniformBlock();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown7f0->unknown138->unknown70, location0);
  apCache->setTexture(*unknown7f0->unknown1d0->unknown70, location1);
  shdList->renderQuads();
  DrAPGxType::setupAlphaChanel(false);
}

void DrPixlMan::delViewInfo(int index) {
  unknown7f0 = &unknown10[index];
  unknown10[index].unknown1d8 = 0;
  for (int i = 0; i < 19; i++) {
    for (int j = 0; j < 2; j++) {
      MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown00[i][j]);
    }
  }
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->m_backFaceDepthTexture);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown150);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown158);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown160);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown168);
  for (int j = 0; j < 2; j++) {
    MTL_SAFE_DELETE(unknown7f0->unknown1a0[j]);
  }
  MTL_SAFE_DELETE(unknown7f0->unknown1b0);
  MTL_SAFE_DELETE(unknown7f0->unknown1b8);
  MTL_SAFE_DELETE(unknown7f0->unknown1c0);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1e0);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1e8);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderArrayCubeMap, unknown7f0->unknown1f0);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1d0);
  MTL_SAFE_DELETE(unknown7f0->m_drPixlDeferred);
  MTL_SAFE_DELETE(unknown7f0->m_drPixlShadowMan);
  MTL_SAFE_DELETE(unknown7f0->m_drPixlPostMan);
  memset(unknown7f0, 0, sizeof(wkPixlManRes));
  unknown7f0 = unknown10;
}

void DrPixlMan::lastUpdate() { m_drPixlOccQuery->update(); }

void DrPixlMan::lastRender() {
  unknown7f0->m_drPixlPostMan->render();
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (!postParm->unknown1025) {
    if (postParm->unknown1028) {
      m_drPixlShadowCacheMan->debugShadowCacheRender();
    }
  } else {
    unknown7f0->m_drPixlShadowMan->shadowRender();
  }
  postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown1027) {
    unknown7f0->m_drPixlDeferred->debugRender();
    postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  }
  if (postParm->m_dispReduction) {
    debugReductionRender();
  }
}

void DrPixlMan::debugIlluminanceRender() {
  DrMan *man = m_drMan;
  DrShdDataList *shdList = man->m_drShdMan->m_drShdDataList;
  DrPixlPostParm *postParm = man->unknown120[man->unknown1c98];
  DrAPCache *apCache = man->m_drAPCache;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataObj *shader = shdList->getDebugShdObj(0xe);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  f32 scale[4];
  scale[0] = 1.0f / postParm->unknown484;
  scale[1] = 0.0f;
  scale[2] = 0.0f;
  scale[3] = 0.0f;
  uniform.setF32SetVec4(0, scale);
  uniform.updateData();
  uniform.setUniformBlock();
  int location = shader->unknown001()->getTextureLocation("s0");
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown7f0->unknown138->unknown70, location);
  shdList->renderQuads();
}

void DrPixlMan::debugRender(int type, int x, int y, int width, int height, bool isAlpha) { debugRender(*getPixlObj(type)->unknown70, x, y, width, height, isAlpha, false, 1.0f, true); }

void DrPixlMan::endDeferredRenderTarget() { unknown7f0->unknown00[5][0]->setColorInvalidate(); }

void DrPixlMan::endSkyRenderTarget() {
  unknown7f0->unknown00[3][0]->setColorInvalidate();
  grlib::CGLibColorCtl::setColorChannelMask(grlib::GRL_MRT_TYPE_UNKNOWN_1, 1, 1, 1, 1);
}

void DrPixlMan::setMainViewPort() {
  grlib::LibMainStateViewPort viewPort(0.0f, 0.0f, static_cast<f32>(m_drMan->unknown5b8->unknown18), static_cast<f32>(m_drMan->unknown5b8->unknown1c), 0.0f, 1.0f);
  grlib::CGLibState::setViewport(viewPort);
}

void DrPixlMan::renderBegin(int loop) {
  DevGraph *devGraph = mm::mtl::PtrSingleton<DevGraph>::sys();
  unknown7f0->m_drPixlPostMan->renderBegin();
  mm::Col4 color = devGraph->unknown318;
  color.r = powf(color.r, unknown00);
  color.g = powf(color.g, unknown00);
  color.b = powf(color.b, unknown00);
  if (unknown7f0->unknown1d0 != nullptr && !(unknown7f0->unknown1d8 & unknown001_4)) {
    const mm::Col4 *clearColor = m_drMan->unknown5b8->unknown00;
    if (clearColor != nullptr) {
      color = *clearColor;
    }
    unknown7f0->unknown1d0->clearTexture(color, static_cast<GrlClaerMask>(0xf));
  }
  unknown7f0->unknown00[4][0]->clearTexture(mm::Col4(1.0f, 1.0f, 1.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[0][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[2][0]->clearTexture(mm::Col4(0.5f, 0.5f, 1.0f, 1.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[3][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 1.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[1][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[8][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[18][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->m_backFaceDepthTexture->clearTexture(mm::Col4(8160.125f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown150->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 1.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown158->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown160->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 1.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown168->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown1a0[DrMan::s_nDblIdx]->clearDepth(false);
  unknown7f0->unknown1b0->clearDepth(false);
  if (unknown840) {
    unknown830->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    unknown838->clearTexture(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f), static_cast<GrlClaerMask>(0xf));
    unknown840 = false;
  }
  unknown858 = 0;
  unknown7f0->unknown138 = unknown7f0->unknown140 = unknown7f0->unknown00[5][0];
}

void DrPixlMan::resetRenderTarget() { unknown858 = 0; }

void DrPixlMan::endGBuffTexture() {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_toneMapOn) {
    unknown7f0->unknown00[6][0]->setColorInvalidate();
  }
}

void DrPixlMan::setMainRenderTarget() {
  if (unknown7f0->unknown1d0 == nullptr) {
    grlib::CGLibState::setMainFrameBuffer();
  } else {
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown1d0, grlib::GRL_MRT_TYPE_UNKNOWN_0);
    grlib::CGLibState::endRegisterRenderTarget();
  }
  setFinalViewPort();
}

void DrPixlMan::selectOpcaityBlmRenderTarget() {
  unknown858 = 6;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(5), grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(6), grlib::GRL_MRT_TYPE_UNKNOWN_1);
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(9), grlib::GRL_MRT_TYPE_UNKNOWN_2);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::selectOpcaityRenderTarget() {
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(5), grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

DrPixlRenderTarget *DrPixlMan::getPixlObj(int type) {
  if (isDblPixlObj(type)) {
    return unknown7f0->unknown00[type][DrMan::s_nDblIdx];
  }
  return unknown7f0->unknown00[type][0];
}

void DrPixlMan::setShadowObj(DrPixlShadowObj *shadowObj) {
  m_drPixlShadowObj = shadowObj;
  unknown850 = &shadowObj->m_cGLibDblUniformBlock;
}

void DrPixlMan::occRenderBegin(bool isFirst) {
  unknown858 = 0;
  if (isFirst) {
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
    grlib::CGLibState::endRegisterRenderTarget();
  } else {
    unknown7f0->unknown1b0->setRenderTarget();
  }
  DrPixlOccQuery *occQuery = m_drPixlOccQuery;
  occQuery->begin();
}

void DrPixlMan::setShadowDirRenderTarget(int index) { m_drPixlShadowCacheMan->m_SHCACHE_WORK_TBL[index].m_cGLibDepthTarget.setRenderTarget(); }

void DrPixlMan::setupShadowUnifrom(int index) { unknown850 = &m_drPixlShadowCacheMan->m_shadowDirUniform[index]; }

grlib::CGLibDepthTarget *DrPixlMan::getDepthObj() { return unknown7f0->unknown1a0[DrMan::s_nDblIdx]; }

grlib::CGLibTextureBuffer *DrPixlMan::getDammyWhiteTexObj() { return unknown838->unknown70; }

DrPixlMan::~DrPixlMan() { releaseColorBuffer(); }

void DrPixlMan::releaseColorBuffer() {
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown830);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown838);
  unknown840 = true;
  for (int view = 0; view < 4; view++) {
    unknown7f0 = &unknown10[view];
    for (int i = 0; i < 19; i++) {
      for (int j = 0; j < 2; j++) {
        MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown00[i][j]);
      }
    }
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->m_backFaceDepthTexture);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown150);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown158);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown160);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown168);
    for (int j = 0; j < 2; j++) {
      MTL_SAFE_DELETE(unknown7f0->unknown1a0[j]);
    }
    MTL_SAFE_DELETE(unknown7f0->unknown1b0);
    MTL_SAFE_DELETE(unknown7f0->unknown1b8);
    MTL_SAFE_DELETE(unknown7f0->unknown1c0);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1d0);
    MTL_SAFE_DELETE(unknown7f0->m_drPixlDeferred);
    MTL_SAFE_DELETE(unknown7f0->m_drPixlShadowMan);
    MTL_SAFE_DELETE(unknown7f0->m_drPixlPostMan);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1e0);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1e8);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderArrayCubeMap, unknown7f0->unknown1f0);
  }
  memset(unknown10, 0, sizeof(unknown10));
  MTL_SAFE_DELETE(m_drPixlOccQuery);
  MTL_SAFE_DELETE(m_drPixlShadowCacheMan);
}

void DrPixlMan::resetLightBuffOnly() {}

void DrPixlMan::createShadowParmDisplayList(wkPixlManRes *res) { res->unknown1d8 &= ~unknown001_32; }

void DrPixlMan::setupCate(int cate) {
  unknown7f0 = &unknown10[cate];
  unknown860 = cate;
}

void DrPixlMan::updateShadowDisplayList() {
  if (unknown7f0->unknown1d8 & unknown001_32) {
    createShadowParmDisplayList(unknown7f0);
  }
}

DrPixlRenderTarget *DrPixlMan::getResponsiveAAMask() { return unknown7f0->unknown00[18][0]; }

grlib::CGLibTextureBuffer *DrPixlMan::getSunShadowMap() { return unknown10[0].m_drPixlDeferred->getShadowMapTexture(); }

void DrPixlMan::resetColorBuff(bool isMain) {
  // The game never sets the registers of the last two arguments (calcColorBuffer does not read them): the original expressions
  // cannot be checked.
  calcColorBuffer(unknown7f0, static_cast<f32>(m_drMan->unknown5b8->unknown18), static_cast<f32>(m_drMan->unknown5b8->unknown1c), 0.0f, 0.0f);
  unknown7f0->m_drPixlPostMan->resetColorBuff();
  unknown7f0->m_drPixlDeferred->resetColorBuff();
  if (m_drMan->unknown120[m_drMan->unknown1c98]->unknownfe4 != 2) {
    if (unknown7f0->unknown1d8 & unknown001_4) {
      if (isMain) {
        unknown7f0->unknown1d8 |= unknown001_16;
        if (unknown7f0->unknown1d0 == nullptr) {
          unknown7f0->unknown1d0 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
        }
      } else {
        unknown7f0->unknown1d8 &= ~unknown001_16;
        MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown7f0->unknown1d0);
      }
    }
    unknown7f0->unknown1d8 |= unknown001_32;
    if ((unknown7f0->unknown1d8 & unknown001_4) && unknown7f0->unknown1d0 != nullptr) {
      unknown7f0->unknown1d0->setTextureInfo(
          static_cast<f32>(m_drMan->unknown5b8->unknown20), static_cast<f32>(m_drMan->unknown5b8->unknown24), DrAPCache::TEXTYPE_RGBA_8, true, DrPixlMemMan::get()->unknown430);
    }
  }
}

void DrPixlMan::calcColorBuffer(wkPixlManRes *res, f32 width, f32 height, f32 unknown1, f32 unknown2) {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrPixlMemMan *memMan = DrPixlMemMan::get();
  if (postParm->unknownfe4 == 3) {
    for (int i = 0; i < 19; i++) {
      f32 scale = DrPixlFormat::getPixelScale(i);
      f32 scaledWidth = scale * width;
      f32 scaledHeight = scale * height;
      if (res->unknown00[i][0] != nullptr) {
        res->unknown00[i][0]->setTextureInfo(scaledWidth, scaledHeight, DrPixlFormat::s_MrtFormat[i], true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown000[i][0]);
      }
      if (res->unknown00[i][1] != nullptr) {
        res->unknown00[i][1]->setTextureInfo(scaledWidth, scaledHeight, DrPixlFormat::s_MrtFormat[i], true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown000[i][1]);
      }
    }
    res->unknown1a0[0]->setTextureInfo(width, height, DrPixlFormat::s_ZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0c0[0]);
    res->unknown1a0[1]->setTextureInfo(width, height, DrPixlFormat::s_ZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0c0[1]);
  } else {
    u32 index = DrMan::s_nDblIdx;
    for (int i = 0; i < 19; i++) {
      f32 scale = DrPixlFormat::getPixelScale(i);
      if (res->unknown00[i][index] != nullptr && isDblPixlObj(i)) {
        res->unknown00[i][index]->setTextureInfo(scale * width, scale * height, DrPixlFormat::s_MrtFormat[i], true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown000[i][index]);
      }
    }
    res->unknown1a0[index]->setTextureInfo(width, height, DrPixlFormat::s_ZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0c0[index]);
    if (postParm->unknownfe4 == 2) {
      return;
    }
    for (int i = 0; i < 19; i++) {
      f32 scale = DrPixlFormat::getPixelScale(i);
      if (res->unknown00[i][0] != nullptr && !isDblPixlObj(i)) {
        res->unknown00[i][0]->setTextureInfo(scale * width, scale * height, DrPixlFormat::s_MrtFormat[i], true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown000[i][0]);
      }
    }
  }
  if (res->m_backFaceDepthTexture != nullptr) {
    res->m_backFaceDepthTexture->setTextureInfo(width, height, DrPixlFormat::s_BackFaceDepth, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0bc);
  }
  // The reduced sizes are integers: the game truncates each size (fcvtzs at 0x710083d090 and 0x710083d098), scales it, truncates the
  // product again (0x710083d0ac and 0x710083d0cc) and converts it back to float (scvtf at 0x710083d0b8 and 0x710083d0e0) as the argument.
  int reducedWidth = static_cast<int>(width) * postParm->unknownfdc;
  int reducedHeight = static_cast<int>(height) * postParm->unknownfe0;
  res->unknown150->setTextureInfo(reducedWidth, reducedHeight, DrPixlFormat::s_SeparateCol, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0a8);
  res->unknown158->setTextureInfo(reducedWidth, reducedHeight, DrPixlFormat::s_MrtFormat[6], true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0ac);
  res->unknown160->setTextureInfo(reducedWidth, reducedHeight, DrPixlFormat::s_MrtFormat[3], true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0b0);
  res->unknown168->setTextureInfo(reducedWidth, reducedHeight, DrPixlFormat::s_ResponsiveAAMask, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0b4);
  res->unknown1b0->setTextureInfo(reducedWidth, reducedHeight, DrPixlFormat::s_ZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0c8);
  res->unknown1b8->setTextureInfo(width, height, DrPixlFormat::s_UnbranchZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0cc);
  res->unknown1c0->setTextureInfo(width * 0.25f, height * 0.25f, DrPixlFormat::s_UnbranchZBufferFormat, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0d0);
  f32 iblScale = m_drMan->isIBLHalfRes() ? 0.5f : 1.0f;
  res->unknown1e0->setTextureInfo(iblScale * width, iblScale * height, DrPixlFormat::s_LgtLinkGIBFadeList, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0d4);
  res->unknown1e8->setTextureInfo(iblScale * width, iblScale * height, DrPixlFormat::s_LgtLinkGIBIndexMask, true, (memMan->unknown010 + DrMan::getIns()->unknown1c98)->unknown0d8);
  res->unknown1c8 = width;
  res->unknown1cc = height;
}

void DrPixlMan::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  wkPixlManRes *res = unknown7f0;
  if (postParm->unknownfe4 == 3) {
    for (int i = 0; i < 19; i++) {
      if (res->unknown00[i][0] != nullptr) {
        res->unknown00[i][0]->releaseTexture();
      }
    }
    res->unknown1a0[0]->release();
    for (int i = 0; i < 19; i++) {
      if (res->unknown00[i][1] != nullptr) {
        res->unknown00[i][1]->releaseTexture();
      }
    }
    res->unknown1a0[1]->release();
  } else {
    u32 index = DrMan::s_nDblIdx;
    for (int i = 0; i < 19; i++) {
      if (res->unknown00[i][index] != nullptr && isDblPixlObj(i)) {
        res->unknown00[i][index]->releaseTexture();
      }
    }
    res->unknown1a0[index]->release();
    if (postParm->unknownfe4 != 2) {
      for (int i = 0; i < 19; i++) {
        if (res->unknown00[i][0] != nullptr && !isDblPixlObj(i)) {
          res->unknown00[i][0]->releaseTexture();
        }
      }
    }
  }
  res->m_drPixlPostMan->releaseColorBuff();
  res->m_drPixlDeferred->releaseColorBuff();
  if (postParm->unknownfe4 == 2) {
    return;
  }
  res->m_backFaceDepthTexture->releaseTexture();
  res->unknown150->releaseTexture();
  res->unknown158->releaseTexture();
  res->unknown160->releaseTexture();
  res->unknown168->releaseTexture();
  res->unknown1b0->release();
  res->unknown1b8->release();
  res->unknown1c0->release();
  res->unknown1e0->releaseTexture();
  res->unknown1e8->releaseTexture();
}

// 0x710083df60, 53 instructions. The blend reads `unknownc0[0]` again instead of `tone`: only that gives the operand order of the `fmul`
// here and where DrPixlPostObjToneMap::updateByCompute and updateByRenderTarget inline the function.
void DrPixlMan::setToneStr(f32 toneStr, f32 unknown1, f32 unknown2) {
  unknown7f0->unknown188 = toneStr;
  unknown7f0->unknown18c = unknown1;
  unknown7f0->unknown190 = unknown2;
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 tone = parm->unknownc0[0];
  f32 ratio = parm->unknownf5c;
  if (ratio < 1.0f) {
    f32 strength = unknown7f0->unknown188;
    f32 low = parm->unknownf60;
    f32 high = parm->unknownf64;
    f32 minimum = low > high ? high : low;
    tone = parm->unknownc0[0] * (1.0f - ratio) / strength + parm->unknownc0[0] * ratio;
    tone = mm::clamp(tone, minimum, high);
  }
  unknown7f0->unknown19c = tone;
}

// Inferred role: skips the second slot of a single-buffer pixel object; original name unknown.
static inline bool unknown940(u32 slot) { return (slot & 1) && ((0x58dffULL >> (slot / 2)) & 1); }

void DrPixlMan::createColorBuffer() {
  m_drMan->unknown120[m_drMan->unknown1c98]->restartReduction(3);
  unknown7f0->unknown1d8 = unknown001_4;
  for (int i = 0; i < 19; i++) {
    for (int j = 0; j < 2; j++) {
      unknown7f0->unknown00[i][j] = !unknown940(i * 2 + j) ? new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan) : nullptr;
    }
  }
  unknown7f0->m_backFaceDepthTexture = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown150 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown158 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown160 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown168 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (int i = 0; i < 2; i++) {
    unknown7f0->unknown1a0[i] = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  }
  unknown7f0->unknown1b0 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown7f0->unknown1b8 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown7f0->unknown1c0 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown7f0->unknown1e0 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown1e8 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown7f0->unknown1f0 = new (m_drMan->unknown0c) DrPixlRenderCubeMapArrayMipMap(m_drMan);
  static_cast<DrPixlRenderCubeMapArrayMipMap *>(unknown7f0->unknown1f0)
      ->setTextureInfo(64.0f, 64.0f, 0x20, DrPixlFormat::s_LgtLinkPremTextureArray, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0dc);
  calcColorBuffer(unknown7f0, m_drMan->unknown5b8->unknown18, m_drMan->unknown5b8->unknown1c, 0.0f, 0.0f);
  unknown7f0->unknown1d8 |= unknown001_32;
  unknown7f0->unknown130 = unknown7f0->unknown00[1][0];
  unknown7f0->unknown1c8 = m_drMan->unknown5b8->unknown18;
  unknown7f0->unknown1cc = m_drMan->unknown5b8->unknown1c;
  unknown7f0->unknown1d0 = nullptr;
  m_drPixlOccQuery = new (m_drMan->unknown0c) DrPixlOccQuery(m_drMan, this);
  unknown7f0->m_drPixlShadowMan = new (m_drMan->unknown0c) DrPixlShadowMan(m_drMan, this);
  m_drPixlShadowCacheMan = new (m_drMan->unknown0c) DrPixlShadowCacheMan(this);
  unknown7f0->m_drPixlPostMan = new (m_drMan->unknown0c) DrPixlPostMan(m_drMan, this, 0);
  unknown7f0->m_drPixlDeferred = new (m_drMan->unknown0c) DrPixlDeferred(m_drMan, this);
  unknown830 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  GrlSurfaceFormat dammyFormat = DrAPCache::TEXTYPE_RGBA_8;
  unknown830->setTextureInfo(1.0f, 1.0f, dammyFormat, false, 0);
  unknown838 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown838->setTextureInfo(1.0f, 1.0f, dammyFormat, false, 0);
  unknown7f0->m_drPixlPostMan->resetColorBuff();
  unknown7f0->m_drPixlDeferred->resetColorBuff();
  m_drMan->unknown120[m_drMan->unknown1c98]->unknownfe4 = 0;
}

void DrPixlMan::addViewInfo(int index, int width, int height, bool unknown1, bool unknown2) {
  unknown7f0 = &unknown10[index];
  setToneStr(1.0f, 1.0f, 0.0f);
  unknown10[index].unknown1d8 = 1;
  if (unknown1) {
    unknown10[index].unknown1d8 = 3;
  }
  f32 colorWidth;
  f32 colorHeight;
  if (!unknown2) {
    unknown10[index].unknown1c8 = colorWidth = width;
    unknown10[index].unknown1cc = colorHeight = height;
    DrPixlRenderTarget *mainTarget = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
    unknown10[index].unknown1d0 = mainTarget;
    mainTarget->setTextureInfo(colorWidth, colorHeight, DrAPCache::TEXTYPE_RGBA_8, false, 0);
  } else {
    unknown10[index].unknown1d8 |= 8;
    unknown10[index].unknown1c8 = colorWidth = width;
    unknown10[index].unknown1cc = colorHeight = height;
  }
  // The target allocations repeat createColorBuffer. A shared helper taking the view by reference gives
  // 238/449 instructions here and 234/459 there. Testing the type instead of the slot hoists the mask shift (451/449).
  for (int i = 0; i < 19; i++) {
    for (int j = 0; j < 2; j++) {
      unknown10[index].unknown00[i][j] = !unknown940(i * 2 + j) ? new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan) : nullptr;
    }
  }
  unknown10[index].m_backFaceDepthTexture = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown10[index].unknown150 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown10[index].unknown158 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown10[index].unknown160 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown10[index].unknown168 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (int i = 0; i < 2; i++) {
    unknown10[index].unknown1a0[i] = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  }
  unknown10[index].unknown1b0 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown10[index].unknown1b8 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown10[index].unknown1c0 = new (m_drMan->unknown0c) grlib::CGLibDepthTarget();
  unknown10[index].unknown1e0 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown10[index].unknown1e8 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  DrPixlRenderCubeMapArrayMipMap *cubeMap = new (m_drMan->unknown0c) DrPixlRenderCubeMapArrayMipMap(m_drMan);
  unknown10[index].unknown1f0 = cubeMap;
  cubeMap->setTextureInfo(64.0f, 64.0f, 0x20, DrPixlFormat::s_LgtLinkPremTextureArray, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown0dc);
  calcColorBuffer(&unknown10[index], colorWidth, colorHeight, 0.0f, 0.0f);
  unknown10[index].unknown1d8 |= unknown001_32;
  unknown10[index].unknown130 = unknown7f0->unknown00[1][0];
  unknown10[index].m_drPixlShadowMan = new (m_drMan->unknown0c) DrPixlShadowMan(m_drMan, this);
  unknown10[index].m_drPixlPostMan = new (m_drMan->unknown0c) DrPixlPostMan(m_drMan, this, 0);
  unknown10[index].m_drPixlDeferred = new (m_drMan->unknown0c) DrPixlDeferred(m_drMan, this);
  unknown7f0 = unknown10;
  DrPixlPostParm *postParm = m_drMan->unknown120[index];
  postParm->m_reduction = false;
  postParm->m_toneMapOn = true;
  postParm->unknown1ca = false;
  postParm->setDOF(false);
  postParm->m_godRay = false;
  postParm->m_bloomOn = true;
  postParm->m_charDirShadow = true;
  postParm->unknown103c = false;
}

grlib::CGLibDepthTarget *DrPixlMan::getSeparateTransDepthObj() {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->unknownfb4) {
    return unknown7f0->unknown1b0;
  }
  return getDepthObj();
}

void DrPixlMan::beforUpdate(int view) {
  if (view == 0) {
    if (DrMan::isSRGBMode()) {
      unknown00 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown48c;
    } else {
      unknown00 = 1.0f;
    }

    m_drPixlShadowCacheMan->update();
  }

  unknown7f0->m_drPixlPostMan->beginUpdate();
  unknown7f0->m_drPixlShadowMan->beforUpdate();
  DrMan *drMan = m_drMan;
  s32 index = drMan->unknown1c98;
  drMan->m_iDrDrawWorkInfo[index].unknown00 = unknown7f0->unknown00[5][0];
  drMan->m_iDrDrawWorkInfo[index].unknown08 = unknown7f0->unknown1a0[DrMan::s_nDblIdx];
  drMan->m_iDrDrawWorkInfo[index].unknown10 = unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120;
  drMan->m_iDrDrawWorkInfo[index].unknown20 = unknown7f0->unknown00[4][0];
  drMan->m_iDrDrawWorkInfo[index].unknown28 = unknown7f0->unknown00[0][0];
  drMan->m_iDrDrawWorkInfo[index].unknown30 = unknown7f0->unknown00[2][0];
  drMan->m_iDrDrawWorkInfo[index].unknown18 = unknown7f0->m_drPixlPostMan->unknownc0[DrMan::s_nDblIdx];
  drMan->m_iDrDrawWorkInfo[index].unknown50 = unknown10[0].m_drPixlDeferred->getShadowMapTexture();
  drMan->m_iDrDrawWorkInfo[index].unknown58 = m_drMan->unknown120[m_drMan->unknown1c98]->m_TMAAOn ? unknown7f0->unknown00[18][0] : nullptr;
  drMan->m_iDrDrawWorkInfo[index].unknown60 = unknown7f0->m_drPixlPostMan->unknownd0;
  drMan->m_iDrDrawWorkInfo[index].unknown68 = unknown7f0->unknown150;
  drMan->m_iDrDrawWorkInfo[index].unknown70 = unknown7f0->unknown158;
  drMan->m_iDrDrawWorkInfo[index].unknown78 = unknown7f0->unknown160;
  drMan->m_iDrDrawWorkInfo[index].unknown80 = m_drMan->unknown120[m_drMan->unknown1c98]->m_TMAAOn ? unknown7f0->unknown168 : nullptr;
  drMan->m_iDrDrawWorkInfo[index].unknown88 = m_drMan->unknown120[m_drMan->unknown1c98]->unknownfb4 ? unknown7f0->unknown1b0 : unknown7f0->unknown1a0[DrMan::s_nDblIdx];
  DrPixlShadowCacheMan *cacheMan = m_drPixlShadowCacheMan;
  DrLightMan *lightMan = m_drMan->unknown588;
  for (int i = 0; i < 4; i++) {
    drMan->m_iDrDrawWorkInfo[index].m_shadowTex[i] = cacheMan->m_SHCACHE_WORK_TBL[i].m_cGLibDepthTarget.unknown128;
  }
  for (int i = 0; i < 3; i++) {
    drMan->m_iDrDrawWorkInfo[index].m_shadowMatrix[i] = cacheMan->m_SHCACHE_WORK_TBL[i].unknown58b0;
  }
  for (int i = 0; i < 3; i++) {
    drMan->m_iDrDrawWorkInfo[index].m_shadowOfs[i] = cacheMan->m_SHCACHE_WORK_TBL[i].unknown5858;
  }
  drMan->m_iDrDrawWorkInfo[index].unknown4f0 = cacheMan->m_SHCACHE_WORK_TBL[3].unknown58b0;
  drMan->m_iDrDrawWorkInfo[index].unknown530 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown10dc;
  if (lightMan->unknown1b9) {
    drMan->m_iDrDrawWorkInfo[index].unknown4ec = lightMan->unknown160;
  } else {
    drMan->m_iDrDrawWorkInfo[index].unknown4ec = 0.0f;
  }
  DrPixlPostObjMotionBlur2 *motionBlur2 = unknown7f0->m_drPixlPostMan->m_drPixlPostObjMotionBlur2;
  if (motionBlur2 != nullptr && m_drMan->unknown120[view]->m_motBlur2) {
    drMan->m_iDrDrawWorkInfo[index].unknown38 = motionBlur2->unknown28;
  } else {
    DrPixlPostObjMotionBlur *motionBlur = unknown7f0->m_drPixlPostMan->m_drPixlPostObjMotionBlur;
    if (motionBlur != nullptr) {
      drMan->m_iDrDrawWorkInfo[index].unknown38 = motionBlur->unknown28;
    } else {
      drMan->m_iDrDrawWorkInfo[index].unknown38 = nullptr;
    }
  }
  drMan->m_iDrDrawWorkInfo[index].unknown40 = unknown7f0->unknown00[6][0];
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_bloomOn && (unknown7f0->m_drPixlPostMan->unknownf8 & DrPixlPostMan::FLAG_UNKNOWN_16)) {
    drMan->m_iDrDrawWorkInfo[index].unknown48 = unknown7f0->unknown00[7][0];
  } else {
    drMan->m_iDrDrawWorkInfo[index].unknown48 = nullptr;
  }
  drMan->m_iDrDrawWorkInfo[index].unknown544 = unknown7f0->unknown188;
  drMan->m_iDrDrawWorkInfo[index].unknown548 = m_drMan->unknown120[view]->m_borderBlmSub * (1.0f / unknown7f0->unknown188);
  drMan->m_iDrDrawWorkInfo[index].unknown54c = m_drMan->unknown120[view]->m_motBlur2;
  DrPixlPostObjCubeMapIBL *cubeMapIBL = unknown10[view].m_drPixlPostMan->m_drPixlPostObjCubeMapIBL;
  if (cubeMapIBL != nullptr) {
    for (u32 i = 0; i < 3; i++) {
      drMan->m_iDrDrawWorkInfo[index].unknown2a0[i] = cubeMapIBL->getSHMatrix(i);
    }
  }
  cloud::CloudMan *cloudMan = m_drMan->unknown1e00;
  if (cloudMan != nullptr) {
    drMan->m_iDrDrawWorkInfo[index].unknown280[0] = cloudMan->getPlaneCol(0);
    drMan->m_iDrDrawWorkInfo[index].unknown280[1] = cloudMan->getPlaneCol(1);
  }
  unknown7f0->unknown1dc = false;
  drMan->m_iDrDrawWorkInfo[index].unknown570 = &unknown7f0->unknown1dc;
  drMan->m_iDrDrawWorkInfo[index].unknown564 = m_drMan->m_renderSpecMode;
  drMan->m_iDrDrawWorkInfo[index].unknown1d0 = DrPixlMemMan::get()->m_mem1AlphaFree;
}

void DrPixlMan::afterUpdate(int loop) {
  unknown7f0->m_drPixlPostMan->update();
  if (loop == 0) {
    unknown7f0->m_drPixlPostMan->setDownDepth();
  }
  if (m_drMan->m_drMdlMan->unknown230->unknown04) {
    unknown7f0->m_drPixlPostMan->setRefRactionMap();
  }
  unknown7f0->m_drPixlShadowMan->afterUpdate();
}

void DrPixlMan::displayUpdate() { unknown7f0->m_drPixlDeferred->displayUpdate(); }

void DrPixlMan::renderEnd(int loop) {
  if (unknown7f0->unknown1d0 != nullptr) {
    unknown7f0->unknown1d0->setColorInvalidate();
  }
}

void DrPixlMan::selectZprepassRenderTarget() {
  unknown858 = 1;
  unknown85c = 0;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::selectGBuffRenderTarget() { selectGBuffRenderTarget(0xff); }

bool DrPixlMan::selectGBuffRenderTarget(u32 mask) {
  if (unknown858 == 2 && unknown85c == mask) {
    return false;
  }
  unknown858 = 2;
  unknown85c = mask;
  grlib::CGLibState::beginRegisterRenderTarget();
  int mrt = 0;
  for (int i = 0; i < 11; i++) {
    if (mask & (1 << i)) {
      grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(unknown003[i]), static_cast<grlib::GrlMrtType>(mrt));
      mrt++;
    }
  }
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
  return true;
}

void DrPixlMan::refractionGBuffInvalidate() {
  unknown7f0->unknown00[0][0]->setColorInvalidate();
  unknown7f0->unknown00[1][0]->setColorInvalidate();
  unknown7f0->unknown00[2][0]->setColorInvalidate();
  unknown7f0->unknown00[3][0]->setColorInvalidate();
  unknown7f0->unknown00[4][0]->setColorInvalidate();
}

void DrPixlMan::endGBuffRenderTarget() {
  unknown7f0->unknown00[0][0]->setColorInvalidate();
  unknown7f0->unknown00[1][0]->setColorInvalidate();
  unknown7f0->unknown00[2][0]->setColorInvalidate();
  unknown7f0->unknown00[3][0]->setColorInvalidate();
  unknown7f0->unknown00[4][0]->setColorInvalidate();
  unknown7f0->unknown00[8][0]->setColorInvalidate();
  unknown7f0->unknown00[5][0]->setColorInvalidate();
  unknown7f0->unknown00[6][0]->setColorInvalidate();
}

void DrPixlMan::selectDeferredRenderTarget() {
  if (unknown858 == 4) {
    return;
  }
  unknown858 = 4;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(5), grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::selectRefractRenderTarget() {
  unknown858 = 5;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::selectPrePassWrkClearRenderTarget() {
  unknown858 = 0;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(5), grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
  setMainViewPort();
}

void DrPixlMan::selectGlobalIBLIndexRenderTarget() {
  if (unknown858 == 11) {
    return;
  }
  unknown858 = 11;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(3), grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::endGlobalIBLIndexRenderTarget() { unknown7f0->unknown00[3][0]->setColorInvalidate(); }

void DrPixlMan::alphaRenderTarget() {
  if (selectGBuffRenderTarget(0x1c0)) {
    setMainViewPort();
  }
}

void DrPixlMan::selectLightRenderTarget() {
  if (unknown858 != 14) {
    unknown858 = 14;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[5][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[6][0], grlib::GRL_MRT_TYPE_UNKNOWN_1);
    grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1b8->unknown120);
    grlib::CGLibState::endRegisterRenderTarget();
    grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_0, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
    grlib::CGLibColorCtl::setMrtBlendControl(grlib::GRL_MRT_TYPE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1);
  }
  setMainViewPort();
  DrAPGxType::setupDepthContl(true, false, 2);
}

void DrPixlMan::selectSubtractLightRenderTarget() {
  if (unknown858 != 16) {
    unknown858 = 16;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[2][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
    grlib::CGLibState::endRegisterRenderTarget();
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_4, GRL_LOGIC_TYPE_UNKNOWN_3);
  }
  setMainViewPort();
  DrAPGxType::setupStencilTest(false, false, 7, true, 0, 8, 5, 0, 0, 0);
}

void DrPixlMan::skyRenderTarget() {
  if (unknown858 != 12) {
    unknown858 = 12;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[5][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
    grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[3][0], grlib::GRL_MRT_TYPE_UNKNOWN_1);
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
    grlib::CGLibState::endRegisterRenderTarget();
    grlib::CGLibColorCtl::setColorChannelMask(grlib::GRL_MRT_TYPE_UNKNOWN_1, true, true, false, true);
    setMainViewPort();
  }
}

void DrPixlMan::skyVisibilityRenderTarget() {}

void DrPixlMan::skyGodRayRenderTarget() {
  if (selectGBuffRenderTarget(0x100)) {
    setMainViewPort();
  }
}

void DrPixlMan::renderRefractionMap(bool isRefractionMap, bool isHalfMap) { unknown7f0->m_drPixlPostMan->renderRefractionMap(isRefractionMap, isHalfMap); }

// Written out like the other post process functions (ruling 8, measured; same blocks as DrPixlPostMan::renderRefractionMap and renderDownDepth): a file-local helper holding updateData,
// setUniformBlock and renderQuads gives 127 instructions against the game's 123 (0x7100842b1c). The 32 byte work buffer is the game's frame (the uniform utility at sp+0x20, the four values at sp+0),
// as in renderRefractionMap.
void DrPixlMan::renderDownBaseColor() {
  DrAPGxType::setupScreenQuads(false);
  wkPixlManRes *res = unknown7f0;
  DrPixlRenderTarget *target = res->unknown00[16][0];
  DrPixlRenderTarget *source = res->unknown00[0][0];
  target->setRenderTarget();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(5);
  shader->setDeclarationIdx(shader->getDeclarationOfs("OUTPUT_NUM"), 1);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int location = shader->unknown001()->getTextureLocation("s0");
  u32 offset = uniform.unknown001("gScal");
  f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown18);
  f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  f32 work[8];
  unknown950(work, width, height);
  uniform.setF32SetVec4(offset, work);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*source->unknown70, location);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  target->setColorInvalidate();
  setMainViewPort();
  resetRenderTarget();
}

void DrPixlMan::renderSkyDome() { unknown7f0->m_drPixlPostMan->renderSkyDome(); }

void DrPixlMan::renderSkyGodRay() { unknown7f0->m_drPixlPostMan->renderSkyGodRay(); }

void DrPixlMan::renderRainDrop() { unknown7f0->m_drPixlPostMan->renderRainDrop(); }

void DrPixlMan::renderTMAA() { unknown7f0->m_drPixlPostMan->renderTMAA(); }

bool DrPixlMan::renderRefractionBegin() {
  m_drMan->m_drAPCache->begin();
  unknown858 = 5;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
  m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_2);
  return unknown7f0->m_drPixlPostMan->renderRefractionBegin();
}

void DrPixlMan::renderRefractionEnd() {
  m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_2);
  unknown7f0->m_drPixlPostMan->renderRefractionEnd();
}

void DrPixlMan::renderSkyLuminance() { unknown7f0->m_drPixlPostMan->renderSkyLuminance(); }

bool DrPixlMan::isRefractionMap() { return unknown7f0->m_drPixlPostMan->unknownd0 != nullptr; }

void DrPixlMan::thicknessFirstBegin() {
  unknown858 = 13;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->m_backFaceDepthTexture, grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

DrPixlRenderTarget *DrPixlMan::getBackFaceDepthTexture() { return unknown7f0->m_backFaceDepthTexture; }

void DrPixlMan::thicknessFirstEnd() { unknown7f0->m_backFaceDepthTexture->setColorInvalidate(); }

void DrPixlMan::lastDeferredRender() { unknown7f0->m_drPixlDeferred->lastDeferredRender(); }

void DrPixlMan::occRenderEnd() { DrAPGxType::endOccQuery(); }

void DrPixlMan::depCheckBegin(bool isDblDepth) {
  unknown858 = 0;
  if (isDblDepth) {
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->unknown120);
    grlib::CGLibState::endRegisterRenderTarget();
  } else {
    unknown7f0->unknown1b0->setRenderTarget();
  }
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibColorCtl::setColorBufferOff();
  grlib::CGLibDepthCtl::setDepthControl(true, false, GRL_COMPARE_UNKNOWN_3);
}

void DrPixlMan::depCheckEnd() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrPixlMan::shadowCallDirBegin() {
  m_drMan->m_drAPCache->shadowBegin();
  DrAPGxType::beginShadow();
}

void DrPixlMan::shadowCallDirEnd() {
  DrAPGxType::endShadow();
  resetRenderTarget();
  selectGBuffRenderTarget();
  setMainViewPort();
}

void DrPixlMan::shadowDirBegin() {
  m_drMan->m_drAPCache->shadowBegin();
  DrAPGxType::beginShadow();
}

void DrPixlMan::shadowDirEnd() {
  DrAPGxType::endShadow();
  resetRenderTarget();
  selectGBuffRenderTarget();
  setMainViewPort();
}

void DrPixlMan::callShadowCacheUpdate(bool isAll) { m_drPixlShadowCacheMan->callShadowCacheUpdate(isAll); }

void DrPixlMan::callShadowCacheVariance() { m_drPixlShadowCacheMan->callShadowCacheVariance(); }

void DrPixlMan::callFgShadowCacheUpdate() { m_drPixlShadowCacheMan->callFgShadowCacheUpdate(); }

void DrPixlMan::fastRender() {
  unknown7f0->m_drPixlPostMan->fastRender();
  if (unknown860 == 0) {
    m_drPixlShadowCacheMan->shadowCacheRender();
    m_drPixlShadowCacheMan->fastRender();
  }
}

void DrPixlMan::lastCapRender() { unknown7f0->m_drPixlPostMan->capRender(); }

void DrPixlMan::setFinalViewPort() {
  grlib::LibMainStateViewPort viewPort(0.0f, 0.0f, static_cast<f32>(m_drMan->unknown5b8->unknown20), static_cast<f32>(m_drMan->unknown5b8->unknown24), 0.0f, 1.0f);
  grlib::CGLibState::setViewport(viewPort);
}

void DrPixlMan::setMainSRGBRenderTarget() { grlib::CGLibState::setMainFrameBuffer(); }

void DrPixlMan::setMainSRGBAfterRenderTarget() {}

void DrPixlMan::changeColorBuff() {
  unknown7f0->unknown138->setColorInvalidate();
  unknown7f0->unknown138 = unknown7f0->unknown138 == unknown7f0->unknown130 ? unknown7f0->unknown140 : unknown7f0->unknown130;
}

void DrPixlMan::changeHDRBuff(DrPixlRenderTarget *hdrBuff) {
  if (unknown7f0->unknown138 == unknown7f0->unknown140) {
    unknown7f0->unknown138 = hdrBuff;
  }
  unknown7f0->unknown140 = hdrBuff;
}

void DrPixlMan::setTempColorBuff() { getTempColorBuff()->setRenderTarget(); }

DrPixlRenderTarget *DrPixlMan::getTempColorBuff() {
  if (unknown7f0->unknown138 != unknown7f0->unknown130) {
    return unknown7f0->unknown130;
  }
  return unknown7f0->unknown140;
}

void DrPixlMan::pixelEndMode() { m_drPixlShadowCacheMan->endMode(); }

void DrPixlMan::setToneAveRange(f32 min, f32 max) {
  unknown7f0->unknown194 = min;
  unknown7f0->unknown198 = max;
}

grlib::CGLibTextureBuffer *DrPixlMan::getDammyTexObj() { return unknown830->unknown70; }

void DrPixlMan::offScreenAlphaEnd() { DrAPGxType::setupAlphaChanel(true); }

void DrPixlMan::debugDeferredRender(int type, int x, int y, int width, int height, bool isWorld) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  grlib::CGLibTextureBuffer *textures[26] = {
      getPixlObj(0)->unknown70,  getPixlObj(0)->unknown70,  getPixlObj(1)->unknown70,  getPixlObj(1)->unknown70,  getPixlObj(2)->unknown70,
      getPixlObj(1)->unknown70,  getPixlObj(2)->unknown70,  getPixlObj(3)->unknown70,  getPixlObj(4)->unknown70,  getPixlObj(1)->unknown70,
      getPixlObj(4)->unknown70,  getPixlObj(8)->unknown70,  getPixlObj(9)->unknown70,  getPixlObj(8)->unknown70,  getRefractionMap(unknown7f0->m_drPixlPostMan)->unknown70,
      getPixlObj(1)->unknown70,  getPixlObj(10)->unknown70, getDepthObj()->unknown130, getPixlObj(12)->unknown70, getPixlObj(11)->unknown70,
      getPixlObj(13)->unknown70, getPixlObj(14)->unknown70, getPixlObj(15)->unknown70, getPixlObj(6)->unknown70,  getPixlObj(18)->unknown70,
      getPixlObj(7)->unknown70};
  DrShdDataObj *shader = shdList->getDebugShdObj(unknown100[type]);
  shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
  // A lookup in the const table: InstCombine turns it into a shifted mask (`lshr`, `and`) that shares the sign extension of `type` with the texture index, as in the game; a
  // literal mask or comparison chain changes the frame and the entry spills.
  bool isColor = unknown102[type];
  if (isColor) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), 2);
  }
  f32 mulParm[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  u32 degamma = 1;
  bool isMulParm = false;
  bool isInvView = false;
  u32 packed = 2;
  // Every value is its own case in value order, the group 16, 17, 18 and 21 falling into the shared tail written last: this gives the game's jump table block order
  // (merged labels place the tail blocks elsewhere). `degamma` is declared before `isMulParm`, which orders the shared tail's two registers as the game does.
  switch (type) {
  case 0:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    degamma = 2;
    break;
  case 1:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[3] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 2:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[0] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 3:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[1] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 4:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[2] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 5:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[3] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 6: {
    // The select is made before the lookup of DEB_CONV_WORLD (the game's `cinc w27` at 0x710084884c precedes the getDeclarationOfs call); in the argument it is made after the call
    // (498 instructions against 499).
    u32 world = isWorld ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_CONV_WORLD"), world);
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_NO_PACKED"), 1);
    degamma = 2;
    isInvView = isWorld;
    break;
  }
  case 7:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 2);
    degamma = 2;
    mulParm[0] = 1.0f;
    mulParm[1] = 1.0f;
    break;
  case 10:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[3] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 11:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    degamma = 2;
    break;
  case 12:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    break;
  case 13:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[3] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 14:
    break;
  case 15:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[2] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 19:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    break;
  case 22:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    break;
  case 23:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    degamma = 2;
    break;
  case 24:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
    mulParm[0] = 1.0f;
    degamma = 2;
    isMulParm = true;
    break;
  case 25:
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    degamma = 2;
    break;
  case 16:
  case 17:
  case 18:
  case 21:
    packed = static_cast<u32>(type - 17) < 2 ? 1 : 2;
  case 8:
  case 9:
  case 20:
  default:
    if (type == 20 || type == 8) {
      shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_NO_PACKED"), 1);
      shader->setDeclarationIdx(shader->getDeclarationOfs("APPLY_PIXLE"), 1);
    }
    degamma = packed;
    break;
  }
  if (isColor) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), degamma);
  }
  // The shader preamble (unknown002, the uniform utility, setUseUniformBlock("U_POST")) and the tail (updateData, setUniformBlock, renderQuads) are written out like in the other
  // functions of this unit (ruling 8, measured): the utility has a destructor, so the preamble cannot be built by a helper, and a file-local helper holding the tail (the uniform by
  // reference) gives 503 instructions against 499 here.
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 gOfs = uniform.unknown001("gOfs");
  u32 gMul = uniform.unknown001("gMul");
  u32 gUvOfs = uniform.unknown001("gUvOfs");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 vec[4];
  vec[0] = static_cast<f32>(width) / static_cast<f32>(m_drMan->unknown5b8->unknown18);
  vec[1] = static_cast<f32>(height) / static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  vec[2] = 1.0f;
  vec[3] = 1.0f;
  if (y == 0 && x == 0 && width == 0 && height == 0) {
    vec[0] = 1.0f;
    vec[1] = 1.0f;
  }
  uniform.setF32SetVec4(gMul, vec);
  // The game reads the old x scale before the screen size (`ldr s3, [sp, #56]` before `ldp s1, s2, [x8, #24]`, 0x7100848664); `vec[0]` read inside the expression gives
  // 6 differing lines.
  f32 oldX = vec[0];
  vec[0] = static_cast<f32>(x) / static_cast<f32>(m_drMan->unknown5b8->unknown18) * 2.0f - (1.0f - oldX);
  vec[1] = (1.0f - vec[1]) - static_cast<f32>(y) / static_cast<f32>(m_drMan->unknown5b8->unknown1c) * 2.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  if (y == 0 && x == 0 && width == 0 && height == 0) {
    vec[0] = 0.0f;
    vec[1] = 0.0f;
  }
  uniform.setF32SetVec4(gOfs, vec);
  vec[0] = 1.0f;
  vec[1] = 1.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gUvOfs, vec);
  if (isMulParm) {
    uniform.setF32SetVec4(uniform.unknown001("mulparm"), mulParm);
  }
  mm::Vec4 etc = mm::Vec4::zero;
  etc.x = 1.0f / unknown00;
  uniform.setF32SetVec4(uniform.unknown001("etc"), &etc.x);
  if (isInvView) {
    uniform.setMat44SetMat44(uniform.unknown001("gInvView"), m_drMan->m_drCalcMan->m_drCalcViewWork->unknown00);
  }
  m_drMan->m_drAPCache->beginTexSampling(2, 0);
  m_drMan->m_drAPCache->setTexture(*textures[type], location);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

void DrPixlMan::debugRender(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, bool isAlpha, bool isDepth, f32 scale, bool isFlip) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(scale != 1.0f);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(0);
  if (isAlpha) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
  } else if (scale != 1.0f || isDepth) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 2);
  } else {
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
  }
  if (texture.isTexture1D()) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 2);
  } else {
    shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 1);
  }
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), 2);
  u32 outAlpha = 2;
  if (scale != 1.0f) {
    outAlpha = 1;
  }
  shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), outAlpha);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 gOfs = uniform.unknown001("gOfs");
  u32 gMul = uniform.unknown001("gMul");
  u32 gUvOfs = uniform.unknown001("gUvOfs");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 vec[4];
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  vec[1] = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  vec[2] = 1.0f;
  vec[3] = 1.0f;
  uniform.setF32SetVec4(gMul, vec);
  f32 oldX = vec[0];
  f32 fx = static_cast<f32>(x);
  int targetWidth = m_drMan->unknown5b8->unknown28;
  int targetHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = fx / static_cast<f32>(targetWidth) * 2.0f - (1.0f - oldX);
  vec[1] = (1.0f - vec[1]) - static_cast<f32>(y) / static_cast<f32>(targetHeight) * 2.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gOfs, vec);
  vec[0] = 1.0f;
  vec[1] = 1.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gUvOfs, vec);
  u32 mulParmOffset = uniform.unknown001("mulparm");
  mm::Vec4 mulParm = mm::Vec4::unit;
  if (!isAlpha) {
    if (isDepth) {
      mulParm.x = unknown7f0->unknown188;
      mulParm.y = unknown7f0->unknown188;
      mulParm.z = unknown7f0->unknown188;
    }
    if (scale != 1.0f) {
      mulParm.w = scale;
    }
  }
  uniform.setF32SetVec4(mulParmOffset, &mulParm.x);
  uniform.updateData();
  uniform.setUniformBlock();
  if (isFlip) {
    m_drMan->m_drAPCache->beginTexSampling(2, 0);
  } else {
    m_drMan->m_drAPCache->beginTexSampling(2, 1);
  }
  m_drMan->m_drAPCache->setTexture(texture, location);
  shdList->renderQuads();
}

void DrPixlMan::debugRenderSimilarity(int x, int y, int width, int height) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(26);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 gOfs = uniform.unknown001("gOfs");
  u32 gMul = uniform.unknown001("gMul");
  u32 gUvOfs = uniform.unknown001("gUvOfs");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 vec[4];
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  vec[1] = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  vec[2] = 1.0f;
  vec[3] = 1.0f;
  uniform.setF32SetVec4(gMul, vec);
  f32 oldX = vec[0];
  f32 fx = static_cast<f32>(x);
  int targetWidth = m_drMan->unknown5b8->unknown28;
  int targetHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = fx / static_cast<f32>(targetWidth) * 2.0f - (1.0f - oldX);
  vec[1] = (1.0f - vec[1]) - static_cast<f32>(y) / static_cast<f32>(targetHeight) * 2.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gOfs, vec);
  vec[0] = 1.0f;
  vec[1] = 1.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gUvOfs, vec);
  uniform.updateData();
  uniform.setUniformBlock();
  m_drMan->m_drAPCache->beginTexSampling(2, 0);
  m_drMan->m_drAPCache->setTexture(*unknown7f0->m_drPixlPostMan->unknowne8->unknown70, location);
  shdList->renderQuads();
}

void DrPixlMan::debugRenderCh(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, u32 channel) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(0);
  shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
  shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 1);
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), 2);
  shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), 2);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 gOfs = uniform.unknown001("gOfs");
  u32 gMul = uniform.unknown001("gMul");
  u32 gUvOfs = uniform.unknown001("gUvOfs");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 vec[4];
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  vec[1] = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  vec[2] = 1.0f;
  vec[3] = 1.0f;
  uniform.setF32SetVec4(gMul, vec);
  f32 oldX = vec[0];
  f32 fx = static_cast<f32>(x);
  int targetWidth = m_drMan->unknown5b8->unknown28;
  int targetHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = fx / static_cast<f32>(targetWidth) * 2.0f - (1.0f - oldX);
  vec[1] = (1.0f - vec[1]) - static_cast<f32>(y) / static_cast<f32>(targetHeight) * 2.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gOfs, vec);
  vec[0] = 1.0f;
  vec[1] = 1.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gUvOfs, vec);
  u32 mulParm = uniform.unknown001("mulparm");
  static const mm::Vec4 channels[4] = {mm::Vec4(1.0f, 0.0f, 0.0f, 0.0f), mm::Vec4(0.0f, 1.0f, 0.0f, 0.0f), mm::Vec4(0.0f, 0.0f, 1.0f, 0.0f), mm::Vec4(0.0f, 0.0f, 0.0f, 1.0f)};
  uniform.setVec4SetVec4(mulParm, channels[channel]);
  uniform.updateData();
  uniform.setUniformBlock();
  m_drMan->m_drAPCache->beginTexSampling(2, 0);
  m_drMan->m_drAPCache->setTexture(texture, location);
  shdList->renderQuads();
}

void DrPixlMan::debugRenderCube(const grlib::CGLibTextureBuffer &texture, u32 face, u32 level, bool isAlpha, int x, int y, int width, int height, bool isGamma, f32 scale) {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(8);
  u32 applyGamma = 2;
  if (isGamma) {
    applyGamma = 1;
  }
  shader->setDeclarationIdx(shader->getDeclarationOfs("APPLY_GAMMA"), applyGamma);
  shader->setDeclarationIdx(shader->getDeclarationOfs("APPLY_ARRAY"), 1);
  shdList->bindShdVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 ofsPos = uniform.unknown001("ofspos");
  u32 proj = uniform.unknown001("proj");
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  f32 scaleX = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  f32 scaleY = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  mm::Rect<f32> rect(-(1.0f - scaleX) + static_cast<f32>(x) / static_cast<f32>(screenWidth) * 2.0f, (1.0f - scaleY) - static_cast<f32>(y) / static_cast<f32>(screenHeight) * 2.0f, scaleX, scaleY);
  uniform.setF32SetVec4(ofsPos, &rect.x);
  uniform.setMat44SetMat44(proj, viewWork->unknown1c0);
  int location = shader->unknown001()->getTextureLocation("gTex");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  if (isAlpha) {
    apCache->beginCubeTextureSampling(level != 0);
  } else {
    apCache->beginCubeTexturePointSampling(level != 0);
  }
  m_drMan->m_drAPCache->setTexture(texture, location);
  u32 gmat = uniform.unknown001("gmat");
  u32 gParam = uniform.unknown001("gParam");
  mm::Mat44 matrix;
  switch (face) {
  case 0:
    matrix.setRotY(-1.5707964f);
    break;
  case 1:
    matrix.setRotY(1.5707964f);
    break;
  case 2:
    matrix.unknown016(1.5707964f);
    break;
  case 3:
    matrix.unknown016(-1.5707964f);
    break;
  case 4:
    matrix.setRotY(0.0f);
    break;
  case 5:
    matrix.setRotY(3.1415927f);
    break;
  }
  // Decision 62: for a face above 5 the game passes the matrix unset (b.hi at 0x71008479e8 to 0x7100847bb4).
  uniform.setMat44SetMat44(gmat, matrix);
  mm::Vec4 param;
  param.x = level;
  param.y = scale; // Decision 62: z and w are passed unset, the game only stores x and y (0x7100847bd8).
  uniform.setVec4SetVec4(gParam, param);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

void DrPixlMan::debugRenderCubeArray(const grlib::CGLibTextureBuffer &texture, u32 index, u32 face, u32 level, bool isAlpha, int x, int y, int width, int height, bool isGamma, f32 scale) {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(8);
  u32 applyGamma = 2;
  if (isGamma) {
    applyGamma = 1;
  }
  shader->setDeclarationIdx(shader->getDeclarationOfs("APPLY_GAMMA"), applyGamma);
  shader->setDeclarationIdx(shader->getDeclarationOfs("APPLY_ARRAY"), 2);
  shdList->bindShdVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 ofsPos = uniform.unknown001("ofspos");
  u32 proj = uniform.unknown001("proj");
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  f32 scaleX = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  f32 scaleY = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  mm::Rect<f32> rect(-(1.0f - scaleX) + static_cast<f32>(x) / static_cast<f32>(screenWidth) * 2.0f, (1.0f - scaleY) - static_cast<f32>(y) / static_cast<f32>(screenHeight) * 2.0f, scaleX, scaleY);
  uniform.setF32SetVec4(ofsPos, &rect.x);
  uniform.setMat44SetMat44(proj, viewWork->unknown1c0);
  int location = shader->unknown001()->getTextureLocation("gTex");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  if (isAlpha) {
    apCache->beginCubeTextureSampling(level != 0);
  } else {
    apCache->beginCubeTexturePointSampling(level != 0);
  }
  m_drMan->m_drAPCache->setTexture(texture, location);
  u32 gmat = uniform.unknown001("gmat");
  u32 gParam = uniform.unknown001("gParam");
  mm::Mat44 matrix;
  switch (face) {
  case 0:
    matrix.setRotY(-1.5707964f);
    break;
  case 1:
    matrix.setRotY(1.5707964f);
    break;
  case 2:
    matrix.unknown016(1.5707964f);
    break;
  case 3:
    matrix.unknown016(-1.5707964f);
    break;
  case 4:
    matrix.setRotY(0.0f);
    break;
  case 5:
    matrix.setRotY(3.1415927f);
    break;
  }
  // Decision 62: for a face above 5 the game passes the matrix unset (b.hi at 0x7100847ea8 to 0x7100848074).
  uniform.setMat44SetMat44(gmat, matrix);
  mm::Vec4 param;
  param.x = level;
  param.y = scale;
  param.z = index; // Decision 62: w is passed unset, the game only stores x, y and z (0x7100848098, 0x71008480a4).
  uniform.setVec4SetVec4(gParam, param);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

// Inferred role: screen position of the loupe, read from the mouse; original name unknown.
static int unknown080[2];

void DrPixlMan::debugRenderLoupe() {
  DrPixlRenderTarget *colorBuffer = unknown7f0->unknown00[0][0];
  grlib::CGLibRenderTarget *mainTarget = grlib::CGLibState::getMainRenderTarget();
  f32 zoom = static_cast<f32>(1 << (m_drMan->unknown1ddc + 1));
  f32 size = floorf(static_cast<f32>(m_drMan->unknown1dd8) / zoom) * zoom;
  f32 uvSize = size / zoom;
  if (m_drMan->unknown1de0) {
    unknown080[0] = mm::clamp(DevMouse::getPos().x, 0, m_drMan->unknown5b8->unknown28);
    unknown080[1] = mm::clamp(DevMouse::getPos().y, 0, m_drMan->unknown5b8->unknown2c);
  }
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  shdList->bindQuadsTex();
  f32 vec[4];
  {
    DrShdDataObj *shader = shdList->getDebugShdObj(0);
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), 2);
    shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), 2);
    shader->setupShader(0u);
    colorBuffer->setRenderTarget();
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 gOfs = uniform.unknown001("gOfs");
    u32 gMul = uniform.unknown001("gMul");
    u32 gUvOfs = uniform.unknown001("gUvOfs");
    int location = shader->unknown001()->getTextureLocation("s0");
    vec[0] = uvSize / static_cast<f32>(colorBuffer->unknownbc);
    vec[1] = uvSize / static_cast<f32>(colorBuffer->unknownc0);
    vec[2] = 1.0f;
    vec[3] = 1.0f;
    uniform.setF32SetVec4(gMul, vec);
    vec[0] = -(1.0f - vec[0]);
    vec[1] = 1.0f - vec[1];
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    uniform.setF32SetVec4(gOfs, vec);
    int screenWidth = m_drMan->unknown5b8->unknown28;
    int screenHeight = m_drMan->unknown5b8->unknown2c;
    vec[0] = uvSize / static_cast<f32>(screenWidth);
    vec[1] = uvSize / static_cast<f32>(screenHeight);
    vec[2] = (static_cast<f32>(unknown080[0]) - uvSize * 0.5f) / static_cast<f32>(screenWidth);
    vec[3] = (static_cast<f32>(unknown080[1]) - uvSize * 0.5f) / static_cast<f32>(screenHeight);
    uniform.setF32SetVec4(gUvOfs, vec);
    u32 mulParmOffset = uniform.unknown001("mulparm");
    mm::Vec4 mulParm = mm::Vec4::unit;
    uniform.setF32SetVec4(mulParmOffset, &mulParm.x);
    uniform.updateData();
    uniform.setUniformBlock();
    m_drMan->m_drAPCache->beginTexSampling(3, 0);
    m_drMan->m_drAPCache->setTexture(*mainTarget->unknown70, location);
    shdList->renderQuads();
  }
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  setMainRenderTarget();
  {
    DrShdDataObj *shader = shdList->getDebugShdObj(0);
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), 2);
    shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), 2);
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 gOfs = uniform.unknown001("gOfs");
    u32 gMul = uniform.unknown001("gMul");
    u32 gUvOfs = uniform.unknown001("gUvOfs");
    int location = shader->unknown001()->getTextureLocation("s0");
    int screenWidth = m_drMan->unknown5b8->unknown28;
    int screenHeight = m_drMan->unknown5b8->unknown2c;
    vec[0] = size / static_cast<f32>(screenWidth);
    vec[1] = size / static_cast<f32>(screenHeight);
    vec[2] = 1.0f;
    vec[3] = 1.0f;
    uniform.setF32SetVec4(gMul, vec);
    f32 oldX = vec[0];
    f32 fx = static_cast<f32>(unknown080[0]) - size * 0.5f;
    int targetWidth = m_drMan->unknown5b8->unknown28;
    int targetHeight = m_drMan->unknown5b8->unknown2c;
    vec[0] = fx / static_cast<f32>(targetWidth) * 2.0f - (1.0f - oldX);
    vec[1] = (1.0f - vec[1]) - (static_cast<f32>(unknown080[1]) - size * 0.5f) / static_cast<f32>(targetHeight) * 2.0f;
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    uniform.setF32SetVec4(gOfs, vec);
    vec[0] = uvSize / static_cast<f32>(colorBuffer->unknownbc);
    vec[1] = uvSize / static_cast<f32>(colorBuffer->unknownc0);
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    uniform.setF32SetVec4(gUvOfs, vec);
    u32 mulParmOffset = uniform.unknown001("mulparm");
    mm::Vec4 mulParm = mm::Vec4::unit;
    uniform.setF32SetVec4(mulParmOffset, &mulParm.x);
    uniform.updateData();
    uniform.setUniformBlock();
    m_drMan->m_drAPCache->beginTexSampling(2, 0);
    m_drMan->m_drAPCache->setTexture(*colorBuffer->unknown70, location);
    shdList->renderQuads();
  }
  DebDraw *debDraw = DebDraw::get(-1);
  debDraw->setCol(mm::Col3::green, 1.0f);
  debDraw->renderRect(static_cast<int>(unknown080[0] - size * 0.5f), static_cast<int>(unknown080[1] - size * 0.5f), static_cast<int>(size), static_cast<int>(size));
}

void DrPixlMan::debugRender3D(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, f32 depth, bool isFlip) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(0);
  if (isFlip) {
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 3);
  } else {
    shader->setDeclarationIdx(shader->getDeclarationOfs("MUL_SAMPLE"), 1);
  }
  shader->setDeclarationIdx(shader->getDeclarationOfs("TEX_TYPE"), 4);
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEGAMMA"), 2);
  shader->setDeclarationIdx(shader->getDeclarationOfs("OUT_ALPHA"), 2);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 gOfs = uniform.unknown001("gOfs");
  u32 gMul = uniform.unknown001("gMul");
  u32 gUvOfs = uniform.unknown001("gUvOfs");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 vec[4];
  int screenWidth = m_drMan->unknown5b8->unknown28;
  int screenHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = static_cast<f32>(width) / static_cast<f32>(screenWidth);
  vec[1] = static_cast<f32>(height) / static_cast<f32>(screenHeight);
  vec[2] = 1.0f;
  vec[3] = 1.0f;
  uniform.setF32SetVec4(gMul, vec);
  f32 oldX = vec[0];
  f32 fx = static_cast<f32>(x);
  int targetWidth = m_drMan->unknown5b8->unknown28;
  int targetHeight = m_drMan->unknown5b8->unknown2c;
  vec[0] = fx / static_cast<f32>(targetWidth) * 2.0f - (1.0f - oldX);
  vec[1] = (1.0f - vec[1]) - static_cast<f32>(y) / static_cast<f32>(targetHeight) * 2.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gOfs, vec);
  vec[0] = 1.0f;
  vec[1] = 1.0f;
  vec[2] = 0.0f;
  vec[3] = 0.0f;
  uniform.setF32SetVec4(gUvOfs, vec);
  if (isFlip) {
    u32 mulParm = uniform.unknown001("mulparm");
    mm::Vec4 mulParmValue(0.0f, 0.0f, 0.0f, 1.0f);
    uniform.setF32SetVec4(mulParm, &mulParmValue.x);
  }
  u32 etc = uniform.unknown001("etc");
  mm::Vec4 etcValue(0.0f, depth, 0.0f, 0.0f);
  uniform.setF32SetVec4(etc, &etcValue.x);
  uniform.updateData();
  uniform.setUniformBlock();
  m_drMan->m_drAPCache->begin3DTexturePointSampling();
  m_drMan->m_drAPCache->setTexture(texture, location);
  shdList->renderQuads();
}

void DrPixlMan::debugDeferredRenderAlbedoAndFogRatio(int x, int y, int width, int height) {}

void DrPixlMan::debugDeferredRenderNormalShadow(int x, int y, int width, int height) {
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPGxType::setupScreenQuadsWithAlpha();
  DrPixlRenderTarget *target = unknown7f0->unknown00[0][0];
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  target->setColorInvalidate();
  DrShdDataObj *shader = shdList->getDebugShdObj(13);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 ofsOffset = uniform.unknown001("gOfs");
  u32 mulOffset = uniform.unknown001("gMul");
  // Twenty-four floats although four are used at a time: with f32 work[4] the frame is smaller.
  f32 work[24];
  mm::Pnt<int> screenSize(m_drMan->unknown5b8->unknown18, m_drMan->unknown5b8->unknown1c);
  work[0] = static_cast<f32>(width) / static_cast<f32>(screenSize.x);
  work[1] = static_cast<f32>(height) / static_cast<f32>(screenSize.y);
  work[2] = 1.0f;
  work[3] = 1.0f;
  if ((x | y | width | height) == 0) {
    work[0] = 1.0f;
    work[1] = 1.0f;
  }
  uniform.setF32SetVec4(mulOffset, work);
  mm::Pnt<int> targetSize(m_drMan->unknown5b8->unknown18, m_drMan->unknown5b8->unknown1c);
  work[0] = -(1.0f - work[0]) + static_cast<f32>(x) / static_cast<f32>(targetSize.x) * 2.0f;
  work[1] = (1.0f - work[1]) - static_cast<f32>(y) / static_cast<f32>(targetSize.y) * 2.0f;
  work[2] = 0.0f;
  work[3] = 0.0f;
  if ((x | y | width | height) == 0) {
    work[0] = 0.0f;
    work[1] = 0.0f;
  }
  uniform.setF32SetVec4(ofsOffset, work);
  int location = shader->unknown001()->getTextureLocation("gTNom");
  m_drMan->m_drAPCache->beginTexSampling(2, 0);
  m_drMan->m_drAPCache->setTexture(*unknown7f0->unknown00[2][0]->unknown70, location);
  uniform.setMat44SetMat44(uniform.unknown001("gInvView"), m_drMan->m_drCalcMan->m_drCalcViewWork->unknown00);
  grlib::CGLibTextureBuffer *texture = unknown7f0->m_drPixlDeferred->getShadowMapTexture();
  f32 textureWidth = static_cast<f32>(static_cast<u16>(texture->getWidth()));
  f32 textureHeight = static_cast<f32>(static_cast<u16>(texture->getHeight()));
  unknown950(work, textureWidth, textureHeight);
  uniform.setF32SetVec4(uniform.unknown001("gShwOfs"), work);
  int shadowLocation = shader->unknown001()->getTextureLocation("gShdTex");
  m_drMan->m_drAPCache->beginTexSampling(2, 1);
  m_drMan->m_drAPCache->setTexture(*texture, shadowLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

DrPixlRenderTarget *DrPixlMan::getDeactivePixlObj(int type) {
  if (!isDblPixlObj(type)) {
    return nullptr;
  }
  return unknown7f0->unknown00[type][DrMan::s_nDblIdx ^ 1];
}

grlib::CGLibDepthTarget *DrPixlMan::getDeactiveDepthObj() { return unknown7f0->unknown1a0[DrMan::s_nDblStockIdx]; }

void DrPixlMan::swapPixlObj(int type) {
  if (isDblPixlObj(type)) {
    DrPixlRenderTarget *deactive = unknown7f0->unknown00[type][DrMan::s_nDblIdx ^ 1];
    unknown7f0->unknown00[type][DrMan::s_nDblIdx ^ 1] = unknown7f0->unknown00[type][DrMan::s_nDblIdx];
    unknown7f0->unknown00[type][DrMan::s_nDblIdx] = deactive;
  }
}

DrPixlRenderTarget *DrPixlMan::getSpecIBLObj() {
  int type = m_drMan->unknown120[m_drMan->unknown1c98]->unknown1061 ? 9 : 11;
  return m_drMan->m_drPixlMan->getPixlObj(type);
}

DrPixlRenderTarget *DrPixlMan::getDiffIBLObj() {
  int type = m_drMan->unknown120[m_drMan->unknown1c98]->unknown1061 ? 14 : 10;
  return m_drMan->m_drPixlMan->getPixlObj(type);
}

DrPixlRenderTarget *DrPixlMan::getBackFaceDepthTexture() const { return unknown7f0->m_backFaceDepthTexture; }

// Ruling 8: the two shader blocks (stencil bit 0x40 and 0x80) are written out twice like the game (0x7100849174: the first block is
// 0x71008491a0-0x71008492fc, the second one starts at 0x7100849318 and repeats it with its own 8-float `col` array and its own uniform utility). A
// file-local helper taking the flag, the mask and the target row, called twice, is not inlined (72 instructions against 258), so no call form matches.
void DrPixlMan::clearAccumBuffer() {
  if (m_drMan->m_drMdlMan->unknown230->unknown0a) {
    mm::Vec4 col[2];
    col[0] = col[1] = mm::Vec4::zero;
    m_drMan->m_drPixlMan->selectGBuffRenderTarget(0x40);
    DrAPGxType::setupStencilTest(false, false, 7, true, 0x40, 0x40, 5, 1, 1, 1);
    DrAPGxType::setupBlend(0);
    DrAPGxType::setupCullingOff();
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    DrShdDataObj *shader = shdList->getSelectShdObj(1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 2);
    shader->setDeclarationIdx(shader->getDeclarationOfs("MRT_NUM"), 1);
    shdList->bindTriangle();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    uniform.setF32SetF32Array(uniform.unknown001("col[0]"), &col[0].x, 4);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
  } else {
    unknown7f0->unknown00[5][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
  if (m_drMan->m_drMdlMan->unknown230->unknown0b) {
    mm::Vec4 col[2];
    col[0] = col[1] = mm::Vec4::zero;
    m_drMan->m_drPixlMan->selectGBuffRenderTarget(0x80);
    DrAPGxType::setupStencilTest(false, false, 7, true, 0x80, 0x80, 5, 1, 1, 1);
    DrAPGxType::setupBlend(0);
    DrAPGxType::setupCullingOff();
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    DrShdDataObj *shader = shdList->getSelectShdObj(1);
    shader->setDeclarationIdx(shader->getDeclarationOfs("PIXL_TYPE"), 2);
    shader->setDeclarationIdx(shader->getDeclarationOfs("MRT_NUM"), 1);
    shdList->bindTriangle();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    uniform.setF32SetF32Array(uniform.unknown001("col[0]"), &col[0].x, 4);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
  } else {
    unknown7f0->unknown00[6][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
  DrAPGxType::setupStencilTest(false, false, 7, false, 0, 0, 2, 1, 1, 1);
  // The game loads the render target table of the resource (`ldr x8, [x20]`, 0x71008494e0 and 0x7100849508) before the double buffer index
  // (0x71008494e8 and 0x710084950c); the natural `unknown00[9][DrMan::s_nDblIdx]` loads the index first (first difference at 0x71008494dc, and
  // at 0x7100849508 when only the second clear is written that way), so each row stays in a local.
  DrPixlRenderTarget **accum = unknown7f0->unknown00[9];
  accum[DrMan::s_nDblIdx]->clearTexture(mm::Col4::zero, static_cast<GrlClaerMask>(0xf));
  DrPixlRenderTarget **accumBlur = unknown7f0->unknown00[14];
  accumBlur[DrMan::s_nDblIdx]->clearTexture(mm::Col4::zero, static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[10][0]->clearTexture(mm::Col4::black, static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[11][0]->clearTexture(mm::Col4::black, static_cast<GrlClaerMask>(0xf));
  unknown7f0->unknown00[15][0]->clearTexture(mm::Col4::black, static_cast<GrlClaerMask>(0xf));
}

void DrPixlMan::fastDeferredRender() {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_gBuffDebug) {
    debugGBuffRender();
  }
  unknown7f0->m_drPixlPostMan->renderDeferredFast();
  unknown7f0->m_drPixlDeferred->globalIBLRender();
  unknown7f0->m_drPixlDeferred->shadowTexRender(unknown860);
  unknown7f0->m_drPixlPostMan->renderDeferredTemporal();
  unknown7f0->m_drPixlPostMan->renderDeferredFast_AfterTemporal();
  // Ruling 6: the game never sets the argument register (0x71008435b4); DrPixlDeferred::fastDeferredRender never reads its parameter, and
  // the original expression cannot be checked. unknown860 is the cate that shadowTexRender takes above.
  unknown7f0->m_drPixlDeferred->fastDeferredRender(unknown860);
}

void DrPixlMan::debugGBuffRender() {
  DrMan *man = m_drMan;
  DrPixlPostParm *postParm = man->unknown120[man->unknown1c98];
  DrShdMan *shdMan = man->m_drShdMan;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  shdList->bindShdVertex();
  DrShdDataObj *shader = shdList->getDebugShdObj(4);
  shader->setupShader(0u);
  {
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 parm = uniform.unknown001("parm");
    // The four passes of each iteration (render target 0, 1, 2 and 4, each with its own vector) are written out one after the other, as the game inlines them: the
    // asm repeats the register target, vector and renderQuads sequence with no call to a shared function (0x71008436cc onwards).
    for (int i = 0; i < 2; i++) {
      if (i == 0) {
        DrAPGxType::setupBlend(7);
      } else {
        DrAPGxType::setupBlend(5);
        // The game tests the second pass again (cmp x25, #4 on the induction variable scaled by 4, 0x71008436a0); without the test clang folds it and gives 294
        // instructions against the game's 296.
        if (i == 1) {
          uniform.unknown20.Rebuilding();
          static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
        }
      }
      grlib::CGLibState::beginRegisterRenderTarget();
      grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[0][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
      grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
      grlib::CGLibState::endRegisterRenderTarget();
      f32 vec[4];
      vec[0] = vec[1] = vec[2] = postParm->unknown320[0].unknown00[i];
      vec[3] = postParm->unknown320[3].unknown00[i];
      uniform.setF32SetVec4(parm, vec);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
      grlib::CGLibState::beginRegisterRenderTarget();
      grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[1][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
      grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
      grlib::CGLibState::endRegisterRenderTarget();
      vec[0] = postParm->unknown320[1].unknown00[i];
      vec[1] = postParm->unknown320[2].unknown00[i];
      vec[2] = postParm->unknown320[7].unknown00[i];
      f32 isMax = i == 0 ? 0.0f : 1.0f;
      vec[3] = isMax;
      uniform.setF32SetVec4(parm, vec);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
      grlib::CGLibState::beginRegisterRenderTarget();
      grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[2][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
      grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
      grlib::CGLibState::endRegisterRenderTarget();
      vec[0] = isMax;
      vec[1] = isMax;
      vec[2] = postParm->unknown320[5].unknown00[i];
      vec[3] = isMax;
      uniform.setF32SetVec4(parm, vec);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
      grlib::CGLibState::beginRegisterRenderTarget();
      grlib::CGLibState::setRegisterRenderTarget(*unknown7f0->unknown00[4][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
      grlib::CGLibState::setRegisterDepthTarget(*unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
      grlib::CGLibState::endRegisterRenderTarget();
      vec[0] = isMax;
      vec[1] = isMax;
      vec[2] = isMax;
      vec[3] = postParm->unknown320[6].unknown00[i];
      uniform.setF32SetVec4(parm, vec);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
    }
  }
  shader = shdList->getDebugShdObj(0x18);
  shader->setupShader(0u);
  DrPixlRenderTarget *target = unknown7f0->unknown00[1][0];
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*target, grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::endRegisterRenderTarget();
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 parm = uniform.unknown001("parm");
  u32 value = 0;
  u32 mask = 0;
  if (postParm->unknown10e0[0] > 0) {
    value = postParm->unknown10e0[0] - 1;
    mask = 7;
  }
  if (postParm->unknown10e0[1] > 0) {
    mask |= 0x10;
    value |= postParm->unknown10e0[1] * 0x10 - 0x10;
  }
  if (postParm->unknown10e0[2] > 0) {
    mask |= 0x20;
    value |= postParm->unknown10e0[2] * 0x20 - 0x20;
  }
  if (postParm->unknown10e0[3] > 0) {
    mask |= 0x40;
    value |= postParm->unknown10e0[3] * 0x40 - 0x40;
  }
  u32 vec[4];
  vec[0] = ~mask;
  vec[1] = value;
  vec[2] = 0;
  vec[3] = 0;
  uniform.setU32SetUVec4(parm, vec);
  uniform.updateData();
  uniform.setUniformBlock();
  grlib::CGLibCtlTexture::setUAVTexture(*target->unknown70, 0, 0, 0);
  grlib::CGLibColorCtl::setColorBufferOff();
  shdList->renderQuads();
  grlib::CGLibColorCtl::setColorBufferOn();
}

void DrPixlMan::debugReductionRender() {
  if (unknown860 != 0) {
    return;
  }
  DebDraw *draw = DebDraw::get(0xffffffff);
  int height = static_cast<int>(static_cast<f32>(m_drMan->unknown5b8->unknown2c) * 128.0f / static_cast<f32>(m_drMan->unknown5b8->unknown28));
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  int autoWidth = static_cast<int>(postParm->unknownfc0 * 128.0f);
  f32 heightScale = static_cast<f32>(height);
  int autoHeight = static_cast<int>(heightScale * postParm->unknownfc4);
  f32 scaleX = m_drMan->unknown1c60 == 0 ? postParm->unknownfcc * postParm->m_reductionScX : postParm->m_reductionScX;
  f32 scaleY = m_drMan->unknown1c60 == 0 ? postParm->unknownfd0 * postParm->m_reductionScY : postParm->m_reductionScY;
  int width = static_cast<int>(scaleX * 128.0f);
  int reductionHeight = static_cast<int>(heightScale * scaleY);
  int top = m_drMan->unknown5b8->unknown2c - 20 - height;
  draw->setAlphaBlend(true);
  mm::Col3 fullColor = mm::Col3::gray;
  mm::Col3 reductionColor = mm::Col3::blue;
  mm::Col3 autoColor = mm::Col3::red;
  draw->setCol(fullColor, 0.5f);
  draw->renderRectFill(20, top, 128, height);
  draw->setCol(reductionColor, 0.5f);
  draw->renderRectFill(20, top, width, reductionHeight);
  draw->setCol(autoColor, 0.5f);
  draw->renderRectFill(20, top, autoWidth, autoHeight);
  draw->setCol(mm::Col3::black, 1.0f);
  draw->renderRect(20, top, 128, height);
  mm::mtl::FixStr<32> text;
  text.format("%d x %d", m_drMan->unknown5b8->unknown1c, m_drMan->unknown5b8->unknown18);
  draw->fontColor(mm::Col4::black);
  draw->font(21, top - 14, text.c_str());
  draw->fontColor(mm::Col4::white);
  draw->font(20, top - 15, text.c_str());
}

} // namespace ml

// The game builds these files in one unit with this one.
#include "dr_pixl_occ_query.cpp"
