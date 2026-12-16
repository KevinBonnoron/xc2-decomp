#include "apps/framework_launcher.h"

#include "apps/launcher_app.h"
#include "framework/applet.h"
#include "framework/effect/effect_manager.h"
#include "framework/framework.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "framework/resource/resource_manager.h"
#include "ml/dev_keyboard.h"
#include "ml/micro_thread.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "ml/scn.h"
#include "ml/win_proc.h"
#include "ml/win_view.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "scn/scn_render_dr_sys.h"
#include "scn/scn_render_dr_sys_parm_acc.h"

namespace nn {
namespace os {
struct FiberType;
} // namespace os
} // namespace nn

namespace apps {

FrameworkLauncher::FrameworkLauncher(const char *name, ml::WorkObj *parent)
    : WorkObj(name, parent, 1), unknown1c8(), unknown1cc(-1), unknown1d0(reinterpret_cast<ml::MLTHG *>(-1)), unknown1d8(reinterpret_cast<ml::MLTHG *>(-1)),
      unknown1e0(reinterpret_cast<ml::MLTH *>(-1)), unknown1e8(reinterpret_cast<ml::MLTH *>(-1)), unknown1f0(reinterpret_cast<ml::MLTH *>(-1)), unknown1f8(reinterpret_cast<ml::MLTH *>(-1)),
      unknown2b0(nullptr), m_scn(nullptr), m_view(nullptr), unknown418(false), unknown419(false), m_debugPause(false) {
  unknown1d0 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createGroup();
  unknown1d8 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createGroup();
  wkSetEvent(static_cast<ml::WorkObj::EVT>(4));
  unknowna0 |= 0x800;
  ml::WorkCpu::addBackgroundListener(this);
}

FrameworkLauncher::~FrameworkLauncher() {
  ml::WorkCpu::removeBackgroundListener(this);
  if (unknown1d0 != reinterpret_cast<ml::MLTHG *>(-1)) {
    mm::mtl::PtrSingleton<ml::MicroThread>::get()->releaseGroup(unknown1d0);
    unknown1d0 = reinterpret_cast<ml::MLTHG *>(-1);
  }
  if (unknown1d8 != reinterpret_cast<ml::MLTHG *>(-1)) {
    mm::mtl::PtrSingleton<ml::MicroThread>::get()->releaseGroup(unknown1d8);
    unknown1d8 = reinterpret_cast<ml::MLTHG *>(-1);
  }
  fw::Allocator::setSysMemHandle(mtl::ALLOC_HANDLE());
  fw::Allocator::setDebMemHandle(mtl::ALLOC_HANDLE());
  fw::Allocator::setProcMemHandle(mtl::ALLOC_HANDLE());
  if (unknown1c8.test(FLAG_UNKNOWN_30)) {
    LauncherApp *app = static_cast<LauncherApp *>(m_workObj);
    if (!app->wkIsShutdown() && !app->unknown609) {
      app->requestApplet(m_appletCreateParam);
    }
  }
}

void FrameworkLauncher::updatePause() {}

void FrameworkLauncher::rdkReaded(const char *name, void *data, int size) {}

bool FrameworkLauncher::wkStandbyLogin() { return WorkObj::wkStandbyLogin(); }

bool FrameworkLauncher::isDebugPause() const { return m_debugPause; }

ml::Scn *FrameworkLauncher::getScn() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return launcher->m_scn;
  }
  return nullptr;
}

ml::WinView *FrameworkLauncher::getView() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return launcher->m_view;
  }
  return nullptr;
}

fw::Applet *FrameworkLauncher::getApplet() {
  fw::Framework *framework = fw::Framework::get();
  if (framework != nullptr) {
    return framework->getApplet();
  }
  return nullptr;
}

SceneBuildInfo *FrameworkLauncher::getBuildInfo() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return &launcher->m_buildInfo;
  }
  return nullptr;
}

bool FrameworkLauncher::isInitialized() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return launcher->unknown1c8.test(FLAG_UNKNOWN_1);
  }
  return false;
}

bool FrameworkLauncher::isInitializing() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return launcher->unknown1c8.test(FLAG_UNKNOWN_7);
  }
  return false;
}

