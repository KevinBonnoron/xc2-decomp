#include "dr/dr_pixl_deferred.h"

#include <math.h>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_shd_pxl_wrk_tex.h"
#include "dr/dr_mdo_texture_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_histgram.h"
#include "dr/dr_pixl_post_obj_tone_map.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_man.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_pixl_shadow_obj_dir.h"
#include "dr/dr_pixl_shadow_raytrace.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_lgt_clustered.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_state.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

DrPixlDeferred::DrPixlDeferred(DrMan *man, DrPixlMan *pixlMan) : unknown00(nullptr), m_drMan(man), m_drPixlMan(pixlMan), m_temporalInputShadowMap(nullptr) {
  m_drShdMan = man->m_drShdMan;
  m_temporalInputShadowMap = new (man->unknown0c) DrPixlRenderTarget(m_drMan);
  m_temporalInputShadowMap->setTextureInfo(1.0f, 1.0f, DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(0));
  for (int i = 0; i < 2; i++) {
    unknown28[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown38 = 1;
  unknown3a = 1;
}

DrPixlDeferred::~DrPixlDeferred() {
  MTL_SAFE_DELETE(m_temporalInputShadowMap);
  MTL_SAFE_DELETE(unknown28[0]);
  MTL_SAFE_DELETE(unknown28[1]);
}

void DrPixlDeferred::shadowCharacterRender() {
  DrPixlShadowMan *shadowMan = m_drPixlMan->unknown7f0->m_drPixlShadowMan;
  DrMdlMan *mdlMan = shadowMan->m_drMan->m_drMdlMan;
  for (int i = 0; i < shadowMan->unknown8900; i++) {
    if (shadowMan->unknown0000[i]->dispChk() && shadowMan->unknown0000[i]->unknown4c == 0) {
      mdlMan->shadowRender(shadowMan->unknown0000[i]);
    }
  }
}

void DrPixlDeferred::displayUpdate() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  s32 width;
  s32 height;
  if (!postParm->unknown103c) {
    width = m_drMan->unknown5b8->unknown18;
    height = m_drMan->unknown5b8->unknown1c;
  } else {
    m_drPixlMan->unknown7f0->m_drPixlPostMan->unknownf8 |= DrPixlPostMan::FLAG_UNKNOWN_19;
    width = static_cast<s32>(postParm->unknown1048 * static_cast<f32>(m_drMan->unknown5b8->unknown18));
    height = static_cast<s32>(postParm->unknown1048 * static_cast<f32>(m_drMan->unknown5b8->unknown1c));
  }
  if ((unknown38 != 0 || unknown3a != 0) && (width != unknown38 || height != unknown3a)) {
    m_temporalInputShadowMap->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(0));
    if (m_drMan->unknown120[m_drMan->unknown1c98]->unknown103c) {
      unknown28[0]->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(1));
      unknown28[1]->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(2));
    }
    unknown38 = static_cast<s16>(width);
    unknown3a = static_cast<s16>(height);
  }
}

void DrPixlDeferred::fastDeferredRender(int cate) {
  DrLightMan *lightMan = m_drMan->unknown588;
  DrShdLgtMan *shdLgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  shdLgtMan->renderBegin();
  // Ruling 8: the tail (setupBlend, setMainViewPort, resetRenderTarget) is written in both paths (function at 0x710083967c). With one shared tail after the if, GVN partial redundancy
  // elimination turns `this + 24` into a phi (an extra add and branch: 106 instructions measured again, the game has 104); two tails are merged later.
  if (m_drMan->unknown1d6e) {
    DrAPGxType::setupBlend(0);
    m_drPixlMan->setMainViewPort();
    m_drPixlMan->resetRenderTarget();
    return;
  }
  shadowLightRender();
  if (!m_drMan->unknown1d78) {
    shdLgtMan->m_drShdLgtClustered->render(shdLgtMan, lightMan);
  }
  shdLgtMan->setupLgtBuff();
  shdLgtMan->m_hybridLight->render(shdLgtMan, lightMan);
  m_drPixlMan->endDeferredRenderTarget();
  DrAPGxType::setupBlend(0);
  m_drPixlMan->setMainViewPort();
  m_drPixlMan->resetRenderTarget();
}

