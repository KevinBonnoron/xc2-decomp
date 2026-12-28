#include "dr/dr_pixl_post_obj.h"

#include <math.h>
#include <stdlib.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_bloom.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"

namespace ml {

DrPixlPostObj::DrPixlPostObj(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : m_drMan(drMan), m_drPixlMan(pixlMan), m_drPixlPostMan(postMan) {}

float DrPixlPostObj::gaussianDistribution(float x, float y, float rho) {
  float g = 1.0f / sqrtf(rho * 6.2831855f * rho);
  g *= expf((x * x + y * y) / (rho * -2.0f * rho));
  return g;
}

void DrPixlPostObj::getSampleOffsetDownScale4x4(int width, int height, float *offsets) {
  float w = static_cast<float>(width);
  float h = static_cast<float>(height);
  float scaleU = 1.0f;
  float scaleV = 1.0f;
  if (width > 1) {
    scaleU = (w - 1.0f) / w;
  }
  float tu = 1.0f / w;
  float tv = 1.0f / h;
  if (height > 1) {
    scaleV = (h - 1.0f) / h;
  }
  int index = 0;
  for (int y = -2; y < 2; y++) {
    for (int x = -2; x < 2; x++) {
      offsets[index * 2] = tu * 0.5f + tu * static_cast<float>(x) * scaleU;
      offsets[index * 2 + 1] = tv * 0.5f + tv * static_cast<float>(y) * scaleV;
      index++;
    }
  }
}

void DrPixlPostObj::calc1PixlOfs(float &x, float &y) {
  int ix = static_cast<int>(x);
  int iy = static_cast<int>(y);
  ix += ix & 1;
  iy += iy & 1;
  x = static_cast<float>(ix);
  y = static_cast<float>(iy);
}

void DrPixlPostObj::getSampleOffsets_DownScale2x2(int width, int height, float *offsets) {
  float tu = 1.0f / static_cast<float>(width);
  float tv = 1.0f / static_cast<float>(height);
  offsets[0] = tu * -0.5f;
  offsets[1] = tv * -0.5f;
  offsets[2] = tu * 0.5f;
  offsets[3] = tv * -0.5f;
  offsets[4] = tu * -0.5f;
  offsets[5] = tv * 0.5f;
  offsets[6] = tu * 0.5f;
  offsets[7] = tv * 0.5f;
}

// Inferred role: gaussian weight exp(-(x * x + y * y) / (2 * rho * rho)) / sqrt(2 * pi * rho * rho) of the blur kernels, inlined into the three
// functions below (four call sites); original name unknown. Not gaussianDistribution: the compiled body of that function (`rho * -2.0f * rho`,
// fmov #-2.0 and fmul) differs from the code the blur functions have (`-(x * x + y * y) / ((rho + rho) * rho)`: fadd, fneg, fdiv; 0x7100851d9c,
// 0x7100851ed8, 0x7100852014), so they cannot call it (tried: calling gaussianDistribution from this helper breaks all three). The name is the first
// of this file's sequence: it overloads the header's unknown001, and unknown002 and unknown003 would clash with other files of the unity unit dr.cpp
// (dr_pixl_shadow_man.cpp declares the table unknown002).
static f32 unknown001(f32 x, f32 y, f32 rho) {
  f32 g = 1.0f / sqrtf(rho * 6.2831855f * rho);
  g *= expf(-(x * x + y * y) / (2.0f * rho * rho));
  return g;
}

// 0x7100851d9c. The weight is bound by reference before the call because the game computes the address `index | 2` before calling sqrtf/expf and
// keeps it in x24 (writing offsets[index + 2] directly, or a value local, fails to match).
void DrPixlPostObj::getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum = 0.0f;
  int taps = 0;
  int index = 0;
  for (int i = -count; i <= count; i++) {
    offsets[index] = 1.0f / width * static_cast<f32>(i);
    offsets[index + 1] = 0.0f;
    f32 &weight = offsets[index + 2];
    weight = unknown001(static_cast<f32>(i), 0.0f, rho);
    sum += weight;
    index += 4;
    taps++;
  }
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
}

// Same as getSampleOffsets_GaussBlur_Horizontally, 0x7100851ed8.
void DrPixlPostObj::getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho) {
  f32 sum = 0.0f;
  int taps = 0;
  int index = 0;
  for (int i = -count; i <= count; i++) {
    offsets[index] = 0.0f;
    offsets[index + 1] = 1.0f / height * static_cast<f32>(i);
    f32 &weight = offsets[index + 2];
    weight = unknown001(static_cast<f32>(i), 0.0f, rho);
    sum += weight;
    index += 4;
    taps++;
  }
  for (int i = 0; i < taps; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / sum * multiplier;
  }
}

