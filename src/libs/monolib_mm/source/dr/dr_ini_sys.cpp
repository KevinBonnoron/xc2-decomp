#include "dr/dr_ini_sys.h"

#include "csvb/csvb_data.h"
#include "dr/dr_calc_gpu_cost.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_rain_drop.h"
#include "dr/dr_res_filter_data.h"
#include "grlib/cglib_texture.h"
#include "ml/file_res_th.h"
#include "ml/scn.h"
#include "ml/scn_obj_model.h"
#include "ml/threadval.h"
#include "ml/work_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace ml {

namespace {

// Inferred role: path buffer of the loaded files; original name unknown.
char unknown015[0x200];

// Inferred helper: reloads the volume textures; original name unknown.
inline void unknown001(DrIniSys *self) {
  for (int i = 0; i < 5; i++) {
    char name[128];
    snprintf(name, sizeof(name), "%s%d", VOLUME_FILE, i);
    self->loadTextureImpl(7 + i, name);
  }
}

// Inferred helper: takes the file from the scene entry resources, or loads it; original name unknown.
// Evidence: the same block follows the path formatting in readTextureMapFile, loadFilterLutTexture, loadGlassBreakage,
// loadCameraLight and loadMirrorBallModel.
inline FileResTh *unknown003(const DrIniSys *self, const char *path) {
  Scn *scn = Scn::get();
  if (scn != nullptr) {
    FileResTh *res = scn->allocEntryRes(path);
    if (res != nullptr) {
      return res;
    }
  }
  FileResTh *res = new (WorkUtil::getWorkMem()) FileResTh();
  res->loadBlock(self->m_drMan->unknown1c, path, 0x1000, 0);
  return res;
}

// Inferred helper: replaces the texture of a slot with a file; original name unknown. The name is taken by reference: the game reads it after the release.
inline void unknown065(DrIniSys *self, int index, const char *const &name) {
  if (self->unknown08[index] != nullptr) {
    self->unknown08[index]->Release();
    self->unknown08[index] = nullptr;
  }
  self->unknown08[index] = self->readTextureMapFile(name);
  self->setDefTexture(index, self->unknown08[index]->m_glassBreakage, self->unknown08[index]->unknownd0);
}

// Indices of the keys of the game table DrIniSys::s_pAttrTbl. Each name is ATTR_ plus the key string upper-cased (`toneMax` gives ATTR_TONEMAX).
enum {
  ATTR_TONEMAP,
  ATTR_SSAO,
  ATTR_BLOOM,
  ATTR_ANTIALIASING,
  ATTR_TMAA,
  ATTR_COLREDUCTION,
  ATTR_GODRAY,
  ATTR_DOF,
  ATTR_LENSFLARE,
  ATTR_LUT,
  ATTR_LUTTEX1,
  ATTR_LUTTEX2,
  ATTR_LUTNUM,
  ATTR_CUBE,
  ATTR_TONEMAX,
  ATTR_TONEMIN,
  ATTR_TONESCALE,
  ATTR_TONEHISTOGRAMLOW,
  ATTR_TONEHISTOGRAMHIGH,
  ATTR_TONEUPSPEED,
  ATTR_TONEDOWNSPEED,
  ATTR_TONEBLMMAX,
  ATTR_TONEBLMMIN,
  ATTR_TONEBLMMUL,
  ATTR_GODRAY_INIVAL,
  ATTR_GODRAY_DECAY,
  ATTR_GODRAY_SCALE,
  ATTR_BLM_BORDER_SUB,
  ATTR_BLM_BORDER_MUL,
  ATTR_BLM_BORDER_SUB2,
  ATTR_BLM_BORDER_MUL2,
  ATTR_BLM_BORDER_MAX,
  ATTR_BLM_STR1,
  ATTR_BLM_STR2,
  ATTR_BLM_STR3,
  ATTR_BLM_GAUSS1,
  ATTR_BLM_GAUSS2,
  ATTR_BLM_GAUSS3,
  ATTR_BLM_DEVIATION1,
  ATTR_BLM_DEVIATION2,
  ATTR_BLM_DEVIATION3,
  ATTR_BLM_DEVIATION4,
  ATTR_BLM_DEVIATION5,
  ATTR_BLM_WEIGHT1,
  ATTR_BLM_WEIGHT2,
  ATTR_BLM_WEIGHT3,
  ATTR_BLM_WEIGHT4,
  ATTR_BLM_WEIGHT5,
  ATTR_BLM_SATURATION1,
  ATTR_BLM_SATURATION2,
  ATTR_BLM_SATURATION3,
  ATTR_BLM_SATURATION4,
  ATTR_BLM_SATURATION5,
  ATTR_BLM_EMISSIVE_STR,
  ATTR_BLM_TONE_SCALE,
  ATTR_BLM_EMISSIVE_MAX,
  ATTR_BLM_EMISSIVE_MIN,
  ATTR_LENS_MAX,
  ATTR_LENS_ROT,
  ATTR_LENS_SUB,
  ATTR_LENS_MUL,
  ATTR_LENS_WEIGHT,
  ATTR_LENS_DECAY,
  ATTR_LENS_STR,
  ATTR_LENS_PAMAX,
  ATTR_LENS_UVDECAY,
  ATTR_AA_SHARPNESS,
  ATTR_AA_RANGE,
  ATTR_AA_THRESHOLD,
  ATTR_AA_THRESHOLDMIN,
  ATTR_RED_SCLX,
  ATTR_RED_SCLY,
  ATTR_RED_HDSCLX,
  ATTR_RED_HDSCLY,
  ATTR_RED_AUTO,
  ATTR_RED_ATMAXX,
  ATTR_RED_ATMAXY,
  ATTR_RED_ATMINX,
  ATTR_RED_ATMINY,
  ATTR_RED_ATRATE,
  ATTR_AO_BLURSCALE,
  ATTR_BLUR,
  ATTR_BLURSTR,
  ATTR_BLURALPHA,
  ATTR_BLURSUB,
  ATTR_BLURBLURRANGE,
  ATTR_SHADOWSTR,
  ATTR_SHADOWHALF,
  ATTR_SHADOWCOLOR,
  ATTR_SIMSHWSTR,
  ATTR_SIMSHWIN,
  ATTR_SIMSHWMIN,
  ATTR_SRGBMODE,
  ATTR_GAMMA,
  ATTR_AO_AV_CENTERWEIGHT,
  ATTR_AO_AV_MAXDISTANCE,
  ATTR_AO_AV_MAXRADIUS,
  ATTR_AO_AV_FADEOUTSTART,
  ATTR_AO_AV_FADEOUTDISTANCE,
  ATTR_AO_AV_BLURFALLOFF,
  ATTR_AO_AV_BLURSCALE,
  ATTR_AO_AV_SHWSTR,
  ATTR_CAM_FAR,
  ATTR_CAM_NEAR,
  ATTR_AVMP01,
  ATTR_AVMP02,
  ATTR_AVMP03,
  ATTR_AVMP04,
  ATTR_AVMP05,
  ATTR_AVMP06,
  ATTR_AVMP07,
  ATTR_AVMP08,
  ATTR_AVMP09,
  ATTR_AVMP10,
  ATTR_AVMP11,
  ATTR_AVMP12,
  ATTR_AVMP13,
  ATTR_AVMP14,
  ATTR_AVMP15,
  ATTR_AVMP16,
  ATTR_CLOUD_H_MIN,
  ATTR_CLOUD_H_MAX,
  ATTR_CLOUD_COLOR,
  ATTR_TOONDIRTYPE,
  ATTR_TOONDIRBACKBRIGHT,
  ATTR_TOONDIRELEVATION,
  ATTR_TOONDIRINOUTMIN,
  ATTR_TOONDIRPNTSPTRATIO,
  ATTR_TOONDIRLIGHTSCALEON,
  ATTR_TOONDIRLIGHTSCALEVAL,
  ATTR_TOONIBLSCALEVAL,
  ATTR_TOONSHADOWALPHA,
  ATTR_TOONCHARSHADOWALPHA,
  ATTR_TOONCHARSHADOWMIN,
  ATTR_TOONOUTLINEWIDTH,
  ATTR_TOONOUTLINEMAXWIDTHPIXELCOVERAGE,
  ATTR_TOONOUTLINEDISPOFFPIXELCOVERAGE,
  ATTR_TOONRIMDIRANGLEX,
  ATTR_TOONRIMDIRANGLEY,
  ATTR_RIM_COLOR,
  ATTR_RIM_INTENSITY,
  ATTR_IBLDIRECTLIGHTINTENSITY,
  ATTR_IBLSKYINTENSITY,
  ATTR_IBLBLENDBETWEENFRAME,
  ATTR_SKYTONEDIRLIGHTINTENSITY,
  ATTR_SKYTONEAMBIENTINTENSITY,
  ATTR_TSSAO,
  ATTR_TSSAORADIUS,
  ATTR_TSSAOINTENSITYMUL,
  ATTR_TSSAOINTENSITYPOW,
  ATTR_TSSAOOUTPUTAO,
  ATTR_TSSAOPOSTBLURSHARPNESS,
  ATTR_TSSAOLUMINANCECORRECTION,
  ATTR_TSSAOWEAKENRATIO,
  ATTR_SSR,
  ATTR_SSRINTENSITY,
  ATTR_SSRGROUNDNESS,
  ATTR_SSRFADESEC,
  ATTR_SHADOWCLOUD,
  ATTR_SHADOWCLOUDSTR,
  ATTR_SHADOWCLOUDSIZE,
  ATTR_SHADOWCLOUDSCROLLDIR,
  ATTR_SHADOWCLOUDSCROLLSPEED,
  ATTR_SHADOWRAYTRACEPITCH,
  ATTR_SHADOWRAYTRACEDISTANCE,
  ATTR_TMAASHARPNESS,
  ATTR_TMAABLENDDEFAULT,
  ATTR_TMAABLENDPBR,
  ATTR_TMAABLENDMPF,
  ATTR_TMAABLENDTOON,
  ATTR_TMAASHARPNESS_0,
  ATTR_TMAASHARPNESS_1,
  ATTR_TMAASHARPNESS_2,
  ATTR_TMAASHARPNESS_3,
  ATTR_TMAASHARPNESS_4,
  ATTR_TMAASHARPNESS_5,
  ATTR_TMAASHARPNESS_HND_0,
  ATTR_TMAASHARPNESS_HND_1,
  ATTR_TMAASHARPNESS_HND_2,
  ATTR_TMAASHARPNESS_HND_3,
  ATTR_TMAASHARPNESS_HND_4,
  ATTR_TMAASHARPNESS_HND_5,
  ATTR_TMAANEWUPSCALE,
  ATTR_AOSKIP,
  ATTR_GPUCOUNT,
  ATTR_SHWCHARPARM,
  ATTR_SHWHALFLAMPARM,
  ATTR_WETMAXSHINESS,
  ATTR_WETDARKNESS,
  ATTR_WETSHINESSSCALE,
  ATTR_WETTOINSIDEFRAME,
  ATTR_WETTOOUTSIDEFRAME,
  ATTR_TRANSREDUCTION,
  ATTR_TRANS_RED_SCLX,
  ATTR_TRANS_RED_SCLY,
  ATTR_BLUR2,
  ATTR_BLUR2STR,
  ATTR_BLUR2SUB,
  ATTR_BLUR2OBJSCALE,
  ATTR_BLUR2CAMERASCALE,
  ATTR_BLUR2BLURRANGE,
  ATTR_BLUR2PIXELRANGE,
  ATTR_BLUR2HLV,
  ATTR_LEAFSPECCOLMINSHINESS,
  ATTR_LEAFSPECCOLMAXSHINESS,
  ATTR_LEAFSPECCOLRATIO,
};

} // namespace

