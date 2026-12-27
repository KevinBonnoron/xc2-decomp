#include "gf/menu/object/gf_menu_obj_blade_change.h"

#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_gfobj_adapter.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixstr.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/ui_object_acc.h"

namespace gf {
class GfMenuCallContext;

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x3c;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown002 = 0x104;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown003 = 0x102;

GfMenuObjBladeChange::GfMenuObjBladeChange(u32 handle)
    : GfMenuObject(handle), unknown24(-1), unknown28(-1), unknown2c(false), unknown2d(false), unknown2e(false), unknown48(-1), unknown4c(-1), unknown50(-1), unknown54(-1) {}

GfMenuObjBladeChange::~GfMenuObjBladeChange() { ; }

void GfMenuObjBladeChange::initialize() {
  ui::UIObjectAcc acc(unknown18);
  if (acc.isValid()) {
    ui::UIObjectAcc main(acc.unknown10, "LAY_main");
    attachExternalCall(unknown001, main.unknown10);
#line 93
    BladeListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeListener(this);
    unknown172(main, listener);
    for (u32 i = 0; i < 3; i++) {
      mm::mtl::FixStr<32> name;
      name.format("IMG_face@%02d", i + 1);
      ui::UIObjectAcc face(acc.unknown10, name.c_str());
      GfMenuAdapter *faceAdapter = GfMenuCharDataAdapter::createFromPartyBlade(face.unknown10, 3, 0, i, true, false, true);
      if (faceAdapter != nullptr) {
        faceAdapter->setDispAlphaMode(true);
      }
      {
        name.format("TXT_info_name@%02d", i + 1);
        ui::UIObjectAcc info(acc.unknown10, name.c_str());
        GfMenuAdapter *infoAdapter = GfMenuCharDataAdapter::createFromPartyBlade(info.unknown10, 2, 0, i, true, false, true);
        if (infoAdapter != nullptr) {
          infoAdapter->setDispAlphaMode(true);
          name.format("LAY_info@%02d", i + 1);
          GfMenuObjUtil::createSyncPlugin(acc.searchChild(name.c_str()), info.unknown10, 0x10);
          name.format("LAY_info_contents@%02d", i + 1);
          ui::UIObjectAcc contents(acc.searchChild(name.c_str()));
          GfMenuObjUtil::FitOption option;
          option.unknown02 = true;
          option.unknown04.x = 0xc;
          name.format("IMG_info_bg@%02d", i + 1);
          GfMenuObjUtil::createFitPlugin(acc.searchChild(name.c_str()), contents.unknown10, 0xf, 0, option);
        }
        name.format("IMG_info_wpn@%02d", i + 1);
        GfMenuCharDataAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x29, 0, i, true, false, true);
        GfMenuObjUtil::createDockPlugin(acc.searchChild(name.c_str()), info.unknown10, 1, mm::Pnt<s16>(4, 0), 0);
      }
      name.format("IMG_info_elem@%02d", i + 1);
      GfMenuCharDataAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x2a, 0, i, true, false, true);
      name.format("IMG_face_mark@%02d", i + 1);
      GfMenuCharDataAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 3, 0, i, true, false, true);
      name.format("LAY_face_mark@%02d", i + 1);
      GfMenuGfObjAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x28, 0, i, true, true);
      addDispEventCondition(main.unknown10, name.c_str(), 2, i, false);
      name.format("IMG_face_bg@%02d", i + 1);
      GfMenuGfObjAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x27, 0, i, true, true);
      addDispEventCondition(main.unknown10, name.c_str(), 1, i, false);
      name.format("IMG_gauge@%02d", i + 1);
      GfMenuAdapter *gaugeAdapter = GfMenuGfObjAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x25, 0, i, true, true);
      if (gaugeAdapter != nullptr) {
        gaugeAdapter->setNumberInterpolateMode(0.25f);
        ui::UIObjectAcc(acc.unknown10, name.c_str()).startAnimation("start", true);
      }
      addNumberEventCondition(main.unknown10, name.c_str(), 0, i, 1.0f);
      name.format("IMG_gauge_homuri@%02d", i + 1);
      GfMenuAdapter *homuriAdapter = GfMenuGfObjAdapter::createFromPartyBlade(acc.searchChild(name.c_str()), 0x26, 0, i, true, true);
      if (homuriAdapter != nullptr) {
        ui::UIObjectAcc homuri(acc.unknown10, name.c_str());
        homuri.setExtType(4);
        homuriAdapter->setNumberReverseMode(true);
      }
      name.format("LAY_blade@%02d", i + 1);
      ui::UIObjectAcc blade(acc.unknown10, name.c_str());
      name.format("LAY_blade_gauge@%02d", i + 1);
      GfMenuObjUtil::createSyncPlugin(acc.searchChild(name.c_str()), blade.unknown10, 2);
    }
    GfMenuObject::initialize();
  }
}

