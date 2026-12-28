#include "dr/dr_shd_lgt_clustered.h"

#include <math.h>
#include <string.h>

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
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_lgt_obj.h"
#include "dr/dr_shd_man.h"
#include "dr_shd_lgt_uniform.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"

namespace ml {

const DrShdLgtClustered::unknown001 DrShdLgtClustered::c_ClusterSettings[4] = {
    {20, 12, 16, 20, 256},
    {5, 3, 4, 5, 16},
    {5, 3, 4, 20, 128},
    {5, 3, 4, 5, 16},
};

DrShdLgtClustered::DrShdLgtClustered(DrMan *drMan, bool isLowResolution)
    : m_drMan(drMan), unknown18(isLowResolution), unknown660(nullptr), unknown668(0), unknown66c(0), unknown670(nullptr), unknown678(nullptr), unknown680(nullptr), unknown688(nullptr), unknown690(0),
      unknown694(0), unknown698(nullptr) {
  createWork();
}

DrShdLgtClustered::~DrShdLgtClustered() { MTL_SAFE_FREE(unknown660); }

void DrShdLgtClustered::createWork() {
  const unknown001 *setting0 = getClusterSetting(0);
  u32 size = 0;
  for (int i = 0; i < 4; i++) {
    size += getClusterSetting(i)->unknown08 * 4 + 4;
  }
  int paramSize = unknown18 ? 0x40 : 0x1d0;
  u32 nodeNum = setting0->unknown0c * setting0->unknown00 * setting0->unknown04 * setting0->unknown08;
  u32 listBytes = setting0->unknown04 * setting0->unknown00 * setting0->unknown08 * 8;
  size += nodeNum * 16;
  size += listBytes;
  size += listBytes;
  unknown694 = nodeNum;
  unknown660 = mtl::MemManager::allocate(m_drMan->unknown14, size, 0x20, false, "no name", 0);
  u32 offset = 0;
  for (int i = 0; i < 4; i++) {
    const unknown001 *setting = getClusterSetting(i);
    unknown002 &view = unknown20[i];
    u32 pointSize = setting->unknown10 * 0x30;
    u32 spotSize = setting->unknown10 * 0x40;
    u32 pointerListSize = setting->unknown00 * setting->unknown04 * setting->unknown08 * 8;
    view.unknown00.setup(pointSize);
    view.unknown38.setup(spotSize);
    view.unknown70.setup(pointerListSize);
    view.unknowne0.setup(paramSize);
    view.unknown118.setup(0x30);
    view.unknown168 = reinterpret_cast<f32 *>(static_cast<u8 *>(unknown660) + offset);
    offset += setting->unknown08 * 4 + 4;
    int listSize = setting->unknown00 * setting->unknown04 * setting->unknown08 * setting->unknown0c;
    view.unknowna8.setup(listSize);
  }
  u8 *work = static_cast<u8 *>(unknown660);
  unknown680 = reinterpret_cast<unknown008 **>(work + offset);
  u32 pointSpotOffset = offset + listBytes;
  unknown688 = reinterpret_cast<unknown008 **>(work + pointSpotOffset);
  pointSpotOffset += listBytes;
  unknown698 = reinterpret_cast<unknown008 *>(work + pointSpotOffset);
  addViewInfo(0);
  m_drResFetch.setLgtVertexParam();
}

const DrShdLgtClustered::unknown001 *DrShdLgtClustered::getClusterSetting(u32 cate) const { return &c_ClusterSettings[(unknown18 << 1) | (cate != 0)]; }

void DrShdLgtClustered::stockPntList(DrLightObjPnt *light) {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  if (setting->unknown10 == view.unknown150) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown668 -= sizeof(unknown003);
  unknown003 *entry = static_cast<unknown003 *>(unknown670);
  unknown670 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  entry->unknown10.x = viewPosition.x;
  entry->unknown10.y = viewPosition.y;
  entry->unknown10.z = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknown90.r;
  entry->unknown04 = light->unknown90.g;
  entry->unknown08 = light->unknown90.b;
  entry->unknown0c = light->unknownb4[0];
  f32 intensity = selectIntensity(light->unknowna0, light->unknowna4);
  entry->unknown20 = 1.0f / light->m_size;
  entry->unknown24 = 0.0f;
  entry->unknown28 = light->unknownb4[1];
  entry->unknown2c = intensity;
  view.unknown150++;
}

void DrShdLgtClustered::stockSptList(DrLightObjSpt *light) {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  if (setting->unknown10 == view.unknown154) {
    return;
  }
  const mm::Mat44 &matrix = m_drMan->m_drCalcMan->m_drCalcViewWork->unknown40;
  unknown66c -= sizeof(unknown005);
  unknown005 *entry = static_cast<unknown005 *>(unknown678);
  unknown678 = entry + 1;
  mm::Vec3 viewPosition = matrix.unknown023(light->m_pos);
  mm::Vec3 direction = mm::unknown019(matrix, -light->unknown90);
  direction.unknown001();
  f32 halfAngle = light->unknownbc * 0.5f;
  f32 innerAngle = halfAngle * (1.0f - light->unknowne0);
  f32 range = fabsf(halfAngle - innerAngle);
  entry->unknown10.x = viewPosition.x;
  entry->unknown10.y = viewPosition.y;
  entry->unknown10.z = viewPosition.z;
  entry->unknown1c = light->m_size;
  entry->unknown00 = light->unknownb0.r;
  entry->unknown04 = light->unknownb0.g;
  entry->unknown08 = light->unknownb0.b;
  entry->unknown0c = light->unknowndc;
  f32 intensity = selectIntensity(light->unknownc4, light->unknownc8);
  entry->unknown20 = cosf(halfAngle);
  if (range > 0.0001f) {
    entry->unknown24 = 1.0f / (cosf(innerAngle) - cosf(halfAngle));
  } else {
    entry->unknown24 = 999999995904.0f;
  }
  entry->unknown28 = light->unknowne4;
  entry->unknown2c = intensity;
  entry->unknown30.x = direction.x;
  entry->unknown30.y = direction.y;
  entry->unknown30.z = direction.z;
  entry->unknown3c = 1.0f / light->m_size;
  view.unknown154++;
}

void DrShdLgtClustered::stockBegin() {
  unknown002 &view = unknown20[unknown08];
  const unknown001 *setting = getClusterSetting(unknown08);
  view.unknown150 = 0;
  view.unknown154 = 0;
  view.unknown158 = 0;
  unknown668 = view.unknown00.m_size;
  unknown66c = view.unknown38.m_size;
  unknown670 = view.unknown00.getBuff();
  unknown678 = view.unknown38.getBuff();
  u32 clusterNum = setting->unknown00 * setting->unknown04 * setting->unknown08;
  memset(unknown680, 0, clusterNum * sizeof(void *));
  memset(unknown688, 0, clusterNum * sizeof(void *));
  unknown690 = 0;
}

void DrShdLgtClustered::stockEnd() {
  unknown002 &view = unknown20[unknown08];
  if (view.unknown150 == 0 && view.unknown154 == 0) {
    memset(view.unknown70.getBuff(), 0, static_cast<int>(view.unknown70.m_size));
  } else {
    updateCluster();
    if (view.unknown158 == 0) {
      return;
    }
    ssboBiteSwap();
  }
  const unknown001 *setting = getClusterSetting(unknown08);
  const DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  if (view.unknown150 != 0) {
    view.unknown00.updateData();
  }
  if (view.unknown154 != 0) {
    view.unknown38.updateData();
  }
  view.unknown70.updateData();
  unknown004 *param = static_cast<unknown004 *>(view.unknown118.getBuff());
  tanf(viewWork->unknown4c4 * 0.5f);
  param->unknown00 = m_drMan->unknown5b8->unknown18 / setting->unknown00;
  param->unknown04 = m_drMan->unknown5b8->unknown1c / setting->unknown04;
  param->unknown08 = m_drMan->unknown5b8->unknown18;
  param->unknown0c = m_drMan->unknown5b8->unknown1c;
  param->unknown10 = setting->unknown00;
  param->unknown14 = setting->unknown04;
  param->unknown18 = setting->unknown08;
  param->unknown1c = 0;
  param->unknown20 = mm::Vec4(-logf(view.unknown15c), 1.0f / logf(view.unknown160), static_cast<f32>(setting->unknown08) - 1.0f, static_cast<f32>(view.unknown158));
  view.unknown118.updateData();
}

// The game computes the three components before the first store (the result may alias an operand) and stores z, y, x (0x7100892610:
// stp for y and z first, 0x710089262c: x after the square root), which mm::Vec3::unknown004 does.
void DrShdLgtClustered::createPlaneEquation(mm::Vec3 &result, const mm::Vec3 &first, const mm::Vec3 &second) {
  result.unknown004(first, second);
  result.unknown001();
}

bool DrShdLgtClustered::planeVsCone(const mm::Vec3 &first, const mm::Vec3 &normal, const mm::Vec3 &second, const mm::Vec3 &direction, f32 range, f32 angle) const {
  // The two vector locals place the loads as the game does (0x71008923d8-0x71008923e0: the normal is loaded whole before the direction); the 99
  // instructions are the same with the plain member expressions but scheduled differently.
  mm::Vec3 offset = second - first;
  f32 distance = offset.unknown005(normal);
  if (distance > range) {
    return false;
  }
  if (distance <= 0.001f) {
    return true;
  }
  f32 planeAngle = mm::acos(distance / range);
  mm::Vec3 axis = normal;
  f32 directionAngle = mm::acos(-(axis.y * direction.y) - axis.x * direction.x - axis.z * direction.z);
  return planeAngle + angle >= directionAngle - 0.052;
}

void DrShdLgtClustered::addViewInfo(int cate) {
  unknown002 &view = unknown20[cate];
  // The game reads the cluster setting before the two float stores (0x7100891920-0x7100891940: the setting address is computed first); with the call
  // after them clang merges the stores into one 64-bit store.
  const unknown001 *setting = getClusterSetting(cate);
  view.unknown160 = 1.36f;
  view.unknown15c = 5.0f;
  view.unknown168[0] = 0.0f;
  for (int i = 0; i <= setting->unknown08; i++) {
    f32 depth;
    if (i == 0) {
      depth = -5.0f;
    } else {
      depth = view.unknown168[i - 1] * view.unknown160;
    }
    view.unknown168[i] = depth;
  }
}

void DrShdLgtClustered::convertToViewProj(mm::Vec3 &result, const mm::Vec2 &position) {
  DrMan *man = m_drMan;
  const mm::Mat44 &matrix = man->unknowna0[unknown08]->m_drCalcViewWork->unknown1c0;
  f32 vec[4] = {position.x, position.y, 1.0f, 1.0f};
  f32 out[4];
  for (int i = 0; i < 4; i++) {
    out[i] = vec[0] * matrix.rows[0][i] + vec[1] * matrix.rows[1][i] + vec[2] * matrix.rows[2][i] + vec[3] * matrix.rows[3][i];
  }
  result.x = out[0] / out[3];
  result.y = out[1] / out[3];
  result.z = out[2] / out[3];
}
void DrShdLgtClustered::ssboBiteSwap() {
  unknown002 &view = unknown20[unknown08];
  for (int i = 0; i < view.unknown150; i++) {
    view.unknown00.getBuff();
  }
  for (int i = 0; i < view.unknown154; i++) {
    view.unknown38.getBuff();
  }
}

void DrShdLgtClustered::update() {}

void DrShdLgtClustered::delViewInfo(int cate) {}

void DrShdLgtClustered::setPntLightUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown00.setUniformBlock(index); }