DrIniSys::DrIniSys(DrMan *drMan)
    : m_drMan(drMan), unknown878(nullptr), m_scnObjModel(nullptr), m_updateMirrorBallPos(true), unknown890(nullptr), unknown898(nullptr), unknown8a0(nullptr), m_IBLEnvTexturePath(DUMMY_CUBEMAP_FILE),
      unknown1b88(nullptr) {
  memset(unknown08, 0, sizeof(unknown08));
  m_IBLEnvTexturePath.format("%sshader/%s.witex", "/monolib/", DUMMY_CUBEMAP_FILE);
}

DrIniSys::~DrIniSys() { dataWorkClear(); }

void DrIniSys::dataWorkClear() {
  for (int i = 0; i < 18; i++) {
    if (unknown08[i] != nullptr) {
      unknown98[i].release();
      if (unknown08[i] != nullptr) {
        unknown08[i]->Release();
        unknown08[i] = nullptr;
      }
    }
  }
  if (unknown878 != nullptr) {
    unknown878->Release();
    unknown878 = nullptr;
  }
  if (unknown890 != nullptr) {
    unknown890->Release();
    unknown890 = nullptr;
  }
  if (unknown898 != nullptr) {
    unknown898->Release();
    unknown898 = nullptr;
  }
  if (unknown8a0 != nullptr) {
    unknown8a0->Release();
    unknown8a0 = nullptr;
  }
  if (unknown1b88 != nullptr) {
    delete unknown1b88;
    unknown1b88 = nullptr;
  }
}