void GfMenuObjBladeChange::finalize() { GfMenuObject::finalize(); }

void GfMenuObjBladeChange::update() {
  ui::UIObjectAcc(unknown18).setAlpha(1.0f);
  GfMenuObject::update();
}

// The curve is read before the method flags, and the stores of the second arm follow the order time, curve, method, distance, `unknown12`, `unknown14`
// (0x71003f4b4c to 0x71003f4b90): of the 720 orders of the stores of the two arms with the common tail below, only this one gives the game's `stp w8, w0, [sp, #16]`
// pairs and the same instruction order (73 instructions). The time of the awakening arm is stored after the `if`, with `unknown12` and `unknown14`: written in
// each arm, the two phis of the join come in the other order (`orr w8, wzr, #4` before `fmov s0, #0.25` at 0x71003f4b40). `unknown14 |= 4` reads the
// stored value again after the call of the else arm (0x71003f4ba4), which is why it is a `|=`.
void GfMenuObjBladeChange::ctrlAwakening(bool isAwakening) {
  ui::UIObjectAcc acc(unknown18, "LAY_main");
  if (isAwakening) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown0c = GfMenuObjUtil::getPresetCtrlCurve(1);
    param.unknown08 = 8;
    param.unknown20 = 0x40;
    if (unknown2c) {
      param.unknown00 = 0.25f;
    } else {
      param.unknown08 = 9;
      param.unknown00 = GfMenuObjUtil::getPresetCtrlTime(1);
    }
    param.unknown12 = true;
    param.unknown14 |= 4;
    param.unknown18 = unknown24;
    unknown24 = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
  } else {
    GfMenuObjUtil::CtrlParam param;
    param.unknown00 = 0.25f;
    param.unknown0c = GfMenuObjUtil::getPresetCtrlCurve(1);
    param.unknown08 = 0x10;
    param.unknown20 = 0;
    param.unknown12 = true;
    param.unknown14 |= 4;
    param.unknown18 = unknown24;
    unknown24 = GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
  }
}

// The game runs the constructor of `param` twice in a row before the branch (0x71003f4c18 and 0x71003f4c20 store the same words, both groups end with
// `stp xzr, xzr, [sp, #8]`): `param` is constructed at its declaration and again by `param = CtrlParam()` at the start of each arm, which SimplifyCFG hoists
// above the test (68 instructions; one construction is 59, the assignment before the `if` 60). `unknown08 |= 1` and `|= 2` read the constructed zero
// (`and x8, xzr, #0xffffffff; orr w8, w8, #1`): with `= 1` the function has 67 instructions.
void GfMenuObjBladeChange::ctrlHomuri(bool isHomuri) {
  ui::UIObjectAcc acc(unknown18, "LAY_main");
  GfMenuObjUtil::CtrlParam param;
  if (isHomuri) {
    param = GfMenuObjUtil::CtrlParam();
    param.unknown08 |= 1;
    param.unknown00 = 0.25f;
    GfMenuObjUtil::startCtrl(acc.searchChild("LAY_blade_sp"), param, nullptr);
    acc.setDispChild(true, "IMG_blade_sp_icon");
  } else {
    param = GfMenuObjUtil::CtrlParam();
    param.unknown08 |= 2;
    param.unknown00 = 0.25f;
    GfMenuObjUtil::startCtrl(acc.searchChild("LAY_blade_sp"), param, nullptr);
    acc.setDispChild(false, "IMG_blade_sp_icon");
  }
}

