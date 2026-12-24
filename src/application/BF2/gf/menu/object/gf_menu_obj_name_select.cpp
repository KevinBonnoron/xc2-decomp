#include "gf/menu/object/gf_menu_obj_name_select.h"

#include "gf/data/gf_data_blade.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: animation of each name when the cursor is on it; original name unknown.
static const char *const unknown001[2] = {"homura_select", "hikari_select"};

// Inferred role: animation of each name once it is chosen; original name unknown.
static const char *const unknown002[2] = {"homura_set", "hikari_set"};

GfMenuObjNameSelect::GfMenuObjNameSelect(u32 handle) : GfMenuObject(handle), m_menuCallContext(nullptr) { m_menuCallContext = GfMenuCallContext::create(); }

GfMenuObjNameSelect::~GfMenuObjNameSelect() { mm::mtl::safeRelease(m_menuCallContext); }

void GfMenuObjNameSelect::initialize() {
  ui::UIObjectAcc acc(unknown18, "LAY_main");
// __LINE__ must be 52 as in the original file: it is the line argument of operator new.
#line 52
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(acc.unknown10, listener);
  if (listener != nullptr) {
    listener->release();
  }
  GfMenuObject::initialize();
}

void GfMenuObjNameSelect::finalize() { GfMenuObject::finalize(); }

void GfMenuObjNameSelect::update() { GfMenuObject::update(); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Forms tried without it in GfMenuObjNameSelect::MainListener::reciveEvent (0x710049f814, 323 instructions): the condition written in the case with the event words first, nested ifs and the
// call context first all lay the 0x41 body out before case 3 (the game puts it after case 0xc); a helper taking the event gives another load order.
static bool isDecideEventOfSelect(u32 flag, u32 other, u32 param, u32 call) { return flag == 1 && other == 0 && param == call; }

void GfMenuObjNameSelect::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObjUtil::unknown002(acc.unknown10);
    GfMenuObject::disableInput(acc.unknown10);
    unknown0c.unknown00[0] = acc.countChild("LAY_select_name@%02d", 1);
    unknown0c.unknown00[1] = 0;
    unknown0c.unknown00[2] = -1;
    break;
  case 3:
    if (event.unknown08 == 1) {
      ui::UIObjectAcc base(acc.unknown10, "IMG_select_base");
      base.startAnimation("fade_in", false);
      GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
      f32 length = base.getAnimationPlaybackLength();
      GfMenuObjUtil::CtrlParam param;
      param.unknown005(1, length);
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_select_name");
    } else if (event.unknown08 == 2) {
      ui::UIManager::get()->terminateLayer(m_menuObjNameSelect->unknown20, true);
    }
    break;
  case 6: {
    int index = event.unknown08;
    int previous = event.unknown0c;
    if (index == -1) {
      break;
    }
    ui::UIObjectAcc base(acc.unknown10, "IMG_select_base");
    base.startAnimation(unknown001[index], false);
    mm::mtl::FixStr<32> name;
    for (int i = 0; i < unknown0c.unknown00[0]; i++) {
      name.format("TXT_select_name@%02d", i + 1);
      ui::UIObjectAcc text(acc.unknown10, name.c_str());
      if (index == i) {
        GfMenuObjUtil::setColDefault(text.unknown10);
      } else {
        GfMenuObjUtil::setColMulandAdd(text.unknown10, "txt_disable");
      }
      name.format("LAY_select_name_cursor@%02d", i + 1);
      acc.setDispChild(index == i, name.c_str());
    }
    if (previous != -1 && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8: {
    int selected = event.unknown08;
    if (event.unknown0c == 1) {
      u32 window = selected != 0 ? 0xb8 : 0xb7;
      GfMenuObjCommonText::open(m_menuObjNameSelect->m_menuCallContext, window, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjNameSelect->m_menuCallContext, acc.unknown10);
      unknown0c.unknown00[2] = selected;
      GfMenuObject::disableInput(acc.unknown10);
    }
    break;
  }
  case 0xc:
    if (unknown0c.unknown00[1] == 0) {
      ui::UIObjectAcc base(acc.unknown10, "IMG_select_base");
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelection(acc.unknown10, 1, unknown0c.unknown00[0]);
      GfMenuObject::enableInput(acc.unknown10);
      GfMenuObjOperationInfo::open(handle, 0, 0, 0);
      GfMenuObjOperationInfo::setGuideDisp(false);
      unknown0c.unknown00[1] = 1;
      GfMenuObject::hookAnimationEvent(0, base.unknown10);
    } else if (unknown0c.unknown00[2] != -1) {
      GfMenuObjUtil::PresetCtrlParam param;
      param.unknown00 = 6;
      param.unknown04 = 1;
      param.unknown10 = 2;
      GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
    }
    break;
  case 0x41:
    if (isDecideEventOfSelect(event.unknown10, event.unknown14, event.unknown0c, m_menuObjNameSelect->m_menuCallContext->unknown10)) {
      unknown0c.unknown00[2] = -1;
    }
    break;
  case 0x42:
    if (unknown0c.unknown00[2] == -1) {
      GfMenuObject::enableInput(acc.unknown10);
    } else {
      ui::UIObjectAcc base(acc.unknown10, "IMG_select_base");
      base.startAnimation(unknown002[unknown0c.unknown00[2]], false);
      GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
      GfDataBlade::setHomuriNameHikari(unknown0c.unknown00[2] == 1);
      mm::mtl::FixStr<32> name;
      f32 length = base.getAnimationPlaybackLength();
      for (int i = 0; i < unknown0c.unknown00[0]; i++) {
        if (i != unknown0c.unknown00[2]) {
          name.format("LAY_select_name@%02d", i + 1);
          GfMenuObjUtil::CtrlParam param;
          param.unknown005(2, length);
          GfMenuObjUtil::startCtrl(acc.unknown10, param, name.c_str());
        }
      }
      GfMenuObjOperationInfo::close();
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
