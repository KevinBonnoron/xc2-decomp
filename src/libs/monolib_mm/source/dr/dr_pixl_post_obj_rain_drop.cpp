#include "dr/dr_pixl_post_obj_rain_drop.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

// unknown28 and unknown2c are set in the init list. The game stores 0.0f and 0.1f with one merged 64-bit store (`str x8, [x19, #0x28]` at 0x71008378e4) and 0.2f with a second store at 0x30; render
// loads all three as floats (`ldr s6, [x21, #0x28]` at 0x7100838770, 0x2c at 0x71008387d8, 0x30 at 0x71008387fc).
DrPixlPostObjRainDrop::DrPixlPostObjRainDrop(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), unknown18(0), unknown28(0.0f), unknown2c(0.1f), unknown30(0.2f) {
  m_drPixlRenderTarget = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
}

DrPixlPostObjRainDrop::~DrPixlPostObjRainDrop() { MTL_SAFE_DELETE(m_drPixlRenderTarget); }

void DrPixlPostObjRainDrop::resetColorBuff() {}

void DrPixlPostObjRainDrop::releaseColorBuff() {}

void DrPixlPostObjRainDrop::requestRebuildDepth() { unknown18 |= 2; }

void DrPixlPostObjRainDrop::requestUseLoadedDepth() { unknown18 &= ~4; }

void DrPixlPostObjRainDrop::requestSaveDepth(const char *) {}

void DrPixlPostObjRainDrop::update() { m_drMan->unknown120[m_drMan->unknown1c98]->getRainDropOn(); }

// Inferred role: the texture matrix of one rain layer (two rows of four), offset taken off the second row; original name unknown.
static inline void unknown001(f32 *out, f32 scaleX, f32 scaleY, f32 angle, f32 offset) {
  const f32 sinValue = sinf(angle);
  const f32 cosValue = cosf(angle);
  out[0] = scaleX * cosValue;
  out[1] = scaleY * sinValue;
  out[2] = (cosValue * -0.5f - sinValue * 0.5f) + 0.5f;
  out[3] = 0.0f;
  out[4] = -(scaleX * sinValue);
  out[5] = scaleY * cosValue;
  out[6] = ((sinValue * 0.5f - cosValue * 0.5f) + 0.5f) - offset;
  out[7] = 0.0f;
}

