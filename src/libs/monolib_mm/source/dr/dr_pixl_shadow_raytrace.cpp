#include "dr/dr_pixl_shadow_raytrace.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_format.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace _shw_raytrace_ {

f32 calcHaltonSequence(u32 index, u32 base) {
  f32 result = 0.0f;
  f32 fraction = 1.0f;
  while (index != 0) {
    fraction = fraction / (f32)base;
    result += fraction * (f32)(index % base);
    index = index / base;
  }
  return result;
}

} // namespace _shw_raytrace_

namespace ml {
// Inferred role: first call flag of temporalFiltering, its only user (0x71008c6420): EXEC_CLEAR is declared 1 until it is set, 2 after;
// file static at 0x7101bd7464, no game symbol; original name unknown.
static bool unknown922;

DrPixlShadowRaytrace::DrPixlShadowRaytrace(DrMan *man) : m_drMan(man), unknown10(true) {
  unknown18 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  for (int i = 0; i < 2; i++) {
    unknown20[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  }
  unknown30 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown38 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
}

DrPixlShadowRaytrace::~DrPixlShadowRaytrace() {
  if (unknown38 != nullptr) {
    delete unknown38;
    unknown38 = nullptr;
  }
  if (unknown30 != nullptr) {
    delete unknown30;
    unknown30 = nullptr;
  }
  if (unknown20[0] != nullptr) {
    delete unknown20[0];
    unknown20[0] = nullptr;
  }
  if (unknown20[1] != nullptr) {
    delete unknown20[1];
    unknown20[1] = nullptr;
  }
  if (unknown18 != nullptr) {
    delete unknown18;
    unknown18 = nullptr;
  }
}

void DrPixlShadowRaytrace::update() {}

void DrPixlShadowRaytrace::render_beforeTemporal() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  raytracePass();
  if (unknown10) {
    blurPass();
  }
  if (!postParm->isShwRaytraceTemporalWithOthers()) {
    temporalFiltering();
  }
}

void DrPixlShadowRaytrace::blurPass() {
  unknown30->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  unknown38->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  blurPassSub(BLUR_AXIS_UNKNOWN_1, unknown18, unknown30);
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  blurPassSub(BLUR_AXIS_UNKNOWN_2, unknown30, unknown38);
}

void DrPixlShadowRaytrace::temporalFiltering() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrPixlRenderTarget *target = unknown20[DrMan::s_nDblIdx];
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getShadowShdObj(5);
  // Decision 2026-11-13 (ruling 1): the local places the `cinc` before the getDeclarationOfs call, as the game does (the ternary in the argument
  // gives 314 instructions). The game reloads the flag after the call and stores it only when clear (0x71008c64c4-0x71008c64cc); a plain
  // `unknown922 = true;` gives 314 instructions.
  u32 execClear = unknown922 ? 2 : 1;
  shader->setDeclarationIdx(shader->getDeclarationOfs("EXEC_CLEAR"), execClear);
  if (!unknown922) {
    unknown922 = true;
  }
  shdList->bindTriangle();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 fragCoordToUv = uniform.unknown001("gFragCoordToUV");
  u32 uvToScreen = uniform.unknown001("gUVToScreen");
  u32 screenToUv = uniform.unknown001("gScreenToUV");
  u32 screenToViewPos = uniform.unknown001("gScreenToViewPos");
  u32 invView = uniform.unknown001("gInvView");
  u32 prevView = uniform.unknown001("gPrevView");
  u32 proj = uniform.unknown001("gProj");
  u32 param = uniform.unknown001("gParam");
  int shadowLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTShadow");
  int depthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDepth");
  int prevShadowLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTPrevShadow");
  int prevDepthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTPrevDepth");
  int velocityLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTVelocity");
  f32 width = static_cast<f32>(target->unknownbc);
  f32 height = static_cast<f32>(target->unknownc0);
  // The game loads the view work before the two divisions of fragCoord; declared after the first division the loads and stores of
  // fragCoord are scheduled differently (first difference at 0x71008c66bc) (ruling 2).
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  mm::Vec4 fragCoord;
  fragCoord.x = 1.0f / width;
  fragCoord.y = 1.0f / height;
  fragCoord.z = 0.0f;
  fragCoord.w = 0.0f;
  uniform.setF32SetVec4(fragCoordToUv, &fragCoord.x);
  f32 uvScreen[4];
  uvScreen[0] = 2.0f;
  uvScreen[1] = 2.0f;
  uvScreen[2] = -1.0f;
  uvScreen[3] = -1.0f;
  uniform.setF32SetVec4(uvToScreen, uvScreen);
  f32 screenUv[4];
  screenUv[0] = 0.5f;
  screenUv[1] = 0.5f;
  screenUv[2] = 0.5f;
  screenUv[3] = 0.5f;
  uniform.setF32SetVec4(screenToUv, screenUv);
  f32 viewPos[4];
  viewPos[1] = tanf(viewWork->unknown4c4 * 0.5f);
  viewPos[0] = viewPos[1] * viewWork->unknown4c0;
  viewPos[2] = 0.0f;
  viewPos[3] = 0.0f;
  uniform.setF32SetVec4(screenToViewPos, viewPos);
  uniform.setMat44SetMat44(invView, viewWork->unknown00);
  uniform.setMat44SetMat44(prevView, viewWork->unknown280);
  uniform.setMat44SetMat44(proj, viewWork->unknown380);
  f32 paramValue[4];
  paramValue[0] = 0.7388f;
  paramValue[1] = 0.71f;
  paramValue[2] = 1.0f / postParm->unknown1010;
  paramValue[3] = 0.0f;
  uniform.setF32SetVec4(param, paramValue);
  DrPixlRenderTarget *shadow = unknown10 ? unknown38 : unknown18;
  // The game loads the post man chain (`ldr x9, [x8, #120]`) before the cache (`ldr x23, [x8, #1472]`); with the cache declared first
  // the two loads swap (ruling 2).
  DrPixlPostMan *postMan = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(3, 0);
  apCache->beginBorderWhite();
  apCache->setTexture(*postMan->getDownDepth()->unknown70, depthLocation);
  apCache->setTexture(*postMan->getOldDownDepth()->unknown70, prevDepthLocation);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*shadow->unknown70, shadowLocation);
  apCache->setTexture(*unknown20[DrMan::s_nDblStockIdx]->unknown70, prevShadowLocation);
  apCache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(3)->unknown70, velocityLocation);
  target->setRenderTarget();
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  target->setColorInvalidate();
}

