#include "dr/dr_pixl_post_parm.h"

#include <math.h>
#include <string.h>

#include "dr/dr_calc_gpu_cost.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "ml/align.h"

namespace ml {

bool DrPixlPostParm::isShwRaytrace() const { return m_shwRaytrace; }

void DrPixlPostParm::calcReductionTransBuffer(int &width, int &height) const {
  width = width * unknownfdc;
  height = height * unknownfe0;
}

void DrPixlPostParm::setDOF(bool dof) { unknown514[DrMan::s_nDblIdx].m_dOF = dof; }

bool DrPixlPostParm::getTMAAOn() const { return m_TMAAOn; }

bool DrPixlPostParm::isBlm2PassExtract() const { return unknownf72 && m_TMAAOn; }

bool DrPixlPostParm::isShwRaytraceTemporalWithOthers() const {
  if (!DrMan::getIns()->isIBLHalfRes()) {
    return false;
  }
  return unknown1024;
}

f32 DrPixlPostParm::getTMAASharpness(u32 index) const {
  if (DrMan::getIns()->unknown1c60 == 0) {
    return unknown12c[index];
  }
  return unknown114[index];
}

bool DrPixlPostParm::isMotBlur2() const { return m_motBlur2; }

bool DrPixlPostParm::getBloomOn() const { return m_bloomOn; }

bool DrPixlPostParm::getToneMapOn() const { return m_toneMapOn; }

bool DrPixlPostParm::isMotBlur() const { return unknown1ca || unknown1cb; }

void DrPixlPostParm::setGlassBrk(bool isGlassBreak, u32 type) {
  m_glassBr = isGlassBreak;
  if (isGlassBreak && type != 0xffffffff) {
    unknown4d8 = 1.0f;
    unknown4dc = 0.0f;
    unknown4e0 = 1.0f;
    unknown4e4 = 0.0f;
    unknown4e8 = 10.0f;
    unknown4ec = 1.0f;
    unknown4f0 = 0.0f;
    unknown4f4 = 0.0f;
    unknown4f8 = 8.0f;
    unknown4fc = 6.0f;
    unknown500 = 2.0f;
    unknown504 = 3.0f;
    unknown508 = 1.0f;
    unknown50c = 0.05f;
    if (type == 1) {
      unknown510 = 30.0f;
    } else {
      unknown510 = 0.0f;
    }
  }
}

void DrPixlPostParm::update() {
  if (unknown10fc) {
    unknown10fc = false;
  }
}

bool DrPixlPostParm::getAAOn() const { return m_AAOn; }

bool DrPixlPostParm::getColTblOn() const { return m_colTblOn; }

f32 DrPixlPostParm::getBorderBlmMul() const { return m_borderBlmMul; }

DrPixlPostParm *DrPixlPostParm::get() { return s_pIns; }

void DrPixlPostParm::setInst() { s_pIns = this; }

DrPixlPostParm::DrPixlPostParm() { reset(); }

DrPixlPostParm::~DrPixlPostParm() {}

DrPixlPostParm &DrPixlPostParm::operator=(const DrPixlPostParm &parm) {
  __builtin_memcpy(this, &parm, sizeof(DrPixlPostParm));
  return *this;
}

void DrPixlPostParm::calcOfsRenderCheck(f32 x, f32 y) { unknownfc8 = static_cast<u32>(x * 100.0f) | static_cast<u32>(y * 100.0f) << 8; }

void DrPixlPostParm::calcReductionBuffer(int &width, int &height) {
  if (unknownfb3) {
    width = static_cast<int>(width * unknownfc0);
    height = static_cast<int>(height * unknownfc4);
    width = unknown991<8>(width);
    height = unknown991<8>(height);
  }
}

bool DrPixlPostParm::isReductionBuffer(const DrCalcGpuCost *gpuCost, bool isAuto, int width, int height) {
  if (unknownfe8 <= 0) {
    updateSpec();
    s32 isChanged = 0;
    if (unknownfd4 != unknownfdc || unknownfd8 != unknownfe0) {
      isChanged = 1;
      unknownfdc = unknownfd4;
      unknownfe0 = unknownfd8;
    }
    if ((m_reduction || gpuCost->m_autoReduction) && isAuto) {
      f32 scaleX;
      f32 scaleY;
      if (gpuCost->m_autoReduction) {
        scaleX = gpuCost->unknown20;
        scaleY = gpuCost->unknown24;
      } else if (DrMan::getIns()->unknown1c60 == 0) {
        scaleX = m_reductionScX * unknownfcc;
        scaleY = m_reductionScY * unknownfd0;
      } else {
        scaleX = m_reductionScX;
        scaleY = m_reductionScY;
      }
      int percentX = static_cast<u32>(scaleX * 100.0f);
      int percentY = static_cast<u32>(scaleY * 100.0f);
      scaleX = percentX * 0.01f;
      scaleY = percentY * 0.01f;
      int bufferWidth = static_cast<int>(width * scaleX);
      int bufferHeight = static_cast<int>(height * scaleY);
      bufferWidth = unknown991<8>(bufferWidth);
      bufferHeight = unknown991<8>(bufferHeight);
      f32 aspectX = (bufferWidth + 0.1f) / width;
      f32 aspectY = (bufferHeight + 0.1f) / height;
      if (fabsf(aspectX - unknownfc0) >= 0.01f || fabsf(aspectY - unknownfc4) >= 0.01f || !unknownfb3) {
        isChanged = 1;
        unknownfb3 = true;
        unknownfe8 = 2;
      }
      unknownfc0 = aspectX;
      unknownfc4 = aspectY;
    } else {
      unknownfc0 = 1.0f;
      unknownfc4 = 1.0f;
      if (unknownfb3) {
        unknownfb3 = false;
        isChanged = 1;
        unknownfe8 = 2;
      }
    }
    calcOfsRenderCheck(unknownfc0, unknownfc4);
    unknownfe4 = isChanged;
    return isChanged != 0;
  }
  bool isReduction = unknownfe4 == 1;
  // Measured against the game (0x710085c970): with the value stored in place (decrement before or after it) clang schedules the shift after the
  // subtraction and the stores in the other order (3 rows of 138 instructions differ); computed first it matches.
  s32 nextMode = isReduction << 1;
  unknownfe8--;
  unknownfe4 = nextMode;
  return isReduction;
}

bool DrPixlPostParm::updateSpec() {
  s32 mode = DrMan::get()->m_renderSpecMode;
  s32 oldMode = unknown1100;
  if (oldMode == DrMan::get()->m_renderSpecMode) {
    if (unknown1100 != 1) {
      return false;
    }
  } else {
    unknown1100 = DrMan::get()->m_renderSpecMode;
    if (unknown1100 != 1) {
      if (mode == 0) {
        const DrPixlPostParm &spec = DrMan::getIns()->m_drIniSys->m_drPixlPostParm;
        m_reductionScX = spec.m_reductionScX;
        m_reductionScY = spec.m_reductionScY;
        m_reduction = spec.m_reduction;
        unknownfe8 = 0;
        unknownfea = 0;
        m_TMAAOn = spec.m_TMAAOn;
        m_AAOn = spec.m_AAOn;
        m_sSAO = spec.m_sSAO;
        unknown174 = spec.unknown174;
        unknown48a = spec.unknown48a;
        unknown1ca = spec.unknown1ca;
        m_motBlur2 = spec.m_motBlur2;
        m_bloomOn = spec.m_bloomOn;
        m_godRay = spec.m_godRay;
        m_charDirShadow = spec.m_charDirShadow;
        m_shwRaytrace = spec.m_shwRaytrace;
        m_rainDropOn = spec.m_rainDropOn;
        DrMan::getIns()->m_drCalcGpuCost->m_autoReduction = true;
        unknown16d = spec.unknown16d;
        unknown114[0] = spec.unknown114[0];
        DrMan::get()->unknown1d76 = false;
      }
      if (unknown1100 == 2) {
        const DrPixlPostParm &spec = DrMan::getIns()->m_drIniSys->m_drPixlPostParm;
        DrMan::getIns()->m_drCalcGpuCost->m_autoReduction = false;
        unknown16d = spec.unknown16d;
        unknown114[0] = 0.4f;
      }
      if (unknown1100 == 3) {
        const DrPixlPostParm &spec = DrMan::getIns()->m_drIniSys->m_drPixlPostParm;
        unknown16d = false;
        unknown114[0] = spec.unknown114[0];
        DrMan::getIns()->m_drCalcGpuCost->m_autoReduction = true;
      }
      return false;
    }
  }
  m_reductionScX = 0.5f;
  m_reductionScY = 0.5f;
  m_reduction = true;
  unknownfe8 = 0;
  unknownfea = 0;
  m_TMAAOn = false;
  m_AAOn = true;
  m_sSAO = false;
  unknown174 = false;
  unknown48a = false;
  unknown1ca = false;
  m_motBlur2 = false;
  m_bloomOn = false;
  m_godRay = false;
  m_charDirShadow = false;
  m_shwRaytrace = false;
  m_rainDropOn = false;
  DrMan::get()->unknown1d76 = true;
  return false;
}

void DrPixlPostParm::setOverrideToneMap(f32 overrideToneMap) {
  unknown039 &parm = unknown514[DrMan::s_nDblIdx];
  parm.unknown04 = true;
  parm.unknown08 = overrideToneMap;
}

f32 DrPixlPostParm::getToonDirLightScale() const {
  if (DrMan::getIns()->m_toonDirLightScale) {
    return unknown2a0;
  }
  return 1.0f;
}

void DrPixlPostParm::getRanDropLayerInfo(u32 layer, stRainDropLayerInfo &info) const {
  info.unknown00 = unknown40c[0][layer];
  info.unknown04 = unknown40c[1][layer];
  info.unknown08 = unknown40c[2][layer];
  info.unknown0c = unknown40c[4][layer];
  info.unknown10 = unknown40c[3][layer];
}

void DrPixlPostParm::OnCloseAttriMenu() { unknown10fc = true; }

// Every default is written out (ruling 8, measured): a table of constants and a loop over unknown364.unknown1c[3] to [7] leaves 128 differing rows.
void DrPixlPostParm::reset() {
  m_toneMax = 5.0f;
  m_toneMin = 1.0f;
  m_toneRatio = 0.2f;
  m_toneRatioLast = 1.0f;
  m_toneBlmMax = 5.0f;
  m_toneBlmRatio = 0.2f;
  unknown28 = 0.75f;
  unknown2c = 0.85f;
  unknown30 = 0.001f;
  unknown34 = 0.05f;
  unknown38 = 0.05f;
  m_toneBlmMin = 1.0f;
  m_toneBlmRatioLast = 0.5f;
  unknown10fd = false;
  m_borderBlmSub = 0.74f;
  m_borderBlmMul = 0.079f;
  m_borderBlmSecSub = 0.1f;
  m_borderBlmSecMul = 0.01f;
  m_borderBlmMax = 1.0f;
  unknownb8 = 1;
  unknownbc = 1;
  unknownc0[0] = 0.0f;
  m_godRayWeight = 0.95f;
  m_godRayDecay = 0.99f;
  unknownf5c = 1.0f;
  unknownf60 = 0.01f;
  unknownf64 = 20.0f;
  unknownf68 = 1.0f;
  unknownf6c = 0.0f;
  unknownc4 = 5;
  m_godRayStrength = 0.7f;
  m_aAEdgeSharpness = 8.0f;
  m_aAEdgeThreshold = 0.322f;
  m_aAEdgeThresholdMin = 0.05f;
  m_aAEdgeRanges = 0.5f;
  m_reductionScX = 1.0f;
  m_reductionScY = 1.0f;
  unknownfcc = 1.0f;
  unknownfd0 = 1.0f;
  unknownfe4 = 0;
  unknownfc8 = 0;
  unknownfc0 = 1.0f;
  unknownfc4 = 1.0f;
  unknownfd4 = 0.5f;
  unknownfd8 = 0.5f;
  unknownfdc = 0.5f;
  unknownfe0 = 0.5f;
  unknownfe8 = 0;
  m_sSAOBlurStr = 1.0f;
  unknown1a0 = 2.0f;
  unknown1a4 = 1.03f;
  unknown1a8 = 1.5f;
  unknown1ac = 0.15f;
  unknown1b4 = 70000.0f;
  unknown1b0 = 10000.0f;
  unknown1b8 = 1.0f;
  unknown1bc = 1.0f;
  unknownfea = 0;
  unknown1c0 = 2;
  unknown1c4 = 0.12f;
  unknown1c8 = true;
  unknown1c9 = true;
  m_motBlur2 = false;
  unknown1fd = true;
  unknown200 = 10.0f;
  unknown204 = 0.1f;
  unknown20c = 1.0f;
  unknown210 = 1.0f;
  unknown208 = 0.7f;
  unknown214 = 20.0f;
  unknown1004 = 10.0f;
  m_toneMapOn = false;
  unknown01 = false;
  m_AAOn = true;
  m_TMAAOn = false;
  unknown48a = false;
  m_bloomOn = true;
  unknown174 = false;
  unknown1048 = 0.5f;
  m_lensFlare = false;
  m_godRay = true;
  m_colTblOn = false;
  unknown26c = 0;
  m_colorFilterTransZ = false;
  unknown278 = 0;
  unknown27c = 8.0f;
  unknown280 = 50.0f;
  unknown284 = 1.0f;
  unknown288 = 1.0f;
  unknown28c = 0;
  unknown290 = 0;
  unknown294 = 1.0f;
  unknown298 = 1.0f;
  unknown29c = false;
  m_sSAO = false;
  unknown29d = false;
  unknown364.m_shadowChacheAngle = 15.5f;
  unknown464 = 0.31f;
  m_colorFilterFrm = -1.0f;
  m_reduction = false;
  m_dispReduction = false;
  unknownfb3 = false;
  unknownfb4 = true;
  unknown02 = false;
  unknown3d = false;
  unknown3f = false;
  unknowned = false;
  unknown195 = false;
  unknown110 = false;
  unknown489 = false;
  unknown175 = false;
  unknown1ca = false;
  unknown1cb = false;
  unknown1cc = true;
  unknown1d1 = false;
  unknown1cd = true;
  unknown1f4 = 1.0f;
  unknown1f8 = 1.0f;
  m_appBlur = true;
  unknown1cf = true;
  m_spBlur = false;
  unknown10fc = false;
  unknown48c = 2.2f;
  unknown490 = false;
  unknown491 = false;
  unknown4bd = true;
  unknown492 = true;
  unknown494 = 1.0f;
  unknown498 = 1.0f;
  unknown49c = 0.25f;
  unknown4a0 = 1000.0f;
  unknown4a4 = 1200.0f;
  unknown4a8 = 1.0f;
  unknown4ac = 1.0f;
  unknown4bc = false;
  unknown480 = false;
  unknown484 = 3.0f;
  unknown2a0 = 1.0f;
  unknown2a4 = 1.0f;
  unknown2a8 = 0.0f;
  unknown2ac = 0.5f;
  unknown2b4 = false;
  unknown2b8 = 0.0f;
  unknown2bc = 0.0f;
  unknown2c0 = true;
  unknown2c4 = 0.0f;
  unknown2c8 = false;
  unknown2cc = 20.0f;
  unknown2d0 = 10.0f;
  unknown2d4 = 1;
  unknown2d8 = 1;
  unknown2dc = 0.0f;
  unknown2e0 = 1.0f;
  unknown2e4 = 0.0f;
  unknown2e8 = 0.0f;
  unknown2ec = 0.1f;
  unknown2f0 = true;
  unknown2b0 = 0.5f;
  unknown2f4 = 0.0f;
  unknown106a = true;
  const unknown040 value106c = {4.0f, 0.3f};
  unknown106c = value106c;
  unknown4c0 = mm::Col3::black;
  unknown4cc = 0.0f;
  for (int i = 0; i < 6; i++) {
    unknown12c[i] = 0.8f;
    unknown114[i] = 0.8f;
  }
  unknown144 = 0.05f;
  unknown148 = 100.0f;
  unknown14c = 8;
  unknown150 = 0.5f;
  unknown154 = 3.0f;
  unknown158 = false;
  unknown15c = 0.0f;
  unknown160[0] = 0.0f;
  unknown160[1] = 0.3f;
  unknown160[2] = 0.5f;
  unknown16c = true;
  unknown16d = true;
  unknown16e = false;
  unknown16f = false;
  unknown170 = 4.0f;
  unknown468 = 0.2f;
  unknown46c = 0.31830987f;
  unknownf7c = 1.0f;
  unknownf80 = 0.73f;
  unknownf84 = false;
  unknownf88 = 1.0f;
  unknownf8c = 0.0f;
  m_specularStr = 0.0f;
  m_dispGlobalIBLTex = false;
  unknown24c = 0;
  unknown250 = false;
  unknown254 = 0;
  unknown258 = false;
  unknown259 = true;
  unknown25a = false;
  unknown25c = 1.0f;
  unknown260 = 1.0f;
  unknownf78 = 2;
  unknown264 = 60;
  unknown268 = false;
  unknown269 = true;
  unknown105c = false;
  unknown105d = false;
  unknown105e = true;
  unknown105f = true;
  unknown1060 = true;
  unknown1061 = true;
  unknown1062 = false;
  m_blmWeight[0][0] = 0.039f;
  m_blmWeight[0][1] = 0.315f;
  m_blmWeight[0][2] = 0.197f;
  unknownf74 = 0;
  unknownf58 = 1;
  m_blmWeight[0][3] = 0.0f;
  m_blmWeight[0][4] = 0.0f;
  m_blmWeight[1][0] = 0.0f;
  m_blmWeight[1][1] = 0.1f;
  m_blmWeight[1][2] = 0.2f;
  m_blmWeight[1][3] = 0.3f;
  m_blmWeight[1][4] = 0.4f;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 5; j++) {
      m_blmStr[i][j] = 1.0f;
    }
  }
  unknownf70 = false;
  unknownf71 = true;
  unknownf72 = true;
  unknownf73 = true;
  m_defferedColor = false;
  unknown305 = false;
  unknown306 = false;
  unknown307 = false;
  unknown308 = false;
  unknown309 = false;
  unknown30a = false;
  unknown30b = false;
  unknown30c = false;
  unknown30d = false;
  unknown30e = false;
  unknown30f = false;
  unknown310 = false;
  unknown311 = false;
  unknown312 = false;
  unknown313 = false;
  unknown314 = false;
  unknown315 = false;
  unknown316 = false;
  unknown317 = false;
  unknown318 = false;
  unknown319 = false;
  unknown31a = false;
  unknown31b = false;
  unknown31c = false;
  unknown31d = false;
  unknown1025 = false;
  unknown1026 = false;
  unknown1027 = false;
  unknown1028 = false;
  unknown103c = true;
  unknown103d = true;
  m_charDirShadow = true;
  unknown1040 = 31.5f;
  unknown1044 = 3.0f;
  unknown102c = 1.0f;
  m_shadowStr = 1.0f;
  unknown1030 = mm::Col3::black;
  unknown474 = 1.0f;
  unknown478 = 0.5f;
  unknown47c = 0.3f;
  unknown3a4 = false;
  unknown104c = false;
  unknown364.unknown1c[0] = 4.0f;
  unknown364.unknown00[0] = 1522.0f;
  unknown364.unknown00[1] = 1522.0f;
  unknown364.unknown1c[1] = 4.0f;
  unknown364.unknown00[2] = 1522.0f;
  unknown364.unknown0c[0] = -1054.0f;
  unknown364.unknown1c[2] = 2.0f;
  unknown364.unknown1c[8] = 1.0f;
  m_doFDistance = 20.0f;
  m_doFRange = 10.0f;
  unknown364.unknown0c[1] = -1074.0f;
  unknown364.unknown0c[2] = -1365.0f;
  unknown364.unknown1c[3] = 16.0f;
  unknown364.unknown1c[4] = 80.0f;
  unknown364.unknown1c[5] = 434.0f;
  unknown364.unknown1c[6] = 50.0f;
  unknown364.unknown1c[7] = 15.0f;
  m_doFLens = 0.6f;
  m_doFBlend = 1.0f;
  const unknown041 focus = {0.5f, 6.0f};
  unknown240 = focus;
  unknown1050 = 4.0f;
  unknown1054 = 4.0f;
  unknown1058 = 4.0f;
  m_doFStrength = 4.0f;
  m_blmLensMul = 2.5f;
  m_blmLensMax = 1;
  m_blmLensWeight = 0.16f;
  m_blmLensDecay = 1.01f;
  m_blmLensStrength = 10.45f;
  m_blmLensParmMax = 2.0f;
  unknown218 = false;
  unknown219 = false;
  m_dofHLvMode = false;
  unknown21b = false;
  m_dOFAutoFocus = false;
  unknown21d = false;
  m_DOFAutoFocusDebug = false;
  m_dofPixlLv = 0;
  m_blmLensSub = 0.6f;
  m_blmLensRot = 0.0f;
  m_blmLensUVDecay = 0.28f;
  unknown178 = 1.5f;
  unknown17c = 1.0f;
  unknown180 = 0.1f;
  unknown184 = 0.5f;
  unknown188 = 0.119f;
  m_doFPixlRatio = 5.0f;
  m_dOFFocusNum = 0;
  unknownf94 = 0.7f;
  unknown18c = 0.11f;
  unknown190 = 0.0f;
  unknownf98 = 5.0f;
  unknownfa0 = false;
  unknownf9c = 0.5f;
  unknownfa4 = 0.15f;
  unknownfa8 = 30.0f;
  unknownfac = 0.01f;
  unknownfb0 = true;
  unknownfb1 = true;
  unknown3a5 = false;
  unknown3a8 = 1.0f;
  unknown3ac = 20.0f;
  unknown3b0 = 0.0f;
  unknown3b4 = 1.0f;
  m_shwRaytrace = true;
  unknown1008 = 0;
  unknown100c = 1;
  unknown1010 = 0.15f;
  unknown1018 = 44.01f;
  unknown1014 = -6.57f;
  unknown101c = 8.0f;
  unknown1020 = 0.73f;
  unknown1024 = true;
  unknown1069 = false;
  unknown1064 = 0.0f;
  unknown1068 = false;
  unknown2f8 = true;
  unknown2fc = 0.8f;
  unknown300 = 0.3f;
  unknown1074 = false;
  unknown1078 = 0;
  m_gBuffDebug = false;
  for (int i = 0; i < 8; i++) {
    unknown320[i].unknown00[0] = 0.0f;
  }
  for (int i = 0; i < 8; i++) {
    unknown320[i].unknown00[1] = 1.0f;
  }
  for (int i = 0; i < 4; i++) {
    unknown10e0[i] = 0;
  }
  unknown10f0 = 0;
  unknownff0 = mm::Vec3::zero;
  unknown1000 = false;
  unknown1001 = false;
  m_weather = 0;
  m_lightNum = 0;
  m_inOut = false;
  m_weatherFrame[0] = 60.0f;
  m_weatherFrame[1] = 60.0f;
  const unknown040 wet1090 = {0.0f, 0.5f};
  unknown1090 = wet1090;
  const unknown040 wet1098 = {0.5f, 0.46f};
  unknown1098 = wet1098;
  unknown10a0 = 0.0f;
  unknown10a4 = 0.0f;
  unknown10a8 = 0.0f;
  unknown10ac = 0.0f;
  unknown10b0 = 0.0f;
  unknown10b4 = 0.0f;
  unknown10b8 = 1;
  unknown10bc = 1;
  m_rainDropOn = true;
  unknown3b9 = false;
  unknown3bc = 0;
  unknown3c0[0] = 0.0f;
  unknown3c0[1] = 0.0f;
  unknown3c0[2] = 0.69f;
  unknown3c0[4] = 28.88f;
  unknown3c0[5] = -0.000004f;
  unknown448 = 0.15f;
  unknown44c = false;
  unknown450 = 0x782b467d;
  unknown458 = 0.0f;
  unknown3d8 = true;
  unknown3d9 = true;
  unknown454 = 5;
  unknown10c0 = 60;
  unknown10c4 = true;
  unknown3c0[3] = 2.49f;
  unknown3dc[0][0] = 0.675f;
  unknown3dc[0][1] = 0.7005f;
  unknown3dc[0][2] = 0.75f;
  unknown3dc[0][3] = 0.6f;
  unknown40c[0][0] = 0.94f;
  unknown40c[1][0] = 9.7f;
  unknown40c[2][0] = 6.64f;
  unknown40c[4][0] = 2.25f;
  unknown40c[3][0] = -3.36f;
  unknown3dc[1][0] = 0.630588f;
  unknown3dc[1][1] = 0.660147f;
  unknown3dc[1][2] = 0.67f;
  unknown3dc[1][3] = 0.76f;
  unknown40c[0][1] = 12.69f;
  unknown40c[1][1] = 22.39f;
  unknown40c[2][1] = 7.31f;
  unknown40c[4][1] = 0.9f;
  unknown40c[3][1] = -2.69f;
  unknown3dc[2][0] = 0.506479f;
  unknown3dc[2][1] = 0.567606f;
  unknown3dc[2][2] = 0.62f;
  unknown3dc[2][3] = 0.88f;
  unknown40c[0][2] = 15.67f;
  unknown40c[1][2] = 25.37f;
  unknown40c[2][2] = 10.0f;
  unknown40c[4][2] = 0.47f;
  unknown40c[3][2] = 3.36f;
  unknown45c = 0.0f;
  unknown10c8 = 0.0f;
  unknown10cc = 0.5f;
  unknown10d0 = 0.5f;
  unknown10ff = false;
  unknown1105[1] = false;
  unknown1105[0] = false;
  unknown1104 = false;
  unknownf54 = false;
  unknown03 = false;
  unknown04 = 1.0f;
  unknown10f4 = false;
  m_glassBr = false;
  unknown4d4 = 10000.0f;
  unknown4d8 = 1.0f;
  unknown4dc = 0.0f;
  unknown4e0 = 1.0f;
  unknown4e4 = 0.0f;
  unknown4e8 = 10.0f;
  unknown4ec = 1.0f;
  unknown4f0 = 0.0f;
  unknown4f4 = 0.0f;
  unknown4f8 = 8.0f;
  unknown4fc = 6.0f;
  unknown500 = 2.0f;
  unknown504 = 3.0f;
  unknown508 = 1.0f;
  unknown50c = 0.05f;
  unknown510 = 30.0f;
  unknown10d4 = 400.0f;
  unknown10d8 = -200.0f;
  unknown10dc = 0.0f;
  unknown10f5 = false;
  unknown10f8 = 1.98f;
  memset(unknown514, 0, sizeof(unknown514));
  unknown1100 = 0;
}

