#include "gf/menu/object/gf_menu_obj_button_challenge2.h"

#include "bdat.h"
#include "fw/fw_pad.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "ml/rand.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/rtti.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_curve.h"
#include "ui/ctrl/ui_ctrl_manager.h"
#include "ui/event/ui_event_data.h"
#include "ui/shape/ui_shape.h"
#include "ui/shape/ui_shape_ring.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x4b;

// Inferred helper: casts a shape to the ring shape when it is one; original name unknown.
static ui::UIShapeRing *unknown003(ui::UIShape *shape) { return shape != nullptr ? mm::mtl::dynamicCast<ui::UIShapeRing>(shape) : nullptr; }

// Inferred role: animation index of a button type; original name unknown.
static const int unknown004[6] = {0, 0, 1, 2, 3, 0};

GfMenuObjButtonChallenge2::GfMenuObjButtonChallenge2(u32 handle)
    : GfMenuObject(handle), m_openParam(), unknown84(0), unknown88(0), unknown8c(0), unknown90(0), unknown94(0), unknown98(0), unknown9c(1.0f), unknown0a0(this), unknown358(false), unknown359(false),
      unknown35a(0) {
  unknown4a0 = false;
  unknown49c = 0;
  unknown490 = unknown013();
  // The game clears all three ctrl pointers after the timing reset, not alongside each updater's vtable.
  for (unknown005 &ring : unknown3b8) {
    ring.unknown28.ctrl = nullptr;
  }
}

GfMenuObjButtonChallenge2::~GfMenuObjButtonChallenge2() {
  for (u32 i = 0; i < 3; i++) {
    if (unknown3b8[i].unknown28.ctrl != nullptr) {
      ui::UICtrlManager::get()->delUpdater(unknown3b8[i].unknown28);
    }
    unknown3b8[i].unknown28.ctrl = nullptr;
  }
}

void GfMenuObjButtonChallenge2::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (main.isValid()) {
    ui::UIObjectAcc(unknown18).setAlpha(1.0f);
    attachExternalCall(unknown001, main.unknown10);
// __LINE__ must be 139 as in the original file: it is the line argument of operator new.
#line 139
    MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    unknown172(main, listener);
    GfMenuObject::initialize();
    u32 count = main.countChild("LAY_challenge_v2@%02d", 1);
    {
      mm::mtl::FixStr<32> name;
      ui::UIObjectAcc(main.unknown10, "POL_ring_v2@01").getSize(true, unknown3b2, unknown3b2);
      ui::UIObjectAcc(main.unknown10, "POL_challenge_hit_a@01").getSize(true, unknown3b0, unknown3b0);
      for (u32 i = 0; i < count; i++) {
        name.format("LAY_challenge_v2@%02d", i + 1);
// __LINE__ must be 156 as in the original file: it is the line argument of operator new.
#line 156
        RingListener *ringListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) RingListener(this);
        unknown179(main, name.c_str(), ringListener);
        name.format("IMG_challenge_btn_push_eff@%02d", i + 1);
        ui::UIObjectAcc(main.unknown10, name.c_str()).setIgnoreSize(true);
      }
    }
    ui::UIObjectAcc contents(main.unknown10, "LAY_guide_contents");
    GfMenuObjUtil::FitOption option;
    option.unknown02 = true;
    GfMenuObjUtil::createFitPlugin(main.searchChild("IMG_guide_bg"), contents.unknown10, 0x18, 0, option);
    contents.getPosCenter(unknown360);
  }
}

void GfMenuObjButtonChallenge2::finalize() { GfMenuObject::finalize(); }

void GfMenuObjButtonChallenge2::update() {
  unknown0a0.unknown003();
  GfMenuObject::update();
}

void GfMenuObjButtonChallenge2::open(GfMenuCallContext *context, const OpenParam &param, unsigned int sequence) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
    if (acc.isValid() && isValidParam(param)) {
// __LINE__ must be 258 as in the original file: it is the line argument of operator new.
#line 258
      OpenParam *openParam = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) OpenParam();
      if (openParam != nullptr) {
        *openParam = param;
        ui::EventData event;
        event.unknown00 = GfMenuTypes::unknown003_33;
        event.unknown08_ptr = openParam;
        event.unknown10 = sequence;
        GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
        GfMenuObject::startCallContext(context, unknown001, acc.unknown10);
      }
    }
  }
}

bool GfMenuObjButtonChallenge2::isValidParam(const OpenParam &param) {
  if (param.unknown00 == 0) {
    return false;
  }
  if (param.unknown08.size() == 0) {
    return false;
  }
  bool isValid = true;
  int total = 0;
  for (u32 i = 0; i < param.unknown08.size(); i++) {
    const unknown002 &challenge = param.unknown08[i];
    if (challenge.unknown00 < 1 || challenge.unknown00 > 5 || challenge.unknown02 == 0) {
      isValid = false;
      break;
    }
    total += challenge.unknown02;
    if (challenge.unknown01 < 1 || challenge.unknown01 > 2) {
      isValid = false;
      break;
    }
    if (challenge.unknown01 == 1 && challenge.unknown04 == 0) {
      isValid = false;
      break;
    }
    if (challenge.unknown01 == 2 && (challenge.unknown08 == 0 || challenge.unknown0a == 0)) {
      isValid = false;
      break;
    }
  }
  return isValid && total == 100;
}

void GfMenuObjButtonChallenge2::dispRelationHUD(bool) {}

void GfMenuObjButtonChallenge2::importOpenParam(OpenParam &param, unsigned int challenge) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_BTN_CHALLENGE2);
  u8 *paramBdat = GfDataBdat::getFP(BDAT_MNU_CHALLENGE_PARAM);
  if (!GfMenuBdat::isValidBdatID(bdat, challenge)) {
    return;
  }
  param.unknown00 = Bdat::getVal(bdat, "Speed", challenge).valueU8;
  param.unknown02 = Bdat::getVal(bdat, "Wait", challenge).valueU16;
  u8 type = 0;
  if (Bdat::getMember(bdat, "Type") != nullptr) {
    type = Bdat::getVal(bdat, "Type", challenge).valueU8;
  }
  param.unknown04 = type;
  param.unknown08.clear();
  for (u32 i = 1; i != 4; i++) {
    mm::mtl::FixStr<32> name;
    name.format("Param%d", i);
    u8 id = Bdat::getVal(bdat, name.c_str(), challenge).valueU8;
    if (GfMenuBdat::isValidBdatID(paramBdat, id)) {
      unknown002 info;
      name.format("BtnType%d", i);
      info.unknown00 = Bdat::getVal(bdat, name.c_str(), challenge).valueU8;
      name.format("Point%d", i);
      info.unknown02 = Bdat::getVal(bdat, name.c_str(), challenge).valueU8;
      name.format("Start%d", i);
      info.unknown0c = 0;
      if (Bdat::getMember(bdat, name.c_str()) != nullptr) {
        info.unknown0c = Bdat::getVal(bdat, name.c_str(), challenge).valueU16;
      }
      name.format("Hit%d", i);
      info.unknown0e = 0;
      if (Bdat::getMember(bdat, name.c_str()) != nullptr) {
        info.unknown0e = Bdat::getVal(bdat, name.c_str(), challenge).valueU16;
      }
      name.format("End%d", i);
      info.unknown10 = 0;
      if (Bdat::getMember(bdat, name.c_str()) != nullptr) {
        info.unknown10 = Bdat::getVal(bdat, name.c_str(), challenge).valueU16;
      }
      info.unknown12 = 0;
      if (Bdat::getMember(paramBdat, "PushSweetFrame") != nullptr) {
        info.unknown12 = Bdat::getVal(paramBdat, "PushSweetFrame", id).valueU16;
      }
      info.unknown01 = Bdat::getVal(paramBdat, "InputType", id).valueU8;
      info.unknown04 = Bdat::getVal(paramBdat, "PushRange", id).valueU16;
      info.unknown06 = Bdat::getVal(paramBdat, "PushSweetRange", id).valueU16;
      info.unknown08 = Bdat::getVal(paramBdat, "MashingCount", id).valueU8;
      info.unknown0a = Bdat::getVal(paramBdat, "MashingTime", id).valueU16;
      param.unknown08.push_back(info);
    }
  }
}

