#pragma once
#include <stddef.h>

#include "gf/event/gf_event.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/menu/gf_menu_object.h" // IWYU pragma: keep
#include "ml/fixed_size_alloc.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/singleton.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"
#include "ui/input/ui_pad_read.h"
#include "ui/ui_update_callback.h"

namespace fw {
class CommonResource;
struct UpdateInfo;
} // namespace fw

namespace layer {
class LayerBase;
} // namespace layer

namespace mm {
struct Col4;
}

namespace gf {

struct GF_OBJ_HANDLE;
struct GfSetupParam;
struct MenuCommonWindowParam;
struct SDataOption;
class GfMenuCallContext;

// Evidence: the vtable 0x7101193ed8 (D1 aliased to ui::UIPadRead::~UIPadRead at 0x71003c5c68, D0 at 0x71003c5c6c, uiGetControlPad at
// 0x71003c5bfc), stored by GfMenuManager::initialize (0x71003c0a5c) into the 8-byte object it allocates and keeps at GfMenuManager+0x40f0; the
// constructor 0x71003c0874 only clears that pointer. uiGetControlPad is not defined yet: the game's `bl` + `ret` (no tail call of
// GfGamePad::getPadPlayer) has no source form that keeps ui::UIUtil::getPadData matching (see the blockers record).
class GfMenuMnagerPadRead : public ui::UIPadRead {
public:
  const fw::PadData *uiGetControlPad() const override;
};

// Bases from the game's vtable 0x7101193ba0: PtrSingleton at 0x00, IGfEvent at 0x08, IQuestEvent at 0x10, ui::UIGameListener at 0x18 and
// ui::UIUpdateCallback at 0x20 (the non-virtual thunks adjust this by -8, -16, -24 and -32). The overrides follow the order of the primary vtable.
class GfMenuManager : public mm::mtl::PtrSingleton<GfMenuManager>, public IGfEvent, public IQuestEvent, public ui::UIGameListener, public ui::UIUpdateCallback {
public:
  enum REGION {
    REGION_UNKNOWN_0, // Inferred role: Japanese region; original enumerator name unknown.
    REGION_UNKNOWN_1, // Inferred role: US region; original enumerator name unknown.
  };

  // Inferred role: element of the object pool at 0x28; the constructor clears 512 of them in 0x4000 bytes. Members unknown.
  struct OBJ {
    u8 unknown00[0x20]; // Inferred role: object storage; original member name unknown.
  };

