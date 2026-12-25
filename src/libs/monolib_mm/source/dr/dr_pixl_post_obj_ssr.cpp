#include "dr/dr_pixl_post_obj_ssr.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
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

DrPixlPostObjSSR::DrPixlPostObjSSR(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan) {
  unknown18 = 0;
  unknown20 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (s32 i = 0; i < 2; i++) {
    m_reflectionTexture[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown38 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown18 |= 3;
  resetColorBuff();
}

DrPixlPostObjSSR::~DrPixlPostObjSSR() {
  unknown001(m_reflectionTexture[0]);
  unknown001(m_reflectionTexture[1]);
  unknown001(unknown20);
  unknown001(unknown38);
}

void DrPixlPostObjSSR::resetColorBuff() {
  f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown18);
  f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    for (s32 i = 0; i < 2; i++) {
      m_reflectionTexture[i]->setTextureInfo(width * 0.5f, height * 0.5f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[i]);
    }
  } else {
    u32 index = DrMan::s_nDblIdx;
    m_reflectionTexture[index]->setTextureInfo(width * 0.5f, height * 0.5f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[index]);
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  unknown20->setTextureInfo(width * 0.25f, height * 0.25f, DrPixlFormat::s_SsrFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[2]);
  unknown38->setTextureInfo(width * 0.25f, height * 0.25f, DrPixlFormat::s_DepthBufferFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown18c[3]);
}

void DrPixlPostObjSSR::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    m_reflectionTexture[0]->releaseTexture();
    m_reflectionTexture[1]->releaseTexture();
  } else {
    m_reflectionTexture[DrMan::s_nDblIdx]->releaseTexture();
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  unknown20->releaseTexture();
  unknown38->releaseTexture();
}

