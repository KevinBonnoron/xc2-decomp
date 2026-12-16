#pragma once
#include <stddef.h>

#include "dr/dr_pixl_post_obj.h"
#include "types.h"

namespace ml {

class DrMan;
class DrPixlMan;
class DrPixlPostMan;
class DrPixlRenderTarget;

class DrPixlPostObjSSR : public DrPixlPostObj {
public:
  DrPixlPostObjSSR(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan);
  ~DrPixlPostObjSSR();
  void setClear();
  void resetColorBuff();
  void update();
  void render();
  void raymarch2();
  void temporalSuperSampling2();
  void debugRender();
  void releaseColorBuff();
  // The result is the render target: DrShdLgtGlobalIBL::renderByLinkList (0x7100897334) reads its texture at 0x70.
  DrPixlRenderTarget *getReflectionTexture() const;

  u32 unknown18; // Inferred role: clear request; original member name unknown.
  u8 _1c[0x20 - 0x1c];
  DrPixlRenderTarget *unknown20; // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *m_reflectionTexture[2];
  DrPixlRenderTarget *unknown38; // Inferred role: render target; original member name unknown.
};

static_assert(offsetof(DrPixlPostObjSSR, unknown18) == 0x18, "");
static_assert(offsetof(DrPixlPostObjSSR, unknown20) == 0x20, "");
static_assert(offsetof(DrPixlPostObjSSR, m_reflectionTexture) == 0x28, "");
static_assert(offsetof(DrPixlPostObjSSR, unknown38) == 0x38, "");

} // namespace ml
