#include "execute/title/title_app.h"

#include <math.h>
#include <string.h>

#include "apps/framework_launcher.h"
#include "apps/scene_build_info.h"
#include "execute/title/title_applet.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "layer/layer_acc_manager.h"
#include "layer/layer_acc_mem_obj.h"
#include "layer/layer_base.h"
#include "layer/layer_obj_manager.h"
#include "ml/proc_desktop.h"
#include "ml/scn.h"
#include "ml/win_proc.h"
#include "ml/win_view.h"
#include "ml/work_cpu.h"
#include "ml/work_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/allocator.h"
#include "scn/scn_render_dr_sys_parm_acc.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib
namespace layer {
class LayerManager;
} // namespace layer

namespace tl {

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

void TitleApp::now_loading(bool isEnd) {
  if (!isEnd) {
    if (unknown770 == nullptr) {
      if (ml::Scn::get() != nullptr && mm::mtl::PtrSingleton<layer::LayerManager>::get() != nullptr) {
        layer::LayerAccManager manager;
        unknown770 = manager.createMemObj(1280, 720, static_cast<layer::LayerMemType>(1));
        layer::LayerAccMemObj memAcc(unknown770);
        grlib::CGLibTextureBuffer *texture = memAcc.getTexture();
        ml::ScnRenderDrSysParmAcc parm(ml::Scn::get()->unknown38, 0);
        ml::ScnRenderDrMdlTexture modelTexture;
        modelTexture.unknown001(texture, 0, true);
        parm.setModelTexture(modelTexture);
        unknown778 = static_cast<u8 *>(fw::FrameworkMemory::getAllocator(5)->allocate(0x1000, 4));
        memset(unknown778, 0, 0x1000);
      }
    } else {
      u8 *dots = unknown778;
      for (u32 i = 0; i < 0x1000; i++) {
        dots[i] = mm::max(dots[i] - 16, 0);
      }
      f32 time = static_cast<f32>(static_cast<u16>(ml::WorkCpu::getFrameCount())) * 0.05f;
      s32 count = (static_cast<s32>(time / 3.1415927f) & 3) + 5;
      if (count == 8) {
        count = 6;
      }
      for (s32 i = 0; i < count; i++) {
        f32 angle = i * 6.2831855f / count + time * 0.7f;
        f32 radius = sinf(time) * 31.0f;
        s32 x = cosf(angle) * radius;
        s32 y = radius * sinf(angle);
        dots[(32 + y) * 64 + 32 + x] = 0xff;
      }
      layer::LayerAccMemObj memAcc(unknown770);
      u8 *source = unknown778;
      u8 *buffer = static_cast<u8 *>(memAcc.getMemBufer());
      u32 width = memAcc.getMemWidth();
      u32 height = memAcc.getMemHeight();
      memset(buffer, 0, width * 3 * height);
      u8 *row = buffer + (width * 624 + 1184) * 3;
      for (u32 y = 0; y < 64; y++) {
        u8 *src = source;
        u8 *dst = row;
        for (u32 x = 0; x < 64; x++) {
          u32 value = *src;
          dst[0] = value;
          dst[1] = *src;
          dst[2] = value * 4 > 255 ? 255 : value * 4;
          src++;
          dst += 3;
        }
        source += 64;
        row += width * 3;
      }
      memAcc.updateMemBufer();
    }
  } else {
    ml::ScnRenderDrSysParmAcc parm(ml::Scn::get()->unknown38, 0);
    parm.resetModelTexture(0);
    if (unknown770 != nullptr) {
      unknown770->release();
    }
    unknown770 = nullptr;
    fw::FrameworkMemory::getAllocator(5)->deallocate(unknown778);
    unknown778 = nullptr;
  }
}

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
