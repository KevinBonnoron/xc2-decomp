#include "gf/menu/object/gf_menu_obj_help_hud.h"

#include "fw/fw_pad.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/object/gf_menu_obj_tutorial.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x84;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown002 = 0x101;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown003 = 0x102;

GfMenuObjHelpHud::GfMenuObjHelpHud(u32 handle) : GfMenuObject(handle), unknown24(0), unknown30(this), unknown2c0(false) {}

GfMenuObjHelpHud::~GfMenuObjHelpHud() { ; }

void GfMenuObjHelpHud::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
// __LINE__ must be 111 as in the original file: it is the line argument of operator new.
#line 111
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(main.unknown10, listener);
  if (listener != nullptr) {
    listener->release();
  }
  attachExternalCall(unknown001, main.unknown10);
  GfMenuObject::initialize();
}

void GfMenuObjHelpHud::finalize() { GfMenuObject::finalize(); }

void GfMenuObjHelpHud::update() {
  if (unknown24 != 0) {
    if (GfMenuManager::isOpenFullScreen()) {
      ui::UIObjectAcc acc(unknown18, "IMG_help");
      acc.setImageIndex(0);
      unknown24 = 0;
      unknown30.unknown005();
    } else if (GfMenuObjTutorial::isWaiting()) {
      unknown24 = 0;
      unknown30.unknown005();
      unknown30.unknown002(&GfMenuObjHelpHud::seqPageFadeOut);
      unknown30.unknown002(&GfMenuObjHelpHud::seqPageLoad);
    }
  }
  unknown30.unknown003();
  GfMenuObject::update();
}

void GfMenuObjHelpHud::enable() { unknown144(unknown001, unknown002); }

void GfMenuObjHelpHud::disable() { unknown144(unknown001, unknown003); }

