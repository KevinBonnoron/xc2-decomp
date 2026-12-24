#include "gf/menu/object/gf_menu_obj_blade_book.h"

#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_event.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/gf_game_voice.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_blade_list.h"
#include "gf/menu/object/gf_menu_obj_cmn_status.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: child of a layout and the adapter type of the referenced blade data shown on it; original name unknown.
struct unknown001 {
  const char *unknown00;
  u32 unknown08;
};

// Inferred role: children of the name layout; original name unknown.
static const unknown001 unknown002[] = {{"TXT_status_bl_index_name", 2}, {"IMG_status_bl_index_wpn_icon", 0x29}, {"IMG_status_bl_index_elm_icon", 0x2a}};

// Inferred role: children of the preview layout; original name unknown.
static const unknown001 unknown003[] = {{"TXT_preview_name", 2}, {"IMG_prev_bl_img", 0x36}, {"TXT_preview_cv_name", 0x56}, {"TXT_preview_ilust_name", 0x57}};

GfMenuObjBladeBook::GfMenuObjBladeBook(u32 handle)
    : GfMenuObject(handle), m_menuBladeList(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(this), unknown2d0(false), m_GAME_VOICE_HANDLE(nullptr), unknown2e0(0, 0),
      unknown2f0(0.0f, 0.0f) {}

GfMenuObjBladeBook::~GfMenuObjBladeBook() {
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(m_menuBladeList);
}

bool isUnuseBlade(u32 blade) {
  if (!GfMenuObjUtil::isValidBlade(blade)) {
    return true;
  }
  if (!GfDataBlade::isRegularBlade(blade)) {
    if (!GfDataBlade::isRareBlade(blade)) {
      return true;
    }
    if (blade == 1045) {
      return GfGameFlag::getLocal(1, 0x8a03) == 0;
    }
    u32 event = GfDataBlade::getCreateEvent(blade);
    if (event != 0 && GfDataEvent::isWatchedEventFlag(event)) {
      return false;
    }
    return GfDataBlade::isActivateUnuse(blade);
  }
  if (GfGameManager::isClearGame()) {
    return false;
  }
  switch (blade) {
  case BLADE_HOMURA:
    return GfDataUtil::getScenarioFlag() <= 0x406;
  case BLADE_HIKARI:
    return GfDataUtil::getScenarioFlag() <= 0xbe7;
  case BLADE_BYAKKO:
    return GfDataUtil::getScenarioFlag() <= 0x7d9;
  case BLADE_UNKNOWN_1005:
    return GfDataUtil::getScenarioFlag() <= 0x7f0;
  case BLADE_UNKNOWN_1006:
    return GfDataUtil::getScenarioFlag() <= 0xfd5;
  case BLADE_UNKNOWN_1007:
    return GfGameFlag::getLocal(1, 0x8a03) == 0;
  case BLADE_SUZAKU:
    return GfDataUtil::getScenarioFlag() <= 0xbc4;
  case 1009:
    return (GfDataUtil::getScenarioFlag() >> 2) <= 0x4e2;
  case BLADE_SAIKA:
    return (GfDataUtil::getScenarioFlag() >> 1) <= 0x9d8;
  case BLADE_UNKNOWN_1011:
    return (GfDataUtil::getScenarioFlag() >> 7) <= 0x36;
  default:
    return true;
  }
}

void GfMenuObjBladeBook::refreshBladeInfo(ui::UIObjectAcc &acc, u32 type) {
  bool isNoElement = type == 0 || type == 1;
  bool isElement = type == 2;
  bool isDispWeapon = !isElement;
  bool isDispElement = isElement;
  if (isNoElement) {
    isDispWeapon = true;
    isDispElement = false;
  }
  u32 count = acc.countChild("LAY_list_bl_info@%02d", 1);
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < count; i++) {
    name.format("LAY_list_bl_info_wpn@%02d", i + 1);
    acc.setDispChild(isDispWeapon, name.c_str());
    name.format("LAY_list_bl_info_elem@%02d", i + 1);
    acc.setDispChild(isDispElement, name.c_str());
  }
}

