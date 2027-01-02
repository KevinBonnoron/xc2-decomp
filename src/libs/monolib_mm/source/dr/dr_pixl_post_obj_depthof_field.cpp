#include "dr/dr_pixl_post_obj_depthof_field.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_res_filter_data.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "ml/scn.h"
#include "ml/win_view.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

// The sample offsets at 0x5c are twelve pairs around 0.5f: the game's immediates are the float sums and differences (0.5f + 0.23f is 0x3f3ae148, 0.5f - 0.23f is 0x3e8a3d70 where the literal 0.27f is
// 0x3e8a3d71; 0.5f - 0.27f is 0x3e6b851e, 0.5f +- 0.15f and 0.5f +- 0.125f likewise, stores at 0x7100855628 to 0x7100855688). The texture format is the read-only DrAPCache::TEXTYPE_FLOAT_X2
// (0x7100f84624).
DrPixlPostObjDepthofField::DrPixlPostObjDepthofField(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan), unknown50(0), unknown54(1.0f) {
  unknown18 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown20 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown28 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown30 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown38 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown40 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown48 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  resetColorBuff();
  unknown40->setTextureInfo(1.0f, 1.0f, DrAPCache::TEXTYPE_FLOAT_X2, false, 0);
  unknown5c[0] = 0.5f;
  unknown5c[1] = 0.5f;
  unknown5c[2] = 0.5f;
  unknown5c[3] = 0.5f + 0.23f;
  unknown5c[4] = 0.5f;
  unknown5c[5] = 0.5f - 0.23f;
  unknown5c[6] = 0.5f + 0.27f;
  unknown5c[7] = 0.5f;
  unknown5c[8] = 0.5f - 0.27f;
  unknown5c[9] = 0.5f;
  unknown5c[10] = 0.5f + 0.15f;
  unknown5c[11] = 0.5f;
  unknown5c[12] = 0.5f + 0.15f;
  unknown5c[13] = 0.5f + 0.125f;
  unknown5c[14] = 0.5f + 0.15f;
  unknown5c[15] = 0.5f - 0.125f;
  unknown5c[16] = 0.5f - 0.15f;
  unknown5c[17] = 0.5f;
  unknown5c[18] = 0.5f - 0.15f;
  unknown5c[19] = 0.5f + 0.125f;
  unknown5c[20] = 0.5f - 0.15f;
  unknown5c[21] = 0.5f - 0.125f;
  unknown5c[22] = 0.5f;
  unknown5c[23] = 0.5f;
  unknown58 = true;
  unknown59 = false;
}

DrPixlPostObjDepthofField::~DrPixlPostObjDepthofField() {
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown18);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown20);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown28);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown30);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown38);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown48);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown40);
}

void DrPixlPostObjDepthofField::update() {
  s32 pixlLv = m_drMan->unknown120[m_drMan->unknown1c98]->m_dofPixlLv;
  if (unknown50 != pixlLv) {
    unknown50 = pixlLv;
    if (pixlLv == 0) {
      unknown54 = 1.0f;
    } else if (pixlLv == 1) {
      unknown54 = 2.0f;
    } else {
      unknown54 = 4.0f;
    }
    resetColorBuff();
  }
  unknown59 = false;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->m_colTblOn) {
    DrResFilterData *filterData = m_drMan->m_drResFilterData;
    f32 ratio = filterData->unknown10[filterData->unknown100].unknown34;
    unknown59 = postParm->m_colorFilterTransZ;
    if (ratio == 1.0f && postParm->unknown278 == postParm->unknown26c && filterData->unknown10[filterData->unknown100].unknown24[1] == postParm->unknown278 &&
        filterData->unknown10[filterData->unknown100].unknown24[0] == postParm->unknown278) {
      unknown59 = false;
    }
  }
}

void DrPixlPostObjDepthofField::render() {
  if (m_drMan->unknown120[m_drMan->unknown1c98]->m_dOFAutoFocus) {
    renderDepthSample();
    renderDepthAllSample();
  }
  renderDofScaleDown();
  renderDofPass();
  renderCalc();
}

