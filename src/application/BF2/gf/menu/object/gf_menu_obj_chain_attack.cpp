#include "gf/menu/object/gf_menu_obj_chain_attack.h"

#include <string.h>

#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_battle_adapter.h"
#include "gf/menu/adapter/gf_menu_gfobj_adapter.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_arts_palette.h"
#include "gf/menu/object/gf_menu_obj_blade_change.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "gf/sound/gf_sound.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x54;

GfMenuObjChainAttack::GfMenuObjChainAttack(u32 handle) : GfMenuObject(handle), unknown30() {}

GfMenuObjChainAttack::~GfMenuObjChainAttack() { ; }

// Inferred role: creates the adapter of the element layout named by `format` with the index, and stores the index in it (effect, target and burst of each of the eight elements, the
// layout name stays in `name` for the display condition that follows); original name unknown. The three blocks written out and this helper both match (437 instructions).
static void unknown002(ui::UIObjectAcc &status, mm::mtl::FixStr<32> &name, const char *format, u32 index, u32 type) {
  name.format(format, index + 1);
  GfMenuGfObjAdapter *adapter = GfMenuGfObjAdapter::createFromTargetEnemy(status.searchChild(name.c_str()), type, true);
  if (adapter != nullptr) {
    adapter->unknown70 = index;
  }
}

void GfMenuObjChainAttack::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    attachExternalCall(unknown001, main.unknown10);
    {
      ui::UIObjectAcc start(main.unknown10, "LAY_start");
// __LINE__ must be 90, 99, 178, 193 and 202 as in the original file: it is the line argument of operator new.
#line 90
      StartListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) StartListener(this);
      unknown172(start, listener);
    }
    {
      ui::UIObjectAcc status(main.unknown10, "LAY_status");
#line 99
      StatusListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) StatusListener(this);
      unknown172(status, listener);
      GfMenuBattleAdapter::create(status.searchChild("TXT_status_damage_num"), 0x10);
      GfMenuBattleAdapter::create(status.searchChild("TXT_status_damage_num_b"), 0x10);
      addNumberEventCondition(status.unknown10, "TXT_status_damage_num", 3, 0);
      {
        mm::mtl::FixStr<32> name;
        for (u32 i = 0; i < 8; i++) {
          name.format("IMG_status_elem_icon@%02d", i + 1);
          GfMenuGfObjAdapter *icon = GfMenuGfObjAdapter::createFromTargetEnemy(status.searchChild(name.c_str()), 0x1e, true);
          if (icon != nullptr) {
            icon->unknown70 = i;
            addNumberEventCondition(status.unknown10, name.c_str(), 2, i);
            name.format("IMG_status_elem_base_dummy@%02d", i + 1);
            icon->unknown24 = status.searchChild(name.c_str());
          }
          unknown002(status, name, "IMG_status_elem_icon_eff@%02d", i, 0x1e);
          unknown002(status, name, "LAY_status_elem_target@%02d", i, 0x1c);
          addDispEventCondition(status.unknown10, name.c_str(), 1, i, false);
          unknown002(status, name, "TXT_status_elem_burst@%02d", i, 0x1d);
          addDispEventCondition(status.unknown10, name.c_str(), 0, i, false);
        }
      }
      {
        GfMenuObjUtil::FitOption option;
        option.unknown02 = true;
        GfMenuObjUtil::createFitPlugin(status.searchChild("IMG_status_elem_base"), status.searchChild("LAY_status_elem_base"), 20, 0, option);
      }
      {
        ui::UIObjectAcc gauge(status.unknown10, "IMG_status_gauge_bar");
        GfMenuBattleAdapter *adapter = GfMenuBattleAdapter::create(gauge.unknown10, 13);
        if (adapter != nullptr) {
          adapter->setNumberInterpolateMode(0.2f);
        }
        gauge.setExtType(1);
        addNumberEventCondition(status.unknown10, "IMG_status_gauge_bar", 4, 0, 1.0f);
      }
    }
    {
      ui::UIObjectAcc result(main.unknown10, "LAY_result");
#line 178
      ResultListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ResultListener(this);
      unknown172(result, listener);
      GfMenuBattleAdapter::create(result.searchChild("TXT_result_total_damage_num"), 18);
      GfMenuBattleAdapter::create(result.searchChild("TXT_result_burst_num"), 19);
    }
    {
      ui::UIObjectAcc fullBurst(main.unknown10, "LAY_full_burst");
#line 193
      FullBurstListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) FullBurstListener(this);
      unknown172(fullBurst, listener);
    }
    {
      ui::UIObjectAcc extend(main.unknown10, "LAY_extend");
#line 202
      ExtendListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ExtendListener(this);
      unknown172(extend, listener);
    }
    GfMenuObject::initialize();
  }
}

