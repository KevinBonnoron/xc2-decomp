#include "apps/launcher_app.h"

#include "apps/framework_launcher.h"
#include "framework/applet.h"
#include "framework/framework.h"
#include "ml/proc_desktop.h"
#include "ml/reslist.h"
#include "ml/win_view.h"

namespace apps {

LauncherApp::LauncherApp(const char *name, ml::WorkObj *parent, int childNum)
    : WinProc(name, parent, childNum), m_debugInfo(true), unknown609(false), unknown610(0), unknown618(false), unknown698(0), unknown6a0(0), unknown750(nullptr), unknown758(nullptr) {
  ml::WorkCpu::registErrorCB(this);
  unknowna0 |= 0x800;
}

LauncherApp::~LauncherApp() {
  destroyMenu();
  destroyDebugDraw();
  ml::WorkCpu::unregistErrorCB(this);
  if (unknown609) {
    unknown609 = false;
    ml::ProcDesktop::executeSelectApp();
  }
}

void LauncherApp::destroyMenu() {
  for (unknown001 **it = unknown1f8.begin(); it != unknown1f8.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
  }
  unknown1f8.clear();
}

void LauncherApp::destroyDebugDraw() {
  for (unknown002 **it = unknown400.begin(); it != unknown400.end(); ++it) {
    if (*it != nullptr) {
      delete *it;
    }
  }
  unknown400.clear();
}

void LauncherApp::wkUpdate() {}

void LauncherApp::wkRender() {
  if (ml::WinView::getView(true) == FrameworkLauncher::getView()) {
    FrameworkLauncher::drawTask();
    if (m_debugInfo) {
      for (unknown002 **it = unknown400.begin(); it != unknown400.end(); ++it) {
        (*it)->unknown001(this, FrameworkLauncher::getScn(), FrameworkLauncher::getView());
      }
    }
  }
}

ml::WinView *LauncherApp::getView() { return FrameworkLauncher::getView(); }

bool LauncherApp::isDebugInfo() const { return m_debugInfo; }

ml::Scn *LauncherApp::getScn() { return FrameworkLauncher::getScn(); }

void LauncherApp::wkTail() {}

bool LauncherApp::wkStandbyLogout() {
  if (FrameworkLauncher::destroy() && unknown60.size() == 0) {
    return WinProc::wkStandbyLogout();
  }
  return false;
}

bool LauncherApp::OnMouseButtonDown(ml::EventView *view) { return false; }

bool LauncherApp::OnFMenuSelect(ml::EventFloatingMenu *event) { return false; }

bool LauncherApp::OnKeyDown(ml::EventView *view) { return false; }

bool LauncherApp::OnCButtonSelect(ml::EventButton *event) { return false; }

// 0x71000020d8. The menu items are walked as a `do` loop behind the `begin() != end()` test: the `for` and `while` forms (also with `it++`, an item
// local, an index loop) give 41 instructions against the game's 44, with a post-indexed load and one `orr w0, wzr, #1` block shared by both returns.
bool LauncherApp::OnFileEvent(ml::EventFileTh *event) {
  if (event == nullptr) {
    return false;
  }
  fw::Applet *applet = getApplet();
  if (applet != nullptr && applet->OnFileEvent(event)) {
    return true;
  }
  if (!unknown1f8.empty()) {
    unknown001 **it = unknown1f8.begin();
    if (it != unknown1f8.end()) {
      do {
        if ((*it)->OnFileEvent(event)) {
          return true;
        }
        ++it;
      } while (it != unknown1f8.end());
    }
  }
  return false;
}

fw::Applet *LauncherApp::getApplet() {
  fw::Framework *framework = fw::Framework::get();
  if (framework != nullptr) {
    return framework->getApplet();
  }
  return nullptr;
}

void LauncherApp::OnPauseTrigger(bool isPause, const char *name) {
  fw::Applet *applet = getApplet();
  if (applet != nullptr) {
    applet->OnPauseTrigger(isPause, name);
  }
}

void LauncherApp::OnSystemPause(unsigned int reason) {
  fw::Applet *applet = getApplet();
  if (applet != nullptr) {
    applet->OnSystemPause(reason);
  }
}

void LauncherApp::OnShutdownForce() {
  fw::Applet *applet = getApplet();
  if (applet != nullptr) {
    applet->OnShutdownForce();
  }
}

void LauncherApp::OnViewResize(ml::EventView *event) {
  fw::Applet *applet = getApplet();
  if (applet != nullptr) {
    applet->OnViewResize(event);
  }
}

void LauncherApp::errcbCallback(ml::CPUID cpu, unsigned long value) {}

void LauncherApp::setDebugInfo(bool isDebugInfo) { m_debugInfo = isDebugInfo; }

void LauncherApp::createSelector() {}

} // namespace apps