void DrPixlPostObjDepthofField::releaseColorBuff() {
  unknown18->releaseTexture();
  unknown20->releaseTexture();
  unknown28->releaseTexture();
  unknown30->releaseTexture();
  unknown38->releaseTexture();
  unknown48->releaseTexture();
}

void DrPixlPostObjDepthofField::resetColorBuff() {
  unknown057 *screen = m_drMan->unknown5b8;
  f32 scale = unknown50 == 1 ? 0.5f : (unknown50 == 2 ? 1.0f : 0.25f);
  f32 width = screen->unknown18 * scale;
  f32 height = scale * screen->unknown1c;
  s32 evenWidth = static_cast<s32>(width);
  s32 evenHeight = static_cast<s32>(height);
  evenWidth += evenWidth & 1;
  evenHeight += evenHeight & 1;
  width = static_cast<f32>(evenWidth);
  height = static_cast<f32>(evenHeight);
  DrPixlMemMan *memMan = DrPixlMemMan::get();
  unknown18->setTextureInfo(width, height, DrPixlFormat::s_DofCalcFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[0]);
  unknown20->setTextureInfo(width, height, DrPixlFormat::s_DofCalcFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[1]);
  unknown28->setTextureInfo(width, height, DrPixlFormat::s_DofCalcFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[2]);
  unknown30->setTextureInfo(width, height, DrPixlFormat::s_DofLastFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[3]);
  unknown48->setTextureInfo(1.0f, 1.0f, DrPixlFormat::s_DofCalcSampFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[4]);
  unknown38->setTextureInfo(4.0f, 4.0f, DrPixlFormat::s_DofAutoFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown15c[5]);
}

// ml::DrPixlPostObjDepthofField::renderDepthSample() 0x71008557b8. `pisu` is the first vector of the buffer of the twelve `sapl` entries.
void DrPixlPostObjDepthofField::renderDepthSample() {
  DrAPGxType::setupScreenQuads(false);
  unknown38->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown38->setRenderTarget();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x1e);
  shdList->bindShdVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  DrPixlRenderTarget *depth = m_drPixlPostMan->getDownDepth();
  int depthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("dep");
  f32 width = static_cast<f32>(depth->unknownbc);
  f32 height = static_cast<f32>(depth->unknownc0);
  f32 invWidth = 1.0f / width;
  f32 invHeight = 1.0f / height;
  u32 pisuOffset = uniform.unknown001("pisu");
  f32 sapl[48];
  // The game stores these four values although the two loops replace them (231 instructions without them, against 236).
  sapl[0] = invWidth;
  sapl[1] = invHeight;
  sapl[2] = -invWidth;
  sapl[3] = -invHeight;
  for (int i = 0; i < 12; i++) {
    s32 block = i / 4;
    s32 sub = i % 4;
    s32 x = block % 2 * 2 + sub % 2;
    s32 row = block / 2;
    s32 y = sub / 2 + row * 2;
    sapl[i * 4 + 2] = static_cast<f32>(x) * 0.25f * 2.0f + 0.25f;
    sapl[i * 4 + 3] = static_cast<f32>(y) * 0.25f * 2.0f + 0.25f;
  }
  for (int i = 0; i < 12; i++) {
    sapl[i * 4] = unknown5c[i * 2];
    sapl[i * 4 + 1] = unknown5c[i * 2 + 1];
  }
  u32 ofsOffset = uniform.unknown001("ofs[0]");
  f32 ofs[32][4];
  for (int i = 0; i < 32; i++) {
    s32 row = i / 4;
    s32 col = i % 4;
    ofs[i][0] = invWidth * static_cast<f32>(col * 2) * 2.0f - invWidth * 7.0f;
    ofs[i][1] = invHeight * static_cast<f32>(row) * 2.0f - invHeight * 7.0f;
    ofs[i][2] = invWidth * static_cast<f32>(col * 2 + 1) * 2.0f - invWidth * 7.0f;
    // The game takes the width here, not the height (233 instructions with the height).
    ofs[i][3] = invWidth * static_cast<f32>(row) * 2.0f - invHeight * 7.0f;
  }
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*depth->unknown70, depthLocation);
  u32 saplOffset = uniform.unknown001("sapl");
  for (int i = 0; i < 12; i++) {
    uniform.setF32SetVec4(pisuOffset, sapl);
    uniform.setF32SetF32Array(ofsOffset, ofs[0], 128);
    uniform.setF32SetVec4(saplOffset, &sapl[i * 4]);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderPoint(1);
    uniform.unknown20.Rebuilding();
    static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
  }
  unknown38->setColorInvalidate();
}