void GfMenuObjBladeChange::updateFace(u32 index) {
  mm::mtl::FixStr<32> name;
  name.format("IMG_face@%02d", index + 1);
  ui::UIObjectAcc face(unknown18, name.c_str());
  if (face.isValid()) {
    if ((!unknown2e && (unknown30[index].unknown04 & 4)) || (unknown30[index].unknown04 & 2)) {
      face.setMulColor("select");
    } else {
      face.setMulColor("gray");
    }
  }
}

void GfMenuObjBladeChange::enableAwakening(bool) {}

void GfMenuObjBladeChange::close() { unknown146(unknown001, GfMenuTypes::unknown003_34); }

void GfMenuObjBladeChange::startChainAttack(GfMenuCallContext *context) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = unknown002;
    event.unknown08 = 1;
    GfMenuObject::sendEvent(acc.unknown10, event, GfMenuObjUtil::getParamMenu()->unknown18);
    if (context != nullptr && GfMenuObjUtil::checkCCStart(context)) {
      GfMenuObject::startCallContext(context, unknown001, acc.unknown10);
    }
  }
}

void GfMenuObjBladeChange::exitChainAttack() { unknown146(unknown001, unknown002); }

void GfMenuObjBladeChange::open() { unknown146(unknown001, GfMenuTypes::unknown003_33); }

void GfMenuObjBladeChange::pushGroupUp() { unknown146(unknown001, unknown003); }

void GfMenuObjBladeChange::dispInfo(bool isDisp) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    acc.setDispChild(isDisp, "LAY_info");
  }
}