  GfMenuManager(const GfSetupParam &param);
  static void build(const GfSetupParam &param);
  static void destroy();
  void updateHudState();
  bool selectLanguage();
  void initialize(const GfSetupParam &param);
  void finalize();
  static bool isInitialized();
  static bool isRegionJP();
  static void update(const fw::UpdateInfo &info);
  void updateBattleState();
  void changeBattleState(u32 state, bool isEnable);
  static void initOptionData(SDataOption &option);
  static void setupGame();
  static bool isFading(u32 fade);
  static bool isFading();
  static void getFadeColor(u32 fade, mm::Col4 &color);
  static void applyGammaCorrectValue(f32 value);
  static void applyOptionData(const SDataOption &option);
  static f32 getUpdateDT();
  static GF_OBJ_HANDLE *getTargetObjHandle();
  static GF_OBJ_HANDLE *getAccessObjHandle();
  static bool isTargetChanged();
  static bool isAccessChanged();
  static u32 getCurCameraType();
  virtual ~GfMenuManager();
  void reciveEvent(const ui::EventData &event, u32 handle) override;
  void gevMapjump(GEV event, const MapjumpCallbackInfo &info) override;
  void gevAccessTarget(GF_OBJ_HANDLE *handle) override;
  void gevChangeTarget(GF_OBJ_HANDLE *handle) override;
  void gevCameraControl(u32 type) override;
  void gevBattleStart() override;
  void gevBattleEnd() override;
  void gevPlayEvent(GEV event, u32 eventId) override;
  void gevSalvageStateChange(u32 state) override;
  void gevPlayerControl(GEV event) override;
  void gevItemAdd(u32 item, int count) override;
  static bool isBattleState(u32 state);
  static void setBattleState(u32 state, bool isEnable);
  static bool isDispHud(int hud);
  static void setDispAll(bool isDisp);
  static void openCommonWindow(u16 window);
  static void openCommonWindow(const MenuCommonWindowParam &param);
  static void closeCommonWindow();
  static bool isOpenCommonWindow();
  static int getCommonWindowResult();
  static u32 getLatestCommonWinID();
  static void openPreciousWindow(u16 item);
  static bool isOpenPreciousWindow();
  static void openChapterTelop(u8 chapter);
  static void openChapterEndTelop(u8 chapter);
  static bool isOpenChapterTelop();
  static void openZoneTelop(u16 zone);
  static bool isOpenZoneTelop();
  static void openDummyTutorial(u8 tutorial);
  static u32 startTutorial(u32 tutorial);
  static bool isOpenDummyTutorial();
  static void setEnableQuestOpen(bool isEnable);
  static bool isEnableQuestOpen();
  static REGION getRegion();
  static bool isRegionUS();
  static bool isClearCheck();
  void postUpdate(const fw::UpdateInfo &info);
  void checkElementCombo();
  void qevOrderQuest(const QuestOrderParam &param) override;
  void qevCompleteQuest(const QuestCompleteParam &param) override;
  void qevChangeTaskState(const QuestTaskParam &param) override;
  void qevLoadTaskState(u32 count) override;
  void qevCompleteChildQuest(const QuestCompleteChildParam &param) override;
  void qevChangeQuestState(const QuestStateParam &param) override;
  void qevChangeCurrentQuest(const QuestChangeParam &param) override;
  void beginUpdate(const fw::UpdateInfo &info) override;
  static bool isOpenFullScreen();
  static bool isSwitchingFullScreen();
  static void changeHUDScene(u32 scene);
  static void openFullScreen(u32 screen, bool isFadeOut, bool isFadeIn);
  static void openMenu(u32 menu);
  static void openBladeCreateFromEvent(u32 event);
  static void openBtlModelView();
  static void closeBtlModelView();
  static bool isOpenBtlModelView();
  static void openNameSelect();
  static bool isOpenNameSelect();
  static void openOpeningTelop();
  static void closeOpeningTelop();
  static bool isOpenOpeningTelop();
  static void openStaffroll();
  static void closeStaffroll();
  static void setMainmenuOpenMap();
  static void setMainmenuOpenSystem();
  static void acceptAccess(GF_OBJ_HANDLE *handle);
  static void closeFullScreen(bool isFadeOut, bool isFadeIn);
  static void execMinimap(bool isExec);
  static bool isFieldHudInputEnable();
  static void openSave();

