#include "gf/menu/object/gf_menu_obj_field_skill.h"

#include "fw/fw_pad.h"
#include "gf/game/gf_game_voice.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/adapter/gf_menu_field_skill_adapter.h"
#include "gf/menu/adapter/gf_menu_reference_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_fs.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_field_skill_list.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/sound/gf_sound.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/delegate.h" // IWYU pragma: keep
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_list_info.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: skip call id; original name unknown.
constexpr u32 unknown001 = 0x32;

// Inferred role: main call id; original name unknown.
constexpr u32 unknown002 = 0x31;

// Inferred role: skill info call id; original name unknown.
constexpr u32 unknown003 = 0x33;

// Inferred role: skill info close call id; original name unknown.
constexpr u32 unknown004 = 0x34;

// Inferred role: result call id; original name unknown.
constexpr u32 unknown005 = 0x35;

// Inferred role: result close call id; original name unknown.
constexpr u32 unknown006 = 0x36;

// Inferred role: total call id; original name unknown.
constexpr u32 unknown007 = 0x37;

// Inferred role: total close call id; original name unknown.
constexpr u32 unknown008 = 0x38;

// Inferred role: ui event type, enables or disables the input; original name unknown.
constexpr u16 unknown009 = 0x10b;

// Inferred role: animation names of the treasure base (in, in with a skill, repeat, out), one row per BaseListener::unknown0c; original name unknown.
static const char *const unknown010[5][4] = {
    {"treasure_in", "treasure_in_skill", "treasure_repeat", "treasure_out"},
    {"non_one_in", nullptr, nullptr, "non_one_out"},
    {"non_two_in", nullptr, nullptr, "non_two_out"},
    {"obj_one_in", "obj_one_in_skill", "obj_one_repeat", "obj_one_out"},
    {"obj_two_in", "obj_two_in_skill", "obj_two_repeat", "obj_two_out"},
};

GfMenuObjFieldSkill::~GfMenuObjFieldSkill() {
  unknown50 = nullptr;
  unknown38[0] = nullptr;
  unknown38[1] = nullptr;
  unknown28[0] = nullptr;
  unknown28[1] = nullptr;
  mm::mtl::safeRelease(m_menuFieldSkillList);
}

