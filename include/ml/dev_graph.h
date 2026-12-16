#pragma once
#include <stddef.h>

#include "ml/dev_base.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "types.h"

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

class CriticalSection;
class DevGraphCB;
class DevGraphQue;
class GraphQue;
class WorkObj;

enum FONT_STYLE : int {
  FONT_STYLE_UNKNOWN_0 = 0, // Inferred role: normal; original name unknown.
};

enum DevGraphModeType {};

enum RCB : int {
  RCB_UNKNOWN_0 = 0,
  RCB_UNKNOWN_1 = 1,
  RCB_UNKNOWN_2 = 2,
  RCB_UNKNOWN_3 = 3,
  RCB_UNKNOWN_4 = 4,
};

enum RSTAT : int {
  RSTAT_UNKNOWN_0 = 0, // Inferred role: rendering, the state DevGraphNx::renderBeginSys sets; original name unknown.
  RSTAT_UNKNOWN_1 = 1,
  RSTAT_UNKNOWN_2 = 2,
};

namespace dg {

extern s32 s_nVSync;
extern s32 s_nVSyncOld;
extern bool s_bIgnore;
extern DevGraphModeType s_eGraphMode;

CriticalSection &getCriticalSection();

} // namespace dg

class DevGraph : public DevBase, public mm::mtl::PtrSingleton<DevGraph> {
public:
  DevGraph(const char *name, WorkObj *parent);
  ~DevGraph() override {}
  static void fontDraw(s16 x, s16 y, f32 scaleX, f32 scaleY, const char *text, const mm::Col4 *color, const mm::Col4 *backColor, bool isShadow);
  static u32 fontGetWidth(const char *text, FONT_STYLE style, f32 scale);
  static u32 fontGetHeight(FONT_STYLE style, f32 scale);
  static bool isIgnore();
  static void setIgnore(bool isIgnore);
  static void setRenderMode(DevGraphModeType mode);
  static DevGraphModeType getRenderMode();
  static void grSetViewport(const mm::Rect<int> &viewport, int index);
  static void grSetScissor(const mm::Rect<int> &scissor);
  static void setViewport(const mm::Rect<int> *viewport, const mm::Rect<int> *scissor, const mm::Rect<int> *renderRect);
  static void grClearScreen();
  static void grSetClearCol(const mm::Col4 &color);
  static void grSetDoubleSide(bool isDoubleSide);
  static void grSetZMode(bool isTest, bool isWrite);
  static void grSetAlphaBlend(bool isBlend);
  static void grInitContext();
  static void grFlushViewport();
  static int getRootWidth();
  static int getRootHeight();
  static void setMemPoolMemHandle(mtl::ALLOC_HANDLE handle);
  static void setMemPoolBuffer(void *buffer, u32 size);
  static void releaseMemPoolMemHandle(mtl::ALLOC_HANDLE handle);
  static void releaseMemPoolBuffer(void *buffer);
  static void cmdOpenDisplayList(u32 size);
  static void cmdCloseDisplayList();
  static void cmdAddCreatedList(void *list, u32 size);
  static void cmdSuspendDisplayList(bool isSuspend, bool isFlush);
  static void *cmdGetCurrentAdr();
  static void *cmdAllocBuf(u32 size, u32 alignment);
  static u32 cmdGetRemainSize();
  static void cmdExecDisplayList();
  static void cmdAddDisplayList(void *list, u32 size, u32 flags);
  static bool cmdIsOpenDisplayList();
  static void pushRect(const mm::Rect<int> &viewport, const mm::Rect<int> &scissor, const mm::Rect<int> &renderRect, bool isFlush);
  static void popRect();
  static void getPers(mm::Mat44 &matrix, f32 fovy, f32 near, f32 far);
  static void getOrtho(mm::Mat44 &matrix);
  static f32 getAspect();
  static const mm::Rect<int> &getViewport();
  static const mm::Rect<int> &getRenderPort();
  static int getRenderW();
  static int getRenderH();
  static f32 getScreenScaleW();
  static f32 getVSyncSec();
  static f32 getFrameSyncSec();
  static int getVSync();
  static f32 getMicro2FrameRatio(u32 micro);
  static void setEnableFrustum(bool isEnable);
  static bool getEnableFrustum();
  static void setFrustumPort(const mm::Rect<int> &port);
  static const mm::Rect<int> &getFrustumPort();
  static void renderBegin();
  static void renderEnd();
  static void renderSync();
  static bool entryCb(DevGraphCB *callback);
  static bool removeCb(DevGraphCB *callback);
  static void resetSize(s16 width, s16 height);
  static f32 getCost();
  static DevGraphQue *getGraphQue();
  static bool isInitialized();
  static void setVSync(int vsync);
  static void cb(RCB type);
  static void setRenderState(RSTAT state);
  static RSTAT getRenderState();
  void wkStandby() override;
  void wkUpdate() override;
  void wkTail() override;
  bool wkStandbyLogin() override;
  bool wkStandbyLogout() override;
  static void setFrameSpd(f32 speed);
  static void addOuterRender(void (*render)());
  static void removeOuterRender(void (*render)());
  static void createGraphDeveice();
  virtual void cmdAddDisplayListFast(void *list, u32 size, u32 flags);
  virtual void grSetViewportSys(const mm::Rect<int> &viewport, int index) = 0;
  virtual void grSetScissorSys(const mm::Rect<int> &scissor) = 0;
  virtual void grInitContextSys();
  virtual void getPersSys(mm::Mat44 &matrix, f32 fovy, f32 near, f32 far) = 0;
  virtual void getOrthoSys(mm::Mat44 &matrix) = 0;
  virtual int getRootWidthSys() = 0;
  virtual int getRootHeightSys() = 0;
  virtual f32 getScreenScaleWSys() = 0;
  virtual f32 getVSyncSecSys() const = 0;
  virtual void renderBeginSys() = 0;
  virtual void renderEndSys() = 0;
  virtual void renderSyncSys() = 0;
  virtual void resetSizeSys(s16 width, s16 height) = 0;
  virtual void fontDrawSys(s16 x, s16 y, f32 scaleX, f32 scaleY, const char *text, const mm::Col4 *color, bool isShadow) = 0;
  virtual u32 fontGetWidthSys(const char *text, FONT_STYLE style, f32 scale) = 0;
  virtual u32 fontGetHeightSys(FONT_STYLE style, f32 scale) = 0;
  virtual f32 getCostSys() const = 0;
  virtual void cmdExecDisplayListSys();
  virtual void cmdAddDisplayListSys(void *list, u32 size, u32 flags);
  virtual void cmdSetupDisplayListSys();
  virtual void cmdTermDisplayListSys();
  virtual void *cmdOpenDisplayListSys(u32 size, bool isSuspend, bool isFlush);
  virtual bool cmdCloseDisplayListSys(bool isFlush);
  virtual void cmdAddCreatedListSys(void *list, u32 size);
  virtual void cmdSuspendDisplayListSys(bool isSuspend, bool isFlush);
  virtual void *cmdGetCurrentAdrSys();
  virtual u32 cmdGetRemainSizeSys() const;
  virtual void *cmdAllocSys(u32 size, u32 alignment);
  virtual void *cmdAlignSys(u32 alignment);
  virtual void *cmdAddOfsSys(u32 offset);
  virtual bool cmdIsOpenDisplayListSys() const;