void GfMenuObjBladeBook::refreshBladeList() {
  ui::UIObjectAcc acc(unknown18, "LAY_list_bl");
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < m_menuBladeList->getPageSize(); i++) {
    u32 blade = m_menuBladeList->getContents(m_menuBladeList->getPageIndex(i)).unknown00;
    bool isUnuse = isUnuseBlade(blade);
    {
      name.format("IMG_list_bl_face@%02d", i + 1);
      ui::UIObjectAcc face(acc.unknown10, name.c_str());
      face.setAlpha(isUnuse ? 0.0f : 1.0f);
    }
    {
      name.format("IMG_list_bl_secret@%02d", i + 1);
      ui::UIObjectAcc secret(acc.unknown10, name.c_str());
      secret.setDisp(isUnuse && blade != 0);
    }
  }
}

bool GfMenuObjBladeBook::seqOpenImage() {
  ui::UIObjectAcc image(unknown18, "IMG_bl_img");
  if (image.isStreaming()) {
    image.setAlpha(0.0f);
    return false;
  }
  ui::UIObjectAcc select(unknown18, "LAY_select");
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  select.setLayout(image.unknown10, "bl_img01");
  {
    mm::Vec2 scale;
    GfMenuObjUtil::ImageParam imageParam;
    if (GfMenuObjUtil::getImageParam(1, blade, imageParam, 1)) {
      image.getScale(scale);
      scale.x = imageParam.unknown04 * scale.x;
      scale.y = imageParam.unknown04 * scale.y;
      image.setScale(scale);
      GfMenuObjUtil::addPos(image.unknown10, imageParam.unknown00, imageParam.unknown02);
    }
  }
  image.setAlpha(1.0f);
  GfMenuObjUtil::CtrlParam param;
  param.unknown004("fade_in_r");
  param.unknown14 = 8;
  param.unknown11 = true;
  GfMenuObjUtil::startCtrl(image.unknown10, param, nullptr);
  image.setAlpha(0.0f);
  ui::UIObjectAcc layout(select.unknown10, "LAY_bl_img");
  if (isUnuseBlade(blade)) {
    layout.setMulColor("black");
    layout.setAddColor("txt_list_index_mul");
  } else {
    layout.setMulColor("white");
    layout.setAddColor("black");
  }
  return true;
}

bool GfMenuObjBladeBook::seqConfirmRelease() {
  if (!unknown2d0) {
    GfMenuManager::openCommonWindow(0x11);
    unknown2d0 = true;
    return false;
  }
  if (GfMenuManager::isOpenCommonWindow()) {
    return false;
  }
  u16 result = GfMenuManager::getCommonWindowResult();
  if (result == 0) {
    unknown40.unknown002(&GfMenuObjBladeBook::seqEffReleaseA);
    unknown40.unknown002(&GfMenuObjBladeBook::seqEffReleaseB);
    unknown40.unknown002(&GfMenuObjBladeBook::seqExecRelease);
    unknown40.unknown002(&GfMenuObjBladeBook::seqConfirmBoosterGet);
    unknown40.unknown002(&GfMenuObjBladeBook::seqResumeRelease);
    GfMenuObjCmnStatus::closeBlStatus();
  } else {
    unknown40.unknown002(&GfMenuObjBladeBook::seqResumeRelease);
  }
  unknown2d0 = false;
  return true;
}

bool GfMenuObjBladeBook::seqExecRelease() {
  u32 blade = m_menuBladeList->getContents(m_menuBladeList->getIndex(false)).unknown00;
  GfGameUtil::execActivateUnuseForBlade(blade, true);
  for (u32 i = 0; i < m_menuBladeList->getSize(); i++) {
    if (m_menuBladeList->getContents(i).unknown00 == blade) {
      GfMenuBladeList *list = m_menuBladeList;
      list->contents.erase(list->contents.begin() + i);
      list->subSize(1);
      list->contentsChanged = true;
      break;
    }
  }
  GfMenuReference::setReferenceBladeID(0, 0);
  return true;
}

void GfMenuObjBladeBook::finalize() {
  if (m_GAME_VOICE_HANDLE != nullptr) {
    GfGameVoice::playStop(m_GAME_VOICE_HANDLE);
    m_GAME_VOICE_HANDLE = nullptr;
  }
  GfMenuObject::finalize();
}

