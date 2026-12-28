#include "dr/dr_pixl_post_obj_bloom.h"

#include <math.h>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj.h"
#include "dr/dr_pixl_post_obj_tmaa.h"
#include "dr/dr_pixl_post_obj_volume.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

namespace _dppob {

f32 lerp(f32 a, f32 b, f32 t) { return a * (1.0f - t) + b * t; }

} // namespace _dppob

const f32 DrPixlPostObjBloom::BLOOMTEX_SCALE_OLD = 0.5f;
const f32 DrPixlPostObjBloom::BLOOMTEX_SCALE_NEW = 0.25f;
f32 DrPixlPostObjBloom::BLOOMTEX_SCALE = DrPixlPostObjBloom::BLOOMTEX_SCALE_NEW;

DrPixlPostObjBloom::DrPixlPostObjBloom(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan) {
  unknown90 = 0;
  unknown94 = 0;
  unknown18 = nullptr;
  unknown20 = nullptr;
  unknown28 = nullptr;
  unknown30 = nullptr;
  for (int i = 0; i < 5; i++) {
    unknown38[i] = nullptr;
  }
  unknown18 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown20 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown28 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown30 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (int i = 0; i < 5; i++) {
    unknown38[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
    unknown60[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  for (int i = 0; i < 2; i++) {
    m_lgtDownTarget[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown94 |= 1;
  unknowna8 = 0;
}

void DrPixlPostObjBloom::createBloomTexture(f32 width, f32 height, bool isForce) {
  calc1PixlOfs(width, height);
  unknown88 = width;
  unknown8c = height;
  DrPixlMemMan *memMan = DrPixlMemMan::get();
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3 || isForce) {
    m_lgtDownTarget[0]->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown110[1]);
    m_lgtDownTarget[1]->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown110[2]);
  } else {
    u32 index = DrMan::s_nDblIdx;
    m_lgtDownTarget[index]->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown110[index + 1]);
  }
  if (postParm->unknownfe4 == 2 && !isForce) {
    return;
  }
  unknown18->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown110[0]);
  unknown20->setTextureInfo(width + width, height + height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown11c);
  for (int i = 0; i < 5; i++) {
    calc1PixlOfs(width, height);
    unknown60[i]->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown120[i][0]);
    unknown38[i]->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown120[i][1]);
    width *= 0.5f;
    height *= 0.5f;
  }
  width += width;
  height += height;
  calc1PixlOfs(width, height);
  unknown28->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown148);
  unknown30->setTextureInfo(width, height, DrPixlFormat::s_BloomFormat, true, memMan->unknown010[DrMan::getIns()->unknown1c98].unknown14c);
}

void DrPixlPostObjBloom::calculateDownScale() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownf72 && postParm->m_TMAAOn) {
    calculateDownScale_TwoPass();
  } else {
    calculateDownScaleImpl(DOWN_SCALE_TYPE_UNKNOWN_0);
  }
}

void DrPixlPostObjBloom::calculateDownScale_TwoPass() {
  calculateDownScaleImpl(DOWN_SCALE_TYPE_UNKNOWN_1);
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  calculateDownScaleImpl(DOWN_SCALE_TYPE_UNKNOWN_2);
}

DrPixlPostObjBloom::~DrPixlPostObjBloom() { releaseBloomTexture(); }

void DrPixlPostObjBloom::releaseBloomTexture() {
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown18);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown20);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown28);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown30);
  for (int i = 0; i < 5; i++) {
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown38[i]);
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown60[i]);
  }
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, m_lgtDownTarget[0]);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, m_lgtDownTarget[1]);
}

void DrPixlPostObjBloom::update() { unknown90 = 0; }

void DrPixlPostObjBloom::calcRender() {
  s32 scaleType = m_drMan->unknown120[m_drMan->unknown1c98]->unknownf58;
  if (unknowna8 != scaleType) {
    BLOOMTEX_SCALE = scaleType == 1 ? BLOOMTEX_SCALE_NEW : BLOOMTEX_SCALE_OLD;
    releaseColorBuff(true);
    resetColorBuff(true);
    unknown94 |= 1;
    unknowna8 = scaleType;
  }
  DrAPGxType::setupScreenQuads(false);
  calculateDownScale();
  calculateGaussBlur();
}

