#pragma once
#include "mm_math/mm_col3.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "types.h"
#include <stddef.h>

namespace ml {

class DrCalcGpuCost;

// Inferred role: g buff debug range; original type name unknown.
// Evidence: DrPixlMan::debugGBuffRender reads the two values of an entry through one loop index, the scene accessor writes them as min and max.
struct unknown038 {
  f32 unknown00[2]; // Inferred role: min and max; original member name unknown.
};

static_assert(sizeof(unknown038) == 0x8, "");

// Inferred role: pixl post dbl parm; original type name unknown.
// Evidence: the DrPixlPostParm constructor clears the two entries with one memset of 0xa40 bytes from 0x514.
struct unknown039 {
  bool unknown00; // Inferred role: tone map parameters are restored from this entry; original member name unknown. Evidence: DrEnvColiParameter::calcParams (0x71007d4be4, 0x71007d5204).
  u8 _001[0x004 - 0x001];
  bool unknown04; // Inferred role: override tone map; original member name unknown.
  u8 _005[0x008 - 0x005];
  f32 unknown08;     // Inferred role: tone map; original member name unknown.
  f32 unknown0c[11]; // Inferred role: tone map parameters saved from DrPixlPostParm 0x08 to 0x30 by DrEnvColiParameter::calcParams; original member name unknown.
  u8 _038[0x040 - 0x038];
  bool unknown40; // Inferred role: bloom parameters are restored from this entry (0x71007d4c54, 0x71007d5208); original member name unknown.
  u8 _041[0x048 - 0x041];
  f32 unknown48[30]; // Inferred role: bloom parameters saved from DrPixlPostParm 0x40 to 0xb4; original member name unknown.
  u8 _0c0[0x0c8 - 0x0c0];
  f32 unknownc8;    // Inferred role: bloom parameter saved from DrPixlPostParm::unknownc0; original member name unknown.
  u32 unknowncc;    // Inferred role: bloom parameter saved from DrPixlPostParm::unknownc4; original member name unknown.
  f32 unknownd0[2]; // Inferred role: blm lens sub and mul saved from DrPixlPostParm 0xc8; original member name unknown.
  s32 unknownd8;    // Inferred role: blm lens max saved from DrPixlPostParm 0xd0; original member name unknown.
  f32 unknowndc[6]; // Inferred role: blm lens parameters saved from DrPixlPostParm 0xd4 to 0xe8; original member name unknown.
  u8 _0f4[0x0f8 - 0x0f4];
  f32 unknownf8[3]; // Inferred role: god ray parameters saved from DrPixlPostParm 0xf0 to 0xf8; original member name unknown.
  bool unknown104;  // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5278); original member name unknown.
  u8 _105[0x118 - 0x105];
  bool unknown118; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d53f0); original member name unknown.
  u8 _119[0x17c - 0x119];
  bool unknown17c; // Inferred role: tssao parameters are restored from this entry (0x71007d4dcc, 0x71007d540c); original member name unknown.
  u8 _17d[0x180 - 0x17d];
  f32 unknown180[6]; // Inferred role: tssao parameters saved from DrPixlPostParm 0x178 to 0x18c; original member name unknown.
  u8 _198[0x19c - 0x198];
  bool unknown19c; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5454); original member name unknown.
  u8 _19d[0x1d2 - 0x19d];
  bool unknown1d2; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5464); original member name unknown.
  u8 _1d3[0x204 - 0x1d3];
  bool m_overrideMotBlur; // Inferred role: override mot blur; named after the game accessor ml::DrPixlPostParm::setOverrideMotBlur.
  bool m_motBlur2;        // Inferred role: mot blur2; named after the game accessor ml::DrPixlPostParm::setMotBlur2.
  u8 _206[0x220 - 0x206];
  bool m_overrideDOF; // Inferred role: override dof; named after the game accessor ml::DrPixlPostParm::isOverrideDOF.
  bool m_dOF;         // Inferred role: dof; named after the game accessor ml::DrPixlPostParm::setDOF.
  u8 _222[0x223 - 0x222];
  bool m_dOFHlv;       // Inferred role: dof hlv; named after the game accessor ml::DrPixlPostParm::setDOFHlv.
  bool m_dOFDownSec;   // Inferred role: dof down sec; named after the game accessor ml::DrPixlPostParm::setDOFDownSec.
  bool m_dOFAutoFocus; // Inferred role: dof auto focus; named after the game accessor ml::DrPixlPostParm::setDOFAutoFocus.
  u8 _226[0x228 - 0x226];
  f32 m_doFPixlRatio;   // Inferred role: dof pixl ratio; named after the game accessor ml::DrPixlPostParm::setDoFPixlRatio.
  f32 m_doFDistance;    // Inferred role: dof distance; named after the game accessor ml::DrPixlPostParm::setDoFDistance.
  f32 m_doFRange;       // Inferred role: dof range; named after the game accessor ml::DrPixlPostParm::setDoFRange.
  f32 m_doFStrength;    // Inferred role: dof strength; named after the game accessor ml::DrPixlPostParm::setDoFStrength.
  f32 m_doFLens;        // Inferred role: dof lens; named after the game accessor ml::DrPixlPostParm::setDoFLens.
  f32 m_doFBlend;       // Inferred role: dof blend; named after the game accessor ml::DrPixlPostParm::setDoFBlend.
  s32 m_doFPixlLv;      // Inferred role: dof pixl lv; named after the game accessor ml::DrPixlPostParm::setDoFPixlLv.
  s32 m_doFocusNum;     // Inferred role: dof focus num; named after the game accessor ml::DrPixlPostParm::setDoFocusNum.
  f32 m_doFDofFocusRat; // Inferred role: dof focus ratio; named after the game accessor ml::DrPixlPostParm::setDoFDofFocusRat.
  f32 m_dofFocusMin;    // Inferred role: dof focus min; named after the game accessor ml::DrPixlPostParm::setDofFocusMin.
  bool unknown250;      // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5504); original member name unknown.
  u8 _251[0x272 - 0x251];
  bool m_overrideColorFilter; // Inferred role: override color filter; named after the game accessor ml::DrPixlPostParm::isOverrideColorFilter.
  u8 _273[0x274 - 0x273];
  s32 m_colorFilterNum; // Inferred role: color filter num; named after the game accessor ml::DrPixlPostParm::setColorFilterNum.
  f32 m_colorFilterFrm; // Inferred role: color filter frm; named after the game accessor ml::DrPixlPostParm::setColorFilterFrm.
  u8 _27c[0x280 - 0x27c];
  s32 m_colorFilterFarNum; // Inferred role: color filter far num; named after the game accessor ml::DrPixlPostParm::setColorFilterFarNum.
  f32 unknown284[4];       // Inferred role: color filter parameters saved from DrPixlPostParm 0x27c to 0x288; original member name unknown.
  u8 _294[0x2a6 - 0x294];
  bool unknown2a6; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5548); original member name unknown.
  u8 _2a7[0x30c - 0x2a7];
  bool unknown30c; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d5558); original member name unknown.
  u8 _30d[0x368 - 0x30d];
  bool unknown368; // Inferred role: shadow parameters are restored from this entry (0x71007d4ecc, 0x71007d5568); original member name unknown.
  u8 _369[0x388 - 0x369];
  f32 unknown388[10]; // Inferred role: shadow parameters saved from DrPixlPostParm 0x37c to 0x3a0; original member name unknown.
  u8 _3b0[0x3b1 - 0x3b0];
  bool unknown3b1; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d55d4); original member name unknown.
  u8 _3b2[0x3c4 - 0x3b2];
  bool unknown3c4; // Inferred role: rain drop parameters are restored from this entry (0x71007d4f34, 0x71007d55e8); original member name unknown.
  u8 _3c5[0x3d0 - 0x3c5];
  f32 unknown3d0[5]; // Inferred role: rain drop parameters saved from DrPixlPostParm 0x3c4 to 0x3d4; original member name unknown.
  u8 _3e4[0x3e8 - 0x3e4];
  f32 unknown3e8[27]; // Inferred role: rain drop values saved from DrPixlPostParm 0x3dc to 0x444; original member name unknown.
  u8 _454[0x468 - 0x454];
  f32 unknown468;  // Inferred role: rain drop parameter saved from DrPixlPostParm 0x45c; original member name unknown.
  bool unknown46c; // Inferred role: the ray traced shadow flag is not forced by this entry (0x71007d5180); original member name unknown.
  u8 _46d[0x46e - 0x46d];
  bool unknown46e; // Inferred role: flag cleared by DrEnvColiParameter::calcParams (0x71007d55e8); original member name unknown.
  u8 _46f[0x520 - 0x46f];
};

