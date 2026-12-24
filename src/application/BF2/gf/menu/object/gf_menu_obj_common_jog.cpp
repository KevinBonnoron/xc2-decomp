#include "gf/menu/object/gf_menu_obj_common_jog.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_flag.h"
#include "gf/menu/gf_menu_object.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_object.h"
#include "ui/ctrl/ui_ctrl_revolve_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: call id; original name unknown.
constexpr u32 unknown001 = 0x4a;

GfMenuObjCommonJog::GfMenuObjCommonJog(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(0), unknown48(nullptr), unknown50(nullptr), unknown58(0), unknown5c(false), unknown5e(0),
      unknown60(0), unknown64(-1) {}

GfMenuObjCommonJog::~GfMenuObjCommonJog() { ; }

void GfMenuObjCommonJog::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
#line 74
    MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.unknown10, listener);
    if (listener != nullptr) {
      listener->release();
    }
    attachExternalCall(unknown001, main.unknown10);
    main.setDisp(false);
    disableInput(main.unknown10);
    ui::UISelectObjList::CreateParam param;
    param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
    unknown28 = ui::UISelectObjList::create(param);
    unknown30 = ui::UISelectObjList::create(param);
    GfMenuObject::initialize();
  }
}

void GfMenuObjCommonJog::finalize() {
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown30);
  GfMenuObject::finalize();
}

void GfMenuObjCommonJog::update() { GfMenuObject::update(); }

void GfMenuObjCommonJog::open(GfMenuCallContext *context, const OpenParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::EventData event;
    event.unknown00 = 0x21;
    event.unknown08 = param.unknown00;
    event.unknown0c = param.unknown04;
    sendEvent(acc.unknown10, event, 0.0f);
    if (context != nullptr) {
      startCallContext(context, unknown001, acc.unknown10);
    }
  }
}

