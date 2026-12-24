#pragma once
#include "grlib/cglib_texture_buffer.h"
#include "types.h"

namespace ml {

class DrPixlFormat {
public:
  static f32 getPixelScale(u32 format);

  static GrlDepthFormat s_ShadowFormat;
  static GrlSurfaceFormat s_BlurVelFormat;
  static GrlSurfaceFormat s_BlurOutFormat;
  static GrlSurfaceFormat s_BlurMaskFormat;
  static GrlSurfaceFormat s_ToneMapFormat;
  static GrlSurfaceFormat s_DirShadowFormat;
  static GrlSurfaceFormat s_MrtFormat[19];
  static GrlDepthFormat s_ZBufferFormat;
  static GrlSurfaceFormat s_BackFaceDepth;
  static GrlSurfaceFormat s_SeparateCol;
  static GrlSurfaceFormat s_ResponsiveAAMask;
  static GrlDepthFormat s_UnbranchZBufferFormat;
  static GrlSurfaceFormat s_LgtLinkGIBFadeList;
  static GrlSurfaceFormat s_LgtLinkGIBIndexMask;
  static GrlSurfaceFormat s_LgtLinkPremTextureArray;
  static GrlSurfaceFormat s_TMAAFormat;
  static GrlSurfaceFormat s_ShwRayFormat;      // Name from the game symbol _ZN2ml12DrPixlFormat14s_ShwRayFormatE.
  static GrlSurfaceFormat s_ShwRaytraceFormat; // Name from the game symbol _ZN2ml12DrPixlFormat19s_ShwRaytraceFormatE.
  static GrlSurfaceFormat s_DofCalcFormat;     // Name from the game symbol _ZN2ml12DrPixlFormat15s_DofCalcFormatE.
  static GrlSurfaceFormat s_DofLastFormat;     // Name from the game symbol _ZN2ml12DrPixlFormat15s_DofLastFormatE.
  static GrlSurfaceFormat s_DofCalcSampFormat; // Name from the game symbol _ZN2ml12DrPixlFormat19s_DofCalcSampFormatE.
  static GrlSurfaceFormat s_DofAutoFormat;     // Name from the game symbol _ZN2ml12DrPixlFormat15s_DofAutoFormatE.
  static GrlSurfaceFormat s_BloomFormat;       // Name from the game symbol _ZN2ml12DrPixlFormat13s_BloomFormatE.
  static GrlSurfaceFormat s_DepthBufferFormat;
  static GrlSurfaceFormat s_QuaterNormalFormat;
  static GrlSurfaceFormat s_SsrFormat;
  static GrlSurfaceFormat s_VolumeFormat; // Name from the game symbol _ZN2ml12DrPixlFormat14s_VolumeFormatE (the static DrPixlPostObjVolume::calcColorBuff reads).
  static GrlSurfaceFormat s_SSAOWorkFormat;
  static GrlSurfaceFormat s_SSAOOutFormat;
  static const f32 s_fPixelScale[19]; // Name from the game symbol _ZN2ml12DrPixlFormat13s_fPixelScaleE; also in torna and xc1de.
};

} // namespace ml
