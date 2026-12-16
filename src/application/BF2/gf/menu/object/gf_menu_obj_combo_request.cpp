#include "gf/menu/object/gf_menu_obj_combo_request.h"

#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_pos_adapter.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/fixstr.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {
class GfMenuCallContext;
struct GF_OBJ_HANDLE;

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x5c;

// Inferred role: menu offset select; original name unknown.
constexpr int unknown003 = 1;

GfMenuObjComboRequest::GfMenuObjComboRequest(u32 handle) : GfMenuObject(handle) {}

GfMenuObjComboRequest::~GfMenuObjComboRequest() { ; }

void GfMenuObjComboRequest::finalize() { GfMenuObject::finalize(); }

void GfMenuObjComboRequest::update() {
  ui::UIObjectAcc(unknown18).setAlpha(0.0f);
  GfMenuObject::update();
}

void GfMenuObjComboRequest::attachComboRequest(GfMenuCallContext *context) { unknown152(context, unknown001); }

void GfMenuObjComboRequest::openComboRequest(u16 index, const RequestParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown0c = 0;
    event.unknown00 = 0x101;
    event.unknown08_u16 = index;
    event.unknown0a = param.unknown00;
    event.unknown0c_u16 = param.unknown08;
    event.unknown10 = param.unknown04;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjComboRequest::closeComboRequest(u16 index, bool isImmediate) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown0c = 0;
    event.unknown00 = 0x102;
    event.unknown08_u16 = index;
    event.unknown0a = isImmediate;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjComboRequest::resetComboRequest(u16 index, const RequestParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown0c = 0;
    event.unknown00 = 0x103;
    event.unknown08_u16 = index;
    event.unknown0a = param.unknown00;
    event.unknown0c_u16 = param.unknown08;
    event.unknown10 = param.unknown04;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjComboRequest::initialize() {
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

// Inferred role: default button of each combo request slot; original name unknown.
static const u32 unknown002[] = {4, 0x40, 0x80};

void GfMenuObjComboRequest::setupComboReq(const ui::UIObjectAcc &acc, u16 index, u16 combo, bool isEnable, u32 button) {
  mm::mtl::FixStr<32> name;
  u32 number = index + 1;
  name.format("TXT_combo_name@%02d", number);
  ui::UIObjectAcc text(acc.unknown10, name.c_str());
  if (text.isValid()) {
    text.setText(GfMenuObjUtil::getElementComboName(combo));
  }
  name.format("IMG_combo_btn_disable@%02d", number);
  ui::UIObjectAcc disable(acc.unknown10, name.c_str());
  if (disable.isValid()) {
    disable.setDisp(!isEnable);
  }
  if (button == 0) {
    button = unknown002[index];
  }
  name.format("IMG_combo_btn@%02d", number);
  int icon = GfMenuObjUtil::getBtnIconNumber(button);
  ui::UIObjectAcc image(acc.unknown10, name.c_str());
  image.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
}

// The order of the cases is the one that gives the stack frame of the game (0x71004363f0, 336 bytes): the stack objects follow the order of their
// declaration, so the first case that declares locals (0x101) owns the slots at the top of the frame, and the three arms that only call setDisp
// come last, so that their `bl setDisp` is merged into one call (0x7100436528).
void GfMenuObjComboRequest::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 0x103:
    m_menuObjComboRequest->setupComboReq(acc, event.unknown08_u16, event.unknown0a, event.unknown0c_u16 == 1, event.unknown10);
    break;
  case 0x101: {
    u16 index = event.unknown08_u16;
    u16 combo = event.unknown0a;
    // The game masks the third halfword of the parameters before the first call (0x710043659c, kept in x27) and compares it in front of
    // setupComboReq (0x71004365dc); the compare written in the argument list puts the mask next to the compare.
    bool isEnable = event.unknown0c_u16 == 1;
    u32 button = event.unknown10;
    acc.setDisp(true);
    ui::UIObjectAcc(acc.searchChild("LAY_combo_icon")).setDisp(true);
    if (index < 3) {
      mm::mtl::FixStr<32> name;
      name.format("LAY_combo@%02d", index + 1);
      ui::UIObjectAcc layer(acc.unknown10, name.c_str());
      if (layer.isValid()) {
        layer.setDisp(true);
        layer.setAlpha(1.0f);
      }
      m_menuObjComboRequest->setupComboReq(acc, index, combo, isEnable, button);
      // The control parameter (sp+0x20, 0x7100436658) shares its stack slot with the MenuOffset below (0x7100436794): its lifetime ends before it.
      {
        GfMenuObjUtil::CtrlParam param;
        // The game stores unknown08 and unknown0c as one pair (0x7100436638), before unknown00 and unknown14: written in the order of the
        // members, the two constants are merged into one 64-bit store.
        param.unknown08 = 0x101;
        param.unknown0c = 1;
        param.unknown00 = 0.2f;
        param.unknown14 = 4;
        int slot = m_menuObjComboRequest->unknown24[index];
        if (slot == -1) {
          m_menuObjComboRequest->unknown24[index] = GfMenuObjUtil::startCtrl(layer.unknown10, param, nullptr);
        } else {
          param.unknown11 = true;
          param.unknown18 = slot;
          GfMenuObjUtil::startCtrl(layer.unknown10, param, nullptr);
        }
      }
      GF_OBJ_HANDLE *object = index == 0 ? GfGameParty::getHandleBlade(index, -1) : GfGameParty::getHandleDriver(index);
      MenuOffset offset;
      GfMenuBdat::getMenuOffset(unknown003, offset);
      offset.unknown10 = nullptr;
      name.format("LAY_combo_icon@%02d", index + 1);
      ui::UIObjectAcc icon(acc.unknown10, name.c_str());
      GfMenuPosAdapter *adapter = GfMenuPosAdapter::create(icon.unknown10, object, &offset);
      if (adapter != nullptr) {
        adapter->setPosAdjustScreen(true);
        icon.setAlpha(1.0f);
      }
    }
    GfMenuReference::setElementComboRequest(GfMenuObjUtil::getElementComboStage(combo));
    // The game block ends in the call of the default arm: 0x7100436804 falls into the call of the base listener at 0x7100436814.
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
  case 0x102: {
    u32 index = event.unknown08_u16;
    if (index < 3) {
      mm::mtl::FixStr<32> name;
      name.format("LAY_combo@%02d", index + 1);
      u32 layer = acc.searchChild(name.c_str());
      // The control parameter is at sp+0x20 in the game (0x7100436728); without the scope it sits at sp+0x80 (measured), its slot being shared with a local that comes after it.
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x1002;
        param.unknown0c = 1;
        param.unknown00 = 0.4f;
        param.unknown14 = 4;
        param.unknown18 = m_menuObjComboRequest->unknown24[index];
        if (param.unknown18 != -1) {
          GfMenuObjUtil::startCtrl(layer, param, nullptr);
        }
      }
      name.format("LAY_combo_icon@%02d", index + 1);
      ui::UIObjectAcc icon(acc.unknown10, name.c_str());
      icon.setAlpha(0.0f);
    }
    break;
  }
  case 1: {
    // One load of the owner and then `str w` (0x24) and `str x` (0x28, 0x2c) at 0x7100436490: read again for each store, the owner gives three
    // separate stores.
    GfMenuObjComboRequest *owner = m_menuObjComboRequest;
    owner->unknown24[0] = -1;
    owner->unknown24[1] = -1;
    owner->unknown24[2] = -1;
    acc.setDisp(false);
    break;
  }
  case 0x21: {
    mm::mtl::FixStr<32> name;
    for (u32 i = 1; i <= 3; i++) {
      name.format("LAY_combo@%02d", i);
      acc.setDispChild(false, name.c_str());
    }
    acc.setDisp(true);
    break;
  }
  case 0x22:
    acc.setDisp(false);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