void GfMenuObjCommonJog::close(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::EventData event;
    event.unknown00 = 0x22;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjCommonJog::disable(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::EventData event;
    event.unknown00 = 0x102;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjCommonJog::enable(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::EventData event;
    event.unknown00 = 0x101;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

void GfMenuObjCommonJog::pop(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::EventData event;
    event.unknown00 = 0x103;
    GfMenuObject::sendEvent(context->unknown14, event, 0.0f);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Sets the object the ring control rotates, for GfMenuObjCommonJog::setup (0x710043a58c): the game loads unknown38 before the searchChild call. Without the helper the direct store
// `unknown38->unknownd8 = main.searchChild("IMG_ring")` and a local for the object both give 377 of 377 instructions with 2 differing blocks.
static void setRingRotateObject(ui::UICtrlRevolveSelect *ring, u32 object) { ring->unknownd8 = object; }

bool GfMenuObjCommonJog::setup(u32 menu, int select) {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (!main.isValid()) {
    return false;
  }
  main.setDisp(true);
  if (unknown28->getSize() != 0) {
    for (u32 i = 0; i < unknown28->getSize(); i++) {
      ui::UIObjectAcc item(unknown28->getObject(i));
      item.setTerm();
    }
    unknown28->clear();
  }
  if (unknown30->getSize() != 0) {
    for (u32 i = 0; i < unknown30->getSize(); i++) {
      ui::UIObjectAcc text(unknown30->getObject(i));
      text.setTerm();
    }
    unknown30->clear();
  }
  u8 *table = GfDataBdat::getFP(BDAT_MNU_CMN_JOG);
  if (!GfMenuBdat::isValidBdatID(table, menu)) {
    return false;
  }
  s16 width = 0;
  if (GfDataBdat::getFP(BDAT_MENU_JOG_MS) == nullptr) {
    return false;
  }
  unknown48 = Bdat::getFP(Bdat::getVal(table, "item_sheet", menu).valueString);
  if (unknown48 == nullptr) {
    return false;
  }
  unknown50 = GfDataBdat::getFP(BDAT_MNU_FSMENU);
  if (unknown50 == nullptr) {
    return false;
  }
  const char *themeColor = Bdat::getVal(table, "theme_col", menu).valueString;
  if (select == -1) {
    select = Bdat::getVal(table, "def_select", menu).valueU8;
  }
  int top = Bdat::getIdTop(unknown48);
  for (int i = 0; i < Bdat::getIdCount(unknown48); i++) {
    ui::UIObjectAcc ring(main.unknown10, "LAY_ring");
    ui::UIObjectAcc item(ring.duplicateChild("LAY_item"));
    ui::UIObjectAcc text(ring.duplicateChild("TXT_item"));
    ui::UIObjectAcc icon(item.unknown10, "IMG_item_icon");
    ui::UIObjectAcc lock(item.unknown10, "IMG_item_lock");
    if (select == i) {
      s16 height;
      item.setScale(mm::Vec2(1.0f, 1.0f));
      item.getSize(true, width, height);
    } else {
      item.setScale(mm::Vec2(0.5f, 0.5f));
    }
    int id = top + i;
    u16 sheetId = Bdat::getVal(unknown48, "fs_menu_id", id).valueU16;
    icon.setImageIndex(Bdat::getVal(unknown50, "icon", sheetId).valueU16);
    u16 lockFlag = Bdat::getVal(unknown48, "lock_flag", id).valueU16;
    if (lockFlag != 0) {
      lock.setDisp(GfMenuFlag::get1(lockFlag) == 0);
      icon.setDisp(!lock.isDisp());
    }
    if (themeColor != nullptr) {
      if (icon.isDisp()) {
        icon.setAddColor(themeColor);
      } else {
        lock.setAddColor(themeColor);
      }
      ui::UIObjectAcc(item.unknown10, "IMG_item_theme").setAddColor(themeColor);
    }
    unknown28->addObject(item.unknown10);
    if (unknown48 != nullptr) {
      Bdat::getIdTop(unknown48);
      u32 textId = Bdat::getVal(unknown48, "txt", id).valueU16;
      {
        ui::UIStr str(GfDataBdat::getFP(BDAT_MENU_JOG_MS), textId);
        text.setText(str);
      }
      GfMenuObjUtil::createSyncPlugin(text.unknown10, item.unknown10, 0x3e);
    }
    unknown30->addObject(text.unknown10);
  }
  unknown28->setIndex(select);
  if (unknown38 != nullptr) {
    u16 range = Bdat::getVal(table, "angle_range", menu).valueU16;
    unknown38->resetAngelRange(range);
    unknown38->reset();
    GfMenuObject::setPadLoopSetting(main.unknown10, range == 360);
  } else {
    ui::UICtrlRevolveSelect::RevolveSetting setting;
    {
      mm::Rect<s16> rect;
      main.getLayoutRect("ring", rect);
      setting.unknown14 = Bdat::getVal(table, "start_angle", menu).valueU16;
      setting.unknown00 = Bdat::getVal(table, "angle_range", menu).valueU16;
      setting.unknown02 = 0;
      setting.unknown03 = 0;
      setting.unknown08 = mm::Pnt<s16>(rect.x + rect.width / 2, rect.y + rect.height / 2);
      setting.unknown0c = rect.width / 2 - 40;
      setting.unknown04 = 0.25f;
      setting.unknown10 = 0.5f;
      setting.unknown28 = ui::CURVE_TYPE_SIN90;
      setting.unknown2c = 0.25f;
      unknown58 = ui::UIUtil::getScreenWidth() - rect.x + width / 2;
    }
    unknown38 = ui::UICtrlRevolveSelect::create(main.searchChild("LAY_ring"), setting, unknown28);
    if (unknown38 != nullptr) {
      unknown38->setupEventHanding(main.unknown10, 1);
      setRingRotateObject(unknown38, main.searchChild("IMG_ring"));
      unknown38->moveCenterOffset(mm::Pnt<s16>(unknown58, 0), false);
    }
  }
  GfMenuObject::setupInputSelectionFromList(main.unknown10, *unknown28);
  return true;
}

void GfMenuObjCommonJog::startJogChange(u16 menu, int select) {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  unknown60 = menu;
  unknown64 = select;
  ui::EventData event;
  event.unknown00 = 0x22;
  sendEvent(main.unknown10, event, 0.0f);
  addResultCallContext(main.unknown10, 4, static_cast<u16>(unknown68.size()));
}

void GfMenuObjCommonJog::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    u32 object = m_menuObjCommonJog->unknown28->getSelectObject();
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x80000;
    param.unknown00 = 0.25f;
    param.unknown2c = 1.0f;
    GfMenuObjUtil::startCtrl(object, param, nullptr);
    m_menuObjCommonJog->unknown5c = false;
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    int previous = event.unknown0c;
    m_menuObjCommonJog->unknown40 = m_menuObjCommonJog->unknown28->getSelectObject();
    m_menuObjCommonJog->unknown28->setIndex(index);
    if (previous != -1) {
      bool isUp;
      if (previous < static_cast<int>(index)) {
        if (previous == 0 && index == m_menuObjCommonJog->unknown28->getSize() - 1) {
          isUp = true;
        } else {
          isUp = false;
        }
      } else if (index == 0) {
        isUp = previous != static_cast<int>(m_menuObjCommonJog->unknown28->getSize()) - 1;
      } else {
        isUp = true;
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown20 = 0x20;
      param.unknown00 = 0.25f;
      param.unknown0c = 3;
      if (isUp) {
        param.unknown08 = 0x20;
        u32 ring = acc.searchChild("IMG_ring_roll_up");
        acc.setLayout(ring, "roll_up");
        GfMenuObjUtil::startCtrl(ring, param, nullptr);
      } else {
        param.unknown08 = 0x40;
        u32 ring = acc.searchChild("IMG_ring_roll_down");
        acc.setLayout(ring, "roll_down");
        GfMenuObjUtil::startCtrl(ring, param, nullptr);
      }
    }
    ui::UIObjectAcc text(acc.unknown10, "TXT_item");
    if (m_menuObjCommonJog->unknown48 != nullptr) {
      int top = Bdat::getIdTop(m_menuObjCommonJog->unknown48);
      u32 textId = Bdat::getVal(m_menuObjCommonJog->unknown48, "txt", top + index).valueU16;
      ui::UIStr str(GfDataBdat::getFP(BDAT_MENU_JOG_MS), textId);
      text.setText(str);
    }
    text.setDisp(false);
    break;
  }
  case 0x21:
    if (!m_menuObjCommonJog->unknown5c) {
      u64 param = event.unknown08_u64;
      if (m_menuObjCommonJog->setup(param, param >> 32)) {
        m_menuObjCommonJog->unknown38->moveCenterOffset(mm::Pnt<s16>(0, 0), true);
        m_menuObjCommonJog->unknown5e = param;
        m_menuObjCommonJog->unknown5c = true;
      }
    }
    break;
  case 0x22:
    if (m_menuObjCommonJog->unknown5c && m_menuObjCommonJog->unknown38 != nullptr) {
      ui::UIObjectAcc(acc.unknown10, "TXT_item").setDisp(false);
      m_menuObjCommonJog->unknown38->moveCenterOffset(mm::Pnt<s16>(m_menuObjCommonJog->unknown58, 0), true);
      m_menuObjCommonJog->unknown5c = false;
    }
    break;
  case 8: {
    u32 index = event.unknown08;
    u16 input = event.unknown0c_u16;
    if (input == 1) {
      if (!ui::UIObjectAcc(m_menuObjCommonJog->unknown28->getSelectObject(), "IMG_item_icon").isDisp()) {
        GfMenuObjUtil::playSECommon(2);
      } else {
        u16 menu = Bdat::getVal(m_menuObjCommonJog->unknown48, "fs_menu_id", (index & 0xffff) + 1).valueU16;
        if (menu != 0) {
          u16 next = Bdat::getVal(m_menuObjCommonJog->unknown50, "next_jog", menu).valueU16;
          if (next == 0) {
            u16 layer = Bdat::getVal(m_menuObjCommonJog->unknown50, "layer_id", menu).valueU16;
            if (layer != 0) {
              GfMenuObject::addResultCallContext(acc.unknown10, 3, layer);
            }
          } else {
            m_menuObjCommonJog->startJogChange(next, -1);
          }
        }
        GfMenuObject::addResultCallContext(acc.unknown10, 2, index & 0xffff);
      }
    }
    GfMenuObjUtil::playSECommonFromInput(input);
    break;
  }
  case 0xe:
    if (ui::UICtrlObject::getEventCtrlObjID(event) == 1) {
      m_menuObjCommonJog->listenerItemRevlover(event);
    }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 0x101:
    GfMenuObject::enableInput(acc.unknown10);
    break;
  case 0x102:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 0x103:
    if (!m_menuObjCommonJog->unknown68.empty()) {
      const GfMenuObjCommonJog::unknown002 &last = m_menuObjCommonJog->unknown68.back();
      m_menuObjCommonJog->startJogChange(last.unknown00, last.unknown02);
    }
    break;
  }
}

void GfMenuObjCommonJog::listenerItemRevlover(const ui::EventData &event) {
  switch (ui::UICtrlObject::getEventType(event)) {
  case 0: {
    ui::uiEventParam time;
    ui::UICtrlObject::getEventParam(event, 1, time);
    if (time.valueF32 != 0.0f) {
      u32 object = unknown28->getSelectObject();
      if (object != 0) {
        if (unknown40 == object) {
          return;
        }
        if (unknown40 != 0) {
          GfMenuObjUtil::CtrlParam param;
          param.unknown08 = 0x80000;
          param.unknown00 = time.valueF32;
          param.unknown2c = 0.5f;
          GfMenuObjUtil::startCtrl(unknown40, param, nullptr);
        }
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x80000;
        param.unknown00 = time.valueF32;
        param.unknown2c = 1.0f;
        GfMenuObjUtil::startCtrl(object, param, nullptr);
      }
      ui::uiEventParam angle;
      ui::UICtrlObject::getEventParam(event, 3, angle);
      for (u32 i = 0; i < unknown28->getSize(); i++) {
        ui::UIObjectAcc item(unknown28->getObject(i), "IMG_item_base");
        if (item.isValid()) {
          GfMenuObjUtil::CtrlParam param;
          param.unknown08 = 0x800000;
          param.unknown00 = time.valueF32;
          param.unknown34 = angle.valueF32 * 8.0f * mm::DEG_TO_RAD;
          GfMenuObjUtil::startCtrl(item.unknown10, param, nullptr);
        }
      }
    }
    break;
  }
  case 1:
    ui::UIObjectAcc(unknown28->getSelectObject(), "IMG_item_icon").isDisp();
    break;
  case 2: {
    ui::uiEventParam time;
    ui::UICtrlObject::getEventParam(event, 1, time);
    if (time.valueF32 != 0.0f) {
      GfMenuObjUtil::setChildDisp(unknown18, "IMG_ring_roll_up", false);
      GfMenuObjUtil::setChildDisp(unknown18, "IMG_ring_roll_down", false);
    }
    break;
  }
  case 3:
    if (unknown5c) {
      GfMenuObjUtil::setChildDisp(unknown18, "IMG_ring_roll_up", true);
      GfMenuObjUtil::setChildDisp(unknown18, "IMG_ring_roll_down", true);
      ui::UIObjectAcc item(unknown28->getSelectObject(), "IMG_item_base");
      item.setDisp(true);
      ui::UIObjectAcc main(unknown18, "LAY_main");
      if (main.isValid()) {
        if (unknown60 == 0) {
          addResultCallContext(main.unknown10, 0, 0);
        } else {
          addResultCallContext(main.unknown10, 5, static_cast<u16>(unknown68.size()));
          unknown60 = 0;
        }
      }
      ui::UIObjectAcc(unknown28->getSelectObject(), "IMG_item_icon").isDisp();
    } else {
      ui::UIObjectAcc main(unknown18, "LAY_main");
      if (main.isValid()) {
        if (unknown60 == 0) {
          addResultCallContext(main.unknown10, 1, 0);
        } else {
          ui::EventData reply;
          reply.unknown00 = 0x21;
          reply.unknown08 = unknown60;
          reply.unknown0c = unknown64;
          sendEvent(main.unknown10, reply, 0.0f);
          if (unknown68.empty() || unknown60 != unknown68.back().unknown00) {
            unknown002 entry;
            entry.unknown00 = unknown5e;
            entry.unknown02 = unknown28->getIndex(false);
            unknown68.push_back(entry);
          } else {
            unknown68.pop_back();
          }
          unknown5e = unknown60;
        }
      }
    }
    break;
  }
}

} // namespace gf
