#include "gf/menu/object/gf_menu_obj_popup.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver_arts.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_quest.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/kizunaring/gf_kizunaring_manager.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_item_util.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "gf/util/gf_item_util.h"
#include "mm_math/mm_col3.h"
#include "mm_mtl/queue.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/plugin/ui_object_number_plugin.h"
#include "ui/ui_manager.h"
#include "ui/ui_str.h"

namespace fw {
enum VibrationID : int;
}

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x76;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown002 = 0x101;
// Inferred role: ui event type; original name unknown.
constexpr u16 unknown003 = 0x102;

GfMenuObjPopup::GfMenuObjPopup(u32 handle)
    : GfMenuObject(handle), unknown24(false), unknown28(0), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr), unknown50(nullptr), unknown58(nullptr), unknown60(this) {}

bool GfMenuObjPopup::s_disp;

GfMenuObjPopup::~GfMenuObjPopup() {
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown58);
  GfMenuManyObjects::destroy<PopupInfo>(GfMenuManyObjects::unknown001_7);
}

void GfMenuObjPopup::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 123 as in the original file: it is the line argument of operator new.
#line 123
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  unknown173(main, listener);
  attachExternalCall(unknown001, main);
  {
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MSG_POPUP);
    u8 *countBdat = GfDataBdat::getFP(BDAT_MNU_MSG_POPUP);
    u8 *msBdat = GfDataBdat::getFP(BDAT_MENU_POPUP_MS);
    u32 name = Bdat::getVal(countBdat, "name", 7).valueU16;
    ui::UIObjectAcc text1(acc.searchChild("TXT_text@05_1"));
    text1.setText(ui::UIStr(msBdat, name));
    name = Bdat::getVal(countBdat, "name", 8).valueU16;
    ui::UIObjectAcc text2(acc.searchChild("TXT_text@05_2"));
    text2.setText(ui::UIStr(msBdat, name));
    name = Bdat::getVal(countBdat, "name", 9).valueU16;
    ui::UIObjectAcc text3(acc.searchChild("TXT_text@05_3"));
    text3.setText(ui::UIStr(msBdat, name));
    name = Bdat::getVal(countBdat, "name", 10).valueU16;
    ui::UIObjectAcc text4(acc.searchChild("TXT_text@05_4"));
    text4.setText(ui::UIStr(msBdat, name));
    name = Bdat::getVal(bdat, "name", 4).valueU16;
    msBdat = GfDataBdat::getFP(BDAT_MENU_POPUP_MS);
    ui::UIObjectAcc text9(acc.searchChild("TXT_text@09"));
    text9.setText(ui::UIStr(msBdat, name));
    name = Bdat::getVal(bdat, "name", 3).valueU16;
    msBdat = GfDataBdat::getFP(BDAT_MENU_POPUP_MS);
    ui::UIObjectAcc text11(acc.searchChild("TXT_text@11"));
    text11.setText(ui::UIStr(msBdat, name));
  }
  unknown30 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_1"));
  unknown38 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_2"));
  unknown40 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_3"));
  unknown48 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_4"));
  unknown50 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@09"));
  unknown58 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@11"));
  GfMenuObject::initialize();
  GfMenuManyObjects::unknown002<PopupInfo>(GfMenuManyObjects::unknown001_7, 64);
}

void GfMenuObjPopup::finalize() { GfMenuObject::finalize(); }

void GfMenuObjPopup::update() {
  unknown60.unknown003();
  GfMenuObject::update();
}

void GfMenuObjPopup::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

int GfMenuObjPopup::setFadeIn(u32 handle, u32 type) {
  int ctrl = -1;
  switch (type) {
  case 0:
    ctrl = GfMenuObjUtil::unknown002(handle);
    break;
  case 1: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_l_early");
    param.unknown04 = 1;
    param.unknown11 = true;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
    break;
  }
  case 2: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_r_early");
    param.unknown04 = 1;
    param.unknown11 = true;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
    break;
  }
  }
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjPopup::setFadeOut(u32 handle, u32 type) {
  int ctrl = -1;
  switch (type) {
  case 0:
    ctrl = GfMenuObjUtil::unknown003(handle);
    break;
  case 1: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_out_l_early");
    param.unknown14 = 10;
    param.unknown04 = 2;
    param.unknown11 = true;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
    break;
  }
  case 2: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_out_r_early");
    param.unknown14 = 10;
    param.unknown04 = 2;
    param.unknown11 = true;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
    break;
  }
  }
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjPopup::pausePickup() { GF_MENU_REQUEST_EVENT(unknown001, unknown002); }