bool FrameworkLauncher::isInitializedSound() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    return launcher->unknown1c8.test(FLAG_UNKNOWN_6);
  }
  return false;
}

void FrameworkLauncher::reqSoftReset() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    launcher->resetApp();
  }
}

bool FrameworkLauncher::resetApp() {
  if (unknown1c8.test(FLAG_UNKNOWN_28) || unknown1c8.test(FLAG_UNKNOWN_29) || unknown1c8.test(FLAG_UNKNOWN_30)) {
    return false;
  }
  unknown1c8.set(FLAG_UNKNOWN_28);
  unknown1c8.set(FLAG_UNKNOWN_30);
  return true;
}

void FrameworkLauncher::stepDebugPause() {
  if (unknown419) {
    unknown1c8.set(FLAG_UNKNOWN_21);
  }
}

void FrameworkLauncher::wkUpdate() {
  if (unknown418) {
    return;
  }
  update();
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->update(unknown1d0);
}

void FrameworkLauncher::wkTail() {
  if (!unknown418) {
    fw::UpdateState state;
    state.isPause = m_debugPause;
    fw::Framework *framework = fw::Framework::get();
    if (framework != nullptr && !unknown1c8.test(FLAG_UNKNOWN_4) && !unknown1c8.test(FLAG_UNKNOWN_7)) {
      framework->tail(state);
    }
    ml::Scn *scn = getScn();
    if (scn != nullptr) {
      scn->tail();
    }
    mm::mtl::PtrSingleton<ml::MicroThread>::get()->update(unknown1d8);
  }
}

void FrameworkLauncher::cbRenderAfter(ml::Scn *scn, ml::SCNPRIO_CB priority) {
  ml::WinView *view = ml::WinView::getView(true);
  if (view == getView() && priority != ml::SCNPRIO_CB_UNKNOWN_19 && fw::Framework::get() != nullptr) {
    fw::Framework::get()->render();
  }
}

void FrameworkLauncher::drawTask() {
  if (get() != nullptr) {
    ml::WinView *view = ml::WinView::getView(true);
    if (view == getView()) {
      ml::Scn *scn = getScn();
      if (scn != nullptr) {
        scn->draw();
      }
    }
  }
}

void FrameworkLauncher::destroyScn() { mm::mtl::safeRelease(m_scn); }

void FrameworkLauncher::update() {
  if (unknown1c8.test(FLAG_UNKNOWN_4) || unknown1c8.test(FLAG_UNKNOWN_7)) {
    return;
  }
  fw::Framework *framework = fw::Framework::get();
  fw::UpdateState state;
  state.isPause = m_debugPause;
  if (framework != nullptr) {
    framework->beginFrame(state);
    if (!m_debugPause) {
      framework->preUpdate();
    }
  }
  ml::Scn *scn = getScn();
  if (scn != nullptr) {
    scn->move();
  }
  if (framework != nullptr) {
    if (!m_debugPause) {
      framework->update();
      if (!m_debugPause) {
        framework->postUpdate();
      }
    }
    if (!unknown1c8.test(FLAG_UNKNOWN_29) && (framework->isAppletClosed() || unknown1c8.test(FLAG_UNKNOWN_28)) && unknown1cc != -1) {
      unknown419 = false;
      m_debugPause = false;
      // The game reads the flag word once (0x7100000720, w21), rewrites bits 28 and 29 and tests bit 30 of the old word after getWork (0x7100000734).
      bool isChild = unknown1c8.test(FLAG_UNKNOWN_30);
      unknown1c8.set(FLAG_UNKNOWN_28, false);
      unknown1c8.set(FLAG_UNKNOWN_29);
      ml::WorkObj *work = ml::WorkRootState::getWork(unknown1cc);
      if (isChild) {
        work->wkSetEventChild(static_cast<ml::WorkObj::EVT>(0));
      } else if (work != nullptr) {
        work->wkSetEvent(static_cast<ml::WorkObj::EVT>(0));
      }
    }
    framework->endFrame(state);
  }
}

