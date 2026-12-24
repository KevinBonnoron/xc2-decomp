#include "gf/menu/object/gf_menu_obj_combo_route.h"

#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_element_combo_adapter.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x5e;

// Inferred role: cursor images of the combo route; original name unknown.
static const char *const unknown002[] = {
    "IMG_root_cursor@0101", "IMG_root_cursor@0201", "IMG_root_cursor@0202", "IMG_root_cursor@0301", "IMG_root_cursor@0302", "IMG_root_cursor@0303", "IMG_root_cursor@0304"};

// Inferred role: root layouts of the combo route; original name unknown.
static const char *const unknown003[] = {"LAY_root@0101", "LAY_root@0201", "LAY_root@0202", "LAY_root@0301", "LAY_root@0302", "LAY_root@0303", "LAY_root@0304"};

// Inferred role: root icons of the combo route; original name unknown.
static const char *const unknown004[] = {"IMG_root_icon@0101", "IMG_root_icon@0201", "IMG_root_icon@0202", "IMG_root_icon@0301", "IMG_root_icon@0302", "IMG_root_icon@0303", "IMG_root_icon@0304"};

// Inferred role: effect names of the last four routes; original name unknown.
static const char *const unknown005[] = {"TXT_eff_name@0301", "TXT_eff_name@0302", "TXT_eff_name@0303", "TXT_eff_name@0304"};

GfMenuObjComboRoute::GfMenuObjComboRoute(u32 handle) : GfMenuObject(handle) {
  for (u32 i = 0; i < 8; i++) {
    unknown24[i] = -1;
  }
}

GfMenuObjComboRoute::~GfMenuObjComboRoute() { ; }

void GfMenuObjComboRoute::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 81 as in the original file: it is the line argument of operator new.
#line 81
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(main, listener);
  if (listener != nullptr) {
    listener->release();
  }
  attachExternalCall(unknown001, main);
  GfMenuObject::initialize();
}

void GfMenuObjComboRoute::finalize() { GfMenuObject::finalize(); }

void GfMenuObjComboRoute::update() { GfMenuObject::update(); }

void GfMenuObjComboRoute::close() { GF_MENU_REQUEST_EVENT(unknown001, GfMenuTypes::unknown003_34); }

void GfMenuObjComboRoute::disp(bool isDisp) { unknown154(unknown001, isDisp); }

void GfMenuObjComboRoute::open() { GF_MENU_REQUEST_EVENT(unknown001, GfMenuTypes::unknown003_33); }

void GfMenuObjComboRoute::setupComboRoute(ui::UIObjectAcc &acc) {
  for (u32 i = 0; i < 7; i++) {
    GfMenuElementComboAdapter::createReferenceRoute(acc.searchChild(unknown003[i]), 5, i, true);
  }
  for (u32 i = 0; i < 7; i++) {
    GfMenuElementComboAdapter::createReferenceRoute(acc.searchChild(unknown004[i]), 1, i, true);
  }
  for (u32 i = 0; i < 4; i++) {
    GfMenuElementComboAdapter::createReferenceRoute(acc.searchChild(unknown005[i]), 2, i + 3, true);
  }
  for (u32 i = 0; i < 7; i++) {
    GfMenuElementComboAdapter::createReferenceRoute(acc.searchChild(unknown002[i]), 6, i, true);
    GfMenuObject::addDispEventCondition(acc.unknown10, unknown002[i], 1, i, false);
  }
}

void GfMenuObjComboRoute::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupComboRoute(acc);
    acc.setDisp(true);
    break;
  case 0xd:
    if (event.unknown0c == 1) {
      u32 index = event.unknown10;
      u32 type = event.unknown08;
      ui::UIObjectAcc cursor(acc.searchChild(unknown002[index]));
      if (type == 5) {
        GfMenuObjUtil::CtrlParam param;
        cursor.setDisp(true);
        cursor.setAlpha(1.0f);
        param.unknown08 = 0x40004;
        param.unknown00 = 0.5f;
        param.unknown3c = 0.5f;
        param.unknown2c = 0.3f;
        param.unknown10 = true;
        param.unknown14 = 8;
        param.unknown0c = 3;
        int ctrl = GfMenuObjUtil::startCtrl(cursor.unknown10, param, nullptr);
        if (m_menuObjComboRoute->unknown24[index] == -1) {
          m_menuObjComboRoute->unknown24[index] = ctrl;
        }
      } else if (type == 6) {
        if (m_menuObjComboRoute->unknown24[index] != -1) {
          GfMenuObjUtil::stopCtrl(m_menuObjComboRoute->unknown24[index]);
          m_menuObjComboRoute->unknown24[index] = -1;
        }
        cursor.setDisp(false);
      }
    }
    break;
  case 0x21:
    if (unknown0c == 0) {
      ui::UIObjectAcc root(handle, "LAY_root");
      GfMenuObjUtil::setChildDisp(handle, "LAY_root@01", true);
      GfMenuObjUtil::setChildDisp(handle, "LAY_root_base", true);
      root.setDisp(true);
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 0x401;
      param.unknown0c = 1;
      param.unknown00 = 0.3f;
      param.unknown11 = true;
      param.unknown14 = 4;
      param.unknown18 = m_menuObjComboRoute->unknown24[7];
      m_menuObjComboRoute->unknown24[7] = GfMenuObjUtil::startCtrl(root.unknown10, param, nullptr);
      unknown0c = 1;
    }
    break;
  case 0x22: {
    ui::UIObjectAcc root(handle, "LAY_root");
    if (unknown0c == 1) {
      if (m_menuObjComboRoute->unknown24[7] != -1) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x4002;
        param.unknown00 = 0.3f;
        param.unknown0c = 1;
        param.unknown14 = 4;
        param.unknown18 = m_menuObjComboRoute->unknown24[7];
        GfMenuObjUtil::startCtrl(root.unknown10, param, nullptr);
      }
      unknown0c = 0;
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