void DrPixlPostObjRainDrop::render() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (postParm->getRainDropOn() && !(postParm->unknown3c0[0] <= 0.0f)) {
    DrIniSys *iniSys = m_drMan->m_drIniSys;
    const grlib::CGLibTextureBuffer *depthTexture = (unknown18 & 4) == 0 ? &iniSys->unknown98[14] : m_drPixlRenderTarget->unknown70;
    const grlib::CGLibTextureBuffer &rainTexture = iniSys->unknown98[13];
    bool isDebug = postParm->unknown3d9;
    DrAPCache *apCache = m_drMan->m_drAPCache;
    DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
    DrShdMan *shdMan = m_drMan->m_drShdMan;
    DrPixlRenderTarget *target;
    if (!isDebug) {
      target = pixlMan->getPixlObj(5);
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    } else {
      target = pixlMan->unknown7f0->unknown150;
      target->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
      grlib::CGLibColorCtl::setBlendControl(
          GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_8, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    }
    DrShdDataList *shdList = shdMan->m_drShdDataList;
    DrShdDataObj *shader = shdList->getPostShdObj(0x37);
    s32 debugMode = postParm->unknown3bc;
    u32 debugDisp = debugMode > 0 ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("DEB_DISP_ON"), debugDisp);
    u32 indoorOcc = postParm->unknown3d8 ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("INDOOR_OCC"), indoorOcc);
    shader->setDeclarationIdx(shader->getDeclarationOfs("USE_HW_SHW"), 2);
    shdList->bindShdRainDropVertex();
    shader->setupShader(0u);
    {
      grlib::CGLibUniformEtcUtility uniform(shader);
      uniform.setUseUniformBlock("U_POST");
      u32 viewProj = uniform.unknown001("gViewProj");
      u32 view = uniform.unknown001("gView");
      u32 scal = uniform.unknown001("gScal[0]");
      u32 radius = uniform.unknown001("gRadius[0]");
      u32 color = uniform.unknown001("gColor[0]");
      u32 lgtParam = uniform.unknown001("gLgtParam");
      u32 screenInfo = uniform.unknown001("gScreenInfo");
      u32 debugParam = uniform.unknown001("gDebugParam");
      u32 shMat = uniform.unknown001("gShMat");
      u32 shOfs = uniform.unknown001("gShOfs");
      int rainDropLocation = shader->unknown001()->getTextureLocation("gTRainDrop");
      int rainDepthLocation = shader->unknown001()->getTextureLocation("gTRainDepth");
      int depthLocation = shader->unknown001()->getTextureLocation("gTDep");
      // The game calls it and drops the result (ruling 5).
      shader->unknown001()->getTextureLocation("gTRainNormal");
      int shwLocation = shader->unknown001()->getTextureLocation("gShw");
      DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
      {
        mm::Mat44 matrix;
        {
          mm::Mat44 rotation;
          rotation.setRotXYZ(mm::Vec3(postParm->unknown3c0[4] * mm::DEG_TO_RAD, postParm->unknown3c0[5] * mm::DEG_TO_RAD, 0.0f));
          mm::Vec3 direction;
          rotation.unknown031(direction, -mm::Vec3::unitY);
          matrix.unknown010(1.0f, 10.0f, 1.0f);
          f32 windScale = postParm->unknown45c * 0.01f;
          if (windScale > 0.0f) {
            const mm::Vec3 &wind = m_drMan->getGlobalWind();
            if (!wind.unknown003()) {
              // The game computes the wind speed and drops it: only the sqrtf call remains (0x7100837f04).
              sqrtf(wind.unknown005(wind));
              direction.x = direction.x + windScale * wind.x;
              direction.z = direction.z + windScale * wind.z;
              direction.unknown001();
            }
          }
          mm::Quat quat;
          mm::unknown005(quat, -mm::Vec3::unitY, direction);
          mm::unknown001(rotation, quat);
          matrix.unknown009(matrix, rotation);
        }
        matrix.unknown009(matrix, viewWork->unknown80);
        uniform.setMat44SetMat44(view, matrix);
        matrix.unknown009(matrix, viewWork->unknown380);
        uniform.setMat44SetMat44(viewProj, matrix);
      }
      DrPixlPostParm::stRainDropLayerInfo layers[3];
      postParm->getRanDropLayerInfo(0, layers[0]);
      postParm->getRanDropLayerInfo(1, layers[1]);
      postParm->getRanDropLayerInfo(2, layers[2]);
      const f32 radii[3] = {layers[0].unknown00, layers[1].unknown00, layers[2].unknown00};
      const f32 scales[3][2] = {{layers[0].unknown04, layers[0].unknown08}, {layers[1].unknown04, layers[1].unknown08}, {layers[2].unknown04, layers[2].unknown08}};
      const f32 rotates[3] = {layers[0].unknown10, layers[1].unknown10, layers[2].unknown10};
      // The last speed is loaded ahead of the other two in the source: the order of the loads of the game.
      const f32 speed2 = layers[2].unknown0c;
      const f32 speeds[2] = {layers[0].unknown0c, layers[1].unknown0c};
      f32 scroll = postParm->unknown3c0[3] * (m_drMan->m_glbSpd / 30.0f);
      f32 scroll0 = unknown28 + speeds[0] * scroll;
      if (scroll0 > 1.0f) {
        scroll0 = scroll0 - static_cast<f32>(static_cast<int>(scroll0));
      }
      unknown28 = scroll0;
      f32 scroll1 = speeds[1] * scroll + unknown2c;
      if (scroll1 > 1.0f) {
        scroll1 = scroll1 - static_cast<f32>(static_cast<int>(scroll1));
      }
      unknown2c = scroll1;
      f32 scroll2 = speed2 * scroll + unknown30;
      if (scroll2 > 1.0f) {
        scroll2 = scroll2 - static_cast<f32>(static_cast<int>(scroll2));
      }
      unknown30 = scroll2;
      {
        f32 scaleOffset[24];
        // The first layer is written in place: the game reads unknown28 after its sine and cosine, unknown2c and unknown30 before theirs.
        {
          const f32 scaleY = scales[0][1] * 10.0f;
          const f32 angle = rotates[0] * mm::DEG_TO_RAD;
          const f32 sinValue = sinf(angle);
          const f32 cosValue = cosf(angle);
          const f32 offset = unknown28;
          scaleOffset[0] = scales[0][0] * cosValue;
          scaleOffset[1] = scaleY * sinValue;
          scaleOffset[2] = (cosValue * -0.5f - sinValue * 0.5f) + 0.5f;
          scaleOffset[3] = 0.0f;
          scaleOffset[4] = -(scales[0][0] * sinValue);
          scaleOffset[5] = scaleY * cosValue;
          scaleOffset[6] = ((sinValue * 0.5f - cosValue * 0.5f) + 0.5f) - offset;
          scaleOffset[7] = 0.0f;
        }
        unknown001(&scaleOffset[8], scales[1][0], scales[1][1] * 10.0f, rotates[1] * mm::DEG_TO_RAD, unknown2c);
        unknown001(&scaleOffset[16], scales[2][0], scales[2][1] * 10.0f, rotates[2] * mm::DEG_TO_RAD, unknown30);
        uniform.setF32SetF32Array(scal, scaleOffset, 0x18);
      }
      {
        f32 radiusValue[12];
        radiusValue[0] = radii[0];
        radiusValue[1] = radii[0] * 5.0f;
        radiusValue[4] = radii[1];
        radiusValue[5] = radii[1] * 5.0f;
        radiusValue[8] = radii[2];
        radiusValue[9] = radii[2] * 5.0f;
        radiusValue[2] = 1.0f / static_cast<f32>(target->unknownbc);
        radiusValue[3] = 1.0f / static_cast<f32>(target->unknownc0);
        radiusValue[6] = 0.0f;
        radiusValue[7] = 0.0f;
        uniform.setF32SetF32Array(radius, radiusValue, 0xc);
      }
      uniform.setF32SetF32Array(color, &postParm->unknown3dc[0][0], 0xc);
      {
        mm::Vec4 lgt;
        f32 fade = 1.0f - postParm->unknown3c0[2];
        f32 toneScale = 1.0f / pixlMan->unknown7f0->unknown188;
        f32 dimmed = fade * toneScale;
        lgt.x = debugMode > 0 ? toneScale : dimmed;
        lgt.y = postParm->unknown3c0[0];
        lgt.z = 1.0f / static_cast<f32>(target->unknownbc) + 1.0f / static_cast<f32>(target->unknownbc);
        lgt.w = 1.0f / static_cast<f32>(target->unknownc0) + 1.0f / static_cast<f32>(target->unknownc0);
        uniform.setVec4SetVec4(lgtParam, lgt);
      }
      {
        mm::Vec4 info;
        info.x = 1.0f / static_cast<f32>(target->unknownbc);
        info.y = 1.0f / static_cast<f32>(target->unknownc0);
        info.z = 0.0f;
        info.w = 0.0f;
        uniform.setVec4SetVec4(screenInfo, info);
      }
      {
        s32 debugValue[4];
        debugValue[0] = postParm->unknown3bc;
        debugValue[1] = 0;
        debugValue[2] = 0;
        debugValue[3] = 0;
        uniform.setS32SetIVec4(debugParam, debugValue);
      }
      const grlib::CGLibTextureBuffer *shadowTexture;
      {
        mm::Mat44 shadowMatrix;
        f32 shadowOffset;
        DrPixlShadowCacheMan *cacheMan = m_drPixlMan->m_drPixlShadowCacheMan;
        if (postParm->unknown10c4) {
          DrPixlShadowCacheMan::SHCACHE_WORK_TBL &table = cacheMan->m_SHCACHE_WORK_TBL[3];
          shadowMatrix = table.unknown58b0;
          shadowOffset = -table.unknown5858;
          shadowTexture = table.m_cGLibDepthTarget.unknown128;
        } else {
          DrPixlShadowCacheMan::SHCACHE_WORK_TBL &table = cacheMan->m_SHCACHE_WORK_TBL[1];
          shadowMatrix = table.unknown58b0;
          shadowOffset = -table.unknown5858;
          shadowTexture = table.m_cGLibDepthTarget.unknown128;
        }
        uniform.setMat44SetMat44(shMat, shadowMatrix);
        f32 offset[4] = {0.0f, 0.0f, shadowOffset, 0.0f};
        uniform.setF32SetVec4(shOfs, offset);
      }
      apCache->beginTexSampling(0, 1);
      apCache->setTexture(rainTexture, rainDropLocation);
      apCache->beginTexSampling(0, 0);
      apCache->setTexture(*depthTexture, rainDepthLocation);
      apCache->setTexture(*m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth()->unknown70, depthLocation);
      apCache->setTexture(*shadowTexture, shwLocation);
      target->setRenderTarget();
      apCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_1);
      apCache->setupDepthStencil(0, 0, 0, 0);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderRainDrop();
      apCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_0);
    }
    if (isDebug) {
      DrPixlRenderTarget *screenTarget = m_drPixlMan->unknown7f0->unknown138;
      screenTarget->setRenderTarget();
      DrAPGxType::setupScreenQuads(false);
      grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
      DrShdDataList *debugList = shdMan->m_drShdDataList;
      DrShdDataObj *debugShader = debugList->getDebugShdObj(0);
      debugShader->setDeclarationIdx(debugShader->getDeclarationOfs("MUL_SAMPLE"), 1);
      debugShader->setDeclarationIdx(debugShader->getDeclarationOfs("TEX_TYPE"), 1);
      debugShader->setDeclarationIdx(debugShader->getDeclarationOfs("DEGAMMA"), 2);
      debugShader->setDeclarationIdx(debugShader->getDeclarationOfs("OUT_ALPHA"), 1);
      debugList->bindQuadsTex();
      debugShader->setupShader(0u);
      grlib::CGLibUniformEtcUtility debugUniform(debugShader);
      debugUniform.setUseUniformBlock("U_POST");
      u32 ofsLocation = debugUniform.unknown001("gOfs");
      u32 mulLocation = debugUniform.unknown001("gMul");
      u32 uvOfsLocation = debugUniform.unknown001("gUvOfs");
      int sampleLocation = debugShader->unknown001()->getTextureLocation("s0");
      mm::Vec4 value(1.0f, 1.0f, 1.0f, 1.0f);
      debugUniform.setF32SetVec4(mulLocation, &value.x);
      value.x = -(1.0f - value.x);
      value.y = 1.0f - value.y;
      value.z = 0.0f;
      value.w = 0.0f;
      debugUniform.setF32SetVec4(ofsLocation, &value.x);
      value.x = 1.0f;
      value.y = 1.0f;
      value.z = 0.0f;
      value.w = 0.0f;
      debugUniform.setF32SetVec4(uvOfsLocation, &value.x);
      u32 mulParam = debugUniform.unknown001("mulparm");
      mm::Vec4 mulParamValue(0.0f, 0.0f, 0.0f, 1.0f);
      debugUniform.setF32SetVec4(mulParam, &mulParamValue.x);
      debugUniform.updateData();
      debugUniform.setUniformBlock();
      apCache->beginTexSampling(2, 1);
      apCache->setTexture(*target->unknown70, sampleLocation);
      debugList->renderQuads();
      screenTarget->setColorInvalidate();
    }
  }
}

void DrPixlPostObjRainDrop::debugRender() {
  DrIniSys *iniSys = m_drMan->m_drIniSys;
  grlib::CGLibTextureBuffer *first = &iniSys->unknown98[13];
  grlib::CGLibTextureBuffer *second;
  if ((unknown18 & 4) != 0) {
    second = m_drPixlRenderTarget->unknown70;
  } else {
    second = &iniSys->unknown98[14];
  }
  int firstWidth = first->getWidth();
  int firstHeight = first->getHeight();
  m_drMan->m_drPixlMan->debugRender(*first, 5, 5, firstWidth, firstHeight, false, false, 1.0f, true);
  int secondX = firstWidth + 7;
  int secondWidth = second->getWidth();
  int secondHeight = second->getHeight();
  m_drMan->m_drPixlMan->debugRender(*second, secondX, 5, secondWidth, secondHeight, false, false, 1.0f, true);
}

} // namespace ml