static_assert(offsetof(unknown039, unknown08) == 0x008, "");
static_assert(offsetof(unknown039, m_overrideMotBlur) == 0x204, "");
static_assert(offsetof(unknown039, m_overrideDOF) == 0x220, "");
static_assert(offsetof(unknown039, m_dOFHlv) == 0x223, "");
static_assert(offsetof(unknown039, m_doFPixlRatio) == 0x228, "");
static_assert(offsetof(unknown039, m_dofFocusMin) == 0x24c, "");
static_assert(offsetof(unknown039, m_overrideColorFilter) == 0x272, "");
static_assert(offsetof(unknown039, m_colorFilterNum) == 0x274, "");
static_assert(offsetof(unknown039, m_colorFilterFarNum) == 0x280, "");
static_assert(offsetof(unknown039, unknown0c) == 0x00c, "");
static_assert(offsetof(unknown039, unknown40) == 0x040, "");
static_assert(offsetof(unknown039, unknown48) == 0x048, "");
static_assert(offsetof(unknown039, unknowncc) == 0x0cc, "");
static_assert(offsetof(unknown039, unknownd0) == 0x0d0, "");
static_assert(offsetof(unknown039, unknownd8) == 0x0d8, "");
static_assert(offsetof(unknown039, unknowndc) == 0x0dc, "");
static_assert(offsetof(unknown039, unknown19c) == 0x19c, "");
static_assert(offsetof(unknown039, unknown1d2) == 0x1d2, "");
static_assert(offsetof(unknown039, unknownf8) == 0x0f8, "");
static_assert(offsetof(unknown039, unknown104) == 0x104, "");
static_assert(offsetof(unknown039, unknown118) == 0x118, "");
static_assert(offsetof(unknown039, unknown17c) == 0x17c, "");
static_assert(offsetof(unknown039, unknown180) == 0x180, "");
static_assert(offsetof(unknown039, unknown250) == 0x250, "");
static_assert(offsetof(unknown039, unknown284) == 0x284, "");
static_assert(offsetof(unknown039, unknown2a6) == 0x2a6, "");
static_assert(offsetof(unknown039, unknown30c) == 0x30c, "");
static_assert(offsetof(unknown039, unknown368) == 0x368, "");
static_assert(offsetof(unknown039, unknown388) == 0x388, "");
static_assert(offsetof(unknown039, unknown3b1) == 0x3b1, "");
static_assert(offsetof(unknown039, unknown3c4) == 0x3c4, "");
static_assert(offsetof(unknown039, unknown3d0) == 0x3d0, "");
static_assert(offsetof(unknown039, unknown3e8) == 0x3e8, "");
static_assert(offsetof(unknown039, unknown468) == 0x468, "");
static_assert(offsetof(unknown039, unknown46c) == 0x46c, "");
static_assert(offsetof(unknown039, unknown46e) == 0x46e, "");
static_assert(sizeof(unknown039) == 0x520, "");

class DrPixlPostParm {
public:
  struct stRainDropLayerInfo {
    f32 unknown00; // Role and original member name unknown.
    f32 unknown04; // Role and original member name unknown.
    f32 unknown08; // Role and original member name unknown.
    f32 unknown0c; // Role and original member name unknown.
    f32 unknown10; // Role and original member name unknown.
  };

  // Inferred role: shadow parameters from 0x364 to 0x3a3; original type name unknown.
  // Evidence: the game reads the float at 0x37c as the shadow chache angle (ScnRenderDrSysParmAcc::getShadowChacheAngle) and DrEnvColiParameter::calcParams blends it
  // with the nine floats after it. The angle is not the first member: with it first InstCombine shortens the address of its i32 copies to the bare struct address and
  // GVN cannot merge the two blend arms of calcParams, which has one `add x16, x20, #0x37c` in each (0x71007d3030, 0x71007d407c).
  struct unknown001 {
    f32 unknown00[3];        // Inferred role: distance alpha scales of the three shadow caches (DrPixlDeferred::shadowBuffCacheRender); original member name unknown.
    f32 unknown0c[3];        // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
    f32 m_shadowChacheAngle; // Inferred role: shadow chache angle; named after the game accessor ml::ScnRenderDrSysParmAcc::getShadowChacheAngle.
    f32 unknown1c[9];        // Inferred role: shadow values blended with the angle by DrEnvColiParameter::calcParams; original member name unknown.
  };

  bool isShwRaytrace() const;
  void calcReductionTransBuffer(int &width, int &height) const;
  void setDOF(bool dof);
  bool getTMAAOn() const;
  f32 getTMAASharpness(u32 index) const;
  bool isMotBlur2() const;
  bool getBloomOn() const;
  bool getToneMapOn() const;
  bool isMotBlur() const;
  bool isBlm2PassExtract() const;
  bool isShwRaytraceTemporalWithOthers() const;
  void update();
  bool getAAOn() const;
  bool getColTblOn() const;
  f32 getBorderBlmMul() const;
  static DrPixlPostParm *get();
  void setInst();
  DrPixlPostParm();
  void reset();
  ~DrPixlPostParm();
  DrPixlPostParm &operator=(const DrPixlPostParm &parm);
  void calcOfsRenderCheck(f32 x, f32 y);
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: restarts the reduction with a render mode. User: DrMan::beginSetup (0x71007c9c30, 768 instructions, three call sites). Forms tried without the helper: the two stores
  // written through unknown120[unknown1c98] at each site give 774 instructions.
  void restartReduction(s32 mode) {
    unknownfe4 = mode;
    unknownfe8 = 0;
  }
  void calcReductionBuffer(int &width, int &height);
  bool isReductionBuffer(const DrCalcGpuCost *gpuCost, bool isAuto, int width, int height);
  bool updateSpec();
  void setOverrideToneMap(f32 overrideToneMap);
  f32 getToonDirLightScale() const;
  // Inferred role: the third and fourth values of gWetParm; original name unknown.
  mm::Vec2 unknown002() const { return mm::Vec2(unknown1098.unknown00, unknown1098.unknown04); }
  // Inferred type: two values DrPixlPostParm::reset copies as one 8 byte constant; original name unknown.
  struct unknown040 {
    f32 unknown00;
    f32 unknown04;
  };
  // Inferred type: the dof focus values, copied as one 8 byte constant by DrPixlPostParm::reset; original name unknown.
  struct unknown041 {
    f32 m_dOFFocusRatio; // Inferred role: dof focus ratio; named after the game accessor ml::ScnRenderDrSysParmAcc::getDOFFocusRatio.
    f32 m_dOFFocusMin;   // Inferred role: dof focus min; named after the game accessor ml::ScnRenderDrSysParmAcc::getDOFFocusMin.
  };
  void OnCloseAttriMenu();
  void resetScene();
  void setWeatherFrame(f32 weatherFrame);
  f32 getWeatherFrame() const;
  void resetWeatherFrame();
  void writeParameter(const char *path, const char *name);
  void readParameter(const char *path, bool isCreate, const char *name);
  void updateParameter(const char *name);
  void setOverrideMotBlur(bool overrideMotBlur);
  void setMotBlur2(bool motBlur2);
  void setOverrideDOF(bool overrideDOF);
  void setDOFHlv(bool dofHlv);
  void setDOFDownSec(bool dofDownSec);
  void setDOFAutoFocus(bool dofAutoFocus);
  void setDOFAutoFocusDebug(bool dofAutoFocusDebug);
  void setDoFPixlRatio(f32 dofPixlRatio);
  void setDoFDistance(f32 dofDistance);
  void setDoFRange(f32 dofRange);
  void setDoFStrength(f32 dofStrength);
  void setDoFLens(f32 dofLens);
  void setDoFBlend(f32 dofBlend);
  void setDoFPixlLv(s32 dofPixlLv);
  void setDoFocusNum(s32 dofFocusNum);
  void setDoFDofFocusRat(f32 dofFocusRatio);
  void setDofFocusMin(f32 dofFocusMin);
  bool isOverrideDOF() const;
  bool isOverrideColorFilter() const;
  void setOverrideColorFilter(bool overrideColorFilter);
  void setColorFilterNum(s32 colorFilterNum);
  void setColorFilterFrm(f32 colorFilterFrm);
  void setColorFilterTransZ(bool colorFilterTransZ);
  void setColorFilterFarNum(s32 colorFilterFarNum);
  bool getRainDropOn() const;
  bool getSSRWithTrans() const;
  bool getSSROn() const;
  void setGlassBrk(bool glassBrk, u32 type);
  void getRanDropLayerInfo(u32 layer, stRainDropLayerInfo &info) const;

  static DrPixlPostParm *s_pIns;