// The two passes are written out like the other post passes (ruling 8, measured): a static inline helper for the last three calls of a pass gives 263 instructions against
// the game's 255. A helper for the first two calls matches, but the other passes do not use one.
void DrPixlPostObjDepthofField::renderDepthAllSample() {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 blend;
  if (unknown58) {
    unknown40->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
    unknown58 = false;
    blend = 0.0f;
  } else {
    blend = viewWork->unknown9a9 ? 0.0f : 0.95f;
  }
  unknown40->setRenderTarget();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader;
  if (postParm->m_dOFFocusNum != 0) {
    shader = shdList->getPostShdObj(0x20);
  } else {
    shader = shdList->getPostShdObj(0x1f);
  }
  {
    shdList->bindTriangle();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int depthLocation = shader->unknown001()->getTextureLocation("dep");
    int oldLocation = shader->unknown001()->getTextureLocation("old");
    if (postParm->m_dOFFocusNum == 0) {
      u32 offset = uniform.unknown001("pisu[0]");
      f32 height = static_cast<f32>(unknown38->unknownc0);
      f32 width = static_cast<f32>(unknown38->unknownbc);
      f32 pisu[8];
      pisu[0] = 1.0f / width;
      pisu[1] = 1.0f / height;
      pisu[2] = -1.0f / width;
      pisu[3] = -1.0f / height;
      pisu[4] = blend;
      pisu[5] = 0.0f;
      pisu[6] = 0.0f;
      pisu[7] = 0.0f;
      uniform.setF32SetF32Array(offset, pisu, 8);
    } else {
      u32 offset = uniform.unknown001("pisu");
      s32 index = postParm->m_dOFFocusNum - 1;
      f32 pisu[4];
      s32 block = index / 4;
      s32 sub = index % 4;
      s32 x = block % 2 * 2 + sub % 2;
      s32 row = block / 2;
      s32 y = sub / 2 + row * 2;
      pisu[0] = static_cast<f32>(x) * 0.25f + 0.125f;
      pisu[1] = 1.0f - (static_cast<f32>(y) * 0.25f + 0.125f);
      pisu[2] = blend;
      pisu[3] = 0.0f;
      uniform.setF32SetVec4(offset, pisu);
    }
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown38->unknown70, depthLocation);
    apCache->setTexture(*unknown40->unknown70, oldLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
  }
  unknown40->setColorInvalidate();
  unknown48->setRenderTarget();
  shader = shdList->getPostShdObj(0x23);
  {
    shdList->bindTriangle();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 ratioOffset = uniform.unknown001("ratio");
    f32 ratio[4];
    ratio[0] = viewWork->unknown430.x;
    ratio[1] = viewWork->unknown430.y;
    ratio[2] = postParm->unknown240.m_dOFFocusMin;
    ratio[3] = postParm->unknown240.m_dOFFocusRatio;
    uniform.setF32SetVec4(ratioOffset, ratio);
    int calcLocation = shader->unknown001()->getTextureLocation("calc");
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown40->unknown70, calcLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
  }
  unknown48->setColorInvalidate();
}

