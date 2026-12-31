#include "gf/menu/object/gf_menu_obj_operation_info.h"

#include <algorithm>
#include <string.h>

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/input/ui_input_layer.h"
#include "ui/input/ui_input_manager.h"
#include "ui/input/ui_input_pad.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/plugin/ui_object_dock_plugin.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x47;

GfMenuObjOperationInfo::GfMenuObjOperationInfo(u32 handle) : GfMenuObject(handle) {}

GfMenuObjOperationInfo::~GfMenuObjOperationInfo() { ; }

void GfMenuObjOperationInfo::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
  if (ui::UIObjectAcc(main).isValid()) {
// __LINE__ must be 107 as in the original file: it is the line argument of operator new.
#line 107
    MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    unknown173(main, listener);
    attachExternalCall(unknown001, main);
  }
  GfMenuObject::initialize();
}

void GfMenuObjOperationInfo::dupClose(mm::mtl::FixedVector<DupItem, 16> &) {}

void GfMenuObjOperationInfo::setupScreen(u32, mm::mtl::FixedVector<DupItem, 16> &) {}

void GfMenuObjOperationInfo::createIconTable(ui::UIObjectAcc &acc, mm::mtl::FixedVector<DupItem, 16> &table) {
  u32 move = acc.searchChild("LAY_move");
  u32 target = acc.searchChild("IMG_bg");
  ui::UIObjectAcc moveAcc(move);
  bool first = true;
  bool created = true;
  for (u32 i = 0; created && i < 16; i++) {
    u32 handle = moveAcc.duplicateChild("LAY_item");
    ui::UIObjectAcc item(handle);
    if (!item.isValid()) {
      created = false;
    } else {
      ui::UIObjectDockPlugin *plugin = ui::UIObjectDockPlugin::create(handle, -24, 0, target);
      plugin->unknown24 = first;
      plugin->unknown2c = first;
      plugin->release();
      DupItem entry = {handle, {0, 0, 0, 0}};
      table.push_back(entry);
      item.setDisp(false);
      first = false;
      target = handle;
    }
  }
}

void GfMenuObjOperationInfo::dispOffIconTable(mm::mtl::FixedVector<DupItem, 16> &table, u32 index) {
  if (index < table.size()) {
    ui::UIObjectAcc acc(table[index].unknown00);
    if (acc.isValid()) {
      table[index].unknown04.unknown0a = 0;
      acc.setDisp(false);
    }
  }
}

bool GfMenuObjOperationInfo::setupIconTable(mm::mtl::FixedVector<DupItem, 16> &table, u32 index, u32 key, u32 value, u32 isSecond) {
  if (index >= table.size()) {
    return false;
  }

  for (u32 i = 0; i < index; i++) {
    if (table[i].unknown04.unknown00 == key && table[i].unknown04.unknown0a) {
      return false;
    }
  }

  table[index].unknown04.unknown00 = key;
  table[index].unknown04.unknown04 = value;
  // The game picks the column name (csel) before the call of getFP; written inside the getVal call the function has 132 instructions instead of 133.
  const char *order = isSecond == 0 ? "order" : "order2";
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_KEY_ORDER);
  u16 sortKey = 0;
  for (int id = Bdat::getIdTop(bdat); id <= Bdat::getIdEnd(bdat); id++) {
    if (Bdat::getVal(bdat, "key", id).valueU16 == key) {
      sortKey = Bdat::getVal(bdat, order, id).valueU16;
      break;
    }
  }
  table[index].unknown04.unknown08 = sortKey;
  table[index].unknown04.unknown0a = 1;
  return true;
}

// Inferred helper: shows one action on the next item of the table; original name unknown.
static void unknown003(mm::mtl::FixedVector<GfMenuObjOperationInfo::DupItem, 16> &table, u32 &count, u32 icon, u32 text, u32 isSecond) {
  if (GfMenuObjOperationInfo::setupIconTable(table, count, icon, text, isSecond)) {
    count++;
  }
}