void GfMenuObjBladeBook::stopVoice() {
  if (m_GAME_VOICE_HANDLE != nullptr) {
    GfGameVoice::playStop(m_GAME_VOICE_HANDLE);
    m_GAME_VOICE_HANDLE = nullptr;
  }
}

void GfMenuObjBladeBook::update() {
  unknown40.unknown003();
  if (m_GAME_VOICE_HANDLE != nullptr && GfGameVoice::getResult(m_GAME_VOICE_HANDLE) > 2) {
    m_GAME_VOICE_HANDLE = nullptr;
  }
  GfMenuObject::update();
}

void GfMenuObjBladeBook::getScreenOverSize(u32 handle, f32 scale, s16 &width, s16 &height) {
  ui::UIObjectAcc acc(handle);
  mm::Rect<s16> rect;
  acc.getRect(rect, 0);
  f32 scaledWidth = rect.width * scale;
  width = static_cast<s16>(scaledWidth + (scaledWidth > 0.0f ? 0.5f : -0.5f));
  f32 scaledHeight = rect.height * scale;
  height = static_cast<s16>(scaledHeight + (scaledHeight > 0.0f ? 0.5f : -0.5f));
  width -= ui::UIUtil::getScreenWidth();
  height -= ui::UIUtil::getScreenHeight();
  if (width < 0) {
    width = 0;
  }
  if (height < 0) {
    height = 0;
  }
}

void GfMenuObjBladeBook::setPreviewScale(u32 step) {
  ui::UIObjectAcc image(unknown18, "IMG_prev_bl_img");
  f32 scale = step >= 4 ? 2.0f : unknown2f0.x + (2.0f - unknown2f0.x) / 5.0f * step;
  // The game destroys `preview` (0x71003f39e8) before the store of the scale (0x71003f39f0) and the destruction of `image` (0x71003f39f4); without the block
  // the store comes before both destructors.
  {
    ui::UIObjectAcc preview(unknown18, "LAY_preview");
    mm::Rect<s16> rect;
    getScreenOverSize(image.unknown10, scale, rect.width, rect.height);
    rect.x = unknown2e8.x - rect.width / 2;
    rect.y = unknown2e8.y - rect.height / 2;
    ui::UIInputPointer::SelectionSetup setup;
    setup.unknown10 = nullptr;
    setup.unknown08 = 0;
    setup.unknown00 = rect;
    f32 ratio = static_cast<f32>(rect.height) / static_cast<f32>(unknown300.height);
    f32 offsetX = unknown2e0.x * ratio;
    unknown2e0.x = static_cast<s16>(offsetX + (offsetX > 0.0f ? 0.5f : -0.5f));
    f32 offsetY = ratio * unknown2e0.y;
    unknown2e0.y = static_cast<s16>(offsetY + (offsetY > 0.0f ? 0.5f : -0.5f));
    if (step == 0) {
      unknown2e0.y = -(rect.height / 2);
    }
    mm::Pnt<s16> pos(rect.width / 2 + rect.x - unknown2e0.x, unknown2e8.y - unknown2e0.y);
    GfMenuObject::setupPointerSelection(preview.unknown10, setup);
    GfMenuObject::changePointerPos(preview.unknown10, pos);
    unknown300 = rect;
  }
  unknown308 = scale;
}

void GfMenuObjBladeBook::playVoice(const char *name) {
  if (m_GAME_VOICE_HANDLE != nullptr) {
    GfGameVoice::playStop(m_GAME_VOICE_HANDLE);
    m_GAME_VOICE_HANDLE = nullptr;
  }
  m_GAME_VOICE_HANDLE = GfGameVoice::playVoice(name);
}