void DrPixlShadowRaytrace::blurPassSub(BlurAxis axis, DrPixlRenderTarget *source, DrPixlRenderTarget *destination) {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getShadowShdObj(4);
  shader->setDeclarationIdx(shader->getDeclarationOfs("TAP_AXIS"), axis);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 param = uniform.unknown001("gParam");
  u32 viewUp = uniform.unknown001("gViewUp");
  u32 coordToUv = uniform.unknown001("gCoordToUV");
  u32 scal = uniform.unknown001("gScal");
  int sourceLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTSource");
  int depthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDepth");
  int normalLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTNormal");
  int raytraceLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTRaytrace");
  int etcLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTEtc");
  mm::Vec4 paramValue = mm::Vec4::zero;
  paramValue.x = 0.5f;
  paramValue.y = 0.0f;
  paramValue.z = postParm->unknown1010 * 0.5f;
  uniform.setF32SetVec4(param, &paramValue.x);
  // The game stores w before x, y and z: `mm::Vec4 up(direction, w)` gives 279 of 280 instructions.
  const mm::Mat44 &view = viewWork->unknown40;
  mm::Vec3 direction(view.rows[0][0] * 0.0f + view.rows[1][0] + view.rows[2][0] * 0.0f + view.rows[3][0] * 0.0f,
                     view.rows[0][1] * 0.0f + view.rows[1][1] + view.rows[2][1] * 0.0f + view.rows[3][1] * 0.0f,
                     view.rows[0][2] * 0.0f + view.rows[1][2] + view.rows[2][2] * 0.0f + view.rows[3][2] * 0.0f);
  mm::Vec4 up;
  up.w = view.rows[0][3] * 0.0f + view.rows[1][3] + view.rows[2][3] * 0.0f + view.rows[3][3] * 0.0f;
  up.x = direction.x;
  up.y = direction.y;
  up.z = direction.z;
  uniform.setF32SetVec4(viewUp, &up.x);
  mm::Vec4 coord;
  f32 width = static_cast<f32>(destination->unknownbc);
  coord.x = 1.0f / width;
  f32 height = static_cast<f32>(destination->unknownc0);
  coord.y = 1.0f / height;
  coord.z = 0.5f / width;
  coord.w = 0.5f / height;
  uniform.setF32SetVec4(coordToUv, &coord.x);
  f32 scale[4];
  unknown950(scale, static_cast<f32>(source->unknownbc), static_cast<f32>(source->unknownc0));
  uniform.setF32SetVec4(scal, scale);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*source->unknown70, sourceLocation);
  apCache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth()->unknown70, depthLocation);
  apCache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(1)->unknown70, etcLocation);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(2)->unknown70, normalLocation);
  apCache->setTexture(*unknown18->unknown70, raytraceLocation);
  destination->setRenderTarget();
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  destination->setColorInvalidate();
}