void GfMenuObjOperationInfo::setupListSub(u32 list, InputObj &input, mm::mtl::FixedVector<DupItem, 16> &dups, u32 &count) {
  if (list == 0 || input.unknown00 == 0 || !ui::UIUtil::isValid(input.unknown00)) {
    return;
  }
  u32 handle = ui::UIInputManager::get()->searchInputHandle(input.unknown00);
  if (handle == 0) {
    return;
  }
  ui::UIInputLayer *layer = ui::UIInputManager::get()->getInputLayer(handle);
  if (layer == nullptr) {
    return;
  }
  u8 *bdat = GfDataBdat::getFP(0xe9);
  mm::mtl::FixedVector<ui::UIInputLayer::InputAction, 27> &actions = layer->unknown50.unknown00;
  ui::UIInputPad *pad = layer->castUIInputPad();
  ui::UIInputPointer *pointer = layer->castUIInputPointer();
  u32 isSecond = pad != nullptr ? pad->unknown368.unknown0a : pointer != nullptr ? pointer->unknown202 : 0;
  for (ui::UIInputLayer::InputAction *it = actions.begin(); it != actions.end(); ++it) {
    ui::UIInputLayer::InputAction &action = *it;
    if (action.unknown0d) {
      u32 text = action.unknown04[0];
      for (InputObj::unknown001 &entry : input.unknown08) {
        if (entry.unknown00 == action.unknown02 && entry.unknown04 < 4) {
          text = action.unknown04[entry.unknown04];
          break;
        }
      }
      if (text != 0 && Bdat::getMSText(bdat, text) != nullptr) {
        s16 icon = GfMenuObjUtil::getBtnIconNumber(ui::UIUtil::convUIPadToFWPad(action.unknown00, true));
        unknown003(dups, count, icon, text, isSecond);
      }
    }
  }
  if (pad != nullptr) {
    u32 select = pad->unknown368.unknown08;
    if (select != 0) {
      s16 icon = GfMenuObjUtil::getPadSelectIconNumber(pad->unknown368.unknown06);
      ui::UIObjectAcc acc(input.unknown00);
      if (strcmp(acc.getName(), "LAY_parts_window") == 0) {
        unknown003(dups, count, static_cast<s16>(GfMenuObjUtil::getPadSelectIconNumber(6)), select, isSecond);
      } else {
        unknown003(dups, count, icon, select, isSecond);
      }
    }
  } else if (pointer != nullptr) {
    u32 select = pointer->unknown200;
    if (select != 0) {
      s16 icon = GfMenuObjUtil::getPointerSelectIconNumber();
      unknown003(dups, count, icon, select, isSecond);
    }
  }
}

void GfMenuObjOperationInfo::setupList(u32 list, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups) {
  u32 count = 0;
  for (size_t i = 0; i < inputs.size(); i++) {
    setupListSub(list, *inputs.at(i), dups, count);
  }
  for (u32 i = count; i < dups.size(); i++) {
    dispOffIconTable(dups, i);
  }
  if (dups.size() > 1) {
    for (u32 i = 0; i < dups.size() - 1; i++) {
      if (dups[i].unknown04.unknown0a) {
        for (u32 j = i + 1; j < dups.size(); j++) {
          if (dups[j].unknown04.unknown0a && dups[i].unknown04.unknown08 < dups[j].unknown04.unknown08) {
            DupItem::unknown002 entry = dups[i].unknown04;
            dups[i].unknown04 = dups[j].unknown04;
            dups[j].unknown04 = entry;
          }
        }
      }
    }
  }
  u8 *bdat = GfDataBdat::getFP(0xe9);
  for (u32 i = 0; i < dups.size(); i++) {
    if (dups[i].unknown04.unknown0a) {
      u32 handle = dups[i].unknown00;
      ui::UIObjectAcc acc(handle);
      if (acc.isValid()) {
        acc.setDisp(true);
        ui::UIStr text(bdat, dups[i].unknown04.unknown04);
        GfMenuObjUtil::setChildText(handle, "TXT_operation", text);
        GfMenuObjUtil::setChildIcon(handle, "IMG_button_icon", dups[i].unknown04.unknown00);
      }
    }
  }
}

void GfMenuObjOperationInfo::finalize() { GfMenuObject::finalize(); }

void GfMenuObjOperationInfo::open(u32 handle, u32 unknown0, u32 unknown1, u32 unknown2) { GF_MENU_REQUEST_EVENT4(unknown001, GfMenuTypes::unknown003_33, handle, unknown0, unknown1, unknown2); }

void GfMenuObjOperationInfo::update() { GfMenuObject::update(); }

void GfMenuObjOperationInfo::close() { GF_MENU_REQUEST_EVENT(unknown001, GfMenuTypes::unknown003_34); }

void GfMenuObjOperationInfo::setDisp(bool isDisp) { unknown154(unknown001, isDisp); }

void GfMenuObjOperationInfo::setGuideText(u32 param0, u32 param1) { GF_MENU_REQUEST_EVENT2(unknown001, 0x101, param0, param1); }

void GfMenuObjOperationInfo::setGuideDisp(bool param0) { GF_MENU_REQUEST_EVENT1(unknown001, 0x106, param0); }

void GfMenuObjOperationInfo::add(u32 param0, u32 param1, u32 param2, u32 param3) { GF_MENU_REQUEST_EVENT4(unknown001, 0x102, param0, param1, param2, param3); }

