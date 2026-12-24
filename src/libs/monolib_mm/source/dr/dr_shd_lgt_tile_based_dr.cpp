#include "dr/dr_shd_lgt_tile_based_dr.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_fog_man.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_light_man.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_deferred.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_tssao.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_shadow_raytrace.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_lgt_obj.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/mem_manager.h"
#include <math.h>

namespace ml {

DrShdLgtTileBasedDr::DrShdLgtTileBasedDr(DrMan *drMan) : m_drMan(drMan), unknown378(nullptr), unknown380(0), unknown384(0), unknown388(nullptr), unknown390(nullptr) { createWork(); }

DrShdLgtTileBasedDr::~DrShdLgtTileBasedDr() {
  if (unknown378 != nullptr) {
    mtl::MemManager::deallocate(unknown378, 0, false);
    unknown378 = nullptr;
  }
}

void DrShdLgtTileBasedDr::createWork() {
  for (int i = 0; i < 4; i++) {
    int num = i == 0 ? 0x100 : 0x10;
    int pntSize = num * 0x30;
    int sptSize = num * 0x40;
    unknown001 &view = unknown18[i];
    view.unknown00.setup(pntSize);
    view.unknown38.setup(sptSize);
    view.unknown70.setup(0x280);
    view.unknowna8.setupArray(0x1b);
    u32 size = 0x10;
    view.unknowna8.unknown0c = 0;
    for (int j = 0; j < 0x1b; j++) {
      view.unknowna8.unknown0c += (size + (-size & 0xff)) * 2;
    }
    view.unknowna8.unknown002();
    for (int j = 0; j < 0x1b; j++) {
      view.unknowna8.unknown0c += view.unknowna8[j].setupArray(size, view.unknowna8.unknown18, view.unknowna8.unknown0c);
    }
  }
  addViewInfo(0);
}

void DrShdLgtTileBasedDr::stockPntList(DrLightObjPnt *light) {
  unknown001 &view = unknown18[unknown08];
  int num = unknown08 == 0 ? 0x100 : 0x10;
  if (num == view.unknownd0) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown380 -= sizeof(unknown002);
  unknown002 *entry = static_cast<unknown002 *>(unknown388);
  unknown388 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  entry->unknown10 = viewPosition.x;
  entry->unknown14 = viewPosition.y;
  entry->unknown18 = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknown90.r;
  entry->unknown04 = light->unknown90.g;
  entry->unknown08 = light->unknown90.b;
  entry->unknown0c = light->unknownb4[0];
  entry->unknown20 = 1.0f / light->m_size;
  entry->unknown24 = 0.0f;
  // The game scales by 255.0f (0x7100f65754), converts with fcvtzs and inserts the flag with bfi into bit 31 (0x710089eb88-0x710089eb94);
  // the flag first and the mask spelling are the only form that matched.
  entry->unknown28 = (static_cast<u32>(light->unknowna0) << 31) | (static_cast<u32>(static_cast<int>(light->unknownb4[1] * 255.0f)) & 0x7fffffff);
  entry->unknown2c = light->unknowna4;
  view.unknownd0++;
}

void DrShdLgtTileBasedDr::stockSptList(DrLightObjSpt *light) {
  unknown001 &view = unknown18[unknown08];
  int num = unknown08 == 0 ? 0x100 : 0x10;
  if (num == view.unknownd4) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown384 -= sizeof(unknown003);
  unknown003 *entry = static_cast<unknown003 *>(unknown390);
  unknown390 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  mm::Vec3 direction = mm::unknown019(matrix, -light->unknown90);
  direction.unknown001();
  f32 halfAngle = light->unknownbc * 0.5f;
  f32 innerAngle = halfAngle * (1.0f - light->unknowne0);
  f32 range = fabsf(halfAngle - innerAngle);
  entry->unknown10 = viewPosition.x;
  entry->unknown14 = viewPosition.y;
  entry->unknown18 = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknownb0.r;
  entry->unknown04 = light->unknownb0.g;
  entry->unknown08 = light->unknownb0.b;
  entry->unknown0c = light->unknowndc;
  entry->unknown20 = cosf(halfAngle);
  if (range > 0.0001f) {
    entry->unknown24 = 1.0f / (cosf(innerAngle) - cosf(halfAngle));
  } else {
    entry->unknown24 = 999999995904.0f;
  }
  entry->unknown28 = (static_cast<u32>(light->unknownc4) << 31) | (static_cast<u32>(static_cast<int>(light->unknowne4 * 255.0f)) & 0x7fffffff);
  entry->unknown2c = light->unknownc8;
  entry->unknown30 = direction.x;
  entry->unknown34 = direction.y;
  entry->unknown38 = direction.z;
  entry->unknown3c = 1.0f / light->m_size;
  view.unknownd4++;
}

void DrShdLgtTileBasedDr::stockBegin() {
  unknown001 &view = unknown18[unknown08];
  view.unknownd0 = 0;
  view.unknownd4 = 0;
  unknown380 = view.unknown00.m_size;
  unknown384 = view.unknown38.m_size;
  unknown388 = view.unknown00.getBuff();
  unknown390 = view.unknown38.getBuff();
}

void DrShdLgtTileBasedDr::update() {}

void DrShdLgtTileBasedDr::addViewInfo(int cate) {}

void DrShdLgtTileBasedDr::delViewInfo(int cate) {}

void DrShdLgtTileBasedDr::debugRender() {}

void DrShdLgtTileBasedDr::stockEnd() {}

// Inferred role: fills the toon directional light block of the light uniforms and returns it as floats.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtTileBasedDr::render (0x710089ee60). Tried: the block written out in render, 1259/1262 with two wrong branch targets.
static f32 *setToonLightParams(mm::Vec4 *light, const DrPixlPostParm *postParm, const DrLightMan *lightMan, const DrCalcViewWork *viewWork, s32 lightCount) {
  light[0].x = postParm->unknown2a4;
  light[0].y = postParm->unknown2a8;
  light[0].z = postParm->getToonDirLightScale();
  light[0].w = postParm->unknown2ac;
  mm::Vec4 zeroVec = mm::Vec4::zero;
  light[1].x = 1.0f;
  light[1].y = postParm->unknown2e4;
  light[1].z = postParm->unknown2ec;
  light[1].w = postParm->unknown2b0;
  light[3] = zeroVec;
  f32 maxValue = postParm->unknown2fc;
  light[3].x = postParm->unknown300 > maxValue ? maxValue : postParm->unknown300;
  f32 range = maxValue - light[3].x;
  light[3].y = 1.0f / (range > 0.000001f ? range : 0.000001f);
  light[2] = zeroVec;
  f32 intensity = 0.0f;
  if (postParm->unknown106a) {
    intensity = postParm->unknown2f4;
  }
  light[2].w = intensity < 0.999f ? intensity : 0.999f;
  if (lightCount != 0) {
    f32 lx = lightMan->unknown150.x;
    f32 ly = lightMan->unknown150.y;
    f32 lz = lightMan->unknown150.z;
    f32 sunX = lightMan->unknown110.x;
    f32 sunZ = lightMan->unknown110.z;
    if (postParm->unknown2dc == 1) {
      mm::Vec3 view3(lx * viewWork->unknown40.rows[0][0] + ly * viewWork->unknown40.rows[1][0] + lz * viewWork->unknown40.rows[2][0],
                     lx * viewWork->unknown40.rows[0][1] + ly * viewWork->unknown40.rows[1][1] + lz * viewWork->unknown40.rows[2][1],
                     lx * viewWork->unknown40.rows[0][2] + ly * viewWork->unknown40.rows[1][2] + lz * viewWork->unknown40.rows[2][2]);
      view3.unknown001();
      light[2].x = view3.x;
      light[2].y = view3.y;
      light[2].z = view3.z;
      mm::Vec3 horizontal(lx, 0.0f, lz);
      if (sqrtf(horizontal.x * horizontal.x + 0.0f + horizontal.z * horizontal.z) > 0.00001f) {
        horizontal.unknown001();
        mm::Vec3 sun(-sunX, 0.0f, -sunZ);
        sun.unknown002();
        light[1].z = (0.5f - (horizontal.x * sun.x + horizontal.y * sun.y + horizontal.z * sun.z) * 0.5f) * postParm->unknown2e0;
      } else {
        light[1].z = 0.0f;
      }
    } else {
      mm::Vec3 view3(lx * viewWork->unknown40.rows[0][0] + ly * viewWork->unknown40.rows[1][0] + lz * viewWork->unknown40.rows[2][0],
                     lx * viewWork->unknown40.rows[0][1] + ly * viewWork->unknown40.rows[1][1] + lz * viewWork->unknown40.rows[2][1],
                     lx * viewWork->unknown40.rows[0][2] + ly * viewWork->unknown40.rows[1][2] + lz * viewWork->unknown40.rows[2][2]);
      view3.unknown001();
      light[2].x = view3.x;
      light[2].y = view3.y;
      light[2].z = view3.z;
      light[1].x = 0.0f;
      light[1].y = 0.0f;
      light[1].z = 0.0f;
    }
  }
  return &light[0].x;
}

// Inferred role: the colors of the first two directional lights, zero when dropped or missing.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtTileBasedDr::render (0x710089ee60). Tried: the block written out in render, 1262/1262 with two wrong branch targets.
static f32 *setDirLightColors(mm::Vec4 *light, const DrLightMan *lightMan, s32 lightCount, bool isOff) {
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

// Inferred role: uv scale and half texel of the shadow map; unwritten without one.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtTileBasedDr::render (0x710089ee60). Tried: the block written out in render, 1261/1262 with one wrong branch target.
static void setShadowMapSize(f32 *out, const grlib::CGLibTextureBuffer *shadowMap) {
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

// Inferred role: shadow color scaled by the sun shadow strength.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtTileBasedDr::render (0x710089ee60). Tried: the block written out in render, 1262/1262 with the address of the vector set after its stores (2 blocks).
static void setShadowColor(f32 *out, mm::Col3 color, f32 scale) {
  mm::Vec4 vec(color.r * scale, color.g * scale, color.b * scale, 1.0f - scale);
  grlib::ShdF32SetVec4(out, &vec.x);
}

// Inferred role: view space sun axis and its weight from the view direction.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtTileBasedDr::render (0x710089ee60). Tried: the block written out in render, 1260/1262 with two wrong branch targets.
static mm::Vec4 calcSunAxis(const DrCalcViewWork *viewWork, const DrLightMan *lightMan) {
  f32 sunDirY = 0.0f;
  f32 sunDirX = 0.0f;
  f32 sunDirZ = 0.0f;
  if (lightMan->unknown168 > 0) {
    sunDirX = lightMan->unknown190[0].x;
    sunDirY = lightMan->unknown190[0].y;
    sunDirZ = lightMan->unknown190[0].z;
  } else {
    sunDirX = lightMan->unknown110.x;
    sunDirY = lightMan->unknown110.y;
    sunDirZ = lightMan->unknown110.z;
  }
  mm::Vec3 viewDirection(viewWork->unknown410.x, 0.0f, viewWork->unknown410.z);
  mm::Vec3 axis = mm::Vec3::zero;
  f32 weight = 0.0f;
  if (sqrtf(viewDirection.x * viewDirection.x + viewDirection.y * viewDirection.y + viewDirection.z * viewDirection.z) > 0.00001f) {
    viewDirection.unknown001();
    mm::Vec3 sunHorizontal(-sunDirX, 0.0f, -sunDirZ);
    sunHorizontal.unknown001();
    f32 facing = ((viewDirection.x * sunHorizontal.x + viewDirection.y * sunHorizontal.y + viewDirection.z * sunHorizontal.z) + 1.0f) * 0.5f;
    weight = facing * (1.0f - 0.8f) + 0.8f;
    f32 horizon = sqrtf(1.0f - sunDirY * sunDirY);
    axis = mm::Vec3(viewDirection.x * horizon, -sunDirY, viewDirection.z * horizon);
    axis.unknown001();
  } else {
    axis = viewWork->unknown410;
    weight = 0.2f;
  }
  mm::Vec4 result;
  result.w = weight;
  f32 viewX = axis.x * viewWork->unknown40.rows[0][0] + axis.y * viewWork->unknown40.rows[1][0] + axis.z * viewWork->unknown40.rows[2][0];
  f32 viewY = axis.x * viewWork->unknown40.rows[0][1] + axis.y * viewWork->unknown40.rows[1][1] + axis.z * viewWork->unknown40.rows[2][1];
  f32 viewZ = axis.x * viewWork->unknown40.rows[0][2] + axis.y * viewWork->unknown40.rows[1][2] + axis.z * viewWork->unknown40.rows[2][2];
  result.x = viewX;
  result.y = viewY;
  result.z = viewZ;
  return result;
}

void DrShdLgtTileBasedDr::render(DrShdLgtMan *shdLgtMan, DrLightMan *lightMan) {
  s32 cate = unknown08;
  unknown001 &view = unknown18[cate];
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (view.unknownd0 != 0) {
    view.unknown00.updateData();
  }
  if (view.unknownd4 != 0) {
    view.unknown38.updateData();
  }
  bool flag1d6f = m_drMan->unknown1d6f;
  bool isIBLSkip = m_drMan->isIBLSkip();
  u32 iblDecl = isIBLSkip ? 2 : 1;
  bool hasShadowMap = false;
  if (!m_drMan->unknown1d7a && lightMan->unknown1b9) {
    hasShadowMap = 0.0f < lightMan->unknown160;
  }
  bool flag1d77 = m_drMan->unknown1d77;
  f32 wet1090 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown1090;
  f32 wet10a0 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown10a0;
  bool flag1d70 = m_drMan->unknown1d70;
  s32 value1da8 = m_drMan->unknown1da8;
  DrFogMan *fogMan = m_drMan->m_drFogMan;
  u32 fogFlag = 4;
  if (!fogMan->isFogOn() || m_drMan->unknown120[m_drMan->unknown1c98]->unknown105d || m_drMan->unknown120[m_drMan->unknown1c98]->unknown105c) {
    fogFlag = 0;
  }
  s32 lightCount = lightMan->unknown168;
  DrPixlRenderTarget *colorTarget = m_drMan->m_drPixlMan->getPixlObj(5);
  grlib::CGLibDblUniformBlock &uniform = view.unknown70;
  unknown009 *params = static_cast<unknown009 *>(uniform.getBuff());
  grlib::ShdMat44TransposeMat44(params->unknown00, viewWork->unknown1c0);
  params->unknown40 = 0.5f / static_cast<f32>(m_drMan->unknown5b8->unknown18);
  params->unknown44 = 0.5f / static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  params->unknown48 = 1.0f / static_cast<f32>(m_drMan->unknown5b8->unknown18);
  params->unknown4c = 1.0f / static_cast<f32>(m_drMan->unknown5b8->unknown1c);
  f32 alignedWidth = static_cast<f32>((m_drMan->unknown5b8->unknown18 + 0xfu) & 0xfffffff0u);
  f32 alignedHeight = static_cast<f32>((m_drMan->unknown5b8->unknown1c + 0xfu) & 0xfffffff0u);
  params->unknown50 = alignedWidth;
  params->unknown54 = alignedHeight;
  params->unknown58 = 1.0f / (alignedWidth + alignedWidth);
  params->unknown5c = 1.0f / (alignedHeight + alignedHeight);
  params->unknown60 = colorTarget->unknownbc;
  params->unknown64 = colorTarget->unknownc0;
  s32 sptCount = 0;
  if (flag1d70) {
    params->unknown68 = 0;
  } else {
    params->unknown68 = view.unknownd0;
    sptCount = view.unknownd4;
  }
  params->unknown6c = sptCount;
  f32 halfWidth = static_cast<f32>(colorTarget->unknownbc) * 0.5f;
  f32 halfHeight = static_cast<f32>(colorTarget->unknownc0) * 0.5f;
  f32 nearDistance = viewWork->unknown4c8;
  f32 farDistance = viewWork->unknown4cc;
  params->unknown70 = 1.0f / halfWidth;
  params->unknown74 = 1.0f / halfHeight;
  params->unknown78 = nearDistance;
  params->unknown7c = 1.0f / (farDistance - nearDistance);
  params->unknown80 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown17c;
  params->unknown84 = 0.0f;
  f32 blend = 1.0f - m_drMan->unknown120[m_drMan->unknown1c98]->unknown190;
  params->unknown88 = mm::clamp(blend, 0.0f, 1.0f);
  params->unknown8c = m_drMan->unknown120[m_drMan->unknown1c98]->unknown184;
  f32 toneRatio = m_drMan->m_drPixlMan->unknown7f0->unknown19c / (postParm->unknownc0[0] + 0.0001f);
  f32 toneScale = 1.0f / m_drMan->m_drPixlMan->unknown7f0->unknown188;
  params->unknown90 = m_drMan->m_drPixlMan->unknown00;
  params->unknown94 = toneRatio;
  params->unknown98 = 0.0f;
  params->unknown9c = 0.0f;
  params->unknowna0 = toneScale;
  params->unknowna4 = 1.0f - postParm->unknown198;
  params->unknowna8 = toneScale;
  params->unknownac = m_drMan->unknown120[m_drMan->unknown1c98]->unknown18c;
  mm::Vec4 light[6];
  grlib::ShdF32SetF32Array(params->unknownb0, setToonLightParams(light, postParm, lightMan, viewWork, lightCount), 16);
  grlib::ShdF32SetF32Array(params->unknownf0, setDirLightColors(light, lightMan, lightCount, flag1d6f), 8);
  {
    f32 dx = -lightMan->unknown190[0].x;
    if (!(lightCount > 0)) {
      light[0] = mm::Vec4(1.0f, 0.0f, 0.0f, 0.0f);
    } else {
      f32 dy = -lightMan->unknown190[0].y;
      f32 dz = -lightMan->unknown190[0].z;
      mm::Vec3 first(dx * viewWork->unknown40.rows[0][0] + dy * viewWork->unknown40.rows[1][0] + dz * viewWork->unknown40.rows[2][0],
                     dx * viewWork->unknown40.rows[0][1] + dy * viewWork->unknown40.rows[1][1] + dz * viewWork->unknown40.rows[2][1],
                     dx * viewWork->unknown40.rows[0][2] + dy * viewWork->unknown40.rows[1][2] + dz * viewWork->unknown40.rows[2][2]);
      first.unknown001();
      light[0].x = first.x;
      light[0].y = first.y;
      light[0].z = first.z;
      light[0].w = lightMan->unknown1b0[0];
    }
    if (!(lightCount > 1)) {
      light[1].x = 1.0f;
      light[1].y = 0.0f;
      light[1].z = 0.0f;
      light[1].w = 0.0f;
    } else {
      f32 ex = -lightMan->unknown190[1].x;
      f32 ey = -lightMan->unknown190[1].y;
      f32 ez = -lightMan->unknown190[1].z;
      mm::Vec3 second(ex * viewWork->unknown40.rows[0][0] + ey * viewWork->unknown40.rows[1][0] + ez * viewWork->unknown40.rows[2][0],
                      ex * viewWork->unknown40.rows[0][1] + ey * viewWork->unknown40.rows[1][1] + ez * viewWork->unknown40.rows[2][1],
                      ex * viewWork->unknown40.rows[0][2] + ey * viewWork->unknown40.rows[1][2] + ez * viewWork->unknown40.rows[2][2]);
      second.unknown001();
      light[1].x = second.x;
      light[1].y = second.y;
      light[1].z = second.z;
      light[1].w = lightMan->unknown1b0[1];
    }
  }
  grlib::ShdF32SetF32Array(params->unknown110, &light[0].x, 8);
  setShadowColor(params->unknown130, postParm->unknown1030, lightMan->unknown160);
  {
    mm::Vec4 vec;
    vec.x = lightMan->unknown160;
    vec.z = 0.0f;
    vec.w = 0.0f;
    vec.y = 1.0f - lightMan->unknown160;
    grlib::ShdF32SetVec4(params->unknown140, &vec.x);
  }
  setShadowMapSize(params->unknown150, pixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture());
  grlib::ShdMat44SetMat44(params->unknown160, viewWork->unknown00);
  {
    mm::Vec4 vec;
    vec.x = 5.0f;
    vec.y = static_cast<f32>(m_drMan->unknown1da8);
    vec.z = 0.0f;
    vec.w = 0.0f;
    grlib::ShdVec4SetVec4(params->unknown1a0, vec);
    vec.x = viewWork->unknown40.rows[1][0];
    vec.y = viewWork->unknown40.rows[1][1];
    vec.z = viewWork->unknown40.rows[1][2];
    vec.w = 0.0f;
    grlib::ShdVec4SetVec4(params->unknown1b0, vec);
  }
  bool isLight1da8 = value1da8 > 0;
  grlib::ShdVec4SetVec4(params->unknown1c0, calcSunAxis(viewWork, lightMan));
  {
    f32 wetDamp = postParm->unknown1094;
    f32 wetThird = postParm->unknown1098;
    f32 wetScale = postParm->unknown109c;
    wetDamp = 1.0f - wetDamp;
    if (wetDamp > 0.99f) {
      wetDamp = 0.99f;
    }
    mm::Vec4 wetness[2];
    wetness[0] = mm::Vec4(wet1090, wetDamp, wetThird, wet1090 * wetScale);
    wetness[1] = mm::Vec4(1.25f / (1.0f - wetDamp), wet10a0, 0.0f, 0.0f);
    grlib::ShdF32SetF32Array(params->unknown1d0, &wetness[0].x, 8);
  }
  grlib::ShdF32SetF32Array(params->unknown1f0, fogMan->unknown60, 24);
  {
    mm::Vec4 vec;
    f32 rainFar = 1.0f - postParm->unknown10cc;
    f32 rainNear = 1.0f - postParm->unknown10c8;
    f32 rainRange = rainNear - rainFar;
    vec.y = 1.0f / (rainRange > 0.001f ? rainRange : 0.001f);
    vec.x = -rainFar;
    vec.z = postParm->unknown10d0;
    vec.w = 0.0f;
    grlib::ShdF32SetVec4(params->unknown250, &vec.x);
  }
  {
    u32 flags[4] = {(flag1d77 | (isLight1da8 << 1) | fogFlag | (m_drMan->unknown1e11 << 4) | (postParm->unknown2f8 << 5) | (postParm->unknown103c << 6)) ^ 9, 0, 0, 0};
    grlib::ShdU32SetUVec4(params->unknown260, flags);
  }
  uniform.updateData();
  DrShdLgtObj *shader = shdLgtMan->unknown18[2];
  shader->setDeclarationIdx(shader->getDeclarationOfs("LIGHT_IBL_SPECULAR"), iblDecl);
  grlib::CGLibCtlShader::setComputeShader(*shader);
  DrPixlRenderTarget *normalTarget = m_drMan->m_drPixlMan->getPixlObj(6);
  m_drMan->m_drPixlMan->getPixlObj(15);
  grlib::CGLibCtlTexture::setUAVTexture(*colorTarget->unknown70, 0, 0, 0);
  grlib::CGLibCtlTexture::setUAVTexture(*normalTarget->unknown70, 1, 0, 0);
  uniform.setUniformBlock(0);
  view.unknown00.setUniformBlock(1);
  unknown18[cate].unknown38.setUniformBlock(2);
  DrPixlRenderTarget *etcTarget = m_drMan->m_drPixlMan->getPixlObj(1);
  DrPixlRenderTarget *colTarget = m_drMan->m_drPixlMan->getPixlObj(0);
  DrPixlRenderTarget *nomTarget = m_drMan->m_drPixlMan->getPixlObj(2);
  DrPixlRenderTarget *depTarget = m_drMan->m_drPixlMan->getPixlObj(4);
  DrPixlRenderTarget *specularTarget = m_drMan->m_drPixlMan->getPixlObj(8);
  grlib::CGLibTextureBuffer *stencil = m_drMan->m_drPixlMan->getDepthObj()->unknown130;
  DrPixlRenderTarget *downDepth = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth();
  int etcLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTEtc");
  int colLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCol");
  int nomLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTNom");
  int depLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDep");
  int specularLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTSpecularCol");
  int stencilLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTStencil");
  int downDepthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDownDepth");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(0, 0);
  apCache->setTexture(*etcTarget->unknown70, etcLocation);
  apCache->setTexture(*colTarget->unknown70, colLocation);
  apCache->setTexture(*nomTarget->unknown70, nomLocation);
  apCache->setTexture(*depTarget->unknown70, depLocation);
  apCache->setTexture(*specularTarget->unknown70, specularLocation);
  apCache->setTexture(*stencil, stencilLocation);
  apCache->setTexture(*downDepth->unknown70, downDepthLocation);
  int toonGradLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTToonGrad");
  apCache->beginTexSampling(2, 1);
  const grlib::CGLibTextureBuffer *toonGrad = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonGradTex();
  if (toonGrad != nullptr) {
    apCache->setTexture(*toonGrad, toonGradLocation);
  }
  int toonDarkGradLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTToonDarkGrad");
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonDarkGradTex(), toonDarkGradLocation);
  int shdTexLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gShdTex");
  int raytraceLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTRaytraceShadow");
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(hasShadowMap ? *pixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture() : *pixlMan->getDammyWhiteTexObj(), shdTexLocation);
  apCache->setTexture(m_drMan->unknown120[m_drMan->unknown1c98]->isShwRaytrace() ? *m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlShadowRaytrace->getScreenSpaceShadow()
                                                                                 : *m_drMan->m_drPixlMan->getDammyTexObj(),
                      raytraceLocation);
  int ssaoLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTSSAO");
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(m_drMan->unknown120[m_drMan->unknown1c98]->unknown174 ? *m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjTSSAO->unknown40->unknown70
                                                                            : *m_drMan->m_drPixlMan->getDammyWhiteTexObj(),
                      ssaoLocation);
  int ambBrdfLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTAmbBRDF");
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(m_drMan->m_drIniSys->unknown98[3], ambBrdfLocation);
  if (!isIBLSkip) {
    int diffuseLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDiffuseIBL");
    int specularIBLLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTSpecularIBL");
    DrPixlRenderTarget *diffuseIBL = m_drMan->m_drPixlMan->getDiffIBLObj();
    DrPixlRenderTarget *specularIBL = m_drMan->m_drPixlMan->getSpecIBLObj();
    apCache->beginTexSampling(2, 1);
    apCache->setTexture(*diffuseIBL->unknown70, diffuseLocation);
    apCache->setTexture(*specularIBL->unknown70, specularIBLLocation);
  }
  u32 width = m_drMan->unknown5b8->unknown18;
  u32 height = m_drMan->unknown5b8->unknown1c;
  u32 groupX = width / 16;
  u32 groupY = height / 16;
  grlib::CGLibCtlShader::setDispatchCompute(groupX + (width % 16 != 0 ? 1 : 0), groupY + (height % 16 != 0 ? 1 : 0), 1);
  grlib::CGLibCtlShader::setMemoryBarrier();
}

} // namespace ml