void GfMenuObjPopup::continuePickup(u32 type) {
  u32 handle = GfMenuObject::getAttachedObject(unknown001);
  if (ui::UIObjectAcc(handle).isValid()) {
    bool isTerm = ui::UIObjectAcc(handle).isTerm();
    if (!isTerm && !GfGameManager::isEvent(false) && !GfGameManager::isEventWait()) {
      ui::EventData event;
      event.unknown0c = 0;
      event.unknown00 = unknown003;
      event.unknown08 = type;
      ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
    }
  }
}

u32 GfMenuObjPopup::open(const OpenParam &param) {
  if (GfMenuObjUtil::isMenuObjectFull()) {
    return 0;
  }
  u32 handle = GfMenuObject::getAttachedObject(unknown001);
  if (!ui::UIObjectAcc(handle).isValid()) {
    return 0;
  }
  if (ui::UIObjectAcc(handle).isTerm()) {
    return 0;
  }
  mm::mtl::Queue<PopupInfo> *queue = static_cast<mm::mtl::Queue<PopupInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_7]);
  size_t count = queue->size();
  if (count != 0 && param.unknown00 == unknown005_9) {
    for (u32 i = 0; i < count; i++) {
      queue = static_cast<mm::mtl::Queue<PopupInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_7]);
      if (queue != nullptr && !queue->empty()) {
        PopupInfo &queued = (*queue)[i];
        if (queued.m_openParam.unknown00 == unknown005_9 && queued.m_openParam.unknown04 == param.unknown04) {
          return 0;
        }
      }
    }
  }
  PopupInfo info;
  info.unknown08 = handle;
  info.m_openParam = param;
  GfMenuManyObjects::unknown003<PopupInfo>(GfMenuManyObjects::unknown001_7, info, &GfMenuObjPopup::close);
  if (!s_disp && !GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_7]) {
    sendOpen(handle, info);
  }
  return handle;
}

void GfMenuObjPopup::close(u32 handle) {
  ui::UIObjectAcc main(GfMenuObject::getAttachedObject(unknown001));
  if (main.isValid() && !main.isTerm()) {
    ui::UIObjectAcc acc(handle);
    if (acc.isValid() && acc.isDuplicate()) {
      ui::EventData event;
      event.unknown00 = GfMenuTypes::unknown003_34;
      event.unknown08_u16 = ui::UIObjectAcc(handle).getDuplicateIndex();
      ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
    }
  }
}

void GfMenuObjPopup::sendOpen(u32 handle, const PopupInfo &info) {
  ui::EventData event(GfMenuTypes::unknown003_33);
  event.unknown08 = info.m_openParam.unknown00;
  event.unknown0c = info.m_openParam.unknown04;
  event.unknown10 = info.m_openParam.unknown08;
  event.unknown14 = info.m_openParam.unknown0c;
  ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

bool GfMenuObjPopup::seqExecContinue() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_main"));
  mm::mtl::Queue<PopupInfo> *queue = static_cast<mm::mtl::Queue<PopupInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_7]);
  GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_7] = false;
  if (queue != nullptr && !queue->empty()) {
    PopupInfo info = queue->front();
    sendOpen(main.unknown10, info);
  }
  return true;
}

void GfMenuObjPopup::setFlagIcon(ui::UIObjectAcc &acc, u32 flag) {
  if (flag != 0) {
    acc.setDisp(true);
    acc.setAddColor(mm::Col3(0.3f, 0.3f, 0.3f));
    acc.setImageIndex(flag - 1);
  }
}

void GfMenuObjPopup::setFaceIcon(ui::UIObjectAcc &acc, const DataParamAcc &param) {
  acc.setDisp(true);
  int icon = GfMenuObjUtil::getFaceIconID(param);
  if (icon != 0) {
    acc.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
  }
}

void GfMenuObjPopup::removeObject(ui::UIObjectAcc acc) { GfMenuManyObjects::remove<PopupInfo>(GfMenuManyObjects::unknown001_7, acc.unknown10); }

void GfMenuObjPopup::closeAll() { GfMenuManyObjects::closeAll<PopupInfo>(GfMenuManyObjects::unknown001_7, &GfMenuObjPopup::close); }