void GfMenuObjOperationInfo::remove(u32 param0, u32 param1, u32 param2, u32 param3) { GF_MENU_REQUEST_EVENT4(unknown001, 0x103, param0, param1, param2, param3); }

void GfMenuObjOperationInfo::changeText(u32 param0, u32 param1, bool param2) { GF_MENU_REQUEST_EVENT3(unknown001, 0x104, param0, param1, param2); }

void GfMenuObjOperationInfo::changeText(u32 param0, u32 param1, u32 param2) { GF_MENU_REQUEST_EVENT3(unknown001, 0x104, param0, param1, param2); }

void GfMenuObjOperationInfo::setActionEnable(u32 param0, u32 param1, bool param2) { GF_MENU_REQUEST_EVENT3(unknown001, 0x105, param0, param1, param2); }

void GfMenuObjOperationInfo::moveGuide(u32 param0, bool param1) { GF_MENU_REQUEST_EVENT2(unknown001, 0x107, param0, param1); }

void GfMenuObjOperationInfo::fadeGuide(bool param0) { GF_MENU_REQUEST_EVENT1(unknown001, 0x108, param0); }

bool GfMenuObjOperationInfo::exchangeTextAdd(u32 layer, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups, u32 list, u32 action, u32 value) {
  bool changed = false;
  for (InputObj *input = inputs.begin(); input != inputs.end(); input++) {
    if (input->unknown00 == layer) {
      bool found = false;
      for (InputObj::unknown001 *text = input->unknown08.begin(); text != input->unknown08.end(); text++) {
        if (text->unknown00 == action) {
          found = true;
          if (text->unknown04 == value) {
            return false;
          }
          text->unknown04 = value;
          break;
        }
      }
      if (!found) {
        InputObj::unknown001 entry;
        entry.unknown00 = action;
        entry.unknown04 = value;
        input->unknown08.push_back(entry);
      }
      changed = true;
      break;
    }
  }
  if (changed) {
    setupList(list, inputs, dups);
    return true;
  }
  return false;
}

bool GfMenuObjOperationInfo::exchangeTextRemove(u32 layer, mm::mtl::FixedVector<InputObj, 16> &inputs, mm::mtl::FixedVector<DupItem, 16> &dups, u32 list, u32 action) {
  bool removed = false;
  for (InputObj *input = inputs.begin(); input != inputs.end(); input++) {
    if (input->unknown00 == layer) {
      InputObj::unknown001 *text = input->unknown08.begin();
      while (text != input->unknown08.end()) {
        if (text->unknown00 == action) {
          input->unknown08.erase(text);
          removed = true;
        } else {
          text++;
        }
      }
    }
  }
  if (removed) {
    setupList(list, inputs, dups);
    return true;
  }
  return false;
}

