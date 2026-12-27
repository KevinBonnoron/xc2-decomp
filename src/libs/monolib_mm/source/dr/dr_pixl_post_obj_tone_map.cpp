#include "dr/dr_pixl_post_obj_tone_map.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_light_man.h"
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
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace grlib {
class CGLibRenderTarget;
} // namespace grlib

namespace _dppot {

f32 calcLuminance(const mm::Col3 &color) { return color.r * 0.299f + color.g * 0.587f + color.b * 0.114f; }

} // namespace _dppot

namespace ml {

void DrPixlPostObjToneMap::update() {
  if (m_drMan->unknown058()) {
    return;
  }
  if ((unknownb4 & 0x10) != 0) {
    updateByCompute();
  } else {
    updateByRenderTarget();
  }
}

void DrPixlPostObjToneMap::fastRender() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  bool isCompute = parm->unknown10fd;
  bool wasCompute = (unknownb4 & 0x10) != 0;
  if (isCompute) {
    unknownb4 |= 0x10;
  } else {
    unknownb4 &= ~0x10;
  }
  if (isCompute != wasCompute) {
    unknownb4 &= ~6;
    return;
  }
  if (!parm->m_toneMapOn) {
    unknownb4 &= ~6;
    return;
  }
  DrAPGxType::setupScreenQuads(false);
  createSclDow();
  createMeasureLuminance();
  if (unknownb4 & 1) {
    unknownb4 &= ~1;
    return;
  }
  unknownb4 |= 1;
}

DrPixlPostObjToneMap::DrPixlPostObjToneMap(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan), unknownb0(1.0f), unknownb4(0x10), unknownb8(0) {
  for (s32 i = 0; i < 6; i++) {
    unknown18[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(drMan);
  }
  unknown48.setup(0x10);
  unknown70.setup(0x10);
  unknown98 = new (m_drMan->unknown0c) DrPixlRenderTarget(drMan);
  unknowna0 = new (m_drMan->unknown0c) DrPixlRenderTarget(drMan);
  unknowna8 = unknown98;
  unknown98->setTextureInfo(1.0f, 1.0f, DrAPCache::TEXTYPE_HALF_X1, false, 0);
  unknowna0->setTextureInfo(1.0f, 1.0f, DrAPCache::TEXTYPE_HALF_X1, false, 0);
  for (s32 i = 0; i < 6; i++) {
    unknown18[i]->setTextureInfo(
        static_cast<f32>(128 >> i), static_cast<f32>(128 >> i), DrPixlFormat::s_ToneMapFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown19c[i]);
  }
}

DrPixlPostObjToneMap::~DrPixlPostObjToneMap() {
  for (s32 i = 0; i < 6; i++) {
    MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown18[i]);
  }
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknown98);
  MTL_SAFE_RELEASE_WORK(grlib::CGLibRenderTarget, unknowna0);
  unknown48.release();
  unknown70.release();
}

void DrPixlPostObjToneMap::createMeasureLuminance() {
  if ((unknownb4 & 0x10) == 0) {
    creaetMeasureLuminaceByRenderTarget();
  } else {
    createMeasureLuminanceByCompute();
  }
}

void DrPixlPostObjToneMap::createSclDow() {
  unknown18[0]->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0);
  shdList->bindQuadsTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 paramOffset = uniform.unknown001("gParam");
  mm::Vec4 param = mm::Vec4::zero;
  param.x = m_drMan->unknown588->getSkyLuminance();
  uniform.setVec4SetVec4(paramOffset, param);
  uniform.updateData();
  uniform.setUniformBlock();
  int location = shader->unknown001()->getTextureLocation("s0");
  int depthLocation = shader->unknown001()->getTextureLocation("gTDownDepth");
  DrPixlRenderTarget *colorBuff = m_drPixlMan->unknown7f0->unknown138;
  DrPixlRenderTarget *downDepth = m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth();
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*colorBuff->unknown70, location);
  apCache->setTexture(*downDepth->unknown70, depthLocation);
  shdList->renderQuads();
  unknown18[0]->setColorInvalidate();
}