void GfMenuObjBladeChange::pushBladeChange(unsigned int blade) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown08 = blade;
    event.unknown0c = 0;
    event.unknown00 = 0x103;
    GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjBladeChange::BladeListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    unknown10 = 0;
    break;
  case 3:
    if (static_cast<int>(event.unknown08) > 0 && unknown0c == event.unknown08) {
      GfMenuObject::termCallContext(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_33:
    if (!m_menuObjBladeChange->unknown2d) {
      GfMenuObjUtil::PresetCtrlParam param;
      param.unknown10 = 0;
      param.unknown00 = 1;
      param.unknown0d = true;
      param.unknown08 = m_menuObjBladeChange->unknown24;
      m_menuObjBladeChange->unknown24 = GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
      int count = 0;
      for (u32 i = 0; i < 3; i++) {
        if (GfGameParty::getDriverBdatId(i) != 0) {
          count++;
        }
      }
      acc.setDispChild(count > 1, "LAY_group_up");
      unknown10 = count > 1;
    } else {
      m_menuObjBladeChange->ctrlAwakening(true);
    }
    m_menuObjBladeChange->unknown2c = true;
    break;
  case GfMenuTypes::unknown003_34: {
    GfMenuObjUtil::PresetCtrlParam param;
    param.unknown10 = 0;
    param.unknown00 = 1;
    param.unknown04 = 1;
    param.unknown0d = true;
    param.unknown08 = m_menuObjBladeChange->unknown24;
    m_menuObjBladeChange->unknown24 = GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
    m_menuObjBladeChange->unknown2c = false;
    break;
  }
  case GfMenuTypes::unknown003_257: {
    bool isHomuri = event.unknown08_u16 == 1;
    if (m_menuObjBladeChange->unknown2c) {
      m_menuObjBladeChange->ctrlAwakening(isHomuri);
    }
    m_menuObjBladeChange->ctrlHomuri(isHomuri);
    m_menuObjBladeChange->unknown2d = isHomuri;
    break;
  }
  case GfMenuTypes::unknown003_258:
    if (unknown10 != 0) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 0x40080000;
      param.unknown2c = 1.2f;
      param.unknown38 = 1.0f;
      param.unknown00 = 0.4f;
      param.unknown0c = 4;
      param.unknown11 = true;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_group_up");
    }
    break;
  case GfMenuTypes::unknown003_259:
    if (m_menuObjBladeChange->unknown2c) {
      GfMenuObjUtil::playSE(0x2d);
    }
    break;
  case GfMenuTypes::unknown003_260: {
    bool isChainAttack = event.unknown08 == 1;
    mm::mtl::FixStr<32> name;
    mm::mtl::FixStr<32> layout;
    f32 delay = GfMenuObjUtil::getParamMenu()->unknown18;
    if (isChainAttack) {
      u32 i = 0;
      do {
        name.format("IMG_face@%02d", i + 1);
        ui::UIObjectAcc face(acc.unknown10, name.c_str());
        name.format("LAY_blade@%02d", i + 1);
        ui::UIObjectAcc blade(acc.unknown10, name.c_str());
        if (blade.unknown10 != 0 && blade.isDisp()) {
          layout.format("chain%02d", i + 1);
          acc.setLayout(blade.unknown10, layout.c_str());
        }
        name.format("IMG_face_bg@%02d", i + 1);
        {
          ui::UIObjectAcc background(acc.unknown10, name.c_str());
          background.setAlpha(0.0f);
        }
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("sample", "fadein");
        param.unknown00 = delay;
        param.unknown1c = delay * i;
        param.unknown04 = i + 1;
        int ctrl = GfMenuObjUtil::startCtrl(blade.unknown10, param, nullptr);
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
        blade.setAlpha(0.0f);
        name.format("LAY_info@%02d", i + 1);
        ui::UIObjectAcc info(acc.unknown10, name.c_str());
        if (info.isValid() && info.isDisp()) {
          mm::Rect<s16> rect;
          info.getRect(rect, ui::UIObjectAcc::RECT_SCALED);
          mm::Pnt<s16> pos;
          blade.getPos(pos);
          pos.x -= rect.width + 0x18;
          GfMenuObjUtil::CtrlParam move;
          move.unknown00 = delay;
          move.unknown08 = 0x80;
          move.unknown26.x = pos.x;
          move.unknown26.y = rect.y;
          move.unknown14 = 4;
          move.unknown0c = 1;
          move.unknown1c = delay * i;
          GfMenuObjUtil::startCtrl(info.unknown10, move, nullptr);
        }
      } while (++i < 3);
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 2;
      param.unknown00 = GfMenuObjUtil::getParamMenu()->unknown18;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_group_up");
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "IMG_bg");
      unknown0c = 3;
      m_menuObjBladeChange->unknown2e = isChainAttack;
    } else {
      for (u32 i = 0; i < 3; i++) {
        name.format("IMG_face@%02d", i + 1);
        ui::UIObjectAcc face(acc.unknown10, name.c_str());
        name.format("LAY_blade@%02d", i + 1);
        ui::UIObjectAcc blade(acc.unknown10, name.c_str());
        if (blade.unknown10 != 0 && blade.isDisp()) {
          layout.format("gauge%02d", i + 1);
          acc.setLayout(blade.unknown10, layout.c_str());
        }
        name.format("IMG_face_bg@%02d", i + 1);
        {
          ui::UIObjectAcc background(acc.unknown10, name.c_str());
          background.setAlpha(1.0f);
        }
        m_menuObjBladeChange->updateFace(i);
        blade.setScale(mm::Vec2(0.0f, 1.0f));
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x100000;
        if (m_menuObjBladeChange->unknown30[i].unknown04 & 4) {
          param.unknown2c = 1.3f;
          param.unknown30 = 1.3f;
        } else {
          param.unknown2c = 1.0f;
          param.unknown30 = 1.0f;
        }
        param.unknown00 = GfMenuObjUtil::getParamMenu()->unknown18;
        GfMenuObjUtil::startCtrl(blade.unknown10, param, nullptr);
        name.format("LAY_info@%02d", i + 1);
        ui::UIObjectAcc info(acc.unknown10, name.c_str());
        if (info.isValid() && info.isDisp()) {
          int ctrl = GfMenuObjUtil::getCtrlID(info.unknown10);
          if (ctrl != -1) {
            GfMenuObjUtil::CtrlParam move;
            move.unknown18 = ctrl;
            move.unknown08 = 0x80000000;
            move.unknown0c = 1;
            move.unknown00 = GfMenuObjUtil::getParamMenu()->unknown18;
            GfMenuObjUtil::startCtrl(info.unknown10, move, nullptr);
          }
        }
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 1;
      param.unknown00 = GfMenuObjUtil::getParamMenu()->unknown18;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_group_up");
      GfMenuObjUtil::startCtrl(acc.unknown10, param, "IMG_bg");
      m_menuObjBladeChange->unknown2e = isChainAttack;
    }
    break;
  }
  case 0xd: {
    int type = event.unknown08;
    u32 index = event.unknown10;
    mm::mtl::FixStr<32> name;
    switch (event.unknown0c) {
    case 0: {
      name.format("IMG_gauge@%02d", index + 1);
      u32 gauge = acc.searchChild(name.c_str());
      if (gauge != 0) {
        ui::UIObjectAcc gaugeAcc(gauge);
        if (type == 1) {
          gaugeAcc.setAlpha(0.0f);
          m_menuObjBladeChange->unknown30[index].unknown04 |= 2;
          GfMenuObjUtil::playSE(0x2c);
        } else {
          gaugeAcc.setAlpha(1.0f);
          m_menuObjBladeChange->unknown30[index].unknown04 &= ~2;
        }
      }
      m_menuObjBladeChange->updateFace(index);
      break;
    }
    case 2:
      name.format("LAY_face_mark@%02d", index + 1);
      if (type == 5 && !(m_menuObjBladeChange->unknown30[index].unknown04 & 4)) {
        ui::UIObjectAcc mark(acc.unknown10, name.c_str());
        int ctrl = m_menuObjBladeChange->unknown48;
        if (ctrl != -1) {
          GfMenuObjUtil::setCtrlDefault(ctrl);
          GfMenuObjUtil::stopCtrl(ctrl);
        }
        mark.setAddColor("cyan");
        GfMenuObjUtil::CtrlParam param;
        param.unknown00 = 1.0f;
        param.unknown08 = 0x40002;
        param.unknown0c = 0;
        param.unknown10 = true;
        param.unknown2c = 0.5f;
        m_menuObjBladeChange->unknown48 = GfMenuObjUtil::startCtrl(mark.unknown10, param, nullptr);
      }
      break;
    case 1: {
      mm::mtl::FixStr<32> blade;
      blade.format("LAY_blade@%02d", index + 1);
      ui::UIObjectAcc bladeAcc(handle, blade.c_str());
      if (type == 5) {
        m_menuObjBladeChange->unknown30[index].unknown04 |= 4;
        bladeAcc.setScale(mm::Vec2(1.0f, 1.0f));
        {
          GfMenuObjUtil::CtrlParam param;
          param.unknown08 = 0x80000;
          param.unknown0c = 0;
          param.unknown00 = 0.1f;
          param.unknown2c = 1.3f;
          param.unknown11 = true;
          GfMenuObjUtil::startCtrl(bladeAcc.unknown10, param, nullptr);
        }
        blade.format("IMG_face@%02d", index + 1);
        ui::UIObjectAcc face(handle, blade.c_str());
        face.setAddColor("black");
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x40000000;
        param.unknown38 = 1.0f;
        param.unknown00 = 0.1f;
        param.unknown0c = 3;
        GfMenuObjUtil::startCtrl(face.unknown10, param, nullptr);
      } else {
        m_menuObjBladeChange->unknown30[index].unknown04 &= ~4;
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x80000;
        param.unknown00 = 0.1f;
        param.unknown2c = 1.0f;
        param.unknown0c = 0;
        GfMenuObjUtil::startCtrl(bladeAcc.unknown10, param, nullptr);
      }
      m_menuObjBladeChange->updateFace(index);
      break;
    }
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