void DrPixlPostParm::resetScene() { unknown1105[DrMan::s_nDblStockIdx] = true; }

void DrPixlPostParm::setWeatherFrame(f32 weatherFrame) { m_weatherFrame[DrMan::s_nDblStockIdx] = weatherFrame; }

f32 DrPixlPostParm::getWeatherFrame() const { return m_weatherFrame[DrMan::s_nDblIdx]; }

void DrPixlPostParm::resetWeatherFrame() { m_weatherFrame[DrMan::s_nDblIdx] = 60.0f; }

void DrPixlPostParm::writeParameter(const char *path, const char *name) {}

void DrPixlPostParm::readParameter(const char *path, bool isCreate, const char *name) {}

void DrPixlPostParm::updateParameter(const char *name) {}

void DrPixlPostParm::setOverrideMotBlur(bool overrideMotBlur) { unknown514[DrMan::s_nDblIdx].m_overrideMotBlur = overrideMotBlur; }

void DrPixlPostParm::setMotBlur2(bool motBlur2) { unknown514[DrMan::s_nDblIdx].m_motBlur2 = motBlur2; }

void DrPixlPostParm::setOverrideDOF(bool overrideDOF) { unknown514[DrMan::s_nDblIdx].m_overrideDOF = overrideDOF; }