void DrPixlPostObjToneMap::createMeasureLuminanceByCompute() {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(1);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  wkPixlManRes *res = m_drPixlMan->unknown7f0;
  f32 offsets[32];
  f32 toneAveMin = res->unknown194;
  f32 toneAveMax = res->unknown198;
  f32 range[4] = {toneAveMin, toneAveMax, 0.0f, 0.0f};
  f32 size = 128.0f;
  for (int i = 0; i < 5; i++) {
    f32 tu = 1.0f / size;
    f32 scale = (size - 1.0f) / size;
    for (int x = 0; x < 2; x++) {
      for (int y = 0; y < 2; y++) {
        offsets[(x * 2 + y) * 2] = scale * (tu * static_cast<f32>(x) + tu * static_cast<f32>(x) - tu);
        offsets[(x * 2 + y) * 2 + 1] = scale * (tu * static_cast<f32>(y) + tu * static_cast<f32>(y) - tu);
      }
    }
    unknown18[i + 1]->setRenderTarget();
    shdList->bindQuadsTex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 location = shader->unknown001()->getTextureLocation("s0");
    u32 offsetsOffset = uniform.unknown001("ofs[0]");
    u32 rangeOffset = uniform.unknown001("range");
    uniform.setF32SetF32Array(offsetsOffset, offsets, 8);
    uniform.setF32SetVec4(rangeOffset, range);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown18[i]->unknown70, location);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
    unknown18[i + 1]->setColorInvalidate();
    size = size * 0.5f;
  }
  shader = shdList->getComputeObj(3);
  shader->setupComputeShader();
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  f32 tu = 1.0f / size;
  f32 scale = (size - 1.0f) / size;
  for (int x = 0; x < 4; x++) {
    for (int y = 0; y < 4; y++) {
      offsets[(x * 4 + y) * 2] = tu * 0.5f + scale * (tu + (tu * static_cast<f32>(x) + tu * static_cast<f32>(x)));
      offsets[(x * 4 + y) * 2 + 1] = tu * 0.5f + scale * (tu + (tu * static_cast<f32>(y) + tu * static_cast<f32>(y)));
    }
  }
  grlib::CGLibOneUniformBlock *block;
  if ((unknownb4 & 1) != 0) {
    block = &unknown48;
    unknownb4 |= 2;
  } else {
    block = &unknown70;
    unknownb4 |= 4;
  }
  u32 location = shader->unknown001()->getTextureLocation("s0");
  u32 offsetsOffset = uniform.unknown001("ofs[0]");
  u32 rangeOffset = uniform.unknown001("range");
  uniform.setF32SetF32Array(offsetsOffset, offsets, 32);
  uniform.setF32SetVec4(rangeOffset, range);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown18[5]->unknown70, location);
  uniform.updateData();
  uniform.setUniformBlock();
  block->setStorageBuffer(0);
  grlib::CGLibCtlShader::setDispatchCompute(1, 1, 1);
  grlib::CGLibCtlShader::setMemoryBarrier();
}

