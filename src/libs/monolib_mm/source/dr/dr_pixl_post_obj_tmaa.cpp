#include "dr/dr_pixl_post_obj_tmaa.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mtl/alloc_handle.h"

namespace ml {

// Inferred role: deletes an object and clears the pointer; original name unknown.
template <typename T> inline void unknown001(T *&object) {
  T *deleted = object;
  if (deleted != nullptr) {
    delete deleted;
    object = nullptr;
  }
}

// Inferred helper: texture location of a shader by name; original name unknown. Evidence: with the helper renderTMAA matches (637 instructions, internal linkage), as with the ten lookups written
// out (the same helper as unknown901 of dr_pixl_post_obj_motion_blur.cpp).
static int unknown903(DrShdDataObj *shader, const char *name) { return (shader->unknown38 + shader->unknown58)->getTextureLocation(name); }

DrPixlPostObjTMAA::DrPixlPostObjTMAA(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan) {
  unknown18 = 0;
  for (int i = 0; i < 2; i++) {
    unknown20[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
    m_bloomTexture[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown18 |= 1;
}

DrPixlPostObjTMAA::~DrPixlPostObjTMAA() {
  unknown001(unknown20[0]);
  unknown001(m_bloomTexture[0]);
  unknown001(unknown20[1]);
  unknown001(m_bloomTexture[1]);
}

void DrPixlPostObjTMAA::resetColorBuff() {
  f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown18);
  f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  if (m_drMan->unknown120[m_drMan->unknown1c98]->unknownfe4 == 3) {
    for (int i = 0; i < 2; i++) {
      unknown20[i]->setTextureInfo(width, height, DrPixlFormat::s_TMAAFormat, true, DrPixlMemMan::get()->getTmaaArea(i * 2));
      m_bloomTexture[i]->setTextureInfo(width, height, DrPixlFormat::s_TMAAFormat, true, DrPixlMemMan::get()->getTmaaArea(i * 2 + 1));
    }
  } else {
    u32 index = DrMan::s_nDblIdx;
    unknown20[index]->setTextureInfo(width, height, DrPixlFormat::s_TMAAFormat, true, DrPixlMemMan::get()->getTmaaArea(index << 1));
    m_bloomTexture[index]->setTextureInfo(width, height, DrPixlFormat::s_TMAAFormat, true, DrPixlMemMan::get()->getTmaaArea(index << 1 | 1));
  }
}

void DrPixlPostObjTMAA::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    unknown20[0]->releaseTexture();
    m_bloomTexture[0]->releaseTexture();
    unknown20[1]->releaseTexture();
    m_bloomTexture[1]->releaseTexture();
  } else {
    u32 index = DrMan::s_nDblIdx;
    unknown20[index]->releaseTexture();
    m_bloomTexture[index]->releaseTexture();
  }
}

void DrPixlPostObjTMAA::render() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->getTMAAOn()) {
    if ((unknown18 & 2) != 0) {
      for (s32 i = 0; i < 2; i++) {
        unknown20[i]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
        m_bloomTexture[i]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
      }
      unknown18 &= ~2;
    }
    if (postParm->unknown158) {
      unknown18 |= 1;
      m_drMan->unknown120[m_drMan->unknown1c98]->unknown158 = false;
    }
    if ((unknown18 & 1) != 0) {
      unknown18 &= ~4;
    } else {
      unknown18 |= 4;
    }
    renderTMAA();
    if ((unknown18 & 1) != 0) {
      unknown18 &= ~1;
    }
  }
}

