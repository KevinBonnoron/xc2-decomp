#include "gf/menu/object/gf_menu_obj_dr_equip2.h"

#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_item_handle.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_item_util.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_item.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_driver_list.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_cmn_status.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/util/gf_equip_util.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x63;

GfMenuObjDrEquip2::GfMenuObjDrEquip2(u32 handle)
    : GfMenuObject(handle), unknown24(0), unknown28(false), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr), unknown50(nullptr), unknown60(nullptr),
      m_menuDriverList(nullptr), unknown70(nullptr), unknown7c(0) {
  unknown70 = GfMenuCallContext::create();
}

GfMenuObjDrEquip2::~GfMenuObjDrEquip2() {
  mm::mtl::safeRelease(unknown70);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknown48);
  mm::mtl::safeRelease(unknown50);
  unknown58 = nullptr;
  mm::mtl::safeRelease(unknown60);
  mm::mtl::safeRelease(m_menuDriverList);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
}

void GfMenuObjDrEquip2::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 130, 136, 140 and 144 as in the original file: it is the line argument of operator new.
#line 130
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  unknown173(main, mainListener);
  attachExternalCall(unknown001, main);
  u32 slot = acc.searchChild("LAY_equip_slot");
#line 136
  SlotListener *slotListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SlotListener(this);
  unknown173(slot, slotListener);
  u32 list = acc.searchChild("LAY_item_list");
#line 140
  ItemListListener *itemListListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemListListener(this);
  unknown173(list, itemListListener);
  u32 equip = acc.searchChild("LAY_equip");
#line 144
  EquipItemListener *equipItemListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) EquipItemListener(this);
  unknown173(equip, equipItemListener);
  unknown24 = 0;
  ui::UISelectObjList::CreateParam param;
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown48 = ui::UISelectObjList::create(param);
  unknown40 = GfMenuItemList::create();
  unknown30 = GfMenuItemList::create();
  ui::UIListInfoBase::SetupParam itemParam;
  itemParam.unknown08 = 2;
  unknown30->setup(getAllocator(ALLOCATOR_UNKNOWN_0), itemParam);
  unknown58 = GfMenuReferenceItem::unknown001();
  m_menuDriverList = GfMenuDriverList::create();
  GfMenuDriverList::PartySetup setup;
  setup.m_setupParam.unknown08 = 1;
  setup.unknown18 = false;
  setup.unknown14 = GfPartySelect::LIST_TYPE_UNKNOWN_2;
  m_menuDriverList->setupFromParty(setup);
  unknown60 = GfMenuCallContext::create();
  disableInput(acc.searchChild("LAY_equip_slot"));
  disableInput(acc.searchChild("LAY_item_list"));
  GfMenuObject::initialize();
}

void GfMenuObjDrEquip2::finalize() { GfMenuObject::finalize(); }

void GfMenuObjDrEquip2::update() { GfMenuObject::update(); }

void GfMenuObjDrEquip2::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