void GfMenuObjButtonChallenge2::open(GfMenuCallContext *context, unsigned int challenge, bool isDispButton, bool isSound) {
  OpenParam param;
  importOpenParam(param, challenge);
  param.m_optionParam.unknown00 = isDispButton;
  param.m_optionParam.unknown01 = isSound;
  open(context, param, 0);
}

void GfMenuObjButtonChallenge2::open(GfMenuCallContext *context, unsigned int challenge, const OptionParam &option) {
  OpenParam param;
  importOpenParam(param, challenge);
  param.m_optionParam = option;
  open(context, param, 0);
}

void GfMenuObjButtonChallenge2::openSequence(GfMenuCallContext *context, unsigned int challenge, bool isDispButton, bool isSound) {
  u32 id = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_BTN_CHALLENGE_SEQ), "challenge01", challenge).valueU16;
  if (id != 0) {
    OpenParam param;
    importOpenParam(param, id);
    param.m_optionParam.unknown00 = isDispButton;
    param.m_optionParam.unknown01 = isSound;
    open(context, param, challenge);
  }
}

void GfMenuObjButtonChallenge2::openSequence(GfMenuCallContext *context, unsigned int challenge, const OptionParam &option) {
  u32 id = Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_BTN_CHALLENGE_SEQ), "challenge01", challenge).valueU16;
  if (id != 0) {
    OpenParam param;
    importOpenParam(param, id);
    param.m_optionParam = option;
    open(context, param, challenge);
  }
}

u32 GfMenuObjButtonChallenge2::getResultPoint() const {
  u32 point = unknown98;
  if (unknown90 != 0) {
    point = unknown98 / (unknown94 + 1);
  }
  return point;
}

void GfMenuObjButtonChallenge2::resume(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    unknown141(unknown001, 0x101, 0, 0);
  }
}

void GfMenuObjButtonChallenge2::close(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    unknown141(unknown001, GfMenuTypes::unknown003_34, 0, 0);
  }
}

void GfMenuObjButtonChallenge2::setSpeedFactor(GfMenuCallContext *context, f32 speedFactor) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
    if (acc.isValid()) {
      ui::EventData event;
      event.unknown0c = 0;
      event.unknown00 = 0x102;
      event.unknown08_f32 = speedFactor;
      GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
    }
  }
}

void GfMenuObjButtonChallenge2::stopSeqCtrl() {
  for (int *ctrl = unknown330.begin(); ctrl != unknown330.end(); ctrl++) {
    GfMenuObjUtil::stopCtrl(*ctrl);
  }
  unknown330.clear();
}

bool GfMenuObjButtonChallenge2::seqStart() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  main.setDisp(true);
  unknown98 = 0;
  unknown80 = 0;
  unknown84 = 0;
  unknown88 = 0;
  unknown330.clear();
  unknown9c = 1.0f;
  GfMenuObject::enableInput(ui::UIObjectAcc(unknown18, "LAY_main").unknown10);
  unknown358 = false;
  unknown359 = false;
  unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqAppearCursor);
  return true;
}

void GfMenuObjButtonChallenge2::setupV2(const OpenParam &param) {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  mm::mtl::FixStr<32> name;
  if (m_openParam.unknown08.size() == 0) {
    GfMenuObject::termCallContext(main.unknown10);
  } else {
    for (u32 i = 0; i < m_openParam.unknown08.size(); i++) {
      name.format("LAY_challenge_v2@%02d", i + 1);
      GfMenuObject::sendOpenEvent(main.searchChild(name.c_str()), i, 0.0f);
    }
    unknown80 = 0;
    unknown84 = 0;
    unknown49c = 0;
    unknown490 = unknown013();
  }
}

bool GfMenuObjButtonChallenge2::seqEnd() {
  ui::UIObjectAcc acc(unknown18, "LAY_main");
  acc.setDisp(false);
  GfMenuObject::termCallContext(GfMenuObject::getAttachedObject(unknown001));
  return true;
}

void GfMenuObjButtonChallenge2::pushChallengeButtonV2(u8 button) {
  if (unknown80 >= m_openParam.unknown08.size()) {
    return;
  }
  if (unknown490.unknown00 < 3) {
    return;
  }
  const unknown002 &challenge = m_openParam.unknown08[unknown80];
  int frame = unknown490.unknown00 - 1;
  if (frame < challenge.unknown0c) {
    return;
  }
  u32 point;
  bool isMiss;
  if (challenge.unknown01 == 1) {
    if (challenge.unknown00 != button || frame < challenge.unknown0e - 1 - challenge.unknown12 || frame >= challenge.unknown10) {
      point = 0;
      isMiss = true;
    } else {
      point = challenge.unknown02;
      if (frame <= challenge.unknown0e + challenge.unknown12 + 1) {
        unknown35e = 1;
        isMiss = false;
      } else {
        point = challenge.unknown02 >> 1;
        unknown35e = 0;
        isMiss = false;
      }
    }
    if (m_openParam.unknown04 == 0) {
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_1, 1.0f);
    }
  } else if (challenge.unknown01 == 2) {
    if (challenge.unknown00 != button) {
      return;
    }
    isMiss = false;
    unknown84++;
    if (unknown84 == challenge.unknown08) {
      point = challenge.unknown02;
      unknown35e = 1;
      unknown88 = 2;
    } else {
      mm::mtl::FixStr<32> name;
      name.format("IMG_challenge_btn_push_v2@%02d", unknown80 + 1);
      {
        ui::UIObjectAcc pushButton(unknown18, name.c_str());
        pushButton.startAnimationFromIndex(challenge.unknown00 < 6 ? unknown004[challenge.unknown00] + 1 : 1, false);
      }
      name.format("IMG_challenge_btn_push_eff@%02d", unknown80 + 1);
      ui::UIObjectAcc effect(unknown18, name.c_str());
      GfMenuObjUtil::CtrlParam param;
      // Three frames of 0.033333335f: the game holds 0x3dccccce, whereas 0.1f is 0x3dcccccd.
      param.unknown00 = 3 * 0.033333335f;
      param.unknown2c = 1.0f;
      param.unknown08 = 0x40000;
      param.unknown0c = 3;
      GfMenuObjUtil::startCtrl(effect.unknown10, param, nullptr);
      point = 0;
    }
    if (m_openParam.unknown04 == 0) {
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_15, 1.0f);
    }
  } else {
    return;
  }
  if (isMiss) {
    unknown35a = 2;
    GfMenuObjUtil::playSE(0x32);
  } else {
    if (point == 0) {
      return;
    }
    GfMenuObjUtil::playSE(0x31);
    unknown35a = 1;
    unknown98 += point;
  }
  ui::UIObjectAcc acc(unknown18, "LAY_challenge_v2");
  mm::mtl::FixStr<32> name;
  ui::EventData event;
  if (unknown35a == 1) {
    name.format("IMG_challenge_hit_eff_v2@%02d", unknown80 + 1);
    ui::UIObjectAcc hit(unknown18, name.c_str());
    hit.setDisp(true);
    switch (unknown35e) {
    case 1:
      hit.startAnimation("excellent", false);
      break;
    case 0:
      hit.startAnimation("good", false);
      break;
    }
  }
  if (challenge.unknown01 == 1) {
    event.unknown00 = 0x103;
    if ((unknown49c & (1 << unknown80)) == 0) {
      name.format("LAY_challenge_v2@%02d", unknown80 + 1);
      GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
      unknown49c |= 1 << unknown80;
    }
  } else {
    event.unknown00 = 0x104;
    name.format("LAY_challenge_v2@%02d", unknown80 + 1);
    GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
  }
  unknown80++;
}