  reslist<DevGraphCB *> unknown1b8; // Inferred role: graph callbacks; original member name unknown.
  mm::Rect<int> unknown1f8;         // Inferred role: root rect, set with the other rects in wkStandbyLogin; original member name unknown.
  mm::Rect<int> m_viewport;
  mm::Rect<int> m_renderPort;
  // Inferred role: render rect; wkStandbyLogin (0x7100713f30) builds it whole like its neighbours, setViewport copies the size of
  // m_renderPort into it, getRenderW and getRenderH read its size. Original member name unknown.
  mm::Rect<int> unknown228;
  mm::Rect<int> m_frustumPort;
  u8 _248[0x310 - 0x248];
  bool m_enableFrustum;
  u8 _311[0x314 - 0x311];
  RSTAT unknown314;    // Inferred role: render state; original member name unknown.
  mm::Col4 unknown318; // Inferred role: clear col; original member name unknown.
  f32 unknown328;      // Inferred role: clear depth; original member name unknown.
  u8 _32c[0x330 - 0x32c];
  DevGraphQue *m_graphQue;
  GraphQue *unknown338; // Inferred role: display list que; original member name unknown.
  void *unknown340;     // Inferred role: unknown, cleared by the constructor and wkStandbyLogout; original member name unknown.
  f32 unknown348;       // Inferred role: frame spd; original member name unknown.
  u8 _34c[0x350 - 0x34c];
  void (*unknown350[4])(); // Inferred role: outer renders; original member name unknown.
};