void GfMenuObjFieldSkill::initialize() {
  ui::UIObjectAcc acc(unknown18);
  {
    ui::UIObjectAcc main(acc.unknown10, "LAY_main");
    attachExternalCall(unknown002, main.unknown10);
    attachExternalCall(unknown003, main.unknown10);
    attachExternalCall(unknown004, main.unknown10);
    attachExternalCall(unknown005, main.unknown10);
    attachExternalCall(unknown006, main.unknown10);
// __LINE__ must be 125 as in the original file: it is the line argument of operator new.
#line 125
    MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
    unknown172(main, listener);
  }
  {
    ui::UIObjectAcc request(acc.unknown10, "LAY_request");
    mm::mtl::FixStr<32> name;
    attachExternalCall(unknown007, request.unknown10);
// __LINE__ must be 138 as in the original file: it is the line argument of operator new.
#line 138
    TotalListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) TotalListener(this);
    unknown172(request, listener);
    {
      ui::UIListInfoBase::SetupParam param;
      m_menuFieldSkillList = GfMenuFieldSkillList::create();
      param.unknown08 = 2;
      m_menuFieldSkillList->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
    }
    for (u32 i = 0; i < 2; i++) {
      name.format("TXT_request_skill_name@%02d", i + 1);
      GfMenuFieldSkillAdapter *skillAdapter = GfMenuFieldSkillAdapter::createFromList(request.searchChild(name.c_str()), 0, m_menuFieldSkillList, i);
      if (skillAdapter != nullptr) {
        name.format("LAY_request_skill@%02d", i + 1);
        skillAdapter->unknown24 = request.searchChild(name.c_str());
      }
      name.format("TXT_request_skill_lv_num@%02d", i + 1);
      GfMenuAdapter *levelAdapter = GfMenuReferenceAdapter::create(request.searchChild(name.c_str()), unknown28[i], true);
      if (levelAdapter != nullptr) {
        levelAdapter->setNumberInterpolateMode(0.15f);
      }
      name.format("IMG_requestskill_gauge@%02d", i + 1);
      ui::UIObjectAcc gauge(request.unknown10, name.c_str());
      if (gauge.isValid()) {
        GfMenuAdapter *gaugeAdapter = GfMenuReferenceAdapter::create(gauge.unknown10, unknown38[i], true);
        if (gaugeAdapter != nullptr) {
          gaugeAdapter->setNumberInterpolateMode(0.15f);
        }
        gauge.setExtType(1);
        addNumberEventCondition(request.unknown10, name.c_str(), 1, i, 1.0f);
      }
    }
  }
  {
    ui::UIObjectAcc blade(acc.unknown10, "LAY_blade");
    GfMenuCharDataAdapter::createFromReferenceBlade(blade.searchChild("IMG_blade_shadow"), 0x36, 5, false);
    GfMenuCharDataAdapter::createFromReferenceBlade(blade.searchChild("IMG_blade"), 0x36, 5, false);
// __LINE__ must be 203 as in the original file: it is the line argument of operator new.
#line 203
    BladeListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeListener(this);
    unknown172(blade, listener);
  }
  {
    ui::UIObjectAcc base(acc.unknown10, "LAY_base");
// __LINE__ must be 213 as in the original file: it is the line argument of operator new.
#line 213
    BaseListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BaseListener(this);
    unknown172(base, listener);
  }
  {
    ui::UIObjectAcc info(acc.unknown10, "LAY_blade_info");
    GfMenuCharDataAdapter::createFromReferenceBlade(info.searchChild("TXT_blade_info_name"), 2, 5, false);
    GfMenuFieldSkillAdapter::createFromReference(info.searchChild("TXT_blade_info_skill_name"), 0, unknown50);
    GfMenuFieldSkillAdapter::createFromReference(info.searchChild("TXT_blade_info_skill_lv_num"), 1, unknown50);
// __LINE__ must be 232 as in the original file: it is the line argument of operator new.
#line 232
    SkillInfoListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SkillInfoListener(this);
    unknown172(info, listener);
  }
  {
    ui::UIObjectAcc result(acc.unknown10, "LAY_result");
    GfMenuObjUtil::createDockPlugin(acc.searchChild("TXT_result_success_text"), acc.searchChild("TXT_result_success_name"), 1, mm::Pnt<s16>(8, 0), 0);
    GfMenuObjUtil::createDockPlugin(acc.searchChild("TXT_result_success_eff_text"), acc.searchChild("TXT_result_success_eff_name"), 1, mm::Pnt<s16>(8, 0), 0);
// __LINE__ must be 250 as in the original file: it is the line argument of operator new.
#line 250
    ResultListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ResultListener(this);
    unknown172(result, listener);
  }
  {
    ui::UIObjectAcc input(acc.unknown10, "LAY_input");
    attachExternalCall(unknown001, input.unknown10);
// __LINE__ must be 262 as in the original file: it is the line argument of operator new.
#line 262
    InputListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) InputListener(this);
    unknown172(input, listener);
  }
  GfMenuObject::initialize();
}

void GfMenuObjFieldSkill::finalize() { GfMenuObject::finalize(); }

void GfMenuObjFieldSkill::update() {
  if (m_GAME_VOICE_HANDLE != nullptr && GfGameVoice::getResult(m_GAME_VOICE_HANDLE) > CV_RESULT_UNKNOWN_2) {
    m_GAME_VOICE_HANDLE = nullptr;
  }
  unknown70.unknown003();
  GfMenuObject::update();
}

bool GfMenuObjFieldSkill::seqWaitVoice() {
  if (m_GAME_VOICE_HANDLE != nullptr) {
    return false;
  }
  ui::UIObjectAcc acc(unknown18, "LAY_main");
  GfMenuObject::termCallContext(acc.unknown10);
  return true;
}