void GfMenuObjButtonChallenge2::notifyChallengeResult() {
  if (!unknown359) {
    GfMenuObject::addResultCallContext(GfMenuObject::getAttachedObject(unknown001), 2, getResultPoint());
    unknown359 = true;
  }
}

bool GfMenuObjButtonChallenge2::getChallengeMashingWait(u32 &wait) {
  if (unknown80 >= m_openParam.unknown08.size()) {
    return false;
  }
  if (m_openParam.unknown08[unknown80].unknown01 == 2) {
    wait = m_openParam.unknown08[unknown80].unknown0a;
    return true;
  }
  return false;
}

void GfMenuObjButtonChallenge2::setRingScaleV2(u32 index, f32 scale) {
  mm::mtl::FixStr<32> name;
  name.format("POL_ring_v2@%02d", index + 1);
  ui::UIShapeRing *ring = unknown003(ui::UIObjectAcc(unknown18, name.c_str()).getShape());
  if (ring != nullptr) {
    ring->setScale(scale);
  }
}

void GfMenuObjButtonChallenge2::setRingScale(f32 scale) {
  ui::UIShapeRing *ring = unknown003(ui::UIObjectAcc(unknown18, "POL_ring_v2@04").getShape());
  if (ring != nullptr) {
    ring->setScale(scale);
  }
}

void GfMenuObjButtonChallenge2::updateChallenge() {
  if (unknown348.size() != 0 && unknown80 < m_openParam.unknown08.size()) {
    mm::Rect<s16> rect;
    {
      ui::UIObjectAcc acc(unknown18, "POL_ring_v2@04");
      acc.getRect(rect, ui::UIObjectAcc::RECT_SCALED);
    }
    if (rect.width != 0 && rect.height != 0) {
      int ringSize = static_cast<int>(unknown3b2 * unknown348.front() - unknown3b0);
      if (m_openParam.unknown08[unknown80].unknown01 == 1 && ringSize < unknown3b0) {
        unknown80++;
      }
    }
  }
}

bool GfMenuObjButtonChallenge2::isSeqCtrlBusy() {
  int *ctrl = unknown330.begin();
  while (ctrl != unknown330.end()) {
    if (GfMenuObjUtil::isBusyCtrl(*ctrl)) {
      ctrl++;
    } else {
      unknown330.erase(ctrl);
    }
  }
  return !unknown330.empty();
}

void GfMenuObjButtonChallenge2::nextChallenge() {
  unknown80++;
  if (unknown80 == m_openParam.unknown08.size()) {
    notifyChallengeResult();
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqCheckSequence);
  } else {
    setup(m_openParam, unknown80, false);
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqAppearCursor);
  }
}

// Inferred role: whether the challenges are of the second kind; original name unknown.
static bool unknown100(const GfMenuObjButtonChallenge2::OpenParam &param) { return param.unknown08.size() != 0 && param.unknown08[0].unknown0e != 0 && param.unknown08[0].unknown10 != 0; }

bool GfMenuObjButtonChallenge2::seqCheckSequence() {
  u32 id = 0;
  if (unknown90 != 0) {
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_BTN_CHALLENGE_SEQ);
    mm::mtl::FixStr<32> name;
    unknown94++;
    name.format("challenge%02d", unknown94 + 1);
    if (Bdat::getMember(bdat, name.c_str()) != nullptr) {
      id = Bdat::getVal(bdat, name.c_str(), unknown90).valueU16;
    }
  }
  if (id != 0) {
    importOpenParam(m_openParam, id);
    if (unknown100(m_openParam)) {
      unknown4a0 = false;
      unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqWaitRestartV2);
    } else {
      setup(m_openParam, 0, false);
      unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqAppearCursor);
      unknown80 = 0;
    }
    return true;
  }
  unknown94--;
  if (m_openParam.m_optionParam.unknown01) {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqResultStart);
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqResultWait);
  } else {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqClose);
  }
  unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqEnd);
  notifyChallengeResult();
  return true;
}

bool GfMenuObjButtonChallenge2::seqWaitRestartV2() {
  if (!unknown4a0) {
    return false;
  }
  setupV2(m_openParam);
  unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqRunningV2);
  return true;
}

bool GfMenuObjButtonChallenge2::seqWaitMashingV2() {
  if (unknown80 < m_openParam.unknown08.size()) {
    if (++unknown490.unknown00 < unknown490.unknown08) {
      return false;
    }
    unknown80++;
  }
  ui::UIObjectAcc acc(unknown18, "LAY_challenge_v2");
  mm::mtl::FixStr<32> name;
  ui::EventData event;
  event.unknown00 = 0x104;
  for (u32 i = 0; i < m_openParam.unknown08.size(); i++) {
    name.format("LAY_challenge_v2@%02d", i + 1);
    GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
  }
  notifyChallengeResult();
  return true;
}

