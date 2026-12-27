#pragma once
#include <stddef.h>

#include "mm_math/mm_pnt.h"
#include "types.h"

namespace grlib {
class CGLibRenderTarget;
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

class DrMan;

class DrPixlRenderTarget;

class DrPixlShadowRaytrace {
public:
  explicit DrPixlShadowRaytrace(DrMan *man);
  ~DrPixlShadowRaytrace();
  enum BlurAxis {
    BLUR_AXIS_UNKNOWN_1 = 1,
    BLUR_AXIS_UNKNOWN_2 = 2,
  };

  void update();
  void resetColorBuff();
  void releaseColorBuff();
  void debugRender();
  void render_beforeTemporal();
  void raytracePass();
  void temporalFiltering();
  void blurPass();
  void blurPassSub(BlurAxis axis, DrPixlRenderTarget *source, DrPixlRenderTarget *destination);
  grlib::CGLibRenderTarget *getTemporalOutputTexture();
  grlib::CGLibRenderTarget *getTemporalHistoryTexture();
  grlib::CGLibTextureBuffer *getScreenSpaceShadow() const;

  DrMan *m_drMan;         // Inferred role: driver manager; original member name unknown.
  mm::Pnt<u32> unknown08; // Inferred role: size of the shadow buffers; original member name unknown.
  bool unknown10;         // Inferred role: blur enable; original member name unknown.
  u8 _11[0x18 - 0x11];
  DrPixlRenderTarget *unknown18;    // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown20[2]; // Inferred role: temporal textures; original member name unknown.
  DrPixlRenderTarget *unknown30;    // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown38;    // Inferred role: render target; original member name unknown.
};

static_assert(offsetof(DrPixlShadowRaytrace, unknown10) == 0x10, "");
static_assert(offsetof(DrPixlShadowRaytrace, unknown18) == 0x18, "");
static_assert(offsetof(DrPixlShadowRaytrace, unknown20) == 0x20, "");
static_assert(offsetof(DrPixlShadowRaytrace, unknown30) == 0x30, "");
static_assert(offsetof(DrPixlShadowRaytrace, unknown38) == 0x38, "");

} // namespace ml
