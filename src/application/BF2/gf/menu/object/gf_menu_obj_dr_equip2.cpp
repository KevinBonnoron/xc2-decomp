#include "gf/menu/object/gf_menu_obj_dr_equip2.h"

#include "gf/data/gf_data_item.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_item.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_driver_list.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/util/gf_equip_util.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"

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
} // namespace gf
