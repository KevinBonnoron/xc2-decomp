#include "gf/menu/object/gf_menu_obj_battle_telop.h"

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/fixstr.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: telop names by message; original name unknown.
static const char *const unknown005[] = {nullptr, "TXT_unite_combo_finish"};

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x4e;

// Inferred helper: starts the preset 1 control of a UI object on a control id, with a direction and a control type; original name unknown.
static int unknown006(u32 handle, int ctrl, u32 direction, u32 type) {
  GfMenuObjUtil::PresetCtrlParam param;
  param.unknown00 = 1;
  param.unknown04 = direction;
  param.unknown0d = true;
  param.unknown08 = ctrl;
  param.unknown10 = type;
  return GfMenuObjUtil::startPresetCtrl(handle, param);
}

// Inferred role: ui event type; original name unknown.
constexpr u16 unknown002 = 0x101;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown003 = 0x21;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown007 = 0x100;

GfMenuObjBattleTelop::GfMenuObjBattleTelop(u32 handle) : GfMenuObject(handle), unknown24(0), unknown28(this), unknown2b8(false) {
  for (int i = 0; i < 3; i++) {
    unknown2c0[i] = unknown160();
  }
}

GfMenuObjBattleTelop::~GfMenuObjBattleTelop() {
  for (int i = 0; i < 3; i++) {
    unknown2c0[i] = nullptr;
  }
}

void GfMenuObjBattleTelop::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
// __LINE__ must be 133 as in the original file: it is the line argument of operator new.
#line 133
  MainListener *telop = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  telop->addRef();
  ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_telop"), telop);
  if (telop != nullptr) {
    telop->release();
  }
// __LINE__ must be 136 as in the original file: it is the line argument of operator new.
#line 136
  UniteComboListener *combo = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) UniteComboListener(this);
  combo->addRef();
  ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_fusion_combo"), combo);
  if (combo != nullptr) {
    combo->release();
  }
  attachExternalCall(unknown001, main.unknown10);
  {
    ui::UIObjectAcc bonus(main.unknown10, "LAY_fusion_bonus");
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < 3; i++) {
      name.format("TXT_fusion_bonus_param@%02d", i + 1);
      GfMenuReferenceAdapter::create(bonus.searchChild(name.c_str()), unknown2c0[i], false);
    }
  }
  GfMenuObject::initialize();
}

void GfMenuObjBattleTelop::finalize() { GfMenuObject::finalize(); }

void GfMenuObjBattleTelop::update() { GfMenuObject::update(); }

void GfMenuObjBattleTelop::open(const OpenParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = unknown003;
    event.unknown08_u16 = param.unknown00;
    sendEvent(acc.searchChild("LAY_telop"), event, 0.0f);
  }
}

void GfMenuObjBattleTelop::close() { unknown147(unknown001, "LAY_telop", GfMenuTypes::unknown003_34); }

void GfMenuObjBattleTelop::openUniteCombo(const OpenUniteParam &param) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid()) {
    // __LINE__ must be 97 as in the original file: it is the line argument of operator new.
#line 97
    OpenUniteParam *copy = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) OpenUniteParam();
    if (copy != nullptr) {
      *copy = param;
      ui::EventData event;
      event.unknown00 = unknown007;
      event.unknown08_ptr = copy;
      sendEvent(acc.searchChild("LAY_fusion_combo"), event, 0.0f);
    }
  }
}

void GfMenuObjBattleTelop::closeUniteCombo() { unknown147(unknown001, "LAY_fusion_combo", unknown002); }

void GfMenuObjBattleTelop::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = -1;
    unknown10 = unknown004();
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::registTimer(acc.unknown10, 1, 2.0f, false);
    } else if (event.unknown08 == 2) {
      acc.setDisp(false);
    }
    break;
  case 0xb:
    if (event.unknown08 == 1) {
      close();
    }
    break;
  case 0x21: {
    u16 message = event.unknown08_u16;
    if (message == 0) {
      break;
    }
    unknown10.unknown00 = 1;
    if (m_menuObjBattleTelop->unknown24 != 0) {
      ui::UIObjectAcc(m_menuObjBattleTelop->unknown24).setDisp(false);
    }
    m_menuObjBattleTelop->unknown24 = acc.searchChild(unknown005[message]);
    {
      ui::UIObjectAcc telop(m_menuObjBattleTelop->unknown24);
      if (!telop.isValid()) {
        break;
      }
      telop.setDisp(true);
    }
    if (unknown10.unknown04 == 0) {
      acc.setDisp(true);
      int ctrl = unknown006(acc.unknown10, unknown0c, 0, 1);
      if (ctrl != -1) {
        GfMenuObject::releaseTimer(acc.unknown10);
        unknown0c = ctrl;
      }
      unknown10.unknown04 = 1;
    }
    break;
  }
  case 0x22:
    unknown10.unknown00 = 0;
    if (unknown10.unknown04 != 0) {
      unknown006(acc.unknown10, unknown0c, 1, 2);
      unknown10.unknown04 = 0;
    }
    GfMenuObject::releaseTimer(acc.unknown10);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Ruling 8 (P4): the four blocks that start one motion on a text object and its shadow (CtrlParam, then two startCtrl calls: fade in and fade out of the fight and the element text) are written out.