void DrPixlPostParm::setDOFHlv(bool dofHlv) { unknown514[DrMan::s_nDblIdx].m_dOFHlv = dofHlv; }

void DrPixlPostParm::setDOFDownSec(bool dofDownSec) { unknown514[DrMan::s_nDblIdx].m_dOFDownSec = dofDownSec; }

void DrPixlPostParm::setDOFAutoFocus(bool dofAutoFocus) { unknown514[DrMan::s_nDblIdx].m_dOFAutoFocus = dofAutoFocus; }

void DrPixlPostParm::setDOFAutoFocusDebug(bool dofAutoFocusDebug) { m_DOFAutoFocusDebug = dofAutoFocusDebug; }

void DrPixlPostParm::setDoFPixlRatio(f32 dofPixlRatio) { unknown514[DrMan::s_nDblIdx].m_doFPixlRatio = dofPixlRatio; }

void DrPixlPostParm::setDoFDistance(f32 dofDistance) { unknown514[DrMan::s_nDblIdx].m_doFDistance = dofDistance; }

void DrPixlPostParm::setDoFRange(f32 dofRange) { unknown514[DrMan::s_nDblIdx].m_doFRange = dofRange; }

void DrPixlPostParm::setDoFStrength(f32 dofStrength) { unknown514[DrMan::s_nDblIdx].m_doFStrength = dofStrength; }

