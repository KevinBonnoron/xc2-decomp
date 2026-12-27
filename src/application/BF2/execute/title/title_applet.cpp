#include "execute/title/title_applet.h"

#include "execute/title/title_main.h"
#include "gf/event/gf_event.h"
#include "gf/gf_manager.h"
#include "ml/win_view.h"
#include "mm_math/mm_col4.h"

namespace tl {

TitleApplet::TitleApplet() {}

TitleApplet::~TitleApplet() {}

void TitleApplet::initialize(const fw::Framework &framework) {
  gf::GfSetupParam param;
  param.unknown00 = m_scn;
  param.unknown08 = m_winView;
  param.unknown10 = m_winProc;
  param.unknown24 = gf::EXEC_STATE_UNKNOWN_2;
  m_winView->unknown514 = mm::Col4::black;
  gf::GfManager::build(param);
  TitleMain::create();
}

void TitleApplet::finalize(const fw::Framework &framework) {
  TitleMain::destroy();
  gf::GfManager::destroy();
}

void TitleApplet::update(const fw::UpdateInfo &info) {
  gf::GfManager::update(info);
  TitleMain::update(info);
}

void TitleApplet::postUpdate(const fw::UpdateInfo &info) { gf::GfManager::postUpdate(info); }

} // namespace tl