void DrPixlPostObjSSR::render() {
  if (!m_drMan->unknown120[m_drMan->unknown1c98]->getSSROn()) {
    unknown18 |= 2;
    return;
  }
  if ((unknown18 & 2) != 0) {
    unknown18 &= ~2;
    m_reflectionTexture[0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    m_reflectionTexture[1]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
  if ((unknown18 & 1) != 0) {
    m_reflectionTexture[DrMan::s_nDblIdx]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    unknown18 &= ~1;
    return;
  }
  raymarch2();
  temporalSuperSampling2();
}

// The wet parameters are written out as in DrShdLgtGlobalIBL::renderByLinkList (ruling 8: the game repeats the block inline, no call). The eight uniform offsets are written out
// (ruling 8, measured): a name table and a loop over it gives 804 instructions against the game's 801. The matrix is copied by assignment: the copy
// constructor of mm::Mat44 adds its alignment assertion, which the game does not have for it (only for `projection`).
void DrPixlPostObjSSR::raymarch2() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  DrPixlRenderTarget *target = unknown20;
  target->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  bool isQuarterDepth = m_drMan->unknown1e10;
  if (isQuarterDepth) {
    target->setRenderTarget(*m_drPixlMan->unknown7f0->unknown1c0->unknown120, *unknown38);
  } else {
    target->setRenderTarget(*unknown38);
  }
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  DrPixlPostParm *wetParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 wetFirst = wetParm->unknown1090;
  f32 wetSecond = wetParm->unknown10a0;
  bool isWet = wetFirst > 0.0f || wetSecond > 0.0f;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x47);
  u32 branchLess = isQuarterDepth ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("BRANCH_LESS"), branchLess);
  u32 reflectFarMax = postParm->unknownf84 ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("REFLECT_FAR_MAX"), reflectFarMax);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 projInv = uniform.unknown001("gProjInv");
  u32 params = uniform.unknown001("gParams");
  u32 invView = uniform.unknown001("gInvView");
  u32 screenToUv = uniform.unknown001("gScreenToUV");
  u32 proj = uniform.unknown001("gProj");
  u32 viewYVec = uniform.unknown001("gViewYVec");
  u32 toPrevScreen = uniform.unknown001("gToPrevScreen");
  u32 clipParam = uniform.unknown001("gClipParam");
  int prevHdrLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTPrevHDR");
  int downDepthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDownDepth");
  DrCalcMan *calcMan = m_drMan->m_drCalcMan;
  DrCalcViewWork *viewWork = calcMan->m_drCalcViewWork;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrPixlPostMan *postMan = pixlMan->unknown7f0->m_drPixlPostMan;
  uniform.setMat44SetMat44(projInv, viewWork->unknown3c0);
  mm::Vec4 paramsValue = mm::Vec4::zero;
  paramsValue.x = postParm->unknownf7c;
  paramsValue.y = mtRandf2(0.0f, 8.0f);
  paramsValue.z = postParm->unknownf80;
  uniform.setF32SetVec4(params, &paramsValue.x);
  uniform.setMat44SetMat34(invView, viewWork->unknown00);
  mm::Vec4 screenToUvValue(0.5f, -0.5f, 0.5f, 0.5f);
  uniform.setF32SetVec4(screenToUv, &screenToUvValue.x);
  mm::Mat44 projection = viewWork->unknown380;
  uniform.setMat44SetMat44(proj, projection);
  {
    mm::Vec4 viewYVecValue;
    mm::Vec3 viewY = viewWork->unknown460;
    viewYVecValue.x = viewY.x;
    viewYVecValue.y = viewY.y;
    viewYVecValue.z = viewY.z;
    viewYVecValue.w = 0.0f;
    uniform.setF32SetVec4(viewYVec, &viewYVecValue.x);
  }
  mm::Mat44 matrix;
  matrix = viewWork->unknown3c0;
  matrix.unknown009(matrix, viewWork->unknown00);
  matrix.unknown009(matrix, viewWork->unknown280);
  matrix.unknown009(matrix, viewWork->unknown380);
  uniform.setMat44SetMat44(toPrevScreen, matrix);
  if (isWet) {
    u32 wetOffset = uniform.unknown001("gWetParm[0]");
    f32 wetDamp = wetParm->unknown1094;
    f32 wetThird = wetParm->unknown1098;
    f32 wetScale = wetParm->unknown109c;
    wetDamp = 1.0f - wetDamp;
    if (wetDamp > 0.99f) {
      wetDamp = 0.99f;
    }
    f32 wet[8];
    wet[0] = wetFirst;
    wet[1] = wetDamp;
    wet[3] = wetFirst * wetScale;
    wet[4] = 1.25f / (1.0f - wetDamp);
    wet[2] = wetThird;
    wet[5] = wetSecond;
    wet[7] = 0.0f;
    wet[6] = 0.0f;
    uniform.setF32SetF32Array(wetOffset, wet, 8);
  }
  mm::Vec4 clip;
  clip.x = viewWork->unknown4cc - viewWork->unknown4c8;
  clip.y = viewWork->unknown4cc * viewWork->unknown4c8;
  clip.z = viewWork->unknown4cc;
  clip.w = viewWork->unknown4c8;
  uniform.setF32SetVec4(clipParam, &clip.x);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*pixlMan->unknown7f0->m_drPixlPostMan->unknownd8->unknown70, prevHdrLocation);
  apCache->beginBorderDepthMax();
  apCache->setTexture(*postMan->getDownDepth()->unknown70, downDepthLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  if (isQuarterDepth) {
    grlib::CGLibDepthCtl::setDepthControl(true, false, GRL_COMPARE_EQUAL);
  }
  shdList->renderTriangle();
  target->setColorInvalidate();
}