bool DrIniSys::chkOnOff(const char *value) { return strcmp("on", value) == 0; }

f32 DrIniSys::getFloatWork(const char *value) { return atof(value); }

void DrIniSys::getdrColor3Work(mm::Col3 &color, const char *value) {
  f32 rgb[3] = {0.5f, 0.5f, 0.5f};
  int length = 0;
  int count = 0;
  for (int i = 0; i < 0x400; i++) {
    char c = value[i];
    if (c == ',') {
      unknown015[length] = '\0';
      rgb[count] = getFloatWork(unknown015);
      count++;
      if (count >= 3) {
        break;
      }
      length = 0;
    } else if (c == '\0') {
      break;
    } else {
      unknown015[length++] = c;
    }
  }
  if (length > 1 && count < 3) {
    unknown015[length] = '\0';
    rgb[count] = getFloatWork(unknown015);
  }
  color.r = rgb[0];
  color.g = rgb[1];
  color.b = rgb[2];
}

int DrIniSys::getToonDirType(const char *value) {
  const char *types[] = {"Sun", "Camera"};
  for (const char **type = types; type != types + 2; type++) {
    if (strcmp(*type, value) == 0) {
      return type - types;
    }
  }
  return 0;
}

FileResTh *DrIniSys::readTextureMapFile(const char *name) {
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/%s.witex", name);
  return unknown003(this, unknown015);
}