void FrameworkLauncher::setDebugPause(bool isPause) {
  ml::Scn *scn = ml::Scn::get();
  if (scn != nullptr && scn->unknown38 != nullptr) {
    scn->unknown38->setMdlDblPause(isPause);
  }
  fw::EffectManager::get()->setMasterPause(isPause);
}

void FrameworkLauncher::bkgHomeMenu(bool isOpen) {
  if (unknown418 != isOpen) {
    unknown418 = isOpen;
    setDebugPause(isOpen);
  }
  fw::Framework *framework = fw::Framework::get();
  if (framework != nullptr) {
    if (isOpen) {
      framework->deactivate();
    } else {
      framework->activate();
    }
  }
}

bool FrameworkLauncher::createWaitLoadResourceThread() {
  FrameworkLauncher *launcher = get();
  if (launcher == nullptr) {
    return true;
  }
  if (launcher->unknown1f8 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1f0 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1e8 == reinterpret_cast<ml::MLTH *>(-1) &&
      !launcher->unknown1c8.test(FLAG_UNKNOWN_11)) {
    launcher->unknown1f8 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createThread(launcher->unknown1d0, mlthFnLoadResource, launcher);
  }
  return launcher->unknown1c8.test(FLAG_UNKNOWN_11);
}

bool FrameworkLauncher::createAppletInitializeThread() {
  FrameworkLauncher *launcher = get();
  if (launcher == nullptr) {
    return true;
  }
  if (launcher->unknown1f0 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1f8 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1e8 == reinterpret_cast<ml::MLTH *>(-1) &&
      !launcher->unknown1c8.test(FLAG_UNKNOWN_10)) {
    launcher->unknown1f0 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createThread(launcher->unknown1d0, mlthFnAppletInitialize, launcher);
  }
  return launcher->unknown1c8.test(FLAG_UNKNOWN_10);
}

nn::os::FiberType *FrameworkLauncher::mlthFnLoadResource(void *argument) {
  FrameworkLauncher *launcher = get();
  fw::Applet *applet = getApplet();
  fw::Framework *framework = fw::Framework::get();
  if (applet != nullptr && framework != nullptr) {
    applet->initializeResource(*framework);
  }
  fw::ResourceManager *resourceManager = fw::ResourceManager::get();
  if (resourceManager != nullptr) {
    while (!resourceManager->isLoaded()) {
      mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(0, true);
    }
  }
  launcher->unknown1c8.set(FLAG_UNKNOWN_11);
  launcher->unknown1f8 = reinterpret_cast<ml::MLTH *>(-1);
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->exit();
  return nullptr;
}

nn::os::FiberType *FrameworkLauncher::mlthFnAppletInitialize(void *argument) {
  FrameworkLauncher *launcher = get();
  fw::Applet *applet = getApplet();
  fw::Framework *framework = fw::Framework::get();
  if (applet != nullptr && framework != nullptr) {
    applet->initialize(*framework);
    while (!getApplet()->isInitialized()) {
      mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(0, true);
    }
    getApplet()->enter();
    fw::Framework::get()->prepareEnter();
  }
  launcher->unknown1c8.set(FLAG_UNKNOWN_10);
  launcher->unknown1f0 = reinterpret_cast<ml::MLTH *>(-1);
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->exit();
  return nullptr;
}

bool FrameworkLauncher::createBuildThread(ml::WinProc *proc, SceneBuildInfo &buildInfo, const fw::FrameworkConfig &config, void (*initialize)(), void (*finalize)()) {
  FrameworkLauncher *launcher = get();
  if (launcher == nullptr) {
    launcher = ml::WorkUtil::createWork<FrameworkLauncher>("FrameworkLauncher", proc, false);
    launcher->unknown1cc = proc->unknown50;
    launcher->m_frameworkConfig = config;
    launcher->m_buildInfo = buildInfo;
    launcher->unknown2a8 = initialize;
    launcher->unknown2b0 = finalize;
  } else if (launcher->unknown1cc != proc->unknown50) {
    return false;
  }
  if (!launcher->unknown1c8.test(FLAG_UNKNOWN_0)) {
    launcher->unknown1c8.set(FLAG_UNKNOWN_0);
    launcher->unknown1e8 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createThread(launcher->unknown1d0, mlthFnBuild, launcher);
  }
  return launcher->unknown1c8.test(FLAG_UNKNOWN_1);
}