void GfMenuObjFieldSkill::applyImageParam(u32 handle) {
  ui::UIObjectAcc acc(handle);
  if (acc.isValid()) {
    ui::UIObjectAcc blade(acc.unknown10, "IMG_blade");
    ui::UIObjectAcc shadow(acc.unknown10, "IMG_blade_shadow");
    u32 id = GfMenuReference::getReferenceBladeID(5);
    acc.setLayout(blade.unknown10, "character");
    acc.setLayout(shadow.unknown10, "character");
    GfMenuObjUtil::ImageParam param;
    if (GfMenuObjUtil::getImageParam(1, id, param, 1)) {
      mm::Vec2 scale;
      blade.getScale(scale);
      scale.x = param.unknown04 * scale.x;
      scale.y = param.unknown04 * scale.y;
      blade.setScale(scale);
      GfMenuObjUtil::addPos(blade.unknown10, param.unknown00, param.unknown02);
      shadow.getScale(scale);
      scale.x = param.unknown04 * scale.x;
      scale.y = param.unknown04 * scale.y;
      shadow.setScale(scale);
      GfMenuObjUtil::addPos(shadow.unknown10, param.unknown00 + 10, param.unknown02 + 10);
    }
  }
}

void GfMenuObjFieldSkill::close(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown002));
    if (acc.isValid() && !acc.isTerm()) {
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_34;
      GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
      GfMenuObject::startCallContext(context, unknown002, acc.unknown10);
    }
  }
}

GfMenuObjFieldSkill::GfMenuObjFieldSkill(u32 handle) : GfMenuObject(handle), m_menuFieldSkillList(nullptr), unknown5c(false), unknown5d(false), unknown70(this) {
  for (u32 i = 0; i < 2; i++) {
    unknown28[i] = unknown160();
  }
  for (u32 i = 0; i < 2; i++) {
    unknown38[i] = unknown160();
  }
  unknown50 = unknown291();
}

void GfMenuObjFieldSkill::attachSkip(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    unknown152(context, unknown001);
  }
}

void GfMenuObjFieldSkill::setSkipInput(GfMenuCallContext *context, bool skip) {
  if (GfMenuObjUtil::checkCCNext(context, unknown001)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown001));
    if (acc.isValid() && !acc.isTerm()) {
      ui::EventData event;
      event.unknown00 = 0x10b;
      event.unknown08 = skip;
      GfMenuObject::sendEvent(acc.unknown10, event, 0.0f);
    }
  }
}

void GfMenuObjFieldSkill::openSkillInfo(GfMenuCallContext *context, u8, const OpenSkillInfoParam &param) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown003));
    if (acc.isValid() && !acc.isTerm()) {
      ui::UIObjectAcc info(acc.searchChild("LAY_blade_info"));
      if (info.isValid()) {
        ui::EventData event;
        event.unknown00 = GfMenuTypes::unknown003_33;
        event.unknown08_u16 = param.unknown00;
        event.unknown0a = param.unknown02;
        event.unknown0c = param.unknown0c;
        GfMenuObject::sendEvent(info.unknown10, event, 0.0f);
        GfMenuObject::startCallContext(context, unknown003, info.unknown10);
      }
    }
  }
}

void GfMenuObjFieldSkill::closeSkillInfo(GfMenuCallContext *context, u8) {
  if (GfMenuObjUtil::checkCCNext(context, unknown003)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown004));
    if (acc.isValid() && !acc.isTerm()) {
      ui::UIObjectAcc info(acc.searchChild("LAY_blade_info"));
      if (info.isValid()) {
        ui::EventData event;
        event.unknown00 = GfMenuTypes::unknown003_34;
        ui::UIManager::get()->requestObjectEvent(info.unknown10, event, 0.0f);
      }
      GfMenuObject::nextCallContext(context, unknown004);
    }
  }
}