static_assert(offsetof(DevGraph, unknown1b8) == 0x1b8, "");
static_assert(offsetof(DevGraph, unknown1f8) == 0x1f8, "");
static_assert(offsetof(DevGraph, m_viewport) == 0x208, "");
static_assert(offsetof(DevGraph, unknown228) == 0x228, "");
static_assert(offsetof(DevGraph, m_frustumPort) == 0x238, "");
static_assert(offsetof(DevGraph, m_enableFrustum) == 0x310, "");
static_assert(offsetof(DevGraph, unknown314) == 0x314, "");
static_assert(offsetof(DevGraph, unknown318) == 0x318, "");
static_assert(offsetof(DevGraph, m_graphQue) == 0x330, "");
static_assert(offsetof(DevGraph, unknown338) == 0x338, "");
static_assert(offsetof(DevGraph, unknown340) == 0x340, "");
static_assert(offsetof(DevGraph, unknown348) == 0x348, "");
static_assert(offsetof(DevGraph, unknown350) == 0x350, "");

class GraphQue {
public:
  GraphQue(DevGraphQue *owner) : m_devGraphQue(owner), unknown20(0), unknown28(nullptr), unknown30(nullptr), unknown38(0), unknown40(0), unknown48(0) {
    unknown10[0] = nullptr;
    unknown10[1] = nullptr;
  }
  virtual ~GraphQue() {
    if (unknown10[0] != nullptr) {
      mtl::MemManager::deallocate(unknown10[0], 0, false);
      unknown10[0] = nullptr;
    }
  }

  // Inferred role: restarts writing at the start of the buffer of the current view; original name unknown.
  void unknown001();

  // Inferred role: allocates the double buffers of the given size; original name unknown.
  void unknown002(u32 size);

  DevGraphQue *m_devGraphQue; // Inferred role: owner; original member name unknown.
  u8 *unknown10[2];           // Inferred role: double buffers; original member name unknown.
  u32 unknown20;              // Inferred role: buffer size; original member name unknown.
  u8 _24[0x28 - 0x24];
  u8 *unknown28; // Inferred role: write start; original member name unknown.
  u8 *unknown30; // Inferred role: write end; original member name unknown.
  u16 unknown38; // Inferred role: write count; original member name unknown.
  u8 _3a[0x40 - 0x3a];
  u64 unknown40; // Inferred role: write size; original member name unknown.
  u32 unknown48; // Inferred role: write flags; original member name unknown.
};

static_assert(offsetof(GraphQue, m_devGraphQue) == 0x08, "");
static_assert(offsetof(GraphQue, unknown10) == 0x10, "");
static_assert(offsetof(GraphQue, unknown20) == 0x20, "");
static_assert(offsetof(GraphQue, unknown28) == 0x28, "");
static_assert(offsetof(GraphQue, unknown30) == 0x30, "");
static_assert(offsetof(GraphQue, unknown38) == 0x38, "");
static_assert(offsetof(GraphQue, unknown40) == 0x40, "");
static_assert(offsetof(GraphQue, unknown48) == 0x48, "");