  bool m_toneMapOn;
  bool unknown01;         // Inferred role: tone adaptation frozen, read by DrPixlPostObjToneMap::updateByRenderTarget (0x7100859b4c); original member name unknown.
  bool unknown02;         // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown03;         // Inferred role: tone map override flag, set by DrEnvColiParameter::calcParams from the double buffered parameters (0x71007d4bbc); original member name unknown.
  f32 unknown04;          // Inferred role: tone map override value, 1 without the override (0x71007d4bd8); original member name unknown.
  f32 m_toneMax;          // Inferred role: tone max; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneMax.
  f32 m_toneMin;          // Inferred role: tone min; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneMin.
  f32 m_toneRatio;        // Inferred role: tone ratio; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneRatio.
  f32 m_toneRatioLast;    // Inferred role: tone ratio last; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneRatioLast.
  f32 m_toneBlmMax;       // Inferred role: tone blm max; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneBlmMax.
  f32 m_toneBlmMin;       // Inferred role: tone blm min; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneBlmMin.
  f32 m_toneBlmRatio;     // Inferred role: tone blm ratio; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneBlmRatio.
  f32 m_toneBlmRatioLast; // Inferred role: tone blm ratio last; named after the game accessor ml::ScnRenderDrSysParmAcc::setToneBlmRatioLast.
  f32 unknown28;          // Inferred role: tone ave min rate; original member name unknown.
  f32 unknown2c;          // Inferred role: tone ave max rate; original member name unknown.
  f32 unknown30;          // Inferred role: tone map parameter written with the tone ave max rate by resetToneMapParams; original member name unknown.
  f32 unknown34;          // Inferred role: value of the system ini key toneUpSpeed; original member name unknown.
  f32 unknown38;          // Inferred role: value of the system ini key toneDownSpeed; original member name unknown.
  bool m_bloomOn;
  bool unknown3d;     // Inferred role: bloom debug render; original member name unknown. `ldrb w8, [x8, #0x3d]` at 0x71008552d8 (DrPixlPostObjBloom::debugRender).
  bool m_lensFlare;   // Inferred role: lens flare; named after the game accessor ml::ScnRenderDrSysParmAcc::isLensFlare.
  bool unknown3f;     // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 m_borderBlmSub; // Inferred role: border blm sub; named after the game accessor ml::ScnRenderDrSysParmAcc::getBorderBlmSub.
  f32 m_borderBlmMul;
  f32 m_borderBlmSecSub; // Inferred role: border blm sec sub; named after the game accessor ml::ScnRenderDrSysParmAcc::getBorderBlmSecSub.
  f32 m_borderBlmSecMul; // Inferred role: border blm sec mul; named after the game accessor ml::ScnRenderDrSysParmAcc::getBorderBlmSecMul.
  f32 m_borderBlmMax;    // Inferred role: border blm max; named after the game accessor ml::ScnRenderDrSysParmAcc::getBorderBlmMax.
  f32 m_blmWeight[2][5]; // Inferred role: blm weight (getBlmWeight returns its start), then the saturation of the system ini keys blm_weight and blm_saturation.
  f32 m_blmStr[3][5];    // Inferred role: blm str (getBlmStr), gauss (getBlmGauss) and deviation, after the system ini keys blm_str, blm_gauss and blm_deviation.
  s32 unknownb8;         // Inferred role: source blend index of the bloom add; original member name unknown.
  s32 unknownbc;         // Inferred role: destination blend index of the bloom add; original member name unknown.
  f32 unknownc0[1];      // Inferred role: bloom parameter copied from the default post parm by updateBloomParams (the word after it is the u32 unknownc4); original member name unknown.
  u32 unknownc4;         // Inferred role: bloom parameter blended through float by DrEnvColiParameter::calcParams (0x71007d3570); original member name unknown.
  f32 m_blmLensSub;      // Inferred role: blm lens sub; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensSub.
  f32 m_blmLensMul;      // Inferred role: blm lens mul; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensMul.
  s32 m_blmLensMax;      // Inferred role: blm lens max; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensMax.
  f32 m_blmLensRot;      // Inferred role: blm lens rot; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensRot.
  f32 m_blmLensWeight;   // Inferred role: blm lens weight; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensWeight.
  f32 m_blmLensDecay;    // Inferred role: blm lens decay; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensDecay.
  f32 m_blmLensStrength; // Inferred role: blm lens strength; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensStrength.
  f32 m_blmLensParmMax;  // Inferred role: blm lens parm max; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensParmMax.
  f32 m_blmLensUVDecay;  // Inferred role: blm lens uv decay; named after the game accessor ml::ScnRenderDrSysParmAcc::getBlmLensUVDecay.
  bool m_godRay;         // Inferred role: god ray; named after the game accessor ml::ScnRenderDrSysParmAcc::isGodRay.
  bool unknowned;        // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _00ee[0x00f0 - 0x00ee];
  f32 m_godRayWeight;   // Inferred role: god ray weight; named after the game accessor ml::ScnRenderDrSysParmAcc::getGodRayWeight.
  f32 m_godRayDecay;    // Inferred role: god ray decay; named after the game accessor ml::ScnRenderDrSysParmAcc::getGodRayDecay.
  f32 m_godRayStrength; // Inferred role: god ray strength; named after the game accessor ml::ScnRenderDrSysParmAcc::getGodRayStrength.
  bool m_AAOn;
  u8 _00fd[0x0100 - 0x00fd];
  f32 m_aAEdgeSharpness;    // Inferred role: aa edge sharpness; named after the game accessor ml::ScnRenderDrSysParmAcc::getAAEdgeSharpness.
  f32 m_aAEdgeThreshold;    // Inferred role: aa edge threshold; named after the game accessor ml::ScnRenderDrSysParmAcc::getAAEdgeThreshold.
  f32 m_aAEdgeThresholdMin; // Inferred role: aa edge threshold min; named after the game accessor ml::ScnRenderDrSysParmAcc::getAAEdgeThresholdMin.
  f32 m_aAEdgeRanges;       // Inferred role: aa edge ranges; named after the game accessor ml::ScnRenderDrSysParmAcc::getAAEdgeRanges.
  bool unknown110;          // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool m_TMAAOn;
  u8 _0112[0x0114 - 0x0112];
  f32 unknown114[6]; // Inferred role: tmaa sharpness; original member name unknown.
  f32 unknown12c[6]; // Inferred role: tmaa sharpness; original member name unknown.
  f32 unknown144;    // Inferred role: first gParam value of DrPixlPostObjTMAA::renderTMAA (0x71008c0bd0); original member name unknown.
  // Inferred role: squared into the second gParam value of DrPixlPostMan::renderDeferredTemporal (0x7100844148); original member name unknown.
  f32 unknown148;
  u32 unknown14c; // Inferred role: tmaa jitter sample count, read by DrCalcViewWork::begin (1.0.0: 0x71008aab94); original member name unknown.
  // Inferred role: strength clamped to [0.2, 1] by DrPixlPostMan::renderDeferredTemporal (0x7100844174); original member name unknown.
  f32 unknown150;
  f32 unknown154;  // Inferred role: third gParam value of the second entry of DrPixlPostObjTMAA::renderTMAA (0x71008c0c40); original member name unknown.
  bool unknown158; // Inferred role: tmaa reset request; original member name unknown.
  u8 _0159[0x015c - 0x0159];
  f32 unknown15c;    // Inferred role: value of the system ini key tmaaBlendDefault; original member name unknown.
  f32 unknown160[3]; // Inferred role: responsive table values of DrPixlPostObjTMAA::renderTMAA (0x71008c0d34); original member name unknown.
  bool unknown16c;   // Inferred role: v weight flag of DrPixlPostObjTMAA::renderTMAA (0x71008c0650); original member name unknown.
  bool unknown16d;   // Inferred role: tmaa sharpness pass flag, tested by DrPixlPostMan::render (0x7100845a54) with the AA and TMAA flags; original member name unknown.
  bool unknown16e;   // Inferred role: clamp aabb flag of DrPixlPostObjTMAA::renderTMAA (0x71008c0858); original member name unknown.
  bool unknown16f;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown170;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown174;   // Inferred role: tssao; original member name unknown.
  // Inferred role: tssao debug render; original member name unknown. Evidence: byte cleared by DrPixlPostParm::reset (strb at 0x710085bf98).
  bool unknown175;
  u8 _0176[0x0178 - 0x0176];
  // Inferred role: tssao ssao radius scale, first factor of the gParam uniform of DrPixlPostObjTSSAO::passQuaterNormal (0x71008c1ea0) and passSSAO
  // (0x71008c2388), squared in its second value; original member name unknown.
  f32 unknown178;
  // Inferred role: tssao upscale first parameter, first value of the gParam uniform written by DrPixlPostObjTSSAO::passUpScaleToMiddle
  // (0x71008c4544) and passUpScaleToFull (0x71008c485c); original member name unknown.
  f32 unknown17c;
  f32 unknown180;  // Inferred role: tssao ssao strength, times 100 in the gParam2 uniform of passQuaterNormal and passSSAO; original member name unknown.
  f32 unknown184;  // Inferred role: tssao upscale fourth parameter, last value of the same gParam uniform; original member name unknown.
  f32 unknown188;  // Inferred role: tssao post blur strength; original member name unknown.
  f32 unknown18c;  // Inferred role: tssao parameter blended by DrEnvColiParameter::calcParams (0x71007d4590); original member name unknown.
  f32 unknown190;  // Inferred role: tssao upscale blend, the third gParam value is 1 - this clamped to [0, 1]; original member name unknown.
  bool m_sSAO;     // Inferred role: ssao; named after the game accessor ml::DrMan::setSSAO.
  bool unknown195; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _0196[0x0198 - 0x0196];
  f32 unknown198;    // Inferred role: value of the system ini key ao_av_Shwstr; original member name unknown.
  f32 m_sSAOBlurStr; // Inferred role: ssao blur str; named after the game accessor ml::ScnRenderDrSysParmAcc::getSSAOBlurStr.
  f32 unknown1a0;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown1a4;    // Inferred role: value of the system ini key ao_av_CenterWeight; original member name unknown.
  f32 unknown1a8;    // Inferred role: value of the system ini key ao_av_MaxDistance; original member name unknown.
  f32 unknown1ac;    // Inferred role: value of the system ini key ao_av_MaxRadius; original member name unknown.
  f32 unknown1b0;    // Inferred role: value of the system ini key ao_av_FadeOutDistance; original member name unknown.
  f32 unknown1b4;    // Inferred role: value of the system ini key ao_av_FadeOutStart; original member name unknown.
  f32 unknown1b8;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown1bc;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown1c0;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown1c4;    // Inferred role: value of the system ini key ao_av_BlurFallOff; original member name unknown.
  bool unknown1c8;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown1c9;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown1ca;   // Inferred role: mot blur; original member name unknown.
  bool unknown1cb;   // Inferred role: mot blur second flag, tested together with unknown1ca by isMotBlur; original member name unknown.
  bool unknown1cc;   // Inferred role: motion blur render flag, tested by DrPixlPostObjMotionBlur::calcBlurWork (0x7100857e88); original member name unknown.
  bool unknown1cd;   // Inferred role: obj mot blur; original member name unknown.
  bool m_appBlur;    // Inferred role: app blur; named after the game accessor ml::ScnRenderDrSysParmAcc::setAppBlur.
  bool unknown1cf;   // Inferred role: motion blur 2 high level mode; original member name unknown.
  bool m_spBlur;     // Inferred role: sp blur; named after the game accessor ml::ScnRenderDrSysParmAcc::setSpBlur.
  bool unknown1d1;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _01d2[0x01d4 - 0x01d2];
  f32 unknown1d4; // Inferred role: mot blur strength; original member name unknown.
  f32 unknown1d8; // Inferred role: mot blur sub; original member name unknown.
  u8 _01dc[0x01e0 - 0x01dc];
  f32 unknown1e0;   // Inferred role: first component of the motion blur dpch vector (DrPixlPostObjMotionBlur::calcBlurWork, 0x7100858024; loaded with unknown1e4 as one 64 bit pair); original member
                    // name unknown.
  f32 unknown1e4;   // Inferred role: third component of the motion blur dpch vector; original member name unknown.
  f32 unknown1e8;   // Inferred role: fourth component of the motion blur dpch vector; original member name unknown.
  f32 unknown1ec;   // Inferred role: obj mot blur strength; original member name unknown.
  f32 m_blurSpParm; // Inferred role: blur sp parm; named after the game accessor ml::ScnRenderDrSysParmAcc::setBlurSpParm.
  f32 unknown1f4;   // Inferred role: first component of the motion blur parameter (DrPixlPostObjMotionBlur::calcBlurWork, 0x71008588d4); original member name unknown.
  f32 unknown1f8;   // Inferred role: second component of the motion blur parameter, multiplied by the unknown798 of the view work (0x71008588e8); original member name unknown.
  bool m_motBlur2;
  bool unknown1fd; // Inferred role: value of the system ini key blur2HLV; original member name unknown.
  u8 _01fe[0x0200 - 0x01fe];
  f32 unknown200;    // Inferred role: first component of the motion blur 2 dpch vector (DrPixlPostObjMotionBlur2::calcBlurWork, 0x71008bc294); original member name unknown.
  f32 unknown204;    // Inferred role: fourth component of the motion blur 2 dpch vector (the game loads it with unknown200 as one 64 bit pair, as two f32 members do); original member name unknown.
  f32 unknown208;    // Inferred role: motion blur 2 velocity blur scale, tested against zero and multiplied into the sizes by DrPixlPostObjMotionBlur2::calcVelocityBlur; original member name unknown.
  f32 unknown20c;    // Inferred role: second component of the motion blur 2 dpch vector; original member name unknown.
  f32 unknown210;    // Inferred role: third component of the motion blur 2 dpch vector, multiplied by the unknown798 of the view work; original member name unknown.
  f32 unknown214;    // Inferred role: motion blur 2 strength of the blur parameter; original member name unknown.
  bool unknown218;   // Inferred role: dof; original member name unknown.
  bool unknown219;   // Inferred role: dof override; original member name unknown.
  bool m_dofHLvMode; // Inferred role: dof h lv mode; named after the game accessor ml::ScnRenderDrSysParmAcc::isDofHLvMode.
  bool unknown21b;   // Inferred role: dof down sec; original member name unknown.
  bool m_dOFAutoFocus; // Inferred role: dof auto focus; named after the game accessor ml::ScnRenderDrSysParmAcc::isDOFAutoFocus.
  bool unknown21d;     // Inferred role: dof debug render, gates the target debug renders of DrPixlPostObjDepthofField::debugRender (0x7100856c34); original member name unknown.
  bool m_DOFAutoFocusDebug;
  u8 _021f[0x0220 - 0x021f];
  f32 m_doFPixlRatio;      // Inferred role: dof pixl ratio; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFPixlRatio.
  f32 m_doFDistance;       // Inferred role: dof distance; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFDistance.
  f32 m_doFRange;          // Inferred role: dof range; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFRange.
  f32 m_doFStrength;       // Inferred role: dof strength; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFStrength.
  f32 m_doFLens;           // Inferred role: dof lens; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFLens.
  f32 m_doFBlend;          // Inferred role: dof blend; named after the game accessor ml::ScnRenderDrSysParmAcc::getDoFBlend.
  s32 m_dofPixlLv;         // Inferred role: dof pixl lv; named after the game accessor ml::ScnRenderDrSysParmAcc::getDofPixlLv.
  s32 m_dOFFocusNum;       // Inferred role: dof focus num; named after the game accessor ml::ScnRenderDrSysParmAcc::getDOFFocusNum.
  unknown041 unknown240;   // Inferred role: dof focus values; original member name unknown.
  bool m_dispGlobalIBLTex; // Inferred role: disp global ibl tex; named after the game accessor ml::ScnRenderDrSysParmAcc::isDispGlobalIBLTex.
  u8 _0249[0x024c - 0x0249];
  u32 unknown24c;  // Inferred role: mip level of the debug IBL cube map display (DrPixlPostObjCubeMapIBL::debugRender); original member name unknown.
  bool unknown250; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _0251[0x0254 - 0x0251];
  s32 unknown254;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown258; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown259; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown25a; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _025b[0x025c - 0x025b];
  f32 unknown25c;  // Inferred role: value of the system ini key iblDirectLightIntensity; original member name unknown.
  f32 unknown260;  // Inferred role: value of the system ini key iblSkyIntensity; original member name unknown.
  s32 unknown264;  // Inferred role: value of the system ini key iblBlendBetweenFrame; original member name unknown.
  bool unknown268; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown269; // Inferred role: global IBL relight request enable; original member name unknown.
  bool m_colTblOn;
  u8 _026b[0x026c - 0x026b];
  u32 unknown26c;       // Inferred role: color filter near first texture id; original member name unknown.
  f32 m_colorFilterFrm; // Inferred role: color filter frm; named after the game accessor ml::ScnRenderDrSysParmAcc::getColorFilterFrm.
  bool m_colorFilterTransZ;
  u8 _0275[0x0278 - 0x0275];
  u32 unknown278; // Inferred role: color filter far first texture id; original member name unknown.
  f32 unknown27c;
  f32 unknown280;
  f32 unknown284;
  f32 unknown288;  // Inferred role: color filter parameters blended by DrEnvColiParameter::calcParams (0x71007d3a5c); original member name unknown.
  u32 unknown28c;  // Inferred role: color filter near second texture id; original member name unknown.
  u32 unknown290;  // Inferred role: color filter far second texture id; original member name unknown.
  f32 unknown294;  // Inferred role: color filter near ratio; original member name unknown.
  f32 unknown298;  // Inferred role: color filter far ratio; original member name unknown.
  bool unknown29c; // Inferred role: color filter flag set by DrEnvColiParameter::calcParams (0x71007d514c); original member name unknown.
  bool unknown29d; // Inferred role: color filter flag set by DrEnvColiParameter::calcParams (0x71007d5150); original member name unknown.
  u8 _029e[0x02a0 - 0x029e];
  f32 unknown2a0;  // Inferred role: toon dir light scale; original member name unknown.
  f32 unknown2a4;  // Inferred role: value of the system ini key toonIBLScaleVal; original member name unknown.
  f32 unknown2a8;  // Inferred role: value of the system ini key toonShadowAlpha; original member name unknown.
  f32 unknown2ac;  // Inferred role: value of the system ini key toonCharShadowAlpha; original member name unknown.
  f32 unknown2b0;  // Inferred role: value of the system ini key toonCharShadowMin; original member name unknown.
  bool unknown2b4; // Inferred role: toon rim light flag tested by DrCalcViewWork::unitoon_rim_lgt (0x71008b0de8); original member name unknown.
  u8 _02b5[0x02b8 - 0x02b5];
  f32 unknown2b8;  // Inferred role: toon rim light angle x in degrees; original member name unknown.
  f32 unknown2bc;  // Inferred role: toon rim light angle y in degrees; original member name unknown.
  bool unknown2c0; // Inferred role: outline flag tested by DrMdoCtlNom::zPrePassRender (0x710080e2fc) with the outline range start unknown2d0; original member name unknown.
  u8 _02c1[0x02c4 - 0x02c1];
  f32 unknown2c4;  // Inferred role: outline value scale; original member name unknown.
  bool unknown2c8; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _02c9[0x02cc - 0x02c9];
  f32 unknown2cc;  // Inferred role: outline range end; original member name unknown.
  f32 unknown2d0;  // Inferred role: outline range start; original member name unknown.
  s32 unknown2d4;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown2d8;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown2dc;  // Inferred role: value of the system ini key toonDirType; original member name unknown.
  f32 unknown2e0;  // Inferred role: value of the system ini key toonDirBackBright; original member name unknown.
  f32 unknown2e4;  // Inferred role: value moved by DrEnvColiParameter::calcParams and clamped between unknown2e8 and 1 (0x71007d2e38); original member name unknown.
  f32 unknown2e8;  // Inferred role: lower bound of unknown2e4; original member name unknown.
  f32 unknown2ec;  // Inferred role: value of the system ini key toonDirElevation; original member name unknown.
  bool unknown2f0; // Inferred role: enables the movement of unknown2e4; original member name unknown.
  u8 _02f1[0x02f4 - 0x02f1];
  f32 unknown2f4;  // Inferred role: value of the system ini key toonDirPntSptRatio; original member name unknown.
  bool unknown2f8; // Inferred role: flag bit 5 of the light shaders; original member name unknown.
  u8 _02f9[0x02fc - 0x02f9];
  f32 unknown2fc;       // Inferred role: end of the toon range; original member name unknown.
  f32 unknown300;       // Inferred role: start of the toon range; original member name unknown.
  bool m_defferedColor; // Inferred role: deffered color; named after the game accessor ml::ScnRenderDrSysParmAcc::isDefferedColor.
  // Inferred role: deferred debug render flags 0x305 to 0x31d, read with m_defferedColor by DrPixlPostMan::debugDeferredRenderImpl (0x7100850af4), which lists them
  // in the order of the entries it renders (the entries 16, 19 and 21 are the bytes 0x313, 0x311 and 0x312); original member names unknown.
  bool unknown305;
  bool unknown306;
  bool unknown307;
  bool unknown308;
  bool unknown309;
  bool unknown30a;
  bool unknown30b;
  bool unknown30c;
  bool unknown30d;
  bool unknown30e;
  bool unknown30f;
  bool unknown310;
  bool unknown311;
  bool unknown312;
  bool unknown313;
  bool unknown314;
  bool unknown315; // Inferred role: enables its entry only when the refraction map target exists; original member name unknown.
  bool unknown316;
  bool unknown317;
  bool unknown318;
  bool unknown319;
  bool unknown31a;
  bool unknown31b;
  bool unknown31c;
  bool unknown31d;
  u8 _031e[0x0320 - 0x031e];
  unknown038 unknown320[8]; // Inferred role: g buff debug ranges; original member name unknown. The scene accessor writes the first five, DrPixlMan::debugGBuffRender reads all eight.
  f32 m_shadowStr;          // Inferred role: shadow str; named after the game accessor ml::ScnRenderDrSysParmAcc::getShadowStr.
  unknown001 unknown364;    // Inferred role: shadow parameters; original member name unknown.
  bool unknown3a4;          // Inferred role: shadow faded with the distance (ENABLE_DIST_ALPHA of DrPixlDeferred::shadowBuffCacheRender); original member name unknown.
  bool unknown3a5;          // Inferred role: value of the system ini key shadowCloud; original member name unknown.
  u8 _03a6[0x03a8 - 0x03a6];
  f32 unknown3a8; // Inferred role: value of the system ini key shadowCloudStr; original member name unknown.
  f32 unknown3ac; // Inferred role: value of the system ini key shadowCloudSize; original member name unknown.
  f32 unknown3b0; // Inferred role: value of the system ini key shadowCloudScrollDir; original member name unknown.
  f32 unknown3b4; // Inferred role: value of the system ini key shadowCloudScrollSpeed; original member name unknown.
  bool m_rainDropOn;
  bool unknown3b9; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _03ba[0x03bc - 0x03ba];
  s32 unknown3bc;    // Inferred role: rain drop debug display mode; original member name unknown.
  f32 unknown3c0[6]; // Inferred role: rain drop value moved by DrEnvColiParameter::calcParams and clamped between 0 and unknown3c4 (0x71007d2d4c); original member name unknown.
  bool unknown3d8;   // Inferred role: rain drop indoor occlusion; original member name unknown.
  bool unknown3d9;   // Inferred role: rain drop debug render; original member name unknown.
  u8 _03da[0x03dc - 0x03da];
  f32 unknown3dc[3][4]; // Inferred role: rain drop values blended by DrEnvColiParameter::calcParams, three rows of four (0x71007d3d40); original member name unknown.
  f32 unknown40c[5][3]; // Inferred role: rain drop layer values blended by DrEnvColiParameter::calcParams, five rows of one value per layer (DrPixlPostParm::getRanDropLayerInfo);
                        // original member name unknown.
  f32 unknown448;       // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown44c;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _044d[0x0450 - 0x044d];
  u32 unknown450; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown454; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown458; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown45c; // Inferred role: rain drop parameter blended by DrEnvColiParameter::calcParams (0x71007d4b9c); original member name unknown.
  bool m_shwRaytrace;
  u8 _0461[0x0464 - 0x0461];
  f32 unknown464;    // Inferred role: etc parm value sent to the shaders by DrCalcViewWork::unistatic_etcParm (0x71008b0308, scaled by -0.001); original member name unknown.
  f32 unknown468;    // Inferred role: sky luminance weight; original member name unknown.
  f32 unknown46c;    // Inferred role: sky luminance weight; original member name unknown.
  f32 m_specularStr; // Inferred role: specular str; named after the game accessor ml::ScnRenderDrSysParmAcc::getSpecularStr.
  f32 unknown474;    // Inferred role: value of the system ini key simShwStr; original member name unknown.
  f32 unknown478;    // Inferred role: value of the system ini key simShwIn; original member name unknown.
  f32 unknown47c;    // Inferred role: value of the system ini key simShwMin; original member name unknown.
  bool unknown480;   // Inferred role: illuminance debug render, tested by DrPixlPostMan::render (0x7100845bfc); original member name unknown.
  u8 _0481[0x0484 - 0x0481];
  f32 unknown484;    // Inferred role: illuminance debug scale; original member name unknown.
  bool m_gBuffDebug; // Inferred role: g buff debug; named after the game accessor ml::ScnRenderDrSysParmAcc::setGBuffDebug.
  bool unknown489;   // Inferred role: SSR debug; original member name unknown.
  bool unknown48a;   // Inferred role: SSR; original member name unknown.
  u8 _048b[0x048c - 0x048b];
  f32 unknown48c;  // Inferred role: depth value of the pixel manager in sRGB mode; original member name unknown.
  bool unknown490; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown491; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown492; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _0493[0x0494 - 0x0493];
  f32 unknown494;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown498;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown49c;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown4a0;      // Inferred role: value of the system ini key cloud_h_min; original member name unknown.
  f32 unknown4a4;      // Inferred role: value of the system ini key cloud_h_max; original member name unknown.
  f32 unknown4a8;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown4ac;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  mm::Col3 unknown4b0; // Inferred role: value of the system ini key cloud_color; original member name unknown.
  bool unknown4bc;     // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown4bd;     // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _04be[0x04c0 - 0x04be];
  mm::Col3 unknown4c0; // Inferred role: value of the system ini key rim_color; original member name unknown.
  f32 unknown4cc;      // Inferred role: value of the system ini key rim_intensity; original member name unknown.
  bool m_glassBr;      // Inferred role: glass br; named after the game accessor ml::ScnRenderDrSysParmAcc::isGlassBr.
  u8 _04d1[0x04d4 - 0x04d1];
  f32 unknown4d4; // Inferred role: elapsed time before DrPixlPostObjGlassBr::update resets the shards (0x71008baf8c); original member name unknown.
  f32 unknown4d8; // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown4dc; // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown4e0; // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  // At 0x71008bb130 the three components are normalized for uniform offset 0x20. A float array or Vec3NA gives 31 instructions in setGlassBrk instead of 29.
  f32 unknown4e4;           // Inferred role: glass lighting direction x; original member name unknown.
  f32 unknown4e8;           // Inferred role: glass lighting direction y; original member name unknown.
  f32 unknown4ec;           // Inferred role: glass lighting direction z; original member name unknown.
  f32 unknown4f0;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown4f4;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown4f8;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown4fc;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown500;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown504;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown508;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown50c;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  f32 unknown510;           // Inferred role: glass break parameter set by setGlassBrk; original member name unknown.
  unknown039 unknown514[2]; // Inferred role: dbl parms; original member name unknown.
  bool unknownf54;          // Inferred role: histgram reset; original member name unknown.
  u8 _0f55[0x0f58 - 0x0f55];
  s32 unknownf58;  // Inferred role: bloom scale type; original member name unknown.
  f32 unknownf5c;  // Inferred role: tone ratio below which setToneStr blends the strength; original member name unknown. `ldr s0, [x9, #0xf5c]` in DrPixlMan::setToneStr 0x710083df60.
  f32 unknownf60;  // Inferred role: first bound of the tone value range; original member name unknown. `ldr s4, [x9, #0xf60]` at 0x710083dfcc.
  f32 unknownf64;  // Inferred role: second bound (maximum) of the tone value range; original member name unknown. `ldr s8, [x9, #0xf64]` at 0x710083dfd0.
  f32 unknownf68;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknownf6c;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknownf70; // Inferred role: normalises the bloom weights when their sum is above one; original member name unknown.
  bool unknownf71; // Inferred role: bloom down scale with the reduction offsets; original member name unknown. `ldrb w8, [x19, #0xf71]` at 0x7100854444 (calculateDownScaleImpl).
  bool unknownf72; // Inferred role: blm 2 pass; original member name unknown.
  bool unknownf73; // Inferred role: selects the second bloom buffer for the bloom render; original member name unknown.
  u32 unknownf74;  // Inferred role: bloom debug render target index; original member name unknown. `ldr w10, [x10, #0xf74]` with an unsigned clamp at 0x71008553cc, `str wzr` in DrPixlPostParm::reset
                   // 0x710085c1c0.
  u32 unknownf78;  // Inferred role: SSR debug scale shift; original member name unknown.
  f32 unknownf7c;  // Inferred role: first value of gParams in DrPixlPostObjSSR::raymarch2; original member name unknown.
  f32 unknownf80;  // Inferred role: third value of gParams in DrPixlPostObjSSR::raymarch2; original member name unknown.
  bool unknownf84; // Inferred role: selects REFLECT_FAR_MAX in DrPixlPostObjSSR::raymarch2; original member name unknown.
  u8 _0f85[0x0f88 - 0x0f85];
  f32 unknownf88; // Inferred role: fourth value of gViewYVec in DrShdLgtGlobalIBL::renderByLinkList (0x7100897000); original member name unknown.
  f32 unknownf8c; // Inferred role: duration of the ssr fade in seconds, zero disables it; original member name unknown.
  u8 _0f90[0x0f94 - 0x0f90];
  f32 unknownf94; // Inferred role: tssao prev blur strength; original member name unknown.
  f32 unknownf98; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknownf9c; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  // Inferred role: tssao option whose target DrPixlPostObjTSSAO::debugRender shows; original member name unknown. Evidence: byte cleared by
  // DrPixlPostParm::reset (strb at 0x710085c3a8) and read by DrPixlPostObjTSSAO::passSSAO (ldrb at 0x71008c2400).
  bool unknownfa0;
  u8 _0fa1[0x0fa4 - 0x0fa1];
  // Inferred role: tssao ssao second value copied unchanged into the gParam2 uniform of DrPixlPostObjTSSAO::passQuaterNormal (0x71008c1ea0) and
  // passSSAO (0x71008c2388); original member name unknown.
  f32 unknownfa4;
  f32 unknownfa8;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknownfac;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknownfb0;  // Inferred role: tssao ssao mpf skip, selects the MPF_SKIP declaration of DrPixlPostObjTSSAO::passSSAO; original member name unknown.
  bool unknownfb1;  // Inferred role: tssao quarter normal; original member name unknown.
  bool m_reduction; // Inferred role: reduction; named after the game accessor ml::ScnRenderDrSysParmAcc::isReduction.
  bool unknownfb3;  // Inferred role: reduction buffer; original member name unknown.
  bool unknownfb4;  // Inferred role: separate trans; original member name unknown.
  u8 _0fb5[0x0fb8 - 0x0fb5];
  f32 m_reductionScX; // Inferred role: reduction sc x; named after the game accessor ml::ScnRenderDrSysParmAcc::getReductionScX.
  f32 m_reductionScY; // Inferred role: reduction sc y; named after the game accessor ml::ScnRenderDrSysParmAcc::getReductionScY.
  f32 unknownfc0;     // Inferred role: reduction buffer sc x; original member name unknown.
  f32 unknownfc4;     // Inferred role: reduction buffer sc y; original member name unknown.
  u32 unknownfc8;     // Inferred role: ofs render check; original member name unknown.
  f32 unknownfcc;     // Inferred role: reduction buffer aspect width; original member name unknown.
  f32 unknownfd0;     // Inferred role: reduction buffer aspect height; original member name unknown.
  f32 unknownfd4;     // Inferred role: reduction trans sc x set by updateSpec, copied to unknownfdc by isReductionBuffer (0x710085c970); original member name unknown.
  f32 unknownfd8;     // Inferred role: reduction trans sc y set by updateSpec, copied to unknownfe0 by isReductionBuffer; original member name unknown.
  f32 unknownfdc;     // Inferred role: reduction trans sc x; original member name unknown.
  f32 unknownfe0;     // Inferred role: reduction trans sc y; original member name unknown.
  s32 unknownfe4;     // Inferred role: render mode; original member name unknown.
  s16 unknownfe8;     // Inferred role: frames left in which isReductionBuffer only answers from unknownfe4; set to 2 when the reduction changes (0x710085c970).
  s16 unknownfea;     // Inferred role: cleared with unknownfe8 by one 32 bit store of updateSpec (0x710085c788); original member name unknown.
  u8 _0fec[0x0ff0 - 0x0fec];
  mm::Vec3 unknownff0; // Inferred role: sp blur target; original member name unknown.
  bool unknown1000;    // Inferred role: debug blur mask render; original member name unknown.
  bool unknown1001;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  u8 _1002[0x1004 - 0x1002];
  f32 unknown1004; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown1008; // Inferred role: debug mode of DrPixlShadowRaytrace::debugRender (1 draws three targets, 2 to 4 one); original member name unknown. Split out of _1001 (decision 2026-11-14 #17).
  u32 unknown100c; // Inferred role: source of the shadow raytrace light direction, 0 to 5; original member name unknown.
  f32 unknown1010; // Inferred role: shw raytrace temporal filtering depth scale, its inverse is the third value of gParam (DrPixlShadowRaytrace::temporalFiltering, 0x71008c6420); original member name
                   // unknown.
  f32 unknown1014; // Inferred role: yaw of the shadow raytrace light in degrees; original member name unknown.
  f32 unknown1018; // Inferred role: value of the system ini key shadowRaytracePitch; original member name unknown.
  f32 unknown101c; // Inferred role: unbranch to depth quarter size scale parameter; original member name unknown.
  f32 unknown1020; // Inferred role: third value of the gParam of the shadow raytrace pass; original member name unknown.
  bool unknown1024; // Inferred role: shw raytrace temporal; original member name unknown.
  bool unknown1025; // Inferred role: debug shadow render; original member name unknown.
  bool unknown1026; // Inferred role: keeps the clip view volume; original member name unknown.
  bool unknown1027; // Inferred role: debug deferred render; original member name unknown.
  bool unknown1028; // Inferred role: debug shadow cache render; original member name unknown.
  u8 _1029[0x102c - 0x1029];
  f32 unknown102c;      // Inferred role: debug shadow cache render grid count; original member name unknown.
  mm::Col3 unknown1030; // Inferred role: value of the system ini key shadowColor; original member name unknown.
  bool unknown103c;     // Inferred role: temporal shadow enable; original member name unknown.
  bool unknown103d;     // Inferred role: temporal shadow history valid; original member name unknown.
  bool m_charDirShadow; // Inferred role: char dir shadow; named after the game accessor ml::ScnRenderDrSysParmAcc::isCharDirShadow.
  u8 _103f[0x1040 - 0x103f];
  f32 unknown1040;  // Inferred role: value of the system ini key shwCharParm; original member name unknown.
  f32 unknown1044;  // Inferred role: value of the system ini key shwHalfLamParm; original member name unknown.
  f32 unknown1048;  // Inferred role: temporal shadow buffer scale; original member name unknown.
  bool unknown104c; // Inferred role: renders every shadow cache object; original member name unknown.
  u8 _104d[0x1050 - 0x104d];
  f32 unknown1050;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown1054;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  f32 unknown1058;  // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown105c; // Inferred role: turns the fog bit of the light shaders off; original member name unknown.
  bool unknown105d; // Inferred role: turns the fog bit of the light shaders off; original member name unknown.
  bool unknown105e; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown105f; // Inferred role: fade direction flag of the global IBL direct render (DrShdLgtGlobalIBL::renderDirect, `ldrb w8, [x8, x9]` with x9 = 0x105f at 0x7100898558); original member name
                    // unknown.
  bool unknown1060; // Inferred role: jitter offset flag of the global IBL gScreenInfo (DrShdLgtGlobalIBL::renderByLinkList, 0x7100896f80); original member name unknown.
  bool unknown1061; // Inferred role: selects the IBL pixl objs; original member name unknown.
  bool unknown1062; // Inferred role: draws the pixel counter pass of the global IBL list render (DrShdLgtGlobalIBL::renderLinkList); original member name unknown.
  u8 _1063[0x1064 - 0x1063];
  f32 unknown1064;  // Inferred role: toon gradation value set from the ambient light data; original member name unknown.
  bool unknown1068; // Inferred role: keeps the toon gradation value from the time data; original member name unknown.
  bool unknown1069; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown106a; // Inferred role: enables unknown2f4; original member name unknown.
  u8 _106b[0x106c - 0x106b];
  unknown040 unknown106c; // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown1074;       // Inferred role: 3D LUT debug display flag, read by DrPixlPostObj3dLut::debugRender; original member name unknown.
  u8 _1075[0x1078 - 0x1075];
  s32 unknown1078; // Inferred role: 3D LUT debug display slice, read by DrPixlPostObj3dLut::debugRender; original member name unknown.
  s32 m_lightNum;  // Inferred role: light num; named after the game accessor ml::ScnRenderDrSysParmAcc::getLightNum.
  bool m_inOut;    // Inferred role: in out; named after the game accessor ml::ScnRenderDrSysParmAcc::isInOut.
  u8 _1081[0x1084 - 0x1081];
  s32 m_weather; // Inferred role: weather; named after the game accessor ml::ScnRenderDrSysParmAcc::getWeather.
  f32 m_weatherFrame[2];
  unknown040 unknown1090; // Inferred role: wetness (product of unknown10a4 and unknown10ac, 0x71007d2ccc) and the second value of gWetParm (DrShdLgtGlobalIBL::renderByLinkList).
  unknown040 unknown1098; // Inferred role: third value of gWetParm and the wetness value whose ini default is the fallback of DrIniSys::getWetnessSetting.
  f32 unknown10a0;        // Inferred role: second wetness ratio (0x71007d2cd0); original member name unknown.
  f32 unknown10a4;        // Inferred role: first wetness ratio; original member name unknown.
  f32 unknown10a8;        // Inferred role: second wetness ratio; original member name unknown.
  f32 unknown10ac;        // Inferred role: rain wetness, moved by the rain fade frames; original member name unknown.
  f32 unknown10b0;        // Inferred role: first wetness step per frame; original member name unknown.
  f32 unknown10b4;        // Inferred role: second wetness step per frame; original member name unknown.
  u32 unknown10b8;        // Inferred role: rain wetness frames when getting wet; original member name unknown.
  u32 unknown10bc;        // Inferred role: rain wetness frames when drying; original member name unknown.
  u32 unknown10c0;        // Inferred role: rain drop fade frames; original member name unknown.
  bool unknown10c4;       // Inferred role: the rain drop render uses the shadow cache work table 3 (else 1); original member name unknown.
  u8 _10c5[0x10c8 - 0x10c5];
  f32 unknown10c8;    // Inferred role: value of the system ini key leafSpecColMinShiness; original member name unknown.
  f32 unknown10cc;    // Inferred role: value of the system ini key leafSpecColMaxShiness; original member name unknown.
  f32 unknown10d0;    // Inferred role: value of the system ini key leafSpecColRatio; original member name unknown.
  f32 unknown10d4;    // Inferred role: first area parameter, set from the seam resource area table; original member name unknown.
  f32 unknown10d8;    // Inferred role: second area parameter, set from the seam resource area table; original member name unknown.
  f32 unknown10dc;    // Inferred role: third area parameter, set from the seam resource area table; original member name unknown.
  s32 unknown10e0[4]; // Inferred role: g buff debug counts; original member name unknown.
  s32 unknown10f0;    // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown10f4;   // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown10f5;   // Inferred role: value of the system ini key tmaaNewUpScale; original member name unknown.
  u8 _10f6[0x10f8 - 0x10f6];
  f32 unknown10f8;      // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  bool unknown10fc;     // Inferred role: attri menu closed; original member name unknown.
  u8 unknown10fd;       // Inferred role: tone map compute mode flag read by DrPixlPostObjToneMap::fastRender (0x710084ff98); original member name unknown.
  bool m_dispReduction; // Inferred role: disp reduction; named after the game accessor ml::ScnRenderDrSysParmAcc::isDispReduction.
  bool unknown10ff;     // Inferred role: set by DrPixlPostParm::reset; original member name unknown.
  s32 unknown1100;      // Inferred role: render spec mode last applied by updateSpec (0x710085c788); original member name unknown.
  bool unknown1104;     // Inferred role: SSR disable by scene; original member name unknown.
  bool unknown1105[2];  // Inferred role: reset scenes; original member name unknown.
  u8 _1107[0x1110 - 0x1107];
};