void GfMenuObjFieldSkill::openResult(GfMenuCallContext *context, const OpenResultParam &param) {
  if (GfMenuObjUtil::checkCCStart(context)) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown005));
    if (acc.isValid() && !acc.isTerm()) {
      ui::UIObjectAcc result(acc.searchChild("LAY_result"));
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_33;
      event.unknown0c = 0;
      event.unknown08 = param.unknown00;
      if (event.unknown08 == 0 && param.unknown08 != nullptr && param.unknown10 != 0) {
        ui::UIStr text(param.unknown08, param.unknown10);
        event.unknown0c = GfMenuObject::registString(text);
      }
      event.unknown10 = param.unknown14;
      GfMenuObject::sendEvent(result.unknown10, event, 0.0f);
      GfMenuObject::startCallContext(context, unknown005, result.unknown10);
    }
  }
}

void GfMenuObjFieldSkill::closeResult(GfMenuCallContext *context) {
  if (GfMenuObjUtil::checkCCNext(context, unknown005)) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_34;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
    GfMenuObject::nextCallContext(context, unknown006);
  }
}

void GfMenuObjFieldSkill::openTotalInfo(GfMenuCallContext *context, const OpenTotalParam &param) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown007));
  if (!acc.isValid() || acc.isTerm() || context == nullptr || context->isActive()) {
    return;
  }
  // Never used: the game constructs and destroys it (0x7100469e3c, 0x7100469f0c).
  ui::UIStr text;
  ui::EventData event;
  event.unknown00 = 0x100;
  if (param.unknown00 != nullptr && param.unknown08 != 0) {
    ui::UIStr message(param.unknown00, param.unknown08);
    event.unknown08_u16 = GfMenuObject::registString(message);
  } else {
    event.unknown08_u16 = 0xffff;
  }
  event.unknown16 = param.unknown20;
  // The id and level of each skill fill the u16 event words after the message. Indexed from event.unknown0a, as TotalListener::reciveEvent reads them, this is 80 instructions against 80
  // with 14 differing lines: the game bases the loop on event.unknown08 (0x7100469ea4).
  u32 count = 0;
  for (auto &skill : param.unknown10) {
    if (skill.unknown00 != 0) {
      u16 *words = &event.unknown08_u16;
      words[count * 2 + 1] = skill.unknown00;
      words[count * 2 + 2] = skill.unknown02;
      count++;
    }
  }
  ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  GfMenuObject::startCallContext(context, unknown007, acc.unknown10);
}

void GfMenuObjFieldSkill::closeTotalInfo(GfMenuCallContext *context) {
  if (context != nullptr && context->unknown10 == unknown007) {
    ui::EventData event;
    event.unknown00 = 0x101;
    ui::UIManager::get()->requestObjectEvent(context->unknown14, event, 0.0f);
    GfMenuObject::nextCallContext(context, unknown008);
  }
}

