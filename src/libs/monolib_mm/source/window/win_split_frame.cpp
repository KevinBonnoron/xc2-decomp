#include "ml/win_split_frame.h"

#include <string.h>

#include "ml/dev_graph.h"
#include "ml/threadval.h"
#include "ml/win_view.h"
#include "ml/win_view_frame.h"
#include "ml/win_view_port.h"
#include "ml/win_view_root.h"
#include "ml/work_obj.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/fixstr.h"

namespace ml {

WinSplitFrame::~WinSplitFrame() {}

s16 WinSplitFrame::getSplitLine() const { return m_splitHolizon ? unknown10 : unknown0c; }

void WinSplitFrame::setSplitLine(s16 line) {
  if (m_splitHolizon) {
    unknown10 = line;
  } else {
    unknown0c = line;
  }
  limit();
}

void WinSplitFrame::setup(WinView *view, bool isHorizontal, WinView *view1, WinView *view2) {
  m_winView = view;
  m_splitHolizon = isHorizontal;
  unknown14 = -1;
  unknown18 = -1;
  // setupView is called in both arms: the single call after the if costs 265 against the threshold 275 and setup inlines into
  // WinView::createSplitView (61 instructions against the game's 26); with both calls the cost passes it and BranchFolding merges them.
  if (isHorizontal) {
    s16 half = m_winView->getSize(false).y / 2;
    unknown0c = 0;
    unknown10 = half;
    setupView(view1, view2);
  } else {
    s16 half = m_winView->getSize(false).x / 2;
    unknown0c = half;
    unknown10 = 0;
    setupView(view1, view2);
  }
}

void WinSplitFrame::setupView(WinView *view1, WinView *view2) {
  mm::mtl::FixStr<64> name = m_winView->WorkObj::unknown08;
  name += "1";
  unknown14 = view1->unknown50;
  const WinView::RENDER_INFO *info = m_winView->unknown1b8.m_front;
  mm::Pnt<int> pos = mm::Pnt<int>::zero;
  mm::Pnt<int> size = info->m_winViewPort.m_workSize;
  mm::Rect<int> rect1(pos.x, pos.y, size.x, size.y);
  if (m_splitHolizon) {
    rect1.height = unknown10;
  } else {
    rect1.width = unknown0c;
  }
  view1->setRect(rect1);
  view1->setTitle(name.c_str());
  view1->unknown207(m_winView->unknown514);
  memcpy(view1->unknown1b8.m_front, view1->unknown1b8.m_back, sizeof(WinView::RENDER_INFO));
  m_winView->setRootRenderWID(view1);
  name = m_winView->WorkObj::unknown08;
  name += "2";
  unknown18 = view2->unknown50;
  info = m_winView->unknown1b8.m_front;
  rect1.unknown00.set(mm::Pnt<int>::zero);
  rect1.unknown08.set(info->m_winViewPort.m_workSize);
  if (m_splitHolizon) {
    rect1.y = static_cast<s16>(unknown10 + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60);
    rect1.height -= rect1.y;
  } else {
    rect1.x = static_cast<s16>(unknown0c + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60);
    rect1.width -= rect1.x;
  }
  view2->setRect(rect1);
  view2->setTitle(name.c_str());
  view2->unknown207(m_winView->unknown514);
  memcpy(view2->unknown1b8.m_front, view2->unknown1b8.m_back, sizeof(WinView::RENDER_INFO));
  m_winView->setRootRenderWID(view2);
}

void WinSplitFrame::apply() {
  if (WinViewRoot::get() != nullptr) {
    WinView *view1 = getView1();
    WinView *view2 = getView2();
    if (view1 != nullptr) {
      view1->setRect(getWorkRect1(true));
      view1->applyRect();
    }
    if (view2 != nullptr) {
      view2->setRect(getWorkRect2(true));
      view2->applyRect();
    }
  }
}

WinView *WinSplitFrame::getView1() { return WinViewRoot::getView(unknown14); }

WinView *WinSplitFrame::getView2() { return WinViewRoot::getView(unknown18); }

const WinView *WinSplitFrame::getView1() const { return WinViewRoot::getView(unknown14); }

const WinView *WinSplitFrame::getView2() const { return WinViewRoot::getView(unknown18); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: WinSplitFrame::limit (0x7100763548). Written as two ifs in the caller, or with the bounds passed by value, 7 register rows differ.
static inline void limitSplitLine(s32 &line, const s16 &border, int height) {
  if (line < static_cast<s16>(-border)) {
    line = static_cast<s16>(-border);
  }
  if (line > height) {
    line = height;
  }
}

void WinSplitFrame::limit() {
  mm::Pnt<int> size;
  if (!(m_winView->unknown3b8 & 1)) {
    size = m_winView->unknown1b8.m_back->m_winViewPort.unknown00;
  } else {
    size.x = DevGraph::getRootWidth();
    size.y = DevGraph::getRootHeight();
  }
  if (unknown0c < 0) {
    unknown0c = 0;
  }
  if (unknown0c > static_cast<s16>(size.x + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60)) {
    unknown0c = static_cast<s16>(size.x + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60);
  }
  limitSplitLine(unknown10, m_winView->unknown1b8.m_front->m_winViewFrame.unknown60, size.y);
  WinView *view1 = getView1();
  view1->setRect(getWorkRect1(true));
  WinView *view2 = getView2();
  view2->setRect(getWorkRect2(true));
}

mm::Rect<int> WinSplitFrame::getWorkRect1(bool isBack) const {
  const WinView::RENDER_INFO *info = isBack ? m_winView->unknown1b8.m_back : m_winView->unknown1b8.m_front;
  mm::Pnt<int> pos = mm::Pnt<int>::zero;
  mm::Pnt<int> size = info->m_winViewPort.m_workSize;
  mm::Rect<int> rect(pos.x, pos.y, size.x, size.y);
  if (m_splitHolizon) {
    rect.height = unknown10;
  } else {
    rect.width = unknown0c;
  }
  return rect;
}

mm::Rect<int> WinSplitFrame::getWorkRect2(bool isBack) const {
  const WinView::RENDER_INFO *info = isBack ? m_winView->unknown1b8.m_back : m_winView->unknown1b8.m_front;
  mm::Rect<int> rect(mm::Pnt<int>::zero, info->m_winViewPort.m_workSize);
  if (m_splitHolizon) {
    // The game loads the front frame again in each branch after the stores to the rect (ldr x9, [x9] at 1.0.0: 0x71007632cc
    // and 0x71007632f0). The border is a 16 bit value added to the split line and truncated to s16 (ldrh, add, sxth).
    rect.y = static_cast<s16>(unknown10 + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60);
    rect.height -= rect.y;
  } else {
    rect.x = static_cast<s16>(unknown0c + m_winView->unknown1b8.m_front->m_winViewFrame.unknown60);
    rect.width -= rect.x;
  }
  return rect;
}

bool WinSplitFrame::isActive() const {
  const WinView *view1 = getView1();
  const WinView *view2 = getView2();
  return view1 != nullptr || view2 != nullptr;
}

mm::Rect<int> WinSplitFrame::getScissorRect1() const {
  mm::Pnt<int> screen = m_winView->unknown1b8.m_front->m_winViewPort.unknown00;
  if (m_winView->unknown3b8 & 1) {
    screen = mm::Pnt<int>(DevGraph::getRootWidth(), DevGraph::getRootHeight());
  }
  return unknown001(getWorkRect1(false), screen);
}

mm::Rect<int> WinSplitFrame::getClientScissorRect1() const {
  mm::Pnt<int> screen;
  if (!(m_winView->unknown3b8 & 1)) {
    const WinView::RENDER_INFO *info = m_winView->unknown1b8.m_front;
    // WinView::getClientSize written out again: its call, inlined in this unit (window.cpp), gives the same code except
    // the order of two loads. The game loads the client position first (ldp w8, w9, [x10, #0x18] at 1.0.0:
    // 0x71007638b4) and the size after it (ldp w11, w12, [x10] at 0x71007638b8); the call form loads the size first. The
    // copy of the position places that load.
    mm::Pnt<int> pos = info->m_winViewPort.unknown18;
    screen.x = info->m_winViewPort.unknown00.x - pos.x - info->m_winViewPort.unknown20.x;
    screen.y = info->m_winViewPort.unknown00.y - pos.y - info->m_winViewPort.unknown20.y;
  } else {
    screen.x = DevGraph::getRootWidth();
    screen.y = DevGraph::getRootHeight();
  }
  return unknown001(getWorkRect1(false), screen);
}

mm::Rect<int> WinSplitFrame::getScissorRect2() const {
  mm::Pnt<int> screen = m_winView->unknown1b8.m_front->m_winViewPort.unknown00;
  if (m_winView->unknown3b8 & 1) {
    screen = mm::Pnt<int>(DevGraph::getRootWidth(), DevGraph::getRootHeight());
  }
  return unknown001(getWorkRect2(false), screen);
}

mm::Rect<int> WinSplitFrame::getClientScissorRect2() const {
  mm::Pnt<int> screen;
  if (!(m_winView->unknown3b8 & 1)) {
    const WinView::RENDER_INFO *info = m_winView->unknown1b8.m_front;
    mm::Pnt<int> pos = info->m_winViewPort.unknown18;
    screen.x = info->m_winViewPort.unknown00.x - pos.x - info->m_winViewPort.unknown20.x;
    screen.y = info->m_winViewPort.unknown00.y - pos.y - info->m_winViewPort.unknown20.y;
  } else {
    screen.x = DevGraph::getRootWidth();
    screen.y = DevGraph::getRootHeight();
  }
  return unknown001(getWorkRect2(false), screen);
}

} // namespace ml
