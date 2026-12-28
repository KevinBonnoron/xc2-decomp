#include "dr/dr_pixl_post_obj_3d_lut.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_volume.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_res_filter_data.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_volume.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_mat44.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {
class DrPixlPostMan;
class DrPixlRenderTarget;

DrPixlPostObj3dLut::DrPixlPostObj3dLut(DrMan *man, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(man, pixlMan, postMan), unknown18(false) {
  unknown20[0] = new (man->unknown0c) DrPixlRenderVolume(m_drMan);
  unknown20[0]->setTextureInfo(16.0f, 16.0f, 16.0f, GRL_SURFACE_FORMAT_UNKNOWN_37, false, 0);
  unknown20[1] = new (m_drMan->unknown0c) DrPixlRenderVolume(m_drMan);
  unknown20[1]->setTextureInfo(16.0f, 16.0f, 16.0f, GRL_SURFACE_FORMAT_UNKNOWN_37, false, 0);
}

DrPixlPostObj3dLut::~DrPixlPostObj3dLut() {
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderVolume, unknown20[0]);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderVolume, unknown20[1]);
}

void DrPixlPostObj3dLut::update() {}

void DrPixlPostObj3dLut::render(bool isFirst, bool isSecond) {
  render_applyLUT(isFirst, isSecond);
  unknown18 = false;
}

void DrPixlPostObj3dLut::renderLUT() {
  render_updateLUT();
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  unknown18 = true;
}

void DrPixlPostObj3dLut::render_updateLUT() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 farRatio = postParm->unknown298;
  DrResFilterData *filterData = m_drMan->m_drResFilterData;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  f32 nearRatio = postParm->unknown294;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  grlib::CGLibRenderVolume *nearVolume = unknown20[0];
  grlib::CGLibRenderVolume *farVolume = unknown20[1];
  shdList->bindQuadsTex();
  DrShdDataObj *shader = shdList->getPostShdObj(0x4b);
  shader->setupShader(0u);
  int curNear = shader->unknown001()->getTextureLocation("t3dCurNear");
  int curFar = shader->unknown001()->getTextureLocation("t3dCurFar");
  int oldNear = shader->unknown001()->getTextureLocation("t3dOldNear");
  int oldFar = shader->unknown001()->getTextureLocation("t3dOldFar");
  grlib::CGLibTextureBuffer *curNearTexture = filterData->findFilterTexture(postParm->unknown26c);
  grlib::CGLibTextureBuffer *curFarTexture = filterData->findFilterTexture(postParm->unknown278);
  grlib::CGLibTextureBuffer *oldNearTexture = filterData->findFilterTexture(postParm->unknown28c);
  grlib::CGLibTextureBuffer *oldFarTexture = filterData->findFilterTexture(postParm->unknown290);
  apCache->begin3DTexturePointSampling();
  apCache->setTexture(*curNearTexture, curNear);
  apCache->setTexture(*curFarTexture, curFar);
  apCache->setTexture(*oldNearTexture, oldNear);
  apCache->setTexture(*oldFarTexture, oldFar);
  if (farRatio < 1.0f) {
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setMrtBlend(3, GRL_LOGIC_TYPE_UNKNOWN_3);
  } else {
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  }
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 offset = uniform.unknown001("ratio");
  for (u32 slice = 0; slice < nearVolume->unknown8c; slice++) {
    if (slice != 0) {
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
    }
    f32 ratio[4];
    ratio[0] = farRatio;
    ratio[1] = (static_cast<f32>(slice) + 0.5f) / static_cast<f32>(nearVolume->unknown8c);
    ratio[2] = nearRatio;
    ratio[3] = 0.0f;
    uniform.setF32SetVec4(offset, ratio);
    uniform.updateData();
    uniform.setUniformBlock();
    nearVolume->setRenderTarget(slice, *farVolume);
    shdList->renderQuads();
  }
}

// Inferred role: tells whether the near and far lookup tables need no blend because both ends are the same tables.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build
// gives a symbol. Used by DrPixlPostObj3dLut::render_applyLUT (0x7100852e54). Forms tried without it: one `||` condition, two `if`, a nested `if` and a
// factored condition (387 to 396 instructions against 395, with wrong branch targets).
static bool isSameLUT(int near, int far, f32 farRatio, int oldFar, int oldNear) {
  if (near == far) {
    return farRatio == 1.0f && oldNear == oldFar;
  }
  return false;
}