int DrIniSys::getIntWork(const char *value) { return atoi(value); }

void DrIniSys::setDefTexture(int index, void *data, int size) { grlib::CGLibTexture::createTextureImagePtrs(unknown98[index], data, size, false, nullptr, true); }

void DrIniSys::loadRainDropTexture() {
  loadTextureImpl(13, RAIN_DROP_FILE);
  loadTextureImpl(14, RAIN_DROP_DEPTH_FILE);
  DrPixlPostObjRainDrop *rainDrop = m_drMan->m_drPixlMan->unknown10[0].m_drPixlPostMan->m_drPixlPostObjRainDrop;
  if (rainDrop != nullptr) {
    rainDrop->requestUseLoadedDepth();
  }
}

void DrIniSys::loadToonGradTexture() {
  const char *names[] = {TOON_GRAD_FILE, TOON_GRAD_NIGHT_FILE};
  for (int i = 0; i < 2; i++) {
    loadTextureImpl(4 + i, names[i]);
  }
}

void DrIniSys::loadToonRimTexture() {
  if (unknown08[6] != nullptr) {
    unknown08[6]->Release();
    unknown08[6] = nullptr;
  }
  unknown08[6] = readTextureMapFile(TOON_RIM_FILE);
  setDefTexture(6, unknown08[6]->m_glassBreakage, unknown08[6]->unknownd0);
}

void DrIniSys::loadVolumeTexture() { unknown001(this); }

void DrIniSys::loadIBLEnvTexture() {
  Scn *scn = Scn::get();
  if (scn != nullptr && scn->allocEntryRes(m_IBLEnvTexturePath.c_str()) != nullptr) {
    return;
  }
  FileResTh *res = new (WorkUtil::getWorkMem()) FileResTh();
  if (res->loadBlock(m_drMan->unknown1c, m_IBLEnvTexturePath.c_str(), 0x1000, 0)) {
    if (unknown08[12] != nullptr) {
      unknown08[12]->Release();
      unknown08[12] = nullptr;
    }
    unknown08[12] = res;
    setCubeTexture(12, res->m_glassBreakage, res->unknownd0);
  }
}

void DrIniSys::loadWetnessCSVBFile() {
  if (unknown1b88 == nullptr) {
    unknown1b88 = new (m_drMan->unknown1c) csvb::CCsvbData();
  }
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/%s.bin", WETNESS_CSVB_FILE);
  unknown1b88->Load(m_drMan->unknown1c, unknown015);
}

void DrIniSys::loadFilterLutTexture() {
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/filterlut.wiltp");
  FileResTh *res = unknown003(this, unknown015);
  if (unknown8a0 != nullptr) {
    unknown8a0->Release();
    unknown8a0 = nullptr;
  }
  unknown8a0 = res;
  m_drMan->m_drResFilterData->setFilterData(res->m_glassBreakage);
}

void DrIniSys::loadGlassBreakage() {
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/%s", GLASS_BREAKAGE);
  unknown898 = unknown003(this, unknown015);
}

void DrIniSys::loadCameraLight() {
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/%s.wilgt", CAM_LGT_FILE);
  unknown890 = unknown003(this, unknown015);
}

void DrIniSys::loadTextureImpl(u32 index, const char *name) {
  if (unknown08[index] != nullptr) {
    unknown08[index]->Release();
    unknown08[index] = nullptr;
  }
  unknown08[index] = readTextureMapFile(name);
  setDefTexture(index, unknown08[index]->m_glassBreakage, unknown08[index]->unknownd0);
}

void DrIniSys::loadFlagWaveTexture() {
  loadTextureImpl(16, FLAG_WAVE0_FILE);
  loadTextureImpl(17, FLAG_WAVE1_FILE);
}

void DrIniSys::setIBLEnvTexturePath(const char *path) { m_IBLEnvTexturePath = path; }

void DrIniSys::reloadToonGradTexture() { loadToonGradTexture(); }

void DrIniSys::reloadToonRimTexture() {
  if (unknown08[6] != nullptr) {
    unknown08[6]->Release();
    unknown08[6] = nullptr;
  }
  unknown08[6] = readTextureMapFile(TOON_RIM_FILE);
  setDefTexture(6, unknown08[6]->m_glassBreakage, unknown08[6]->unknownd0);
}

void DrIniSys::reloadVolumeTexture() { unknown001(this); }

void DrIniSys::reloadIBLEnvTexture() { loadIBLEnvTexture(); }

bool DrIniSys::getDispMirrorBall() const {
  if (m_scnObjModel == nullptr) {
    return false;
  }
  return m_scnObjModel->isDisp();
}

void DrIniSys::setDispMirrorBall(bool isDisp) {
  if (isDisp && m_scnObjModel == nullptr) {
    loadMirrorBallModel();
  }
  if (m_scnObjModel != nullptr) {
    m_scnObjModel->setDisp(isDisp);
  }
}