bool GfMenuObjBladeBook::seqEffReleaseA() {
  ui::UIObjectAcc image(unknown18, "IMG_bl_img");
  int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
  bool isEnd;
  if (!unknown2d0) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x40000000;
    param.unknown38 = 1.0f;
    param.unknown00 = 1.0f;
    param.unknown14 = 4;
    GfMenuObjUtil::startCtrl(image.unknown10, param, nullptr);
    isEnd = false;
    unknown2d0 = true;
  } else if (!GfMenuObjUtil::isBusyCtrl(ctrl)) {
    isEnd = true;
    unknown2d0 = false;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjBladeBook::seqEffReleaseB() {
  ui::UIObjectAcc image(unknown18, "IMG_bl_img");
  int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
  bool isEnd;
  if (!unknown2d0) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 1.0f;
    param.unknown14 = 10;
    GfMenuObjUtil::startCtrl(image.unknown10, param, nullptr);
    isEnd = false;
    unknown2d0 = true;
  } else if (!GfMenuObjUtil::isBusyCtrl(ctrl)) {
    isEnd = true;
    unknown2d0 = false;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjBladeBook::seqEffReleaseC() {
  ui::UIObjectAcc image(unknown18, "IMG_bl_img_booster");
  int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
  bool isEnd;
  if (!unknown2d0) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 0x40000000;
    param.unknown00 = 1.0f;
    param.unknown14 = 4;
    GfMenuObjUtil::startCtrl(image.unknown10, param, nullptr);
    isEnd = false;
    unknown2d0 = true;
  } else if (!GfMenuObjUtil::isBusyCtrl(ctrl)) {
    isEnd = true;
    unknown2d0 = false;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjBladeBook::seqEffReleaseD() {
  ui::UIObjectAcc image(unknown18, "IMG_bl_img_booster");
  int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
  bool isEnd;
  if (!unknown2d0) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 1.0f;
    param.unknown14 = 10;
    GfMenuObjUtil::startCtrl(image.unknown10, param, nullptr);
    isEnd = false;
    unknown2d0 = true;
  } else if (!GfMenuObjUtil::isBusyCtrl(ctrl)) {
    isEnd = true;
    unknown2d0 = false;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjBladeBook::seqConfirmBoosterGet() {
  bool isEnd;
  if (!unknown2d0) {
    GfMenuManager::openCommonWindow(0x12);
    isEnd = false;
    unknown2d0 = true;
  } else if (!GfMenuManager::isOpenCommonWindow()) {
    isEnd = true;
    unknown2d0 = false;
  } else {
    isEnd = false;
  }
  return isEnd;
}

bool GfMenuObjBladeBook::seqResumeRelease() {
  ui::UIObjectAcc list(unknown18, "LAY_list_bl");
  sendOpenEvent(list.unknown10, 0, 0.0f);
  GfMenuObjMainMenu2::setCloseKeyEnable(true);
  return true;
}

void GfMenuObjBladeBook::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    GfMenuObjMainMenu2::setSubIndexText(0x1b);
    GfMenuObjUtil::PresetCtrlParam param;
    param.unknown10 = 0;
    param.unknown04 = 0;
    param.unknown00 = 6;
    GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
    break;
  }
  case 2: {
    GfMenuObjMainMenu2::dispGuide(true);
    GfMenuObjUtil::PresetCtrlParam param;
    param.unknown10 = 0;
    param.unknown04 = 1;
    param.unknown00 = 6;
    param.unknown0c = true;
    GfMenuObjUtil::startPresetCtrl(acc.unknown10, param);
    break;
  }
  case 0x100:
    GfMenuObjMainMenu2::dispGuide(false);
    sendCloseEvent(acc.searchChild("LAY_select"), 0, 0.0f);
    sendOpenEvent(acc.searchChild("LAY_preview"), 0, 0.0f);
    break;
  case 0x101:
    GfMenuObjMainMenu2::dispGuide(true);
    sendOpenEvent(acc.searchChild("LAY_select"), 1, 0.0f);
    sendCloseEvent(acc.searchChild("LAY_preview"), 0, 0.0f);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBladeBook::ListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableFSInput(0);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    }
    break;
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjBladeBook->m_menuBladeList->setIndex(index);
      m_menuObjBladeBook->unknown30->setIndex(m_menuObjBladeBook->m_menuBladeList->getIndex(true));
      u32 blade = m_menuObjBladeBook->m_menuBladeList->getContents(m_menuObjBladeBook->m_menuBladeList->getIndex(false)).unknown00;
      bool isDifferentImage = GfMenuObjUtil::isBladeDifferentImage(blade, GfMenuReference::getReferenceBladeID(0));
      GfMenuReference::setReferenceBladeID(0, blade);
      if (isDifferentImage) {
        ui::UIObjectAcc image(acc.unknown10, "IMG_bl_img");
        int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
        if (ctrl != -1) {
          GfMenuObjUtil::stopCtrl(ctrl);
        }
        image.setAlpha(0.0f);
      }
      m_menuObjBladeBook->refreshBladeList();
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
      acc.setDispChild(!isUnuseBlade(blade), "LAY_bl_name");
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1:
      if (!isUnuseBlade(m_menuObjBladeBook->m_menuBladeList->getContents(m_menuObjBladeBook->m_menuBladeList->getIndex(false)).unknown00)) {
        GfMenuObject::disableInput(acc.unknown10);
        GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
        {
          ui::UIObjectAcc main(m_menuObjBladeBook->unknown18, "LAY_main");
          ui::EventData main_event;
          main_event.unknown00 = 0x100;
          GfMenuObject::sendEvent(main.unknown10, main_event, 0.0f);
        }
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
      break;
    case 2:
      GfMenuObject::returnFSSubLayer(m_menuObjBladeBook);
      GfMenuObject::disableFSInput();
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    }
    break;
  case 0xd:
    if (event.unknown08 == 4 && event.unknown0c == 0 && GfMenuReference::getReferenceBladeID(0) != 0) {
      m_menuObjBladeBook->unknown40.unknown005();
      m_menuObjBladeBook->unknown40.unknown002(&GfMenuObjBladeBook::seqOpenImage);
    }
    break;
  case GfMenuTypes::unknown003_33:
    if (event.unknown08 == 1) {
      GfMenuObjUtil::setCommonFadeIn(acc.unknown10, 1, 0);
    } else {
      GfMenuObject::resetInputSelection(acc.unknown10);
      GfMenuObject::setupInputSelectionFromList(acc.unknown10, *m_menuObjBladeBook->m_menuBladeList);
      GfMenuObject::setupPadLineSelection(acc.unknown10, 5);
      GfMenuObject::enableFSInput(0);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
    }
    GfMenuObjOperationInfo::setGuideText(0x21, 0);
    GfMenuObjOperationInfo::changeText(handle, 0x12, false);
    m_menuObjBladeBook->unknown38->setDisp(true);
    m_menuObjBladeBook->refreshBladeList();
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObjUtil::setCommonFadeOut(acc.unknown10, 2, 0);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBladeBook::PreviewListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    break;
  case 3:
    if (event.unknown08 == 1) {
      GfMenuObject::enableFSInput(1);
      GfMenuObjOperationInfo::add(acc.unknown10, 0, 0, 0);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 9, true);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 10, false);
    }
    break;
  case 8:
    switch (event.unknown0c) {
    case 2: {
      m_menuObjBladeBook->stopVoice();
      GfMenuObject::disableFSInput();
      GfMenuObjOperationInfo::remove(acc.unknown10, 0, 0, 0);
      {
        ui::UIObjectAcc main(m_menuObjBladeBook->unknown18, "LAY_main");
        ui::EventData main_event;
        main_event.unknown00 = 0x101;
        GfMenuObject::sendEvent(main.unknown10, main_event, 0.0f);
      }
      GfMenuObjUtil::playSECommonCancel();
      break;
    }
    case 9: {
      u32 step = m_menuObjBladeBook->unknown2e4 + 1;
      if (step >= 5) {
        GfMenuObjUtil::playSECommon(2);
        step = 4;
      } else {
        GfMenuObjUtil::playSE(0x37);
      }
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 9, step + 1 < 5);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 10, static_cast<int>(step) > 0);
      if (m_menuObjBladeBook->unknown2e4 != step) {
        m_menuObjBladeBook->setPreviewScale(step);
        m_menuObjBladeBook->unknown2e4 = step;
      }
      break;
    }
    case 10: {
      u32 step = m_menuObjBladeBook->unknown2e4;
      if (static_cast<int>(step) <= 0) {
        GfMenuObjUtil::playSECommon(2);
        step = 0;
      } else {
        step--;
        GfMenuObjUtil::playSE(0x38);
      }
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 9, step + 1 < 5);
      GfMenuObjOperationInfo::setActionEnable(acc.unknown10, 10, static_cast<int>(step) > 0);
      if (m_menuObjBladeBook->unknown2e4 != step) {
        m_menuObjBladeBook->setPreviewScale(step);
        m_menuObjBladeBook->unknown2e4 = step;
      }
      break;
    }
    case 0xb:
    case 0xc:
    case 0xd: {
      // The game computes the voice index before the call of getReferenceBladeID (0x71003f3390 area: `sub w20, w8, #11` before the call).
      u32 index = event.unknown0c - 0xb;
      const char *name = GfDataBlade::getMenuVoiceName(GfMenuReference::getReferenceBladeID(0), index);
      if (name != nullptr && *name != '\0') {
        m_menuObjBladeBook->playVoice(name);
      }
      break;
    }
    }
    break;
  case 10: {
    f32 scale = m_menuObjBladeBook->unknown308;
    ui::UIObjectAcc image(acc.unknown10, "IMG_prev_bl_img");
    // The two halves of the event position are read into locals, y first (0x71003f34a0): with them the game's loads of the region are the widened words
    // (`ldr w10, [x8, #772]` and `ldr w9, [x8, #768]`), and the event is read as two halfwords before the first store. Written inline in the sums (or with the two
    // locals the other way round) the region is read by halfwords (269 instructions). The sums are `position + width / 2 - touch` (the other forms
    // schedule the subtraction before the half of the width; measured against the game's 270 instructions).
    s16 touchY = event.unknown0a;
    s16 touchX = event.unknown08_u16;
    m_menuObjBladeBook->unknown2e0.x = m_menuObjBladeBook->unknown300.x + m_menuObjBladeBook->unknown300.width / 2 - touchX;
    m_menuObjBladeBook->unknown2e0.y = m_menuObjBladeBook->unknown300.y + m_menuObjBladeBook->unknown300.height / 2 - touchY;
    image.setPosCenter(mm::Pnt<s16>(m_menuObjBladeBook->unknown2e8.x - m_menuObjBladeBook->unknown2e0.x, m_menuObjBladeBook->unknown2e8.y - m_menuObjBladeBook->unknown2e0.y));
    image.setScale(mm::Vec2(scale, scale));
    break;
  }
  case 0x21: {
    m_menuObjBladeBook->unknown2e0 = mm::Pnt<s16>(0, 0);
    m_menuObjBladeBook->unknown2e4 = 0;
    {
      ui::UIObjectAcc image(acc.searchChild("IMG_prev_bl_img"));
      image.setScale(m_menuObjBladeBook->unknown2f0);
      image.setPosCenter(m_menuObjBladeBook->unknown2e8);
      m_menuObjBladeBook->unknown308 = m_menuObjBladeBook->unknown2f0.x;
      m_menuObjBladeBook->getScreenOverSize(image.unknown10, m_menuObjBladeBook->unknown2f0.y, m_menuObjBladeBook->unknown300.width, m_menuObjBladeBook->unknown300.height);
      m_menuObjBladeBook->unknown300.x = m_menuObjBladeBook->unknown2e8.x - m_menuObjBladeBook->unknown300.width / 2;
      m_menuObjBladeBook->unknown300.y = m_menuObjBladeBook->unknown2e8.y - m_menuObjBladeBook->unknown300.height / 2;
    }
    {
      ui::UIObjectAcc image(acc.unknown10, "IMG_prev_bl_img");
      m_menuObjBladeBook->setPreviewScale(0);
      image.setPosCenter(mm::Pnt<s16>(m_menuObjBladeBook->unknown2e8.x - m_menuObjBladeBook->unknown2e0.x, m_menuObjBladeBook->unknown2e8.y - m_menuObjBladeBook->unknown2e0.y));
    }
    GfMenuObjUtil::setCommonFadeIn(acc.unknown10, 1, 0);
    break;
  }
  case 0x22:
    GfMenuObjUtil::setCommonFadeOut(acc.unknown10, 2, 0);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBladeBook::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
  mm::mtl::FixStr<32> name;