void GfMenuObjHelpHud::ctrlFadeOut(u32 handle) {
  GfMenuObjUtil::CtrlParam param;
  param.unknown08 = 2;
  param.unknown00 = 0.1f;
  param.unknown14 = 2;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

void GfMenuObjHelpHud::ctrlFadeIn(u32 handle) {
  GfMenuObjUtil::CtrlParam param;
  param.unknown08 = 1;
  param.unknown00 = 0.1f;
  GfMenuObjUtil::startCtrl(handle, param, nullptr);
}

bool GfMenuObjHelpHud::seqPageFadeIn() {
  ui::UIObjectAcc acc(unknown18, "IMG_help");
  bool isEnd;
  if (!unknown2c0) {
    ctrlFadeIn(acc.unknown10);
    isEnd = false;
    unknown2c0 = true;
  } else {
    int ctrl = GfMenuObjUtil::getCtrlID(acc.unknown10);
    if (ctrl == -1 || !GfMenuObjUtil::isBusyCtrl(ctrl)) {
      isEnd = true;
      unknown2c0 = false;
    } else {
      isEnd = false;
    }
  }
  return isEnd;
}

bool GfMenuObjHelpHud::seqPageLoad() {
  ui::UIObjectAcc acc(unknown18, "IMG_help");
  if (!unknown2c0) {
    if (unknown24 == 0) {
      acc.setImageIndex(0);
      acc.setDisp(false);
      return true;
    }
    acc.setImageIndex(unknown24);
    unknown2c0 = true;
  }
  if (acc.isStreaming()) {
    return false;
  }
  unknown30.unknown002(&GfMenuObjHelpHud::seqPageFadeIn);
  unknown2c0 = false;
  return true;
}

bool GfMenuObjHelpHud::seqPageFadeOut() {
  ui::UIObjectAcc acc(unknown18, "IMG_help");
  bool isEnd;
  if (!unknown2c0) {
    ctrlFadeOut(acc.unknown10);
    isEnd = false;
    unknown2c0 = true;
  } else {
    int ctrl = GfMenuObjUtil::getCtrlID(acc.unknown10);
    if (ctrl == -1 || !GfMenuObjUtil::isBusyCtrl(ctrl)) {
      isEnd = true;
      unknown2c0 = false;
    } else {
      isEnd = false;
    }
  }
  return isEnd;
}

// Game: 0x71004762ac. The three page cycles (inputs 9, 10 and 11: pages 1-2, 3-4 and 5) are written out: the same cycle as a helper taking the first and the end page
// compiles to 210 instructions against the game's 224 (measured). Each is `page == 0`, then the range test, then the increment with the wrap, the shape that keeps the
// zero test as its own branch (the one-test form `page == 0 || page >= 3` is folded into a range check, 223 instructions).
void GfMenuObjHelpHud::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 8: {
    GfMenuObjHelpHud *hud = m_menuObjHelpHud;
    if (!hud->unknown30.unknown00.empty()) {
      GfMenuObjUtil::playSECommon(2);
      return;
    }
    u32 input = event.unknown0c;
    u32 oldPage = hud->unknown24;
    if (!GfMenuManager::isFieldHudInputEnable()) {
      return;
    }
    if ((ui::UIUtil::getPadData().unknown00 & 0x10) != 0) {
      return;
    }
    switch (input) {
    case 9:
      if (m_menuObjHelpHud->unknown24 == 0) {
        m_menuObjHelpHud->unknown24 = 1;
      } else if (m_menuObjHelpHud->unknown24 >= 3) {
        m_menuObjHelpHud->unknown24 = 1;
      } else {
        m_menuObjHelpHud->unknown24++;
        if (m_menuObjHelpHud->unknown24 >= 3) {
          m_menuObjHelpHud->unknown24 = 0;
        }
      }
      break;
    case 11:
      if (m_menuObjHelpHud->unknown24 == 0) {
        m_menuObjHelpHud->unknown24 = 5;
      } else if (m_menuObjHelpHud->unknown24 >= 6 || m_menuObjHelpHud->unknown24 < 5) {
        m_menuObjHelpHud->unknown24 = 5;
      } else {
        m_menuObjHelpHud->unknown24++;
        if (m_menuObjHelpHud->unknown24 >= 6) {
          m_menuObjHelpHud->unknown24 = 0;
        }
      }
      break;
    case 10:
      if (m_menuObjHelpHud->unknown24 == 0) {
        m_menuObjHelpHud->unknown24 = 3;
      } else if (m_menuObjHelpHud->unknown24 < 3 || m_menuObjHelpHud->unknown24 >= 5) {
        m_menuObjHelpHud->unknown24 = 3;
      } else {
        m_menuObjHelpHud->unknown24++;
        if (m_menuObjHelpHud->unknown24 >= 5) {
          m_menuObjHelpHud->unknown24 = 0;
        }
      }
      break;
    }
    if (oldPage != m_menuObjHelpHud->unknown24) {
      m_menuObjHelpHud->unknown2c0 = false;
      m_menuObjHelpHud->unknown30.unknown002(&GfMenuObjHelpHud::seqPageFadeOut);
      m_menuObjHelpHud->unknown30.unknown002(&GfMenuObjHelpHud::seqPageLoad);
    }
    return;
  }
  case unknown002:
    GfMenuObject::enableInput(acc.unknown10);
    acc.setDispChild(true, "LAY_help");
    acc.setDispChild(false, "IMG_help");
    break;
  case unknown003:
    GfMenuObject::disableInput(acc.unknown10);
    if (m_menuObjHelpHud->unknown24 != 0) {
      m_menuObjHelpHud->unknown24 = 0;
      m_menuObjHelpHud->unknown30.unknown005();
      m_menuObjHelpHud->unknown30.unknown002(&GfMenuObjHelpHud::seqPageFadeOut);
      m_menuObjHelpHud->unknown30.unknown002(&GfMenuObjHelpHud::seqPageLoad);
    }
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjHelpHud>(const mm::mtl::Delegate<bool()> *);