class DevGraphQue {
public:
  DevGraphQue();
  ~DevGraphQue();
  u32 getEven();
  bool getOdd();
  void flushViewport();
  void pushRect(const mm::Rect<int> &viewport, const mm::Rect<int> &scissor, const mm::Rect<int> &renderRect, bool isFlush);
  void popRect();
  void pushWholeRect(const mm::Rect<int> &rect, bool isFlush);
  mm::Rect<int> &getViewport();
  mm::Rect<int> &getRenderRect();
  GraphQue *createQue(u32 size);
  bool entryQue(GraphQue *que);
  bool removeQue(GraphQue *que);
  void swap();

  u32 m_even; // Inferred role: view; named after the game accessor ml::DevGraphQue::getEven.
  u8 _04[0x08 - 0x04];
  reslist<GraphQue *> unknown08;                     // Inferred role: que list; original member name unknown.
  bool unknown48;                                    // Inferred role: cleared by the constructor; original member name unknown.
  f32 unknown4c;                                     // Inferred role: 100.0f from the constructor; original member name unknown.
  f32 unknown50;                                     // Inferred role: 0.1f from the constructor; original member name unknown.
  f32 unknown54;                                     // Inferred role: 30.0f from the constructor; original member name unknown.
  mm::mtl::FixedQueue<mm::Rect<int>, 32> unknown58;  // Inferred role: viewport stack; original member name unknown.
  mm::mtl::FixedQueue<mm::Rect<int>, 32> unknown268; // Inferred role: scissor stack; original member name unknown.
  mm::mtl::FixedQueue<mm::Rect<int>, 32> unknown478; // Inferred role: render rect stack; original member name unknown.
};

static_assert(offsetof(DevGraphQue, unknown08) == 0x08, "");
static_assert(offsetof(DevGraphQue, unknown48) == 0x48, "");
static_assert(offsetof(DevGraphQue, unknown4c) == 0x4c, "");
static_assert(offsetof(DevGraphQue, unknown50) == 0x50, "");
static_assert(offsetof(DevGraphQue, unknown54) == 0x54, "");
static_assert(offsetof(DevGraphQue, unknown58) == 0x58, "");
static_assert(offsetof(DevGraphQue, unknown268) == 0x268, "");
static_assert(offsetof(DevGraphQue, unknown478) == 0x478, "");

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Pushes one rect as viewport and scissor, with a render rect of the same size at the origin. The DevGraphQue constructor (1.0.0: 0x7100714a14, 92 instructions) builds the root rect at sp+0x10 and
// the render rect at sp+0x20 (0x7100714af0-0x7100714afc), a slot it reuses after the call (str w8, [sp, #0x20] at 0x7100714b28): the render rect is the stack object of an inlined callee.
// DevGraphQue::popRect (0x71007133e0, not matched) holds the same call with true (0x71007134a0-0x71007134c4).
// Forms tried without the helper, written in the constructor, all 92 instructions with the two rects in other stack slots unless said: the render rect as a temporary argument, as a named local
// after the root rect, as a named local before it (both built from width and height locals), in a block of its own, both rects in one block (three orders), the root rect copied from the render
// rect, three temporaries (94). One form matches, a block that declares the render rect first and assigns it after the root rect is built: it needs that declaration order only to choose the
// stack slot, the same block with the render rect initialised where it is declared does not match. A helper that also builds the root rect does not match either.
inline void DevGraphQue::pushWholeRect(const mm::Rect<int> &rect, bool isFlush) { pushRect(rect, rect, mm::Rect<int>(0, 0, rect.width, rect.height), isFlush); }

inline void GraphQue::unknown001() {
  unknown28 = unknown10[m_devGraphQue->m_even];
  unknown30 = unknown28 + unknown20;
  unknown38 = 0;
  unknown40 = 0;
  unknown48 = 0;
}

inline void GraphQue::unknown002(u32 size) {
  unknown10[0] = static_cast<u8 *>(mtl::MemManager::allocate(MlMem::getProductMem(), size * 2, 0x20, false, "no name", 0));
  unknown20 = size;
  unknown10[1] = unknown10[0] + size;
  unknown001();
}

} // namespace ml