int GfMenuObjDrEquip2::setFadeIn(u32 handle, u32 type) {
  int ctrl = -1;
  if (type == 0) {
    ctrl = GfMenuObjUtil::unknown002(handle);
  } else if (type == 1) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_in_l_early");
    param.unknown04 = 1;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
  }
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjDrEquip2::setFadeOut(u32 handle, u32 type) {
  int ctrl = -1;
  if (type == 0) {
    ctrl = GfMenuObjUtil::unknown003(handle);
  } else if (type == 1) {
    GfMenuObjUtil::CtrlParam param;
    param.unknown004("fade_out_l_early");
    param.unknown14 = 10;
    param.unknown04 = 2;
    ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
  }
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjDrEquip2::updateEquipItemList(GfMenuItemList *list, u32 driverIndex) {
  u32 driver = GfMenuReference::getReferenceDriverID(driverIndex);
  list->clear();
  for (u32 slot = 0; slot < 2; slot++) {
    MenuItemInfo info;
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_2;
    info.unknown04 = GfEquipUtil::getEquipDriverAcce(driver, slot);
    info.unknown08 = info.unknown04 != 0;
    list->addContents(info);
  }
}

void GfMenuObjDrEquip2::setupSlot(ui::UIObjectAcc &acc, GfMenuItemList *list, u32 driverIndex) {
  updateEquipItemList(list, driverIndex);
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < 2; i++) {
    name.format("IMG_slot_icon@%02d", i + 1);
    GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 2, list, i, false);
  }
  for (u32 i = 0; i < 2; i++) {
    name.format("IMG_slot_select@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("IMG_slot_hold@%02d", i + 1);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
}

void GfMenuObjDrEquip2::setupItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *objects) {
  objects->pickupObject(acc.unknown10, "LAY_item@%02d", 1);
  if (objects->getSize() != 0 && list != nullptr) {
    GfMenuItemList::ItemBoxSetup setup;
    setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_2;
    setup.unknown28 = false;
    setup.m_setupParam.unknown08 = objects->getSize();
    setup.m_setupParam.unknown10 = true;
    list->setupFromBox(setup);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < objects->getSize(); i++) {
      name.format("IMG_item_tag_icon@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 2, list, i, false);
      name.format("TXT_item_tag@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, false);
      name.format("IMG_item_rarity@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 7, list, i, false);
      name.format("IMG_item_tag_select@%02d", i + 1);
      GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    }
    GfMenuItemAdapter::createFromList(acc.searchChild("TXT_item_list_info"), 9, list, -1, false);
  }
}

void GfMenuObjDrEquip2::setupEquipItem(ui::UIObjectAcc &acc, GfMenuItemList *list) {
  GfMenuItemAdapter::createFromList(acc.searchChild("TXT_equip_item_tag"), 0, list, -1, false);
  GfMenuItemAdapter::createFromList(acc.searchChild("TXT_equip_item_info"), 9, list, -1, false);
  GfMenuItemAdapter::createFromList(acc.searchChild("IMG_equip_item_reality_icon"), 7, list, -1, false);
}

void GfMenuObjDrEquip2::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrEquip2->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(true);
    setFadeIn(handle, 1);
    break;
  case 3:
    if (event.unknown08 == 1) {
      sendOpenEvent(acc.searchChild("LAY_equip_slot"), 0, 0.0f);
    } else if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
      GfMenuObjCharSelect::returnSubMenu();
      GfMenuObject::returnFSSubLayer(m_menuObjDrEquip2);
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    setFadeOut(handle, 1);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjDrEquip2::EquipItemListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrEquip2->unknown18);
  ui::UIObjectAcc acc(handle);
  if (event.unknown00 == 1) {
    setupEquipItem(acc, m_menuObjDrEquip2->unknown30);
  } else {
    ui::UIObjectListener::reciveEvent(event, handle);
  }
}

void GfMenuObjDrEquip2::refreshItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *objects, GfMenuDriverList *, u32 driverIndex, u32 slot) {
  u32 driver = GfMenuReference::getReferenceDriverID(driverIndex);
  for (u32 i = 0; i < objects->getSize(); i++) {
    MenuItemInfo &info = list->getContents(list->getPageIndex(i));
    mm::mtl::FixStr<32> name;
    u32 user = GfMenuItemUtil::searchEquipAcc(info.unknown04, info.m_itemHandle, nullptr);
    bool isUsed = user != 0;
    name.format("TXT_item_qeuip_driver@%02d", i + 1);
    ui::UIObjectAcc use(acc.searchChild(name.c_str()));
    use.setDisp(isUsed);
    // `> 0` here and `!= 0` above: with the same test twice the compiler weighs this branch otherwise and two hoisted addresses change registers (7 rows).
    if (user > 0) {
      DataParamAcc userAcc(OBJECT_TYPE_PC, user, GIMMICK_TYPE_UNKNOWN_0);
      use.setText(GfMenuObjUtil::getName(userAcc));
      GfMenuObjUtil::setColMulandAdd(use.unknown10, user == driver ? "txt_normal" : "txt_disable");
    }
    name.format("TXT_item_tag@%02d", i + 1);
    ui::UIObjectAcc tag(acc.searchChild(name.c_str()));
    u32 result = GfMenuItemUtil::canEquipAcc(info.unknown04, info.m_itemHandle, driver, slot);
    if (result == 1 || result == 3 || result == 4) {
      GfMenuObjUtil::setColMulandAdd(tag.unknown10, "txt_disable");
    } else {
      tag.loadDefColor();
    }
  }
}