void DrShdLgtClustered::setSptLightUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown38.setUniformBlock(index); }

void DrShdLgtClustered::setPointerListUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown70.setUniformBlock(index); }

void DrShdLgtClustered::setLightListUniformBlock(u32 cate, u32 index) {}

void DrShdLgtClustered::setParamUniformBlock(u32 cate, u32 index) { unknown20[cate].unknown118.setUniformBlock(index); }

void DrShdLgtClustered::setPntLightStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown00.setStorageBuffer(index); }

void DrShdLgtClustered::setSptLightStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown38.setStorageBuffer(index); }

void DrShdLgtClustered::setPointerListStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown70.setStorageBuffer(index); }

void DrShdLgtClustered::setLightListStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknowna8.setStorageBuffer(index); }

void DrShdLgtClustered::setParamStorageBuffer(u32 cate, u32 index) { unknown20[cate].unknown118.setStorageBuffer(index); }

grlib::CGLibTexture *DrShdLgtClustered::getLightListTexture(u32 cate) const { return nullptr; }

void DrShdLgtClustered::beginLightList() { unknown20[unknown08].m_lightListData = static_cast<u8 *>(unknown20[unknown08].unknowna8.getBuff()); }

void DrShdLgtClustered::setLightListData(u32 index, int data) { unknown20[unknown08].m_lightListData[index] = data; }