void GfMenuObjButtonChallenge2::setup(const OpenParam &param, unsigned int challengeIndex, bool isFirst) {
  if (param.unknown08.size() == 0) {
    return;
  }
  ui::UIObjectAcc main(unknown18, "LAY_main");
  if (isFirst) {
    main.setDispChild(false, "LAY_result");
  }
  ui::UIObjectAcc challengeLayer(main.unknown10, "LAY_challenge");
  unknown002 &challenge = m_openParam.unknown08[challengeIndex];
  u8 inputType = challenge.unknown01;
  {
    ui::UIObjectAcc ring(main.unknown10, "POL_ring_v2@04");
    setRingScale(1.0f);
    ring.setAlpha(1.0f);
  }
  if (challenge.unknown00 == 5) {
    challenge.unknown00 = ml::mtRand() % 4 + 1;
  }
  bool isPush = inputType == 1;
  main.setDispChild(isPush, "LAY_challenge_hit_v2@04");
  main.setDispChild(isPush, "IMG_challenge_btn_v2@04");
  main.setDispChild(!isPush, "LAY_challenge_btn_push_v2@04");
  if (!isPush) {
    ui::UIObjectAcc pushButton(main.unknown10, "IMG_challenge_btn_push_v2@04");
    pushButton.startAnimationFromIndex(challenge.unknown00 < 6 ? unknown004[challenge.unknown00] + 1 : 1, false);
    return;
  }
  f32 minSize = unknown3b0;
  f32 sizeRange = unknown3b2 - minSize;
  main.setDispChild(false, "LAY_challenge_btn_push_v2@04");
  f32 sweetSize = sizeRange * (static_cast<f32>(challenge.unknown06) / 1000.0f);
  f32 sweetRing = minSize * ((minSize + sweetSize) / minSize);
  f32 weight = (sweetRing - minSize) * 0.5f;
  ui::UIShapeRing *hitRing = unknown003(ui::UIObjectAcc(main.unknown10, "POL_challenge_hit_b@04").getShape());
  if (hitRing != nullptr) {
    hitRing->setScale((minSize + (sweetSize - weight)) / minSize);
    hitRing->setWeightScale(weight);
  }
  ui::UIShapeRing *glowRing = unknown003(ui::UIObjectAcc(main.unknown10, "POL_challenge_hit_b_glow@04").getShape());
  if (glowRing != nullptr) {
    glowRing->setScale((sweetRing + 14.0f) / unknown3b0);
  }
  {
    ui::UIObjectAcc hit(main.unknown10, "POL_challenge_hit_a@04");
    u16 range = challenge.unknown04;
    u16 sweet = challenge.unknown06;
    hit.setDisp(range > sweet);
    if (range > sweet) {
      f32 rangeSize = sizeRange * (static_cast<f32>(challenge.unknown04) / 1000.0f);
      f32 rangeScale = minSize * ((minSize + rangeSize) / minSize);
      f32 rangeWeight = (rangeScale - minSize) * 0.5f;
      ui::UIShapeRing *rangeRing = unknown003(ui::UIObjectAcc(main.unknown10, "POL_challenge_hit_a@04").getShape());
      if (rangeRing != nullptr) {
        rangeRing->setScale((minSize + (rangeSize - rangeWeight)) / minSize);
        rangeRing->setWeightScale(rangeWeight);
      }
    }
  }
  ui::UIObjectAcc button(main.unknown10, "IMG_challenge_btn_v2@04");
  button.setImageIndex(challenge.unknown00 < 6 ? unknown004[challenge.unknown00] : 0);
}

bool GfMenuObjButtonChallenge2::seqAppear() {
  if (unknown330.empty()) {
    ui::UIObjectAcc main(unknown18, "LAY_challenge");
    if (m_openParam.m_optionParam.unknown04 > 0.0f) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = m_openParam.m_optionParam.unknown04;
      param.unknown08 = 1;
      unknown330.push_back(GfMenuObjUtil::startCtrl(main.unknown10, param, nullptr));
    } else {
      main.setDisp(true);
    }
    ui::UIObjectAcc contents(main.unknown10, "LAY_guide_contents");
    contents.setPosCenter(unknown360);
  }
  return !isSeqCtrlBusy();
}

bool GfMenuObjButtonChallenge2::seqClose() {
  if (unknown330.empty()) {
    ui::UIObjectAcc main(unknown18, "LAY_main");
    if (m_openParam.m_optionParam.unknown04 > 0.0f) {
      if (main.isDisp()) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 2;
        param.unknown00 = m_openParam.m_optionParam.unknown04;
        param.unknown14 = 10;
        unknown330.push_back(GfMenuObjUtil::startCtrl(main.unknown10, param, nullptr));
      }
    } else {
      main.setDisp(false);
    }
  }
  return !isSeqCtrlBusy();
}

bool GfMenuObjButtonChallenge2::seqSuccess() {
  if (unknown330.empty()) {
    const unknown002 &challenge = m_openParam.unknown08[unknown80];
    GfMenuObjUtil::CtrlParam param;
    param.unknown00 = 0.25f;
    param.unknown08 = 2;
    param.unknown14 = 10;
    unknown330.push_back(GfMenuObjUtil::startCtrl(unknown18, param, "LAY_challenge_v2@04"));
  }
  if (isSeqCtrlBusy()) {
    return false;
  }
  nextChallenge();
  return true;
}

bool GfMenuObjButtonChallenge2::seqFailed() {
  if (unknown330.empty()) {
    const unknown002 &challenge = m_openParam.unknown08[unknown80];
    GfMenuObjUtil::CtrlParam param;
    param.unknown00 = 0.25f;
    param.unknown08 = 2;
    param.unknown14 = 10;
    unknown330.push_back(GfMenuObjUtil::startCtrl(unknown18, param, "LAY_challenge_v2@04"));
  }
  if (isSeqCtrlBusy()) {
    return false;
  }
  nextChallenge();
  return true;
}

bool GfMenuObjButtonChallenge2::seqRunningV2() {
  ui::UIObjectAcc acc(unknown18, "LAY_challenge_v2");
  mm::mtl::FixStr<32> name;
  ui::EventData event;
  event.unknown00 = 0x103;
  unknown490.unknown04 += GfMenuManager::getUpdateDT() * unknown9c;
  f32 frame = unknown490.unknown04 / 0.033333335f;
  unknown490.unknown00 = static_cast<int>(frame + (frame > 0.0f ? 0.5f : -0.5f));
  u32 finished = 0;
  for (u32 i = 0; i < m_openParam.unknown08.size(); i++) {
    if (!unknown3b8[i].unknown00.isBusy()) {
      finished++;
      u32 bit = 1 << i;
      if ((unknown49c & bit) == 0) {
        if (m_openParam.unknown08[i].unknown01 != 2) {
          unknown80++;
        }
        name.format("LAY_challenge_v2@%02d", i + 1);
        GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
        unknown49c |= bit;
      }
    } else {
      setRingScaleV2(i, unknown3b8[i].unknown00.values[0]);
    }
  }
  if (finished < m_openParam.unknown08.size()) {
    return false;
  }
  if (unknown490.unknown08 > unknown490.unknown00) {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqWaitMashingV2);
  } else {
    event.unknown00 = 0x104;
    for (u32 i = 0; i < m_openParam.unknown08.size(); i++) {
      name.format("LAY_challenge_v2@%02d", i + 1);
      GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
    }
    notifyChallengeResult();
  }
  unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqCheckSequence);
  return true;
}

bool GfMenuObjButtonChallenge2::seqResultWait() {
  if (unknown35c != 0) {
    unknown35c--;
    return false;
  }
  if (unknown330.empty()) {
    ui::UIObjectAcc text(unknown18, "LAY_result_text");
    if (text.isDisp()) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown08 = 0x10000000;
      param.unknown50 = "cmn_fade_motion_zoom";
      param.unknown58 = "fade_out";
      param.unknown11 = true;
      param.unknown14 = 10;
      unknown330.push_back(GfMenuObjUtil::startCtrl(text.unknown10, param, nullptr));
    }
  }
  if (isSeqCtrlBusy()) {
    return false;
  }
  ui::UIObjectAcc result(unknown18, "LAY_result");
  result.setDisp(false);
  return true;
}