void DrPixlPostObj3dLut::render_applyLUT(bool isFirst, bool isSecond) {
  m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_8);
  DrResFilterData *filterData = m_drMan->m_drResFilterData;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  shdList->bindQuadsTex();
  f32 farRatio = postParm->unknown298;
  f32 nearRatio = postParm->unknown294;
  bool isBlend = true;
  if ((farRatio == 1.0f && nearRatio >= 1.0f && postParm->unknown26c == postParm->unknown278) ||
      isSameLUT(postParm->unknown26c, postParm->unknown278, farRatio, postParm->unknown290, postParm->unknown28c)) {
    isBlend = false;
  }
  DrShdDataObj *shader = shdList->getPostShdObj(0x19);
  int depthIndex = isFirst ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("DEP"), depthIndex);
  int srgbIndex = isSecond ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("SRGB"), srgbIndex);
  int transIndex = isBlend ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("TRANS_Z"), transIndex);
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  if (isBlend) {
    setShader3DTextureTransZ(shader, *unknown20[0]->unknown70, *unknown20[1]->unknown70);
    u32 zcoeffOffset = uniform.unknown001("zcoeff");
    f32 start = postParm->unknown27c;
    f32 end = postParm->unknown280;
    if (end <= start - 1.0e-6f) {
      end = start + 1.0e-6f;
    }
    f32 zcoeff[4];
    zcoeff[0] = start;
    zcoeff[1] = 1.0f / (end - start);
    zcoeff[2] = postParm->unknown284;
    zcoeff[3] = postParm->unknown288;
    uniform.setF32SetVec4(zcoeffOffset, zcoeff);
  } else {
    setShader3DTexture(shader, *unknown20[0]->unknown70);
  }
  u32 scaleOffset = uniform.unknown001("gScal");
  int s0Location = shader->unknown001()->getTextureLocation("s0");
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  if (isBlend || isFirst) {
    if (isFirst) {
      setUVScale_UB(uniform, shader, m_drPixlMan->unknown7f0->unknown138, true, s0Location, scaleOffset);
      DrAPGxType::setupDepthContl(true, true, 7);
    } else {
      setUVScale_UB(uniform, shader, m_drPixlMan->unknown7f0->unknown138, false, s0Location, scaleOffset);
    }
    DrPixlRenderTarget *depth = postParm->m_TMAAOn ? m_drPixlMan->getPixlObj(13) : m_drPixlMan->getPixlObj(4);
    int depthLocation = shader->unknown001()->getTextureLocation("dep");
    u32 uvsclOffset = uniform.unknown001("uvscl");
    setUVScale_UB(uniform, shader, depth, true, depthLocation, uvsclOffset);
  } else {
    setUVScale_UB(uniform, shader, m_drPixlMan->unknown7f0->unknown138, false, s0Location, scaleOffset);
  }
  f32 work[4];
  u32 depParmOffset = uniform.unknown001("deppam");
  work[0] = 1.0f / m_drMan->m_gamma;
  work[1] = viewWork->unknown180.rows[2][2];
  work[2] = viewWork->unknown180.rows[3][2];
  work[3] = 0.0f;
  uniform.setF32SetVec4(depParmOffset, work);
  u32 ratioOffset = uniform.unknown001("ratio");
  work[0] = m_drPixlMan->unknown7f0->unknown188;
  work[1] = filterData->unknown10[filterData->unknown100].unknown34;
  work[2] = 0.9375f;
  work[3] = 0.03125f;
  uniform.setF32SetVec4(ratioOffset, work);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  if (isFirst) {
    DrAPGxType::setupDepthContl(false, false, 7);
  }
  m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_8);
}

void DrPixlPostObj3dLut::debugRender() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown1074 && postParm->m_colTblOn) {
    DrResFilterData *filterData = m_drMan->m_drResFilterData;
    grlib::CGLibTextureBuffer *nearFirst = filterData->findFilterTexture(postParm->unknown26c);
    grlib::CGLibTextureBuffer *farFirst = filterData->findFilterTexture(postParm->unknown278);
    grlib::CGLibTextureBuffer *nearSecond = filterData->findFilterTexture(postParm->unknown28c);
    grlib::CGLibTextureBuffer *farSecond = filterData->findFilterTexture(postParm->unknown290);
    f32 depth = static_cast<f32>(postParm->unknown1078) * 0.0625f + 0.03125f;
    m_drPixlMan->debugRender3D(*nearFirst, 0, 0, 0x80, 0x80, depth, false);
    m_drPixlMan->debugRender3D(*farFirst, 0x81, 0, 0x80, 0x80, depth, false);
    m_drPixlMan->debugRender3D(*nearSecond, 0x103, 0, 0x80, 0x80, depth, false);
    m_drPixlMan->debugRender3D(*farSecond, 0x184, 0, 0x80, 0x80, depth, false);
    m_drPixlMan->debugRender3D(*unknown20[0]->unknown70, 0, 0x82, 0x80, 0x80, depth, false);
    m_drPixlMan->debugRender3D(*unknown20[1]->unknown70, 0x81, 0x82, 0x80, 0x80, depth, false);
  }
}

} // namespace ml
