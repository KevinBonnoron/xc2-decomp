#pragma once

#include "dr/dr_light_man.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

// Helpers of the light uniforms which DrShdLgtTileBasedDr::render (0x710089ee60) and DrShdLgtClustered::render (0x71008926a4) share.
namespace ml {

// Inferred role: the colors of the first two directional lights, zero when dropped or missing. Original name unknown.
static f32 *unknown061(mm::Vec4 *light, const DrLightMan *lightMan, s32 lightCount, bool isOff) {
  if (isOff) {
    light[1] = mm::Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    light[0] = mm::Vec4(0.0f, 0.0f, 0.0f, 0.0f);
  } else {
    if (lightCount > 0) {
      light[0].x = lightMan->unknown16c[0].r;
      light[0].y = lightMan->unknown16c[0].g;
      light[0].z = lightMan->unknown16c[0].b;
      light[0].w = 0.0f;
    } else {
      light[0] = mm::Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (lightCount > 1) {
      light[1].x = lightMan->unknown16c[1].r;
      light[1].y = lightMan->unknown16c[1].g;
      light[1].z = lightMan->unknown16c[1].b;
      light[1].w = 0.0f;
    } else {
      light[1] = mm::Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
  }
  return &light[0].x;
}

// Inferred role: shadow color scaled by the sun shadow strength. Original name unknown.
static void unknown062(f32 *out, mm::Col3 color, f32 scale) {
  mm::Vec4 vec(color.r * scale, color.g * scale, color.b * scale, 1.0f - scale);
  grlib::ShdF32SetVec4(out, &vec.x);
}

// Inferred role: uv scale and half texel of the shadow map; unwritten without one. Original name unknown.
static void unknown063(f32 *out, const grlib::CGLibTextureBuffer *shadowMap) {
  mm::Vec4 vec;
  if (shadowMap != nullptr) {
    f32 shadowWidth = static_cast<f32>(shadowMap->getWidth());
    f32 shadowHeight = static_cast<f32>(shadowMap->getHeight());
    vec.x = (shadowWidth - 1.0f) / shadowWidth;
    vec.y = (shadowHeight - 1.0f) / shadowHeight;
    vec.z = 1.0f / (shadowWidth + shadowWidth);
    vec.w = 1.0f / (shadowHeight + shadowHeight);
  }
  // Decision 62: the game passes this value unset when there is no shadow map (cbz at 0x710089f7d0, the four stores skipped, add x1, sp, #128 at 0x710089f82c). About 30 forms that write it first do
  // not match: one variable shared with the block before gives 1260 of 1262, a second initialised one 16 bytes more of frame.
  grlib::ShdF32SetVec4(out, &vec.x);
}

} // namespace ml
