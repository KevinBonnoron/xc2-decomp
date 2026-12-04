#pragma once

#include <stddef.h>

#include "apps/scene_build_info.h"
#include "framework/framework.h"
#include "ml/error_cb.h"
#include "ml/win_proc.h"
#include "ml/work_cpu.h"
#include "ml/work_event.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace fw {
class Applet;
} // namespace fw

namespace ml {
class EventButton;
class EventFloatingMenu;
class EventView;
class Scn;
class WinView;
class WorkObj;
} // namespace ml

namespace apps {

class LauncherApp;

// Inferred role: menu item of the launcher, asked by OnFileEvent (slot 0x38 of the IWorkEvent vtable) and deleted by LauncherApp::destroyMenu through its virtual
// destructor (slot 0x8); original type name unknown.
struct unknown001 : ml::IWorkEvent {};

// Inferred role: debug draw object of the launcher, deleted by LauncherApp::destroyDebugDraw through its virtual destructor (slot 0x8) and drawn by wkRender
// through the virtual function at slot 0x10 (called with the app, the scene and the view); original type name unknown.
struct unknown002 {
  virtual ~unknown002() {}
  // Inferred role: draws the object (slot 0x10 of the vtable, called by LauncherApp::wkRender); original name unknown.
  virtual void unknown001(LauncherApp *app, ml::Scn *scn, ml::WinView *view);
};

// Declared from the vtable _ZTVN4apps11LauncherAppE (1.0.0: 0x7101171300) and the symbols of its functions; the functions of the unit (0x7100001c90 to
// 0x71000022d4) are in launcher_app.cpp. The constructor calls ml::WinProc::WinProc, stores the address point of the second
// base (IErrorCB, vtable + 0xd0) at 0x1f0, registers it with ml::WorkCpu::registErrorCB and stores the defaults of the two copies of SceneBuildInfo (0x6a8) and
// fw::FrameworkConfig (0x710). The members between them that no function reads are not declared. The size is the offset of the PtrSingleton<tl::TitleApp>
// base of tl::TitleApp (0x760, thunk _ZThn1888_N2tl8TitleAppD1Ev).
//
// The four virtuals that LauncherApp adds after wkStandbyExceptionRetry (slots 0x98-0xb0 of the vtable, each `mov w0, wzr`; the bool return type is inferred from
// OnFileEvent) change the layout: the constructor of tl::TitleApp inlined in createWork<tl::TitleApp> (0x7100142828) stores the address points of its vtable (+0xd0
// for IErrorCB, +0xf8 for PtrSingleton), and each missing virtual moves them by 8 bytes (createWork<tl::TitleApp> stops matching with OnMouseButtonDown or
// OnCButtonSelect removed). The overrides of the base functions (the destructor, OnSystemPause, OnShutdownForce, OnPauseTrigger, OnViewResize, OnFileEvent,
// wkUpdate, wkRender and wkTail; slots 0x10, 0x18, 0x20, 0x28, 0x38 to 0x48, 0x58, 0x60 and 0x70 of the vtable) are declared because the vtable, emitted with the
// destructor, must name them (7100001da0, 7100001f74, 71000021f4, 7100002240, 71000021a0, 7100002274, 71000020d8, 7100001fc0, 7100001fc4, 7100002074); the empty
// slot 0x80 is the pure wkStandbyLogin. getApplet, getView and getScn are declared static (inferred: they never read `this`; the mangled name is the same for a
// non-static member): they return the applet of the framework and the view and scene of the FrameworkLauncher.
class LauncherApp : public ml::WinProc, public ml::IErrorCB {
public:
  LauncherApp(const char *name, ml::WorkObj *parent, int childNum);
  ~LauncherApp() override;
  void OnSystemPause(unsigned int reason) override;
  void OnShutdownForce() override;
  void OnPauseTrigger(bool isPause, const char *name) override;
  void OnViewResize(ml::EventView *event) override;
  bool OnFileEvent(ml::EventFileTh *event) override;
  void wkUpdate() override;
  void wkRender() override;
  void wkTail() override;
  bool wkStandbyLogin() override = 0;
  bool wkStandbyLogout() override;
  virtual bool OnMouseButtonDown(ml::EventView *view);
  virtual bool OnKeyDown(ml::EventView *view);
  virtual bool OnFMenuSelect(ml::EventFloatingMenu *event);
  virtual bool OnCButtonSelect(ml::EventButton *event);
  void errcbCallback(ml::CPUID cpu, unsigned long value) override;

  static fw::Applet *getApplet();
  static ml::WinView *getView();
  static ml::Scn *getScn();
  bool isDebugInfo() const;
  void setDebugInfo(bool isDebugInfo);
  void createSelector();
  void destroyMenu();
  void destroyDebugDraw();

  mm::mtl::FixedVector<unknown001 *, 64> unknown1f8; // Inferred role: menu items; original member name unknown.
  mm::mtl::FixedVector<unknown002 *, 64> unknown400; // Inferred role: debug draw objects; original member name unknown.
  bool m_debugInfo;                                  // Inferred role: debug info shown; named after the game accessor apps::LauncherApp::isDebugInfo.
  bool unknown609;                                   // Inferred role: app selection requested, cleared by the destructor which calls ProcDesktop::executeSelectApp; original member name unknown.
  u8 _60a[0x610 - 0x60a];
  u64 unknown610;  // Inferred role: cleared by the constructor; original member name unknown.
  bool unknown618; // Inferred role: cleared by the constructor; original member name unknown.
  u8 _619[0x698 - 0x619];
  u32 unknown698; // Inferred role: cleared by the constructor; original member name unknown.
  u8 _69c[0x6a0 - 0x69c];
  u64 unknown6a0;                        // Inferred role: cleared by the constructor; original member name unknown.
  SceneBuildInfo m_sceneBuildInfo;       // Inferred role: scene description; named after its type.
  fw::FrameworkConfig m_frameworkConfig; // Inferred role: framework configuration; named after its type.
  void *unknown750;                      // Inferred role: cleared by the constructor; original member name and type unknown.
  void *unknown758;                      // Inferred role: cleared by the constructor; original member name and type unknown.
};

static_assert(offsetof(LauncherApp, unknown1f8) == 0x1f8, "");
static_assert(offsetof(LauncherApp, unknown400) == 0x400, "");
static_assert(offsetof(LauncherApp, m_debugInfo) == 0x608, "");
static_assert(offsetof(LauncherApp, unknown609) == 0x609, "");
static_assert(offsetof(LauncherApp, m_sceneBuildInfo) == 0x6a8, "");
static_assert(offsetof(LauncherApp, m_frameworkConfig) == 0x710, "");
static_assert(offsetof(LauncherApp, unknown758) == 0x758, "");
static_assert(sizeof(LauncherApp) == 0x760, "");

} // namespace apps