void DrPixlPostObjDepthofField::renderDofScaleDown() {
  DrAPGxType::setupScreenQuads(false);
  unknown18->setRenderTarget();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x22);
  u32 downSec = postParm->unknown21b ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("DOWN_SEC"), downSec);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int frameLocation = shader->unknown001()->getTextureLocation("s0");
  int colorLocation = shader->unknown001()->getTextureLocation("s1");
  u32 scaleOffset = uniform.unknown001("gScal");
  u32 ratioOffset = uniform.unknown001("ratio");
  u32 dofParamOffset = uniform.unknown001("dofpam");
  f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown18);
  f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  f32 scaleU = (width - 1.0f) / width;
  f32 scaleV = (height - 1.0f) / height;
  f32 work[8];
  if (!postParm->unknown21b) {
    work[0] = scaleU;
    work[1] = scaleV;
    work[2] = 1.0f / (width + width) - 1.0f / static_cast<f32>(unknown18->unknownbc);
    work[3] = 1.0f / (height + height) - 1.0f / static_cast<f32>(unknown18->unknownc0);
  } else {
    work[0] = 1.0f;
    work[1] = 1.0f;
    work[2] = (1.0f / static_cast<f32>(unknown18->unknownbc)) * -0.5f;
    work[3] = (1.0f / static_cast<f32>(unknown18->unknownc0)) * -0.5f;
  }
  uniform.setF32SetVec4(scaleOffset, work);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 focus = postParm->m_doFDistance / viewWork->unknown430.x + viewWork->unknown430.y;
  f32 range = postParm->m_doFRange / viewWork->unknown430.x;
  work[0] = -focus;
  work[1] = -1.0f / range;
  work[2] = postParm->m_doFBlend;
  work[3] = postParm->m_doFStrength;
  uniform.setF32SetVec4(ratioOffset, work);
  work[0] = -focus;
  work[1] = -1.0f / range;
  work[2] = postParm->m_dOFAutoFocus ? 1.0f : 0.0f;
  work[3] = 0.0f;
  uniform.setF32SetVec4(dofParamOffset, work);
  int ratioLocation = shader->unknown001()->getTextureLocation("ratTex");
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown48->unknown70, ratioLocation);
  if (!postParm->unknown21b) {
    u32 ofsOffset = uniform.unknown001("ofs[0]");
    f32 ofsU = scaleU / width;
    f32 ofsV = scaleV / height;
    work[0] = ofsU;
    work[1] = -ofsV;
    work[2] = ofsU * 3.0f;
    work[3] = -ofsV;
    work[4] = ofsU * 3.0f;
    work[5] = ofsV * -3.0f;
    work[6] = ofsU;
    work[7] = ofsV * -3.0f;
    uniform.setF32SetF32Array(ofsOffset, work, 8);
    apCache->beginTexSampling(2, 1);
  } else {
    apCache->beginTexSampling(2, 0);
  }
  apCache->setTexture(*m_drPixlMan->unknown7f0->unknown138->unknown70, frameLocation);
  wkPixlManRes *res = m_drPixlMan->unknown7f0;
  DrPixlRenderTarget *colorBuff = postParm->m_TMAAOn ? res->unknown00[13][DrMan::s_nDblIdx] : res->unknown00[4][0];
  apCache->setTexture(*colorBuff->unknown70, colorLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  unknown18->setColorInvalidate();
}