// 1.0.0: 0x71000009f8, 355 instructions. Thread body started by createBuildThread: sets up the memory sections, the view, the scn with its render callbacks and the
// framework. The scn setup, the render parameter accessor and the framework environment are in blocks of their own: the game keeps all three in the stack slot at
// sp+0x10 (a frame of 0x130 bytes, 0x170 when they are declared at function scope). The game reloads the launcher pointer at each getScn()/getView().
nn::os::FiberType *FrameworkLauncher::mlthFnBuild(void *argument) {
  FrameworkLauncher *launcher = get();
  launcher->unknown1c8.set(FLAG_UNKNOWN_4, false);
  launcher->unknown1c8.set(FLAG_UNKNOWN_7);
  fw::Allocator::setSysMemHandle(ml::MlMem::getProductMem());
  fw::Allocator::setDebMemHandle(ml::MlMem::getDebugMem());
  fw::Allocator::setTmpMemHandle(ml::WorkRoot::getMemTMP());
  fw::FrameworkMemory::initialize(ml::MlMem::getProductMem(), launcher->m_frameworkConfig.unknown08);
  fw::MemorySectionInfo section;
  section.unknown00 = 5;
  section.unknown04 = ml::MlMem::getProductMem();
  section.unknown08 = launcher->m_frameworkConfig.unknown10;
  section.unknown10 = launcher->m_frameworkConfig.unknown18;
  section.unknown14 = true;
  section.unknown18 = "fw::Proc";
  section.unknown5c = mtl::ALLOCATOR_TYPE_UNKNOWN_1;
  fw::FrameworkMemory::get().createSection(section);
  fw::Allocator::setProcMemHandle(fw::FrameworkMemory::getMem(5));
  ml::WinProc *proc = static_cast<ml::WinProc *>(ml::WorkRootState::getWork(launcher->unknown1cc));
  launcher->m_view = proc->pssCreateView(proc->unknown08.c_str(), proc->pssGetParentView(), launcher->m_buildInfo.unknown60);
  get()->m_view->unknown3bc |= 3;
  getView()->setTitle(proc->unknown08.c_str());
  getView()->setFullScreen();
  getView()->fontSetMaxQue(0x1000);
  if (launcher->m_buildInfo.unknown00 & 1) {
    getView()->unknown514 = launcher->m_buildInfo.unknown50;
  }
  {
    ml::ScnSetup setup;
    setup = launcher->m_buildInfo.unknown08;
    setup.unknown10 = proc->unknown08.c_str();
    launcher->m_scn = ml::Scn::create(&setup);
  }
  getScn()->setView(launcher->m_view, 0);
  getScn()->getCam(-1)->setCopydataCam(true);
  getScn()->getCam(-1)->setDefault();
  getScn()->addRenderCB(launcher, ml::SCNPRIO_CB_UNKNOWN_14, false, false);
  getScn()->addRenderCB(launcher, ml::SCNPRIO_CB_UNKNOWN_19, false, false);
  getScn()->setDebDraw(static_cast<ml::SCNCAM>(0), ml::SCNPRIO_CB_UNKNOWN_14);
  ml::ScnRenderDrSys::createDrRender(getScn());
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(3, true);
  {
    ml::ScnRenderDrSysParmAcc parm(get()->m_scn->unknown38, 0);
    parm.setToonDirLightScale((launcher->m_buildInfo.unknown00 & 0x10) != 0);
    parm.setToneMap((launcher->m_buildInfo.unknown00 & 0x20) != 0);
    parm.setToonAmbient((launcher->m_buildInfo.unknown00 & 0x40) != 0);
    parm.setCameraLight((launcher->m_buildInfo.unknown00 & 0x100) == 0);
    if (launcher->m_buildInfo.unknown00 & 0x80) {
      parm.setMotBlur(false);
    }
    if (launcher->m_buildInfo.unknown00 & 0x200) {
      parm.setAutoReduction(false);
    }
  }
  new (ml::MlMem::getProductMem()) fw::Framework();
  {
    fw::FrameworkEnv env;
    env.unknown00 = proc;
    env.unknown08 = getScn();
    env.unknown10 = getView();
    env.unknown18 = fw::FrameworkMemory::getMem(5);
    env.unknown20 = launcher;
    fw::Framework::get()->initialize(launcher->m_frameworkConfig, env);
  }
  while (!fw::Framework::get()->initializeManager()) {
    mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(0, true);
  }
  if (launcher->unknown2a8 != nullptr) {
    launcher->unknown2a8();
  }
  launcher->unknown1c8.set(FLAG_UNKNOWN_7, false);
  launcher->unknown1c8.set(FLAG_UNKNOWN_1);
  launcher->unknown1e8 = reinterpret_cast<ml::MLTH *>(-1);
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->exit();
  return nullptr;
}