bool GfMenuObjDrEquip2::removeItem(ui::UIObjectAcc &acc, GfMenuItemList *equipList, GfMenuItemList *list, ui::UISelectObjList *objects, GfMenuDriverList *drivers, u32 driverIndex, u32 driver,
                                   u32 slot, GfMenuCallContext *context) {
  GfEquipUtil::equipDriverAcce(driver, slot, 0, GfItemHandle(0));
  if (equipList != nullptr && slot < equipList->contents.size()) {
    MenuItemInfo &info = equipList->contents[slot];
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_2;
    info.unknown04 = 0;
    info.unknown08 = 0;
    info.m_itemHandle = GfItemHandle(0);
  }
  refreshItemList(acc, list, objects, drivers, driverIndex, slot);
  return true;
}

void GfMenuObjDrEquip2::SlotListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrEquip2->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupSlot(acc, m_menuObjDrEquip2->unknown30, m_menuObjDrEquip2->unknown24);
    GfMenuReference::setDriverVirtualEquipAccSlot(0);
    break;
  case 6: {
    u32 index = event.unknown08;
    int previous = event.unknown0c;
    mm::mtl::FixStr<32> name;
    m_menuObjDrEquip2->unknown30->setIndex(index);
    u32 selected = m_menuObjDrEquip2->unknown30->getIndex(true);
    if (previous >= 0) {
      name.format("IMG_slot_select@%02d", previous + 1);
      ui::UIObjectAcc old(acc.searchChild(name.c_str()));
      old.stopAnimation();
      old.setDisp(false);
    }
    name.format("IMG_slot_select@%02d", index + 1);
    ui::UIObjectAcc current(acc.searchChild(name.c_str()));
    current.setDisp(true);
    current.startAnimation("loop", false);
    GfMenuReference::setDriverVirtualEquipAccSlot(index);
    GfMenuItemList *equipList = m_menuObjDrEquip2->unknown30;
    GfMenuObjOperationInfo::setActionEnable(handle, 9, equipList->getContents(equipList->getIndex(false)).unknown04 != 0);
    refreshItemList(owner, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, selected);
    if (previous != -1 && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
      if (m_menuObjDrEquip2->unknown40->getSize() != 0) {
        unknown164(handle, 0x102);
        unknown163(owner.searchChild("LAY_item_list"), 0x101, 0);
        GfMenuObjMainMenu2::closeCharChange();
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
      break;
    }
    case 2:
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      unknown164(owner.searchChild("LAY_main"), 0x22);
      disableInput(handle);
      GfMenuObjMainMenu2::disableCharChange();
      GfMenuReference::setDriverVirtualEquipAccSlot(0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 9: {
      m_menuObjDrEquip2->unknown78 = 1;
      u32 driver = GfMenuReference::getReferenceDriverID(m_menuObjDrEquip2->unknown24);
      u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
      if (GfEquipUtil::getEquipDriverAcce(driver, slot) != 0) {
        removeItem(owner,
                   m_menuObjDrEquip2->unknown30,
                   m_menuObjDrEquip2->unknown40,
                   m_menuObjDrEquip2->unknown48,
                   m_menuObjDrEquip2->m_menuDriverList,
                   m_menuObjDrEquip2->unknown24,
                   driver,
                   slot,
                   m_menuObjDrEquip2->unknown60);
        GfMenuObjOperationInfo::setActionEnable(handle, 9, false);
        GfMenuObjUtil::playSE(17);
      }
      break;
    }
    case 18:
      GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::swapDrStatus());
      break;
    }
    break;
  case 0x21:
    GfMenuObjMainMenu2::setSubIndexText(5);
    resetInputSelection(handle);
    setupInputSelection(handle, 0, 2);
    unknown164(handle, 0x101);
    break;
  case 0x42:
    if (event.unknown08 == m_menuObjDrEquip2->unknown70->unknown0c) {
      enableInput(handle);
      GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    }
    break;
  case 0x101: {
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuItemList *equipList = m_menuObjDrEquip2->unknown30;
    GfMenuObjOperationInfo::setActionEnable(handle, 9, equipList->getContents(equipList->getIndex(false)).unknown04 != 0);
    GfMenuObjOperationInfo::setGuideText(29, 0);
    GfMenuObjMainMenu2::openCharChange(acc.unknown10, 0, false);
    enableInput(handle);
    GfMenuReference::setDriverVirtualEquipAcc(0);
    break;
  }
  case 0x102:
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    disableInput(handle);
    break;
  case 0x140: {
    u32 id = event.unknown08;
    GfMenuReference::setReferenceDriverID(m_menuObjDrEquip2->unknown24, id);
    {
      mm::mtl::FixStr<32> name;
      name.format("IMG_slot_select@%02d", m_menuObjDrEquip2->unknown30->getIndex(true) + 1);
      ui::UIObjectAcc select(acc.searchChild(name.c_str()));
      select.stopAnimation();
      select.setDisp(false);
    }
    updateEquipItemList(m_menuObjDrEquip2->unknown30, m_menuObjDrEquip2->unknown24);
    u32 selected = m_menuObjDrEquip2->unknown30->getIndex(true);
    refreshItemList(owner, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, selected);
    resetInputSelection(handle);
    setupInputSelection(handle, 0, m_menuObjDrEquip2->unknown30->getSize());
    GfMenuObjCharSelect::execCharPosScale(0);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// The test of the 0x41 event shared by the listeners (see gf_menu_obj_bl_kizuna_ring.cpp for the forms measured). User here: ItemListListener::reciveEvent (0x71004559a4, 857 instructions); written in
// the condition, 2 blocks differ, and 4 with the operands the other way round.
static bool isDecideEventOfCall(u32 flag, u32 param, u32 call) { return flag == 0 && param == call; }

void GfMenuObjDrEquip2::ItemListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjDrEquip2->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48);
    GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_item_list_scroll_bar"), m_menuObjDrEquip2->unknown40, "IMG_item_list_scroll_base", true);
    unknown164(handle, 0x102);
    u32 selected = m_menuObjDrEquip2->unknown30->getIndex(true);
    refreshItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, selected);
    u16 sort = GfMenuObjSort::getSortID(2, 0);
    GfMenuObjSort::setSortLabelText(sort, owner.searchChild("TXT_item_sort_label"));
    m_menuObjDrEquip2->unknown7c = 0;
    m_menuObjDrEquip2->unknown40->sort(sort, false);
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    int previous = event.unknown0c;
    u32 old = m_menuObjDrEquip2->unknown40->getIndex(true);
    m_menuObjDrEquip2->unknown40->setIndex(index);
    u32 selected = m_menuObjDrEquip2->unknown40->getIndex(true);
    GfMenuReference::getReferenceDriverID(m_menuObjDrEquip2->unknown24);
    m_menuObjDrEquip2->unknown58->setMenuItemInfo(m_menuObjDrEquip2->unknown40->getContents(m_menuObjDrEquip2->unknown40->getIndex(false)));
    mm::mtl::FixStr<32> name;
    if (previous != -1) {
      name.format("IMG_item_tag_select@%02d", old + 1);
      acc.setDispChild(false, name.c_str());
    }
    name.format("IMG_item_tag_select@%02d", selected + 1);
    acc.setDispChild(true, name.c_str());
    u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
    refreshItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, slot);
    GfMenuItemList *itemList = m_menuObjDrEquip2->unknown40;
    GfMenuReference::setDriverVirtualEquipAcc(itemList->getContents(itemList->getIndex(false)).unknown04);
    if (previous != -1 && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8: {
    u32 driver = GfMenuReference::getReferenceDriverID(m_menuObjDrEquip2->unknown24);
    switch (event.unknown0c) {
    case 1: {
      MenuItemInfo &info = m_menuObjDrEquip2->unknown40->getContents(m_menuObjDrEquip2->unknown40->getIndex(false));
      u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
      u32 result = GfMenuItemUtil::canEquipAcc(info.unknown04, info.m_itemHandle, driver, slot);
      switch (result) {
      case 0: {
        m_menuObjDrEquip2->unknown78 = 2;
        removeItem(acc,
                   m_menuObjDrEquip2->unknown30,
                   m_menuObjDrEquip2->unknown40,
                   m_menuObjDrEquip2->unknown48,
                   m_menuObjDrEquip2->m_menuDriverList,
                   m_menuObjDrEquip2->unknown24,
                   driver,
                   slot,
                   m_menuObjDrEquip2->unknown60);
        GfEquipUtil::equipDriverAcce(driver, slot, info.unknown04, info.m_itemHandle);
        GfMenuObjUtil::playSE(17);
        MenuItemInfo equipped;
        equipped.unknown00 = info.unknown00;
        equipped.unknown04 = info.unknown04;
        equipped.unknown08 = 1;
        equipped.unknown0a = info.unknown0a;
        equipped.m_itemHandle = info.m_itemHandle;
        GfMenuItemList *equipList = m_menuObjDrEquip2->unknown30;
        u32 index = equipList->getIndex(false);
        if (index < equipList->contents.size()) {
          equipList->contents[index] = equipped;
        }
        refreshItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, slot);
        unknown164(handle, 0x102);
        unknown163(owner.searchChild("LAY_equip_slot"), 0x101, 0);
        GfMenuObjOperationInfo::setActionEnable(owner.searchChild("LAY_equip_slot"), 9, true);
        break;
      }
      case 2:
        m_menuObjDrEquip2->unknown78 = 3;
        m_menuObjDrEquip2->unknown60->reset();
        GfMenuObjCommonText::open(m_menuObjDrEquip2->unknown60, 0xab, 0);
        GfMenuObject::setCallContextEventHandler(m_menuObjDrEquip2->unknown60, handle);
        break;
      default: {
        u32 window = GfMenuItemUtil::getEquipErrorCmnWindowID(result);
        if (window != 0) {
          m_menuObjDrEquip2->unknown78 = 0;
          m_menuObjDrEquip2->unknown60->reset();
          GfMenuObjCommonText::openError(m_menuObjDrEquip2->unknown60, window, 0);
          GfMenuObjUtil::playSECommon(2);
        }
        break;
      }
      }
      break;
    }
    case 2:
      unknown164(handle, 0x102);
      unknown163(owner.searchChild("LAY_equip_slot"), 0x101, 0);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 17:
      GfMenuObjSort::open(acc.unknown10, owner.searchChild("TXT_item_sort_label"), 2, m_menuObjDrEquip2->unknown7c);
      disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      break;
    case 18:
      GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::swapDrStatus());
      break;
    }
    break;
  }
  case 0x21:
    break;
  case 0x41: {
    if (isDecideEventOfCall(event.unknown10_u16, m_menuObjDrEquip2->unknown60->unknown0c, event.unknown08)) {
      u32 driver = GfMenuReference::getReferenceDriverID(m_menuObjDrEquip2->unknown24);
      MenuItemInfo &info = m_menuObjDrEquip2->unknown40->getContents(m_menuObjDrEquip2->unknown40->getIndex(false));
      if (m_menuObjDrEquip2->unknown78 == 3) {
        u32 equipSlot;
        u32 user = GfMenuItemUtil::searchEquipAcc(info.unknown04, info.m_itemHandle, &equipSlot);
        u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
        if (user != 0) {
          removeItem(acc,
                     nullptr,
                     m_menuObjDrEquip2->unknown40,
                     m_menuObjDrEquip2->unknown48,
                     m_menuObjDrEquip2->m_menuDriverList,
                     m_menuObjDrEquip2->unknown24,
                     user,
                     equipSlot,
                     m_menuObjDrEquip2->unknown60);
          removeItem(acc,
                     m_menuObjDrEquip2->unknown30,
                     m_menuObjDrEquip2->unknown40,
                     m_menuObjDrEquip2->unknown48,
                     m_menuObjDrEquip2->m_menuDriverList,
                     m_menuObjDrEquip2->unknown24,
                     driver,
                     slot,
                     m_menuObjDrEquip2->unknown60);
          GfEquipUtil::equipDriverAcce(driver, slot, info.unknown04, info.m_itemHandle);
          GfMenuObjUtil::playSE(17);
          MenuItemInfo equipped;
          equipped.unknown00 = info.unknown00;
          equipped.unknown04 = info.unknown04;
          equipped.unknown08 = 1;
          equipped.unknown0a = info.unknown0a;
          equipped.m_itemHandle = info.m_itemHandle;
          GfMenuItemList *equipList = m_menuObjDrEquip2->unknown30;
          u32 index = equipList->getIndex(false);
          if (index < equipList->contents.size()) {
            equipList->contents[index] = equipped;
          }
          refreshItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, slot);
        }
      }
    }
    break;
  }
  case 0x101: {
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::isOpenDrStatus());
    GfMenuObjOperationInfo::setGuideText(12, 0);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < m_menuObjDrEquip2->unknown48->getSize(); i++) {
      name.format("IMG_item_tag_select@%02d", i + 1);
      acc.setDispChild(i == m_menuObjDrEquip2->unknown40->getIndex(true), name.c_str());
    }
    {
      mm::mtl::FixStr<32> hold;
      hold.format("IMG_slot_hold@%02d", m_menuObjDrEquip2->unknown30->getIndex(true) + 1);
      ui::UIObjectAcc slot(owner.searchChild(hold.c_str()));
      slot.setDisp(true);
      slot.startAnimation("loop", false);
    }
    resetInputSelection(handle);
    setupInputSelectionFromList(handle, *m_menuObjDrEquip2->unknown40);
    enableInput(handle);
    break;
  }
  case 0x102: {
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < m_menuObjDrEquip2->unknown48->getSize(); i++) {
      name.format("IMG_item_tag_select@%02d", i + 1);
      acc.setDispChild(false, name.c_str());
    }
    {
      mm::mtl::FixStr<32> hold;
      hold.format("IMG_slot_hold@%02d", m_menuObjDrEquip2->unknown30->getIndex(true) + 1);
      ui::UIObjectAcc slot(owner.searchChild(hold.c_str()));
      slot.stopAnimation();
      slot.setDisp(false);
    }
    disableInput(handle);
    break;
  }
  case 0x148:
    enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    if (m_menuObjDrEquip2->unknown7c != event.unknown08) {
      u16 sort = GfMenuObjSort::getSortID(2, event.unknown08);
      u32 slot = m_menuObjDrEquip2->unknown30->getIndex(true);
      m_menuObjDrEquip2->unknown40->sort(sort, false);
      m_menuObjDrEquip2->unknown7c = event.unknown08;
      refreshItemList(acc, m_menuObjDrEquip2->unknown40, m_menuObjDrEquip2->unknown48, m_menuObjDrEquip2->m_menuDriverList, m_menuObjDrEquip2->unknown24, slot);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
