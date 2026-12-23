#pragma once
#include <stddef.h>

#include "types.h"

namespace grlib {
class CGLibDblUniformBlock;
class CGLibDepthTarget;
class CGLibRenderArrayCubeMap;
class CGLibRenderTarget;
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {
class DrMan;
class DrPixlDeferred;
class DrPixlOccQuery;
class DrPixlPostMan;
class DrPixlRenderTarget;
class DrPixlShadowCacheMan;
class DrPixlShadowMan;

struct wkPixlManRes {
  DrPixlRenderTarget *unknown00[19][2];       // Inferred role: pixl objs; original member name unknown.
  DrPixlRenderTarget *unknown130;             // Inferred role: color buff; original member name unknown.
  DrPixlRenderTarget *unknown138;             // Inferred role: active color buff; original member name unknown.
  DrPixlRenderTarget *unknown140;             // Inferred role: hdr buff; original member name unknown.
  DrPixlRenderTarget *m_backFaceDepthTexture; // Inferred role: back face depth texture; named after the game accessor ml::DrPixlMan::getBackFaceDepthTexture.
  DrPixlRenderTarget *unknown150;             // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown158;             // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown160;             // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown168;             // Inferred role: render target; original member name unknown.
  DrPixlDeferred *m_drPixlDeferred;           // Inferred role: deferred; original member name unknown.
  DrPixlShadowMan *m_drPixlShadowMan;         // Inferred role: shadow man; original member name unknown.
  DrPixlPostMan *m_drPixlPostMan;             // Inferred role: post man; original member name unknown.
  f32 unknown188;                             // Inferred role: tone strength, first value of setToneStr; original member name unknown.
  f32 unknown18c; // Inferred role: second tone value, sent with the tone strength by DrPixlPostObjBloom::calculateDownScaleImpl; original member name unknown. `str s1, [x8, #0x18c]` in
                  // DrPixlMan::setToneStr 0x710083df60; also read as the high half of the 64-bit load at 0x7100854524.
  f32 unknown190; // Inferred role: third value of setToneStr; original member name unknown. `str s2, [x8, #0x190]` in DrPixlMan::setToneStr 0x710083df60.
  f32 unknown194; // Inferred role: tone ave min; original member name unknown.
  f32 unknown198; // Inferred role: tone ave max; original member name unknown.
  f32 unknown19c; // Inferred role: tone value computed by setToneStr from the post parm (clamped); original member name unknown. `str w8, [x9, #0x19c]` in 0x710083df60.
  grlib::CGLibDepthTarget *unknown1a0[2]; // Inferred role: depth objs; original member name unknown.
  grlib::CGLibDepthTarget *unknown1b0;    // Inferred role: separate trans depth object; original member name unknown.
  grlib::CGLibDepthTarget *unknown1b8;    // Inferred role: light depth object; original member name unknown.
  grlib::CGLibDepthTarget *unknown1c0;    // Inferred role: quarter size depth object; original member name unknown.
  f32 unknown1c8;                         // Inferred role: width of the color buffers set by calcColorBuffer; original member name unknown.
  f32 unknown1cc;                         // Inferred role: height of the color buffers set by calcColorBuffer; original member name unknown.
  grlib::CGLibRenderTarget *unknown1d0;   // Inferred role: main render target; original member name unknown.
  u32 unknown1d8;                         // Inferred role: flags; original member name unknown.
  bool unknown1dc;                        // Inferred role: flag cleared by beforUpdate and shared with the draw work info; original member name unknown.
  u8 _1dd[0x1e0 - 0x1dd];
  DrPixlRenderTarget *unknown1e0;             // Inferred role: render target; original member name unknown.
  DrPixlRenderTarget *unknown1e8;             // Inferred role: render target; original member name unknown.
  grlib::CGLibRenderArrayCubeMap *unknown1f0; // Inferred role: cube map array; original member name unknown.
};

static_assert(offsetof(wkPixlManRes, unknown130) == 0x130, "");
static_assert(offsetof(wkPixlManRes, m_backFaceDepthTexture) == 0x148, "");
static_assert(offsetof(wkPixlManRes, unknown150) == 0x150, "");
static_assert(offsetof(wkPixlManRes, unknown158) == 0x158, "");
static_assert(offsetof(wkPixlManRes, unknown160) == 0x160, "");
static_assert(offsetof(wkPixlManRes, unknown168) == 0x168, "");
static_assert(offsetof(wkPixlManRes, m_drPixlDeferred) == 0x170, "");
static_assert(offsetof(wkPixlManRes, m_drPixlShadowMan) == 0x178, "");
static_assert(offsetof(wkPixlManRes, m_drPixlPostMan) == 0x180, "");
static_assert(offsetof(wkPixlManRes, unknown188) == 0x188, "");
static_assert(offsetof(wkPixlManRes, unknown18c) == 0x18c, "");
static_assert(offsetof(wkPixlManRes, unknown194) == 0x194, "");
static_assert(offsetof(wkPixlManRes, unknown198) == 0x198, "");
static_assert(offsetof(wkPixlManRes, unknown1a0) == 0x1a0, "");
static_assert(offsetof(wkPixlManRes, unknown1b0) == 0x1b0, "");
static_assert(offsetof(wkPixlManRes, unknown1b8) == 0x1b8, "");
static_assert(offsetof(wkPixlManRes, unknown1c0) == 0x1c0, "");
static_assert(offsetof(wkPixlManRes, unknown190) == 0x190, "");
static_assert(offsetof(wkPixlManRes, unknown19c) == 0x19c, "");
static_assert(offsetof(wkPixlManRes, unknown1c8) == 0x1c8, "");
static_assert(offsetof(wkPixlManRes, unknown1cc) == 0x1cc, "");
static_assert(offsetof(wkPixlManRes, unknown1d0) == 0x1d0, "");
static_assert(offsetof(wkPixlManRes, unknown1d8) == 0x1d8, "");
static_assert(offsetof(wkPixlManRes, unknown1e0) == 0x1e0, "");
static_assert(offsetof(wkPixlManRes, unknown1e8) == 0x1e8, "");
static_assert(offsetof(wkPixlManRes, unknown1f0) == 0x1f0, "");
static_assert(sizeof(wkPixlManRes) == 0x1f8, "");

class DrPixlShadowObj;

class DrPixlMan {
public:
  DrPixlMan(DrMan *drMan);
  void setToneStr(f32 toneStr, f32 unknown1, f32 unknown2);
  void createColorBuffer();
  void calcColorBuffer(wkPixlManRes *res, f32 width, f32 height, f32 unknown1, f32 unknown2);
  void resetColorBuff(bool isMain);
  void releaseColorBuff();
  // Inferred role: res flag; original type name unknown.
  enum unknown001 {
    unknown001_2 = 0x2,   // Inferred role: res flag offscreen alpha render; original name unknown.
    unknown001_4 = 0x4,   // Inferred role: res flag main render target; original name unknown.
    unknown001_16 = 0x10, // Inferred role: res flag main render target allocated; original name unknown.
    unknown001_32 = 0x20, // Inferred role: res flag shadow display list; original name unknown.
  };

  void debugRender(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, bool isAlpha, bool isDepth, f32 scale, bool isFlip);
  void debugRender(int type, int x, int y, int width, int height, bool isAlpha);
  void debugDeferredRender(int type, int x, int y, int width, int height, bool isWorld);
  // Game symbol _ZN2ml9DrPixlMan13debugRender3DERKN5grlib18CGLibTextureBufferEiiiifb (0x848c8c); the parameter roles are inferred.
  void debugRender3D(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, f32 depth, bool isFlip);
  void debugRenderCube(const grlib::CGLibTextureBuffer &texture, u32 face, u32 level, bool isAlpha, int x, int y, int width, int height, bool isGamma, f32 scale);
  void debugRenderCubeArray(const grlib::CGLibTextureBuffer &texture, u32 index, u32 face, u32 level, bool isAlpha, int x, int y, int width, int height, bool isGamma, f32 scale);
  void captureMainFrameBuffer(grlib::CGLibTextureBuffer *buffer, u32 width, u32 height);
  void debugRenderCh(const grlib::CGLibTextureBuffer &texture, int x, int y, int width, int height, u32 channel);
  void debugRenderSimilarity(int x, int y, int width, int height);
  void setupGodRay();
  void lastTexRender();
  void debugIlluminanceRender();
  void endDeferredRenderTarget();
  void toneMapRender(bool isDepth);
  void gammaRender(bool isDepth);
  void offScreenAlphaRender();
  void lastRender();
  void lastUpdate();
  void debugGBuffRender();
  void debugReductionRender();
  void endSkyRenderTarget();
  void setMainViewPort();
  void resetRenderTarget();
  void endGBuffTexture();
  void setMainRenderTarget();
  void selectOpcaityBlmRenderTarget();
  grlib::CGLibTextureBuffer *getSunShadowMap();
  void selectOpcaityRenderTarget();
  DrPixlRenderTarget *getPixlObj(int type);
  grlib::CGLibDepthTarget *getDepthObj();
  grlib::CGLibTextureBuffer *getDammyWhiteTexObj();
  static DrPixlMan *get();
  void setShadowObj(DrPixlShadowObj *shadowObj);
  void setShadowDirRenderTarget(int index);
  void setupShadowUnifrom(int index);
  ~DrPixlMan();
  void clearAccumBuffer();
  void releaseColorBuffer();
  void resetLightBuffOnly();
  void createShadowParmDisplayList(wkPixlManRes *res);
  void setupCate(int cate);
  void delViewInfo(int index);
  void addViewInfo(int index, int width, int height, bool unknown1, bool unknown2);
  // Inferred role: resources of a view; original name unknown.
  wkPixlManRes &unknown070(int view) { return unknown10[view]; }
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: sets a movie texture and its mip filter. User: DrMan::beginSetup (0x71007c9c30, 768 instructions). Forms tried without the helper: the two stores written out 772; a copy
  // of the DR_MODEL_TEXTURE, a reference to it or two locals for its fields 772..776; a DrPixlMan pointer declared before the loop 765; a DrPixlMan pointer or reference declared in
  // the arm gives 768 with 8 differing rows.
  void setMovieTexture(int index, grlib::CGLibTextureBuffer *texture, bool isMip) {
    unknown808[index] = texture;
    unknown828[index] = isMip;
  }
  void updateShadowDisplayList();
  void beforUpdate(int view);
  DrPixlRenderTarget *getResponsiveAAMask();
  grlib::CGLibDepthTarget *getSeparateTransDepthObj();
  void afterUpdate(int loop);
  void displayUpdate();
  void renderEnd(int loop);
  void renderBegin(int loop);
  void selectZprepassRenderTarget();
  void selectGBuffRenderTarget();
  bool selectGBuffRenderTarget(u32 mask);
  void refractionGBuffInvalidate();
  void endGBuffRenderTarget();
  void selectDeferredRenderTarget();
  void selectRefractRenderTarget();
  void selectPrePassWrkClearRenderTarget();
  void selectGlobalIBLIndexRenderTarget();
  void endGlobalIBLIndexRenderTarget();
  void alphaRenderTarget();
  void selectLightRenderTarget();
  void selectSubtractLightRenderTarget();
  void skyRenderTarget();
  void skyVisibilityRenderTarget();
  void skyGodRayRenderTarget();
  void renderRefractionMap(bool isRefractionMap, bool isHalfMap);
  bool renderRefractionBegin();
  void renderRefractionEnd();
  void renderSkyLuminance();
  void renderSkyDome();
  void renderSkyGodRay();
  void renderRainDrop();
  void renderTMAA();
  bool isRefractionMap();
  void thicknessFirstBegin();
  DrPixlRenderTarget *getBackFaceDepthTexture();
  void thicknessFirstEnd();
  void fastDeferredRender();
  void lastDeferredRender();
  void occRenderBegin(bool isFirst);
  void occRenderEnd();
  void depCheckBegin(bool isDblDepth);
  void depCheckEnd();
  void shadowCallDirBegin();
  void shadowCallDirEnd();
  void shadowDirBegin();
  void shadowDirEnd();
  void callShadowCacheUpdate(bool isAll);
  void callShadowCacheVariance();
  void callFgShadowCacheUpdate();
  void fastRender();
  void renderDownBaseColor();
  void lastCapRender();
  void setFinalViewPort();
  void setMainSRGBRenderTarget();
  void setMainSRGBAfterRenderTarget();
  void changeColorBuff();
  void changeHDRBuff(DrPixlRenderTarget *hdrBuff);
  void setTempColorBuff();
  DrPixlRenderTarget *getTempColorBuff();
  void pixelEndMode();
  void setToneAveRange(f32 min, f32 max);
  grlib::CGLibTextureBuffer *getDammyTexObj();
  void offScreenAlphaEnd();
  void debugDeferredRenderAlbedoAndFogRatio(int x, int y, int width, int height);
  void debugDeferredRenderNormalShadow(int x, int y, int width, int height);
  DrPixlRenderTarget *getDeactivePixlObj(int type);
  DrPixlRenderTarget *getSpecIBLObj();
  DrPixlRenderTarget *getDiffIBLObj();
  grlib::CGLibDepthTarget *getDeactiveDepthObj();
  void swapPixlObj(int type);
  DrPixlRenderTarget *getBackFaceDepthTexture() const;

  f32 unknown00; // Inferred role: depth value; original member name unknown.
  u8 _004[0x008 - 0x004];
  DrMan *m_drMan;                               // Inferred role: dr man; original member name unknown.
  wkPixlManRes unknown10[4];                    // Inferred role: resources; original member name unknown.
  wkPixlManRes *unknown7f0;                     // Inferred role: res; original member name unknown.
  DrPixlOccQuery *m_drPixlOccQuery;             // Inferred role: occ query; original member name unknown.
  DrPixlShadowCacheMan *m_drPixlShadowCacheMan; // Inferred role: shadow cache man; original member name unknown.
  grlib::CGLibTextureBuffer *unknown808[4];     // Inferred role: movie textures; original member name unknown.
  u8 unknown828[4];                             // Inferred role: movie mip filters; original member name unknown.
  u8 _82c[0x830 - 0x82c];
  DrPixlRenderTarget *unknown830; // Inferred role: dammy tex; original member name unknown.
  DrPixlRenderTarget *unknown838; // Inferred role: dammy white tex; original member name unknown.
  bool unknown840;                // Inferred role: set to true by the constructor; original member name unknown.
  u8 _841[0x848 - 0x841];
  DrPixlShadowObj *m_drPixlShadowObj;      // Inferred role: shadow obj; original member name unknown.
  grlib::CGLibDblUniformBlock *unknown850; // Inferred role: shadow uniform; original member name unknown.
  u32 unknown858;                          // Inferred role: render target; original member name unknown.
  u32 unknown85c;                          // Inferred role: gbuff mask; original member name unknown.
  s32 unknown860;                          // Inferred role: cate; original member name unknown.
  u8 _864[0x9c0 - 0x864];
  grlib::CGLibRenderTarget *unknown9c0; // Inferred role: capture4 render target; original member name unknown.
};

static_assert(offsetof(DrPixlMan, unknown00) == 0x000, "");
static_assert(offsetof(DrPixlMan, m_drMan) == 0x008, "");
static_assert(offsetof(DrPixlMan, unknown10) == 0x010, "");
static_assert(offsetof(DrPixlMan, unknown7f0) == 0x7f0, "");
static_assert(offsetof(DrPixlMan, m_drPixlOccQuery) == 0x7f8, "");
static_assert(offsetof(DrPixlMan, m_drPixlShadowCacheMan) == 0x800, "");
static_assert(offsetof(DrPixlMan, unknown808) == 0x808, "");
static_assert(offsetof(DrPixlMan, unknown828) == 0x828, "");
static_assert(offsetof(DrPixlMan, unknown830) == 0x830, "");
static_assert(offsetof(DrPixlMan, m_drPixlShadowObj) == 0x848, "");
static_assert(offsetof(DrPixlMan, unknown850) == 0x850, "");
static_assert(offsetof(DrPixlMan, unknown858) == 0x858, "");
static_assert(offsetof(DrPixlMan, unknown860) == 0x860, "");
static_assert(offsetof(DrPixlMan, unknown9c0) == 0x9c0, "");

} // namespace ml