static_assert(offsetof(DrPixlPostParm, m_toneMapOn) == 0x0000, "");
static_assert(offsetof(DrPixlPostParm, m_toneMax) == 0x0008, "");
static_assert(offsetof(DrPixlPostParm, m_toneMin) == 0x000c, "");
static_assert(offsetof(DrPixlPostParm, m_toneRatio) == 0x0010, "");
static_assert(offsetof(DrPixlPostParm, m_toneRatioLast) == 0x0014, "");
static_assert(offsetof(DrPixlPostParm, m_toneBlmMax) == 0x0018, "");
static_assert(offsetof(DrPixlPostParm, m_toneBlmMin) == 0x001c, "");
static_assert(offsetof(DrPixlPostParm, m_toneBlmRatio) == 0x0020, "");
static_assert(offsetof(DrPixlPostParm, unknown48a) == 0x048a, "");
static_assert(offsetof(DrPixlPostParm, unknown1104) == 0x1104, "");
static_assert(offsetof(DrPixlPostParm, m_toneBlmRatioLast) == 0x0024, "");
static_assert(offsetof(DrPixlPostParm, unknown28) == 0x0028, "");
static_assert(offsetof(DrPixlPostParm, unknown2c) == 0x002c, "");
static_assert(offsetof(DrPixlPostParm, m_bloomOn) == 0x003c, "");
static_assert(offsetof(DrPixlPostParm, unknown3d) == 0x003d, "");
static_assert(offsetof(DrPixlPostParm, m_lensFlare) == 0x003e, "");
static_assert(offsetof(DrPixlPostParm, m_borderBlmSub) == 0x0040, "");
static_assert(offsetof(DrPixlPostParm, m_borderBlmMul) == 0x0044, "");
static_assert(offsetof(DrPixlPostParm, m_borderBlmSecSub) == 0x0048, "");
static_assert(offsetof(DrPixlPostParm, m_borderBlmSecMul) == 0x004c, "");
static_assert(offsetof(DrPixlPostParm, unknown30) == 0x0030, "");
static_assert(offsetof(DrPixlPostParm, m_borderBlmMax) == 0x0050, "");
static_assert(offsetof(DrPixlPostParm, m_blmWeight) == 0x0054, "");
static_assert(offsetof(DrPixlPostParm, m_blmStr) == 0x007c, "");
static_assert(offsetof(DrPixlPostParm, unknownc0) == 0x00c0, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensSub) == 0x00c8, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensMul) == 0x00cc, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensMax) == 0x00d0, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensRot) == 0x00d4, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensWeight) == 0x00d8, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensDecay) == 0x00dc, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensStrength) == 0x00e0, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensParmMax) == 0x00e4, "");
static_assert(offsetof(DrPixlPostParm, m_blmLensUVDecay) == 0x00e8, "");
static_assert(offsetof(DrPixlPostParm, m_godRay) == 0x00ec, "");
static_assert(offsetof(DrPixlPostParm, m_godRayWeight) == 0x00f0, "");
static_assert(offsetof(DrPixlPostParm, m_godRayDecay) == 0x00f4, "");
static_assert(offsetof(DrPixlPostParm, m_godRayStrength) == 0x00f8, "");
static_assert(offsetof(DrPixlPostParm, m_AAOn) == 0x00fc, "");
static_assert(offsetof(DrPixlPostParm, m_aAEdgeSharpness) == 0x0100, "");
static_assert(offsetof(DrPixlPostParm, unknown114) == 0x0114, "");
static_assert(offsetof(DrPixlPostParm, unknown12c) == 0x012c, "");
static_assert(offsetof(DrPixlPostParm, unknown144) == 0x0144, "");
static_assert(offsetof(DrPixlPostParm, unknown148) == 0x0148, "");
static_assert(offsetof(DrPixlPostParm, unknown14c) == 0x014c, "");
static_assert(offsetof(DrPixlPostParm, unknown150) == 0x0150, "");
static_assert(offsetof(DrPixlPostParm, unknown154) == 0x0154, "");
static_assert(offsetof(DrPixlPostParm, unknown158) == 0x0158, "");
static_assert(offsetof(DrPixlPostParm, unknown160) == 0x0160, "");
static_assert(offsetof(DrPixlPostParm, unknown16c) == 0x016c, "");
static_assert(offsetof(DrPixlPostParm, unknown174) == 0x0174, "");
static_assert(offsetof(DrPixlPostParm, unknown175) == 0x0175, "");
static_assert(offsetof(DrPixlPostParm, unknown178) == 0x0178, "");
static_assert(offsetof(DrPixlPostParm, unknown17c) == 0x017c, "");
static_assert(offsetof(DrPixlPostParm, unknown180) == 0x0180, "");
static_assert(offsetof(DrPixlPostParm, unknown184) == 0x0184, "");
static_assert(offsetof(DrPixlPostParm, unknown188) == 0x0188, "");
static_assert(offsetof(DrPixlPostParm, unknown190) == 0x0190, "");
static_assert(offsetof(DrPixlPostParm, m_aAEdgeThreshold) == 0x0104, "");
static_assert(offsetof(DrPixlPostParm, m_aAEdgeThresholdMin) == 0x0108, "");
static_assert(offsetof(DrPixlPostParm, m_aAEdgeRanges) == 0x010c, "");
static_assert(offsetof(DrPixlPostParm, m_TMAAOn) == 0x0111, "");
static_assert(offsetof(DrPixlPostParm, unknown16d) == 0x016d, "");
static_assert(offsetof(DrPixlPostParm, unknown16e) == 0x016e, "");
static_assert(offsetof(DrPixlPostParm, m_sSAO) == 0x0194, "");
static_assert(offsetof(DrPixlPostParm, m_sSAOBlurStr) == 0x019c, "");
static_assert(offsetof(DrPixlPostParm, unknown1ca) == 0x01ca, "");
static_assert(offsetof(DrPixlPostParm, unknown1cc) == 0x01cc, "");
static_assert(offsetof(DrPixlPostParm, unknown1cd) == 0x01cd, "");
static_assert(offsetof(DrPixlPostParm, m_appBlur) == 0x01ce, "");
static_assert(offsetof(DrPixlPostParm, unknown1cf) == 0x01cf, "");
static_assert(offsetof(DrPixlPostParm, m_spBlur) == 0x01d0, "");
static_assert(offsetof(DrPixlPostParm, unknown1d4) == 0x01d4, "");
static_assert(offsetof(DrPixlPostParm, unknown1d8) == 0x01d8, "");
static_assert(offsetof(DrPixlPostParm, unknown1e0) == 0x01e0, "");
static_assert(offsetof(DrPixlPostParm, unknown1e4) == 0x01e4, "");
static_assert(offsetof(DrPixlPostParm, unknown1e8) == 0x01e8, "");
static_assert(offsetof(DrPixlPostParm, unknown1ec) == 0x01ec, "");
static_assert(offsetof(DrPixlPostParm, m_blurSpParm) == 0x01f0, "");
static_assert(offsetof(DrPixlPostParm, unknown1f4) == 0x01f4, "");
static_assert(offsetof(DrPixlPostParm, unknown1f8) == 0x01f8, "");
static_assert(offsetof(DrPixlPostParm, m_motBlur2) == 0x01fc, "");
static_assert(offsetof(DrPixlPostParm, unknown200) == 0x0200, "");
static_assert(offsetof(DrPixlPostParm, unknown204) == 0x0204, "");
static_assert(offsetof(DrPixlPostParm, unknown208) == 0x0208, "");
static_assert(offsetof(DrPixlPostParm, unknown20c) == 0x020c, "");
static_assert(offsetof(DrPixlPostParm, unknown210) == 0x0210, "");
static_assert(offsetof(DrPixlPostParm, unknown214) == 0x0214, "");
static_assert(offsetof(DrPixlPostParm, unknown218) == 0x0218, "");
static_assert(offsetof(DrPixlPostParm, unknown219) == 0x0219, "");
static_assert(offsetof(DrPixlPostParm, m_dofHLvMode) == 0x021a, "");
static_assert(offsetof(DrPixlPostParm, unknown21b) == 0x021b, "");
static_assert(offsetof(DrPixlPostParm, m_dOFAutoFocus) == 0x021c, "");
static_assert(offsetof(DrPixlPostParm, m_DOFAutoFocusDebug) == 0x021e, "");
static_assert(offsetof(DrPixlPostParm, m_doFPixlRatio) == 0x0220, "");
static_assert(offsetof(DrPixlPostParm, m_doFDistance) == 0x0224, "");
static_assert(offsetof(DrPixlPostParm, m_doFRange) == 0x0228, "");
static_assert(offsetof(DrPixlPostParm, m_doFStrength) == 0x022c, "");
static_assert(offsetof(DrPixlPostParm, m_doFLens) == 0x0230, "");
static_assert(offsetof(DrPixlPostParm, m_doFBlend) == 0x0234, "");
static_assert(offsetof(DrPixlPostParm, m_dofPixlLv) == 0x0238, "");
static_assert(offsetof(DrPixlPostParm, m_dOFFocusNum) == 0x023c, "");
static_assert(offsetof(DrPixlPostParm, unknown240) == 0x0240, "");
static_assert(offsetof(DrPixlPostParm, m_dispGlobalIBLTex) == 0x0248, "");
static_assert(offsetof(DrPixlPostParm, unknown24c) == 0x024c, "");
static_assert(offsetof(DrPixlPostParm, unknown269) == 0x0269, "");
static_assert(offsetof(DrPixlPostParm, m_colTblOn) == 0x026a, "");
static_assert(offsetof(DrPixlPostParm, unknown26c) == 0x026c, "");
static_assert(offsetof(DrPixlPostParm, unknown278) == 0x0278, "");
static_assert(offsetof(DrPixlPostParm, unknown28c) == 0x028c, "");
static_assert(offsetof(DrPixlPostParm, unknown294) == 0x0294, "");
static_assert(offsetof(DrPixlPostParm, unknown298) == 0x0298, "");
static_assert(offsetof(DrPixlPostParm, m_colorFilterFrm) == 0x0270, "");
static_assert(offsetof(DrPixlPostParm, m_colorFilterTransZ) == 0x0274, "");
static_assert(offsetof(DrPixlPostParm, unknown2a0) == 0x02a0, "");
static_assert(offsetof(DrPixlPostParm, unknown2fc) == 0x02fc, "");
static_assert(offsetof(DrPixlPostParm, unknown106a) == 0x106a, "");
static_assert(offsetof(DrPixlPostParm, unknownb8) == 0x00b8, "");
static_assert(offsetof(DrPixlPostParm, unknown2c4) == 0x02c4, "");
static_assert(offsetof(DrPixlPostParm, unknown2cc) == 0x02cc, "");
static_assert(offsetof(DrPixlPostParm, unknown2d0) == 0x02d0, "");
static_assert(offsetof(DrPixlPostParm, m_defferedColor) == 0x0304, "");
static_assert(offsetof(DrPixlPostParm, unknown310) == 0x0310, "");
static_assert(offsetof(DrPixlPostParm, unknown313) == 0x0313, "");
static_assert(offsetof(DrPixlPostParm, unknown31d) == 0x031d, "");
static_assert(offsetof(DrPixlPostParm, unknown320) == 0x0320, "");
static_assert(offsetof(DrPixlPostParm, m_shadowStr) == 0x0360, "");
static_assert(offsetof(DrPixlPostParm, unknown364) == 0x0364, "");
static_assert(offsetof(DrPixlPostParm::unknown001, m_shadowChacheAngle) == 0x18, "");
static_assert(sizeof(DrPixlPostParm::unknown001) == 0x40, "");
static_assert(offsetof(DrPixlPostParm, m_rainDropOn) == 0x03b8, "");
static_assert(offsetof(DrPixlPostParm, m_shwRaytrace) == 0x0460, "");
static_assert(offsetof(DrPixlPostParm, unknown480) == 0x0480, "");
static_assert(offsetof(DrPixlPostParm, unknown484) == 0x0484, "");
static_assert(offsetof(DrPixlPostParm, unknown464) == 0x0464, "");
static_assert(offsetof(DrPixlPostParm, unknown468) == 0x0468, "");
static_assert(offsetof(DrPixlPostParm, unknown46c) == 0x046c, "");
static_assert(offsetof(DrPixlPostParm, m_specularStr) == 0x0470, "");
static_assert(offsetof(DrPixlPostParm, m_gBuffDebug) == 0x0488, "");
static_assert(offsetof(DrPixlPostParm, unknown489) == 0x0489, "");
static_assert(offsetof(DrPixlPostParm, m_glassBr) == 0x04d0, "");
static_assert(offsetof(DrPixlPostParm, unknown4d4) == 0x04d4, "");
static_assert(offsetof(DrPixlPostParm, unknown4e4) == 0x04e4, "");
static_assert(offsetof(DrPixlPostParm, unknown4e8) == 0x04e8, "");
static_assert(offsetof(DrPixlPostParm, unknown4ec) == 0x04ec, "");
static_assert(offsetof(DrPixlPostParm, unknown514) == 0x0514, "");
static_assert(offsetof(DrPixlPostParm, unknownf54) == 0x0f54, "");
static_assert(offsetof(DrPixlPostParm, unknownf58) == 0x0f58, "");
static_assert(offsetof(DrPixlPostParm, unknownf5c) == 0x0f5c, "");
static_assert(offsetof(DrPixlPostParm, unknownf60) == 0x0f60, "");
static_assert(offsetof(DrPixlPostParm, unknownf64) == 0x0f64, "");
static_assert(offsetof(DrPixlPostParm, unknownf72) == 0x0f72, "");
static_assert(offsetof(DrPixlPostParm, unknownf71) == 0x0f71, "");
static_assert(offsetof(DrPixlPostParm, unknownf74) == 0x0f74, "");
static_assert(offsetof(DrPixlPostParm, unknownf73) == 0x0f73, "");
static_assert(offsetof(DrPixlPostParm, unknownf94) == 0x0f94, "");
static_assert(offsetof(DrPixlPostParm, unknownf88) == 0x0f88, "");
static_assert(offsetof(DrPixlPostParm, unknownfa0) == 0x0fa0, "");
static_assert(offsetof(DrPixlPostParm, unknownfa4) == 0x0fa4, "");
static_assert(offsetof(DrPixlPostParm, unknownfb0) == 0x0fb0, "");
static_assert(offsetof(DrPixlPostParm, unknownf78) == 0x0f78, "");
static_assert(offsetof(DrPixlPostParm, unknownf7c) == 0x0f7c, "");
static_assert(offsetof(DrPixlPostParm, unknownf80) == 0x0f80, "");
static_assert(offsetof(DrPixlPostParm, unknownf84) == 0x0f84, "");
static_assert(offsetof(DrPixlPostParm, unknownfb1) == 0x0fb1, "");
static_assert(offsetof(DrPixlPostParm, m_reduction) == 0x0fb2, "");
static_assert(offsetof(DrPixlPostParm, unknownfb3) == 0x0fb3, "");
static_assert(offsetof(DrPixlPostParm, unknownfb4) == 0x0fb4, "");
static_assert(offsetof(DrPixlPostParm, unknownfdc) == 0x0fdc, "");
static_assert(offsetof(DrPixlPostParm, unknownfd4) == 0x0fd4, "");
static_assert(offsetof(DrPixlPostParm, unknownfd8) == 0x0fd8, "");
static_assert(offsetof(DrPixlPostParm, unknownfe8) == 0x0fe8, "");
static_assert(offsetof(DrPixlPostParm, unknownfea) == 0x0fea, "");
static_assert(offsetof(DrPixlPostParm, unknown1100) == 0x1100, "");
static_assert(offsetof(DrPixlPostParm, m_reductionScX) == 0x0fb8, "");
static_assert(offsetof(DrPixlPostParm, m_reductionScY) == 0x0fbc, "");
static_assert(offsetof(DrPixlPostParm, unknownfc0) == 0x0fc0, "");
static_assert(offsetof(DrPixlPostParm, unknownfc8) == 0x0fc8, "");
static_assert(offsetof(DrPixlPostParm, unknownfcc) == 0x0fcc, "");
static_assert(offsetof(DrPixlPostParm, unknownfd0) == 0x0fd0, "");
static_assert(offsetof(DrPixlPostParm, unknownff0) == 0x0ff0, "");
static_assert(offsetof(DrPixlPostParm, unknown1000) == 0x1000, "");
static_assert(offsetof(DrPixlPostParm, unknown1008) == 0x1008, "");
static_assert(offsetof(DrPixlPostParm, unknown1010) == 0x1010, "");
static_assert(offsetof(DrPixlPostParm, unknown101c) == 0x101c, "");
static_assert(offsetof(DrPixlPostParm, unknown1024) == 0x1024, "");
static_assert(offsetof(DrPixlPostParm, unknown1025) == 0x1025, "");
static_assert(offsetof(DrPixlPostParm, unknown1027) == 0x1027, "");
static_assert(offsetof(DrPixlPostParm, unknown1028) == 0x1028, "");
static_assert(offsetof(DrPixlPostParm, unknown102c) == 0x102c, "");
static_assert(offsetof(DrPixlPostParm, unknown103c) == 0x103c, "");
static_assert(offsetof(DrPixlPostParm, unknown103d) == 0x103d, "");
static_assert(offsetof(DrPixlPostParm, m_charDirShadow) == 0x103e, "");
static_assert(offsetof(DrPixlPostParm, unknown1048) == 0x1048, "");
static_assert(offsetof(DrPixlPostParm, unknown104c) == 0x104c, "");
static_assert(offsetof(DrPixlPostParm, unknown105f) == 0x105f, "");
static_assert(offsetof(DrPixlPostParm, unknown1060) == 0x1060, "");
static_assert(offsetof(DrPixlPostParm, unknown1061) == 0x1061, "");
static_assert(offsetof(DrPixlPostParm, unknown1064) == 0x1064, "");
static_assert(offsetof(DrPixlPostParm, unknown1074) == 0x1074, "");
static_assert(offsetof(DrPixlPostParm, unknown1078) == 0x1078, "");
static_assert(offsetof(DrPixlPostParm, m_lightNum) == 0x107c, "");
static_assert(offsetof(DrPixlPostParm, m_inOut) == 0x1080, "");
static_assert(offsetof(DrPixlPostParm, m_weather) == 0x1084, "");
static_assert(offsetof(DrPixlPostParm, m_weatherFrame) == 0x1088, "");
static_assert(offsetof(DrPixlPostParm, unknown1090) == 0x1090, "");
static_assert(offsetof(DrPixlPostParm, unknown1098) == 0x1098, "");
static_assert(offsetof(DrPixlPostParm, unknown10a0) == 0x10a0, "");
static_assert(offsetof(DrPixlPostParm, unknown10c0) == 0x10c0, "");
static_assert(offsetof(DrPixlPostParm, unknown10d4) == 0x10d4, "");
static_assert(offsetof(DrPixlPostParm, unknown10dc) == 0x10dc, "");
static_assert(offsetof(DrPixlPostParm, unknown10e0) == 0x10e0, "");
static_assert(offsetof(DrPixlPostParm, unknown10fc) == 0x10fc, "");
static_assert(offsetof(DrPixlPostParm, unknown10fd) == 0x10fd, "");
static_assert(offsetof(DrPixlPostParm, m_dispReduction) == 0x10fe, "");
static_assert(offsetof(DrPixlPostParm, unknown1105) == 0x1105, "");
static_assert(sizeof(DrPixlPostParm) == 0x1110, "");
static_assert(sizeof(DrPixlPostParm::stRainDropLayerInfo) == 0x14, "");

} // namespace ml