// 0x7100852014; the weights use unknown001 like the two blur functions above.
void DrPixlPostObj::getSampleOffsets_Bloom(int width, f32 *offsets, f32 *weights, f32 rho, f32 multiplier, int axis) {
  f32 texel = 1.0f / static_cast<f32>(width);
  weights[0] = unknown001(0.0f, 0.0f, rho) * multiplier;
  offsets[0] = 0.0f;
  offsets[1] = 0.0f;
  for (int i = 1; i < 8; i++) {
    offsets[i * 2] = 0.0f;
    offsets[i * 2 + 1] = 0.0f;
    offsets[i * 2 + axis] = texel * static_cast<f32>(i);
    weights[i] = unknown001(static_cast<f32>(i), 0.0f, rho) * multiplier;
  }
  for (int i = 1; i < 8; i++) {
    weights[i + 7] = weights[i];
    offsets[(i + 7) * 2] = 0.0f;
    offsets[(i + 7) * 2 + 1] = 0.0f;
    offsets[(i + 7) * 2 + axis] = -offsets[i * 2 + axis];
  }
}

void DrPixlPostObj::setShader3DTexture(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &texture) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int location = shader->unknown001()->getTextureLocation("t3d");
  apCache->begin3DTextureSampling();
  apCache->setTexture(texture, location);
}

void DrPixlPostObj::setShader3DTexture(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &texture, const grlib::CGLibTextureBuffer &shadowTexture) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int location = shader->unknown001()->getTextureLocation("t3d");
  int shadowLocation = shader->unknown001()->getTextureLocation("tSb");
  apCache->begin3DTextureSampling();
  apCache->setTexture(texture, location);
  apCache->setTexture(shadowTexture, shadowLocation);
}

void DrPixlPostObj::setShader3DTextureTransZ(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &nearTexture, const grlib::CGLibTextureBuffer &farTexture) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int nearLocation = shader->unknown001()->getTextureLocation("t3dNear");
  int farLocation = shader->unknown001()->getTextureLocation("t3dFar");
  apCache->begin3DTextureSampling();
  apCache->setTexture(nearTexture, nearLocation);
  apCache->setTexture(farTexture, farLocation);
}

void DrPixlPostObj::setShader3DTextureTransZ(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &nearTexture, const grlib::CGLibTextureBuffer &nearShadowTexture,
                                             const grlib::CGLibTextureBuffer &farTexture, const grlib::CGLibTextureBuffer &farShadowTexture) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int nearLocation = shader->unknown001()->getTextureLocation("t3dNear");
  int farLocation = shader->unknown001()->getTextureLocation("t3dFar");
  int nearShadowLocation = shader->unknown001()->getTextureLocation("tSbNear");
  int farShadowLocation = shader->unknown001()->getTextureLocation("tSbFar");
  apCache->begin3DTextureSampling();
  apCache->setTexture(nearTexture, nearLocation);
  apCache->setTexture(farTexture, farLocation);
  apCache->setTexture(nearShadowTexture, nearShadowLocation);
  apCache->setTexture(farShadowTexture, farShadowLocation);
}

void DrPixlPostObj::setUVScale_UB(grlib::CGLibUniformEtcUtility &uniform, DrShdDataObj *shader, const DrPixlRenderTarget *target, bool isFilter, u32 location, u32 offset) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  f32 scale[4];
  scale[0] = 1.0f;
  scale[1] = 1.0f;
  scale[2] = 0.0f;
  scale[3] = 0.0f;
  if (isFilter) {
    apCache->beginTexSampling(2, 1);
  } else {
    apCache->beginTexSampling(2, 0);
  }
  apCache->setTexture(*target->unknown70, location);
  uniform.setF32SetVec4(offset, scale);
}

// Ruling 8: the shader pass preamble (shdList->unknown001(), unknown002, the uniform utility, setUseUniformBlock) is written out like in the other post passes (the
// game writes each one out: no call to a shared function at 0x7100852860; the preamble helper forms are measured in dr_mdo_sml_shadow_man.cpp). The scale vector
// `(w - 1) / w, (h - 1) / h, 1 / (2w), 1 / (2h)` is the shared helper unknown950 of the post passes (111 instructions with it and written out).
void DrPixlPostObj::setScaleShader(DrPixlRenderTarget *source) {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->unknown001();
  shdList->unknown002(shader);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 offset = uniform.unknown001("gScal");
  f32 width = static_cast<f32>(source->unknownbc);
  f32 height = static_cast<f32>(source->unknownc0);
  f32 scale[4];
  unknown950(scale, width, height);
  // The game calls getBuff() and adds the byte offset itself (0x7100852988), without the offset test of setF32SetVec4: same form as
  // DrPixlPostObjMotionBlur::lastRender (0x7100858dbc).
  grlib::ShdF32SetVec4(reinterpret_cast<f32 *>(uniform.getBuff() + offset), scale);
  uniform.updateData();
  uniform.setUniformBlock();
  int location = shader->unknown001()->getTextureLocation("s0");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*source->unknown70, location);
  shdList->renderQuads();
}