void GfMenuObjFieldSkill::addTotalSkillLevel(u8 skill, u8 level) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown007));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = 0x102;
    event.unknown0c = 0;
    event.unknown08_u16 = skill;
    event.unknown0a = level;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjFieldSkill::setCurrentTotalSkill(u8 skill) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown007));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = 0x103;
    event.unknown08_u16 = skill;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjFieldSkill::undoTotalSkillLevel(u8 skill) {
  ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(unknown007));
  if (acc.isValid() && !acc.isTerm()) {
    ui::EventData event;
    event.unknown00 = 0x10c;
    event.unknown08_u16 = skill;
    ui::UIManager::get()->requestObjectEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjFieldSkill::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 8:
    if (event.unknown0c == 1) {
      GfMenuObject::addResultCallContext(acc.unknown10, 2, 0);
      GfMenuObject::disableInput(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(acc.unknown10);
    sendCloseEvent(acc.searchChild("LAY_blade"), 0, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_base"), 0, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_request"), 0, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_blade_info"), 0, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_blade_result"), 0, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_input"), 0, 0.0f);
    m_menuObjFieldSkill->unknown60 = acc.unknown10;
    break;
  case 0x10b:
    if (event.unknown08 == 1) {
      GfMenuObject::enableInput(acc.unknown10);
    } else {
      GfMenuObject::disableInput(acc.unknown10);
    }
    break;
  case 0x10d:
    m_menuObjFieldSkill->unknown70.unknown005();
    m_menuObjFieldSkill->unknown70.unknown002(&GfMenuObjFieldSkill::seqWaitVoice);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjFieldSkill::BladeListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    break;
  case 3:
    if (event.unknown08 == 1) {
      acc.setDisp(true);
      applyImageParam(acc.unknown10);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    } else if (event.unknown08 == 2) {
      ui::UIObjectAcc blade(acc.unknown10, "IMG_blade");
      ui::UIObjectAcc shadow(acc.unknown10, "IMG_blade_shadow");
      blade.setImageIndex(0);
      shadow.setImageIndex(0);
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    if (unknown0c == 0) {
      applyImageParam(acc.unknown10);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 1;
    } else {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_r");
      param.unknown04 = 1;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    }
    break;
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown14 = 10;
      param.unknown04 = 2;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 0;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjFieldSkill::BaseListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  ui::UIObjectAcc shadow(acc.searchSibiling("LAY_shadow"));
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    unknown10 = 0;
    break;
  case 0xc:
    if (m_menuObjFieldSkill->unknown60 != 0) {
      ui::EventData sendData;
      sendData.unknown00 = 0x10d;
      GfMenuObject::sendEvent(m_menuObjFieldSkill->unknown60, sendData, 0.0f);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    ui::UIObjectAcc base(acc.unknown10, "IMG_base");
    ui::UIObjectAcc image(shadow.unknown10, "IMG_shadow");
    int type = event.unknown08;
    acc.setDisp(true);
    image.setDisp(true);
    int kind = 0;
    if (m_menuObjFieldSkill->unknown5c) {
      if (m_menuObjFieldSkill->unknown5d) {
        image.setDisp(false);
        kind = m_menuObjFieldSkill->m_menuFieldSkillList->getSize() == 1 ? 1 : 2;
      } else {
        kind = m_menuObjFieldSkill->m_menuFieldSkillList->getSize() == 1 ? 3 : 4;
      }
    }
    unknown0c = kind;
    if (type == 0) {
      if (m_menuObjFieldSkill->unknown5c) {
        GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_request"), 0, 0.0f);
      }
      base.startAnimation(unknown010[unknown0c][0], false);
      image.startAnimation(unknown010[unknown0c][0], false);
    } else if (type == 1) {
      if (unknown10 == 0) {
        if (unknown010[unknown0c][1] != nullptr) {
          base.startAnimation(unknown010[unknown0c][1], false);
          image.startAnimation(unknown010[unknown0c][1], false);
        }
        unknown10 = 1;
      } else if (unknown010[unknown0c][2] != nullptr) {
        base.startAnimation(unknown010[unknown0c][2], false);
        image.startAnimation(unknown010[unknown0c][2], false);
      }
    }
    GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
    break;
  }
  case GfMenuTypes::unknown003_34: {
    ui::UIObjectAcc base(acc.unknown10, "IMG_base");
    ui::UIObjectAcc image(shadow.unknown10, "IMG_shadow");
    base.startAnimation(unknown010[unknown0c][3], false);
    image.startAnimation(unknown010[unknown0c][3], false);
    GfMenuObject::hookAnimationEvent(acc.unknown10, base.unknown10);
    break;
  }
  case 0x10a: {
    ui::UIObjectAcc base(acc.unknown10, "IMG_base");
    if (unknown0c == 3) {
      base.startAnimation("obj_one_special", false);
    } else if (unknown0c == 4) {
      base.startAnimation("obj_two_special", false);
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// The five fade control blocks stay written out, as in the other listeners of this class: one helper taking the animation, the type, the length and the child gives 345 instructions against the
// game's 344 (checked at 0x7100467f68).
void GfMenuObjFieldSkill::SkillInfoListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    unknown10_u64 = 0;
    break;
  case 3:
    if (event.unknown08 == 3) {
      acc.setDisp(true);
      m_menuObjFieldSkill->unknown50->m_menuFieldSkill = m_menuObjFieldSkill->unknown58;
      {
        MenuFieldSkill fieldSkill;
        m_menuObjFieldSkill->unknown50->getFs(fieldSkill);
        m_menuObjFieldSkill->m_GAME_VOICE_HANDLE = SCOM_FIELD_VOICE::createFieldSkillStart(unknown14, fieldSkill.unknown00);
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown04 = 2;
      param.unknown14 = 8;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      GfMenuObject::addResultCallContext(acc.unknown10, 1, 0);
      GfMenuReference::setReferenceBladeID(5, unknown14);
      m_menuObjFieldSkill->unknown60 = acc.unknown10;
      GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_base"), 1, 0.0f);
      GfMenuObjUtil::playSE(0x10);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    u64 params = event.unknown08_u64;
    unknown14 = params >> 32;
    m_menuObjFieldSkill->unknown58 = MenuFieldSkill(params, params >> 16);
    GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_blade"), 0, 0.0f);
    if (unknown0c == 0) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown04 = 1;
      param.unknown14 = 8;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_blade_info_name");
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      acc.setDispChild(false, "LAY_blade_info_skill");
      m_menuObjFieldSkill->unknown60 = acc.unknown10;
      GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_base"), 0, 0.0f);
      unknown0c = 1;
      unknown10 = 1;
      GfMenuReference::setReferenceBladeID(5, unknown14);
    } else {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_r");
      param.unknown04 = 3;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    }
    acc.setDisp(true);
    break;
  }
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_l");
      param.unknown04 = 2;
      param.unknown14 = 10;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      GfMenuObject::sendCloseEvent(acc.searchSibiling("LAY_blade"), 0, 0.0f);
      unknown0c = 0;
    }
    break;
  case 0x10d:
    if (unknown10 != 1) {
      GfMenuObject::termCallContext(acc.unknown10);
      break;
    }
    acc.setDispChild(true, "LAY_blade_info_skill");
    m_menuObjFieldSkill->unknown50->m_menuFieldSkill = m_menuObjFieldSkill->unknown58;
    {
      MenuFieldSkill fieldSkill;
      m_menuObjFieldSkill->unknown50->getFs(fieldSkill);
      m_menuObjFieldSkill->m_GAME_VOICE_HANDLE = SCOM_FIELD_VOICE::createFieldSkillStart(unknown14, fieldSkill.unknown00);
    }
    {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_l");
      param.unknown04 = 2;
      param.unknown14 = 8;
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_blade_info_skill");
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
    }
    m_menuObjFieldSkill->unknown60 = acc.unknown10;
    GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_base"), 1, 0.0f);
    GfMenuObject::addResultCallContext(acc.unknown10, 1, 0);
    unknown10 = 0;
    GfMenuObjUtil::playSE(0x10);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjFieldSkill::InputListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    GfMenuObject::disableInput(acc.unknown10);
    break;
  case 8:
    if (event.unknown0c == 1) {
      GfMenuObject::addResultCallContext(acc.unknown10, 2, 0);
      GfMenuObject::disableInput(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObject::disableInput(acc.unknown10);
    GfMenuObject::termCallContext(acc.unknown10);
    break;
  case unknown009:
    if (event.unknown08 == 1) {
      GfMenuObject::enableInput(acc.unknown10);
    } else {
      GfMenuObject::disableInput(acc.unknown10);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjFieldSkill::ResultListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    unknown10 = 0;
    break;
  case 3:
    if (event.unknown08 == 2) {
      acc.setDisp(true);
      GfMenuObject::termCallContext(acc.unknown10);
    }
    break;
  case GfMenuTypes::unknown003_33: {
    if (unknown0c != 0) {
      break;
    }
    u32 type = event.unknown08;
    acc.setDisp(true);
    if (type == 0) {
      u16 text = event.unknown0c_u16;
      if (text != 0) {
        ui::UIObjectAcc name(acc.unknown10, "TXT_result_success_name");
        ui::UIObjectAcc effName(acc.unknown10, "TXT_result_success_eff_name");
        name.setText(GfMenuObject::getString(text));
        effName.setText(GfMenuObject::getString(text));
        GfMenuObject::releaseString(text);
      }
      acc.setDispChild(true, "LAY_result_success");
      acc.setDispChild(true, "LAY_result_success_eff");
      acc.setDispChild(false, "LAY_result_failed");
      // Ruling 3: the first control parameter's slot is reused; as a second named local outside a block the frame is 336 bytes against the game's 224 (0x7100468c10).
      {
        GfMenuObjUtil::CtrlParam param;
        param.unknown006("cmn_fade_motion_zoom", "fade_out", 10);
        GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_success_eff");
      }
      GfMenuObjUtil::CtrlParam param;
      param.unknown006("cmn_fade_emotion", "fade_in_select", 8);
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_success");
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      ui::EventData baseEvent;
      baseEvent.unknown00 = 0x10a;
      m_menuObjFieldSkill->unknown60 = acc.unknown10;
      GfMenuObject::sendEvent(acc.searchSibiling("LAY_base"), baseEvent, 0.0f);
      if (event.unknown10 != 0) {
        SCOM_FIELD_VOICE::createFieldSkillClear(event.unknown10);
      }
      GfMenuObjUtil::playJingle(0x13);
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_3, 1.0f);
    } else {
      acc.setDispChild(false, "LAY_result_success");
      acc.setDispChild(false, "LAY_result_success_eff");
      acc.setDispChild(true, "LAY_result_failed");
      GfMenuObjUtil::CtrlParam param;
      param.unknown007("fade_in_r", 8);
      int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_failed");
      GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      if (event.unknown10 != 0) {
        SCOM_FIELD_VOICE::createFieldSkillMiss(event.unknown10);
      }
      GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_8, 1.0f);
    }
    unknown0c = 1;
    unknown10 = type;
    acc.setDisp(true);
    break;
  }
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      if (unknown10 != 0) {
        GfMenuObjUtil::CtrlParam param;
        param.unknown007("fade_out_l", 10);
        param.unknown04 = 2;
        int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_failed");
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      } else {
        GfMenuObjUtil::CtrlParam param;
        param.unknown006("cmn_fade_emotion", "fade_out", 10);
        param.unknown04 = 2;
        int ctrl = GfMenuObjUtil::startCtrl(acc.unknown10, param, "LAY_result_success");
        GfMenuObject::hookCtrlEvent(acc.unknown10, ctrl);
      }
      unknown0c = 0;
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjFieldSkill::TotalListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    unknown0c = 0;
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::addResultCallContext(acc.unknown10, 1, 0);
    } else if (event.unknown08 == 2) {
      m_menuObjFieldSkill->unknown5c = false;
    }
    break;
  case GfMenuTypes::unknown003_33:
    if (unknown0c == 0) {
      acc.setDisp(true);
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_in_r");
      param.unknown14 = 8;
      param.unknown04 = 1;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 1;
    }
    break;
  case GfMenuTypes::unknown003_34:
    if (unknown0c == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown004("fade_out_r");
      param.unknown14 = 10;
      param.unknown04 = 2;
      GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
      unknown0c = 0;
    }
    break;
  case 0xd:
    if (event.unknown0c == 1) {
      int number = event.unknown10 + 1;
      int highlight = event.unknown08;
      mm::mtl::FixStr<32> name;
      name.format("IMG_requestskill_clear@%02d", number);
      ui::UIObjectAcc clear(acc.unknown10, name.c_str());
      name.format("TXT_request_skill_name@%02d", number);
      ui::UIObjectAcc skillName(acc.unknown10, name.c_str());
      name.format("TXT_request_skill_lv_num@%02d", number);
      ui::UIObjectAcc skillLevel(acc.unknown10, name.c_str());
      if (highlight == 1) {
        GfMenuObjUtil::setColMulandAdd(skillName.unknown10, "txt_highlight");
        skillName.setBorderWeight(1.0f);
        skillLevel.setBorderWeight(1.0f);
        clear.startAnimation("start", false);
        clear.setDisp(true);
      } else {
        skillName.loadDefColor();
        skillName.setBorderWeight(-0.5f);
        skillLevel.setBorderWeight(-0.5f);
        clear.stopAnimation();
        clear.setDisp(false);
      }
    }
    break;
  case 0x100: {
    u16 text = event.unknown08_u16;
    u16 type = event.unknown16;
    {
      ui::UIObjectAcc gimmick(acc.unknown10, "TXT_requset_gmkname");
      gimmick.setDisp(text != 0xffff);
      if (text != 0xffff) {
        GfMenuObject::setText(gimmick.unknown10, text);
      }
    }
    m_menuObjFieldSkill->m_menuFieldSkillList->clear();
    const u16 *skills = &event.unknown0a;
    for (int i = 0; i < 2; i++) {
      u16 skill = skills[i * 2];
      u16 level = skills[i * 2 + 1];
      if (skill == 0) {
        m_menuObjFieldSkill->unknown28[i]->unknown162(0);
        m_menuObjFieldSkill->unknown38[i]->unknown162(0);
      } else {
        MenuFieldSkill fieldSkill;
        fieldSkill.unknown00 = skill;
        fieldSkill.unknown02 = level;
        m_menuObjFieldSkill->m_menuFieldSkillList->addFieldSkill(fieldSkill);
        m_menuObjFieldSkill->unknown28[i]->unknown162(level);
        m_menuObjFieldSkill->unknown28[i]->unknown166(level);
        m_menuObjFieldSkill->unknown38[i]->unknown162(0);
        m_menuObjFieldSkill->unknown38[i]->unknown166(100);
      }
    }
    if (type == 1) {
      m_menuObjFieldSkill->unknown60 = acc.unknown10;
      GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_base"), 0, 0.0f);
      GfMenuObject::sendOpenEvent(acc.unknown10, 0, 0.0f);
    } else {
      GfMenuObject::addResultCallContext(acc.unknown10, 1, 0);
    }
    m_menuObjFieldSkill->unknown5d = type == 1;
    m_menuObjFieldSkill->unknown5c = true;
    break;
  }
  case 0x101:
    GfMenuObject::termCallContext(acc.unknown10);
    break;
  case 0x102: {
    u32 param = event.unknown08;
    u16 skill = param;
    u16 level = param >> 16;
    u16 used = m_menuObjFieldSkill->unknown28[skill]->unknown14 - m_menuObjFieldSkill->unknown28[skill]->unknown0c;
    m_menuObjFieldSkill->unknown28[skill]->unknown162(m_menuObjFieldSkill->unknown28[skill]->unknown14 - (level + used));
    if (m_menuObjFieldSkill->unknown28[skill]->unknown0c < 0) {
      m_menuObjFieldSkill->unknown28[skill]->unknown0c = 0;
    }
    m_menuObjFieldSkill->unknown38[skill]->unknown0c = (int)((1.0f - (float)m_menuObjFieldSkill->unknown28[skill]->unknown0c / (float)m_menuObjFieldSkill->unknown28[skill]->unknown14) * 100.0f);
    GfMenuObjUtil::playVibration(fw::VIBRATION_ID_UNKNOWN_2, 1.0f);
    break;
  }
  case 0x103:
    break;
  case 0x10c: {
    u16 skill = event.unknown08_u16;
    if (skill == 1 || skill == 2) {
      m_menuObjFieldSkill->unknown28[skill - 1]->unknown162(m_menuObjFieldSkill->unknown28[skill - 1]->unknown14);
      m_menuObjFieldSkill->unknown38[skill - 1]->unknown162(0);
    }
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjFieldSkill>(const mm::mtl::Delegate<bool()> *);