// __LINE__ must be 238 as in the original file: it is the line argument of operator new.
#line 238
  unknown172(main, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this));
  m_menuBladeList = GfMenuBladeList::create();
  {
    GfMenuBladeList::BladeBookSetup bookSetup;
    bookSetup.m_setupParam.unknown08 = 3;
    bookSetup.m_setupParam.unknown0c = 5;
    m_menuBladeList->clear();
    m_menuBladeList->setupFromBook(bookSetup);
  }
  GfMenuReference::setReferenceBladeID(0, 0);
  {
    ui::UIObjectAcc select(main.unknown10, "LAY_select");
// __LINE__ must be 265 as in the original file: it is the line argument of operator new.
#line 265
    unknown172(select, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ListListener(this));
    setFSInputObject(0, select.unknown10);
    sendOpenEvent(select.unknown10, 0, 0.0f);
  }
  GfMenuAdapterManager::beginAddAfter();
  {
    ui::UIObjectAcc list(main.unknown10, "LAY_list_bl");
    {
      ui::UISelectObjList::CreateParam createParam = {};
      createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
      unknown30 = ui::UISelectObjList::create(createParam);
    }
    unknown30->pickupObject(list.unknown10, "LAY_list_bl@%02d", 1);
    ui::UICtrlCursorSelect::CursorSetting setting;
    setting.setType(0);
    setting.unknown18 = 0;
    setting.unknown08 = "loop";
    unknown38 = ui::UICtrlCursorSelect::create(list.searchChild("IMG_list_bl_cursor"), setting, unknown30);
    for (u32 i = 0; i < unknown30->getSize(); i++) {
      name.format("IMG_list_bl_face@%02d", i + 1);
      GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.c_str()), 3, m_menuBladeList, i, false);
      name.format("IMG_list_bl_info_elem@%02d", i + 1);
      GfMenuCharDataAdapter *element = GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.c_str()), 0x2a, m_menuBladeList, i, false);
      if (element != nullptr) {
        name.format("LAY_list_bl_info_elem@%02d", i + 1);
        element->unknown24 = list.searchChild(name.c_str());
      }
      name.format("IMG_list_bl_info_wpn@%02d", i + 1);
      GfMenuCharDataAdapter *weapon = GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.c_str()), 0x29, m_menuBladeList, i, false);
      if (weapon != nullptr) {
        name.format("LAY_list_bl_info_wpn@%02d", i + 1);
        weapon->unknown24 = list.searchChild(name.c_str());
      }
    }
    GfMenuObjUtil::createVScrollBarPlugin(list.searchChild("IMG_list_bl_scroll_bar"), m_menuBladeList, "IMG_list_bl_scroll_bar_base", true);
  }
  GfMenuAdapterManager::endAddAfter();
  {
    ui::UIObjectAcc layout(main.unknown10, "LAY_bl_img");
    ui::UIObjectAcc image(layout.unknown10, "IMG_bl_img");
    GfMenuCharDataAdapter::createFromReferenceBlade(image.unknown10, 0x36, 0, false);
    image.setAlpha(0.0f);
    image.setStreamImage2nd();
    GfMenuObject::addNumberEventCondition(main.searchChild("LAY_select"), "IMG_bl_img", 0, 0);
  }
  GfMenuAdapterManager::beginAddAfter();
  {
    ui::UIObjectAcc bladeName(main.unknown10, "LAY_bl_name");
    for (u32 i = 0; i < 3; i++) {
      GfMenuCharDataAdapter::createFromReferenceBlade(bladeName.searchChild(unknown002[i].unknown00), unknown002[i].unknown08, 0, false);
    }
  }
  GfMenuAdapterManager::endAddAfter();
  {
    ui::UIObjectAcc preview(main.unknown10, "LAY_preview");
    for (u32 i = 0; i < 4; i++) {
      GfMenuCharDataAdapter::createFromReferenceBlade(preview.searchChild(unknown003[i].unknown00), unknown003[i].unknown08, 0, false);
    }
// __LINE__ must be 378 as in the original file: it is the line argument of operator new.
#line 378
    unknown172(preview, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PreviewListener(this));
    setFSInputObject(1, preview.unknown10);
    ui::UIObjectAcc image(preview.searchChild("IMG_prev_bl_img"));
    image.getPosCenter(unknown2e8);
    image.getScale(unknown2f0);
    unknown308 = unknown2f0.x;
  }
  GfMenuObject::initialize();
}
} // namespace gf