// 1.0.0: 0x710084e114 (62 instructions). Measured forms that decide it: `DrMan::getIns()` is called before `m_reductionScX` is read (the game calls it at 0x710084e144,
// then loads the value at 0x710084e148; `getIns()->unknown1c60` in the condition keeps the value in d8 across the call, 64 instructions); the aspect test is
// `ratio < aspect` first (`fcmp; b.pl` to the x arm); the tail multiplies the screen size by the bloom scale first (`scaleX * (w * scale)`, `scaleY * (scale * h)`,
// the game's `fmul s2, s2, s4; fmul s0, s0, s2` and `fmul s3, s4, s2; fmul s1, s1, s3`); both scales are computed before the ratio (the other statement orders
// give 10 to 1032 rows).
void DrPixlPostObjBloom::resetColorBuff(bool isForce) {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 scaleX;
  f32 scaleY;
  if (!postParm->unknownfb3) {
    scaleX = 1.0f;
    scaleY = 1.0f;
  } else {
    DrMan *man = DrMan::getIns();
    f32 reductionX = postParm->m_reductionScX;
    if (man->unknown1c60 == 0) {
      scaleX = reductionX * postParm->unknownfcc;
      scaleY = postParm->m_reductionScY * postParm->unknownfd0;
      f32 ratio = (reductionX * static_cast<f32>(m_drMan->unknown5b8->unknown28)) / (reductionX * static_cast<f32>(m_drMan->unknown5b8->unknown2c));
      f32 aspect = (postParm->unknownfcc / postParm->unknownfd0) * ratio;
      if (ratio < aspect) {
        scaleY = scaleY * (aspect / ratio);
      } else {
        scaleX = scaleX * (ratio / aspect);
      }
    } else {
      scaleY = postParm->m_reductionScY;
      scaleX = reductionX;
    }
  }
  createBloomTexture(scaleX * (static_cast<f32>(m_drMan->unknown5b8->unknown28) * BLOOMTEX_SCALE), scaleY * (BLOOMTEX_SCALE * static_cast<f32>(m_drMan->unknown5b8->unknown2c)), isForce);
}

void DrPixlPostObjBloom::releaseColorBuff(bool isForce) {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3 || isForce) {
    m_lgtDownTarget[0]->releaseTexture();
    m_lgtDownTarget[1]->releaseTexture();
  } else {
    m_lgtDownTarget[DrMan::s_nDblIdx]->releaseTexture();
  }
  if (postParm->unknownfe4 == 2 && !isForce) {
    return;
  }
  unknown18->releaseTexture();
  unknown20->releaseTexture();
  for (int i = 0; i < 5; i++) {
    unknown38[i]->releaseTexture();
    unknown60[i]->releaseTexture();
  }
  unknown28->releaseTexture();
  unknown30->releaseTexture();
}

grlib::CGLibRenderTarget *DrPixlPostObjBloom::getLgtDownTarget() { return m_lgtDownTarget[DrMan::s_nDblIdx]; }

void DrPixlPostObjBloom::bloomLensFlare() {
  DrAPGxType::setupBlend(2);
  unknown38[2]->setRenderTarget();
  setScaleShader(unknown30);
  unknown38[2]->setColorInvalidate();
  DrAPGxType::setupBlend(0);
}

void DrPixlPostObjBloom::calculateGaussBlur() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  calculateGaussBlurImplPS();
  if (postParm->m_lensFlare) {
    calculateFlareBuff();
    calculateLensFlare();
    bloomLensFlare();
  }
}

