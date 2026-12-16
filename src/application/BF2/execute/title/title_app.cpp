#include "execute/title/title_app.h"

#include "apps/framework_launcher.h"
#include "apps/scene_build_info.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "layer/layer_base.h"
#include "ml/proc_desktop.h"
#include "ml/scn.h"
#include "ml/win_proc.h"
#include "ml/win_view.h"
#include "ml/work_util.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/allocator.h"
#include "scn/scn_render_dr_sys_parm_acc.h"

namespace tl {
class TitleApplet;

// Inferred role: creates the title work under the desktop and gives it the wid of the application view; original name unknown. The game holds this body in each
// of the four execute functions (1.0.0: 0x71001427b8, 0x7100142910, 0x7100142994, 0x7100142a18), none of which calls a helper.
static void unknown001(const char *title) {
  TitleApp *app = ml::WorkUtil::createWork<TitleApp>(title, ml::ProcDesktop::get(), false);
  ml::WinView *view = ml::ProcDesktop::get()->pssGetApplicationView() != nullptr ? ml::ProcDesktop::get()->pssGetApplicationView() : ml::ProcDesktop::getView();
  app->unknown1e8 = view->unknown50;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Its user is tl::TitleApp::wkStandbyLogin (1.0.0: 0x71001423ec, 104 instructions): the game keeps the 16 byte slot that the accessor shares with the back colour
// temporary above the stack copies of apps::SceneBuildInfo and fw::FrameworkConfig, which is the alloca order of a callee inlined into the function. Written in the
// function (a {} block, a temporary, a named accessor, the back colour declared at the top) the slot sits lowest in the frame.
static void resetFirstModelTexture() {
  ml::ScnRenderDrSysParmAcc parm(ml::Scn::get()->unknown38, 0);
  parm.resetModelTexture(0);
}

const char *TitleApp::m_szTitle = "Title";
const char *TitleAppEN::m_szTitle = "Title_english";
const char *TitleAppCN::m_szTitle = "Title_cn_simple";
const char *TitleAppTW::m_szTitle = "Title_cn_original";

// 1.0.0: 0x71001423ec, 104 instructions. The function-local flag is a byte in the writable data of the unit (0x710125c0b2): set after the first setInitialBackCol of the
// black colour and cleared again after the grey one, so the call repeats only when the login is entered again. 0x78 is stored over the default scene description.
bool TitleApp::wkStandbyLogin() {
  static bool isInitialBackCol;
  if (!isInitialBackCol) {
    ml::WinView::setInitialBackCol(mm::Col4::black);
    isInitialBackCol = true;
  }
  now_loading(false);
  apps::SceneBuildInfo buildInfo;
  buildInfo.unknown00 = 0x78;
  fw::FrameworkConfig config;
  config.unknown38 = unknown768;
  if (!apps::FrameworkLauncher::create<TitleApplet>(this, buildInfo, config, nullptr, nullptr)) {
    return false;
  }
  resetFirstModelTexture();
  if (unknown770 != nullptr) {
    unknown770->release();
  }
  unknown770 = nullptr;
  fw::FrameworkMemory::getAllocator(5)->deallocate(unknown778);
  unknown778 = nullptr;
  ml::WinView::setInitialBackCol(mm::Col4(0.6f, 0.6f, 0.6f, 1.0f));
  isInitialBackCol = false;
  return ml::WinProc::wkStandbyLogin();
}

bool TitleApp::wkStandbyLogout() {
  if (LauncherApp::wkStandbyLogout()) {
    ml::WinView::setInitialBackCol(mm::Col4(0.6f, 0.6f, 0.6f, 1.0f));
    return true;
  }
  return false;
}

void TitleApp::execute() {
  if (get() == nullptr) {
    unknown001(m_szTitle);
  }
}

void TitleAppEN::execute() {
  if (TitleApp::get() == nullptr) {
    unknown001(m_szTitle);
    TitleApp::get()->unknown768 = 12;
  }
}

void TitleAppCN::execute() {
  if (TitleApp::get() == nullptr) {
    unknown001(m_szTitle);
    TitleApp::get()->unknown768 = 6;
  }
}

void TitleAppTW::execute() {
  if (TitleApp::get() == nullptr) {
    unknown001(m_szTitle);
    TitleApp::get()->unknown768 = 11;
  }
}

} // namespace tl

template mm::mtl::PtrSingleton<tl::TitleApp>::~PtrSingleton();