void GfMenuObjChainAttack::finalize() { GfMenuObject::finalize(); }

void GfMenuObjChainAttack::update() { GfMenuObject::update(); }

void GfMenuObjChainAttack::changeCharacter(u32) { GfMenuObjUtil::playSE(0x34); }

void GfMenuObjChainAttack::openResult(const ResultParam &param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::UIObjectAcc child(acc.searchChild("LAY_result"));
    ui::EventData event;
    event.unknown08 = 0;
    event.unknown00 = GfMenuTypes::unknown003_33;
    event.unknown08_u16 = param.unknown00;
    event.unknown0c_f32 = param.unknown04;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
  }
}

void GfMenuObjChainAttack::closeResult() { unknown148(unknown001, "LAY_result", GfMenuTypes::unknown003_34); }

void GfMenuObjChainAttack::closeRoundExtend() { unknown148(unknown001, "LAY_extend", GfMenuTypes::unknown003_34); }

void GfMenuObjChainAttack::openRoundExtend() { unknown148(unknown001, "LAY_extend", GfMenuTypes::unknown003_33); }

void GfMenuObjChainAttack::closeStatus() {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::UIObjectAcc child(acc.searchChild("LAY_status"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
    GfMenuObjArtsPalette::exitChainAttack();
    GfMenuObjBladeChange::exitChainAttack();
  }
}

void GfMenuObjChainAttack::openStatus(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::UIObjectAcc child(acc.searchChild("LAY_status"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
    GfMenuObjArtsPalette::startChainAttack();
    GfMenuObjBladeChange::startChainAttack(context);
  }
}

void GfMenuObjChainAttack::openStart(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc child(acc.searchChild("LAY_start"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
    GfMenuObject::startCallContext(context, unknown001, child.unknown10);
  }
}

void GfMenuObjChainAttack::openFullBurst(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc child(acc.searchChild("LAY_full_burst"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
    GfMenuObject::startCallContext(context, unknown001, child.unknown10);
  }
}

// Game 0x7100426090. Written out like openStart and openFullBurst (ruling 8): the layout parameters are stored between the lookup of the child layout and
// the send, so a shared helper that takes the finished event (called after the event is built, before the attached-object test) gives 59 instructions
// against the game's 60 (first difference at +0x4, the frame saves x19 alone instead of the pair x20/x19).
void GfMenuObjChainAttack::openTurnSelect(GfMenuCallContext *context, const TurnSelectParam &param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc child(acc.searchChild("LAY_turn_sel"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    if (param.unknown00.size() > 0) {
      event.unknown08_u16 = param.unknown00[0];
    } else {
      event.unknown08_u16 = 0xffff;
    }
    if (param.unknown00.size() > 1) {
      event.unknown0a = param.unknown00[1];
    } else {
      event.unknown0a = 0xffff;
    }
    if (param.unknown00.size() < 3) {
      event.unknown0c_u16 = 0xffff;
    } else {
      event.unknown0c_u16 = param.unknown00[2];
    }
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
    GfMenuObject::startCallContext(context, unknown001, child.unknown10);
  }
}

void GfMenuObjChainAttack::closeTurnSelect(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::UIObjectAcc child(acc.searchChild("LAY_turn_sel"));
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    GfMenuObject::sendEvent(child.unknown10, event, 0.0f);
  }
}

bool GfMenuObjChainAttack::isEnableSelect(u32 handle, int index) {
  ui::UIObjectAcc acc(handle);
  if (strcmp(acc.getName(), "LAY_turn_sel") == 0) {
    return GfMenuReference::getReferenceNumber(index) == 0;
  }

  return true;
}

void GfMenuObjChainAttack::StartListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::termCallContext(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    ui::UIObjectAcc base(acc.unknown10, "IMG_start_base");
    base.startAnimationFromID(1, false);
    GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_r");
    param.unknown11 = true;
    param.unknown14 = 8;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, "TXT_start_caption");
    GfMenuObjUtil::playSE(0x33);
    acc.setDisp(true);
    break;
  }
  case 0xc: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_out_l");
    param.unknown11 = true;
    param.unknown14 = 10;
    param.unknown04 = 1;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjChainAttack::StatusListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    unknown0c = 0;
    acc.setDisp(false);
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 3:
    if (event.unknown08 == 1) {
      unknown0c = 1;
      GfMenuObject::termCallContext(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown00 = GfMenuObjUtil::getParamMenu()->unknown18;
      param.unknown04 = 1;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    }
    if (GfMenuManager::getTargetObjHandle() != unknown020) {
      GfObjAcc target(GfMenuManager::getTargetObjHandle());
      if (!target.isValid()) {
        break;
      }
      GfObjProperty *property = GfObjUtil::getProperty(GfMenuManager::getTargetObjHandle());
      if (property == nullptr) {
        break;
      }
      GfObjPropertyEnemy *enemy = property->getEnemy();
      if (enemy == nullptr) {
        break;
      }
      for (u32 i = 0; i < 9; i++) {
        m_menuObjChainAttack->unknown30[i] = enemy->unknownfc[i].unknown02;
      }
      mm::Rect<s16> rect;
      acc.getLayoutRect("elem2_center", rect);
      mm::Rect<s16> range;
      acc.getLayoutRect("elem2_center_range", range);
      // The position is a temporary: a named Pnt stores x and y next to each other (82 differing lines against the game). The count is truncated to u32 for the display test as it is for the call.
      GfMenuObjUtil::placeObjectH(acc.unknown10, "LAY_status_elem@%02d", enemy->unknown120.size(), mm::Pnt<s16>(rect.x + rect.width / 2, rect.y + rect.height / 2), range.x - rect.x);
      GfMenuObjUtil::placeObjectH(acc.unknown10, "IMG_status_elem_base_dummy@%02d", enemy->unknown120.size(), mm::Pnt<s16>(rect.x + rect.width / 2, rect.y + rect.height / 2), range.x - rect.x);
      acc.setDispChild(static_cast<u32>(enemy->unknown120.size()) != 0, "IMG_status_elem_base");
    }
    m_menuObjChainAttack->unknown004();
    break;
  }
  case GfMenuTypes::unknown003_34: {
    {
      mm::mtl::FixStr<32> name;
      for (u32 i = 1; i < 9; i++) {
        name.format("IMG_status_elem_target@%02d", i);
        ui::UIObjectAcc(acc.unknown10, name.c_str()).stopAnimation();
        name.format("IMG_status_elem_burst@%02d", i);
        ui::UIObjectAcc(acc.unknown10, name.c_str()).stopAnimation();
      }
      ui::UIObjectAcc gauge(acc.unknown10, "IMG_status_gauge_bar");
      int ctrl = GfMenuObjUtil::getCtrlID(gauge.unknown10);
      if (ctrl != -1) {
        GfMenuObjUtil::stopCtrl(ctrl);
      }
    }
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_out_l");
    param.unknown14 = 10;
    param.unknown04 = 2;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown0c = 0;
    break;
  }
  case 0xd: {
    u32 state = event.unknown08;
    u32 kind = event.unknown0c;
    u32 index = event.unknown10;
    u32 value = event.unknown14;
    // The motion blocks of the kinds 0, 2 and 3 stay written out (ruling 8): a helper taking data, motion, loop flags and child gives 538 instructions against the game's 536.
    switch (kind) {
    case 0: {
      mm::mtl::FixStr<32> name;
      name.format("TXT_status_elem_burst@%02d", index + 1);
      if (state == 5) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("cmn_fade_emotion", "fade_in");
        param.unknown11 = true;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, name.c_str());
      } else {
        acc.setDispChild(false, name.c_str());
      }
      break;
    }
    case 1: {
      mm::mtl::FixStr<32> name;
      name.format("IMG_status_elem_icon_eff@%02d", index + 1);
      int ctrl = GfMenuObjUtil::getCtrlID(acc.searchChild(name.c_str()));
      if (ctrl != -1) {
        GfMenuObjUtil::stopCtrl(ctrl);
      }
      if (state == 5) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x40002;
        param.unknown2c = 0.3f;
        param.unknown10 = true;
        param.unknown0c = 1;
        param.unknown00 = 1.0f;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, name.c_str());
      } else {
        acc.setDispChild(false, name.c_str());
      }
      break;
    }
    case 2: {
      if (unknown0c == 0 || GfMenuManager::getTargetObjHandle() == unknown020) {
        break;
      }
      GfObjAcc target(GfMenuManager::getTargetObjHandle());
      if (!target.isValid()) {
        break;
      }
      GfObjProperty *property = GfObjUtil::getProperty(GfMenuManager::getTargetObjHandle());
      if (property == nullptr) {
        break;
      }
      GfObjPropertyEnemy *enemy = property->getEnemy();
      if (state != 4 || enemy == nullptr || enemy->unknown120.size() <= index) {
        break;
      }
      u32 attribute = enemy->unknown120[index];
      if (attribute == 0) {
        break;
      }
      int damage = attribute * 4 - (value + 1);
      if (damage < 0) {
        damage = 0;
      }
      int level = m_menuObjChainAttack->unknown30[attribute] - damage;
      if (level < 1) {
        break;
      }
      mm::mtl::FixStr<32> name;
      name.format("IMG_status_elem_eff@%02d", index + 1);
      if (level == 1) {
        ui::UIObjectAcc(acc.unknown10, name.c_str()).startAnimation("damage_a", false);
      } else {
        ui::UIObjectAcc(acc.unknown10, name.c_str()).startAnimation("damage_b", false);
      }
      name.format("LAY_status_elem@%02d", index + 1);
      GfMenuObjUtil::CtrlParam param;
      param.unknown008("cmn_damage", "fadein");
      param.unknown11 = true;
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, name.c_str());
      m_menuObjChainAttack->unknown30[attribute] = damage;
      break;
    }
    case 3: {
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown004("fade_in_l");
        param.unknown11 = true;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, "TXT_status_damage_num");
      }
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("cmn_levelup_text_fadein_blur", "fade_in");
        param.unknown11 = true;
        param.unknown14 = 8;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_status_damage_num_eff");
      }
      break;
    }
    case 4:
      if (state == 1) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x40000000;
        param.unknown00 = 1.0f;
        param.unknown10 = true;
        param.unknown0c = 4;
        param.unknown14 = 8;
        param.unknown38 = 1.0f;
        GfMenuObjUtil::startCtrl(acc.searchChild("IMG_status_gauge_bar"), param, nullptr);
        GfMenuObjUtil::playSE(0x26);
      } else {
        ui::UIObjectAcc gauge(acc.unknown10, "IMG_status_gauge_bar");
        int ctrl = GfMenuObjUtil::getCtrlID(gauge.unknown10);
        if (ctrl != -1) {
          GfMenuObjUtil::stopCtrl(ctrl);
        }
      }
      break;
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjChainAttack::ExtendListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 3:
    break;
  case GfMenuTypes::unknown003_33:
    if (unknown0c == 0) {
      acc.setDisp(true);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l_early");
      param.unknown04 = 1;
      param.unknown11 = true;
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 1;
    }
    break;
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_r_early");
      param.unknown11 = true;
      param.unknown04 = 2;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 0;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjChainAttack::ResultListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  case 0xb:
    closeResult();
    break;
  case 0xc:
    GfMenuObject::registTimer(acc.unknown10, 0, static_cast<f32>(unknown0c) / 100.0f, false);
    break;
  case GfMenuTypes::unknown003_33:
    if (unknown0c == 0) {
      // The game reads the float parameter before the first call (the UIObjectAcc constructor); a local places that load.
      f32 time = event.unknown0c_f32;
      ui::UIObjectAcc base(acc.unknown10, "IMG_result_info_bg");
      base.startAnimationFromID(1, false);
      GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_r");
      param.unknown11 = true;
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_info");
      acc.setDisp(true);
      unknown0c = static_cast<int>(time * 100.0f);
      GfMenuObjUtil::playJingle(0xe);
      // The game stores the state 1 right after the jingle, over the time it stored before (ruling 5, P3: both stores are in the game).
      unknown0c = 1;
    }
    break;
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 2;
      param.unknown00 = 0.25f;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      GfMenuObject::releaseTimer(acc.unknown10);
      unknown0c = 0;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjChainAttack::FullBurstListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    UIObjectListener::reciveEvent(event, handle);
    break;
  case 3:
    if (event.unknown08 != 1) {
      break;
    }
    acc.setDisp(false);
    break;
  case GfMenuTypes::unknown003_33: {
    ui::UIObjectAcc base(acc.unknown10, "IMG_full_burst_base");
    base.startAnimation("fadein", false);
    GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown008("mnu065_fb_base", "fadein");
      param.unknown11 = true;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "TXT_full_burst");
    }
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown008("mnu065_fb_base_hilight", "fadein");
      param.unknown11 = true;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "TXT_full_burst_eff");
    }
    {
      ui::UIObjectAcc effect(acc.unknown10, "IMG_full_burst_bg");
      effect.setAlpha(0.0f);
      GfMenuObjUtil::CtrlParam fade;
      // The explicit default delay and loop flags give the game's store order for this parameter block (0x71004274e0, 168 instructions); the constructor's zeroing alone moves two store groups.
      fade.unknown14 = 0;
      fade.unknown1c = 0.0f;
      fade.unknown08 = 1;
      fade.unknown00 = GfMenuObjUtil::getCtrlMotionTime("mnu065_fb_base", "fadein") * 0.5f;
      GfMenuObjUtil::startCtrl(acc.unknown10, fade, "IMG_full_burst_bg");
    }
    acc.setDisp(true);
    break;
  }
  case 12: {
    GfMenuObject::termCallContext(acc.unknown10);
    GfMenuObjUtil::CtrlParam param;
    param.unknown005(2, 0.2f);
    param.unknown14 = 10;
    param.unknown04 = 1;
    int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "IMG_full_burst_bg");
    GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