u8 DrShdLgtClustered::getLightListData(u32 index) { return unknown20[unknown08].m_lightListData[index]; }

void DrShdLgtClustered::endLightList() { unknown20[unknown08].unknowna8.updateData(); }

// Inferred role: fills the toon directional light block of the light uniforms and returns it as floats. It differs from the helper of DrShdLgtTileBasedDr in the normalization of the sun direction.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtClustered::render (0x71008926a4). Tried: the block written out in render, 1114 of 1115.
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
    f32 sunX = lightMan->unknown110.x;
    f32 lx = lightMan->unknown150.x;
    f32 ly = lightMan->unknown150.y;
    f32 lz = lightMan->unknown150.z;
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
      if (sqrtf(horizontal.unknown005(horizontal)) > 0.00001f) {
        horizontal.unknown006();
        mm::Vec3 sun(-sunX, 0.0f, -sunZ);
        sun.unknown006();
        light[1].z = (0.5f - horizontal.unknown005(sun) * 0.5f) * postParm->unknown2e0;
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

// Inferred role: sets a shader declaration by its name.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtClustered::render (0x71008926a4). Tried: the calls written out in render, 1114 of 1115.
static void setDeclarationByName(DrShdLgtObj *shader, const char *name, u32 value) { shader->setDeclarationIdx(shader->getDeclarationOfs(name), value); }

// Inferred role: view space direction towards a directional light and its intensity.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Single user: DrShdLgtClustered::render (0x71008926a4). Tried: the block written out in render, 1077 of 1115.
static void setViewLightDir(mm::Vec4 &out, const mm::Mat44 &view, const mm::Vec3 &dir, const f32 &w) {
  mm::Vec3 view3 = mm::unknown019(view, -dir);
  view3.unknown001();
  out.x = view3.x;
  out.y = view3.y;
  out.z = view3.z;
  out.w = w;
}

void DrShdLgtClustered::render(DrShdLgtMan *shdLgtMan, DrLightMan *lightMan) {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  s32 cate = unknown08;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrFogMan *fogMan = m_drMan->m_drFogMan;
  u32 fogDecl = 1;
  if (!fogMan->isFogOn()) {
    fogDecl = 2;
  } else if (m_drMan->unknown120[m_drMan->unknown1c98]->unknown105d || m_drMan->unknown120[m_drMan->unknown1c98]->unknown105c) {
    fogDecl = 2;
  }
  u32 wetDecl = 1;
  if (!(postParm->unknown1090 > 0.0f)) {
    wetDecl = postParm->unknown10a0 > 0.0f ? 1 : 2;
  }
  bool isFit = m_drMan->unknown1e11;
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  bool flag1d6f = m_drMan->unknown1d6f;
  s32 lightCount = lightMan->unknown168;
  DrPixlRenderTarget *colorTarget = unknown18 ? m_drMan->m_drPixlMan->getPixlObj(2) : m_drMan->m_drPixlMan->getPixlObj(5);
  unknown002 &view = unknown20[cate];
  grlib::CGLibDblUniformBlock &uniform = view.unknowne0;
  unknown009 *params = static_cast<unknown009 *>(uniform.getBuff());
  grlib::ShdMat44TransposeMat44(params->unknown00, viewWork->unknown1c0);
  if (!unknown18) {
    unknown063(params->unknown40, pixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture());
    f32 halfWidth = static_cast<f32>(colorTarget->unknownbc) * 0.5f;
    f32 halfHeight = static_cast<f32>(colorTarget->unknownc0) * 0.5f;
    params->unknown50 = halfWidth;
    params->unknown54 = halfHeight;
    params->unknown58 = 1.0f / halfWidth;
    params->unknown5c = 1.0f / halfHeight;
    params->unknown60 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown17c;
    params->unknown64 = 0.0f;
    f32 blend = 1.0f - m_drMan->unknown120[m_drMan->unknown1c98]->unknown190;
    params->unknown68 = mm::clamp(blend, 0.0f, 1.0f);
    params->unknown6c = m_drMan->unknown120[m_drMan->unknown1c98]->unknown184;
    f32 toneRatio = m_drMan->m_drPixlMan->unknown7f0->unknown19c / (postParm->unknownc0[0] + 0.0001f);
    f32 toneScale = 1.0f / m_drMan->m_drPixlMan->unknown7f0->unknown188;
    params->unknown70 = m_drMan->m_drPixlMan->unknown00;
    params->unknown74 = toneRatio;
    params->unknown78 = 0.0f;
    params->unknown7c = 0.0f;
    params->unknown80 = toneScale;
    params->unknown84 = 1.0f - postParm->unknown198;
    params->unknown88 = toneScale;
    params->unknown8c = m_drMan->unknown120[m_drMan->unknown1c98]->unknown18c;
    mm::Vec4 light[6];
    grlib::ShdF32SetF32Array(params->unknown90, setToonLightParams(light, postParm, lightMan, viewWork, lightCount), 16);
    s32 dirCount = lightMan->unknown168;
    grlib::ShdF32SetF32Array(params->unknownd0, unknown061(light, lightMan, dirCount, flag1d6f), 8);
    const mm::Vec3 *dir = lightMan->unknown190;
    const f32 *intensity = lightMan->unknown1b0;
    for (int i = 0; i < 2; i++, ++dir, ++intensity) {
      if (i >= dirCount) {
        light[i].x = 1.0f;
        light[i].y = 0.0f;
        light[i].z = 0.0f;
        light[i].w = 0.0f;
      } else {
        setViewLightDir(light[i], viewWork->unknown40, *dir, *intensity);
      }
    }
    grlib::ShdF32SetF32Array(params->unknownf0, &light[0].x, 8);
    unknown062(params->unknown110, postParm->unknown1030, lightMan->unknown160);
    {
      mm::Vec4 vec;
      vec.x = lightMan->unknown160;
      vec.z = 0.0f;
      vec.w = 0.0f;
      vec.y = 1.0f - lightMan->unknown160;
      grlib::ShdF32SetVec4(params->unknown120, &vec.x);
    }
    {
      mm::Vec4 vec;
      vec.x = viewWork->unknown40.rows[1][0];
      vec.y = viewWork->unknown40.rows[1][1];
      vec.z = viewWork->unknown40.rows[1][2];
      vec.w = 0.0f;
      grlib::ShdVec4SetVec4(params->unknown130, vec);
    }
    {
      f32 wet10a0 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown10a0;
      f32 wetDamp = postParm->unknown1094;
      // Read through the accessor into two locals, which gives the product below its operand order.
      mm::Vec2 wetPair = postParm->unknown002();
      f32 wetThird = wetPair.x;
      f32 wetScale = wetPair.y;
      wetDamp = 1.0f - wetDamp;
      if (wetDamp > 0.99f) {
        wetDamp = 0.99f;
      }
      f32 wet1090 = m_drMan->unknown120[m_drMan->unknown1c98]->unknown1090;
      mm::Vec4 wetness[2];
      wetness[0] = mm::Vec4(wet1090, wetDamp, wetThird, wet1090 * wetScale);
      wetness[1] = mm::Vec4(1.25f / (1.0f - wetDamp), wet10a0, 0.0f, 0.0f);
      grlib::ShdF32SetF32Array(params->unknown140, &wetness[0].x, 8);
    }
    grlib::ShdF32SetF32Array(params->unknown160, fogMan->unknown60, 24);
    {
      mm::Vec4 vec;
      f32 rainFar = 1.0f - postParm->unknown10cc;
      f32 rainNear = 1.0f - postParm->unknown10c8;
      f32 rainRange = rainNear - rainFar;
      vec.y = 1.0f / (rainRange > 0.001f ? rainRange : 0.001f);
      vec.x = -rainFar;
      vec.z = postParm->unknown10d0;
      vec.w = 0.0f;
      grlib::ShdF32SetVec4(params->unknown1c0, &vec.x);
    }
  }
  uniform.updateData();
  if (m_drMan->unknown1da4 != 1 || unknown18) {
    if (view.unknown150 + view.unknown154 == 0) {
      return;
    }
    if (view.unknown158 == 0) {
      return;
    }
  }
  DrShdLgtObj *shader = &shdLgtMan->unknown18[0][unknown18];
  u32 passCount = unknown18 ? 1 : 5;
  u32 i = 0;
  for (; i < passCount; ++i) {
    if (unknown18) {
      shader->shaderSetup(&m_drResFetch);
      m_drMan->m_drPixlMan->selectSubtractLightRenderTarget();
      grlib::CGLibColorCtl::setColorChannelMask(grlib::GRL_MRT_TYPE_UNKNOWN_0, 0, 0, 1, 0);
    } else {
      setDeclarationByName(shader, "matId", i + 1);
      setDeclarationByName(shader, "ENABLE_FOG", fogDecl);
      setDeclarationByName(shader, "ENABLE_WET_SURFACE", wetDecl);
      setDeclarationByName(shader, "HALF_BUFF_FITTING", isFit ? 1 : 2);
      shader->shaderSetup(&m_drResFetch);
      m_drMan->m_drPixlMan->selectLightRenderTarget();
    }
    m_drMan->m_drShdMan->m_drShdDataList->bindTriangleTex();
    uniform.setUniformBlock(0);
    view.unknown00.setUniformBlock(1);
    view.unknown38.setUniformBlock(2);
    view.unknown70.setStorageBuffer(0);
    view.unknown118.setStorageBuffer(1);
    view.unknowna8.setStorageBuffer(2);
    DrPixlRenderTarget *depTarget = m_drMan->m_drPixlMan->getPixlObj(4);
    int depLocation = shader->unknown001()->getTextureLocation("gTDep");
    shader->unknown001()->getTextureLocation("gTPointerList");
    DrAPCache *apCache = m_drMan->m_drAPCache;
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*depTarget->unknown70, depLocation);
    if (!unknown18) {
      DrPixlRenderTarget *etcTarget = m_drMan->m_drPixlMan->getPixlObj(1);
      DrPixlRenderTarget *nomTarget = m_drMan->m_drPixlMan->getPixlObj(2);
      DrPixlRenderTarget *colTarget = m_drMan->m_drPixlMan->getPixlObj(0);
      DrPixlRenderTarget *specularTarget = m_drMan->m_drPixlMan->getPixlObj(8);
      DrPixlRenderTarget *velocityTarget = m_drMan->m_drPixlMan->getPixlObj(3);
      DrPixlRenderTarget *downDepth = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth();
      int etcLocation = shader->unknown001()->getTextureLocation("gTEtc");
      int nomLocation = shader->unknown001()->getTextureLocation("gTNom");
      int colLocation = shader->unknown001()->getTextureLocation("gTCol");
      int specularLocation = shader->unknown001()->getTextureLocation("gTSpecularCol");
      int velocityLocation = shader->unknown001()->getTextureLocation("gTVelocity");
      int downDepthLocation = shader->unknown001()->getTextureLocation("gTDownDepth");
      apCache->beginTexSampling(2, 0);
      apCache->setTexture(*etcTarget->unknown70, etcLocation);
      apCache->setTexture(*nomTarget->unknown70, nomLocation);
      apCache->setTexture(*colTarget->unknown70, colLocation);
      apCache->setTexture(*specularTarget->unknown70, specularLocation);
      apCache->setTexture(*velocityTarget->unknown70, velocityLocation);
      apCache->setTexture(*downDepth->unknown70, downDepthLocation);
      int toonGradLocation = shader->unknown001()->getTextureLocation("gTToonGrad");
      apCache->beginTexSampling(2, 1);
      const grlib::CGLibTextureBuffer *toonGrad = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonGradTex();
      if (toonGrad != nullptr) {
        apCache->setTexture(*toonGrad, toonGradLocation);
      }
      int toonDarkGradLocation = shader->unknown001()->getTextureLocation("gTToonDarkGrad");
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonDarkGradTex(), toonDarkGradLocation);
      int shdTexLocation = shader->unknown001()->getTextureLocation("gShdTex");
      int raytraceLocation = shader->unknown001()->getTextureLocation("gTRaytraceShadow");
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(!unknown18 && lightMan->unknown1b9 && 0.0f < lightMan->unknown160 ? *pixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture() : *pixlMan->getDammyWhiteTexObj(),
                          shdTexLocation);
      apCache->setTexture(m_drMan->unknown120[m_drMan->unknown1c98]->isShwRaytrace() ? *pixlMan->unknown7f0->m_drPixlPostMan->m_drPixlShadowRaytrace->getScreenSpaceShadow()
                                                                                     : *pixlMan->getDammyTexObj(),
                          raytraceLocation);
      int ssaoLocation = shader->unknown001()->getTextureLocation("gTSSAO");
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(m_drMan->unknown120[m_drMan->unknown1c98]->unknown174 ? *m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjTSSAO->unknown40->unknown70
                                                                                : *m_drMan->m_drPixlMan->getDammyWhiteTexObj(),
                          ssaoLocation);
      int ambBrdfLocation = shader->unknown001()->getTextureLocation("gTAmbBRDF");
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(m_drMan->m_drIniSys->unknown98[3], ambBrdfLocation);
      int diffuseLocation = shader->unknown001()->getTextureLocation("gTDiffuseIBL");
      int specularIBLLocation = shader->unknown001()->getTextureLocation("gTSpecularIBL");
      DrPixlRenderTarget *diffuseIBL = m_drMan->m_drPixlMan->getDiffIBLObj();
      DrPixlRenderTarget *specularIBL = m_drMan->m_drPixlMan->getSpecIBLObj();
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(*diffuseIBL->unknown70, diffuseLocation);
      apCache->setTexture(*specularIBL->unknown70, specularIBLLocation);
    }
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    if (!unknown18) {
      m_drMan->m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_1);
    }
    shdList->renderTriangle();
    if (!unknown18) {
      m_drMan->m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_1);
    }
  }
  if (unknown18) {
    grlib::CGLibColorCtl::setColorChannelMask(grlib::GRL_MRT_TYPE_UNKNOWN_0, 1, 1, 1, 1);
  }
}