  ml::fixed_size_alloc_inside<OBJ, 512> unknown28;  // Inferred role: object pool, vtable 0x7101193f20 stored by the constructor at +0x28; original member name unknown.
  bool unknown4090;                                 // Inferred role: initialized; original member name unknown.
  bool unknown4091;                                 // Inferred role: finalized; original member name unknown.
  bool unknown4092;                                 // Role and original member name unknown; cleared by the constructor (0x71003c0938).
  mm::mtl::IntrusiveList<GfMenuObject> unknown4098; // Inferred role: menu objects created from the ui, linked by reciveEvent (event 5) and finalized by it (event 6); original member name unknown.
  bool unknown40b0;                                 // Inferred role: UI event queued this frame, set by reciveEvent and cleared by postUpdate; original member name unknown.
  u8 _40b1[0x40b8 - 0x40b1];
  GF_OBJ_HANDLE *unknown40b8; // Inferred role: target object; original member name unknown.
  GF_OBJ_HANDLE *unknown40c0; // Inferred role: access object; original member name unknown.
  bool unknown40c8;           // Inferred role: target object changed; original member name unknown.
  bool unknown40c9;           // Inferred role: access object changed; original member name unknown.
  bool unknown40ca;           // Inferred role: battle state enable; original member name unknown.
  u8 _40cb[0x40cc - 0x40cb];
  u32 unknown40cc;                      // Inferred role: camera type; original member name unknown.
  GfMenuCallContext *m_menuCallContext; // Inferred role: call context; original member name unknown.
  int unknown40d8;                      // Inferred role: common window result; original member name unknown.
  mm::mtl::unknown027<32> unknown40dc;  // Inferred role: battle state; original member name unknown.
  mm::mtl::unknown027<32> unknown40e0;  // Inferred role: previous battle state; original member name unknown.
  mm::mtl::unknown027<32> unknown40e4;  // Inferred role: hud state; original member name unknown.
  mm::mtl::unknown027<32> unknown40e8;  // Inferred role: previous hud state; original member name unknown.
  u8 _40ec[0x40f0 - 0x40ec];
  GfMenuMnagerPadRead *m_menuMnagerPadRead; // Inferred role: pad read of the ui, allocated by initialize; original member name unknown.
  f32 unknown40f8;                          // Inferred role: update dt; original member name unknown.
  bool unknown40fc;                         // Inferred role: combo route open for the target enemy; original member name unknown.
  bool unknown40fd;                         // Inferred role: btl model view open; original member name unknown.
  bool unknown40fe;                         // Inferred role: name select open; original member name unknown.
  bool unknown40ff;                         // Inferred role: opening telop open; original member name unknown.
  bool unknown4100;                         // Inferred role: display all; original member name unknown.
  bool unknown4101;                         // Inferred role: quest open enable; original member name unknown.
  REGION unknown4104;                       // Inferred role: region; original member name unknown.
  u32 unknown4108;                          // Inferred role: step of the language selection; original member name unknown.
  u8 _410c[0x4110 - 0x410c];
  fw::CommonResource *unknown4110; // Inferred role: language selection layout image; original member name unknown.
  layer::LayerBase *unknown4118;   // Inferred role: language selection layout object; original member name unknown.
  fw::CommonResource *unknown4120; // Inferred role: language selection caution image; original member name unknown.
  layer::LayerBase *unknown4128;   // Inferred role: language selection caution object; original member name unknown.
  fw::CommonResource *unknown4130; // Inferred role: language selection confirmation image; original member name unknown.
  fw::CommonResource *unknown4138; // Inferred role: language selection confirmation image of the simplified Chinese; original member name unknown.
  fw::CommonResource *unknown4140; // Inferred role: language selection confirmation image of the traditional Chinese; original member name unknown.
  layer::LayerBase *unknown4148;   // Inferred role: language selection confirmation object; original member name unknown.
  u32 unknown4150;                 // Inferred role: selected language entry; original member name unknown.
  u32 unknown4154;                 // Inferred role: latest common window; original member name unknown.
};

static_assert(sizeof(GfMenuManager::OBJ) == 0x20, "");
static_assert(offsetof(GfMenuManager, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuManager, unknown4090) == 0x4090, "");
static_assert(offsetof(GfMenuManager, unknown4091) == 0x4091, "");
static_assert(offsetof(GfMenuManager, unknown4092) == 0x4092, "");
static_assert(offsetof(GfMenuManager, unknown4098) == 0x4098, "");
static_assert(offsetof(GfMenuManager, unknown40b0) == 0x40b0, "");
static_assert(offsetof(GfMenuManager, unknown40b8) == 0x40b8, "");
static_assert(offsetof(GfMenuManager, unknown40ca) == 0x40ca, "");
static_assert(offsetof(GfMenuManager, unknown40cc) == 0x40cc, "");
static_assert(offsetof(GfMenuManager, m_menuCallContext) == 0x40d0, "");
static_assert(offsetof(GfMenuManager, unknown40dc) == 0x40dc, "");
static_assert(offsetof(GfMenuManager, unknown40e0) == 0x40e0, "");
static_assert(offsetof(GfMenuManager, unknown40e4) == 0x40e4, "");
static_assert(offsetof(GfMenuManager, unknown40e8) == 0x40e8, "");
static_assert(offsetof(GfMenuManager, m_menuMnagerPadRead) == 0x40f0, "");
static_assert(offsetof(GfMenuManager, unknown40f8) == 0x40f8, "");
static_assert(offsetof(GfMenuManager, unknown40fc) == 0x40fc, "");
static_assert(offsetof(GfMenuManager, unknown40fd) == 0x40fd, "");
static_assert(offsetof(GfMenuManager, unknown4100) == 0x4100, "");
static_assert(offsetof(GfMenuManager, unknown4104) == 0x4104, "");
static_assert(offsetof(GfMenuManager, unknown4108) == 0x4108, "");
static_assert(offsetof(GfMenuManager, unknown4110) == 0x4110, "");
static_assert(offsetof(GfMenuManager, unknown4150) == 0x4150, "");
static_assert(offsetof(GfMenuManager, unknown4154) == 0x4154, "");
static_assert(sizeof(GfMenuManager) == 0x4158, "");

} // namespace gf