// The five offsets of the pixel block are written out like the other post passes (ruling 8, measured: a name table and a loop over it also gives 742 instructions here, but not in
// raymarch2, 804 against 801, so the written-out form is kept). The matrix is copied by assignment: the copy constructor of mm::Mat44 adds its alignment assertion, which the game
// does not have here.
void DrPixlPostObjSSR::temporalSuperSampling2() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_BLEND_FUNC_ONE, GRL_BLEND_FUNC_ZERO, GRL_BLEND_COMBINE_ADD, GRL_LOGIC_TYPE_COPY);
  DrPixlRenderTarget *target = m_reflectionTexture[DrMan::s_nDblIdx];
  DrPixlRenderTarget *previous = m_reflectionTexture[DrMan::s_nDblStockIdx];
  DrPixlRenderTarget *source = unknown20;
  target->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x48);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  u32 clearIndex = (unknown18 & 1) != 0 ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("EXEC_CLEAR"), clearIndex);
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_DISP_ON"), 2);
  shader->setDeclarationIdx(shader->getDeclarationOfs("RESPONSIVE"), 2);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility vsUniform(shader);
  vsUniform.setUseUniformBlock("U_VS");
  u32 val = vsUniform.unknown001("val");
  u32 projInv = vsUniform.unknown001("gProjInv");
  mm::Vec4 valVector;
  valVector.x = 1.0f;
  valVector.y = 1.0f;
  valVector.z = 0.0f;
  valVector.w = 0.0f;
  vsUniform.setF32SetVec4(val, &valVector.x);
  vsUniform.setF32SetMat44(projInv, &viewWork->unknown3c0.rows[0][0]);
  grlib::CGLibUniformEtcUtility psUniform(shader);
  psUniform.setUseUniformBlock("U_PS");
  u32 param = psUniform.unknown001("gParam");
  u32 inputSize = psUniform.unknown001("gInputSize");
  u32 outputSize = psUniform.unknown001("gOutputSize");
  u32 toPrevScreen = psUniform.unknown001("gToPrevScreen");
  u32 screenToUv = psUniform.unknown001("gScreenToUV");
  int curHdrLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCurHDRCalc");
  int prevHdrLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTPrevHDRCalc");
  int curDepthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCurDepth");
  mm::Vec4 paramVector;
  paramVector.x = postParm->getToneMapOn() ? pixlMan->unknown7f0->unknown188 : 1.0f;
  paramVector.z = 0.0f;
  paramVector.w = 0.0f;
  paramVector.y = 0.0f;
  psUniform.setF32SetVec4(param, &paramVector.x);
  mm::Vec4 input;
  input.x = static_cast<f32>(source->unknownbc);
  input.y = static_cast<f32>(source->unknownc0);
  input.z = 1.0f / input.x;
  input.w = 1.0f / input.y;
  psUniform.setF32SetVec4(inputSize, &input.x);
  mm::Vec4 output;
  output.x = static_cast<f32>(target->unknownbc);
  output.y = static_cast<f32>(target->unknownc0);
  output.z = 1.0f / output.x;
  output.w = 1.0f / output.y;
  psUniform.setF32SetVec4(outputSize, &output.x);
  mm::Mat44 matrix;
  matrix = viewWork->unknown3c0;
  matrix.unknown009(matrix, viewWork->unknown00);
  matrix.unknown009(matrix, viewWork->unknown280);
  matrix.unknown009(matrix, viewWork->unknown380);
  psUniform.setMat44SetMat44(toPrevScreen, matrix);
  psUniform.setVec4SetVec4(screenToUv, mm::Vec4(0.5f, -0.5f, 0.5f, 0.5f));
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*source->unknown70, curHdrLocation);
  apCache->setTexture(*previous->unknown70, prevHdrLocation);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown38->unknown70, curDepthLocation);
  vsUniform.updateData();
  vsUniform.setUniformBlock();
  psUniform.updateData();
  psUniform.setUniformBlock();
  shdList->renderTriangle();
  target->setColorInvalidate();
}

void DrPixlPostObjSSR::debugRender() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown489) {
    DrPixlRenderTarget *target = m_reflectionTexture[DrMan::s_nDblIdx];
    s32 width = target->unknownbc >> postParm->unknownf78;
    s32 height = target->unknownc0 >> postParm->unknownf78;
    target->debugRender(0, 0, width, height, false, true, 1.0f, true);
    unknown20->debugRender(width + 1, 0, width, height, false, true, 1.0f, true);
    unknown38->debugRender(0, height + 1, width, height, false, true, 1.0f, true);
  }
}

void DrPixlPostObjSSR::update() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (!m_drMan->m_drCalcMan->m_drCalcViewWork->unknown9aa) {
    if (m_drMan->m_autoResetScene) {
      // Measured: reading unknownf88 before the duration matches (36=36); the plain expression leaves 21 rows differing (the registers of unknownf88 and unknownf8c).
      f32 f88 = parm->unknownf88;
      f32 duration = parm->unknownf8c > 0.0f ? parm->unknownf8c * 30.0f : 1.0f;
      f32 value = f88 + m_drMan->m_glbSpd / duration;
      f32 upper = mm::min(1.0f, value);
      parm->unknownf88 = value < 0.0f ? 0.0f : upper;
      return;
    }
  } else if (m_drMan->m_autoResetScene && parm->unknownf8c > 0.0f) {
    parm->unknownf88 = 0.0f;
    return;
  }
  parm->unknownf88 = 1.0f;
}

void DrPixlPostObjSSR::setClear() { unknown18 |= 1; }

DrPixlRenderTarget *DrPixlPostObjSSR::getReflectionTexture() const { return m_reflectionTexture[DrMan::s_nDblIdx]; }

} // namespace ml
