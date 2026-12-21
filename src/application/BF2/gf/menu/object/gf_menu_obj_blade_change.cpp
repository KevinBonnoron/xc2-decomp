#include "gf/menu/object/gf_menu_obj_blade_change.h"

#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_gfobj_adapter.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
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

} // namespace gf
