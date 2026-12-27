#pragma once
#include <stddef.h>

#include "apps/scene_build_info.h"
#include "framework/framework.h"
#include "ml/work_background.h"
#include "ml/work_obj.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "scn/scn_render_callback.h"

namespace nn {
namespace os {
struct FiberType;
} // namespace os
} // namespace nn

namespace fw {
class Applet;
} // namespace fw

namespace ml {
class MLTH;
class MLTHG;
class Scn;
class WinProc;
class WinView;
} // namespace ml

namespace apps {

class FrameworkLauncher : public ml::WorkObj, public ml::IScnRender, public ml::IWorkBackground, public mm::mtl::PtrSingleton<FrameworkLauncher>, public fw::unknown076 {
public:
  // Bit indices of the flags, for mm::mtl::unknown027<32>::test/set (decision 48: the game reads each flag with its own byte load, `ldrb` + `tbnz`, in
  // FrameworkLauncher::update (0x7100000658); a u32 member at this 8-aligned offset gives align-8 loads that GVN widens into one `ldr x`).
  enum {
    FLAG_UNKNOWN_0 = 0,   // Inferred role: build thread created; original name unknown.
    FLAG_UNKNOWN_1 = 1,   // Inferred role: initialized; original name unknown.
    FLAG_UNKNOWN_4 = 4,   // Inferred role: finalized; original name unknown.
    FLAG_UNKNOWN_6 = 6,   // Inferred role: sound initialized; original name unknown.
    FLAG_UNKNOWN_7 = 7,   // Inferred role: initializing; original name unknown.
    FLAG_UNKNOWN_9 = 9,   // Inferred role: applet created; original name unknown.
    FLAG_UNKNOWN_10 = 10, // Inferred role: applet initialized; original name unknown.
    FLAG_UNKNOWN_11 = 11, // Inferred role: resources loaded; original name unknown.
    FLAG_UNKNOWN_21 = 21, // Inferred role: step of the debug pause; original name unknown.
    FLAG_UNKNOWN_28 = 28, // Inferred role: reset requested; original name unknown.
    FLAG_UNKNOWN_29 = 29, // Inferred role: finalizing; original name unknown.
    FLAG_UNKNOWN_30 = 30, // Inferred role: reset requested; original name unknown.
  };

  // Parameters of the applet to create, from the copy that the destructor makes into apps::LauncherApp (0x610) and from
  // _ZN4apps17FrameworkLauncher17AppletCreateParamaSERKS1_ (0x7100001aa0, 0x150 bytes): the create function, the name, a word, the scene description, the framework
  // configuration and the two functions that create<T> is called with. The constructors of FrameworkLauncher (0x71000001b8) and LauncherApp (0x7100001c90) store
  // the defaults in this order.
  class AppletCreateParam {
  public:
    AppletCreateParam() : unknown00(nullptr), unknown90(nullptr), unknown140(nullptr), unknown148(nullptr) {}
    AppletCreateParam &operator=(const AppletCreateParam &param);

    template <typename T> struct createFunctor {
      static bool create(ml::WinProc *proc, SceneBuildInfo &buildInfo, const fw::FrameworkConfig &config, void (*initialize)(), void (*finalize)()) {
        return FrameworkLauncher::create<T>(proc, buildInfo, config, initialize, finalize);
      }
    };

    bool (*unknown00)(ml::WinProc *proc, SceneBuildInfo &buildInfo, const fw::FrameworkConfig &config, void (*initialize)(),
                      void (*finalize)()); // Inferred role: create function; original member name unknown.
    mm::mtl::FixStr<128> unknown08;        // Inferred role: name; original member name unknown.
    ml::WinProc *unknown90;                // Inferred role: process of the application that created the applet; original member name unknown.
    SceneBuildInfo m_sceneBuildInfo;       // Inferred role: scene description; named after its type.
    fw::FrameworkConfig m_frameworkConfig; // Inferred role: framework configuration; named after its type.
    void (*unknown140)();                  // Inferred role: initialize function; original member name unknown.
    void (*unknown148)();                  // Inferred role: finalize function; original member name unknown.
  };