// Inferred role: shrinks a ring from its full size; original name unknown.
static inline void unknown007(ui::UICtrlSimple<1> &ctrl, f32 duration, f32 to) {
  ui::UICtrlSimple<1>::Range ranges[1];
  ranges[0].from = 1.0f;
  ranges[0].to = to;
  ctrl.time = 0.0f;
  ctrl.duration = duration;
  ctrl.speedFactor = 1.0f;
  ctrl.curve = ui::UIUtil::getCurve(ui::CURVE_TYPE_LINEAR);
  ctrl.ranges[0] = ranges[0];
  ctrl.values[0] = ranges[0].from;
  ctrl.loop = false;
}

bool GfMenuObjButtonChallenge2::seqMovePush() {
  if (!unknown358) {
    unknown007(unknown368, 1000.0f / (m_openParam.unknown00 * 30.0f), static_cast<f32>(unknown3b0) / unknown3b2);
    if (unknown390.ctrl != nullptr) {
      ui::UICtrlManager::get()->delUpdater(unknown390);
    }
    unknown390.ctrl = &unknown368;
    ui::UICtrlManager::get()->addUpdater(unknown390);
    GfMenuObjUtil::playSE(0x30);
    unknown358 = true;
  } else if (unknown35a == 0 && unknown368.time != unknown368.duration) {
    f32 scale = unknown368.values[0];
    if (unknown348.size() == unknown348.capacity()) {
      unknown348.clear();
    }
    unknown348.push_back(scale);
    setRingScale(scale);
  } else {
    unknown358 = false;
    if (unknown390.ctrl != nullptr) {
      ui::UICtrlManager::get()->delUpdater(unknown390);
    }
    unknown390.ctrl = nullptr;
    if (unknown35a == 1) {
      unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqSuccess);
    } else {
      unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqFailed);
    }
    return true;
  }
  return false;
}

bool GfMenuObjButtonChallenge2::seqMoveMashing() {
  if (!unknown358) {
    unknown007(unknown368, 1000.0f / (m_openParam.unknown00 * 30.0f), static_cast<f32>(unknown3b0) / unknown3b2);
    if (unknown390.ctrl != nullptr) {
      ui::UICtrlManager::get()->delUpdater(unknown390);
    }
    unknown390.ctrl = &unknown368;
    ui::UICtrlManager::get()->addUpdater(unknown390);
    unknown358 = true;
    ui::UIObjectAcc main(unknown18, "LAY_main");
    GfMenuObject::enableInput(main.unknown10);
  } else if (unknown368.time != unknown368.duration) {
    f32 scale = unknown368.values[0];
    if (unknown348.size() == unknown348.capacity()) {
      unknown348.clear();
    }
    unknown348.push_back(scale);
    setRingScale(scale);
  } else {
    unknown358 = false;
    if (unknown390.ctrl != nullptr) {
      ui::UICtrlManager::get()->delUpdater(unknown390);
    }
    unknown390.ctrl = nullptr;
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqWaitMashing);
    return true;
  }
  return false;
}

bool GfMenuObjButtonChallenge2::seqWaitMashing() {
  u32 wait = unknown8c;
  if (unknown88 == 0 && unknown80 < m_openParam.unknown08.size() && m_openParam.unknown08[unknown80].unknown01 == 2) {
    wait = m_openParam.unknown08[unknown80].unknown0a;
    {
      ui::UIObjectAcc ring(unknown18, "LAY_ring_v2@04");
      ring.setDisp(false);
    }
    {
      ui::UIObjectAcc effect(unknown18, "IMG_challenge_btn_push_eff@04");
      effect.setDisp(true);
      effect.startAnimation("loop", false);
    }
    {
      ui::UIObjectAcc arrow(unknown18, "IMG_challenge_btn_push_arw@04");
      arrow.setDisp(true);
      arrow.startAnimation("loop", false);
    }
    unknown88 = 1;
    unknown8c = wait;
  }
  if (unknown35a == 0 && unknown8c != 0) {
    unknown8c--;
    return false;
  }
  {
    ui::UIObjectAcc effect(unknown18, "IMG_challenge_btn_push_eff@04");
    effect.setDisp(false);
    effect.stopAnimation();
  }
  {
    ui::UIObjectAcc arrow(unknown18, "IMG_challenge_btn_push_arw@04");
    arrow.setDisp(false);
    arrow.stopAnimation();
  }
  if (unknown35a == 1) {
    stopSeqCtrl();
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqSuccess);
  } else {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqFailed);
  }
  unknown88 = 0;
  return true;
}

bool GfMenuObjButtonChallenge2::seqAppearCursor() {
  if (m_openParam.m_optionParam.unknown00) {
    return false;
  }
  if (unknown330.empty()) {
    ui::UIObjectAcc main(unknown18, "LAY_challenge_v2@04");
    setRingScale(1.0f);
    main.setDispChild(true, "LAY_ring_v2@04");
    if (unknown80 == 0 && m_openParam.unknown02 != 0) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = m_openParam.unknown02 * 0.033333335f;
      param.unknown08 = 1;
      param.unknown0c = 1;
      unknown330.push_back(GfMenuObjUtil::startCtrl(main.unknown10, param, nullptr));
    } else {
      main.setDisp(true);
    }
    if (unknown80 < m_openParam.unknown08.size() && m_openParam.unknown08[unknown80].unknown01 == 2) {
      ui::UIObjectAcc ring(unknown18, "POL_ring_v2@04");
      ring.setAlpha(0.0f);
    }
  }
  if (isSeqCtrlBusy()) {
    return false;
  }
  const unknown002 &challenge = m_openParam.unknown08[unknown80];
  unknown35a = 0;
  if (challenge.unknown01 == 1) {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqMovePush);
  } else if (challenge.unknown01 == 2) {
    unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqMoveMashing);
  }
  return true;
}

bool GfMenuObjButtonChallenge2::seqResultStart() {
  if (unknown330.empty()) {
    {
      ui::UIObjectAcc main(unknown18, "LAY_main");
      GfMenuObject::disableInput(main.unknown10);
    }
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_CHALLENGE_RESULT);
    if (bdat != nullptr) {
      int top = Bdat::getIdTop(bdat);
      u32 point = getResultPoint();
      u32 text = 0;
      int i = 0;
      int rank = 0;
      for (; i < Bdat::getIdCount(bdat); i++) {
        if (point >= Bdat::getVal(bdat, "Point", i + top).valueU8) {
          text = Bdat::getVal(bdat, "Text", i + top).valueU32;
          rank = i + 1;
        }
      }
      if (text != 0) {
        ui::UIObjectAcc result(unknown18, "LAY_result");
        ui::UIObjectAcc resultText(unknown18, "LAY_result_text");
        ui::UIObjectAcc effect(result.unknown10, "IMG_result_eff");
        {
          ui::UIObjectAcc label(result.unknown10, "TXT_result");
          ui::UIObjectAcc shadow(result.unknown10, "TXT_result_shadow");
          label.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_MS), text));
          shadow.setText(ui::UIStr(GfDataBdat::getFP(BDAT_MENU_MS), text));
          if (rank == 3) {
            label.setTextFacePattern("element01");
            label.setAddColor("txt_bch_result_exc_add");
            GfMenuObjUtil::setColMulandAdd(shadow.unknown10, "txt_bch_result_exc");
          } else {
            label.setTextFacePattern("element03");
            label.setAddColor("txt_bch_result_good_add");
            GfMenuObjUtil::setColMulandAdd(shadow.unknown10, "txt_bch_result_good");
          }
        }
        result.setDisp(true);
        resultText.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.unknown08 = 0x10000000;
        param.unknown50 = "cmn_fade_motion_zoom_2";
        param.unknown58 = "fade_in";
        param.unknown11 = true;
        param.unknown14 = 8;
        unknown330.push_back(GfMenuObjUtil::startCtrl(resultText.unknown10, param, nullptr));
        GfMenuObject::addResultCallContext(GfMenuObject::getAttachedObject(unknown001), 3, rank);
        effect.startAnimation("start", false);
      }
    }
  }
  if (isSeqCtrlBusy()) {
    return false;
  }
  unknown35c = 30;
  return true;
}

