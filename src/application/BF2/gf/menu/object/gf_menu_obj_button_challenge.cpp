#include "gf/menu/object/gf_menu_obj_button_challenge.h"

#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_arts_palette.h"
#include "gf/menu/object/gf_menu_obj_special_gauge.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_vec2.h"
#include "ui/ctrl/ui_ctrl_manager.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x1c;
// Inferred role: attached call id; original name unknown.
constexpr u32 unknown002 = 0x1b;

GfMenuObjButtonChallenge::unknown003 GfMenuObjButtonChallenge::m_ChallengeData;

// Inferred role: fades out the ring; original name unknown.
static void unknown004(u32 handle) {
  GfMenuObjUtil::CtrlParam param;
  param.unknown00 = 0.25f;
  param.unknown08 = 2;
  GfMenuObjUtil::startCtrl(handle, param, "IMG_ring");
}

GfMenuObjButtonChallenge::GfMenuObjButtonChallenge(u32 handle) : GfMenuObject(handle) {}

GfMenuObjButtonChallenge::~GfMenuObjButtonChallenge() { ; }

void GfMenuObjButtonChallenge::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
  if (ui::UIObjectAcc(main).isValid()) {
    attachExternalCall(unknown002, main);
    attachExternalCall(unknown001, main);
// __LINE__ must be 69 as in the original file: it is the line argument of operator new.
#line 69
    MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    unknown173(main, listener);
  }
  GfMenuObject::initialize();
}

void GfMenuObjButtonChallenge::finalize() { GfMenuObject::finalize(); }

void GfMenuObjButtonChallenge::update() { GfMenuObject::update(); }

bool GfMenuObjButtonChallenge::start(GfMenuCallContext *context, const ChallengeParam &param) {
  bool result = false;
  if (context != nullptr) {
    if (context->getState() == GfMenuCallContext::STATE_UNKNOWN_0) {
      ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown002));
      if (acc.isValid()) {
        m_ChallengeData.unknown00 = static_cast<f32>(param.unknown00) / static_cast<f32>(param.unknown02) * 0.033333335f;
        ui::EventData event;
        m_ChallengeData.unknown04 = param.unknown00;
        m_ChallengeData.unknown06 = param.unknown04;
        m_ChallengeData.unknown08 = param.unknown06;
        event.unknown00 = GfMenuTypes::unknown003_33;
        event.unknown08_ptr = &m_ChallengeData;
        ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
        GfMenuObject::startCallContext(context, unknown002, acc.unknown10);
        result = true;
      }
    }
  }
  return result;
}

void GfMenuObjButtonChallenge::cancel(GfMenuCallContext *context) {
  if (context != nullptr) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
    if (acc.isValid()) {
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_34;
      ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
      GfMenuObject::nextCallContext(context, unknown001);
    }
  }
}

