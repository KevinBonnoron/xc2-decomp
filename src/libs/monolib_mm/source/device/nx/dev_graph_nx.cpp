#include "device/nx/dev_graph_nx.h"

#include "font/color.h"
#include "font/write_str.h"
#include "grlib/cglib_manager.h"
#include "grlib/cglib_state.h"
#include "ml/cache_draw.h"
#include "ml/deb_draw_cmd.h"
#include "ml/dev_clock.h"
#include "ml/dev_file_th.h"
#include "ml/ml_mem.h"
#include "ml/reslist.h"
#include "ml/win_proc_root.h"
#include "ml/win_view_root.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

namespace {

// Inferred role: font name set by entrySasakiFont; original name unknown.
mm::mtl::FixStr<64> unknown116;

} // namespace

DevGraphNx::DevGraphNx(const char *name, WorkObj *parent) : DevGraph(name, parent), unknown370(0), unknown6d0(nullptr) {}

int DevGraphNx::getRootWidthSys() { return WorkRoot::getWidth(); }

int DevGraphNx::getRootHeightSys() { return WorkRoot::getHeight(); }

f32 DevGraphNx::getCostSys() const {
  u32 time = grlib::CGLibManager::get()->getGpuTimeStamp();
  return static_cast<f32>(time / 1000) * 0.000001f / getFrameSyncSec() * 100.0f + 3.0f;
}

void DevGraphNx::grSetViewportSys(const mm::Rect<int> &viewport, int index) {
  grlib::CGLibState::setOnlyViewport(grlib::LibMainStateViewPort(viewport.x, viewport.y, viewport.width, viewport.height, 0.0f, 1.0f));
}

void DevGraphNx::grSetScissorSys(const mm::Rect<int> &scissor) { grlib::CGLibState::setOnlyScissor(grlib::LibMainStateViewPort(scissor.x, scissor.y, scissor.width, scissor.height, 0.0f, 1.0f)); }

void DevGraphNx::getPersSys(mm::Mat44 &matrix, f32 fovy, f32 near, f32 far) {
  matrix.unknown022(fovy, DevGraph::getAspect(), near, far);
  if (m_enableFrustum) {
    f32 right = static_cast<f32>(m_frustumPort.width) - static_cast<f32>(DevGraph::getRootWidth() / 2);
    f32 left = static_cast<f32>(m_frustumPort.x) - static_cast<f32>(DevGraph::getRootWidth() / 2);
    f32 top = static_cast<f32>(m_frustumPort.y) - static_cast<f32>(DevGraph::getRootHeight() / 2);
    f32 bottom = static_cast<f32>(m_frustumPort.height) - static_cast<f32>(DevGraph::getRootHeight() / 2);
    matrix.rows[0][2] = (right + left) / (right - left);
    matrix.rows[1][2] = (top + bottom) / (top - bottom);
    f32 near2 = near + near;
    f32 scaleX = near2 / matrix.rows[0][0] * (static_cast<f32>(m_frustumPort.width - m_frustumPort.x) / static_cast<f32>(DevGraph::getRootWidth()));
    f32 scaleY = near2 / matrix.rows[1][1] * (static_cast<f32>(m_frustumPort.height - m_frustumPort.y) / static_cast<f32>(DevGraph::getRootHeight()));
    matrix.rows[0][0] = near2 / scaleX;
    matrix.rows[1][1] = near2 / scaleY;
  }
}

void DevGraphNx::renderBeginSys() {
  if (get() != nullptr) {
    setRenderState(RSTAT_UNKNOWN_0);
    grClearScreen();
  }
}

void DevGraphNx::renderEndSys() {
  if (get() != nullptr) {
    setRenderState(RSTAT_UNKNOWN_1);
  }
}

void DevGraphNx::renderSyncSys() {
  if (DevGraph::get() == nullptr || wkIsShutdown()) {
    return;
  }
  WorkCpu::runThread(WorkCpu::getRenderCPUID(), thSync, this, nullptr, nullptr, false, WKCPU_SYNC_UNKNOWN_1);
  // Decision 62: when getTimeNow fails the loop compares time, never written (cbz x23 at 0x7100722ab0 and tbnz w8, #4 at 0x7100722ab8 to the compare). With `f32 time = 0.0f;`: 113 instructions
  // against 112.
  f32 time;
  do {
    DevClock::getTimeNow(time, WorkCpu::getBeginClock(true));
  } while (!(DevGraph::getFrameSyncSec() * 0.997f < time));
}

u32 DevGraphNx::thSync(void *argument, void *userData) {
  grlib::CGLibManager::get()->swap();
  setRenderState(RSTAT_UNKNOWN_2);
  return 0;
}