void DrPixlPostObjBloom::calculateGaussBlurImplPS() {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x11);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int location = shader->unknown001()->getTextureLocation("s0");
  f32 offsets[20];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginBorderBlack();
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  u32 radius = postParm->unknownc4;
  f32 rho[5];
  for (int i = 0; i < 5; i++) {
    rho[i] = postParm->m_blmStr[2][i];
  }
  f32 width = unknown88;
  f32 height = unknown8c;
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  if (postParm->unknownfb3) {
    const f32 scaleX = postParm->unknownfc0;
    const f32 scaleY = postParm->unknownfc4;
    width = width / scaleX;
    height = height / scaleY;
  }
  for (int i = 0; i < 5; i++) {
    DrPixlRenderTarget *source = i == 0 ? unknown18 : unknown38[i - 1];
    unknown60[i]->setRenderTarget();
    apCache->setTexture(*source->unknown70, location);
    u32 count = radius >> 1;
    memset(offsets, 0, sizeof(offsets));
    f32 scale[4];
    u32 scaleOffset = uniform.unknown001("gScal");
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    uniform.setF32SetVec4(scaleOffset, scale);
    u32 ofsOffset = uniform.unknown001("ofs[0]");
    DrPixlPostObj::getSampleOffsets_GaussBlur_Horizontally(width * postParm->m_blmStr[1][i], height, count, offsets, postParm->m_blmStr[0][i], rho[i]);
    uniform.setF32SetF32Array(ofsOffset, offsets, 20);
    uniform.updateData();
    uniform.setUniformBlock();
    uniform.unknown20.Rebuilding();
    static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
    shdList->renderQuads();
    unknown60[i]->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(2);
    unknown38[i]->setRenderTarget();
    apCache->setTexture(*unknown60[i]->unknown70, location);
    memset(offsets, 0, sizeof(offsets));
    scaleOffset = uniform.unknown001("gScal");
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    uniform.setF32SetVec4(scaleOffset, scale);
    ofsOffset = uniform.unknown001("ofs[0]");
    DrPixlPostObj::getSampleOffsets_GaussBlur_Verticaly(width, height * postParm->m_blmStr[1][i], count, offsets, postParm->m_blmStr[0][i], rho[i]);
    uniform.setF32SetF32Array(ofsOffset, offsets, 20);
    uniform.updateData();
    uniform.setUniformBlock();
    uniform.unknown20.Rebuilding();
    static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
    shdList->renderQuads();
    unknown38[i]->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(2);
    width = width * 0.5f;
    height = height * 0.5f;
  }
}

// Decision 2026-11-14 #35 (with rulings 1 and 2): matches (277 instructions) with the six bloom members typed DrPixlRenderTarget *, so that
// `source` (a DrPixlRenderTarget * like getPixlObj(6) and getBloomTexture()) takes unknown20 without a cast. extType and pass are the single-use
// locals that place the `add`/`cinc` before the getDeclarationOfs calls.
void DrPixlPostObjBloom::calculateDownScaleImpl(DownScaleType type) {
  DrPixlRenderTarget *color = m_drPixlMan->unknown7f0->unknown138;
  DrPixlRenderTarget *source;
  if (!m_drMan->unknown120[m_drMan->unknown1c98]->m_TMAAOn) {
    source = m_drPixlMan->getPixlObj(6);
  } else {
    source = m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjTMAA->getBloomTexture();
  }
  if (type == DOWN_SCALE_TYPE_UNKNOWN_2) {
    source = unknown20;
  }
  source->setColorInvalidate();
  color->setColorInvalidate();
  grlib::CGLibRenderTarget *target = type == DOWN_SCALE_TYPE_UNKNOWN_1 ? unknown20 : unknown18;
  target->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  bool isTwoPass = type == DOWN_SCALE_TYPE_UNKNOWN_1 || type == DOWN_SCALE_TYPE_UNKNOWN_2;
  DrShdDataObj *shader = shdList->getPostShdObj(isTwoPass ? 0x41 : 4);
  u32 extType = type + 1;
  shader->setDeclarationIdx(shader->getDeclarationOfs("EXT_TYPE"), extType);
  if (isTwoPass) {
    u32 pass = type == DOWN_SCALE_TYPE_UNKNOWN_1 ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_PASS"), pass);
  }
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int sourceLocation = shader->unknown001()->getTextureLocation("s0");
  int colorLocation = shader->unknown001()->getTextureLocation("s1");
  u32 scaleOffset = uniform.unknown001("gScal");
  u32 ratioOffset = uniform.unknown001("ratio[0]");
  u32 ofsOffset = uniform.unknown001("ofs[0]");
  bool isOffset = postParm->unknownf71;
  u32 width = target->unknownbc;
  u32 height = target->unknownc0;
  bool isReduction = false;
  if (isOffset && (type == DOWN_SCALE_TYPE_UNKNOWN_0 || type == DOWN_SCALE_TYPE_UNKNOWN_1)) {
    isReduction = true;
  }
  f32 work[8];
  if (isReduction) {
    f32 targetWidth = static_cast<f32>(width);
    f32 targetHeight = static_cast<f32>(height);
    width = source->unknownbc;
    height = source->unknownc0;
    work[0] = 1.0f / targetWidth * 2.0f + 1.0f;
    work[1] = 1.0f / targetHeight * 2.0f + 1.0f;
    work[2] = 0.5f - work[0] * 0.5f + 0.0f;
    work[3] = 0.5f - work[1] * 0.5f + 0.0f;
  } else {
    work[0] = 1.0f;
    work[1] = 1.0f;
    work[2] = 0.0f;
    work[3] = 0.0f;
  }
  uniform.setF32SetVec4(scaleOffset, work);
  work[0] = postParm->m_borderBlmSub;
  work[1] = postParm->m_borderBlmMul * (1.0f / 3.0f);
  work[2] = postParm->unknownc0[0] * 0.25f;
  work[3] = m_drPixlMan->unknown7f0->unknown188;
  work[4] = postParm->m_borderBlmSecSub;
  work[5] = postParm->m_borderBlmSecMul * (1.0f / 3.0f);
  work[6] = m_drPixlMan->unknown7f0->unknown18c;
  work[7] = 1.0f / m_drPixlMan->unknown7f0->unknown188;
  uniform.setF32SetF32Array(ratioOffset, work, 8);
  if (isReduction) {
    f32 pixelV = 1.0f / static_cast<f32>(color->unknownc0);
    f32 pixelU = 1.0f / static_cast<f32>(color->unknownbc);
    work[0] = -pixelU;
    work[1] = -pixelV;
    work[2] = -pixelU;
    work[3] = pixelV;
    work[4] = pixelU;
    work[5] = -pixelV;
    work[6] = pixelU;
    work[7] = pixelV;
  } else {
    f32 pixelU = 1.0f / static_cast<f32>(width) / static_cast<f32>(width);
    f32 pixelV = 1.0f / static_cast<f32>(height) / static_cast<f32>(height);
    work[0] = pixelU;
    work[1] = pixelV;
    work[2] = pixelU * 3.0f;
    work[3] = pixelV;
    work[4] = pixelU * 3.0f;
    work[5] = pixelV * 3.0f;
    work[6] = pixelU;
    work[7] = pixelV * 3.0f;
  }
  uniform.setF32SetF32Array(ofsOffset, work, 8);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*source->unknown70, sourceLocation);
  apCache->setTexture(*color->unknown70, colorLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  target->setColorInvalidate();
}