void DrShdLgtClustered::debugRender() {}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: updateCluster (0x7100890878). Form tried without it: the loop written out at its three uses (1033 instructions against 1019).
inline bool DrShdLgtClustered::isSameLightList(const u32 &first, u32 second, u32 total) {
  for (u16 n = 0; n < total;) {
    u8 data = getLightListData(n + first);
    u8 other = getLightListData(n + second);
    n++;
    if (data != other) {
      return false;
    }
  }
  return true;
}

void DrShdLgtClustered::calcBoundingOnGrid(int &xMin, int &xMax, int &yMin, int &yMax, int &zMin, int &zMax, const mm::Vec3 &position, float range) {
  const DrCalcViewWork *viewWork = m_drMan->unknowna0[unknown08]->m_drCalcViewWork;
  const unknown001 *setting = getClusterSetting(unknown08);
  const unknown002 &view = unknown20[unknown08];
  f32 nearDepth = -position.z - range;
  f32 farDepth = range - position.z;
  f32 firstLog = logf(view.unknown15c);
  f32 ratioLogInv = 1.0f / logf(view.unknown160);
  zMin = mm::clamp(static_cast<int>(floor(ratioLogInv * (logf(nearDepth) - firstLog) + 1.0)), 0, setting->unknown08 - 1);
  zMax = mm::clamp(static_cast<int>(ceil(ratioLogInv * (logf(farDepth) - firstLog) + 1.0)), 0, setting->unknown08 - 1);
  f32 nearClip = -viewWork->unknown4c8;
  const mm::Mat44 &proj = viewWork->unknown180;
  f32 minX = 2.0f;
  f32 maxX = -2.0f;
  f32 maxY = -2.0f;
  f32 minY = 2.0f;
  static const f32 signs[2] = {1.0f, -1.0f};
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      for (int k = 0; k < 2; k++) {
        const mm::Vec3 p(position.x + signs[i] * range, position.y + signs[j] * range, mm::min(position.z + signs[k] * range, nearClip));
        mm::Vec4 projected = proj.unknown035(p);
        f32 w = projected.w;
        f32 projectedX = projected.x;
        f32 projectedY = projected.y;
        if (!(fabsf(w) <= 0.000001f)) {
          f32 inverse = 1.0f / w;
          projectedX *= inverse;
          projectedY *= inverse;
        }
        minX = minX < projectedX ? minX : projectedX;
        maxX = maxX > projectedX ? maxX : projectedX;
        minY = minY < projectedY ? minY : projectedY;
        maxY = maxY > projectedY ? maxY : projectedY;
      }
    }
  }
  f32 stepX = 1.0f / setting->unknown00;
  f32 stepY = 1.0f / setting->unknown04;
  mm::Vec2 lower(minX * 0.5f + 0.5f, minY * 0.5f + 0.5f);
  mm::Vec2 upper(maxX * 0.5f + 0.5f, maxY * 0.5f + 0.5f);
  f32 left = floorf(lower.x / stepX);
  f32 right = ceilf(upper.x / stepX);
  f32 bottom = floorf(lower.y / stepY);
  f32 top = ceilf(upper.y / stepY);
  xMin = mm::clamp(static_cast<int>(left), 0, setting->unknown00 - 1);
  xMax = mm::clamp(static_cast<int>(right), 0, setting->unknown00 - 1);
  yMin = mm::clamp(static_cast<int>(bottom), 0, setting->unknown04 - 1);
  yMax = mm::clamp(static_cast<int>(top), 0, setting->unknown04 - 1);
}