void DrPixlDeferred::shadowLightRender() {
  if (m_drMan->unknown1d7a || m_drMan->unknown588->unknown160 <= 0.0f) {
    return;
  }
  DrPixlShadowMan *shadowMan = m_drPixlMan->unknown7f0->m_drPixlShadowMan;
  DrMdlMan *mdlMan = shadowMan->m_drMan->m_drMdlMan;
  for (int i = 0; i < shadowMan->unknown8900; i++) {
    if (shadowMan->unknown0000[i]->dispChk() && shadowMan->unknown0000[i]->unknown4c != 0) {
      if (mdlMan->shadowRender(shadowMan->unknown0000[i])) {
        shadowMan->unknown0000[i]->renderLight();
      } else {
        shadowMan->unknown0000[i]->stockTile();
      }
    }
  }
}

bool DrPixlDeferred::shadowTexRender(int cate) {
  if (m_drMan->unknown1d7a || m_drMan->unknown588->unknown160 <= 0.0f || !m_drMan->unknown588->unknown1b9) {
    return false;
  }
  shadowCharacterRender();
  shadowBuffBegin();
  if (m_drPixlMan->m_drPixlShadowCacheMan->isShadowMap() && cate == 0) {
    shadowBuffCacheRender();
  } else if (!shadowBuffDefRender()) {
    m_temporalInputShadowMap->clearTexture(mm::Col4::white, static_cast<GrlClaerMask>(0xf));
  }
  m_temporalInputShadowMap->setColorInvalidate();
  return true;
}

bool DrPixlDeferred::shadowBuffDefRender() {
  DrLightMan *lightMan = m_drMan->unknown588;
  if (lightMan->unknown160 <= 0.0f) {
    return false;
  }
  DrPixlShadowMan *shadowMan = m_drPixlMan->unknown7f0->m_drPixlShadowMan;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  bool isFullScreen = m_drMan->m_drMdlMan->unknown230->unknown07;
  DrPixlShadowObjDir *shadow = shadowMan->m_addShadowObj;
  bool isRaytrace = postParm->m_shwRaytrace;
  if (postParm->m_charDirShadow && shadow != nullptr) {
    if ((shadow->unknown50 & DrPixlShadowObj::FLAG_UNKNOWN_0) == 0 && !isRaytrace && !isFullScreen) {
      return false;
    }
  } else if (!isRaytrace && !isFullScreen) {
    return false;
  }
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getShadowShdObj(2);
  u32 fullScreen = isFullScreen ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_FULL_SCREEN_SHADOW"), fullScreen);
  u32 raytrace = isRaytrace ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_RAYTRACE_SHADOW"), raytrace);
  DrAPGxType::setupCullingOff();
  DrAPGxType::setupBlend(0);
  m_temporalInputShadowMap->setRenderTarget();
  shdList->bindQuadsTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 projInvOffset = uniform.unknown001("gProjInv");
  u32 shInvOffset = uniform.unknown001("gShInv");
  u32 depValOffset = uniform.unknown001("gDepVal");
  uniform.setMat44SetMat44(projInvOffset, viewWork->unknown1c0);
  {
    mm::Col4 depVal = postParm->unknown103c ? mm::Col4(-1.0f, 0.0f, 0.0f, 0.0f) : mm::Col4(-0.125f, -31.875f, -8128.125f, 0.0f);
    uniform.setF32SetVec4(depValOffset, &depVal.r);
  }
  {
    f32 shInv[4] = {lightMan->unknown160, 1.0f - lightMan->unknown160, 0.0f, 0.0f};
    uniform.setF32SetVec4(shInvOffset, shInv);
  }
  int depthLocation = shader->unknown001()->getTextureLocation("gTDep");
  DrPixlPostMan *postMan = m_drPixlMan->unknown7f0->m_drPixlPostMan;
  apCache->beginTexSampling(2, 0);
  if (postParm->unknown103c) {
    apCache->setTexture(*postMan->getDownDepth()->unknown70, depthLocation);
  } else {
    apCache->setTexture(*m_drPixlMan->unknown7f0->unknown00[4][0]->unknown70, depthLocation);
  }
  int etcLocation = shader->unknown001()->getTextureLocation("gTEtc");
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*m_drPixlMan->unknown7f0->unknown00[1][0]->unknown70, etcLocation);
  if (shadow != nullptr) {
    int shadowLocation = shader->unknown001()->getTextureLocation("shw0");
    apCache->beginBorderWhite();
    apCache->setTexture(*shadow->m_mdoShdPxlWrkTex->unknown128, shadowLocation);
    u32 matOffset = uniform.unknown001("gMat0");
    u32 ofsOffset = uniform.unknown001("gOfs0[0]");
    uniform.setMat44SetMat44(matOffset, shadow->unknown120);
    f32 invSize = 1.0f / shadow->m_mdoShdPxlWrkTex->unknown800;
    f32 half = invSize * 0.5f;
    f32 negHalf = invSize * -0.5f;
    f32 ofs[4][4] = {{half, half, 0.0f, postParm->unknown1040 * 100.0f}, {half, negHalf, 0.0f, postParm->unknown1044 * 100.0f}, {negHalf, negHalf, 0.0f, 0.0f}, {negHalf, half, 0.0f, 0.0f}};
    uniform.setF32SetF32Array(ofsOffset, ofs[0], 16);
  }
  if (isRaytrace) {
    int raytraceLocation = shader->unknown001()->getTextureLocation("gTRaytraceShadow");
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlShadowRaytrace->getScreenSpaceShadow(), raytraceLocation);
  }
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  return true;
}

