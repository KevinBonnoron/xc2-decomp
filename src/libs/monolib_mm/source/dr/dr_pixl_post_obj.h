#pragma once

#include "dr/dr_pixl_render_target.h"
#include "grlib/cglib_render_target.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
class CGLibUniformEtcUtility;
} // namespace grlib

namespace mm {
struct Mat44;
struct Vec3;
} // namespace mm

namespace ml {

class DrMan;
class DrPixlMan;
class DrPixlPostMan;
class DrShdDataObj;

// Inferred role: releases and deletes a render target; original name unknown.
inline void unknown001(grlib::CGLibRenderTarget *&target) {
  grlib::CGLibRenderTarget *renderTarget = target;
  if (renderTarget != nullptr) {
    renderTarget->releaseWork();
    delete renderTarget;
    target = nullptr;
  }
}

// Inferred role: releases and deletes a render target typed with the derived class, through the base class with unknown001 (a delete through
// DrPixlRenderTarget * gives other code). Named apart from unknown001 because other post objects have their own template unknown001(T *&) that
// deletes through the derived type; original name unknown.
inline void unknown120(DrPixlRenderTarget *&target) {
  grlib::CGLibRenderTarget *renderTarget = target;
  if (renderTarget != nullptr) {
    unknown001(renderTarget);
    target = nullptr;
  }
}

// Inferred role: fills the four floats of the "gScal" vector of a post pass from the size of the source target: `(w - 1) / w`, `(h - 1) / h`, `1 / (2w)`,
// `1 / (2h)`; original name unknown. The game writes the four statements out in every post pass (16 functions of DrPixlMan, DrPixlPostMan and the post
// objects, ScreenRenderManager::RenderBufferWithFXAA of ptlib too); a helper inlines to the same code in all of them.
inline void unknown950(f32 *scale, f32 width, f32 height) {
  scale[0] = (width - 1.0f) / width;
  scale[1] = (height - 1.0f) / height;
  scale[2] = 1.0f / (width + width);
  scale[3] = 1.0f / (height + height);
}

class DrPixlPostObj {
public:
  DrPixlPostObj(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan);
  static float gaussianDistribution(float x, float y, float rho);
  static void getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho);
  static void getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, int count, f32 *offsets, f32 multiplier, f32 rho);
  static void getSampleOffsets_Bloom(int width, f32 *offsets, f32 *weights, f32 rho, f32 multiplier, int axis);
  static void getSampleOffsetDownScale4x4(int width, int height, float *offsets);
  static void calc1PixlOfs(float &x, float &y);
  static void getSampleOffsets_DownScale2x2(int width, int height, float *offsets);
  static void getSampleOffsets_GaussBlur5x5(f32 width, f32 height, f32 *offsets, f32 multiplier);
  static void getLightMatrix(mm::Mat44 *matrix, const mm::Vec3 &position, const mm::Vec3 &target, const mm::Vec3 &up);
  void setShader3DTexture(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &texture);
  void setShader3DTexture(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &texture, const grlib::CGLibTextureBuffer &shadowTexture);
  void setShader3DTextureTransZ(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &nearTexture, const grlib::CGLibTextureBuffer &farTexture);
  void setShader3DTextureTransZ(DrShdDataObj *shader, const grlib::CGLibTextureBuffer &nearTexture, const grlib::CGLibTextureBuffer &nearShadowTexture, const grlib::CGLibTextureBuffer &farTexture,
                                const grlib::CGLibTextureBuffer &farShadowTexture);
  void setUVScale_UB(grlib::CGLibUniformEtcUtility &uniform, DrShdDataObj *shader, const DrPixlRenderTarget *target, bool isFilter, u32 location, u32 offset);
  void setScaleShader(DrPixlRenderTarget *source);
  void setShaderBloom(DrShdDataObj *shader, grlib::CGLibUniformEtcUtility &uniform);

  DrMan *m_drMan;                 // Inferred role: driver manager; original member name unknown.
  DrPixlMan *m_drPixlMan;         // Inferred role: pixel manager; original member name unknown.
  DrPixlPostMan *m_drPixlPostMan; // Inferred role: post manager; original member name unknown.
};

} // namespace ml