void DrShdLgtClustered::updateCluster() {
  unknown002 &view = unknown20[unknown08];
  const unknown001 &setting = *getClusterSetting(unknown08);
  unknown006 *clusterTable = static_cast<unknown006 *>(view.unknown70.getBuff());
  unknown002 &listView = unknown20[unknown08];
  const s32 &divY = setting.unknown04;
  u32 listSize = 0;
  // beginLightList() written out (decision 8): the game computes the view before divY, and with the call the two come in the other order (1019 instructions, 2 rows).
  unknown20[unknown08].m_lightListData = static_cast<u8 *>(listView.unknowna8.getBuff());
  u16 pntLightCount = view.unknown150;
  unknown003 *pntLights = static_cast<unknown003 *>(view.unknown00.getBuff());
  for (u16 light = 0; light < pntLightCount; light++) {
    const unknown003 &pntLight = pntLights[light];
    mm::Vec3 position(pntLight.unknown10.x, pntLight.unknown10.y, pntLight.unknown10.z);
    int xMin, yMin, zMin, xMax, yMax, zMax;
    calcBoundingOnGrid(xMin, xMax, yMin, yMax, zMin, zMax, position, pntLight.unknown1c);
    for (int z = zMin; z <= zMax; z++) {
      for (int y = yMin; y <= yMax; y++) {
        for (int x = xMin; x <= xMax && unknown690 < unknown694; x++) {
          unknown008 *node = &unknown698[unknown690++];
          node->unknown08 = light;
          node->unknown00 = nullptr;
          int index = z + (y + divY * x) * setting.unknown08;
          if (unknown680[index] != nullptr) {
            node->unknown00 = unknown680[index];
          }
          unknown680[index] = node;
          if (unknown690 >= unknown694) {
            break;
          }
        }
      }
    }
  }
  u16 sptLightCount = view.unknown154;
  unknown005 *sptLights = static_cast<unknown005 *>(view.unknown38.getBuff());
  for (u16 light = 0; light < sptLightCount; light++) {
    const unknown005 &sptLight = sptLights[light];
    mm::Vec3 position(sptLight.unknown10.x, sptLight.unknown10.y, sptLight.unknown10.z);
    f32 directionX = sptLight.unknown30.x;
    f32 directionY = sptLight.unknown30.y;
    f32 directionZ = sptLight.unknown30.z;
    f32 range = sptLight.unknown1c;
    f32 angle = mm::acos(sptLight.unknown20);
    int xMin, yMin, zMin, xMax, yMax, zMax;
    calcBoundingOnGrid(xMin, xMax, yMin, yMax, zMin, zMax, position, range);
    for (int x = xMin; x < xMax; x++) {
      mm::Vec3 first, second;
      convertToViewProj(first, mm::Vec2((1.0f / setting.unknown00) * (x + 1) * 2.0f - 1.0f, -1.0f));
      convertToViewProj(second, mm::Vec2((1.0f / setting.unknown00) * (x + 1) * 2.0f - 1.0f, 1.0f));
      mm::Vec3 normal;
      normal.unknown004(first, second);
      normal.unknown001();
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(mm::Vec3::zero, normal, position, negDirection, range, angle)) {
        xMin = x;
        break;
      }
    }
    for (int x = xMax; x > xMin; x--) {
      mm::Vec3 first, second;
      convertToViewProj(first, mm::Vec2((1.0f / setting.unknown00) * (x - 1) * 2.0f - 1.0f, 1.0f));
      convertToViewProj(second, mm::Vec2((1.0f / setting.unknown00) * (x - 1) * 2.0f - 1.0f, -1.0f));
      mm::Vec3 normal;
      normal.unknown004(first, second);
      normal.unknown001();
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(mm::Vec3::zero, normal, position, negDirection, range, angle)) {
        xMax = x;
        break;
      }
    }
    for (int y = yMin; y < yMax; y++) {
      mm::Vec3 first, second;
      convertToViewProj(first, mm::Vec2(1.0f, (1.0f / divY) * (y + 1) * 2.0f - 1.0f));
      convertToViewProj(second, mm::Vec2(-1.0f, (1.0f / divY) * (y + 1) * 2.0f - 1.0f));
      mm::Vec3 normal;
      normal.unknown004(first, second);
      normal.unknown001();
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(mm::Vec3::zero, normal, position, negDirection, range, angle)) {
        yMin = y;
        break;
      }
    }
    for (int y = yMax; y > yMin; y--) {
      mm::Vec3 first, second;
      convertToViewProj(first, mm::Vec2(-1.0f, (1.0f / divY) * (y - 1) * 2.0f - 1.0f));
      convertToViewProj(second, mm::Vec2(1.0f, (1.0f / divY) * (y - 1) * 2.0f - 1.0f));
      mm::Vec3 normal;
      normal.unknown004(first, second);
      normal.unknown001();
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(mm::Vec3::zero, normal, position, negDirection, range, angle)) {
        yMax = y;
        break;
      }
    }
    for (int z = zMin; z < zMax; z++) {
      f32 depth = view.unknown168[z + 1];
      mm::Vec3 point(mm::Vec3::unitZ.x * depth, mm::Vec3::unitZ.y * depth, mm::Vec3::unitZ.z * depth);
      mm::Vec3 normal(-mm::Vec3::unitZ.x, -mm::Vec3::unitZ.y, -mm::Vec3::unitZ.z);
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(point, normal, position, negDirection, range, angle)) {
        zMin = z;
        break;
      }
    }
    for (int z = zMax; z > zMin; z--) {
      f32 depth = view.unknown168[z - 1];
      mm::Vec3 point(mm::Vec3::unitZ.x * depth, mm::Vec3::unitZ.y * depth, mm::Vec3::unitZ.z * depth);
      mm::Vec3 normal(mm::Vec3::unitZ.x, mm::Vec3::unitZ.y, mm::Vec3::unitZ.z);
      mm::Vec3 negDirection(-directionX, -directionY, -directionZ);
      if (planeVsCone(point, normal, position, negDirection, range, angle)) {
        zMax = z;
        break;
      }
    }
    for (int z = zMin; z <= zMax; z++) {
      for (int y = yMin; y <= yMax; y++) {
        for (int x = xMin; x <= xMax && unknown690 < unknown694; x++) {
          unknown008 *node = &unknown698[unknown690++];
          node->unknown08 = light;
          node->unknown00 = nullptr;
          int index = z + (y + divY * x) * setting.unknown08;
          if (unknown688[index] != nullptr) {
            node->unknown00 = unknown688[index];
          }
          unknown688[index] = node;
          if (unknown690 >= unknown694) {
            break;
          }
        }
      }
    }
  }
  for (u32 x = 0; x < static_cast<u32>(setting.unknown00); x++) {
    for (u32 y = 0; y < static_cast<u32>(divY); y++) {
      for (u32 z = 0; z < static_cast<u32>(setting.unknown08); z++) {
        u32 index = (divY * x + y) * setting.unknown08 + z;
        unknown006 &cluster = clusterTable[index];
        cluster.unknown00 = listSize;
        u16 pntCount = 0;
        for (unknown008 *node = unknown680[index]; node != nullptr; node = node->unknown00) {
          pntCount++;
          setLightListData(listSize, node->unknown08);
          listSize++;
        }
        u16 sptCount = 0;
        for (unknown008 *node = unknown688[index]; node != nullptr; node = node->unknown00) {
          sptCount++;
          setLightListData(listSize, node->unknown08);
          listSize++;
        }
        cluster.unknown04 = pntCount | sptCount << 16;
        if (cluster.unknown04 != 0) {
          if (z != 0 && (&cluster)[-1][1] == cluster.unknown04) {
            unknown006 &other = (&cluster)[-1];
            if (isSameLightList(cluster.unknown00, other.unknown00, sptCount + pntCount)) {
              listSize -= sptCount + pntCount;
              cluster.unknown00 = other.unknown00;
              continue;
            }
          }
          if (x != 0 && clusterTable[(divY * (x - 1) + y) * setting.unknown08 + z][1] == cluster.unknown04) {
            unknown006 &other = clusterTable[(divY * (x - 1) + y) * setting.unknown08 + z];
            if (isSameLightList(cluster.unknown00, other.unknown00, sptCount + pntCount)) {
              listSize -= sptCount + pntCount;
              cluster.unknown00 = other.unknown00;
              continue;
            }
          }
          if (y != 0 && clusterTable[(divY * x + y - 1) * setting.unknown08 + z][1] == cluster.unknown04) {
            unknown006 &other = clusterTable[(divY * x + y - 1) * setting.unknown08 + z];
            if (isSameLightList(cluster.unknown00, other.unknown00, sptCount + pntCount)) {
              listSize -= sptCount + pntCount;
              cluster.unknown00 = other.unknown00;
            }
          }
        }
      }
    }
  }
  endLightList();
  view.unknown158 = listSize;
}

} // namespace ml