// Inferred role: scroll of the cloud shadow; original name unknown.
static f32 unknown090[2];

// Inferred role: orthographic projection; original name unknown.
static inline void unknown093(mm::Mat44 &matrix, f32 left, f32 right, f32 bottom, f32 top, f32 nearClip, f32 farClip) {
  matrix = mm::Mat44(2.0f / (right - left),
                     0.0f,
                     0.0f,
                     0.0f,
                     0.0f,
                     2.0f / (top - bottom),
                     0.0f,
                     0.0f,
                     0.0f,
                     0.0f,
                     -2.0f / (farClip - nearClip),
                     0.0f,
                     -(left + right) / (right - left),
                     -(top + bottom) / (top - bottom),
                     -(farClip + nearClip) / (farClip - nearClip),
                     1.0f);
}

void DrPixlDeferred::shadowBuffCacheRender() {
  DrLightMan *lightMan = m_drMan->unknown588;
  if (!(lightMan->unknown160 <= 0.0f)) {
    DrPixlShadowCacheMan *cacheMan = m_drPixlMan->m_drPixlShadowCacheMan;
    DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
    DrAPGxType::setupCullingOff();
    DrAPGxType::setupBlend(0);
    m_temporalInputShadowMap->setRenderTarget();
    DrAPCache *apCache = m_drMan->m_drAPCache;
    DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
    bool isFullScreen = m_drMan->m_drMdlMan->unknown230->unknown07;
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    bool isCharShadow = false;
    DrPixlShadowObjDir *charShadow = m_drPixlMan->unknown7f0->m_drPixlShadowMan->m_addShadowObj;
    if (postParm->m_charDirShadow && charShadow != nullptr) {
      isCharShadow = charShadow->unknown50 & 1;
    }
    DrShdDataObj *shader = shdList->getShadowShdObj(1);
    u32 valueFullScreenShadow = isFullScreen ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_FULL_SCREEN_SHADOW"), valueFullScreenShadow);
    bool isDistAlpha = m_drMan->unknown120[m_drMan->unknown1c98]->unknown3a4;
    u32 valueDistAlpha = isDistAlpha ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_DIST_ALPHA"), valueDistAlpha);
    u32 valueCharShadow = isCharShadow ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_CHAR_SHADOW"), valueCharShadow);
    grlib::CGLibTextureBuffer *cloudTexture = m_drMan->m_drMdlMan->m_drMdoTextureMan->getTextureID(0);
    bool isCloudParm = postParm->unknown3a5;
    bool isCloudShadow = cloudTexture != nullptr && isCloudParm;
    u32 valueCloudShadow = isCloudShadow ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_CLOUD_SHADOW"), valueCloudShadow);
    bool isRaytrace = m_drMan->unknown120[m_drMan->unknown1c98]->m_shwRaytrace;
    u32 valueRaytraceShadow = isRaytrace ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_RAYTRACE_SHADOW"), valueRaytraceShadow);
    shdList->bindQuadsTex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int depthLocation = shader->unknown001()->getTextureLocation("gTDep");
    int shadow1Location = shader->unknown001()->getTextureLocation("shw1");
    int shadow2Location = shader->unknown001()->getTextureLocation("shw2");
    int shadow3Location = shader->unknown001()->getTextureLocation("shw3");
    int etcLocation = shader->unknown001()->getTextureLocation("gTEtc");
    int stencilLocation = shader->unknown001()->getTextureLocation("gTStencil");
    u32 gProjInv = uniform.unknown001("gProjInv");
    u32 gMat1 = uniform.unknown001("gMat1");
    u32 gMat2 = uniform.unknown001("gMat2");
    u32 gMat3 = uniform.unknown001("gMat3");
    u32 gOfs1 = uniform.unknown001("gOfs1[0]");
    u32 gOfs2 = uniform.unknown001("gOfs2[0]");
    u32 gOfs3 = uniform.unknown001("gOfs3");
    u32 gShInv = uniform.unknown001("gShInv");
    u32 gDepVal = uniform.unknown001("gDepVal");
    u32 gFullUVOfs = uniform.unknown001("gFullUVOfs");
    u32 gDistAlpha = uniform.unknown001("gDistAlpha[0]");
    u32 gShwTexSize = uniform.unknown001("gShwTexSize[0]");
    uniform.setMat44SetMat44(gProjInv, viewWork->unknown3c0);
    mm::Vec4 fullUvOfs = mm::Vec4::zero;
    if (postParm->unknown103c) {
      fullUvOfs.x = -0.5f / static_cast<f32>(m_drMan->unknown5b8->unknown18);
      fullUvOfs.y = -0.5f / static_cast<f32>(m_drMan->unknown5b8->unknown1c);
    }
    uniform.setVec4SetVec4(gFullUVOfs, fullUvOfs);
    f32 values[16];
    // Ruling 8: the offsets of the two caches are written apart. The game reads unknown5858 after the first two stores for the first one and before them for the second:
    // a loop or a shared helper keeps at least 4 rows different in one of them.
    {
      const DrPixlShadowCacheMan::SHCACHE_WORK_TBL &work = cacheMan->m_SHCACHE_WORK_TBL[0];
      f32 invSize = 1.0f / static_cast<f32>(work.unknown5854);
      f32 half = invSize * 0.5f;
      f32 negHalf = invSize * -0.5f;
      values[0] = half;
      values[1] = half;
      values[2] = -work.unknown5858;
      values[3] = 0.0f;
      values[4] = half;
      values[5] = negHalf;
      values[6] = -work.unknown5858;
      values[7] = 0.0f;
      values[8] = negHalf;
      values[9] = negHalf;
      values[10] = -work.unknown5858;
      values[11] = 0.0f;
      values[12] = negHalf;
      values[13] = half;
      values[14] = -work.unknown5858;
      values[15] = 0.0f;
      uniform.setF32SetF32Array(gOfs1, values, 16);
    }
    {
      const DrPixlShadowCacheMan::SHCACHE_WORK_TBL &work = cacheMan->m_SHCACHE_WORK_TBL[1];
      f32 offset = -work.unknown5858;
      f32 invSize = 1.0f / static_cast<f32>(work.unknown5854);
      f32 half = invSize * 0.5f;
      f32 negHalf = invSize * -0.5f;
      values[0] = half;
      values[1] = half;
      values[2] = offset;
      values[3] = 0.0f;
      values[4] = half;
      values[5] = negHalf;
      values[6] = offset;
      values[7] = 0.0f;
      values[8] = negHalf;
      values[9] = negHalf;
      values[10] = offset;
      values[11] = 0.0f;
      values[12] = negHalf;
      values[13] = half;
      values[14] = offset;
      values[15] = 0.0f;
      uniform.setF32SetF32Array(gOfs2, values, 16);
    }
    if (postParm->unknown103c) {
      values[0] = -1.0f;
      values[1] = 0.0f;
      values[2] = 0.0f;
    } else {
      values[0] = -0.125f;
      values[1] = -31.875f;
      values[2] = -8128.125f;
    }
    values[3] = 0.0f;
    uniform.setF32SetVec4(gDepVal, values);
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = -cacheMan->m_SHCACHE_WORK_TBL[2].unknown5858;
    values[3] = 0.0f;
    uniform.setF32SetVec4(gOfs3, values);
    values[0] = lightMan->unknown160;
    values[1] = 1.0f - lightMan->unknown160;
    values[2] = 0.0f;
    values[3] = 0.0f;
    uniform.setF32SetVec4(gShInv, values);
    uniform.setMat44SetMat44(gMat1, cacheMan->m_SHCACHE_WORK_TBL[0].unknown58b0);
    uniform.setMat44SetMat44(gMat2, cacheMan->m_SHCACHE_WORK_TBL[1].unknown58b0);
    uniform.setMat44SetMat44(gMat3, cacheMan->m_SHCACHE_WORK_TBL[2].unknown58b0);
    f32 distScaleX = postParm->unknown1040;
    f32 distScaleY = postParm->unknown1044;
    if (!isCharShadow) {
      values[0] = 0.0f;
      values[1] = 0.0f;
    } else {
      values[0] = distScaleX * 100.0f;
      values[1] = distScaleY * 100.0f;
    }
    for (int i = 0; i < 3; i++) {
      values[(i + 1) * 4] = distScaleX * postParm->unknown364.unknown00[i] * 0.5f;
      values[(i + 1) * 4 + 1] = distScaleY * postParm->unknown364.unknown00[i] * 0.5f;
    }
    uniform.setF32SetF32Array(gDistAlpha, values, 16);
    if (isCharShadow) {
      values[0] = charShadow->m_mdoShdPxlWrkTex->unknown128->getWidth();
      values[1] = charShadow->m_mdoShdPxlWrkTex->unknown128->getHeight();
    } else {
      values[0] = 0.0f;
      values[1] = 0.0f;
    }
    values[2] = cacheMan->m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.unknown128->getWidth();
    values[3] = cacheMan->m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.unknown128->getHeight();
    values[4] = cacheMan->m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.unknown128->getWidth();
    values[5] = cacheMan->m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.unknown128->getHeight();
    values[6] = cacheMan->m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.unknown128->getWidth();
    values[7] = cacheMan->m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.unknown128->getHeight();
    uniform.setF32SetF32Array(gShwTexSize, values, 8);
    DrPixlPostMan *postMan = m_drPixlMan->unknown7f0->m_drPixlPostMan;
    apCache->beginTexSampling(2, 0);
    if (postParm->unknown103c) {
      apCache->setTexture(*postMan->unknownc0[DrMan::s_nDblIdx]->unknown70, depthLocation);
    } else {
      apCache->setTexture(*m_drPixlMan->unknown7f0->unknown00[4][0]->unknown70, depthLocation);
    }
    if (isDistAlpha) {
      apCache->beginBorderWhite();
    } else {
      apCache->beginDepthCompare();
    }
    apCache->setTexture(*cacheMan->m_SHCACHE_WORK_TBL[0].m_cGLibDepthTarget.unknown128, shadow1Location);
    apCache->setTexture(*cacheMan->m_SHCACHE_WORK_TBL[1].m_cGLibDepthTarget.unknown128, shadow2Location);
    apCache->setTexture(*cacheMan->m_SHCACHE_WORK_TBL[2].m_cGLibDepthTarget.unknown128, shadow3Location);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*m_drPixlMan->unknown7f0->unknown00[1][0]->unknown70, etcLocation);
    apCache->setTexture(*m_drPixlMan->unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown130, stencilLocation);
    if (isCharShadow) {
      int shadow0Location = shader->unknown001()->getTextureLocation("shw0");
      u32 gMat0 = uniform.unknown001("gMat0");
      u32 gOfs0 = uniform.unknown001("gOfs0[0]");
      apCache->beginBorderWhite();
      apCache->setTexture(*charShadow->m_mdoShdPxlWrkTex->unknown128, shadow0Location);
      uniform.setMat44SetMat44(gMat0, charShadow->unknown120);
      f32 invSize = 1.0f / charShadow->m_mdoShdPxlWrkTex->unknown800;
      f32 half = invSize * 0.5f;
      f32 negHalf = invSize * -0.5f;
      values[0] = half;
      values[1] = half;
      values[2] = 0.0f;
      values[3] = 0.0f;
      values[4] = half;
      values[5] = negHalf;
      values[6] = 0.0f;
      values[7] = 0.0f;
      values[8] = negHalf;
      values[9] = negHalf;
      values[10] = 0.0f;
      values[11] = 0.0f;
      values[12] = negHalf;
      values[13] = half;
      values[14] = 0.0f;
      values[15] = 0.0f;
      uniform.setF32SetF32Array(gOfs0, values, 16);
    }
    if (isCloudShadow) {
      u32 gCloudParam = uniform.unknown001("gCloudParam");
      u32 gMatCloudShadow = uniform.unknown001("gMatCloudShadow");
      int cloudLocation = shader->unknown001()->getTextureLocation("gTCloudShadow");
      mm::Mat44 matrix;
      memcpy(&matrix, &viewWork->unknown00, sizeof(mm::Mat44));
      mm::Vec3 position(0.0f, 1000.0f, 0.0f);
      mm::Mat44 view;
      view.unknown030(position, position + -mm::Vec3::unitY * 100.0f, 1.5707964f);
      matrix.unknown009(matrix, view);
      f32 extent = postParm->unknown3ac;
      mm::Mat44 ortho;
      unknown093(ortho, extent, -extent, -extent, extent, extent, 10000.0f);
      matrix.unknown009(matrix, ortho);
      uniform.setMat44SetMat44(gMatCloudShadow, matrix);
      mm::Vec4 cloudParam = mm::Vec4::zero;
      cloudParam.x = postParm->unknown3a8;
      f32 speed = postParm->unknown3b4 * (1.0f / (extent + extent)) * 0.033333335f * m_drMan->m_glbSpd;
      f32 angle = postParm->unknown3b0 * mm::DEG_TO_RAD;
      unknown090[0] += speed * cosf(angle);
      unknown090[1] += speed * sinf(angle);
      if (fabsf(unknown090[0]) > 1.0f) {
        double integral;
        unknown090[0] = modf(unknown090[0], &integral);
      }
      if (fabsf(unknown090[1]) > 1.0f) {
        double integral;
        unknown090[1] = modf(unknown090[1], &integral);
      }
      cloudParam.y = unknown090[0];
      cloudParam.z = unknown090[1];
      uniform.setF32SetVec4(gCloudParam, &cloudParam.x);
      apCache->beginTexSampling(0, 1);
      apCache->setTexture(*cloudTexture, cloudLocation);
    }
    if (isRaytrace) {
      int raytraceLocation = shader->unknown001()->getTextureLocation("gTRaytraceShadow");
      apCache->beginTexSampling(2, 0);
      apCache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlShadowRaytrace->getScreenSpaceShadow(), raytraceLocation);
    }
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
  }
}