grlib::CGLibRenderTarget *DrPixlShadowRaytrace::getTemporalOutputTexture() { return unknown20[DrMan::s_nDblIdx]; }

grlib::CGLibRenderTarget *DrPixlShadowRaytrace::getTemporalHistoryTexture() { return unknown20[DrMan::s_nDblStockIdx]; }

grlib::CGLibTextureBuffer *DrPixlShadowRaytrace::getScreenSpaceShadow() const { return unknown20[DrMan::s_nDblIdx]->unknown70; }

void DrPixlShadowRaytrace::resetColorBuff() {
  const mm::Pnt<u32> size(m_drMan->unknown5b8->unknown18, m_drMan->unknown5b8->unknown1c);
  unknown08 = size;
  f32 width = static_cast<f32>(size.x);
  f32 height = static_cast<f32>(size.y);
  f32 halfWidth = width * 0.5f;
  f32 halfHeight = height * 0.5f;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    for (int i = 0; i < 2; i++) {
      unknown20[i]->setTextureInfo(halfWidth, halfHeight, DrPixlFormat::s_ShwRayFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1d4[i]);
    }
  } else {
    u32 index = DrMan::s_nDblIdx;
    unknown20[index]->setTextureInfo(halfWidth, halfHeight, DrPixlFormat::s_ShwRayFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1d4[index]);
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  f32 quarterWidth = width * 0.25f;
  f32 quarterHeight = height * 0.25f;
  unknown18->setTextureInfo(quarterWidth, quarterHeight, DrPixlFormat::s_ShwRaytraceFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1dc);
  unknown30->setTextureInfo(halfWidth, halfHeight, DrPixlFormat::s_ShwRayFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1e0);
  unknown38->setTextureInfo(halfWidth, halfHeight, DrPixlFormat::s_ShwRayFormat, true, (DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1e4);
}

void DrPixlShadowRaytrace::releaseColorBuff() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->unknownfe4 == 3) {
    unknown20[0]->releaseTexture();
    unknown20[1]->releaseTexture();
  } else {
    unknown20[DrMan::s_nDblIdx]->releaseTexture();
  }
  if (postParm->unknownfe4 == 2) {
    return;
  }
  unknown18->releaseTexture();
  unknown30->releaseTexture();
  unknown38->releaseTexture();
}

void DrPixlShadowRaytrace::debugRender() {
  int width = m_drMan->unknown5b8->unknown28;
  int height = m_drMan->unknown5b8->unknown2c;
  DrPixlRenderTarget *target = nullptr;
  switch (m_drMan->unknown120[m_drMan->unknown1c98]->unknown1008) {
  case 2:
    target = unknown18;
    break;
  case 3:
    target = unknown38;
    break;
  case 4:
    target = unknown20[DrMan::s_nDblIdx];
    break;
  }
  if (target != nullptr) {
    target->debugRender(0, 0, width, height, false, false, 1.0f, true);
  }
  if (m_drMan->unknown120[m_drMan->unknown1c98]->unknown1008 == 1) {
    int halfWidth = m_drMan->unknown5b8->unknown28 / 2;
    int halfHeight = m_drMan->unknown5b8->unknown2c / 2;
    unknown18->debugRender(0, 0, halfWidth, halfHeight, false, false, 1.0f, true);
    unknown38->debugRender(halfWidth + 1, 0, halfWidth, halfHeight, false, false, 1.0f, true);
    // Decision 2026-11-14 #17 (P2): the local places the `add w2, w21, #1` before the load of the target in the tail call
    // (0x71008c6ea4-0x71008c6ecc); the plain call, `1 + halfHeight`, a target local or an early return give the load first (96 instructions, one swap).
    int y = halfHeight + 1;
    unknown20[DrMan::s_nDblIdx]->debugRender(0, y, halfWidth, halfHeight, false, false, 1.0f, true);
  }
}