void DrPixlPostObjBloom::calculateFlareBuff() {
  unknown28->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(8);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int location = shader->unknown001()->getTextureLocation("s0");
  u32 scaleOffset = uniform.unknown001("gScal");
  u32 ratioOffset = uniform.unknown001("ratio");
  f32 height = static_cast<f32>(unknown18->unknownc0);
  f32 width = static_cast<f32>(unknown18->unknownbc);
  // Sixteen floats although four are used: with f32 work[4] the only difference is the frame (sub sp, sp, #160 instead
  // of the game's #208 in 0x7100854cb0).
  f32 work[16];
  unknown950(work, width, height);
  uniform.setF32SetVec4(scaleOffset, work);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  work[0] = postParm->m_blmLensSub;
  work[1] = postParm->m_blmLensMul * (1.0f / 3.0f);
  uniform.setF32SetVec4(ratioOffset, work);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*unknown38[2]->unknown70, location);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  unknown28->setColorInvalidate();
}

void DrPixlPostObjBloom::calculateLensFlare() {
  unknown30->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(7);
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_CMN");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int location = shader->unknown001()->getTextureLocation("s0");
  u32 scaleOffset = uniform.unknown001("gScal");
  u32 ratioOffset = uniform.unknown001("ratio");
  apCache->beginBorderBlack();
  apCache->setTexture(*unknown28->unknown70, location);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 height = static_cast<f32>(unknown28->unknownc0);
  f32 width = static_cast<f32>(unknown28->unknownbc);
  f32 scaleU = (width - 1.0f) / width;
  f32 scaleV = (height - 1.0f) / height;
  f32 work[4];
  work[0] = scaleU;
  work[1] = scaleV;
  work[2] = 1.0f / (width + width);
  work[3] = 1.0f / (height + height);
  uniform.setF32SetVec4(scaleOffset, work);
  work[0] = postParm->m_blmLensWeight;
  work[1] = postParm->m_blmLensDecay;
  work[2] = postParm->m_blmLensStrength * 0.1f;
  work[3] = postParm->m_blmLensParmMax;
  uniform.setF32SetVec4(ratioOffset, work);
  grlib::CGLibUniformEtcUtility loopUniform(shader);
  loopUniform.setUseUniformBlock("U_LOOP");
  u32 uvOffset = loopUniform.unknown001("spuv");
  f32 angle = postParm->m_blmLensRot * mm::DEG_TO_RAD;
  f32 stepU = 1.0f / width * scaleU;
  f32 stepV = 1.0f / height * scaleV;
  work[0] = stepU * cosf(angle);
  work[1] = stepV * sinf(angle);
  work[2] = postParm->m_blmLensUVDecay + 0.8f;
  work[3] = 0.0f;
  loopUniform.setF32SetVec4(uvOffset, work);
  uniform.updateData();
  uniform.setUniformBlock();
  loopUniform.updateData();
  loopUniform.setUniformBlock();
  shdList->renderQuads();
  int count = postParm->m_blmLensMax;
  if (count != 0) {
    DrAPGxType::setupBlend(2);
    for (int i = 1; i < count; i++) {
      grlib::CGLibUniformEtcUtility stepUniform(shader);
      stepUniform.setUseUniformBlock("U_LOOP");
      angle += 1.0f / static_cast<f32>(count) * 3.1415927f;
      work[0] = stepU * cosf(angle);
      work[1] = stepV * sinf(angle);
      if (postParm->unknownfb3) {
        // Decision 2026-11-14 (ruling 2): the two locals put both loads before the first store (241 instructions, 242 without them).
        f32 reductionX = postParm->unknownfc0;
        f32 reductionY = postParm->unknownfc4;
        work[0] /= reductionX;
        work[1] /= reductionY;
      }
      stepUniform.setF32SetVec4(uvOffset, work);
      stepUniform.updateData();
      stepUniform.setUniformBlock();
      shdList->renderQuads();
    }
  }
  unknown30->setColorInvalidate();
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the buffer the bloom render reads. Written in bloomRender the selection gives `csel eq` with the addresses swapped (116 instructions, 1 row).
static inline DrPixlRenderTarget *&getBloomSource(DrPixlPostObjBloom &bloom) { return bloom.m_drMan->unknown120[bloom.m_drMan->unknown1c98]->unknownf73 ? bloom.unknown20 : bloom.unknown18; }

void DrPixlPostObjBloom::bloomRender() {
  static const GrlBlendFunc blendFuncs[] = {GRL_BLEND_FUNC_UNKNOWN_1,
                                            GRL_BLEND_FUNC_UNKNOWN_2,
                                            GRL_BLEND_FUNC_UNKNOWN_3,
                                            GRL_BLEND_FUNC_UNKNOWN_4,
                                            GRL_BLEND_FUNC_UNKNOWN_5,
                                            GRL_BLEND_FUNC_UNKNOWN_6,
                                            GRL_BLEND_FUNC_UNKNOWN_7,
                                            GRL_BLEND_FUNC_UNKNOWN_8,
                                            GRL_BLEND_FUNC_UNKNOWN_9,
                                            GRL_BLEND_FUNC_UNKNOWN_10,
                                            GRL_BLEND_FUNC_UNKNOWN_11,
                                            static_cast<GrlBlendFunc>(97),
                                            static_cast<GrlBlendFunc>(98),
                                            static_cast<GrlBlendFunc>(99),
                                            static_cast<GrlBlendFunc>(100)};
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPGxType::setupBloomAddMaterial(blendFuncs[postParm->unknownb8], blendFuncs[postParm->unknownbc]);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(10);
  shdList->bindQuadsTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  DrPixlRenderTarget *color = m_drPixlMan->unknown7f0->unknown138;
  u32 scaleOffset = uniform.unknown001("gScal");
  f32 height = static_cast<f32>(color->unknownc0);
  f32 width = static_cast<f32>(color->unknownbc);
  f32 work[4];
  unknown950(work, width, height);
  uniform.setF32SetVec4(scaleOffset, work);
  int location = shader->unknown001()->getTextureLocation("s0");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*getBloomSource(*this)->unknown70, location);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
}