void DrPixlDeferred::debugRender() {
  s32 width = static_cast<s32>(m_drMan->unknown5b8->unknown28 * 0.25f);
  s32 height = static_cast<s32>(m_drMan->unknown5b8->unknown2c * 0.25f);
  s32 y = height * 2;
  getTemporalInputShadowMap()->debugRender(0, y, width, height, false, false, 1.0f, true);
  const DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown103c && postParm->unknown103d) {
    s32 x = width + 1;
    getTemporalHistoryShadowMap()->debugRender(x, y, width, height, false, false, 1.0f, true);
    getTemporalOutputShadowMap()->debugRender(x * 2, y, width, height, false, false, 1.0f, true);
  }
}

void DrPixlDeferred::globalIBLRender() {
  DrShdLgtMan *lgtMan = m_drMan->m_drShdMan->m_drShdLgtMan;
  lgtMan->m_drShdLgtGlobalIBL->render(lgtMan);
}

void DrPixlDeferred::shadowBuffBegin() { DrAPGxType::setupStencilTest(false, false, 7, false, 0, 0, 2, 0, 0, 0); }

void DrPixlDeferred::shadowBuffClear() { m_temporalInputShadowMap->clearTexture(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f), static_cast<GrlClaerMask>(0xf)); }

grlib::CGLibTextureBuffer *DrPixlDeferred::getShadowMapTexture() const {
  if (m_drMan->unknown1d7a || !m_drMan->unknown588->unknown1b9 || m_drMan->unknown588->unknown160 <= 0.0f) {
    return m_drMan->m_drPixlMan->unknown838->unknown70;
  }
  const DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (parm->unknown103c && parm->unknown103d) {
    return getTemporalOutputShadowMap()->unknown70;
  }
  return m_temporalInputShadowMap->unknown70;
}