// Inferred role: transforms a vector by a matrix in place; original name unknown.
static void unknown002(mm::Vec4 &vector, const mm::Mat44 &matrix) {
  mm::Vec4 result;
  result.x = vector.x * matrix.rows[0][0] + vector.y * matrix.rows[1][0] + vector.z * matrix.rows[2][0] + vector.w * matrix.rows[3][0];
  result.y = vector.x * matrix.rows[0][1] + vector.y * matrix.rows[1][1] + vector.z * matrix.rows[2][1] + vector.w * matrix.rows[3][1];
  result.z = vector.x * matrix.rows[0][2] + vector.y * matrix.rows[1][2] + vector.z * matrix.rows[2][2] + vector.w * matrix.rows[3][2];
  result.w = vector.x * matrix.rows[0][3] + vector.y * matrix.rows[1][3] + vector.z * matrix.rows[2][3] + vector.w * matrix.rows[3][3];
  vector.w = result.w;
  vector.x = result.x;
  vector.y = result.y;
  vector.z = result.z;
}

void DrPixlShadowRaytrace::raytracePass() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->setupAlphaBlend(0);
  DrPixlRenderTarget *target = unknown18;
  target->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  bool quarterDepth = m_drMan->unknown1e10;
  if (!quarterDepth) {
    target->setRenderTarget();
  } else {
    target->setRenderTarget(*m_drMan->m_drPixlMan->unknown7f0->unknown1c0->unknown120);
  }
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getShadowShdObj(3);
  u32 branchLess = quarterDepth ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("BRANCH_LESS"), branchLess);
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 projInv = uniform.unknown001("gProjInv");
  u32 params = uniform.unknown001("Params");
  u32 uvToScreenPos = uniform.unknown001("UVToScreenPos");
  u32 lgtInfo = uniform.unknown001("LgtInfo");
  u32 proj = uniform.unknown001("gProj");
  u32 clipParam = uniform.unknown001("gClipParam");
  int downDepthLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTDownDepth");
  int expStencilLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTExpStencil");
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrPixlPostMan *postMan = pixlMan->unknown7f0->m_drPixlPostMan;
  uniform.setMat44SetMat44(projInv, viewWork->unknown3c0);
  mm::Vec4 paramValue = mm::Vec4::zero;
  paramValue.x = postParm->unknown1010;
  paramValue.y = postParm->unknown101c;
  paramValue.z = postParm->unknown1020;
  paramValue.w = static_cast<f32>(mtRand(0, 8));
  uniform.setF32SetVec4(params, &paramValue.x);
  f32 uvScreen[4];
  uvScreen[0] = 2.0f;
  uvScreen[1] = -2.0f;
  uvScreen[2] = -1.0f;
  uvScreen[3] = 1.0f;
  uniform.setF32SetVec4(uvToScreenPos, uvScreen);
  uniform.setMat44SetMat44(proj, viewWork->unknown380);
  mm::Vec4 lightInfo = mm::Vec4::zero;
  if (postParm->unknown2dc == 1) {
    DrLightMan *lightMan = m_drMan->unknown588;
    lightInfo.x = lightMan->unknown150.x;
    lightInfo.y = lightMan->unknown150.y;
    lightInfo.z = lightMan->unknown150.z;
  } else {
    f32 yaw = postParm->unknown1014 * mm::DEG_TO_RAD;
    f32 pitch = postParm->unknown1018 * mm::DEG_TO_RAD;
    switch (postParm->unknown100c) {
    case 0: {
      const mm::Vec3 light = m_drMan->unknown588->unknown110;
      lightInfo.x = -light.x;
      lightInfo.y = -light.y;
      lightInfo.z = -light.z;
      break;
    }
    case 1: {
      const mm::Vec3 light = m_drMan->unknown588->unknown110;
      // The game computes the horizontal length and discards it.
      sqrtf(light.x * light.x + 0.0f + light.z * light.z);
      f32 angle = pitch + atan2f(-light.y, sqrtf(light.x * light.x + light.z * light.z));
      mm::Vec3 direction;
      direction.y = -sinf(angle);
      direction.x = light.x * cosf(angle);
      direction.z = light.z * cosf(angle);
      direction.unknown001();
      direction = -direction;
      lightInfo.x = direction.x;
      lightInfo.y = direction.y;
      lightInfo.z = direction.z;
      break;
    }
    case 2: {
      const mm::Vec3 light = m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->unknown18790;
      lightInfo.x = -light.x;
      lightInfo.y = -light.y;
      lightInfo.z = -light.z;
      break;
    }
    case 3: {
      const mm::Vec3 light = m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->unknown18790;
      sqrtf(light.x * light.x + 0.0f + light.z * light.z);
      mm::Vec3 direction;
      direction.y = -sinf(pitch);
      direction.x = light.x * cosf(pitch);
      direction.z = light.z * cosf(pitch);
      direction.unknown001();
      direction = -direction;
      lightInfo.x = direction.x;
      lightInfo.y = direction.y;
      lightInfo.z = direction.z;
      break;
    }
    case 4: {
      lightInfo.y = sinf(pitch);
      lightInfo.z = cosf(pitch) * cosf(yaw);
      lightInfo.x = cosf(pitch) * sinf(yaw);
      lightInfo.unknown001();
      break;
    }
    case 5: {
      lightInfo.y = sinf(pitch);
      lightInfo.z = cosf(pitch) * cosf(yaw);
      lightInfo.x = cosf(pitch) * sinf(yaw);
      lightInfo.unknown001();
      lightInfo.z = -lightInfo.z;
      lightInfo.x = -lightInfo.x;
      mm::Vec3 right;
      right.unknown004(mm::Vec3::unitY, viewWork->unknown410);
      right.unknown001();
      mm::Vec3 forward;
      forward.unknown004(right, mm::Vec3::unitY);
      forward.unknown001();
      mm::Vec3 up;
      up.unknown004(forward, right);
      up.unknown001();
      mm::Mat44 basis;
      basis.rows[0][0] = right.x;
      basis.rows[0][1] = right.y;
      basis.rows[0][2] = right.z;
      basis.rows[0][3] = 0.0f;
      basis.rows[1][0] = up.x;
      basis.rows[1][1] = up.y;
      basis.rows[1][2] = up.z;
      basis.rows[1][3] = 0.0f;
      basis.rows[2][0] = forward.x;
      basis.rows[2][1] = forward.y;
      basis.rows[2][2] = forward.z;
      basis.rows[2][3] = 0.0f;
      basis.rows[3][0] = 0.0f;
      basis.rows[3][1] = 0.0f;
      basis.rows[3][2] = 0.0f;
      basis.rows[3][3] = 1.0f;
      unknown002(lightInfo, basis);
      lightInfo.unknown001();
      break;
    }
    }
  }
  mm::Mat44 view = viewWork->unknown80;
  unknown002(lightInfo, view);
  uniform.setF32SetVec4(lgtInfo, &lightInfo.x);
  f32 clip[4];
  clip[0] = viewWork->unknown4cc - viewWork->unknown4c8;
  clip[1] = viewWork->unknown4cc * viewWork->unknown4c8;
  clip[2] = viewWork->unknown4cc;
  clip[3] = 0.0f;
  uniform.setF32SetVec4(clipParam, clip);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*pixlMan->getPixlObj(12)->unknown70, expStencilLocation);
  apCache->beginTexSampling(3, 0);
  apCache->beginBorderWhite();
  apCache->beginBorderDepthMax();
  apCache->setTexture(*postMan->getDownDepth()->unknown70, downDepthLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  if (quarterDepth) {
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_EQUAL);
  }
  shdList->renderTriangle();
  target->setColorInvalidate();
}

} // namespace ml
