#include "ml/win_view_root.h"

#include <algorithm>

#include "ml/cache_draw.h"
#include "ml/dev_graph.h"
#include "ml/device.h"
#include "ml/lib_main.h"
#include "ml/proc_desktop.h"
#include "ml/reslist.h"
#include "ml/win_proc.h"
#include "ml/win_proc_root.h"
#include "ml/win_view.h"
#include "ml/work_obj_flow_system_pause.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mtl/alloc_handle.h"

namespace ml {

namespace {

// Inferred role: stops WinViewRoot::renderView, set by WinViewRoot::cutOff; original name unknown. Numbered after the
// unknown001 to unknown004 of the other files of the window.cpp unit.
bool unknown005;

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
// sibling build gives a symbol. Tests the fixed full screen bit (bit 1 of the state flags, the bit getFixedFullScreenView searches for). Forms tried
// without the helper: `view->unknown3b8 & 2` in the loop, `(x >> 1) & 1`, a flag local, `!(flags & 2)` with `continue` (47 instructions with the select
// swapped, or 30 instructions); user: getFixedFullScreenView (0x710076b2fc).
bool isFixedFullScreen(const WinView *view) { return (view->unknown3b8 & 2) != 0; }

} // namespace

// 0x710076ae90. 0x80 is the fourth argument of the WorkObj constructor (0x710076aea0). The reslist of the former current views is created with
// 0x80 nodes (the count stored at 0x710076af9c; 0xc00 bytes allocated at 0x710076af2c, the pool loop of the game is the reslist::create loop
// unrolled twice) from the work memory handle at 0x54 (0x710076af3c). unknown005, the cutOff flag, is cleared at 0x710076afa8.
WinViewRoot::WinViewRoot(const char *name, WorkObj *parent) : WorkObj(name, parent, 0x80), m_winView(nullptr), unknown1f8(nullptr), unknown200(nullptr), unknown208(0xffffffff) {
  unknown1b0.create(0x80, unknown54);
  unknown005 = false;
}

WinViewRoot::~WinViewRoot() {}

WinView *WinViewRoot::getView(u32 wid) {
  if (get() == nullptr) {
    return nullptr;
  }
  WorkObj *work = WorkRootState::getWork(wid);
  if (work == nullptr) {
    return nullptr;
  }
  if (WorkRootState::getWork(get(), wid) != nullptr) {
    return static_cast<WinView *>(work);
  }
  if (WorkRootState::isEntryWork(wid, get())) {
    return static_cast<WinView *>(work);
  }
  return nullptr;
}

WinView *WinViewRoot::getCurrent() {
  WinViewRoot *root = get();
  return root != nullptr ? root->m_winView : nullptr;
}

WinView *WinViewRoot::getRootView(WinView *view) {
  WinViewRoot *root = get();
  if (root == nullptr) {
    return nullptr;
  }
  WorkObj *parent = view->m_workObj;
  if (root == parent) {
    return nullptr;
  }
  if (ProcDesktop::getView() == parent) {
    return view;
  }
  return getRootView(static_cast<WinView *>(parent));
}

WinView *WinViewRoot::getPointedView(const mm::Pnt<int> &pos) {
  WinView *pointed = nullptr;
  if (get() != nullptr) {
    for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
      WinView *view = static_cast<WinView *>(node->value);
      if (!view->wkIsWaitException() && view->wkIsActive() && !view->wkIsShutdown()) {
        WinView *child = view->getPointedView(pos);
        if (child != nullptr) {
          pointed = child;
        }
      }
    }
  }
  return pointed;
}

WinProc *WinViewRoot::getCurrentProc() {
  WinViewRoot *root = get();
  return root != nullptr ? root->unknown1f8 : nullptr;
}

void WinViewRoot::destroyProc(const WinProc *proc) {
  WinViewRoot *root = get();
  if (root != nullptr && (root->unknown200 == proc || root->unknown1f8 == proc)) {
    root->unknown1f8 = nullptr;
    root->unknown200 = nullptr;
  }
}