DrPixlRenderTarget *DrPixlDeferred::getTemporalInputShadowMap() { return m_temporalInputShadowMap; }

DrPixlRenderTarget *DrPixlDeferred::getTemporalOutputShadowMap() { return unknown28[DrMan::s_nDblIdx]; }

DrPixlRenderTarget *DrPixlDeferred::getTemporalOutputShadowMap() const { return unknown28[DrMan::s_nDblIdx]; }

DrPixlRenderTarget *DrPixlDeferred::getTemporalHistoryShadowMap() { return unknown28[DrMan::s_nDblStockIdx]; }

void DrPixlDeferred::lastDeferredRender() {
  lgtCalcRender();
  m_drPixlMan->endGBuffTexture();
  DrPixlPostMan *postMan = m_drPixlMan->unknown7f0->m_drPixlPostMan;
  if (postMan->m_drPixlPostObjToneMap != nullptr) {
    postMan->m_drPixlPostObjToneMap->fastRender();
  }
  if (postMan->m_drPixlPostObjHistgram != nullptr) {
    postMan->m_drPixlPostObjHistgram->render();
  }
  DrAPGxType::setupBlend(0);
  m_drPixlMan->setMainViewPort();
  m_drPixlMan->resetRenderTarget();
  if (m_drPixlMan->unknown7f0->unknown1d8 & 2) {
    DrAPGxType::setupScreenQuads(false);
    m_drPixlMan->setMainRenderTarget();
    m_drPixlMan->toneMapRender(false);
  }
}