void DrPixlPostObj::setShaderBloom(DrShdDataObj *shader, grlib::CGLibUniformEtcUtility &uniform) {
  int location0 = (shader->unknown38 + shader->unknown58)->getTextureLocation("b0");
  int location1 = (shader->unknown38 + shader->unknown58)->getTextureLocation("b1");
  int location2 = (shader->unknown38 + shader->unknown58)->getTextureLocation("b2");
  int location3 = (shader->unknown38 + shader->unknown58)->getTextureLocation("b3");
  int location4 = (shader->unknown38 + shader->unknown58)->getTextureLocation("b4");
  u32 ratOffset = uniform.unknown001("rat[0]");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 1);
  DrPixlPostObjBloom *bloom = m_drPixlPostMan->m_drPixlPostObjBloom;
  apCache->setTexture(*bloom->unknown38[0]->unknown70, location0);
  apCache->setTexture(*bloom->unknown38[1]->unknown70, location1);
  apCache->setTexture(*bloom->unknown38[2]->unknown70, location2);
  apCache->setTexture(*bloom->unknown38[3]->unknown70, location3);
  apCache->setTexture(*bloom->unknown38[4]->unknown70, location4);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 total = 0.0f;
  for (int i = 0; i < 5; i++) {
    total += postParm->m_blmWeight[0][i];
  }
  if (total == 0.0f) {
    total = 1.0f;
  }
  bool isNormalize = postParm->unknownf70 && 1.0f < total;
  mm::Vec4 ratio[5];
  for (int i = 0; i < 5; i++) {
    f32 &secondWeight = ratio[i].y;
    ratio[i].x = postParm->m_blmWeight[0][i];
    if (isNormalize) {
      ratio[i].x /= total;
    }
    secondWeight = postParm->m_blmWeight[1][i];
    ratio[i].z = 0.25f / static_cast<f32>(bloom->unknown38[i]->unknownbc);
    ratio[i].w = 0.25f / static_cast<f32>(bloom->unknown38[i]->unknownc0);
  }
  uniform.setF32SetF32Array(ratOffset, &ratio[0].x, 20);
}

void DrPixlPostObj::getLightMatrix(mm::Mat44 *matrix, const mm::Vec3 &position, const mm::Vec3 &target, const mm::Vec3 &up) {
  mm::Vec3 axisZ = position - target;
  axisZ.unknown006();
  mm::Vec3 axisX;
  axisX.unknown004(up, axisZ);
  axisX.unknown006();
  mm::Vec3 axisY;
  axisY.unknown004(axisZ, axisX);
  axisY.unknown006();
  matrix->unknown027(axisX, axisY, axisZ, position);
}

void DrPixlPostObj::getSampleOffsets_GaussBlur5x5(f32 width, f32 height, f32 *offsets, f32 multiplier) {
  f32 tu = 1.0f / width;
  f32 tv = 1.0f / height;
  int count = 0;
  int index = 0;
  f32 totalWeight = 0.0f;
  for (int x = -2; x <= 2; x++) {
    for (int y = -2; y <= 2; y++) {
      if (abs(x) + abs(y) > 2 || (x == 0 && y == 0)) {
        continue;
      }
      offsets[index] = tu * x;
      offsets[index + 1] = tv * y;
      // Measured against the game (0x7100851c2c): with `offsets[index + 2]` written out clang folds the +8 into the address of the pair store
      // (add x8, x19, x26, lsl #2; str s0, [x8, #8]); the game keeps sext(index) + 2 as its own index register (3 rows).
      int weightIndex = index + 2;
      f32 weight = unknown001(static_cast<f32>(x), static_cast<f32>(y), 1.0f);
      offsets[weightIndex] = weight;
      totalWeight += weight;
      index += 4;
      count++;
    }
  }
  for (int i = 0; i < count; i++) {
    offsets[i * 4 + 2] = offsets[i * 4 + 2] / totalWeight * multiplier;
  }
}

} // namespace ml