void DrIniSys::loadMirrorBallModel() {
  snprintf(unknown015, sizeof(unknown015), "/monolib/shader/%s.wimdo", MIRROR_BALL_MDL_FILE);
  FileResTh *res = unknown003(this, unknown015);
  if (res == nullptr) {
    return;
  }
  if (m_scnObjModel != nullptr) {
    m_scnObjModel->setDelete();
  }
  if (unknown878 != nullptr) {
    unknown878->Release();
    unknown878 = nullptr;
  }
  unknown878 = res;
  m_scnObjModel = Scn::get()->createMdl(res->m_glassBreakage, unknown015, 0);
}

bool DrIniSys::getUpdateMirrorBallPos() const { return m_updateMirrorBallPos; }

void DrIniSys::setUpdateMirrorBallPos(bool isUpdate) { m_updateMirrorBallPos = isUpdate; }

void DrIniSys::dispMirrorBallPerformanceMDL(WinProc *proc) {
  if (m_scnObjModel != nullptr) {
    m_scnObjModel->dispDebugWindow(true, m_scnObjModel->getName(), proc);
  }
}

void DrIniSys::setMirrorBallPosition(const mm::Vec3 &position) {
  if (m_scnObjModel != nullptr && m_updateMirrorBallPos) {
    m_scnObjModel->setPos(position);
  }
}

void DrIniSys::setStrWork(char *dst, const char *src) {
  while (*src != '\0') {
    *dst++ = *src++;
  }
  *dst = '\0';
}

FileResTh *DrIniSys::readWorkFile(const char *name) {
  snprintf(unknown015, sizeof(unknown015), "monolib/shader/%s.wilut", name);
  FileResTh *res = new (WorkUtil::getWorkMem()) FileResTh();
  res->loadBlock(m_drMan->unknown1c, unknown015, 0x1000, 0);
  return res;
}

void DrIniSys::setLutTexture(int index, void *data, int size) { grlib::CGLibTexture::createTextureImagePtrs(unknown98[index], data, size, false, nullptr, true); }

void DrIniSys::setCubeTexture(int index, void *data, int size) { grlib::CGLibTexture::createTextureImagePtrs(unknown98[index], data, size, false, nullptr, true); }

void DrIniSys::reloadMirrorBallModel() { loadMirrorBallModel(); }

void DrIniSys::reloadRainDropTexture() { loadRainDropTexture(); }

void DrIniSys::reloadFlagWaveTexture() { loadFlagWaveTexture(); }

void DrIniSys::getWetnessSetting(u16 index, WetSetting &setting) const {
  if (unknown1b88->GetRowCount() == 0) {
    setting.unknown00 = false;
    setting.unknown04 = 0;
    setting.unknown08 = 0;
    setting.unknown0c = m_drPixlPostParm.unknown109c;
  } else {
    if (index != 0 && index >= unknown1b88->GetRowCount()) {
      index = 0;
    }
    setting.unknown00 = unknown1b88->GetInt(index, 0) == 1;
    setting.unknown04 = unknown1b88->GetInt(index, 1);
    setting.unknown08 = unknown1b88->GetInt(index, 2);
    setting.unknown0c = unknown1b88->GetColumCount(index) >= 4 ? unknown1b88->GetFloat(index, 3) : m_drPixlPostParm.unknown109c;
  }
}

DrIniSys::unknown004 *DrIniSys::getGlassBreakage() const { return static_cast<unknown004 *>(unknown898->m_glassBreakage); }