// Inferred helper: sets a fade in from the left which becomes the default; original name unknown.
static void unknown004(GfMenuObjUtil::CtrlParam &param) {
  param.unknown004("fade_in_l");
  param.unknown11 = true;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the entry holds a layer object and the list has room. Used by MainListener::reciveEvent (0x71004a0820). Forms tried without it, none matching: the test written in place (12 forms of
// the loop and of the condition), a helper or member taking references (13), a helper doing the whole add (6).
static bool canAddInput(const GfMenuObjOperationInfo::InputObj *input, const mm::mtl::FixedVector<GfMenuObjOperationInfo::InputObj, 16> *inputs) {
  return input->unknown00 != 0 && inputs->size() != inputs->capacity();
}

void GfMenuObjOperationInfo::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    createIconTable(acc, m_menuObjOperationInfo->unknown28);
    return;
  case 0x21:
    GfMenuObjUtil::setChildDisp(handle, "LAY_guide", true);
    m_menuObjOperationInfo->unknown130.clear();
    acc.setDisp(true);
    [[clang::fallthrough]];
  case 0x102: {
    mm::mtl::FixedVector<InputObj, 16> &inputs = m_menuObjOperationInfo->unknown130;
    if (inputs.size() != inputs.capacity()) {
      for (u32 i = 0; i < 4; i++) {
        InputObj input;
        input.unknown00 = event.unknown08_params[i];
        if (canAddInput(&input, &inputs)) {
          if (!std::any_of(inputs.begin(), inputs.end(), [&input](const InputObj &other) { return other.unknown00 == input.unknown00; })) {
            inputs.push_back(input);
          }
        }
      }
      setupList(handle, inputs, m_menuObjOperationInfo->unknown28);
      GfMenuObjUtil::CtrlParam param;
      unknown004(param);
      param.unknown14 = 8;
      param.unknown00 = 0.4f;
      GfMenuObjUtil::startCtrl(acc.searchChild("LAY_move"), param, nullptr);
    }
    return;
  }
  case 0x103: {
    mm::mtl::FixedVector<InputObj, 16> &inputs = m_menuObjOperationInfo->unknown130;
    if (inputs.size() != 0) {
      for (u32 i = 0; i < 4; i++) {
        if (event.unknown08_params[i] != 0) {
          for (InputObj *it = inputs.begin(); it != inputs.end(); it++) {
            if (it->unknown00 == event.unknown08_params[i]) {
              inputs.erase(it);
              break;
            }
          }
        }
      }
      setupList(handle, inputs, m_menuObjOperationInfo->unknown28);
    }
    return;
  }
  case 0x104:
    if (event.unknown08 != 0) {
      exchangeTextAdd(event.unknown08, m_menuObjOperationInfo->unknown130, m_menuObjOperationInfo->unknown28, handle, event.unknown0c, event.unknown10);
    }
    return;
  case 0x105: {
    const u32 layer = event.unknown08;
    if (layer != 0) {
      u32 action = event.unknown0c;
      bool enable = event.unknown10 != 0;
      GfMenuObject::setInputActionEnable(layer, action, enable);
      bool changed = enable ? exchangeTextAdd(layer, m_menuObjOperationInfo->unknown130, m_menuObjOperationInfo->unknown28, handle, action, 0)
                            : exchangeTextRemove(layer, m_menuObjOperationInfo->unknown130, m_menuObjOperationInfo->unknown28, handle, action);
      if (!changed) {
        setupList(handle, m_menuObjOperationInfo->unknown130, m_menuObjOperationInfo->unknown28);
      }
    }
    return;
  }
  case 0x101: {
    u32 type = event.unknown0c;
    const bool isDown = type == 1;
    const bool isUp = !isDown;
    if (type == 0) {
      GfMenuObjUtil::setChildDisp(handle, "LAY_guide_up", false);
      GfMenuObjUtil::setChildDisp(handle, "LAY_guide_down", false);
      GfMenuObjMainMenu2::setGuideText(event.unknown08);
    } else {
      ui::UIStr text;
      if (event.unknown08 == 0) {
        text.copy(ui::UIStr(" ", false));
      } else {
        u32 id = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_MSG_OPERATION_GUIDE), "name", event.unknown08).valueU16;
        text.copy(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_OPERATION_GUIDE), id));
      }
      GfMenuObjUtil::setChildDisp(handle, "LAY_guide_up", isUp);
      GfMenuObjUtil::setChildDisp(handle, "LAY_guide_down", isDown);
      ui::UIObjectAcc guide(acc.searchChild(isDown ? "TXT_guide" : "TXT_guide_up"));
      guide.setText(text);
      GfMenuObjUtil::CtrlParam param;
      unknown004(param);
      param.unknown14 = 8;
      param.unknown00 = 0.2f;
      GfMenuObjUtil::startCtrl(guide.unknown10, param, nullptr);
    }
    break;
  }
  case 0x106:
    GfMenuObjUtil::setChildDisp(handle, "LAY_guide", event.unknown08 == 1);
    break;
  case 0x107: {
    const u64 guideParam = event.unknown08_u64;
    ui::UIObjectAcc guide(acc.searchChild("LAY_guide_up"));
    GfMenuObjUtil::CtrlParam param;
    param.unknown0c = 1;
    param.unknown00 = 0.35f;
    param.unknown20 = 372;
    mm::Rect<s16> rect;
    acc.getLayoutRect("guide_text_bg_up", rect);
    mm::Pnt<s16> pos;
    pos.x = rect.x;
    pos.y = rect.y;
    const bool isSide = static_cast<u32>(guideParam >> 32) == 1;
    switch (static_cast<u32>(guideParam)) {
    case 0: {
      pos.y -= 72;
      guide.setPos(pos);
      param.unknown08 = isSide ? 0x41 : 0x40;
      break;
    }
    case 1: {
      pos.y += 300;
      guide.setPos(pos);
      param.unknown08 = isSide ? 0x22 : 0x20;
      break;
    }
    case 2:
      pos.y += 300;
      [[clang::fallthrough]];
    case 3:
      guide.setPos(pos);
      param.unknown08 = 1;
      break;
    }
    GfMenuObjUtil::startCtrl(guide.unknown10, param, nullptr);
    break;
  }
  case 0x22:
    acc.setDisp(false);
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

} // namespace gf

// The game has this instance out of line; its user FixedVector<InputObj, 16>::erase is not written here.
template void mm::mtl::copy<gf::GfMenuObjOperationInfo::InputObj>(const gf::GfMenuObjOperationInfo::InputObj *, const gf::GfMenuObjOperationInfo::InputObj *, gf::GfMenuObjOperationInfo::InputObj *);