void GfMenuObjButtonChallenge::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  mm::Vec2 scale;
  switch (event.unknown00) {
  case 1:
    unknown0c = 0;
    unknown10 = unknown100(-1, 0);
    acc.setDisp(false);
    break;
  case 3:
  case 0xb:
    switch (unknown0c) {
    case 1: {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.25f;
      param.unknown08 = 1;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "IMG_ring");
      if (ctrl != -1) {
        ui::UIObjectAcc ring(acc.unknown10, "IMG_ring");
        scale = mm::Vec2(5.0f, 5.0f);
        ring.setScale(scale);
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
        unknown10.unknown00 = ctrl;
      }
      unknown0c = 2;
      break;
    }
    case 2: {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = unknown28.unknown00;
      param.unknown08 = 0x40000;
      param.unknown2c = -4.0f;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "IMG_ring");
      if (ctrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
        unknown10.unknown00 = ctrl;
      }
      unknown0c = 3;
      break;
    }
    case 3: {
      unknown004(acc.unknown10);
      GfMenuObject::addResultCallContext(acc.unknown10, 0, 0);
      unknown10.unknown04 = GfMenuObject::registTimer(acc.unknown10, 0, 0.5f, false);
      unknown0c = 4;
      break;
    }
    case 4: {
      GfMenuObject::releaseTimer(acc.unknown10);
      unknown10.unknown00 = -1;
      unknown10.unknown04 = 0;
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown00 = 0.25f;
        param.unknown08 = 2;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_challenge");
      }
      if (unknown18 == 2) {
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_good");
        ui::UIUtil::setDispChild(acc.unknown10, true, "IMG_perfect");
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_miss");
      } else if (unknown18 == 1) {
        ui::UIUtil::setDispChild(acc.unknown10, true, "IMG_good");
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_perfect");
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_miss");
      } else {
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_good");
        ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_perfect");
        ui::UIUtil::setDispChild(acc.unknown10, true, "IMG_miss");
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.25f;
      param.unknown08 = 1;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result");
      if (ctrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
        unknown10.unknown00 = ctrl;
      }
      unknown0c = 5;
      break;
    }
    case 5:
      unknown10.unknown00 = -1;
      unknown10.unknown04 = GfMenuObject::registTimer(acc.unknown10, 0, 1.0f, false);
      unknown0c = 6;
      break;
    case 6: {
      GfMenuObject::releaseTimer(acc.unknown10);
      unknown10.unknown04 = 0;
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.2f;
      param.unknown08 = 2;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result");
      if (ctrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
        unknown10.unknown00 = ctrl;
      }
      GfMenuObjArtsPalette::open();
      GfMenuObjSpecialGauge::open();
      unknown0c = 7;
      break;
    }
    case 7:
      unknown10.unknown00 = -1;
      GfMenuObject::termCallContext(acc.unknown10);
      acc.setDisp(false);
      break;
    }
    break;
  case 8:
    if (event.unknown0c == 9 && unknown0c == 3 && unknown10.unknown00 != -1) {
      GfMenuObjUtil::stopCtrl(unknown10.unknown00);
      GfMenuObjUtil::CtrlParam press;
      press.unknown00 = 0.5f;
      press.unknown08 = 0x40000000;
      press.unknown0c = 4;
      press.unknown38 = 0.75f;
      int pressCtrl = GfMenuObjUtil::startCtrl(acc.unknown10, press, "IMG_btn");
      if (pressCtrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(pressCtrl, acc.unknown10);
        unknown10.unknown00 = pressCtrl;
      }
      {
        ui::UIObjectAcc ring(acc.searchChild("IMG_ring"));
        if (ring.isValid()) {
          ring.getScale(scale);
          u32 size = static_cast<int>(unknown28.unknown04 * ((scale.x - 1.0f) * 0.25f));
          if (size > unknown28.unknown06) {
            GfMenuObject::addResultCallContext(acc.unknown10, 0, 0);
            unknown18 = 0;
          } else if (size > unknown28.unknown08) {
            GfMenuObject::addResultCallContext(acc.unknown10, 0, 2);
            unknown18 = 2;
          } else {
            GfMenuObject::addResultCallContext(acc.unknown10, 0, 1);
            unknown18 = 1;
          }
        }
      }
      unknown004(acc.unknown10);
      unknown0c = 4;
    }
    break;
  case 0x21:
    if (unknown0c == 0 || unknown0c == 5 || unknown0c == 6 || unknown0c == 7) {
      acc.setDisp(true);
      if (unknown10.unknown04 == 0) {
        GfMenuObject::releaseTimer(acc.unknown10);
      }
      if (unknown10.unknown00 != -1) {
        ui::UICtrlManager::get()->stopCtrl(unknown10.unknown00, true, false);
        unknown10.unknown00 = -1;
      }
      ui::UIUtil::setDispChild(acc.unknown10, true, "LAY_challenge");
      ui::UIUtil::setDispChild(acc.unknown10, false, "IMG_ring");
      ui::UIUtil::setDispChild(acc.unknown10, false, "LAY_result");
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.2f;
      param.unknown08 = 1;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_challenge");
      if (ctrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
      }
      unknown0c = 1;
      unknown10.unknown00 = -1;
      unknown10.unknown04 = 0;
      unknown18 = 0;
      unknown28 = *static_cast<const unknown003 *>(event.unknown08_ptr);
      GfMenuObjArtsPalette::close();
      GfMenuObjSpecialGauge::close();
    }
    break;
  case 0x22:
    if (unknown0c != 7) {
      if (unknown10.unknown00 != -1) {
        ui::UICtrlManager::get()->stopCtrl(unknown10.unknown00, true, false);
        unknown10.unknown00 = -1;
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 0.25f;
      param.unknown08 = 2;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_challenge");
      if (ctrl != -1) {
        ui::UICtrlManager::get()->changeEventHandleObject(ctrl, acc.unknown10);
      }
      GfMenuObjArtsPalette::open();
      GfMenuObjSpecialGauge::open();
      unknown0c = 7;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