// Inferred role: detaches the ring updater of a challenge; original name unknown. The owner is read again here: with the updater taken
// in the caller (a single-use pointer local or a reference argument) the listener loads it in another order (820 instructions, 3 differing rows).
static inline void unknown011(GfMenuObjButtonChallenge2 *owner, int index) {
  ui::UICtrlSimpleUpdater<ui::UICtrlSimple<1>> &updater = owner->unknown3b8[index].unknown28;
  if (updater.ctrl != nullptr) {
    ui::UICtrlManager::get()->delUpdater(updater);
  }
  updater.ctrl = nullptr;
}

// Inferred role: stops the ring interpolation of a challenge; original name unknown.
static inline void unknown008(GfMenuObjButtonChallenge2::RingListener &listener, const int &index) {
  auto &rings = listener.m_menuObjButtonChallenge2->unknown3b8;
  rings[index].unknown00.time = rings[index].unknown00.duration;
  unknown011(listener.m_menuObjButtonChallenge2, index);
}

// Inferred role: changes the speed of a running ring; original name unknown. Written in the listener, 3 instructions differ.
static inline void unknown009(GfMenuObjButtonChallenge2 *owner, int index, f32 speedFactor) {
  if (owner->unknown3b8[index].unknown00.isBusy()) {
    owner->unknown3b8[index].unknown00.speedFactor = speedFactor;
  }
}

// Inferred role: resumes a paused ring; original name unknown. Written in the listener, 2 instructions differ.
static inline void unknown010(GfMenuObjButtonChallenge2 *owner, int index) { owner->unknown3b8[index].unknown00.pause = false; }