void DrPixlPostObjDepthofField::renderDofPass() {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  f32 pixlScale = postParm->m_dofHLvMode ? unknown54 * 0.5f : unknown54;
  f32 width = static_cast<f32>(unknown18->unknownbc);
  f32 height = static_cast<f32>(unknown18->unknownc0);
  f32 scale[4];
  unknown950(scale, width, height);
  if (postParm->unknownfb3) {
    f32 reductionX = postParm->unknownfc0;
    f32 reductionY = postParm->unknownfc4;
    width /= reductionX;
    height /= reductionY;
  }
  f32 ratio = postParm->m_doFPixlRatio;
  f32 ofsU = 1.0f / width * ratio * 0.125f;
  f32 stepU = pixlScale * ofsU;
  f32 stepV = pixlScale * (1.0f / height * ratio * 0.125f);
  s32 count = postParm->m_dofHLvMode ? 12 : 6;
  f32 ofs[48];
  f32 dofParam[4];
  for (s32 i = 0; i < count; i++) {
    ofs[i * 2] = 0.0f;
    ofs[i * 2 + 1] = -(stepV * 0.5f + stepV * i);
  }
  f32 s = sinf(60.0f * mm::DEG_TO_RAD);
  f32 c = cosf(60.0f * mm::DEG_TO_RAD);
  for (s32 i = 0; i < count; i++) {
    ofs[count * 2 + i * 2] = (stepU * 0.5f + stepU * i) * s;
    ofs[count * 2 + i * 2 + 1] = (stepV * 0.5f + stepV * i) * c;
  }
  dofParam[0] = postParm->m_doFLens;
  dofParam[1] = 0.0f;
  dofParam[2] = 0.0f;
  dofParam[3] = 0.0f;
  unknown20->setRenderTarget(*unknown28);
  DrShdDataObj *shader;
  if (postParm->m_dofHLvMode) {
    shader = shdList->getPostShdObj(0x16);
  } else {
    shader = shdList->getPostShdObj(0xf);
  }
  {
    shdList->bindTriangleTex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int location = shader->unknown001()->getTextureLocation("s0");
    u32 scaleOffset = uniform.unknown001("gScal");
    u32 ofsOffset = uniform.unknown001("ofs[0]");
    u32 ratioOffset = uniform.unknown001("ratio");
    uniform.setF32SetVec4(scaleOffset, scale);
    uniform.setF32SetVec4(ratioOffset, dofParam);
    uniform.setF32SetF32Array(ofsOffset, ofs, count * 4);
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*unknown18->unknown70, location);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
    unknown20->setColorInvalidate();
    unknown28->setColorInvalidate();
  }
  unknown30->setRenderTarget();
  if (postParm->m_dofHLvMode) {
    shader = shdList->getPostShdObj(0x17);
  } else {
    shader = shdList->getPostShdObj(0x10);
  }
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int nearLocation = shader->unknown001()->getTextureLocation("s0");
  int farLocation = shader->unknown001()->getTextureLocation("s1");
  u32 scaleOffset = uniform.unknown001("gScal");
  u32 ofsOffset = uniform.unknown001("ofs[0]");
  u32 ratioOffset = uniform.unknown001("ratio");
  int baseLocation = shader->unknown001()->getTextureLocation("s2");
  uniform.setF32SetVec4(scaleOffset, scale);
  for (s32 i = 0; i < count; i++) {
    ofs[i * 2] = (stepU * 0.5f + stepU * i) * -s;
    ofs[i * 2 + 1] = (stepV * 0.5f + stepV * i) * c;
  }
  uniform.setF32SetF32Array(ofsOffset, ofs, count * 4);
  uniform.setF32SetVec4(ratioOffset, dofParam);
  apCache->setTexture(*unknown20->unknown70, nearLocation);
  apCache->setTexture(*unknown28->unknown70, farLocation);
  apCache->setTexture(*unknown18->unknown70, baseLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  unknown30->setColorInvalidate();
}

void DrPixlPostObjDepthofField::renderCalc() {
  DrAPGxType::setupBlend(1);
  m_drPixlMan->unknown7f0->unknown138->setRenderTarget();
  DrShdMan *shdMan = m_drMan->m_drShdMan;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrShdDataList *shdList = shdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x15);
  u32 autoFocus = postParm->m_dOFAutoFocus ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("AUTO_FOCUS"), autoFocus);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int colorLocation = shader->unknown001()->getTextureLocation("s0");
  int blurLocation = shader->unknown001()->getTextureLocation("s1");
  u32 sclOffset = uniform.unknown001("scl");
  u32 ratioOffset = uniform.unknown001("ratio");
  f32 width = static_cast<f32>(unknown30->unknownbc);
  f32 height = static_cast<f32>(unknown30->unknownc0);
  f32 work[4];
  unknown950(work, width, height);
  uniform.setF32SetVec4(sclOffset, work);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  f32 focus = postParm->m_doFDistance / viewWork->unknown430.x + viewWork->unknown430.y;
  f32 range = postParm->m_doFRange / viewWork->unknown430.x;
  work[0] = -focus;
  work[1] = -1.0f / range;
  work[2] = postParm->m_doFBlend;
  work[3] = postParm->m_doFStrength;
  uniform.setF32SetVec4(ratioOffset, work);
  wkPixlManRes *res = m_drPixlMan->unknown7f0;
  DrPixlRenderTarget *colorBuff = postParm->m_TMAAOn ? res->unknown00[13][DrMan::s_nDblIdx] : res->unknown00[4][0];
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*colorBuff->unknown70, colorLocation);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*unknown30->unknown70, blurLocation);
  if (postParm->m_dOFAutoFocus) {
    int ratioLocation = shader->unknown001()->getTextureLocation("ratTex");
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown48->unknown70, ratioLocation);
  }
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  DrAPGxType::setupBlend(0);
}