// Ruling 8: the message which a map or trust rank row names stays written out in its four cases: a file-local helper for the three statements gives 1384 instructions against the game's 1390, and one
// which also writes textId and bdat 1396.
void GfMenuObjPopup::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  u8 *bdat;
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    break;
  case 3: {
    int type = event.unknown08;
    if (type == 0 || m_menuObjPopup->unknown24) {
      break;
    }
    if (type == 1) {
      GfMenuObjUtil::CtrlParam param;
      param.unknown00 = 2.0f;
      param.unknown04 = 3;
      // Decision 62: for a kind outside 1 to 10, target is never written and startCtrl reads it (w0 is not set on the branches at 0x71004b1af8 and 0x71004b2e54 to the call at 0x71004b2e68). Against
      // 1390 instructions, `u32 target = 0;` and `default: target = 0;` give 1391, `u32 target = acc.unknown10;` 1390 with 5 blocks that differ.
      u32 target;
      switch (m_menuObjPopup->unknown28) {
      case unknown005_1:
      case unknown005_2:
      case unknown005_3:
      case unknown005_4:
      case unknown005_5:
        param.unknown08 = 0x20;
        param.unknown20 = 0x10;
        param.unknown0c = 1;
        param.unknown12 = true;
        param.unknown14 = 10;
        target = acc.searchChild("IMG_face");
        break;
      case unknown005_6:
      case unknown005_7:
      case unknown005_8:
        param.unknown08 = 0x20;
        param.unknown0c = 1;
        param.unknown20 = 0x10;
        param.unknown12 = true;
        param.unknown14 = 10;
        target = acc.searchChild("IMG_flag");
        break;
      case unknown005_9:
      case unknown005_10:
        param.unknown08 = 0;
        target = acc.unknown10;
        break;
      }
      int ctrl = GfMenuObjUtil::startCtrl(target, param, nullptr);
      if (ctrl != -1) {
        GfMenuObject::hookCtrlEvent(handle, ctrl);
      }
    } else if (type == 2) {
      acc.setDisp(false);
      mm::mtl::Queue<PopupInfo> *queue = static_cast<mm::mtl::Queue<PopupInfo> *>(GfMenuManyObjects::get()->unknown10[GfMenuManyObjects::unknown001_7]);
      if (!queue->empty()) {
        if (!GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_7] && queue != nullptr) {
          PopupInfo info = queue->front();
          sendOpen(handle, info);
        }
      } else {
        s_disp = false;
      }
    } else if (type == 3) {
      setFadeOut(handle, 2);
    }
    break;
  }
  case GfMenuTypes::unknown003_33: {
    u64 params = event.unknown08_u64;
    u32 third = event.unknown10;
    u32 fourth = event.unknown14;
    u32 kind = params;
    u32 second = params >> 32;
    m_menuObjPopup->unknown28 = kind;
    m_menuObjPopup->unknown24 = false;
    removeObject(acc);
    ui::UIObjectAcc page(acc.searchChild("LAY_page"));
    ui::UIObjectAcc pageWpn(acc.searchChild("LAY_page_wpn"));
    ui::UIObjectAcc pageItem(acc.searchChild("LAY_page_item"));
    ui::UIObjectAcc pageIdea(acc.searchChild("LAY_page_idea"));
    ui::UIObjectAcc pageAffinity(acc.searchChild("LAY_page_affinity"));
    ui::UIObjectAcc pageOther(acc.searchChild("LAY_page_other"));
    ui::UIObjectAcc pageDevelop(acc.searchChild("LAY_page_develop"));
    ui::UIObjectAcc pageAchieve(acc.searchChild("LAY_page_achieve"));
    ui::UIObjectAcc index(acc.searchChild("TXT_index"));
    ui::UIObjectAcc name(acc.searchChild("TXT_name"));
    ui::UIObjectAcc text01(acc.searchChild("TXT_text@01"));
    ui::UIObjectAcc text02(acc.searchChild("TXT_text@02"));
    ui::UIObjectAcc flag(acc.searchChild("IMG_flag"));
    ui::UIObjectAcc face(acc.searchChild("IMG_face"));
    u32 textId;
    name.setDisp(true);
    text01.setDisp(true);
    text02.setDisp(true);
    ui::UIObjectAcc *pages[] = {&page, &pageWpn, &pageItem, &pageIdea, &pageAffinity, &pageOther, &pageDevelop, &pageAchieve};
    for (u32 i = 0; i < 8; i++) {
      pages[i]->setDisp(false);
    }
    flag.setDisp(false);
    face.setDisp(false);
    u8 *titleBdat = GfDataBdat::getFP(BDAT_MNU_MSG_POPUP_TITLE);
    if (kind <= static_cast<u32>(Bdat::getIdCount(titleBdat))) {
      int id = Bdat::getIdTop(titleBdat) + kind - 1;
      bdat = GfDataBdat::getFP(BDAT_MENU_POPUP_TITLE_MS);
      u16 nameId = Bdat::getVal(titleBdat, "name", id).valueU16;
      if (nameId != 0) {
        ui::UIStr title(bdat, nameId);
        index.setText(title);
      }
      ui::UIObjectAcc indexIcon(acc.searchChild("IMG_index_icon"));
      indexIcon.setImageIndex(kind - 1);
      const char *color = Bdat::getVal(titleBdat, "color", id).valueString;
      ui::UIObjectAcc indexBg(acc.searchChild("IMG_index_bg"));
      indexBg.setMulColor(color);
    }
    u8 *popupBdat = GfDataBdat::getFP(BDAT_MNU_MSG_POPUP);
    switch (kind) {
    case unknown005_1: {
      pageWpn.setDisp(true);
      DataParamAcc param(OBJECT_TYPE_PC, second, GIMMICK_TYPE_UNKNOWN_0);
      name.setText(GfMenuObjUtil::getName(param));
      ui::UIObjectAcc wpnIcon(acc.searchChild("IMG_wpn_icon"));
      wpnIcon.setImageIndex(param.getWeaponType(-1, false) - 1);
      bdat = GfDataDriverArts::getNameFP();
      u32 artsName = GfDataDriverArts::getNameID(fourth);
      if (artsName != 0) {
        ui::UIObjectAcc text03(acc.searchChild("TXT_text@03"));
        text03.setText(ui::UIStr(bdat, artsName));
      }
      setFaceIcon(face, param);
      break;
    }
    case unknown005_2: {
      pageItem.setDisp(true);
      DataParamAcc param(OBJECT_TYPE_PC, second, GIMMICK_TYPE_UNKNOWN_0);
      name.setText(GfMenuObjUtil::getName(param));
      ItemProperty property;
      GfItemUtil::getProperty(property, third, 0);
      if (property.unknown4e != 0) {
        u32 number;
        if (GfMenuItemUtil::getIconNumber(ItemType::ITEM_TYPE_UNKNOWN_10, property.unknown4e, number, false)) {
          ui::UIObjectAcc itemIcon(acc.searchChild("IMG_item_icon"));
          itemIcon.setImageIndex(number);
        }
      }
      ui::UIStr itemName;
      GfMenuItemUtil::getItemName(ItemType::ITEM_TYPE_UNKNOWN_10, third, itemName);
      ui::UIObjectAcc text04(acc.searchChild("TXT_text@04"));
      text04.setText(itemName);
      if (fourth != 0) {
        int top = Bdat::getIdTop(titleBdat) + 1;
        bdat = GfDataBdat::getFP(BDAT_MENU_POPUP_TITLE_MS);
        u16 nameId = Bdat::getVal(titleBdat, "name2", top).valueU16;
        if (nameId != 0) {
          index.setText(ui::UIStr(bdat, nameId));
        }
      }
      setFaceIcon(face, param);
      break;
    }
    case unknown005_3: {
      pageIdea.setDisp(true);
      DataParamAcc param(OBJECT_TYPE_PC, second, GIMMICK_TYPE_UNKNOWN_0);
      name.setText(GfMenuObjUtil::getName(param));
      ui::UIObjectAcc ideaIcon(acc.searchChild("IMG_idea_icon"));
      ideaIcon.setImageIndex(third);
      ui::UIObjectAcc idea01(acc.searchChild("LAY_idea@01"));
      ui::UIObjectAcc idea02(acc.searchChild("LAY_idea@02"));
      ui::UIObjectAcc idea03(acc.searchChild("LAY_idea@03"));
      ui::UIObjectAcc idea04(acc.searchChild("LAY_idea@04"));
      idea01.setDisp(false);
      idea02.setDisp(false);
      idea03.setDisp(false);
      idea04.setDisp(false);
      switch (third) {
      case 0:
        idea01.setDisp(true);
        if (m_menuObjPopup->unknown30 != nullptr) {
          m_menuObjPopup->unknown30->setNumber(fourth);
        }
        break;
      case 1:
        idea02.setDisp(true);
        if (m_menuObjPopup->unknown38 != nullptr) {
          m_menuObjPopup->unknown38->setNumber(fourth);
        }
        break;
      case 2:
        idea03.setDisp(true);
        if (m_menuObjPopup->unknown40 != nullptr) {
          m_menuObjPopup->unknown40->setNumber(fourth);
        }
        break;
      case 3:
        idea04.setDisp(true);
        if (m_menuObjPopup->unknown48 != nullptr) {
          m_menuObjPopup->unknown48->setNumber(fourth);
        }
        break;
      }
      setFaceIcon(face, param);
      break;
    }
    case unknown005_4: {
      if (second == 0 || GfDataBlade::isActivateUnuse(second)) {
        unknown158(handle, 3, 2, 0.0f);
        return;
      }
      pageAchieve.setDisp(true);
      ui::UIObjectAcc text10(acc.searchChild("TXT_text@10"));
      ui::UIObjectAcc text11(acc.searchChild("TXT_text@11"));
      DataParamAcc param(OBJECT_TYPE_BLADE, second, GIMMICK_TYPE_UNKNOWN_0);
      if (!param.isValid()) {
        return;
      }
      name.setText(GfMenuObjUtil::getName(param));
      if (GfDataBlade::getTaskSkillMessage(bdat, textId, second, third)) {
        text10.setText(ui::UIStr(bdat, textId));
      }
      int level = GfKizunaringBlade::getSkillLevel(second, third, fourth);
      if (m_menuObjPopup->unknown58 != nullptr) {
        m_menuObjPopup->unknown58->setNumber(level);
      }
      setFaceIcon(face, param);
      break;
    }
    case unknown005_5: {
      if (second == 0 || GfDataBlade::isActivateUnuse(second)) {
        unknown158(handle, 3, 2, 0.0f);
        return;
      }
      pageAffinity.setDisp(true);
      ui::UIObjectAcc text06(acc.searchChild("TXT_text@06"));
      ui::UIObjectAcc text07(acc.searchChild("TXT_text@07"));
      DataParamAcc blade(OBJECT_TYPE_BLADE, second, GIMMICK_TYPE_UNKNOWN_0);
      name.setText(GfMenuObjUtil::getName(blade));
      DataParamAcc driver(OBJECT_TYPE_PC, third, GIMMICK_TYPE_UNKNOWN_0);
      text06.setText(GfMenuObjUtil::getName(driver));
      ui::UIObjectAcc affinityFace(acc.searchChild("IMG_affinity_face"));
      setFaceIcon(affinityFace, driver);
      u8 *trustBdat = GfDataBdat::getFP(BDAT_MNU_MSG_TRUST_RANK);
      textId = Bdat::getVal(trustBdat, "name", fourth).valueU16;
      bdat = GfDataBdat::getFP(BDAT_MENU_TRUST_RANK_MS);
      text07.setText(ui::UIStr(bdat, textId));
      setFaceIcon(face, blade);
      break;
    }
    case unknown005_6: {
      pageDevelop.setDisp(true);
      ui::UIObjectAcc developIcon(acc.searchChild("IMG_develop_icon"));
      developIcon.setImageIndex(0);
      u8 *mapBdat = GfDataBdat::getFP(BDAT_FLD_MAPLIST);
      textId = Bdat::getVal(mapBdat, "nameID", second).valueU16;
      bdat = GfDataBdat::getFP(BDAT_FLD_MAPINFO);
      name.setText(ui::UIStr(bdat, textId));
      ui::UIObjectAcc text09(acc.searchChild("TXT_text@09"));
      if (m_menuObjPopup->unknown50 != nullptr) {
        m_menuObjPopup->unknown50->setNumber(third);
      }
      setFlagIcon(flag, Bdat::getVal(mapBdat, "zone", second).valueU8);
      break;
    }
    case unknown005_7: {
      page.setDisp(true);
      u8 *mapBdat = GfDataBdat::getFP(BDAT_FLD_MAPLIST);
      textId = Bdat::getVal(mapBdat, "nameID", second).valueU16;
      bdat = GfDataBdat::getFP(BDAT_FLD_MAPINFO);
      name.setText(ui::UIStr(bdat, textId));
      textId = Bdat::getVal(popupBdat, "name", 5).valueU16;
      bdat = GfDataBdat::getFP(BDAT_MENU_POPUP_MS);
      text01.setText(ui::UIStr(bdat, textId));
      text02.setDisp(false);
      setFlagIcon(flag, Bdat::getVal(mapBdat, "zone", second).valueU8);
      break;
    }
    case unknown005_8: {
      if (fourth == 0 || GfDataBlade::isActivateUnuse(fourth)) {
        unknown158(handle, 3, 2, 0.0f);
        return;
      }
      page.setDisp(true);
      u8 *mapBdat = GfDataBdat::getFP(BDAT_FLD_MAPLIST);
      textId = Bdat::getVal(mapBdat, "nameID", second).valueU16;
      bdat = GfDataBdat::getFP(BDAT_FLD_MAPINFO);
      name.setText(ui::UIStr(bdat, textId));
      ui::UIStr team;
      if (GfMenuObjUtil::getBladeTeamName(fourth, team)) {
        text01.setText(team);
        SCOM_FIELD_VOICE::createMercenariesEnd(fourth);
      } else {
        text01.setDisp(false);
      }
      textId = Bdat::getVal(popupBdat, "name", 6).valueU16;
      bdat = GfDataBdat::getFP(BDAT_MENU_POPUP_MS);
      text02.setText(ui::UIStr(bdat, textId));
      setFlagIcon(flag, Bdat::getVal(mapBdat, "zone", second).valueU8);
      break;
    }
    case unknown005_9: {
      pageOther.setDisp(true);
      ui::UIObjectAcc text08(acc.searchChild("TXT_text@08"));
      ui::UIObjectAcc otherIcon(acc.searchChild("IMG_other_icon"));
      otherIcon.setImageIndex(1);
      QuestID quest = toQuestID(second);
      textId = GfQuestUtil::getMsgQuestTitle(quest);
      if (textId != 0) {
        text08.setText(ui::UIStr(GfDataQuest::getTaskLog(quest, textId), false));
      }
      name.setDisp(false);
      break;
    }
    case unknown005_10: {
      pageOther.setDisp(true);
      ui::UIObjectAcc text08(acc.searchChild("TXT_text@08"));
      ui::UIObjectAcc otherIcon(acc.searchChild("IMG_other_icon"));
      otherIcon.setImageIndex(2);
      u8 *systemBdat = GfDataBdat::getFP(BDAT_MNU_MSG_POPUP_SYSTEM);
      u32 top = Bdat::getIdTop(systemBdat);
      if (second >= top && second <= static_cast<u32>(Bdat::getIdEnd(systemBdat))) {
        textId = Bdat::getVal(systemBdat, "name", second).valueU16;
        bdat = GfDataBdat::getFP(BDAT_MENU_POPUP_SYSTEM_MS);
        text08.setText(ui::UIStr(bdat, textId));
      } else {
        text08.setDisp(false);
      }
      name.setDisp(false);
      break;
    }
    default:
      break;
    }
    setFadeIn(handle, 2);
    GfMenuObjUtil::playVibration(static_cast<fw::VibrationID>(1), 1.0f);
    GfMenuObjUtil::playSE(0x1d);
    s_disp = true;
    break;
  }
  case GfMenuTypes::unknown003_34:
    m_menuObjPopup->unknown24 = true;
    removeObject(acc);
    acc.setDisp(false);
    s_disp = false;
    break;
  default:
    if (event.unknown00 == GfMenuTypes::unknown003_257) {
      GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_7] = true;
    } else if (event.unknown00 == GfMenuTypes::unknown003_258 && GfMenuManyObjects::get()->unknown50[GfMenuManyObjects::unknown001_7]) {
      int frames = event.unknown08;
      m_menuObjPopup->unknown60.unknown005();
      if (frames != 0) {
        m_menuObjPopup->unknown60.unknown004(frames);
      }
      m_menuObjPopup->unknown60.unknown002(&GfMenuObjPopup::seqExecContinue);
    }
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjPopup>(const mm::mtl::Delegate<bool()> *);
template bool gf::GfMenuSequence<gf::GfMenuObjPopup, 8>::wait();
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjPopup, 8>>(const mm::mtl::Delegate<bool()> *);

template void gf::GfMenuManyObjects::remove<gf::GfMenuObjPopup::PopupInfo>(u32, u32);
template void mm::mtl::Queue<gf::GfMenuObjPopup::PopupInfo>::push_back(const gf::GfMenuObjPopup::PopupInfo &);
template void mm::mtl::Queue<gf::GfMenuObjPopup::PopupInfo>::expand(size_t, size_t);