  FrameworkLauncher(const char *name, ml::WorkObj *parent);
  ~FrameworkLauncher() override;
  void destroyScn();
  void update();
  static ml::Scn *getScn();
  static ml::WinView *getView();
  static fw::Applet *getApplet();
  static SceneBuildInfo *getBuildInfo();
  static bool isInitialized();
  static bool isInitializing();
  static bool isInitializedSound();
  static void reqSoftReset();
  static bool createBuildThread(ml::WinProc *proc, SceneBuildInfo &buildInfo, const fw::FrameworkConfig &config, void (*initialize)(), void (*finalize)());
  template <typename T> static bool create(ml::WinProc *proc, SceneBuildInfo &buildInfo, const fw::FrameworkConfig &config, void (*initialize)(), void (*finalize)()) {
    if (!createBuildThread(proc, buildInfo, config, initialize, finalize)) {
      return false;
    }
    FrameworkLauncher *launcher = get();
    if (!launcher->unknown1c8.test(FLAG_UNKNOWN_9)) {
      launcher->unknown1c8.set(FLAG_UNKNOWN_9);
      fw::Framework::get()->unknown002<T>();
      return false;
    }
    if (!launcher->unknown1c8.test(FLAG_UNKNOWN_11)) {
      if (!createWaitLoadResourceThread()) {
        return false;
      }
    } else if (!createAppletInitializeThread()) {
      return false;
    }
    AppletCreateParam &param = get()->m_appletCreateParam;
    param.unknown08 = "ResetAppret";
    param.unknown00 = &AppletCreateParam::createFunctor<T>::create;
    param.unknown90 = proc;
    param.m_sceneBuildInfo = buildInfo;
    param.m_frameworkConfig = config;
    param.unknown140 = initialize;
    param.unknown148 = finalize;
    return true;
  }
  static bool createAppletInitializeThread();
  static bool createWaitLoadResourceThread();
  static bool destroy();
  static void drawTask();
  static nn::os::FiberType *mlthFnBuild(void *argument);
  static nn::os::FiberType *mlthFnTermUpdate(void *argument);
  static nn::os::FiberType *mlthFnLoadResource(void *argument);
  static nn::os::FiberType *mlthFnAppletInitialize(void *argument);
  void updatePause();
  void wkUpdate() override;
  void wkTail() override;
  bool wkStandbyLogin() override;
  bool wkStandbyLogout() override;
  void setDebugPause(bool isPause) override;
  void stepDebugPause() override;
  bool isDebugPause() const override;
  bool resetApp() override;
  void cbRenderAfter(ml::Scn *scn, ml::SCNPRIO_CB priority) override;
  virtual void rdkReaded(const char *name, void *data, int size);
  void bkgHomeMenu(bool isOpen) override;

  mm::mtl::unknown027<32> unknown1c8; // Inferred role: state flags; original member name unknown.
  int unknown1cc;                     // Inferred role: work id of the application; original member name unknown.
  ml::MLTHG *unknown1d0;              // Inferred role: thread group of the update; original member name unknown.
  ml::MLTHG *unknown1d8;              // Inferred role: thread group of the tail; original member name unknown.
  ml::MLTH *unknown1e0;               // Inferred role: handle of the termination thread; original member name unknown.
  ml::MLTH *unknown1e8;               // Inferred role: handle of the build thread; original member name unknown.
  ml::MLTH *unknown1f0;               // Inferred role: handle of the applet initialization thread; original member name unknown.
  ml::MLTH *unknown1f8; // Inferred role: handle of the resource loading thread (the four handles are pointer-typed: the game stores their -1 one by one, an integer run would be a memset); original
                        // member name unknown.
  fw::FrameworkConfig m_frameworkConfig; // Inferred role: framework configuration, passed to Framework::initialize by mlthFnBuild (0x7100000f10); named after its type.
  SceneBuildInfo m_buildInfo;
  void (*unknown2a8)(); // Inferred role: initialize function of the applet, called by mlthFnBuild (0x7100000f38); original member name unknown.
  void (*unknown2b0)(); // Inferred role: finalize function of the applet, called by mlthFnTermUpdate (0x71000010d8); original member name unknown.
  ml::Scn *m_scn;
  ml::WinView *m_view;
  AppletCreateParam m_appletCreateParam; // Inferred role: parameters of the applet to create, copied to the parent application by the destructor; named after its type.
  bool unknown418;                       // Inferred role: home menu open; original member name unknown.
  bool unknown419;                       // Inferred role: debug pause enabled; original member name unknown.
  bool m_debugPause;
};

static_assert(offsetof(FrameworkLauncher, unknown1c8) == 0x1c8, "");
static_assert(offsetof(FrameworkLauncher, unknown1cc) == 0x1cc, "");
static_assert(offsetof(FrameworkLauncher, unknown1d0) == 0x1d0, "");
static_assert(offsetof(FrameworkLauncher, m_frameworkConfig) == 0x200, "");
static_assert(offsetof(FrameworkLauncher, m_buildInfo) == 0x240, "");
static_assert(offsetof(FrameworkLauncher, unknown2a8) == 0x2a8, "");
static_assert(offsetof(FrameworkLauncher, unknown2b0) == 0x2b0, "");
static_assert(offsetof(FrameworkLauncher, m_scn) == 0x2b8, "");
static_assert(offsetof(FrameworkLauncher, m_view) == 0x2c0, "");
static_assert(offsetof(FrameworkLauncher, m_appletCreateParam) == 0x2c8, "");
static_assert(sizeof(FrameworkLauncher::AppletCreateParam) == 0x150, "");
static_assert(offsetof(FrameworkLauncher::AppletCreateParam, m_sceneBuildInfo) == 0x98, "");
static_assert(offsetof(FrameworkLauncher::AppletCreateParam, m_frameworkConfig) == 0x100, "");
static_assert(offsetof(FrameworkLauncher, unknown418) == 0x418, "");
static_assert(offsetof(FrameworkLauncher, m_debugPause) == 0x41a, "");
static_assert(sizeof(FrameworkLauncher) == 0x420, "");

} // namespace apps