bool WinViewRoot::isCurrent(const WinView *view) {
  WinViewRoot *root = get();
  if (root != nullptr) {
    WinView *current = root->m_winView;
    return current == view && current != nullptr;
  }
  return false;
}

void WinViewRoot::invalidCurrent(WinView *view) {
  WinViewRoot *root = get();
  if (root != nullptr) {
    reslist<u32>::iterator found = std::find<reslist<u32>::iterator, u32>(root->unknown1b0.begin(), root->unknown1b0.end(), view->unknown50);
    if (found != root->unknown1b0.end()) {
      root->unknown1b0.erase(found);
    }
    if (root->unknown1b0.size() > 0) {
      reslist<u32>::iterator best = root->unknown1b0.begin();
      for (reslist<u32>::iterator it = root->unknown1b0.begin(); it != root->unknown1b0.end(); ++it) {
        if (getView(*it)->unknown528 <= getView(*best)->unknown528) {
          best = it;
        }
        if (getView(*it)->unknown50 == root->unknown208) {
          best = it;
          break;
        }
      }
      if (root->m_winView == view) {
        root->m_winView = getView(*best);
      }
    } else {
      root->m_winView = nullptr;
    }
  }
}

void WinViewRoot::setCurrent(WinView *view) {
  WinViewRoot *root = get();
  if (root != nullptr && !view->wkIsShutdown() && view->unknown338.size() != 0 && root->m_winView != view) {
    WinProc *proc = static_cast<WinProc *>(WorkRootState::getWork(view->unknown338.begin()->value));
    WinProc *rootProc = WinProc::pssGetRoot(proc);
    if (proc != nullptr) {
      WinView *current = root->m_winView;
      if (current != nullptr) {
        if (root->unknown1f8 != nullptr && root->unknown200 == rootProc && root->unknown1f8->unknown1ec == 0 && proc->unknown1ec != 0) {
          return;
        }
        root->unknown208 = current->unknown50;
        current->evtFocusOff();
      }
      root->unknown200 = rootProc;
      root->m_winView = view;
      root->unknown1f8 = proc;
      // The game reads the list ends before the wid (0x71007660c8: end, begin, then the wid load of the find loop), which only the
      // locals give; the node is compared with the end node as base pointers, as in ScnPoolObj::release (0x7100740b58).
      reslist<u32>::iterator first = root->unknown1b0.begin();
      reslist<u32>::iterator last = root->unknown1b0.end();
      u32 wid = view->unknown50;
      reslist<u32>::iterator found = std::find<reslist<u32>::iterator, u32>(first, last, wid);
      if (found.unknown00 == root->unknown1b0.m_end) {
        root->unknown1b0.insert(found, wid);
      }
      if (root->m_winView != nullptr) {
        root->m_winView->evtFocusOn();
        WinView *focus = root->m_winView;
        if (focus != nullptr) {
          setParent(focus, focus->getParentView());
        }
      }
    }
  }
}

void WinViewRoot::setParent(WinView *view, WinView *parent) {
  if (get() != nullptr) {
    if (view != nullptr && parent != nullptr) {
      WorkRootState::requestParent(view, parent);
    }
  }
}

// 0x710076b2fc, 47 instructions. The game keeps the three outcomes of the loop body (skipped view, view found, end of the loop) as a state tested with
// (state | 4) & 7, and selects the view with `ne` on the flag word. A bit test written in the loop (`if (view->unknown3b8 & 2)`) gives the same
// state with the select swapped (`eq`, 47 instructions, 1 differing row); with the test as a bool function the select is made before the inlining and
// matches. The same helper is inlined with the loop into resetSize (0x710076b3b8, 56 instructions). The `continue` for the shutdown view is needed for
// the state test (the single `&&` gives 30 instructions).
WinView *WinViewRoot::getFixedFullScreenView() {
  if (get() == nullptr) {
    return nullptr;
  }
  for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
    WinView *view = static_cast<WinView *>(node->value);
    if (view->wkIsShutdown()) {
      continue;
    }
    if (isFixedFullScreen(view)) {
      return view;
    }
  }
  return nullptr;
}