void DrPixlPostObjBloom::calcCollectRender(bool isVolume) {
  DrAPGxType::setupBlend(0);
  unknown18->setRenderTarget();
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(9);
  // Decision 2026-11-14 (ruling 1): the single-use local places the `cinc` before the getDeclarationOfs call (245 instructions, 244 without it).
  u32 withVolume = isVolume ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_WITH_VOLUME"), withVolume);
  u32 useLuma4 = postParm->unknownf58 == 1 ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("USE_LUMA4"), useLuma4);
  bool isSecond = postParm->unknownf73;
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  setShaderBloom(shader, uniform);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int volumeLocation = shader->unknown001()->getTextureLocation("vl");
  apCache->setTexture(*m_drPixlPostMan->m_drPixlPostObjVolume->unknown28->unknown70, volumeLocation);
  u32 scaleOffset = uniform.unknown001("gScal");
  f32 width = static_cast<f32>(unknown18->unknownbc);
  f32 height = static_cast<f32>(unknown18->unknownc0);
  f32 work[4];
  unknown950(work, width, height);
  uniform.setF32SetVec4(scaleOffset, work);
  u32 parmOffset = uniform.unknown001("gParm");
  // Decision 2026-11-14 (P3): plain statements in the order the game stores them (work[3], work[2], work[1]) instead of a chained assignment.
  work[0] = m_drPixlMan->unknown7f0->unknown188;
  work[3] = 0.0f;
  work[2] = 0.0f;
  work[1] = 0.0f;
  uniform.setF32SetVec4(parmOffset, work);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  unknown18->setColorInvalidate();
  if (isSecond) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(2);
    unknown20->setRenderTarget();
    DrShdDataObj *secondShader = shdList->getPostShdObj(0x43);
    shdList->unknown002(secondShader);
    grlib::CGLibUniformEtcUtility secondUniform(secondShader);
    secondUniform.setUseUniformBlock("U_POST");
    int location = secondShader->unknown001()->getTextureLocation("b");
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*unknown18->unknown70, location);
    u32 secondScaleOffset = secondUniform.unknown001("gScal");
    f32 secondWidth = static_cast<f32>(unknown20->unknownbc);
    f32 secondHeight = static_cast<f32>(unknown20->unknownc0);
    unknown950(work, secondWidth, secondHeight);
    secondUniform.setF32SetVec4(secondScaleOffset, work);
    u32 secondParmOffset = secondUniform.unknown001("gParm");
    work[0] = 0.0f;
    work[1] = 0.0f;
    work[2] = 1.0f / secondWidth;
    work[3] = 1.0f / secondHeight;
    secondUniform.setF32SetVec4(secondParmOffset, work);
    secondUniform.updateData();
    secondUniform.setUniformBlock();
    shdList->renderQuads();
  }
}

