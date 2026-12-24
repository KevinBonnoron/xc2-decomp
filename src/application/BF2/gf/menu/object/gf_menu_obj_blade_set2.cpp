#include "gf/menu/object/gf_menu_obj_blade_set2.h"

#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/mercenaries/gf_game_mercenaries.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_char_data_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_fullscreen.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_blade_list.h"
#include "gf/menu/list/gf_menu_driver_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_cmn_status.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_vec2.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"

namespace gf {

// Inferred role: layer close destination parameter; original name unknown.
struct unknown001 {
  u32 unknown00; // Inferred role: destination; original member name unknown.
};

// Inferred role: menu id; original name unknown.
constexpr u32 unknown002 = 0x1e;

// Inferred helper: requests an event with its type and first two parameters on a UI object; original name unknown.
static inline void unknown003(u32 handle, u16 type, u32 param0, u32 param1) {
  ui::EventData event;
  event.unknown10_u64 = 0;
  event.unknown0c = param1;
  event.unknown00 = type;
  event.unknown08 = param0;
  ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

GfMenuObjBladeSet2::GfMenuObjBladeSet2(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), m_menuDriverList(nullptr), unknown50(nullptr), unknown58(0), unknown60(nullptr),
      unknown68(0), unknown78(false), unknown80(nullptr), unknown88(false), unknown8c(0), unknown90(0), unknown94(0), unknown98(0), unknowna0(this), unknown338(this) {}

GfMenuObjBladeSet2::~GfMenuObjBladeSet2() {
  mm::mtl::safeRelease(unknown80);
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(m_menuDriverList);
  mm::mtl::safeRelease(unknown50);
  mm::mtl::safeRelease(unknown60);
}

void GfMenuObjBladeSet2::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 173 as in the original file: it is the line argument of operator new.
#line 173
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  mainListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main, mainListener);
  if (mainListener != nullptr) {
    mainListener->release();
  }
  attachExternalCall(0x67, main);
  u32 team = acc.searchChild("LAY_dr_team");
// __LINE__ must be 178 as in the original file: it is the line argument of operator new.
#line 178
  BladeSlotListener *bladeSlotListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeSlotListener(this);
  bladeSlotListener->addRef();
  ui::UIEventManager::get()->registObjectListener(team, bladeSlotListener);
  if (bladeSlotListener != nullptr) {
    bladeSlotListener->release();
  }
  u32 list = acc.searchChild("LAY_bl_list");
// __LINE__ must be 182 as in the original file: it is the line argument of operator new.
#line 182
  BladeListListener *bladeListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BladeListListener(this);
  bladeListListener->addRef();
  ui::UIEventManager::get()->registObjectListener(list, bladeListListener);
  if (bladeListListener != nullptr) {
    bladeListListener->release();
  }
  unknown28 = GfMenuBladeList::create();
  unknown38 = GfMenuBladeList::create();
  m_menuDriverList = GfMenuDriverList::create();
  unknown60 = GfMenuCallContext::create();
  unknown80 = GfMenuCallContext::create();
  unknown98 = 0;
  GfMenuTypes::Param param;
  if (getFSLayerParam(unknown20, param)) {
    unknown98 = param.get<unknown001>().unknown00;
    removeFSLayerParam(unknown20);
  }
  GfMenuObjCmnStatus::openDrStatus(0, 0);
  GfMenuObjCmnStatus::openBlStatus(1, -1);
  GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_scroll_bar"), unknown38, "IMG_scroll_base", true);
  unknown9c = acc.countChild("LAY_bl_facelayout@%02d", 1);
  GfMenuObject::initialize();
}

void GfMenuObjBladeSet2::refreshBladeInfo(ui::UIObjectAcc &acc, u32 type) {
  {
    ui::UIObjectAcc list(acc.unknown10, "LAY_bl_list");
    u32 count = list.countChild("LAY_bl_info@%02d", 1);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < count; i++) {
      name.format("LAY_elemicon@%02d", i + 1);
      list.setDispChild(type == 1, name.c_str());
      name.format("LAY_wpnicon@%02d", i + 1);
      list.setDispChild(type == 0, name.c_str());
      name.format("LAY_role_icon@%02d", i + 1);
      list.setDispChild(type == 2, name.c_str());
    }
  }
  {
    ui::UIObjectAcc team(acc.unknown10, "LAY_dr_team_info");
    u32 count = team.countChild("LAY_dr_team_info@%02d", 1);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < count; i++) {
      name.format("LAY_telemicon@%02d", i + 1);
      team.setDispChild(type == 1, name.c_str());
      name.format("LAY_twpnicon@%02d", i + 1);
      team.setDispChild(type == 0, name.c_str());
      name.format("LAY_trole_icon@%02d", i + 1);
      team.setDispChild(type == 2, name.c_str());
    }
  }
}

void GfMenuObjBladeSet2::finalize() { GfMenuObject::finalize(); }

void GfMenuObjBladeSet2::update() {
  unknowna0.unknown003();
  unknown338.unknown003();
  GfMenuObject::update();
}