void GfMenuObjButtonChallenge2::RingListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c.unknown00 = 0;
    unknown0c.unknown08 = 0;
    break;
  case 3:
    // The game tests for 0 before testing for 1 (cbz, then cmp #1): `event.unknown08 == 1` alone and a switch with an empty case 0 give 819 instructions.
    if (event.unknown08 != 0) {
      if (unknown0c.unknown00 != 0 && event.unknown08 == 1) {
        unknown010(m_menuObjButtonChallenge2, unknown0c.unknown08);
      }
    }
    break;
  case GfMenuTypes::unknown003_33: {
    // maxSize, minSize, duration, after, size and to are used once (decision 61): written in place, each one breaks the match (820 instructions with other registers or order; `before` as a
    // u32: 822).
    GfMenuObjButtonChallenge2 *owner = m_menuObjButtonChallenge2;
    u16 index = event.unknown08_u16;
    mm::mtl::FixStr<32> name;
    s16 maxSize = owner->unknown3b2;
    s16 minSize = owner->unknown3b0;
    if (unknown0c.unknown00 == 1) {
      int ctrl = GfMenuObjUtil::getCtrlID(acc.unknown10);
      if (ctrl != -1) {
        GfMenuObjUtil::stopCtrl(ctrl);
      }
      m_menuObjButtonChallenge2->setRingScaleV2(index, 1.0f);
      unknown008(*this, index);
      GfMenuObject::releaseTimer(acc.unknown10);
      acc.setDisp(false);
    }
    GfMenuObjButtonChallenge2::unknown002 *challenge = &owner->m_openParam.unknown08[index];
    u8 inputType = challenge->unknown01;
    f32 frames = static_cast<f32>(static_cast<u32>(inputType == 1 ? challenge->unknown10 - challenge->unknown0c : challenge->unknown0e - challenge->unknown0c));
    f32 duration = frames * 0.033333335f;
    u32 number = index + 1;
    {
      name.format("LAY_challenge_hit_v2@%02d", number);
      ui::UIObjectAcc hit(acc.unknown10, name.c_str());
      if (inputType == 1) {
        f32 rate = static_cast<f32>(maxSize - minSize) / frames;
        u32 sweet = challenge->unknown0e - challenge->unknown0c;
        u32 range = challenge->unknown12;
        f32 before = static_cast<f32>(sweet - range);
        u32 after = sweet + range;
        name.format("POL_challenge_hit_b@%02d", number);
        ui::UIShapeRing *hitRing = unknown003(ui::UIObjectAcc(acc.unknown10, name.c_str()).getShape());
        if (hitRing != nullptr) {
          f32 weight = (m_menuObjButtonChallenge2->unknown3b2 - rate * before - m_menuObjButtonChallenge2->unknown3b0) * 0.5f;
          weight -= 2.0f;
          hitRing->setScale((m_menuObjButtonChallenge2->unknown3b0 + weight) / m_menuObjButtonChallenge2->unknown3b0);
          hitRing->setWeightScale(weight);
        }
        name.format("POL_challenge_hit_b_glow@%02d", number);
        ui::UIShapeRing *glowRing = unknown003(ui::UIObjectAcc(acc.unknown10, name.c_str()).getShape());
        if (glowRing != nullptr) {
          glowRing->setScale((m_menuObjButtonChallenge2->unknown3b2 - rate * before + 12.0f) / m_menuObjButtonChallenge2->unknown3b0);
        }
        name.format("POL_challenge_hit_a@%02d", number);
        ui::UIShapeRing *rangeRing = unknown003(ui::UIObjectAcc(acc.unknown10, name.c_str()).getShape());
        if (rangeRing != nullptr) {
          f32 size = rate * after;
          f32 weight = (m_menuObjButtonChallenge2->unknown3b2 - size - m_menuObjButtonChallenge2->unknown3b0) * 0.5f;
          weight -= 2.0f;
          rangeRing->setScale((m_menuObjButtonChallenge2->unknown3b0 + weight) / m_menuObjButtonChallenge2->unknown3b0);
          rangeRing->setWeightScale(weight);
        }
      } else {
        m_menuObjButtonChallenge2->unknown490.unknown08 = challenge->unknown10;
      }
      hit.setDisp(inputType == 1);
    }
    {
      ui::UIObjectAcc parent(acc.getParentHandle());
      name.format("IMG_challenge_hit_eff_v2@%02d", number);
      ui::UIObjectAcc effect(m_menuObjButtonChallenge2->unknown18, name.c_str());
      mm::mtl::FixStr<32> layout;
      layout.format("new_ring%02d_%02d", owner->m_openParam.unknown08.size(), number);
      parent.setLayout(acc.unknown10, layout.c_str());
      parent.setLayout(effect.unknown10, layout.c_str());
      effect.setDisp(false);
    }
    {
      name.format("IMG_challenge_btn_v2@%02d", number);
      ui::UIObjectAcc button(acc.unknown10, name.c_str());
      name.format("LAY_challenge_btn_push_v2@%02d", number);
      ui::UIObjectAcc push(acc.unknown10, name.c_str());
      u8 type = challenge->unknown01;
      bool isMashing = type == 2;
      bool isPush = !isMashing;
      button.setDisp(isPush);
      push.setDisp(isMashing);
      u8 kind = challenge->unknown00;
      if (kind == 5) {
        kind = ml::mtRand() % 4 + 1;
        challenge->unknown00 = kind;
      }
      if (type == 2) {
        name.format("IMG_challenge_btn_push_v2@%02d", number);
        ui::UIObjectAcc pushButton(acc.unknown10, name.c_str());
        pushButton.startAnimationFromIndex(challenge->unknown00 < 6 ? unknown004[challenge->unknown00] + 1 : 1, false);
      } else {
        button.setImageIndex(kind < 6 ? unknown004[kind] : 0);
      }
      name.format("LAY_ring_v2@%02d", number);
      {
        ui::UIObjectAcc ringLayer(acc.unknown10, name.c_str());
        ringLayer.setDisp(isPush);
      }
    }
    f32 to = static_cast<f32>(m_menuObjButtonChallenge2->unknown3b0) / m_menuObjButtonChallenge2->unknown3b2;
    unknown007(m_menuObjButtonChallenge2->unknown3b8[index].unknown00, duration, to);
    GfMenuObjButtonChallenge2::unknown005 &target = m_menuObjButtonChallenge2->unknown3b8[index];
    target.unknown28.ctrl = &target.unknown00;
    ui::UICtrlManager::get()->addUpdater(target.unknown28);
    u16 start = challenge->unknown0c;
    if (start - 4 >= 3) {
      m_menuObjButtonChallenge2->unknown3b8[index].unknown00.pause = true;
      f32 delay = (start - 6) * 0.033333335f;
      if (start - 4 == 3) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown008("cmn_fade_emotion", "fade_in");
        param.unknown00 = delay;
        param.unknown04 = 1;
        GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      } else {
        GfMenuObject::registTimer(acc.unknown10, index, delay, false);
      }
    } else {
      acc.setDisp(true);
    }
    unknown0c.unknown08 = index;
    unknown0c.unknown00 = 1;
    break;
  }
  case 0xb: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown008("cmn_fade_emotion", "fade_in");
    param.unknown00 = 4 * 0.033333335f;
    param.unknown04 = 1;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    unknown0c.unknown04 = 1;
    break;
  }
  case 0x102: {
    f32 speedFactor = event.unknown08_f32;
    if (speedFactor > 1.0f) {
      speedFactor = 1.0f;
    }
    unknown009(m_menuObjButtonChallenge2, unknown0c.unknown08, speedFactor);
    GfMenuObject::setTimerSpeedFactor(acc.unknown10, speedFactor);
    break;
  }
  case 0x103: {
    if (unknown0c.unknown04 == 1) {
      int index = unknown0c.unknown08;
      if (index < m_menuObjButtonChallenge2->m_openParam.unknown08.size()) {
        if (m_menuObjButtonChallenge2->m_openParam.unknown08[index].unknown01 == 1) {
          GfMenuObjUtil::CtrlParam param;
          param.unknown005(2, 4 * 0.033333335f);
          param.unknown14 = 10;
          param.unknown013(acc.unknown10, 2);
          unknown0c.unknown04 = 0;
        } else {
          mm::mtl::FixStr<32> name;
          name.format("IMG_challenge_btn_push_eff@%02d", index + 1);
          {
            ui::UIObjectAcc effect(acc.unknown10, name.c_str());
            effect.startAnimation("loop", false);
            effect.setDisp(true);
          }
          name.format("IMG_challenge_btn_push_arw@%02d", unknown0c.unknown08 + 1);
          ui::UIObjectAcc arrow(acc.unknown10, name.c_str());
          arrow.startAnimation("loop", false);
          arrow.setDisp(true);
        }
        unknown008(*this, unknown0c.unknown08);
        unknown0c.unknown00 = 0;
      }
    }
    break;
  }
  case 0x104: {
    if (unknown0c.unknown04 == 1) {
      int index = unknown0c.unknown08;
      if (index < m_menuObjButtonChallenge2->m_openParam.unknown08.size() && m_menuObjButtonChallenge2->m_openParam.unknown08[index].unknown01 != 1) {
        mm::mtl::FixStr<32> name;
        name.format("LAY_challenge_btn_push_v2@%02d", index + 1);
        ui::UIObjectAcc push(acc.unknown10, name.c_str());
        GfMenuObjUtil::CtrlParam param;
        param.unknown005(2, 4 * 0.033333335f);
        param.unknown14 = 10;
        param.unknown013(acc.unknown10, 2);
        name.format("IMG_challenge_btn_push_eff@%02d", unknown0c.unknown08 + 1);
        {
          ui::UIObjectAcc effect(acc.unknown10, name.c_str());
          effect.stopAnimation();
          effect.setDisp(false);
        }
        name.format("IMG_challenge_btn_push_arw@%02d", unknown0c.unknown08 + 1);
        {
          ui::UIObjectAcc arrow(acc.unknown10, name.c_str());
          arrow.startAnimation("pause", false);
          arrow.setDisp(false);
        }
        unknown0c.unknown04 = 0;
      }
    }
    break;
  }
  case 0x105: {
    u16 index = event.unknown08_u16;
    mm::mtl::FixStr<32> name;
    int ctrl = GfMenuObjUtil::getCtrlID(acc.unknown10);
    if (ctrl != -1) {
      GfMenuObjUtil::stopCtrl(ctrl);
    }
    m_menuObjButtonChallenge2->setRingScaleV2(index, 1.0f);
    unknown008(*this, index);
    GfMenuObject::releaseTimer(acc.unknown10);
    name.format("IMG_challenge_btn_push_eff@%02d", index + 1);
    {
      ui::UIObjectAcc effect(acc.unknown10, name.c_str());
      effect.stopAnimation();
      effect.setDisp(false);
    }
    name.format("IMG_challenge_btn_push_arw@%02d", index + 1);
    {
      ui::UIObjectAcc arrow(acc.unknown10, name.c_str());
      arrow.startAnimation("pause", false);
      arrow.setDisp(false);
    }
    acc.setDisp(false);
    unknown0c.unknown00 = 0;
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred role: the challenge button of a pad input, 0 for another input; original name unknown.
static u8 unknown101(u32 input) {
  switch (input) {
  case 9:
    return 1;
  case 10:
    return 2;
  case 11:
    return 3;
  case 12:
    return 4;
  }
  return 0;
}

void GfMenuObjButtonChallenge2::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    acc.setDisp(false);
    unknown0c = 0;
    return;
  case 8: {
    u8 button = unknown101(event.unknown0c);
    if (!unknown100(m_menuObjButtonChallenge2->m_openParam)) {
      m_menuObjButtonChallenge2->pushChallengeButton(button);
    } else {
      m_menuObjButtonChallenge2->pushChallengeButtonV2(button);
    }
    return;
  }
  case GfMenuTypes::unknown003_33: {
    OpenParam *param = static_cast<OpenParam *>(event.unknown08_ptr);
    m_menuObjButtonChallenge2->unknown90 = event.unknown10;
    m_menuObjButtonChallenge2->unknown94 = 0;
    m_menuObjButtonChallenge2->stopSeqCtrl();
    m_menuObjButtonChallenge2->unknown35a = 0;
    m_menuObjButtonChallenge2->unknown35e = 0;
    m_menuObjButtonChallenge2->unknown98 = 0;
    acc.setDispChild(false, "LAY_result");
    m_menuObjButtonChallenge2->m_openParam = *param;
    {
      ui::EventData data(0x105);
      // Zeroed again after the constructor, from the last one: without these three lines the stores of the game are in another order.
      data.unknown14 = 0;
      data.unknown10 = 0;
      data.unknown0c = 0;
      mm::mtl::FixStr<32> name;
      for (u32 i = 0; i < 3; i++) {
        data.unknown08 = i;
        name.format("LAY_challenge_v2@%02d", i + 1);
        GfMenuObject::sendEvent(acc.searchChild(name.c_str()), data, 0.0f);
      }
    }
    acc.setDispChild(false, "LAY_challenge_v2@04");
    if (!unknown100(*param)) {
      m_menuObjButtonChallenge2->unknown348.clear();
      m_menuObjButtonChallenge2->setup(*param, 0, true);
      m_menuObjButtonChallenge2->unknown0a0.unknown005();
      m_menuObjButtonChallenge2->unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqStart);
    } else {
      m_menuObjButtonChallenge2->setupV2(*param);
      m_menuObjButtonChallenge2->unknown0a0.unknown005();
      m_menuObjButtonChallenge2->unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqRunningV2);
      GfMenuObject::enableInput(acc.unknown10);
      acc.setDisp(true);
    }
    delete param;
    unknown0c = 1;
    return;
  }
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      m_menuObjButtonChallenge2->stopSeqCtrl();
      GfMenuObject::disableInput(acc.unknown10);
      m_menuObjButtonChallenge2->unknown0a0.unknown005();
      m_menuObjButtonChallenge2->unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqClose);
      m_menuObjButtonChallenge2->unknown0a0.unknown002(&GfMenuObjButtonChallenge2::seqEnd);
      unknown0c = 0;
    }
    return;
  case 0x101:
    if (!unknown100(m_menuObjButtonChallenge2->m_openParam)) {
      m_menuObjButtonChallenge2->m_openParam.m_optionParam.unknown00 = false;
    } else {
      m_menuObjButtonChallenge2->unknown4a0 = true;
    }
    return;
  case 0x102:
    m_menuObjButtonChallenge2->unknown9c = event.unknown08_f32;
    if (m_menuObjButtonChallenge2->unknown9c > 1.0f) {
      m_menuObjButtonChallenge2->unknown9c = 1.0f;
    }
    if (!unknown100(m_menuObjButtonChallenge2->m_openParam)) {
      if (m_menuObjButtonChallenge2->unknown358) {
        for (u32 i = 0; i < m_menuObjButtonChallenge2->unknown330.size(); i++) {
          GfMenuObjUtil::setCtrlSpeedFactor(m_menuObjButtonChallenge2->unknown330[i], m_menuObjButtonChallenge2->unknown9c);
        }
      }
    } else {
      mm::mtl::FixStr<32> name;
      for (u32 i = 0; i < m_menuObjButtonChallenge2->m_openParam.unknown08.size(); i++) {
        name.format("LAY_challenge_v2@%02d", i + 1);
        GfMenuObject::sendEvent(acc.searchChild(name.c_str()), event, 0.0f);
      }
    }
    break;
  }
  ui::UIObjectListener::reciveEvent(event, handle);
}

