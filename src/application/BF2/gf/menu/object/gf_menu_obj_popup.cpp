#include "gf/menu/object/gf_menu_obj_popup.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_col3.h"
#include "mm_mtl/queue.h"
#include "mm_mtl/reference_object.h"
#include "types.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/plugin/ui_object_number_plugin.h"
#include "ui/ui_manager.h"
#include "ui/ui_str.h"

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
  listener->addRef();
  ui::UIEventManager::get()->registObjectListener(main, listener);
  if (listener != nullptr) {
    listener->release();
  }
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

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjPopup>(const mm::mtl::Delegate<bool()> *);
template bool gf::GfMenuSequence<gf::GfMenuObjPopup, 8>::wait();
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjPopup, 8>>(const mm::mtl::Delegate<bool()> *);

template void gf::GfMenuManyObjects::remove<gf::GfMenuObjPopup::PopupInfo>(u32, u32);
template void mm::mtl::Queue<gf::GfMenuObjPopup::PopupInfo>::push_back(const gf::GfMenuObjPopup::PopupInfo &);
template void mm::mtl::Queue<gf::GfMenuObjPopup::PopupInfo>::expand(size_t, size_t);