void DrPixlPostObjToneMap::creaetMeasureLuminaceByRenderTarget() {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(1);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  wkPixlManRes *res = m_drPixlMan->unknown7f0;
  f32 offsets[32];
  f32 toneAveMin = res->unknown194;
  f32 toneAveMax = res->unknown198;
  f32 range[4] = {toneAveMin, toneAveMax, 0.0f, 0.0f};
  f32 size = 128.0f;
  for (int i = 0; i < 5; i++) {
    f32 tu = 1.0f / size;
    f32 scale = (size - 1.0f) / size;
    for (int x = 0; x < 2; x++) {
      for (int y = 0; y < 2; y++) {
        offsets[(x * 2 + y) * 2] = scale * (tu * static_cast<f32>(x) + tu * static_cast<f32>(x) - tu);
        offsets[(x * 2 + y) * 2 + 1] = scale * (tu * static_cast<f32>(y) + tu * static_cast<f32>(y) - tu);
      }
    }
    unknown18[i + 1]->setRenderTarget();
    shdList->bindQuadsTex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    u32 location = shader->unknown001()->getTextureLocation("s0");
    u32 offsetsOffset = uniform.unknown001("ofs[0]");
    u32 rangeOffset = uniform.unknown001("range");
    uniform.setF32SetF32Array(offsetsOffset, offsets, 8);
    uniform.setF32SetVec4(rangeOffset, range);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*unknown18[i]->unknown70, location);
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderQuads();
    unknown18[i + 1]->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(2);
    size = size * 0.5f;
  }
  shader = shdList->getPostShdObj(0x3b);
  shdList->bindShdVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  f32 tu = 1.0f / size;
  f32 scale = (size - 1.0f) / size;
  for (int x = 0; x < 4; x++) {
    for (int y = 0; y < 4; y++) {
      offsets[(x * 4 + y) * 2] = tu * 0.5f + scale * (tu + (tu * static_cast<f32>(x) + tu * static_cast<f32>(x)));
      offsets[(x * 4 + y) * 2 + 1] = tu * 0.5f + scale * (tu + (tu * static_cast<f32>(y) + tu * static_cast<f32>(y)));
    }
  }
  DrPixlRenderTarget *target;
  if ((unknownb4 & 1) != 0) {
    target = unknown98;
    unknownb4 |= 2;
  } else {
    target = unknowna0;
    unknownb4 |= 4;
  }
  target->setRenderTarget();
  u32 location = shader->unknown001()->getTextureLocation("s0");
  u32 offsetsOffset = uniform.unknown001("ofs[0]");
  u32 rangeOffset = uniform.unknown001("range");
  uniform.setF32SetF32Array(offsetsOffset, offsets, 32);
  uniform.setF32SetVec4(rangeOffset, range);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*unknown18[5]->unknown70, location);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  target->setColorInvalidate();
  unknowna8 = target;
}

void DrPixlPostObjToneMap::debugRender() {
  for (s32 i = 0; i < 5; i++) {
    unknown18[i]->debugRender(i * 256, 0, 256, 256, false, false, 1.0f, true);
  }
  unknown18[5]->debugRender(0, 256, 256, 256, false, false, 1.0f, true);
}

// Inferred role: keeps the bloom strength in the tone bloom range, the minimum winning; original name unknown.
static void unknown942(f32 &value, const DrPixlPostParm *parm) {
  if (parm->m_toneBlmMax < value) {
    value = parm->m_toneBlmMax;
  }
  if (parm->m_toneBlmMin > value) {
    value = parm->m_toneBlmMin;
  }
}

// Inferred role: moves a luminance towards a target by a ratio in log space; original name unknown.
static inline void unknown943(f32 &value, f32 target, f32 rate) { value = powf(2.7182817f, logf(value) + rate * (logf(target) - logf(value))); }