void DrPixlPostParm::setDoFLens(f32 dofLens) { unknown514[DrMan::s_nDblIdx].m_doFLens = dofLens; }

void DrPixlPostParm::setDoFBlend(f32 dofBlend) { unknown514[DrMan::s_nDblIdx].m_doFBlend = dofBlend; }

void DrPixlPostParm::setDoFPixlLv(s32 dofPixlLv) { unknown514[DrMan::s_nDblIdx].m_doFPixlLv = dofPixlLv; }

void DrPixlPostParm::setDoFocusNum(s32 dofFocusNum) { unknown514[DrMan::s_nDblIdx].m_doFocusNum = dofFocusNum; }

void DrPixlPostParm::setDoFDofFocusRat(f32 dofFocusRatio) { unknown514[DrMan::s_nDblIdx].m_doFDofFocusRat = dofFocusRatio; }

void DrPixlPostParm::setDofFocusMin(f32 dofFocusMin) { unknown514[DrMan::s_nDblIdx].m_dofFocusMin = dofFocusMin; }

bool DrPixlPostParm::isOverrideDOF() const { return unknown514[DrMan::s_nDblIdx].m_overrideDOF; }

bool DrPixlPostParm::isOverrideColorFilter() const { return unknown514[DrMan::s_nDblIdx].m_overrideColorFilter; }