void GfMenuObjBladeSet2::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMain(acc);
    acc.setDisp(true);
    setFadeIn(handle);
    refreshBladeInfo(acc, 0);
    break;
  case 3:
    if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
      switch (m_menuObjBladeSet2->unknown98) {
      case 1:
        GfMenuObjMainMenu2::closeCharChange();
        break;
      case 0:
        GfMenuObjCharSelect::returnSubMenu();
        break;
      default:
        GfMenuObject::closeFSLayer(acc.unknown10, true, true);
        return;
      }
      GfMenuObject::returnFSSubLayer(m_menuObjBladeSet2);
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    GfMenuObjCmnStatus::closeDrStatus();
    GfMenuObjCmnStatus::closeBlStatus();
    setFadeOut(handle);
    break;
  case 0x41:
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether a driver other than Rex asks for a blade only Rex engages. User: GfMenuObjBladeSet2::BladeListListener::reciveEvent 0x710040ccc4. The game calls isEnableEngageRex before it tests
// the driver; a local for the result in the case gives 1058 instructions against the game's 1057.
static inline bool isOtherDriverForRexBlade(u32 driver, bool isRexBlade) { return driver != 1 && isRexBlade; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether Rex asks for a blade he cannot engage. User: GfMenuObjBladeSet2::BladeListListener::reciveEvent 0x710040ccc4. The game keeps the negated result of the second call across the
// driver test (`eor w8, w0, #1; tbz w8`); written in the condition the test folds to one tbnz.
static inline bool isRexBarredFromBlade(u32 driver, bool isDisabled) { return driver == 1 && isDisabled; }

// Inferred helper: answers the message opened from the list; original name unknown. The reply is a parameter: the game loads it before it tests the message.
static inline void unknown004(GfMenuObjBladeSet2::BladeListListener &listener, ui::UIObjectAcc &owner, u32 handle, u16 result) {
  switch (listener.m_menuObjBladeSet2->unknown68) {
  case 0x34:
  case 0xbd:
  case 0xc5:
  case 0xc6:
    if (result == 0) {
      if (listener.m_menuObjBladeSet2->unknown68 == 0xbd) {
        u32 team = GfDataMercenaries::getTeamID(listener.m_menuObjBladeSet2->unknown38->getContents(listener.m_menuObjBladeSet2->unknown38->getIndex(false)).unknown00);
        GfGameMercenaries::cancelMission(GfDataMercenaries::getTeamMission(team));
        GfGameMercenaries::clearTeamMember(team);
      }
      unknown164(handle, GfMenuTypes::unknown003_258);
      unknown003(owner.searchChild("LAY_dr_team"), GfMenuTypes::unknown003_259, 0, 0);
      unknown003(owner.searchChild("LAY_dr_team"), GfMenuTypes::unknown003_257, 0, 0);
      listener.m_menuObjBladeSet2->unknown88 = true;
    } else {
      unknown164(handle, GfMenuTypes::unknown003_257);
    }
    break;
  }
  GfMenuObjOperationInfo::setDisp(true);
}

// Inferred helper: reads the referenced blade, then returns the blade of the list at the index; original name unknown. The index is a parameter: the game loads it before it asks for the reference.
static inline u32 unknown006(GfMenuObjBladeSet2::BladeListListener &listener, u32 index, u32 &previousBlade) {
  previousBlade = GfMenuReference::getReferenceBladeID(0);
  return listener.m_menuObjBladeSet2->unknown38->getContents(index).unknown00;
}

// Ruling 8: the change of the referenced blade is written out for event 6 and for event 0x148. A file-local helper taking the menu object, the owner accessor and the index is not inlined with two
// callers (841 instructions against 1057), and inlined its accessors would share stack slots: the game gives each copy of the temporary accessor its own (sp+40 and sp+16). BladeSlotListener
// writes the same steps out for events 6, 0x101 and 0xd, with their own slots (sp+96, sp+72 and sp+24).
void GfMenuObjBladeSet2::BladeListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjBladeSet2->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    GfMenuObjBladeSet2::setupBldeList(acc, m_menuObjBladeSet2->unknown38, m_menuObjBladeSet2->unknown28);
    GfMenuObjUtil::CursorParam param;
    param.unknown00 = ui::UIObjectAcc(handle).getParentHandle();
    param.unknown04 = acc.searchChild("IMG_blcursor_list");
    param.m_cursorSetting.unknown08 = "loop";
    param.unknown1a = 0;
    param.unknown08 = "IMG_facebase@%02d";
    param.m_cursorSetting.unknown18 = 0;
    m_menuObjBladeSet2->unknown40 = GfMenuObjUtil::createCursor(param);
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    m_menuObjBladeSet2->createBladeList(driver, m_menuObjBladeSet2->unknown38);
    GfMenuObject::disableInput(handle);
    GfMenuObjSort::setSortLabelText(GfMenuObjSort::getSortID(1, 0), owner.searchChild("TXT_index_sort_label"));
    m_menuObjBladeSet2->unknown90 = 0;
    unknown0c = 0;
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    m_menuObjBladeSet2->unknown38->setIndex(index);
    int rowOffset = m_menuObjBladeSet2->unknown38->getRowOffset();
    int columnSize = m_menuObjBladeSet2->unknown38->getColumnSize();
    u32 pageIndex = index - columnSize * rowOffset;
    if (m_menuObjBladeSet2->unknown40->inputChange(pageIndex)) {
      u32 previousBlade;
      u32 blade = unknown006(*this, index, previousBlade);
      bool isDifferentImage = GfMenuObjUtil::isBladeDifferentImage(blade, GfMenuReference::getReferenceBladeID(0));
      GfMenuReference::setReferenceBladeID(0, blade);
      if (isDifferentImage) {
        ui::UIObjectAcc image(owner.unknown10, "IMG_blimg01");
        int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
        if (ctrl != -1) {
          GfMenuObjUtil::stopCtrl(ctrl);
          image.setAlpha(0.0f);
        }
        if (previousBlade == 0) {
          m_menuObjBladeSet2->unknown338.unknown005();
          m_menuObjBladeSet2->unknown338.unknown002(&GfMenuObjBladeSet2::seqOpenImage);
          ui::UIObjectAcc(owner.unknown10, "IMG_blimg01").setAlpha(0.0f);
        }
      }
      GfMenuReference::setDriverVirtualBladeID(blade);
    }
    if (previous != 0xffffffff && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    m_menuObjBladeSet2->refreshBladeList();
    unknown0c = index;
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      u32 blade = m_menuObjBladeSet2->unknown38->getContents(event.unknown08).unknown00;
      if (blade == 0) {
        GfMenuObjUtil::playSECommon(2);
        break;
      }
      u32 driver = GfMenuReference::getReferenceDriverID(0);
      if (driver == 1) {
        // The result is unused: the game calls and drops it (0x710040d6d4), probably what is left of a stripped check.
        GfGameManager::isRexAwakening();
      }
      if (blade == m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00) {
        GfMenuObjUtil::playSECommon(2);
        break;
      }
      u8 result = 0;
      if (GfMenuObjBladeSet2::checkBladeSet(blade, m_menuObjBladeSet2->unknown28) && !GfMenuObjBladeSet2::checkInSlot(blade, m_menuObjBladeSet2->unknown28)) {
        u32 current = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
        if (GfDataBlade::getSetDriver(blade) != 0) {
          u32 remove = GfMenuObjUtil::canRemoveBladeEx(blade, driver, nullptr);
          if (remove != 0) {
            result = remove == 2 ? 2 : 1;
          }
        }
        u32 remove = GfMenuObjUtil::canRemoveBladeEx(current, 0, nullptr);
        if (remove != 0) {
          if (remove == 3) {
            remove = GfDataBlade::getCreator(blade) == GfDataBlade::getCreator(current) ? 0 : 3;
          }
          if (remove != 0) {
            result = 1;
          }
        }
      }
      if (m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00 == 0) {
        if (blade == m_menuObjBladeSet2->unknown28->getContents(0).unknown00) {
          result = 3;
        }
      }
      switch (result) {
      case 0: {
        unknown164(handle, GfMenuTypes::unknown003_258);
        if (GfDataBlade::isActivateMercenaryTeam(blade)) {
          m_menuObjBladeSet2->unknown60->reset();
          m_menuObjBladeSet2->unknown68 = 0xbd;
          GfMenuObjCommonText::openMissionStop(m_menuObjBladeSet2->unknown60, m_menuObjBladeSet2->unknown68, blade);
        } else {
          if (isOtherDriverForRexBlade(driver, GfDataBlade::isEnableEngageRex(blade))) {
            m_menuObjBladeSet2->unknown60->reset();
            m_menuObjBladeSet2->unknown68 = 0xc6;
          } else if (isRexBarredFromBlade(driver, !GfDataBlade::isEnableEngageRex(blade)) && GfDataBlade::getCreator(blade) != 1) {
            m_menuObjBladeSet2->unknown60->reset();
            m_menuObjBladeSet2->unknown68 = 0xc5;
          } else {
            unknown003(owner.searchChild("LAY_dr_team"), GfMenuTypes::unknown003_259, 0, 0);
            GfMenuObjUtil::playSECommonDecide();
            return;
          }
          GfMenuObjCommonText::open(m_menuObjBladeSet2->unknown60, m_menuObjBladeSet2->unknown68, 0);
        }
        GfMenuObject::setCallContextEventHandler(m_menuObjBladeSet2->unknown60, handle);
        GfMenuObjUtil::playSECommonDecide();
        return;
      }
      case 2:
        m_menuObjBladeSet2->unknown68 = 0xda;
        break;
      case 3:
        m_menuObjBladeSet2->unknown68 = 0xd2;
        break;
      case 1:
        m_menuObjBladeSet2->unknown68 = 0x14;
        break;
      default:
        return;
      }
      m_menuObjBladeSet2->unknown60->reset();
      GfMenuObjCommonText::open(m_menuObjBladeSet2->unknown60, m_menuObjBladeSet2->unknown68, 0);
      GfMenuObject::setCallContextEventHandler(m_menuObjBladeSet2->unknown60, handle);
      break;
    }
    case 2:
      unknown164(handle, GfMenuTypes::unknown003_258);
      unknown003(owner.searchChild("LAY_dr_team"), GfMenuTypes::unknown003_257, 0, 0);
      GfMenuReference::setDriverVirtualBladeID(0);
      GfMenuObjMainMenu2::disableCharChange();
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 0xd:
      m_menuObjBladeSet2->unknown94++;
      if (m_menuObjBladeSet2->unknown94 >= 3) {
        m_menuObjBladeSet2->unknown94 = 0;
      }
      refreshBladeInfo(owner, m_menuObjBladeSet2->unknown94);
      GfMenuObjUtil::playSE(0x1c);
      break;
    case 0x11:
      GfMenuObjSort::open(acc.unknown10, owner.searchChild("TXT_index_sort_label"), 1, m_menuObjBladeSet2->unknown90);
      GfMenuObject::disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      break;
    }
    break;
  case 0x41:
    if (m_menuObjBladeSet2->unknown60 == nullptr || m_menuObjBladeSet2->unknown60->unknown0c != event.unknown08) {
      break;
    }
    unknown004(*this, owner, handle, event.unknown10_u16);
    break;
  case GfMenuTypes::unknown003_257: {
    m_menuObjBladeSet2->unknown40->open(0);
    m_menuObjBladeSet2->unknown40->setDisp(true);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObjOperationInfo::setGuideText(0x1c, 0);
    GfMenuObject::resetInputSelection(handle);
    u32 size = m_menuObjBladeSet2->unknown38->getSize();
    if (size % 5 != 0) {
      size += 5 - size % 5;
    }
    GfMenuObject::setupInputSelection(handle, m_menuObjBladeSet2->unknown38->getIndex(false), size);
    unknown0c = m_menuObjBladeSet2->unknown38->getIndex(false);
    GfMenuObject::setupPadLineSelection(handle, 5);
    GfMenuObject::enableInput(handle);
    if (m_menuObjBladeSet2->unknown98 == 0) {
      GfMenuObjMainMenu2::openCharChange(acc.unknown10, 0, false);
    }
    break;
  }
  case GfMenuTypes::unknown003_258:
    m_menuObjBladeSet2->unknown40->setDisp(false);
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    GfMenuObject::disableInput(handle);
    break;
  case 0x140:
    GfMenuReference::setReferenceDriverID(0, event.unknown08);
    unknown164(handle, GfMenuTypes::unknown003_258);
    unknown158(owner.searchChild("LAY_dr_team"), GfMenuTypes::unknown003_257, 1, 0.0f);
    break;
  case 0x148:
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    if (m_menuObjBladeSet2->unknown90 != event.unknown08) {
      u32 sortId = GfMenuObjSort::getSortID(1, event.unknown08);
      if ((sortId & 0xfffe) == 4) {
        m_menuObjBladeSet2->unknown38->sort(sortId, true);
      } else {
        m_menuObjBladeSet2->unknown38->sort(sortId, false);
      }
      m_menuObjBladeSet2->unknown90 = event.unknown08;
      u32 previousBlade;
      u32 blade = unknown006(*this, unknown0c, previousBlade);
      bool isDifferentImage = GfMenuObjUtil::isBladeDifferentImage(blade, GfMenuReference::getReferenceBladeID(0));
      GfMenuReference::setReferenceBladeID(0, blade);
      if (isDifferentImage) {
        ui::UIObjectAcc image(owner.unknown10, "IMG_blimg01");
        int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
        if (ctrl != -1) {
          GfMenuObjUtil::stopCtrl(ctrl);
          image.setAlpha(0.0f);
        }
        if (previousBlade == 0) {
          m_menuObjBladeSet2->unknown338.unknown005();
          m_menuObjBladeSet2->unknown338.unknown002(&GfMenuObjBladeSet2::seqOpenImage);
          ui::UIObjectAcc(owner.unknown10, "IMG_blimg01").setAlpha(0.0f);
        }
      }
      GfMenuReference::setDriverVirtualBladeID(blade);
      m_menuObjBladeSet2->refreshBladeList();
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred role: cursor target names of the team slots; original name unknown.
static const char *const unknown005[] = {"IMG_tfacebase@01", "IMG_tfacebase@02", "IMG_tfacebase@03"};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether the answer of the removal message is yes. User: GfMenuObjBladeSet2::BladeSlotListener::reciveEvent 0x710040a9b0. The two tests have to reach the branch as one value: written
// in the condition the blocks after it are laid out in another order (1581 instructions against 1580).
static inline bool isRemoveAccepted(u16 result, u32 call) { return result == 0 && call == 0x13; }

void GfMenuObjBladeSet2::BladeSlotListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjBladeSet2->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupBldeSlot(acc, m_menuObjBladeSet2->unknown28);
    GfMenuObjOperationInfo::setGuideText(0x1b, 0);
    GfMenuObjMainMenu2::setSubIndexText(8);
    GfMenuObjUtil::CursorParam param;
    param.unknown00 = ui::UIObjectAcc(handle).getParentHandle();
    param.unknown04 = acc.searchChild("IMG_blcursor_team");
    param.unknown1a = 0;
    param.m_cursorSetting.unknown18 = 0;
    param.m_cursorSetting.unknown08 = "loop";
    param.unknown10 = unknown005;
    param.unknown18 = 3;
    m_menuObjBladeSet2->unknown30 = GfMenuObjUtil::createCursor(param);
    m_menuObjBladeSet2->unknown30->open(0);
    GfMenuReference::setReferenceBladeID(0, 0);
    unknown003(handle, GfMenuTypes::unknown003_257, 1, 0);
    unknown003(owner.searchChild("LAY_bl_list"), GfMenuTypes::unknown003_258, 0, 0);
    GfMenuObjUtil::setChildDisp(handle, "LAY_release", false);
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    if (index != 0xffffffff) {
      u32 previous = event.unknown0c;
      m_menuObjBladeSet2->unknown28->setIndex(index);
      u32 selected = m_menuObjBladeSet2->unknown28->getIndex(false);
      GfMenuObjOperationInfo::setActionEnable(handle, 0xc, true);
      u32 blade = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
      u32 previousBlade = GfMenuReference::getReferenceBladeID(0);
      bool isDifferentImage = GfMenuObjUtil::isBladeDifferentImage(blade, previousBlade);
      GfMenuReference::setReferenceBladeID(0, blade);
      if (isDifferentImage) {
        ui::UIObjectAcc image(owner.unknown10, "IMG_blimg01");
        int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
        if (ctrl != -1) {
          GfMenuObjUtil::stopCtrl(ctrl);
          image.setAlpha(0.0f);
        }
        if (previousBlade == 0) {
          m_menuObjBladeSet2->unknown338.unknown005();
          m_menuObjBladeSet2->unknown338.unknown002(&GfMenuObjBladeSet2::seqOpenImage);
          ui::UIObjectAcc(owner.unknown10, "IMG_blimg01").setAlpha(0.0f);
        }
      }
      GfMenuObjOperationInfo::setActionEnable(handle, 0xe, blade != 0);
      u32 slot;
      if (!GfMenuObjUtil::isValidBlade(blade)) {
        u32 driver = GfMenuReference::getReferenceDriverID(0);
        bool hasHomura = GfMenuObjUtil::hasHomura(driver);
        u32 first = m_menuObjBladeSet2->unknown28->getContents(0).unknown00;
        u32 set = GfDataBlade::getDriverSetID(hasHomura && first == BLADE_HIKARI ? BLADE_HOMURA : first);
        slot = m_menuObjBladeSet2->unknown28->getIndex(false) + set;
        if (slot > 2) {
          slot %= 3;
        }
      } else {
        slot = GfDataBlade::getDriverSetID(blade);
        if (slot == 3) {
          slot = GfDataBlade::getDriverSetID(BLADE_HOMURA);
        }
      }
      if (slot != 0xffffffff) {
        GfMenuReference::setDriverVirtualBladeSlot(slot);
      }
      m_menuObjBladeSet2->unknown30->inputChange(selected);
      m_menuObjBladeSet2->unknown8c = selected;
      if (previous != 0xffffffff && index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    break;
  }
  case GfMenuTypes::unknown003_257: {
    u32 type = event.unknown08;
    u32 selected = m_menuObjBladeSet2->unknown28->getIndex(false);
    if (type - 1 < 2) {
      u32 driver = GfMenuReference::getReferenceDriverID(0);
      refreshBladeSlot(m_menuObjBladeSet2->unknown28);
      GfMenuObject::setupInputSelection(handle, selected, GfMenuObjUtil::getBladeSlotMax());
      GfMenuObject::enableInput(handle);
      m_menuObjBladeSet2->createBladeList(driver, m_menuObjBladeSet2->unknown38);
      m_menuObjBladeSet2->refreshBladeList();
    }
    u32 previousBlade = GfMenuReference::getReferenceBladeID(0);
    u32 blade = m_menuObjBladeSet2->unknown28->getContents(selected).unknown00;
    bool isDifferentImage = GfMenuObjUtil::isBladeDifferentImage(blade, GfMenuReference::getReferenceBladeID(0));
    GfMenuReference::setReferenceBladeID(0, blade);
    if (isDifferentImage) {
      ui::UIObjectAcc image(owner.unknown10, "IMG_blimg01");
      int ctrl = GfMenuObjUtil::getCtrlID(image.unknown10);
      if (ctrl != -1) {
        GfMenuObjUtil::stopCtrl(ctrl);
        image.setAlpha(0.0f);
      }
      if (previousBlade == 0) {
        m_menuObjBladeSet2->unknown338.unknown005();
        m_menuObjBladeSet2->unknown338.unknown002(&GfMenuObjBladeSet2::seqOpenImage);
        ui::UIObjectAcc(owner.unknown10, "IMG_blimg01").setAlpha(0.0f);
      }
    }
    GfMenuReference::setDriverVirtualBladeID(0);
    if (type != 2) {
      m_menuObjBladeSet2->unknown30->setDisp(true);
      for (int i = 0; i < 3; i++) {
        mm::mtl::FixStr<32> name;
        name.format("IMG_tfram@%02d", i + 1);
        ui::UIObjectAcc(acc.searchChild(name.c_str())).setImageIndex(0);
      }
      GfMenuObjOperationInfo::setDisp(true);
      GfMenuObjOperationInfo::add(handle, 0, 0, 0);
      GfMenuObjOperationInfo::setGuideText(0x1b, 0);
      GfMenuObjOperationInfo::setActionEnable(handle, 0xc, false);
      GfMenuObject::enableInput(handle);
      if (m_menuObjBladeSet2->unknown98 == 0) {
        GfMenuObjMainMenu2::openCharChange(acc.unknown10, 0, false);
      }
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1:
      if (m_menuObjBladeSet2->unknown38->getSize() != 0) {
        unknown164(handle, GfMenuTypes::unknown003_258);
        unknown003(owner.searchChild("LAY_bl_list"), GfMenuTypes::unknown003_257, 0, 0);
        GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
        GfMenuObjUtil::playSECommonDecide();
      }
      break;
    case 2:
      unknown164(handle, GfMenuTypes::unknown003_258);
      unknown003(owner.searchChild("LAY_main"), GfMenuTypes::unknown003_34, 0, 0);
      GfMenuReference::setDriverVirtualBladeSlot(0);
      GfMenuObjMainMenu2::disableCharChange();
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 0xd:
      m_menuObjBladeSet2->unknown94++;
      if (m_menuObjBladeSet2->unknown94 >= 3) {
        m_menuObjBladeSet2->unknown94 = 0;
      }
      refreshBladeInfo(owner, m_menuObjBladeSet2->unknown94);
      GfMenuObjUtil::playSE(0x1c);
      break;
    case 0xe: {
      u32 blade = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
      if (blade == 0) {
        break;
      }
      bool canRemove = GfMenuObjUtil::canRemoveBlade(blade, nullptr);
      int count = 0;
      for (u32 i = 0; i < m_menuObjBladeSet2->unknown28->getSize(); i++) {
        count += GfMenuObjUtil::isValidBlade(m_menuObjBladeSet2->unknown28->getContents(i).unknown00);
      }
      canRemove &= count != 1;
      m_menuObjBladeSet2->unknown60->reset();
      // The call is written in both arms: with one call after the branch the two constants become a select (1578 instructions against 1580).
      if (canRemove) {
        m_menuObjBladeSet2->unknown68 = 0x13;
        GfMenuObjCommonText::open(m_menuObjBladeSet2->unknown60, m_menuObjBladeSet2->unknown68, 0);
      } else {
        m_menuObjBladeSet2->unknown68 = 0x14;
        GfMenuObjCommonText::open(m_menuObjBladeSet2->unknown60, m_menuObjBladeSet2->unknown68, 0);
      }
      GfMenuObject::setCallContextEventHandler(m_menuObjBladeSet2->unknown60, handle);
      GfMenuObject::disableInput(handle);
      GfMenuObjOperationInfo::setDisp(false);
      break;
    }
    case 0x11:
      GfMenuObjSort::open(acc.unknown10, owner.searchChild("TXT_index_sort_label"), 1, m_menuObjBladeSet2->unknown90);
      GfMenuObject::disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      break;
    }
    break;
  case 0xd:
    if (event.unknown08 == 4 && event.unknown0c == 0) {
      m_menuObjBladeSet2->unknown338.unknown005();
      m_menuObjBladeSet2->unknown338.unknown002(&GfMenuObjBladeSet2::seqOpenImage);
      ui::UIObjectAcc(owner.unknown10, "IMG_blimg01").setAlpha(0.0f);
    }
    break;
  case 0x41:
    if (m_menuObjBladeSet2->unknown60 == nullptr || m_menuObjBladeSet2->unknown60->unknown0c != event.unknown08) {
      break;
    }
    if (isRemoveAccepted(event.unknown10_u16, m_menuObjBladeSet2->unknown68)) {
      RQ_SETUP_BLADE info;
      u32 driver = GfMenuReference::getReferenceDriverID(0);
      u32 blade = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
      makeSetupBlade_Remove(info, driver, blade);
      if (driver == 1 && GfDataBlade::getCreator(blade) != 1) {
        GfDataBlade::setEnableEngageRex(blade, false);
      }
      m_menuObjBladeSet2->m_GF_SCOM_HANDLE = SCOM_SET_BLADE::create(info);
      m_menuObjBladeSet2->unknowna0.unknown004(2);
      m_menuObjBladeSet2->unknowna0.unknown002(&GfMenuObjBladeSet2::seqReturnBlSlot);
      GfMenuObject::disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      m_menuObjBladeSet2->unknown88 = true;
      GfMenuObjOperationInfo::setActionEnable(handle, 0xe, false);
    } else {
      GfMenuObject::enableInput(handle);
      GfMenuObjOperationInfo::setDisp(true);
    }
    break;
  case 0x42:
    if (event.unknown08 == m_menuObjBladeSet2->unknown80->unknown0c) {
      GfMenuObject::enableInput(handle);
      GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    }
    break;
  case GfMenuTypes::unknown003_258:
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    GfMenuObject::disableInput(handle);
    break;
  case GfMenuTypes::unknown003_259: {
    u32 driver = GfMenuReference::getReferenceDriverID(0);
    GfMenuObjUtil::getDriverPartyID(driver);
    DataParamAcc param(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
    bool hasHomura = GfMenuObjUtil::hasHomura(driver);
    u32 selected = m_menuObjBladeSet2->unknown38->getContents(m_menuObjBladeSet2->unknown38->getIndex(false)).unknown00;
    SCOM_FIELD_VOICE::createEngage(selected);
    u32 blade = hasHomura && selected == BLADE_HIKARI ? BLADE_HOMURA : selected;
    u32 index = m_menuObjBladeSet2->unknown28->getIndex(false);
    int set = param.getBladeSet(false);
    if (set == 3) {
      set = GfDataBlade::getDriverSetID(BLADE_HOMURA);
    }
    int slot = set + index;
    if (slot >= GfMenuObjUtil::getBladeSlotMax()) {
      slot -= GfMenuObjUtil::getBladeSlotMax();
    }
    // Ruling 8: the end of the request is written out here, after the search and for event 0x41. A helper sending the command is not inlined with three callers (1446 instructions against 1580) and
    // one choosing the current blade of the request gives 1577.
    for (u32 found = 0; found < GfMenuObjUtil::getBladeSlotMax(); found++) {
      if (param.getBlade(found, false) == blade) {
        RQ_SETUP_BLADE info;
        for (u32 i = 0; i < 5; i++) {
          if (slot == i) {
            info.unknown04[i] = blade;
          } else if (found == i) {
            info.unknown04[i] = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
          } else {
            info.unknown04[i] = param.getBlade(i, false);
          }
          if (hasHomura && i < 3 && info.unknown04[i] == BLADE_HIKARI) {
            info.unknown04[i] = BLADE_HOMURA;
          }
        }
        if (info.unknown04[set] != 0) {
          slot = set;
        }
        info.unknown00 = driver;
        info.unknown02 = info.unknown04[slot];
        if (info.unknown02 == BLADE_HOMURA && GfDataBlade::isHikariCurrent()) {
          info.unknown02 = BLADE_HIKARI;
        }
        m_menuObjBladeSet2->m_GF_SCOM_HANDLE = SCOM_SET_BLADE::create(info);
        m_menuObjBladeSet2->unknowna0.unknown004(2);
        m_menuObjBladeSet2->unknowna0.unknown002(&GfMenuObjBladeSet2::seqReturnBlSlot);
        GfMenuObject::disableInput(handle);
        GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
        return;
      }
    }
    RQ_SETUP_BLADE info;
    for (u32 i = 0; i < 5; i++) {
      if (slot == i) {
        info.unknown04[i] = blade;
      } else {
        info.unknown04[i] = param.getBlade(i, false);
      }
      if (hasHomura && i < 3 && info.unknown04[i] == BLADE_HIKARI) {
        info.unknown04[i] = BLADE_HOMURA;
      }
    }
    if (info.unknown04[set] != 0) {
      slot = set;
    }
    info.unknown00 = driver;
    info.unknown02 = info.unknown04[slot];
    if (info.unknown02 == BLADE_HOMURA && GfDataBlade::isHikariCurrent()) {
      info.unknown02 = BLADE_HIKARI;
    }
    u32 setDriver = GfDataBlade::getSetDriver(blade);
    if (setDriver != 0) {
      SCOM_PARTY_ADD::removeBlade(setDriver, GfDataBlade::getDriverSetID(blade), true);
      // Two calls as in the game: `driver == 1` as the argument gives a cset (1576 instructions against 1580).
      if (driver == 1) {
        GfDataBlade::setEnableEngageRex(blade, true);
      } else {
        GfDataBlade::setEnableEngageRex(blade, false);
      }
      m_menuObjBladeSet2->unknowna0.unknown004(4);
    } else if (driver == 1 && GfGameManager::isRexAwakening() && GfDataBlade::getSetDriver(blade) != 1) {
      GfDataBlade::setEnableEngageRex(blade, true);
    }
    u32 current = m_menuObjBladeSet2->unknown28->getContents(m_menuObjBladeSet2->unknown28->getIndex(false)).unknown00;
    if (current != 0 && GfDataBlade::isEnableEngageRex(current)) {
      GfDataBlade::setEnableEngageRex(current, false);
    }
    m_menuObjBladeSet2->m_GF_SCOM_HANDLE = SCOM_SET_BLADE::create(info);
    m_menuObjBladeSet2->unknowna0.unknown004(2);
    m_menuObjBladeSet2->unknowna0.unknown002(&GfMenuObjBladeSet2::seqReturnBlSlot);
    GfMenuObject::disableInput(handle);
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    break;
  }
  case 0x140:
    GfMenuReference::setReferenceDriverID(0, event.unknown08);
    unknown158(handle, GfMenuTypes::unknown003_257, 2, 0.0f);
    break;
  case 0x148:
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    if (m_menuObjBladeSet2->unknown90 != event.unknown08) {
      u32 sortId = GfMenuObjSort::getSortID(1, event.unknown08);
      if ((sortId & 0xfffe) == 4) {
        m_menuObjBladeSet2->unknown38->sort(sortId, true);
      } else {
        m_menuObjBladeSet2->unknown38->sort(sortId, false);
      }
      m_menuObjBladeSet2->unknown90 = event.unknown08;
      m_menuObjBladeSet2->refreshBladeList();
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBladeSet2::sendEvent(u32 handle, u32 type, u32 param, f32 delay) { unknown140(handle, type, param, delay); }

int GfMenuObjBladeSet2::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::unknown002(handle);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjBladeSet2::setFadeOut(u32 handle) {
  int ctrl = GfMenuObjUtil::unknown003(handle);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjBladeSet2::setupBldeSlot(ui::UIObjectAcc &acc, const GfMenuBladeList *list) {
  mm::mtl::FixStr<32> name;
  GfMenuAdapterManager::beginAddAfter();
  for (int i = 0; i < 3; i++) {
    name.format("IMG_tface@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 3, list, i, false);
    name.format("IMG_twpnicon@%02d", i + 1);
    GfMenuCharDataAdapter *weapon = GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x29, list, i, false);
    if (weapon != nullptr) {
      name.format("IMG_twpnicon_base@%02d", i + 1);
      weapon->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("IMG_telemicon@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x2a, list, i, false);
    name.format("IMG_trole_icon@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x42, list, i, false);
  }
  for (int i = 0; i < 3; i++) {
    name.format("TXT_dr_class_name@%02d", i + 1);
    ui::UIObjectAcc className(acc.unknown10, name.c_str());
    GfMenuCharDataAdapter *driver = GfMenuCharDataAdapter::createFromReferenceDriver(className.unknown10, 0x25, 0, true);
    if (driver != nullptr) {
      driver->unknown80 = i;
      driver->unknown79 = true;
    }
    name.format("IMG_dr_class_eff_lv@%02d", i + 1);
    driver = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.c_str()), 0x27, 0, true);
    if (driver != nullptr) {
      driver->unknown80 = i;
      driver->unknown79 = true;
    }
    name.format("IMG_dr_class_empty@%02d", i + 1);
    GfMenuObjUtil::createSyncPlugin(acc.searchChild(name.c_str()), className.unknown10, 0x40);
  }
  GfMenuAdapterManager::endAddAfter();
  GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("IMG_drimg01"), 0x1c, 0, false);
  GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_blimg01"), 0x36, 0, false);
  {
    ui::UIObjectAcc image(acc.searchChild("IMG_blimg01"));
    image.setStreamImage2nd();
  }
  GfMenuObject::addNumberEventCondition(acc.unknown10, "IMG_blimg01", 0, 0);
}

void GfMenuObjBladeSet2::setupBldeList(ui::UIObjectAcc &acc, const GfMenuBladeList *list, GfMenuBladeList *slotList) {
  GfMenuAdapterManager::beginAddAfter();
  mm::mtl::FixStr<32> name;
  for (int i = 0; i < 15; i++) {
    name.format("IMG_face@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 3, list, i, false);
    name.format("IMG_wpnicon@%02d", i + 1);
    GfMenuCharDataAdapter *weapon = GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x29, list, i, false);
    if (weapon != nullptr) {
      name.format("IMG_wpnicon_base@%02d", i + 1);
      weapon->unknown24 = acc.searchChild(name.c_str());
    }
    name.format("IMG_elemicon@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x2a, list, i, false);
    name.format("IMG_role_icon@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x42, list, i, false);
    name.format("LAY_mericon@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x53, list, i, true);
    name.format("IMG_face@%02d", i + 1);
    GfMenuCharDataAdapter::createFromBladeList(acc.searchChild(name.c_str()), 0x4a, list, i, true)->setSlotList(slotList);
  }
  GfMenuAdapterManager::endAddAfter();
}

void GfMenuObjBladeSet2::setupDriverList(ui::UIObjectAcc &acc, const GfMenuDriverList *list) {
  mm::mtl::FixStr<32> name;
  for (int i = 0; i < 5; i++) {
    name.format("IMG_dr_sface@%02d", i + 1);
    GfMenuCharDataAdapter *face = GfMenuCharDataAdapter::createFromDriverList(acc.searchChild(name.c_str()), 3, list, i, false);
    name.format("LAY_dr_slface@%02d", i + 1);
    if (face != nullptr) {
      face->unknown24 = acc.searchChild(name.c_str());
    }
  }
}

bool GfMenuObjBladeSet2::checkBladeSet(u32 blade, GfMenuBladeList *list) {
  u32 index = list->getIndex(false);
  if (list->getContents(list->getIndex(false)).unknown00 != 0) {
    for (u32 i = 0; i < list->getSize(); i++) {
      if (list->getContents(i).unknown00 == blade && index != i) {
        return true;
      }
    }
  }
  for (u32 i = 0; i < list->getSize(); i++) {
    if (list->getContents(i).unknown00 == blade) {
      return false;
    }
  }
  return true;
}

bool GfMenuObjBladeSet2::seqOpenImage() {
  ui::UIObjectAcc image(unknown18, "IMG_blimg01");
  bool isEnd;
  if (!image.isStreaming()) {
    {
      ui::UIObjectAcc list(unknown18, "LAY_bl_list");
      u32 blade = GfMenuReference::getReferenceBladeID(0);
      list.setLayout(image.unknown10, "blade");
      isEnd = true;
      GfMenuObjUtil::ImageParam param;
      if (GfMenuObjUtil::getImageParam(1, blade, param, 1)) {
        mm::Vec2 scale;
        image.getScale(scale);
        scale.x = param.unknown04 * scale.x;
        scale.y = param.unknown04 * scale.y;
        image.setScale(scale);
        GfMenuObjUtil::addPos(image.unknown10, param.unknown00, param.unknown02);
      }
    }
    image.setAlpha(1.0f);
    GfMenuObjUtil::CtrlParam ctrl;
    ctrl.unknown004("fade_in_r");
    ctrl.unknown14 = 8;
    ctrl.unknown11 = true;
    GfMenuObjUtil::startCtrl(image.unknown10, ctrl, nullptr);
    image.setAlpha(0.0f);
  } else {
    image.setAlpha(0.0f);
    isEnd = false;
  }
  return isEnd;
}

void GfMenuObjBladeSet2::makeSetupBlade_Remove(RQ_SETUP_BLADE &info, u32 driver, u32 blade) {
  GfMenuObjUtil::getDriverPartyID(driver);
  bool hasHomura = GfMenuObjUtil::hasHomura(driver);
  DataParamAcc acc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  int set = acc.getBladeSet(false);
  if (set == 3) {
    set = GfDataBlade::getDriverSetID(BLADE_HOMURA);
  }
  if (acc.getBlade(-1, false) == blade) {
    do {
      if (set + 1 < static_cast<int>(GfMenuObjUtil::getBladeSlotMax())) {
        set = set + 1;
      } else {
        set = 0;
      }
    } while (acc.getBlade(set, false) == 0);
  }
  int slot = set;
  if (acc.getBlade(set, false) == BLADE_HOMURA) {
    if (GfDataBlade::isHikariCurrent()) {
      slot = 3;
    }
  }
  u32 removed = blade;
  if (blade == BLADE_HIKARI && hasHomura) {
    removed = BLADE_HOMURA;
  }
  for (u32 i = 0; i < 5; i++) {
    if (acc.getBlade(i, false) != removed) {
      info.unknown04[i] = acc.getBlade(i, false);
    } else {
      info.unknown04[i] = 0;
    }
  }
  info.unknown00 = driver;
  info.unknown02 = info.unknown04[slot];
}

void GfMenuObjBladeSet2::setCloseToFSClose() {
  unknown001 value;
  value.unknown00 = 2;
  GfMenuTypes::Param layerParam;
  layerParam.set(value);
  GfMenuFullScreen::registLayerParam(getMenuLayerID(unknown002), layerParam);
}

void GfMenuObjBladeSet2::setCloseToReturn() {
  unknown001 value;
  value.unknown00 = 1;
  GfMenuTypes::Param layerParam;
  layerParam.set(value);
  GfMenuFullScreen::registLayerParam(getMenuLayerID(unknown002), layerParam);
}

void GfMenuObjBladeSet2::setupMain(ui::UIObjectAcc &acc) {
  GfMenuObjUtil::setChildIcon(acc.unknown10, "IMG_l_button", 0x14);
  GfMenuObjUtil::setChildIcon(acc.unknown10, "IMG_r_button", 0x15);
  GfMenuObjUtil::setChildIcon(acc.unknown10, "IMG_release_button", 10);
}

void GfMenuObjBladeSet2::createDriverList(u32, GfMenuDriverList *list) {
  GfMenuDriverList::PartySetup setup;
  setup.unknown18 = false;
  setup.unknown14 = GfPartySelect::LIST_TYPE_UNKNOWN_0;
  setup.m_setupParam.unknown08 = 5;
  list->setupFromParty(setup);
}

bool GfMenuObjBladeSet2::checkInSlot(u32 blade, GfMenuBladeList *list) {
  for (u32 i = 0; i < list->getSize(); i++) {
    if (list->getContents(i).unknown00 == blade) {
      return true;
    }
  }
  return false;
}

void GfMenuObjBladeSet2::refreshBladeSlot(GfMenuBladeList *list) {
  u32 driver = GfMenuReference::getReferenceDriverID(0);
  GfMenuBladeList::DriverSetup setup;
  setup.unknown1c = true;
  setup.unknown1d = false;
  setup.unknown1e = false;
  setup.unknown14 = 1;
  setup.unknown18 = driver;
  setup.m_setupParam.unknown08 = GfMenuObjUtil::getBladeSlotMax();
  list->setupFromDriver(setup);
  while (list->getSize() < 3) {
    MenuBladeInfo info = {};
    info.unknown04 = driver;
    list->addContents(info);
  }
}

void GfMenuObjBladeSet2::createBladeList(u32 driver, GfMenuBladeList *list) {
  list->clear();
  GfMenuBladeList::DriverSetup setup;
  setup.unknown14 = 0;
  setup.unknown18 = driver;
  setup.unknown1d = true;
  setup.m_setupParam.unknown08 = 3;
  setup.m_setupParam.unknown0c = 5;
  list->setupFromDriver(setup);
  u32 sortId = GfMenuObjSort::getSortID(1, unknown90);
  if (sortId == 4 || sortId == 5) {
    list->sort(sortId, true);
  } else {
    list->sort(sortId, false);
  }
}

void GfMenuObjBladeSet2::refreshBladeList() {
  if (unknown9c != 0) {
    unknown38->updateOwner();
    ui::UIObjectAcc acc(unknown18, "LAY_bl_facelayout");
    mm::mtl::FixStr<32> name;
    int driver = GfMenuReference::getReferenceDriverID(0);
    for (u32 i = 0; i < unknown9c; i++) {
      int blade = unknown38->getContents(unknown38->getPageIndex(i)).unknown00;
      name.format("IMG_fadeselect@%02d", i + 1);
      int setDriver = GfDataBlade::getSetDriver(unknown38->getContents(unknown38->getPageIndex(i)).unknown00);
      bool isDisp = setDriver == driver;
      if (isDisp && blade == BLADE_HIKARI) {
        if (GfDataBlade::isActivateDriver(BLADE_HOMURA)) {
          isDisp = GfDataBlade::getDriverSetID(BLADE_HOMURA) != -1;
        }
      }
      acc.setDispChild(isDisp, name.c_str());
    }
  }
}

bool GfMenuObjBladeSet2::seqWaitCommand() { return !GfReqSmallCom::get()->isValid(m_GF_SCOM_HANDLE); }

bool GfMenuObjBladeSet2::seqReturnBlSlot() {
  ui::UIObjectAcc acc(unknown18, "LAY_dr_team");
  unknown003(acc.unknown10, 0x101, 1, 0);
  refreshBladeList();
  return true;
}

} // namespace gf

template bool gf::GfMenuSequence<gf::GfMenuObjBladeSet2, 8>::wait();
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjBladeSet2, 8>>(const mm::mtl::Delegate<bool()> *);
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjBladeSet2>(const mm::mtl::Delegate<bool()> *);