void GfMenuObjButtonChallenge2::pushChallengeButton(u8 button) {
  if (unknown348.empty() || unknown80 >= m_openParam.unknown08.size()) {
    return;
  }
  mm::Rect<s16> rect;
  ui::UIObjectAcc(unknown18, "POL_ring_v2@04").getRect(rect, ui::UIObjectAcc::RECT_SCALED);
  if (rect.width == 0 || rect.height == 0) {
    return;
  }
  int ringSize = static_cast<int>((unknown3b2 * unknown348.front() - unknown3b0) / (unknown3b2 - unknown3b0) * 1000.0f);
  const unknown002 &challenge = m_openParam.unknown08[unknown80];
  u16 point = 0;
  if (unknown358 && challenge.unknown01 == 1) {
    if (challenge.unknown00 == button) {
      if (challenge.unknown06 == 0 || challenge.unknown04 == challenge.unknown06) {
        if (ringSize < challenge.getRingLimit(unknown3b0)) {
          point = challenge.unknown02;
          unknown35e = 1;
        }
      } else if (ringSize < challenge.unknown06) {
        point = challenge.unknown02;
        unknown35e = 1;
      } else if (ringSize < challenge.unknown04) {
        point = challenge.unknown02 >> 1;
        unknown35e = 0;
      }
    }
    if (m_openParam.unknown04 == 0) {
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_1, 1.0f);
      if (point == 0) {
        unknown35a = 2;
        GfMenuObjUtil::playSE(0x32);
        return;
      }
    } else if (point == 0) {
      unknown35a = 2;
      GfMenuObjUtil::playSE(0x32);
      return;
    }
  } else if (unknown88 == 1 && challenge.unknown01 == 2 && challenge.unknown00 == button) {
    unknown84++;
    if (unknown84 == challenge.unknown08) {
      point = challenge.unknown02;
      unknown35e = 1;
      unknown84 = 0;
      unknown88 = 2;
    } else {
      {
        ui::UIObjectAcc pushButton(unknown18, "IMG_challenge_btn_push_v2@04");
        pushButton.startAnimationFromIndex(challenge.unknown00 < 6 ? unknown004[challenge.unknown00] + 1 : 1, false);
      }
      ui::UIObjectAcc effect(unknown18, "IMG_challenge_btn_push_eff@04");
      GfMenuObjUtil::CtrlParam param;
      // Three frames of 0.033333335f: the game holds 0x3dccccce, whereas 0.1f is 0x3dcccccd.
      param.unknown00 = 3 * 0.033333335f;
      param.unknown2c = 1.0f;
      param.unknown08 = 0x40000;
      param.unknown0c = 3;
      GfMenuObjUtil::startCtrl(effect.unknown10, param, nullptr);
    }
    if (m_openParam.unknown04 == 0) {
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_15, 1.0f);
    }
  }
  if (point != 0) {
    GfMenuObjUtil::playSE(0x31);
    ui::UIObjectAcc hit(unknown18, "IMG_challenge_hit_eff_v2@04");
    hit.setDisp(true);
    switch (unknown35e) {
    case 1:
      hit.startAnimation("excellent", false);
      break;
    case 0:
      hit.startAnimation("good", false);
      break;
    }
  }
  unknown35a = point != 0;
  unknown98 += point;
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjButtonChallenge2>(const mm::mtl::Delegate<bool()> *);