void DrPixlDeferred::lgtCalcRender() {
  DrPixlMan *pixlMan = m_drPixlMan;
  pixlMan->unknown858 = 6;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*pixlMan->unknown7f0->unknown00[5][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterRenderTarget(*pixlMan->unknown7f0->unknown00[6][0], grlib::GRL_MRT_TYPE_UNKNOWN_1);
  DrPixlRenderTarget **row = pixlMan->unknown7f0->unknown00[9];
  grlib::CGLibState::setRegisterRenderTarget(*row[DrMan::s_nDblIdx], grlib::GRL_MRT_TYPE_UNKNOWN_2);
  grlib::CGLibState::setRegisterDepthTarget(*pixlMan->unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
  DrAPGxType::setupCullingOff();
  DrAPGxType::setupBlend(7);
  pixlMan = m_drPixlMan;
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(*pixlMan->unknown7f0->unknown00[5][0], grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*pixlMan->unknown7f0->unknown1a0[DrMan::s_nDblIdx]->unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlDeferred::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  unknown38 = 0;
  unknown3a = 0;
  if (postParm->unknownfe4 == 3) {
    unknown28[0]->releaseTexture();
    unknown28[1]->releaseTexture();
  } else {
    unknown28[DrMan::s_nDblIdx]->releaseTexture();
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  m_temporalInputShadowMap->releaseTexture();
}

void DrPixlDeferred::resetColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  unknown38 = 0;
  unknown3a = 0;
  s32 width;
  s32 height;
  if (!postParm->unknown103c) {
    width = m_drMan->unknown5b8->unknown18;
    height = m_drMan->unknown5b8->unknown1c;
  } else {
    m_drPixlMan->unknown7f0->m_drPixlPostMan->unknownf8 |= DrPixlPostMan::FLAG_UNKNOWN_19;
    width = static_cast<s32>(postParm->unknown1048 * static_cast<f32>(m_drMan->unknown5b8->unknown18));
    height = static_cast<s32>(postParm->unknown1048 * static_cast<f32>(m_drMan->unknown5b8->unknown1c));
  }
  if (postParm->unknown103c) {
    if (postParm->unknownfe4 == 3) {
      unknown28[0]->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(1));
      unknown28[1]->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(2));
    } else {
      u32 index = DrMan::s_nDblIdx;
      unknown28[index]->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(index + 1));
    }
  }
  if (postParm->unknownfe4 == 3) {
    unknown38 = static_cast<s16>(width);
    unknown3a = static_cast<s16>(height);
  }
  if (postParm->unknownfe4 != 2) {
    m_temporalInputShadowMap->setTextureInfo(static_cast<f32>(width), static_cast<f32>(height), DrPixlFormat::s_DirShadowFormat, true, DrPixlMemMan::get()->unknown900(0));
  } else {
    unknown38 = static_cast<s16>(width);
    unknown3a = static_cast<s16>(height);
  }
}

} // namespace ml