void DrPixlPostParm::setOverrideColorFilter(bool overrideColorFilter) { unknown514[DrMan::s_nDblIdx].m_overrideColorFilter = overrideColorFilter; }

void DrPixlPostParm::setColorFilterNum(s32 colorFilterNum) { unknown514[DrMan::s_nDblIdx].m_colorFilterNum = colorFilterNum; }

void DrPixlPostParm::setColorFilterFrm(f32 colorFilterFrm) { unknown514[DrMan::s_nDblIdx].m_colorFilterFrm = colorFilterFrm; }

void DrPixlPostParm::setColorFilterTransZ(bool colorFilterTransZ) { this->m_colorFilterTransZ = colorFilterTransZ; }

void DrPixlPostParm::setColorFilterFarNum(s32 colorFilterFarNum) { unknown514[DrMan::s_nDblIdx].m_colorFilterFarNum = colorFilterFarNum; }

bool DrPixlPostParm::getRainDropOn() const { return m_rainDropOn; }

bool DrPixlPostParm::getSSRWithTrans() const { return !DrMan::getIns()->m_autoResetScene; }

bool DrPixlPostParm::getSSROn() const {
  if (DrMan::getIns()->m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 < 0.01f) {
    return false;
  }
  if (DrMan::getIns()->m_drCalcMan->m_drCalcViewWork->unknown9aa && unknown1104) {
    return false;
  }
  return unknown48a != 0;
}

} // namespace ml