void DrPixlPostObjTMAA::renderTMAA() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  bool isVWeight = postParm->unknown16c;
  bool isColCopyOut = postParm->unknown16d;
  DrPixlRenderTarget *target = unknown20[DrMan::s_nDblIdx];
  DrPixlRenderTarget *bloom = m_bloomTexture[DrMan::s_nDblIdx];
  DrPixlRenderTarget *depthOut = pixlMan->getPixlObj(0xd);
  DrPixlRenderTarget *velocityLenOut = pixlMan->getPixlObj(0x11);
  DrPixlRenderTarget *colorCopyOut = pixlMan->getPixlObj(0xf);
  DrPixlRenderTarget *previous = unknown20[DrMan::s_nDblIdx ^ 1];
  DrPixlRenderTarget *previousBloom = m_bloomTexture[DrMan::s_nDblIdx ^ 1];
  previous->setColorInvalidate();
  previousBloom->setColorInvalidate();
  mm::mtl::FixedVector<grlib::CGLibRenderTarget *, 5> targets;
  targets.push_back(bloom);
  targets.push_back(depthOut);
  if (isVWeight) {
    targets.push_back(velocityLenOut);
  }
  if (isColCopyOut) {
    targets.push_back(colorCopyOut);
  }
  if (targets.size() != 0) {
    target->setRenderTargetImpl(targets.begin(), targets.size(), nullptr);
  } else {
    target->setRenderTargetImpl(nullptr, 0, nullptr);
  }
  f32 width = static_cast<f32>(pixlMan->getPixlObj(5)->unknownbc);
  f32 height = static_cast<f32>(pixlMan->getPixlObj(5)->unknownc0);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x28);
  u32 execClear = (unknown18 & 1) != 0 ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("EXEC_CLEAR"), execClear);
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_DISP_ON"), 2);
  u32 vWeight = isVWeight ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_V_WEIGHT"), vWeight);
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_DEPTH_OUT"), 1);
  u32 colCopyOut = isColCopyOut ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_COL_COPY_OUT"), colCopyOut);
  u32 clampAabb = postParm->unknown16e ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_CLAMP_AABB"), clampAabb);
  u32 uniteLgtBloom = postParm->isBlm2PassExtract() ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("UNITE_LGT_BLOOM"), uniteLgtBloom);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility vsUniform(shader);
  vsUniform.setUseUniformBlock("U_VS");
  u32 val = vsUniform.unknown001("val");
  u32 projInv = vsUniform.unknown001("gProjInv");
  mm::Vec4 valValue;
  valValue.x = 1.0f;
  valValue.y = 1.0f;
  valValue.z = 0.0f;
  valValue.w = 0.0f;
  vsUniform.setF32SetVec4(val, &valValue.x);
  vsUniform.setF32SetMat44(projInv, &viewWork->unknown3c0.rows[0][0]);
  grlib::CGLibUniformEtcUtility psUniform(shader);
  psUniform.setUseUniformBlock("U_PS");
  u32 param = psUniform.unknown001("gParam[0]");
  u32 inputSize = psUniform.unknown001("gInputSize");
  u32 outputSize = psUniform.unknown001("gOutputSize");
  u32 jitter = psUniform.unknown001("gJitter");
  // The game queries gToOldView (0x71008c0a4c) and keeps no result.
  psUniform.unknown001("gToOldView");
  u32 responsiveTable = psUniform.unknown001("gResponsiveTable[0]");
  u32 blmParm = psUniform.unknown001("gBlmParm");
  u32 toViewZ = psUniform.unknown001("gToViewZ");
  u32 toDepth = psUniform.unknown001("gToDepth");
  int curHdrLocation = unknown903(shader, "gTCurHDRCalc");
  int prevHdrLocation = unknown903(shader, "gTPrevHDRCalc");
  int curBloomLocation = unknown903(shader, "gTCurBloom");
  int prevBloomLocation = unknown903(shader, "gTPrevBloom");
  int velocityLocation = unknown903(shader, "gTVelocity");
  int etcLocation = unknown903(shader, "gTEtc");
  int curDepthLocation = unknown903(shader, "gTCurDepth");
  int prevDepthLocation = unknown903(shader, "gTPrevDepth");
  int responsiveMaskLocation = unknown903(shader, "gTResponsiveMask");
  int velocityLenLocation = unknown903(shader, "gTVelocityLen");
  mm::Vec4 paramValue[2];
  paramValue[0].x = postParm->unknown144;
  paramValue[0].y = postParm->unknown148 * postParm->unknown148;
  paramValue[0].z = postParm->getToneMapOn() ? pixlMan->unknown7f0->unknown188 : 1.0f;
  paramValue[0].w = 0.0f;
  f32 strength = postParm->unknown150;
  f32 blend = mm::clamp(strength, 0.2f, 1.0f);
  paramValue[1].x = (1.0f - blend) * 0.25f;
  paramValue[1].y = blend;
  paramValue[1].z = postParm->unknown154;
  paramValue[1].w = 0.0f;
  psUniform.setF32SetVec4Array(param, &paramValue[0].x, 2);
  mm::Vec4 sizeValue;
  sizeValue.x = width;
  sizeValue.y = height;
  sizeValue.z = 1.0f / width;
  sizeValue.w = 1.0f / height;
  psUniform.setF32SetVec4(inputSize, &sizeValue.x);
  psUniform.setF32SetVec4(outputSize, &sizeValue.x);
  mm::Vec4 jitterValue;
  jitterValue.x = viewWork->unknownac0.x;
  jitterValue.y = viewWork->unknownac0.y;
  jitterValue.z = viewWork->unknownad0.x;
  jitterValue.w = viewWork->unknownad0.y;
  psUniform.setF32SetVec4(jitter, &jitterValue.x);
  f32 farClip = viewWork->unknown4cc;
  f32 nearClip = viewWork->unknown4c8;
  mm::Vec4 toViewZValue;
  toViewZValue.x = farClip - nearClip;
  toViewZValue.y = farClip * nearClip;
  toViewZValue.z = farClip;
  toViewZValue.w = 0.0f;
  psUniform.setF32SetVec4(toViewZ, &toViewZValue.x);
  mm::Vec4 toDepthValue;
  toDepthValue.x = -(farClip + nearClip) / (farClip - nearClip);
  toDepthValue.y = nearClip * -2.0f * farClip / (farClip - nearClip);
  toDepthValue.z = 0.0f;
  toDepthValue.w = 0.0f;
  psUniform.setF32SetVec4(toDepth, &toDepthValue.x);
  mm::Vec4 responsiveValue[6];
  responsiveValue[0].x = postParm->unknown160[0];
  responsiveValue[1].x = postParm->unknown160[0];
  responsiveValue[2].x = postParm->unknown160[2];
  responsiveValue[3].x = postParm->unknown160[0];
  responsiveValue[4].x = postParm->unknown160[0];
  responsiveValue[5].x = postParm->unknown160[1];
  psUniform.setF32SetVec4Array(responsiveTable, &responsiveValue[0].x, 6);
  mm::Vec4 blmValue;
  blmValue.x = pixlMan->unknown7f0->unknown188;
  blmValue.y = postParm->m_borderBlmSub;
  blmValue.z = postParm->getBorderBlmMul() * 0.33333334f;
  blmValue.w = 1.0f / pixlMan->unknown7f0->unknown188 * (1.0f / postParm->unknownc0[0]);
  psUniform.setF32SetVec4(blmParm, &blmValue.x);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*pixlMan->getPixlObj(5)->unknown70, curHdrLocation);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*previous->unknown70, prevHdrLocation);
  apCache->setTexture(*pixlMan->getPixlObj(6)->unknown70, curBloomLocation);
  apCache->setTexture(*previousBloom->unknown70, prevBloomLocation);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*pixlMan->getPixlObj(3)->unknown70, velocityLocation);
  apCache->setTexture(*pixlMan->getPixlObj(1)->unknown70, etcLocation);
  apCache->setTexture(*pixlMan->getDeactivePixlObj(0x11)->unknown70, velocityLenLocation);
  apCache->setTexture(*pixlMan->getDepthObj()->unknown128, curDepthLocation);
  apCache->setTexture(*pixlMan->getDeactivePixlObj(0xd)->unknown70, prevDepthLocation);
  apCache->setTexture(*pixlMan->getResponsiveAAMask()->unknown70, responsiveMaskLocation);
  vsUniform.updateData();
  vsUniform.setUniformBlock();
  psUniform.updateData();
  psUniform.setUniformBlock();
  m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_7);
  shdList->renderTriangle();
  m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_7);
  target->setColorInvalidate();
  if (!postParm->unknown16d) {
    renderSharpnessImpl((unknown18 & 4) != 0 ? SHARPNESS_TYPE_UNKNOWN_0 : SHARPNESS_TYPE_UNKNOWN_3);
  } else {
    m_drPixlMan->changeHDRBuff(colorCopyOut);
  }
}

void DrPixlPostObjTMAA::renderSharpness() {
  if (DrMan::getIns()->unknown1c60 == 0) {
    if ((unknown18 & 4) != 0) {
      renderSharpnessImpl(SHARPNESS_TYPE_UNKNOWN_1);
    }
    renderSharpnessImpl(SHARPNESS_TYPE_UNKNOWN_2);
  } else {
    renderSharpnessImpl(SHARPNESS_TYPE_UNKNOWN_4);
  }
}

void DrPixlPostObjTMAA::update() {}

void DrPixlPostObjTMAA::debugRender() {}

DrPixlRenderTarget *DrPixlPostObjTMAA::getBloomTexture() { return m_bloomTexture[DrMan::s_nDblIdx]; }

} // namespace ml