void DrPixlPostObjToneMap::updateByRenderTarget() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 toneStr = 1.0f;
  f32 blmStr = 1.0f;
  f32 current = 0.0f;
  bool toneMapOn = parm->m_toneMapOn;
  bool isFixed = parm->unknown01;
  if (toneMapOn) {
    DrPixlRenderTarget *target = nullptr;
    if ((unknownb4 & 1) != 0) {
      if ((unknownb4 & 2) != 0) {
        target = unknown98;
      }
    } else if ((unknownb4 & 4) != 0) {
      target = unknowna0;
    }
    f32 sample = 1.0f;
    bool isDark = false;
    if (!isFixed) {
      if (target != nullptr) {
        sample = target->unknown70->get1PixelTextureInfo();
        if (sample <= 0.00001f) {
          isDark = true;
        }
      } else {
        isDark = true;
      }
    }
    current = m_drPixlMan->unknown7f0->unknown190;
    if (!isFixed && !isDark) {
      if (current == 0.0f) {
        current = sample;
      } else {
        f32 rate = !(sample >= current) ? parm->unknown38 : parm->unknown34;
        unknown943(current, sample, rate);
      }
    }
    f32 scaled = current * parm->m_toneRatio;
    f32 low = parm->m_toneMin;
    f32 high = parm->m_toneMax;
    f32 minimum = low <= high ? low : high;
    f32 tone = mm::clamp(scaled, minimum, high);
    if (!isFixed) {
      f32 rate = tone >= unknownb0 ? parm->unknown34 : parm->unknown38;
      unknown943(unknownb0, tone, rate);
    }
    if (parm->unknownf54) {
      unknownb8 = 2;
    }
    if (unknownb8 >= 0) {
      current = parm->m_toneMax * parm->unknown2c;
      unknownb0 = parm->m_toneMax;
      unknownb8--;
    }
    if (parm->unknown03) {
      current = parm->unknown04 / parm->m_toneRatio;
      unknownb0 = parm->unknown04;
    }
    toneStr = 1.0f / unknownb0;
    blmStr = unknownb0 * parm->m_toneBlmRatio;
    unknown942(blmStr, parm);
  }
  m_drPixlMan->setToneStr(toneStr, blmStr, current);
}

// Forms of the code shared with updateByRenderTarget that do not match, counted here and there: one inline member from the adaptation to unknown942 is not
// inlined (103 and 106 instructions for 192 and 196); the buffer choice in a template (there 193); `mm::min(low, high)` gives `fcsel mi` for `ls` (1 row);
// unknown942 written back as mm::max(mm::min()) gives 201 and 205.
void DrPixlPostObjToneMap::updateByCompute() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 toneStr = 1.0f;
  f32 blmStr = 1.0f;
  f32 current = 0.0f;
  bool toneMapOn = parm->m_toneMapOn;
  bool isFixed = parm->unknown01;
  if (toneMapOn) {
    grlib::CGLibOneUniformBlock *target = nullptr;
    if ((unknownb4 & 1) != 0) {
      if ((unknownb4 & 2) != 0) {
        target = &unknown48;
      }
    } else if ((unknownb4 & 4) != 0) {
      target = &unknown70;
    }
    f32 sample = 1.0f;
    bool isDark = false;
    if (!isFixed) {
      if (target != nullptr) {
        sample = *static_cast<f32 *>(target->getMapping());
        if (sample <= 0.00001f) {
          isDark = true;
        }
      } else {
        isDark = true;
      }
    }
    current = m_drPixlMan->unknown7f0->unknown190;
    if (!isFixed && !isDark) {
      if (current == 0.0f) {
        current = sample;
      } else {
        f32 rate = !(sample >= current) ? parm->unknown38 : parm->unknown34;
        unknown943(current, sample, rate);
      }
    }
    f32 scaled = current * parm->m_toneRatio;
    f32 low = parm->m_toneMin;
    f32 high = parm->m_toneMax;
    f32 minimum = low <= high ? low : high;
    f32 tone = mm::clamp(scaled, minimum, high);
    if (!isFixed) {
      f32 rate = tone >= unknownb0 ? parm->unknown34 : parm->unknown38;
      unknown943(unknownb0, tone, rate);
    }
    if (parm->unknownf54) {
      unknownb8 = 2;
    }
    if (unknownb8 >= 0) {
      current = parm->m_toneMax * parm->unknown2c;
      unknownb0 = parm->m_toneMax;
      unknownb8--;
    }
    if (parm->unknown03) {
      current = parm->unknown04 / parm->m_toneRatio;
      unknownb0 = parm->unknown04;
    }
    toneStr = 1.0f / unknownb0;
    blmStr = unknownb0 * parm->m_toneBlmRatio;
    unknown942(blmStr, parm);
  }
  m_drPixlMan->setToneStr(toneStr, blmStr, current);
}

} // namespace ml
