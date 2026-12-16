#include "dr/dr_pixl_post_parm.h"

#include <math.h>

#include "dr/dr_calc_gpu_cost.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"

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
    width += -width & 7;
    height += -height & 7;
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
      bufferWidth += -bufferWidth & 7;
      bufferHeight += -bufferHeight & 7;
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
  // The game forms `this + layer * 4` once and reads the five values with immediate offsets (0x40c, 0x418, 0x424, 0x430, 0x43c; 0x710085cc7c). The five
  // arrays of three are the rows 12 to 26 of unknown3dc (the one array that DrEnvColiParameter::calcParams blends); `unknown3dc[12 + layer]` adds the
  // constant to the index for each value (17 instructions), a shared row pointer keeps the single `add` (12).
  const f32 *layerValues = &unknown3dc[layer];
  info.unknown00 = layerValues[12];
  info.unknown04 = layerValues[15];
  info.unknown08 = layerValues[18];
  info.unknown0c = layerValues[24];
  info.unknown10 = layerValues[21];
}

void DrPixlPostParm::OnCloseAttriMenu() { unknown10fc = true; }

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