void WinViewRoot::resetSize(s16 width, s16 height) {
  if (get() != nullptr) {
    WinView *fixed = getFixedFullScreenView();
    if (fixed != nullptr) {
      fixed->setSize(width, height);
    }
    WinView *full = getFullScreenView();
    if (full != nullptr) {
      full->setSize(width, height);
    }
  }
}

bool WinViewRoot::isCurrentChild(const WinView *view, const WinView *current) {
  if (current != nullptr && get() != nullptr) {
    for (reslist<WorkObj *>::Node *node = view->wkGetChild()->begin(); node != view->wkGetChild()->end(); node = node->getNext()) {
      WinView *child = static_cast<WinView *>(node->value);
      if (child == current || isCurrentChild(child, current)) {
        return true;
      }
    }
  }
  return false;
}

WinView *WinViewRoot::getView(const char *name) {
  if (get() != nullptr) {
    for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
      WinView *view = static_cast<WinView *>(WorkRootState::getWork(node->value, name));
      if (view != nullptr) {
        return view;
      }
    }
  }
  return nullptr;
}

WinView *WinViewRoot::getFullScreenView() {
  if (get() == nullptr) {
    return nullptr;
  }
  WinView *desktop = ProcDesktop::getView();
  if (desktop == nullptr) {
    return nullptr;
  }
  for (reslist<WorkObj *>::Node *node = desktop->wkGetChild()->begin(); node != desktop->wkGetChild()->end(); node = node->getNext()) {
    WinView *view = static_cast<WinView *>(node->value);
    if (!view->wkIsShutdown()) {
      if (view->unknown3b8 & 1) {
        return view;
      }
      mm::Rect<int> rect = view->getRect(false);
      if (!(view->unknown3b8 & 4) && rect.x == 0 && rect.y == 0 && rect.width == DevGraph::getRootWidth() && rect.height == DevGraph::getRootHeight()) {
        return view;
      }
    }
  }
  return desktop;
}

bool WinViewRoot::isInitialized() {
  WinViewRoot *root = get();
  if (root == nullptr || root->wkIsWaitException()) {
    return false;
  }

  return root->wkIsActive();
}

bool WinViewRoot::wkStandbyLogin() {
  if (!Device::isAllReady() || !LibMain::isInitialized()) {
    return false;
  }
  if (!WorkRoot::isWinDestroy() && !DevGraph::isIgnore() && DevGraph::getRootWidth() == 0) {
    return false;
  }

  return WorkObj::wkStandbyLogin();
}

bool WinViewRoot::wkStandbyLogout() {
  if (unknown60.size() == 0 && WinProcRoot::get() == nullptr) {
    return WorkObj::wkStandbyLogout();
  }

  return false;
}

WinViewRoot *WinViewRoot::create(WorkObj *parent) {
  WinViewRoot *root = new (WorkUtil::getWorkMem()) WinViewRoot("WinViewRoot", parent);
  WorkRootState::entryWork(root, parent, false);
  return root;
}

void WinViewRoot::cutOff(bool cut) { unknown005 = cut; }

void WinViewRoot::renderView() {
  WinViewRoot *root = get();
  if (root == nullptr || unknown005 || root->wkIsShutdown() || ProcDesktop::get() == nullptr) {
    return;
  }
  for (reslist<WorkObj *>::Node *node = get()->wkGetChild()->begin(); node != get()->wkGetChild()->end(); node = node->getNext()) {
    static_cast<WinView *>(node->value)->renderView();
  }
  f32 rate = WorkObjFlowSystemPause::getRate();
  if (rate != 0.0f) {
    DebDraw *draw = DebDraw::get(0xffffffff);
    draw->setOrtho();
    draw->setZComp(false);
    draw->setZWrite(false);
    draw->setCol(0.0f, 0.0f, 0.0f, rate);
    draw->renderRectFill(0, 0, DevGraph::getRootWidth(), DevGraph::getRootHeight());
  }
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::WinViewRoot>::~PtrSingleton();