// A file-local helper taking the two objects, the data, the motion and the loop flags (measured) moves the inlined CtrlParam above the root accessor: 787 instructions against the game's 788,
// first difference at +0x34 (0x71003f128c).
void GfMenuObjBattleTelop::UniteComboListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c.unknown00 = 0;
    unknown0c.unknown04 = 0;
    unknown18 = -1;
    break;
  case 0x100: {
    OpenUniteParam *open = static_cast<OpenUniteParam *>(event.unknown08_ptr);
    acc.setDisp(true);
    acc.setDispChild(true, "LAY_fusion_telop");
    {
      u32 reaction = open->unknown00;
      ui::UIObjectAcc fight(acc.unknown10, "TXT_fusion_combo_fight");
      ui::UIObjectAcc fightEff(acc.unknown10, "TXT_fusion_combo_fight_eff");
      ui::UIObjectAcc fightSw(acc.unknown10, "TXT_fusion_combo_fight_sw");
      u32 textId = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_MSG_REACTION, reaction);
      ui::UIStr text(GfDataBdat::getFP(BDAT_MENU_ENEMY_REACTION), textId);
      fight.setText(text);
      fightEff.setText(text);
      fightSw.setText(text);
      fight.setDisp(true);
      fightSw.setDisp(true);
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("mnu062_fightcombo", "fade_in");
        param.unknown11 = true;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(fight.unknown10, param, nullptr);
        GfMenuObjUtil::startCtrl(fightSw.unknown10, param, nullptr);
      }
      fightEff.setDisp(true);
      GfMenuObjUtil::CtrlParam flash;
      flash.unknown008("mnu062_fightcombo_flash", "fade_in");
      flash.unknown11 = true;
      flash.unknown14 = 10;
      GfMenuObjUtil::startCtrl(fightEff.unknown10, flash, nullptr);
    }
    {
      u32 combo = open->unknown04;
      ui::UIObjectAcc elem(acc.unknown10, "TXT_fusion_combo_elem");
      ui::UIObjectAcc elemEff(acc.unknown10, "TXT_fusion_combo_elem_eff");
      ui::UIObjectAcc elemSw(acc.unknown10, "TXT_fusion_combo_elem_sw");
      ui::UIStr text = GfMenuObjUtil::getElementComboName(combo);
      mm::mtl::FixStr<32> name;
      u8 atr = GfMenuObjUtil::getElementComboAtr(combo);
      name.format("element%02d", atr);
      elem.setTextFacePattern(name.c_str());
      elemEff.setTextFacePattern(name.c_str());
      name.format("elemental%02d", atr);
      elem.setAddColor(name.c_str());
      elemEff.setAddColor(name.c_str());
      elem.setText(text);
      elemEff.setText(text);
      elemSw.setText(text);
      elem.setDisp(true);
      elemSw.setDisp(true);
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("mnu062_elemcombo", "fade_in");
        param.unknown11 = true;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(elem.unknown10, param, nullptr);
        GfMenuObjUtil::startCtrl(elemSw.unknown10, param, nullptr);
      }
      elemEff.setDisp(true);
      GfMenuObjUtil::CtrlParam flash;
      flash.unknown008("mnu062_elemcombo_flash", "fade_in");
      flash.unknown11 = true;
      flash.unknown14 = 10;
      flash.unknown04 = 1;
      int ctrl = GfMenuObjUtil::startCtrl(elemEff.unknown10, flash, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      unknown18 = ctrl;
    }
    {
      ui::UIObjectAcc combo(acc.unknown10, "IMG_fusion_combo");
      combo.startAnimation("fade_in", false);
      GfMenuObject::hookAnimationEvent(acc.unknown10, combo.unknown10);
    }
    {
      ui::UIObjectAcc comboX(acc.unknown10, "IMG_fusion_combo_x");
      comboX.startAnimation("fade_in", false);
    }
    {
      ui::UIObjectAcc bonus(acc.unknown10, "LAY_fusion_bonus");
      unknown14 = open->unknown08.size();
      bonus.setDisp(false);
    }
    GfMenuObjUtil::playSE(0x36);
    unknown0c.unknown04 = 1;
    unknown0c.unknown00 = 1;
    m_menuObjBattleTelop->unknown2d8 = open->unknown08;
    delete open;
    break;
  }
  case 0xc:
    if (unknown0c.unknown04 == 0) {
      break;
    }
    if (unknown0c.unknown00 == 1) {
      ui::UIObjectAcc combo(acc.unknown10, "IMG_fusion_combo");
      combo.startAnimation("wait", false);
      ui::UIObjectAcc comboX(acc.unknown10, "IMG_fusion_combo_x");
      comboX.startAnimation("wait", false);
      if (unknown14 > 0) {
        ui::UIObjectAcc bonus(acc.unknown10, "LAY_fusion_bonus");
        mm::mtl::FixStr<32> name;
        bonus.setDisp(true);
        f32 time = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_up_down", "fade_in_down");
        int ctrl = -1;
        for (u32 i = 0; i < 3; i++) {
          name.format("LAY_fusion_bonus@%02d", i + 1);
          ui::UIObjectAcc item(acc.unknown10, name.c_str());
          bool found = false;
          u32 index = 0;
          for (u32 j = 0; j < m_menuObjBattleTelop->unknown2d8.size(); j++) {
            if (m_menuObjBattleTelop->unknown2d8.at(j)->unknown00 == i) {
              found = true;
              index = j;
            }
          }
          if (!found) {
            item.setDisp(false);
          } else {
            name.format("IMG_fusion_bonus_lv@%02d", i + 1);
            ui::UIObjectAcc level(acc.unknown10, name.c_str());
            if (m_menuObjBattleTelop->unknown2d8[index].unknown01 != 0) {
              level.startAnimationFromIndex(m_menuObjBattleTelop->unknown2d8[index].unknown01, false);
            }
            item.setDisp(true);
            GfMenuObjUtil::CtrlParam param;
            param.unknown008("cmn_fade_motion_up_down", "fade_in_down");
            param.unknown11 = true;
            param.unknown14 = 8;
            param.unknown1c = i * 0.1f;
            param.unknown00 = time * 0.5f;
            param.unknown04 = 3;
            ctrl = GfMenuObjUtil::startCtrl(item.unknown10, param, nullptr);
            item.setAlpha(0.0f);
          }
        }
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      }
      unknown0c.unknown00 = 2;
    } else if (unknown0c.unknown00 == 2) {
      {
        ui::UIObjectAcc fight(acc.unknown10, "TXT_fusion_combo_fight");
        ui::UIObjectAcc fightSw(acc.unknown10, "TXT_fusion_combo_fight_sw");
        fight.setDisp(true);
        fightSw.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("mnu062_fightcombo", "fade_out");
        param.unknown11 = true;
        param.unknown14 = 10;
        GfMenuObjUtil::startCtrl(fight.unknown10, param, nullptr);
        GfMenuObjUtil::startCtrl(fightSw.unknown10, param, nullptr);
      }
      {
        ui::UIObjectAcc elem(acc.unknown10, "TXT_fusion_combo_elem");
        ui::UIObjectAcc elemSw(acc.unknown10, "TXT_fusion_combo_elem_sw");
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("mnu062_elemcombo", "fade_out");
        param.unknown11 = true;
        param.unknown14 = 10;
        GfMenuObjUtil::startCtrl(elem.unknown10, param, nullptr);
        GfMenuObjUtil::startCtrl(elemSw.unknown10, param, nullptr);
      }
      ui::UIObjectAcc combo(acc.unknown10, "IMG_fusion_combo");
      combo.startAnimation("fade_out", false);
      {
        ui::UIObjectAcc comboX(acc.unknown10, "IMG_fusion_combo_x");
        comboX.startAnimation("fade_out", false);
        unknown0c.unknown00 = 4;
      }
    } else if (unknown0c.unknown00 == 4) {
      ui::UIObjectAcc telop(acc.unknown10, "LAY_fusion_telop");
      GfMenuObjUtil::CtrlParam param;
      param.unknown005(2, 0.1f);
      param.unknown14 = 10;
      param.unknown04 = unknown14 == 4;
      GfMenuObjUtil::startCtrl(telop.unknown10, param, nullptr);
    }
    break;
  case 3:
    if (event.unknown08 == 3) {
      ui::UIObjectAcc bonus(acc.unknown10, "LAY_fusion_bonus");
      GfMenuObjUtil::CtrlParam param;
      param.unknown008("cmn_fade_motion_up_down", "fade_out_up");
      param.unknown11 = true;
      param.unknown1c = 1.25f;
      param.unknown14 = 10;
      int ctrl = GfMenuObjUtil::startCtrl(bonus.unknown10, param, nullptr);
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    } else if (event.unknown08 == 4) {
      acc.setDisp(true);
      unknown0c.unknown04 = 0;
    }
    break;
  case 0x101: {
    if (unknown18 != -1) {
      GfMenuObjUtil::stopCtrl(unknown18);
      unknown18 = -1;
    }
    {
      ui::UIObjectAcc telop(acc.unknown10, "LAY_fusion_telop");
      GfMenuObjUtil::stopCtrl(GfMenuObjUtil::getCtrlID(telop.unknown10));
    }
    {
      ui::UIObjectAcc bonus(acc.unknown10, "LAY_fusion_bonus");
      GfMenuObjUtil::stopCtrl(GfMenuObjUtil::getCtrlID(bonus.unknown10));
    }
    GfMenuObjUtil::CtrlParam param;
    param.unknown005(2, 0.1f);
    param.unknown14 = 10;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown0c = unknown009();
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