void DrIniSys::setupIni() {
  dataWorkClear();
  for (int i = 0; i < 16; i++) {
    unknown8a8[i] = mm::Col3(0.5f, 0.5f, 0.5f);
  }
  FileResTh *res = nullptr;
  Scn *scn = Scn::get();
  if (scn != nullptr) {
    res = scn->allocEntryRes(SYSTEM_INI_FILE);
  }
  if (res == nullptr) {
    res = new (WorkUtil::getWorkMem()) FileResTh();
    res->loadBlock(m_drMan->unknown1c, SYSTEM_INI_FILE, 0, 0);
  }
  DrPixlPostParm &parm = m_drPixlPostParm;
  // The block ends the line buffer before the texture loads, whose name buffer takes its stack slot.
  {
    f32 camFar = -1.0f;
    f32 camNear = -1.0f;
    char line[0x800];
    int length = 0;
    const char *data = static_cast<const char *>(res->m_glassBreakage);
    for (int pos = 0; pos < res->unknownd0; pos++) {
      char c = data[pos];
      if (c != '\n' && c != '\r') {
        line[length++] = c;
      } else {
        if (length == 0) {
          continue;
        }
        int count = 0;
        for (int j = 0; j < length; j++) {
          if (line[j] != '\t' && line[j] != ' ') {
            line[count++] = line[j];
          }
        }
        line[count] = '\0';
        length = 0;
        int equal = -1;
        for (int j = 0; j < count; j++) {
          if (line[j] == '=') {
            equal = j;
            break;
          }
        }
        if (equal == -1) {
          continue;
        }
        line[equal] = '\0';
        for (int i = 0; i < 206; i++) {
          if (strcmp(s_pAttrTbl[i], line) == 0) {
            switch (i) {
            case ATTR_TONEMAP:
              parm.m_toneMapOn = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_SSAO:
              parm.m_sSAO = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_BLOOM:
              parm.m_bloomOn = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_ANTIALIASING:
              parm.m_AAOn = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_TMAA:
              parm.m_TMAAOn = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_COLREDUCTION:
              parm.m_reduction = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_GODRAY:
              parm.m_godRay = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_LENSFLARE:
              parm.m_lensFlare = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_LUT:
              parm.m_colTblOn = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_TONEMAX:
              parm.m_toneMax = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEMIN:
              parm.m_toneMin = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONESCALE:
              parm.m_toneRatio = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEHISTOGRAMLOW:
              parm.unknown28 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEHISTOGRAMHIGH:
              parm.unknown2c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEUPSPEED:
              parm.unknown34 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEDOWNSPEED:
              parm.unknown38 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEBLMMAX:
              parm.m_toneBlmMax = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEBLMMIN:
              parm.m_toneBlmMin = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TONEBLMMUL:
              parm.m_toneBlmRatio = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_GODRAY_INIVAL:
              parm.m_godRayWeight = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_GODRAY_DECAY:
              parm.m_godRayDecay = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_GODRAY_SCALE:
              parm.m_godRayStrength = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_BORDER_SUB:
              parm.m_borderBlmSub = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_BORDER_MUL:
              parm.m_borderBlmMul = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_BORDER_SUB2:
              parm.m_borderBlmSecSub = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_BORDER_MUL2:
              parm.m_borderBlmSecMul = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_BORDER_MAX:
              parm.m_borderBlmMax = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_STR1:
            case ATTR_BLM_STR2:
            case ATTR_BLM_STR3:
              parm.m_blmStr[0][i - ATTR_BLM_STR1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_GAUSS1:
            case ATTR_BLM_GAUSS2:
            case ATTR_BLM_GAUSS3:
              parm.m_blmStr[1][i - ATTR_BLM_GAUSS1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_DEVIATION1:
            case ATTR_BLM_DEVIATION2:
            case ATTR_BLM_DEVIATION3:
            case ATTR_BLM_DEVIATION4:
            case ATTR_BLM_DEVIATION5:
              parm.m_blmStr[2][i - ATTR_BLM_DEVIATION1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_WEIGHT1:
            case ATTR_BLM_WEIGHT2:
            case ATTR_BLM_WEIGHT3:
            case ATTR_BLM_WEIGHT4:
            case ATTR_BLM_WEIGHT5:
              parm.m_blmWeight[0][i - ATTR_BLM_WEIGHT1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_SATURATION1:
            case ATTR_BLM_SATURATION2:
            case ATTR_BLM_SATURATION3:
            case ATTR_BLM_SATURATION4:
            case ATTR_BLM_SATURATION5:
              parm.m_blmWeight[1][i - ATTR_BLM_SATURATION1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_EMISSIVE_STR:
              parm.unknownc0[0] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_TONE_SCALE:
              parm.unknownf5c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_EMISSIVE_MAX:
              parm.unknownf64 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLM_EMISSIVE_MIN:
              parm.unknownf60 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_MAX:
              parm.m_blmLensMax = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_ROT:
              parm.m_blmLensRot = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_SUB:
              parm.m_blmLensSub = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_MUL:
              parm.m_blmLensMul = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_WEIGHT:
              parm.m_blmLensWeight = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_DECAY:
              parm.m_blmLensDecay = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_STR:
              parm.m_blmLensStrength = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_PAMAX:
              parm.m_blmLensParmMax = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LENS_UVDECAY:
              parm.m_blmLensUVDecay = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AA_SHARPNESS:
              parm.m_aAEdgeSharpness = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AA_RANGE:
              parm.m_aAEdgeRanges = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AA_THRESHOLD:
              parm.m_aAEdgeThreshold = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AA_THRESHOLDMIN:
              parm.m_aAEdgeThresholdMin = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_SCLX:
              parm.m_reductionScX = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_SCLY:
              parm.m_reductionScY = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_HDSCLX:
              parm.unknownfcc = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_HDSCLY:
              parm.unknownfd0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_AUTO:
              m_drMan->m_drCalcGpuCost->m_autoReduction = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_RED_ATMAXX:
              m_drMan->m_drCalcGpuCost->unknown10 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_ATMAXY:
              m_drMan->m_drCalcGpuCost->unknown14 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_ATMINX:
              m_drMan->m_drCalcGpuCost->unknown18 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_ATMINY:
              m_drMan->m_drCalcGpuCost->unknown1c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RED_ATRATE:
              m_drMan->m_drCalcGpuCost->unknown04 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_BLURSCALE:
            case ATTR_AO_AV_BLURSCALE:
              parm.m_sSAOBlurStr = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR:
              parm.unknown1ca = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_BLURSTR:
              parm.unknown1e0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLURALPHA:
              parm.unknown1e4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLURSUB:
              parm.unknown1e8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLURBLURRANGE:
              parm.unknown1ec = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWSTR:
              parm.m_shadowStr = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWHALF:
              parm.unknown103c = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_SHADOWCOLOR:
              getdrColor3Work(parm.unknown1030, &line[equal + 1]);
              break;
            case ATTR_SIMSHWSTR:
              parm.unknown474 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SIMSHWIN:
              parm.unknown478 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SIMSHWMIN:
              parm.unknown47c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SRGBMODE:
              DrMan::s_bSRGBMode = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_AO_AV_CENTERWEIGHT:
              parm.unknown1a4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_MAXDISTANCE:
              parm.unknown1a8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_MAXRADIUS:
              parm.unknown1ac = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_FADEOUTSTART:
              parm.unknown1b4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_FADEOUTDISTANCE:
              parm.unknown1b0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_BLURFALLOFF:
              parm.unknown1c4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AO_AV_SHWSTR:
              parm.unknown198 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_CAM_FAR:
              camFar = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_CAM_NEAR:
              camNear = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_AVMP01:
            case ATTR_AVMP02:
            case ATTR_AVMP03:
            case ATTR_AVMP04:
            case ATTR_AVMP05:
            case ATTR_AVMP06:
            case ATTR_AVMP07:
            case ATTR_AVMP08:
            case ATTR_AVMP09:
            case ATTR_AVMP10:
            case ATTR_AVMP11:
            case ATTR_AVMP12:
            case ATTR_AVMP13:
            case ATTR_AVMP14:
            case ATTR_AVMP15:
            case ATTR_AVMP16:
              getdrColor3Work(unknown8a8[i - ATTR_AVMP01], &line[equal + 1]);
              break;
            case ATTR_CLOUD_H_MIN:
              parm.unknown4a0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_CLOUD_H_MAX:
              parm.unknown4a4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_CLOUD_COLOR:
              getdrColor3Work(parm.unknown4b0, &line[equal + 1]);
              break;
            case ATTR_TOONDIRTYPE:
              parm.unknown2dc = getToonDirType(&line[equal + 1]);
              break;
            case ATTR_TOONDIRBACKBRIGHT:
              parm.unknown2e0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONDIRELEVATION:
              parm.unknown2ec = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONDIRINOUTMIN:
              parm.unknown2e8 = getFloatWork(&line[equal + 1]);
              parm.unknown2e4 = mm::clamp(parm.unknown2e4, parm.unknown2e8, 1.0f);
              break;
            case ATTR_TOONDIRPNTSPTRATIO:
              parm.unknown2f4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONDIRLIGHTSCALEON:
              m_drMan->setToonDirLightScale(chkOnOff(&line[equal + 1]));
              break;
            case ATTR_TOONDIRLIGHTSCALEVAL:
              parm.unknown2a0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONIBLSCALEVAL:
              parm.unknown2a4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONSHADOWALPHA:
              parm.unknown2a8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONCHARSHADOWALPHA:
              parm.unknown2ac = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONCHARSHADOWMIN:
              parm.unknown2b0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONOUTLINEWIDTH:
              parm.unknown2c4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONOUTLINEMAXWIDTHPIXELCOVERAGE:
              parm.unknown2cc = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONOUTLINEDISPOFFPIXELCOVERAGE:
              parm.unknown2d0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONRIMDIRANGLEX:
              parm.unknown2b8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TOONRIMDIRANGLEY:
              parm.unknown2bc = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_RIM_COLOR:
              getdrColor3Work(parm.unknown4c0, &line[equal + 1]);
              break;
            case ATTR_RIM_INTENSITY:
              parm.unknown4cc = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_IBLDIRECTLIGHTINTENSITY:
              parm.unknown25c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_IBLSKYINTENSITY:
              parm.unknown260 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_IBLBLENDBETWEENFRAME:
              parm.unknown264 = getIntWork(&line[equal + 1]);
              break;
            case ATTR_SKYTONEDIRLIGHTINTENSITY:
              parm.unknown468 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SKYTONEAMBIENTINTENSITY:
              parm.unknown46c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAO:
              parm.unknown174 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_TSSAORADIUS:
              parm.unknown178 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOINTENSITYMUL:
              parm.unknown17c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOINTENSITYPOW:
              parm.unknown180 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOOUTPUTAO:
              parm.unknown184 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOPOSTBLURSHARPNESS:
              parm.unknown188 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOLUMINANCECORRECTION:
              parm.unknown18c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TSSAOWEAKENRATIO:
              parm.unknown190 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SSR:
              parm.unknown48a = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_SSRINTENSITY:
              parm.unknownf7c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SSRGROUNDNESS:
              parm.unknownf80 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SSRFADESEC:
              parm.unknownf8c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWCLOUD:
              parm.unknown3a5 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_SHADOWCLOUDSTR:
              parm.unknown3a8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWCLOUDSIZE:
              parm.unknown3ac = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWCLOUDSCROLLDIR:
              parm.unknown3b0 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWCLOUDSCROLLSPEED:
              parm.unknown3b4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWRAYTRACEPITCH:
              parm.unknown1018 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHADOWRAYTRACEDISTANCE:
              parm.unknown1010 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAASHARPNESS: {
              f32 value = getFloatWork(&line[equal + 1]);
              for (int j = 0; j < 6; j++) {
                parm.unknown114[j] = value;
              }
              break;
            }
            case ATTR_TMAABLENDDEFAULT:
              parm.unknown15c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAABLENDPBR:
              parm.unknown160[0] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAABLENDMPF:
              parm.unknown160[1] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAABLENDTOON:
              parm.unknown160[2] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAASHARPNESS_0:
            case ATTR_TMAASHARPNESS_1:
            case ATTR_TMAASHARPNESS_2:
            case ATTR_TMAASHARPNESS_3:
            case ATTR_TMAASHARPNESS_4:
            case ATTR_TMAASHARPNESS_5:
              parm.unknown114[i - ATTR_TMAASHARPNESS_0] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAASHARPNESS_HND_0:
            case ATTR_TMAASHARPNESS_HND_1:
            case ATTR_TMAASHARPNESS_HND_2:
            case ATTR_TMAASHARPNESS_HND_3:
            case ATTR_TMAASHARPNESS_HND_4:
            case ATTR_TMAASHARPNESS_HND_5:
              parm.unknown12c[i - ATTR_TMAASHARPNESS_HND_0] = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TMAANEWUPSCALE:
              parm.unknown10f5 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_AOSKIP:
              m_drMan->unknown1d77 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_GPUCOUNT:
              m_drMan->unknown1cf8 = getIntWork(&line[equal + 1]);
              break;
            case ATTR_SHWCHARPARM:
              parm.unknown1040 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_SHWHALFLAMPARM:
              parm.unknown1044 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_WETMAXSHINESS:
              parm.unknown1094 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_WETDARKNESS:
              parm.unknown1098 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_WETSHINESSSCALE:
              parm.unknown109c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_WETTOINSIDEFRAME:
              parm.unknown10b8 = getIntWork(&line[equal + 1]);
              break;
            case ATTR_WETTOOUTSIDEFRAME:
              parm.unknown10bc = getIntWork(&line[equal + 1]);
              break;
            case ATTR_TRANSREDUCTION:
              parm.unknownfb4 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_TRANS_RED_SCLX:
              parm.unknownfd4 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_TRANS_RED_SCLY:
              parm.unknownfd8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2:
              parm.m_motBlur2 = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_BLUR2STR:
              parm.unknown200 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2SUB:
              parm.unknown204 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2OBJSCALE:
              parm.unknown20c = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2CAMERASCALE:
              parm.unknown210 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2BLURRANGE:
              parm.unknown208 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2PIXELRANGE:
              parm.unknown214 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_BLUR2HLV:
              parm.unknown1fd = chkOnOff(&line[equal + 1]);
              break;
            case ATTR_LEAFSPECCOLMINSHINESS:
              parm.unknown10c8 = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LEAFSPECCOLMAXSHINESS:
              parm.unknown10cc = getFloatWork(&line[equal + 1]);
              break;
            case ATTR_LEAFSPECCOLRATIO:
              parm.unknown10d0 = getFloatWork(&line[equal + 1]);
              break;
            }
            break;
          }
        }
      }
    }
    if (camNear != -1.0f && camFar != -1.0f) {
      ScnObjCam *cam = m_drMan->unknown68->getCam(0);
      cam->unknown70.m_back->unknown1f4 = camNear;
      cam->unknown70.m_back->unknown1f8 = camFar;
      cam->updateFovNearFar();
    }
  }
  res->Release();
  *m_drMan->unknown120[0] = parm;
  unknown065(this, 0, DITHER_FILE01);
  unknown065(this, 1, DITHER_FILE02);
  unknown065(this, 2, DITHER_FILE03);
  unknown065(this, 3, AMBBRDF_FILE);
  loadRainDropTexture();
  loadToonGradTexture();
  loadToonRimTexture();
  loadVolumeTexture();
  loadIBLEnvTexture();
  loadWetnessCSVBFile();
  loadFilterLutTexture();
  loadGlassBreakage();
  loadCameraLight();
  loadTextureImpl(15, ORIENTATION_FILE);
  loadFlagWaveTexture();
}

} // namespace ml