// 1.0.0: 0x7100001028, 105 instructions. Thread body started by destroy(): waits for the initialized flag, shuts the applet and the managers down one micro thread
// step at a time, deletes the framework and the scn, and posts the work event of the launcher. The game reloads the framework pointer at each call.
nn::os::FiberType *FrameworkLauncher::mlthFnTermUpdate(void *argument) {
  FrameworkLauncher *launcher = get();
  while (!launcher->unknown1c8.test(FLAG_UNKNOWN_1)) {
    mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(0, true);
  }
  launcher->unknown1c8.set(FLAG_UNKNOWN_1, false);
  launcher->unknown419 = false;
  launcher->m_debugPause = false;
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(2, true);
  if (fw::Framework::get() != nullptr) {
    fw::Framework::get()->enterFinalizeApplet();
    fw::Framework::get()->destroyApplet();
    fw::Framework::get()->prepareExit();
    while (!fw::Framework::get()->finalizeManager()) {
      mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(2, true);
    }
  }
  if (launcher->unknown2b0 != nullptr) {
    launcher->unknown2b0();
  }
  delete fw::Framework::get();
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(2, true);
  ml::Scn::removeRenderCB(launcher);
  fw::FrameworkMemory::finalize();
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->sleep(2, true);
  launcher->destroyScn();
  launcher->unknown1cc = -1;
  launcher->unknown1c8.set(FLAG_UNKNOWN_29, false);
  launcher->unknown1c8.set(FLAG_UNKNOWN_4);
  launcher->unknown1e0 = reinterpret_cast<ml::MLTH *>(-1);
  launcher->wkSetEvent(static_cast<ml::WorkObj::EVT>(0));
  mm::mtl::PtrSingleton<ml::MicroThread>::get()->exit();
  return nullptr;
}

bool FrameworkLauncher::destroy() {
  FrameworkLauncher *launcher = get();
  if (launcher != nullptr) {
    if (launcher->unknown1e0 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1e8 == reinterpret_cast<ml::MLTH *>(-1) && launcher->unknown1f0 == reinterpret_cast<ml::MLTH *>(-1) &&
        launcher->unknown1f8 == reinterpret_cast<ml::MLTH *>(-1) && !launcher->unknown1c8.test(FLAG_UNKNOWN_4)) {
      launcher->unknown1c8.set(FLAG_UNKNOWN_29);
      launcher->unknown1e0 = mm::mtl::PtrSingleton<ml::MicroThread>::get()->createThread(launcher->unknown1d8, mlthFnTermUpdate, launcher);
    }
    if (!launcher->unknown1c8.test(FLAG_UNKNOWN_4)) {
      return false;
    }
    ml::DevKeyboard::clearKey();
  }
  return true;
}

bool FrameworkLauncher::wkStandbyLogout() {
  if (unknown60.size() == 0) {
    if (!destroy()) {
      return false;
    }
    if (unknown1c8.test(FLAG_UNKNOWN_4)) {
      return WorkObj::wkStandbyLogout();
    }
  }
  return false;
}

FrameworkLauncher::AppletCreateParam &FrameworkLauncher::AppletCreateParam::operator=(const AppletCreateParam &param) = default;

} // namespace apps