void DevGraphNx::resetSizeSys(s16 width, s16 height) {}

u32 DevGraphNx::fontGetWidthSys(const char *text, FONT_STYLE style, f32 scale) {
  WriteStr writer;
  writer.set_font(&static_cast<DevGraphNx *>(get())->m_fontSys);
  writer.set_scale(scale, scale);
  return writer.calc_string_width(text);
}

u32 DevGraphNx::fontGetHeightSys(FONT_STYLE style, f32 scale) {
  WriteStr writer;
  writer.set_font(&static_cast<DevGraphNx *>(get())->m_fontSys);
  return writer.get_origin_size() * scale;
}

void DevGraphNx::fontDrawSys(s16 x, s16 y, f32 scaleX, f32 scaleY, const char *text, const mm::Col4 *color, bool isShadow) {
  WriteStr writer;
  writer.set_font(&static_cast<DevGraphNx *>(get())->m_fontSys);
  writer.set_pos(x, y);
  writer.set_scale(scaleX, scaleY);
  if (color != nullptr) {
    writer.set_color(Color(color->r * 255.0f, color->g * 255.0f, color->b * 255.0f, color->a * 255.0f));
  }
  writer.print(text, false);
}

void DevGraphNx::wkUpdate() {}

void DevGraphNx::wkRender() {}

bool DevGraphNx::wkStandbyLogin() {
  if (!DevGraph::wkStandbyLogin()) {
    return false;
  }
  if (!WorkRoot::isWinDestroy()) {
    WorkCpu::runThread(WorkCpu::getRenderCPUID(), thInitialize, this, nullptr, nullptr, false, WKCPU_SYNC_UNKNOWN_0);
    new (WorkUtil::getWorkMem()) DebDrawCmd();
  }
  return true;
}

bool DevGraphNx::initGL() {
  bool result = grlib::CGLibManager::get()->deviceInit();
  DevFileParamTh param;
  param._08 = MlMem::getProductMem();
  param.unknown00 = unknown116.c_str();
  int size;
  void *data = DevFileTh::readFileBlock(param, &size, nullptr);
  DevGraphNx *graph = static_cast<DevGraphNx *>(get());
  graph->unknown6d0 = data;
  if (data != nullptr) {
    graph->m_fontSys.construct(data, size);
  }
  return result;
}

u32 DevGraphNx::thInitialize(void *argument, void *userData) { return initGL(); }

bool DevGraphNx::wkStandbyLogout() {
  if (unknown60.size() != 0 || WinProcRoot::get() != nullptr || WinViewRoot::get() != nullptr) {
    return false;
  }
  if (unknown6d0 != nullptr) {
    m_fontSys.destroy();
    MTL_SAFE_FREE(unknown6d0);
  }
  // The game inlines getOnly here (0x7100722f8c), which does not read its argument, so the original expression cannot be
  // checked; 0xffffffff is what the callers outside the unit pass (Scn::draw).
  delete DebDraw::getOnly(0xffffffff);
  if (grlib::CGLibManager::get() != nullptr && grlib::CGLibManager::get()->isRelease()) {
    WorkCpu::runThread(WorkCpu::getRenderCPUID(), thDestroy, this, nullptr, nullptr, false, WKCPU_SYNC_UNKNOWN_0);
    return false;
  }
  return DevGraph::wkStandbyLogout();
}

u32 DevGraphNx::thDestroy(void *argument, void *userData) {
  grlib::CGLibManager::get()->deviceRelease();
  return 1;
}

void DevGraphNx::entrySasakiFont(const char *name) { unknown116 = name; }

void DevGraphNx::getOrthoSys(mm::Mat44 &matrix) {
  int width = DevGraph::getRootWidth();
  int height = DevGraph::getRootHeight();
  if (width > 0 && height > 0) {
    f32 top = m_frustumPort.y / static_cast<f32>(height) * DevGraph::getRenderH();
    f32 bottom = m_frustumPort.height / static_cast<f32>(height) * DevGraph::getRenderH();
    f32 left = m_frustumPort.x / static_cast<f32>(width) * DevGraph::getRenderW();
    f32 right = m_frustumPort.width / static_cast<f32>(width) * DevGraph::getRenderW();
    matrix = mm::Mat44(
        2.0f / (right - left), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f / (top - bottom), 0.0f, 0.0f, 0.0f, 0.0f, 2.0f, 0.0f, -(right + left) / (right - left), -(top + bottom) / (top - bottom), -1.0f, 1.0f);
  } else {
    matrix = mm::Mat44::identity;
  }
}

} // namespace ml