void DrPixlPostObjDepthofField::debugRender() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknown21d) {
    unknown18->debugRender(0, 0, 256, 256, false, false, 1.0f, true);
    unknown18->debugRender(256, 0, 256, 256, true, false, 1.0f, true);
    unknown20->debugRender(512, 0, 256, 256, false, false, 1.0f, true);
    unknown28->debugRender(768, 0, 256, 256, false, false, 1.0f, true);
    unknown30->debugRender(1024, 0, 256, 256, false, false, 1.0f, true);
    unknown38->debugRender(128, 288, 64, 64, false, false, 1.0f, true);
    unknown40->debugRender(256, 288, 10, 10, false, false, 1.0f, true);
    unknown48->debugRender(320, 288, 10, 10, false, false, 1.0f, true);
  }
  if (postParm->m_dOFAutoFocus && postParm->m_DOFAutoFocusDebug) {
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    DrAPCache *apCache = m_drMan->m_drAPCache;
    DrShdDataObj *shader = shdList->getDebugShdObj(11);
    shdList->bindShdVertex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int textureLocation = shader->unknown001()->getTextureLocation("s0");
    u32 sclOffset = uniform.unknown001("scl");
    u32 sampOffset = uniform.unknown001("samp");
    f32 width = static_cast<f32>(m_drMan->unknown5b8->unknown28);
    f32 height = static_cast<f32>(m_drMan->unknown5b8->unknown2c);
    f32 scl[4];
    f32 samp[4];
    scl[0] = 1.0f / width * 32.0f;
    scl[1] = 1.0f / height * 32.0f;
    samp[2] = 0.0f;
    samp[3] = 0.0f;
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown38->unknown70, textureLocation);
    for (int i = 0; i < 11; i++) {
      scl[2] = unknown5c[i * 2] * 2.0f - 1.0f;
      scl[3] = 1.0f - unknown5c[i * 2 + 1] * 2.0f;
      int quad = i / 4;
      int cell = i % 4;
      int half = i / 8;
      int column = quad % 2 * 2 + cell % 2;
      int row = cell / 2 + half * 2;
      samp[0] = column * 0.25f + 0.125f;
      samp[1] = 1.0f - (row * 0.25f + 0.125f);
      samp[2] = postParm->m_dOFFocusNum != 0 && i == postParm->m_dOFFocusNum - 1 ? 1.0f : 0.0f;
      uniform.setF32SetVec4(sclOffset, scl);
      uniform.setF32SetVec4(sampOffset, samp);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
    }
    WinView *view = m_drMan->unknown68->getView(-1);
    view->fontColor(mm::Col4(1.0f, 0.6f, 0.7f, 1.0f));
    view->fontScale(1.0f, 1.0f);
    for (int i = 0; i < 11; i++) {
      mm::Vec2 text((unknown5c[i * 2] * 2.0f - 1.0f + 1.0f) * 0.5f, (unknown5c[i * 2 + 1] * 2.0f - 1.0f + 1.0f) * 0.5f);
      text.x *= static_cast<f32>(m_drMan->unknown5b8->unknown28);
      text.y = text.y * static_cast<f32>(m_drMan->unknown5b8->unknown2c) - 32.0f;
      view->font(static_cast<int>(text.x), static_cast<int>(text.y), "%d", i + 1);
    }
  }
}

} // namespace ml