void DrPixlPostObjBloom::debugRender() {
  if (!m_drMan->unknown120[m_drMan->unknown1c98]->unknown3d) {
    return;
  }
  // Inferred role: debug view entry, a render target with its index and kind; original type name unknown. Stride 0x10 at sp+0x10.
  struct unknown010 {
    DrPixlRenderTarget *m_drPixlRenderTarget; // Inferred role: render target; original member name unknown.
    u16 unknown08;                            // Inferred role: index in its group; original member name unknown.
    u16 unknown0a;                            // Inferred role: group, 1 for the blur chains; original member name unknown.
  };
  static_assert(offsetof(unknown010, unknown08) == 0x08, "");
  static_assert(offsetof(unknown010, unknown0a) == 0x0a, "");
  static_assert(sizeof(unknown010) == 0x10, "");
  DrPixlRenderTarget *color = m_drPixlMan->getPixlObj(6);
  unknown010 targets[13];
  targets[0] = {unknown18, 0, 0};
  targets[1] = {color, 1, 0};
  targets[2] = {unknown20, 2, 0};
  for (u16 i = 0; i < 5; i++) {
    targets[3 + i] = {unknown38[i], i, 1};
  }
  for (u16 i = 0; i < 5; i++) {
    targets[8 + i] = {unknown60[i], i, 1};
  }
  u32 index = m_drMan->unknown120[m_drMan->unknown1c98]->unknownf74;
  if (index > 11) {
    index = 12;
  }
  targets[index].m_drPixlRenderTarget->debugRender(0, 0, m_drMan->unknown5b8->unknown18, m_drMan->unknown5b8->unknown1c, false, true, 1.0f, true);
}

} // namespace ml
