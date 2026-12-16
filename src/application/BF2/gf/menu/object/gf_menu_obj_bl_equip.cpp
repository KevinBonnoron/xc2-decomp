#include "gf/menu/object/gf_menu_obj_bl_equip.h"

#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_item_handle.h"
#include "gf/data/gf_object_type.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_adapter_manager.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_item_util.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_cmn_status.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "gf/util/gf_equip_util.h"
#include "gf/util/gf_item_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "ui/ctrl/ui_ctrl_cursor_select.h"
#include "ui/event/ui_event_data.h"
#include "ui/event/ui_event_manager.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/plugin/ui_object_scroll_bar_plugin.h"
#include "ui/ui_manager.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"

namespace gf {

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x69;

GfMenuObjBlEquip::GfMenuObjBlEquip(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr), unknown58(nullptr), unknown60(0) {
  unknown58 = GfMenuCallContext::create();
}

GfMenuObjBlEquip::~GfMenuObjBlEquip() {
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown58);
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(unknown48);
}

void GfMenuObjBlEquip::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 129 as in the original file: it is the line argument of operator new.
#line 129
  MainListener *mainListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  mainListener->addRef();
  ui::UIEventManager::get()->registObjectListener(main, mainListener);
  if (mainListener != nullptr) {
    mainListener->release();
  }
  attachExternalCall(unknown001, main);
  u32 slot = acc.searchChild("LAY_eqpac_slot");
// __LINE__ must be 134 as in the original file: it is the line argument of operator new.
#line 134
  SlotListener *slotListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) SlotListener(this);
  slotListener->addRef();
  ui::UIEventManager::get()->registObjectListener(slot, slotListener);
  if (slotListener != nullptr) {
    slotListener->release();
  }
  u32 list = acc.searchChild("LAY_stockac_list");
// __LINE__ must be 138 as in the original file: it is the line argument of operator new.
#line 138
  ItemSelectListener *itemSelectListener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemSelectListener(this);
  itemSelectListener->addRef();
  ui::UIEventManager::get()->registObjectListener(list, itemSelectListener);
  if (itemSelectListener != nullptr) {
    itemSelectListener->release();
  }
  ui::UISelectObjList::CreateParam param;
  param.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown40 = ui::UISelectObjList::create(param);
  unknown28 = GfMenuItemList::create();
  ui::UIListInfoBase::SetupParam itemParam;
  itemParam.unknown08 = 3;
  unknown28->setup(getAllocator(ALLOCATOR_UNKNOWN_0), itemParam);
  unknown38 = GfMenuItemList::create();
  unknown48 = GfMenuCallContext::create();
  disableInput(acc.searchChild("LAY_eqpac_slot"));
  disableInput(acc.searchChild("LAY_stockac_list"));
  GfMenuObject::initialize();
}

void GfMenuObjBlEquip::updateEquipItemList(GfMenuItemList *list) {
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  u32 equipOrbMax = GfEquipUtil::getEquipOrbMax(blade);
  list->clear();
  for (u32 slot = 0; slot < equipOrbMax; slot++) {
    MenuItemInfo info;
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_3;
    info.unknown04 = GfEquipUtil::getEquipBladeOrb(blade, slot);
    info.unknown08 = info.unknown04 != 0;
    list->addContents(info);
  }
}

void GfMenuObjBlEquip::setupSlot(ui::UIObjectAcc &acc, GfMenuItemList *list) {
  mm::mtl::FixStr<32> name;
  updateEquipItemList(list);
  GfMenuReference::getReferenceBladeID(0);
  name.format("IMG_asc_icon@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 10, list, 0, false);
  name.format("IMG_asc_icon@%02d", 2);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 10, list, 1, false);
  name.format("IMG_asc_icon@%02d", 3);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 10, list, 2, false);
  GfMenuItemAdapter::createFromList(acc.searchChild("TXT_eqasc_name"), 0, list, -1, false);
  GfMenuItemAdapter::createFromList(acc.searchChild("TXT_eqpasc_iftxt"), 9, list, -1, false);
  GfMenuItemAdapter::createFromList(acc.searchChild("IMG_eqp_raicon"), 7, list, -1, false);
  for (u32 slot = 1; slot < 4; slot++) {
    name.format("IMG_slot_select@%02d", slot);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("IMG_slot_hold@%02d", slot);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
  }
}

// Game 0x7100415174: the copy loops take the destination index before the bounds test (the first loop steps its counter right after reading
// the element, the second zero-extends offset + i once); written that way the 293 instructions match, the plain for loops give other registers.
void GfMenuObjBlEquip::sortOrb(GfMenuItemList *list, u16 sort) {
  GfMenuItemList *equipOrbs = GfMenuItemList::create();
  GfMenuItemList *emptyOrbs = GfMenuItemList::create();
  ui::UIListInfoBase::SetupParam param;
  equipOrbs->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
  emptyOrbs->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
  for (u32 i = 0; i < list->getSize(); i++) {
    MenuItemInfo &info = list->getContents(i);
    if (info.unknown00 == ItemType::ITEM_TYPE_UNKNOWN_3) {
      equipOrbs->addContents(info);
    }
  }
  equipOrbs->sort(sort, false);
  for (u32 i = 0; i < list->getSize(); i++) {
    MenuItemInfo &info = list->getContents(i);
    if (info.unknown00 == ItemType::ITEM_TYPE_UNKNOWN_9) {
      emptyOrbs->addContents(info);
    }
  }
  emptyOrbs->sort(sort, false);
  u32 offset = 0;
  while (offset < equipOrbs->getSize()) {
    MenuItemInfo &info = equipOrbs->getContents(offset);
    u32 index = offset++;
    if (index < list->contents.size()) {
      list->contents[index] = info;
    }
  }
  for (u32 i = 0; i < emptyOrbs->getSize(); i++) {
    u32 index = offset + i;
    MenuItemInfo &info = emptyOrbs->getContents(i);
    if (index < list->contents.size()) {
      list->contents[index] = info;
    }
  }
  mm::mtl::safeRelease(equipOrbs);
  mm::mtl::safeRelease(emptyOrbs);
}

void GfMenuObjBlEquip::refreshItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *selectList, u32 slot) {
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  for (u32 i = 0; i < selectList->getSize(); i++) {
    MenuItemInfo &info = list->getContents(list->getPageIndex(i));
    mm::mtl::FixStr<32> name;
    u32 user = GfMenuItemUtil::searchEquipOrb(info.unknown04, info.m_itemHandle, nullptr);
    bool isUsed = user != 0;
    name.format("TXT_list_use@%02d", i + 1);
    ui::UIObjectAcc use(acc.searchChild(name.c_str()));
    use.setDisp(isUsed);
    if (isUsed) {
      DataParamAcc userAcc(OBJECT_TYPE_BLADE, user, GIMMICK_TYPE_UNKNOWN_0);
      use.setText(GfMenuObjUtil::getName(userAcc));
      GfMenuObjUtil::setColMulandAdd(use.unknown10, user == blade ? "txt_normal" : "txt_disable");
    }
    ItemType::Type type = info.unknown00;
    name.format("LAY_list_use@%02d", i + 1);
    ui::UIObjectAcc(acc.searchChild(name.c_str())).setDisp(type == ItemType::ITEM_TYPE_UNKNOWN_3);
    name.format("LAY_list_num@%02d", i + 1);
    ui::UIObjectAcc(acc.searchChild(name.c_str())).setDisp(type != ItemType::ITEM_TYPE_UNKNOWN_3);
    name.format("TXT_aslist_name@%02d", i + 1);
    ui::UIObjectAcc orbName(acc.searchChild(name.c_str()));
    u32 result = GfMenuItemUtil::canEquipOrb(info.unknown04, info.m_itemHandle, blade, slot);
    if (result == 1 || result == 3 || result == 4) {
      GfMenuObjUtil::setColMulandAdd(orbName.unknown10, "txt_disable");
    } else {
      orbName.loadDefColor();
    }
  }
}

void GfMenuObjBlEquip::setupItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *selectList) {
  selectList->pickupObject(acc.unknown10, "LAY_stcklist@%02d", 1);
  if (selectList->getSize() != 0 && list != nullptr) {
    GfMenuItemList::ItemBoxSetup setup;
    setup.unknown14 = ItemType::ITEM_TYPE_UNKNOWN_3;
    setup.unknown28 = false;
    setup.m_setupParam.unknown08 = selectList->getSize();
    setup.m_setupParam.unknown10 = true;
    list->setupFromBox(setup);
    if (list->getSize() == 0) {
      ui::UIListInfoBase::SetupParam param = setup.m_setupParam;
      list->setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
    }
    mm::mtl::FixedVector<GfItem, 1024> items;
    GfItemUtil::getInfo(items, ItemType::ITEM_TYPE_UNKNOWN_9, false);
    for (GfItem *it = items.begin(); it != items.end(); ++it) {
      MenuItemInfo info;
      info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_9;
      info.unknown04 = it->unknown00;
      info.m_itemHandle = it->m_itemHandle;
      info.unknown08 = it->unknown02;
      list->addContents(info);
    }
    GfMenuAdapterManager::beginAddAfter();
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < selectList->getSize(); i++) {
      name.format("IMG_aslist_icon@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 2, list, i, false);
      name.format("TXT_aslist_name@%02d", i + 1);
      GfMenuItemAdapter *orbName = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, false);
      if (orbName != nullptr) {
        name.format("LAY_stcklist@%02d", i + 1);
        orbName->unknown24 = acc.searchChild(name.c_str());
      }
      name.format("IMG_list_rea@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 7, list, i, false);
      name.format("TXT_list_num@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 3, list, i, false);
      name.format("TXT_list_max@%02d", i + 1);
      GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 4, list, i, false);
    }
    GfMenuAdapterManager::endAddAfter();
    GfMenuItemAdapter::createFromList(acc.searchChild("TXT_stockasc_info"), 9, list, -1, false);
    GfMenuItemAdapter::createFromList(acc.searchChild("TXT_stac_prisenum"), 5, list, -1, false);
    ui::UIObjectAcc stock(acc.searchChild("IMG_stock_icon"));
    stock.setImageIndex(1);
  }
}

void GfMenuObjBlEquip::finalize() { GfMenuObject::finalize(); }

void GfMenuObjBlEquip::update() { GfMenuObject::update(); }

void GfMenuObjBlEquip::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

int GfMenuObjBlEquip::setFadeIn(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 1, 1);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjBlEquip::setFadeOut(u32 handle) {
  int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 2, 1);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

bool GfMenuObjBlEquip::removeItem(ui::UIObjectAcc &acc, GfMenuItemList *equipList, GfMenuItemList *list, ui::UISelectObjList *selectList, u32 blade, u32 slot, GfMenuCallContext *context) {
  GfEquipUtil::equipBladeOrb(blade, 0, slot, GfItemHandle(0));
  if (equipList != nullptr && slot < equipList->contents.size()) {
    MenuItemInfo &info = equipList->contents[slot];
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_3;
    info.unknown04 = 0;
    info.unknown08 = 0;
    info.m_itemHandle = GfItemHandle(0);
  }
  refreshItemList(acc, list, selectList, slot);
  return true;
}

void GfMenuObjBlEquip::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(true);
    setFadeIn(handle);
    break;
  case 3:
    if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
      GfMenuObjCharSelect::returnSubMenu();
      GfMenuObject::returnFSSubLayer(m_menuObjBlEquip);
    } else if (event.unknown08 == 1) {
      unknown163(acc.searchChild("LAY_eqpac_slot"), GfMenuTypes::unknown003_257, 0);
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    setFadeOut(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBlEquip::refreshSlot(ui::UIObjectAcc &acc) {
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  u32 equipOrbMax = GfEquipUtil::getEquipOrbMax(blade);
  ui::UIObjectAcc noSlot(acc.searchChild("TXT_no_slot"));
  mm::mtl::FixStr<32> name;
  if (equipOrbMax != 0) {
    // Game 0x7100413978: the parameter shares its stack slot with the slot accessor (frame 160; a plain declaration gives a separate slot), and the handle is copied to a temporary
    // before addContents (`ldr w8, [sp, #40]; str w8, [sp, #16]`); passed by reference to the member it is 205 instructions against the game's 207.
    ui::UISelectObjList *list;
    {
      ui::UISelectObjList::CreateParam param = {getAllocator(ALLOCATOR_UNKNOWN_0)};
      list = ui::UISelectObjList::create(param);
    }
    for (u32 i = 0; i < 3; i++) {
      name.format("LAY_slot@%02d", i + 1);
      ui::UIObjectAcc slot(acc.searchChild(name.c_str()));
      if (i < equipOrbMax) {
        slot.setDisp(true);
        list->addContents(u32(slot.unknown10));
      } else {
        slot.setDisp(false);
      }
    }
    mm::Rect<s16> rect, range;
    acc.getLayoutRect("slot_2", rect);
    acc.getLayoutRect("slot_1", range);
    u32 interval = rect.x - range.x - 1;
    mm::Pnt<s16> pos(rect.x + rect.width / 2, rect.y + rect.height / 2);
    GfMenuObjUtil::placeObjectH(list, pos, interval);
    mm::mtl::safeRelease(list);
    noSlot.setDisp(false);
  } else {
    for (u32 i = 1; i < 4; i++) {
      name.format("LAY_slot@%02d", i);
      ui::UIObjectAcc slot(acc.searchChild(name.c_str()));
      slot.setDisp(false);
    }
    noSlot.setDisp(true);
  }
}

void GfMenuObjBlEquip::SlotListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjBlEquip->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupSlot(acc, m_menuObjBlEquip->unknown28);
    refreshSlot(acc);
    GfMenuObjMainMenu2::setSubIndexText(10);
    // Written out like the cursor setup of GfMenuObjCharSelect::SubMenuListener, GfMenuObjMainMenu2::ContentsListener and GfMenuObjPouch2::SlotListener (ruling 8).
    GfMenuObjUtil::CursorParam param = GfMenuObjUtil::CursorParam();
    param.unknown00 = ui::UIObjectAcc(handle).getParentHandle();
    param.unknown04 = acc.searchChild("IMG_slot_cursor");
    param.m_cursorSetting.unknown08 = "loop";
    param.unknown1a = 0;
    param.m_cursorSetting.unknown18 = 0;
    param.unknown08 = "IMG_asc_icon@%02d";
    m_menuObjBlEquip->unknown30 = GfMenuObjUtil::createCursor(param);
    m_menuObjBlEquip->unknown30->open(0);
    m_menuObjBlEquip->unknown30->setDisp(false);
    setupInputSelection(handle, 0, m_menuObjBlEquip->unknown28->getSize());
    unknown164(owner.searchChild("LAY_stockac_list"), 0x102);
    GfMenuReference::setBladeVirtualEquipOrbSlot(0);
    break;
  }
  case 6: {
    int index = event.unknown08;
    if (index >= 0) {
      int previous = event.unknown0c;
      m_menuObjBlEquip->unknown28->setIndex(index);
      u32 selected = m_menuObjBlEquip->unknown28->getIndex(true);
      if (m_menuObjBlEquip->unknown30->inputChange(selected)) {
        mm::mtl::FixStr<32> name;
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
        GfMenuReference::setBladeVirtualEquipOrbSlot(selected);
        GfMenuItemList *equipList = m_menuObjBlEquip->unknown28;
        bool hasOrb = equipList->getContents(equipList->getIndex(false)).unknown04 != 0;
        GfMenuObjOperationInfo::setActionEnable(handle, 9, hasOrb);
        refreshItemList(owner, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, selected);
        if (previous != -1 && index != previous) {
          GfMenuObjUtil::playSECommonCursor();
        }
      }
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      u32 blade = GfMenuReference::getReferenceBladeID(0);
      u32 equipOrbMax = GfEquipUtil::getEquipOrbMax(blade);
      if (m_menuObjBlEquip->unknown28->getIndex(true) < equipOrbMax && m_menuObjBlEquip->unknown38->getSize() != 0) {
        unknown164(handle, 0x102);
        unknown163(owner.searchChild("LAY_stockac_list"), 0x101, 0);
        GfMenuObjMainMenu2::closeCharChange();
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
      break;
    }
    case 2: {
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      unknown164(owner.searchChild("LAY_main"), 0x22);
      disableInput(handle);
      GfMenuReference::setBladeVirtualEquipOrbSlot(0);
      GfMenuObjMainMenu2::disableCharChange();
      GfMenuObjUtil::playSECommonCancel();
      break;
    }
    case 9: {
      u32 blade = GfMenuReference::getReferenceBladeID(0);
      u32 slot = m_menuObjBlEquip->unknown28->getIndex(true);
      if (GfEquipUtil::getEquipBladeOrb(blade, slot) != 0) {
        m_menuObjBlEquip->unknown50 = 4;
        removeItem(owner, m_menuObjBlEquip->unknown28, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, blade, slot, m_menuObjBlEquip->unknown48);
        GfMenuObjOperationInfo::setActionEnable(handle, 9, false);
        GfMenuObjUtil::playSE(17);
      }
      break;
    }
    case 18:
      GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::swapBlStatus());
      break;
    }
    break;
  case 0x101:
    GfMenuObjOperationInfo::setGuideText(29, 0);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::isOpenBlStatus());
    enableInput(handle);
    GfMenuReference::setBladeVirtualEquipOrb(0);
    if (GfMenuObjMainMenu2::isOpenCharMenu()) {
      GfMenuObjMainMenu2::openCharChange(acc.unknown10, 2, false);
    }
    break;
  case 0x102:
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    disableInput(handle);
    break;
  case 0x140: {
    GfMenuReference::setReferenceBladeID(0, event.unknown08);
    // The name and the accessor end before updateEquipItemList: the game's frame (272 bytes) shares their slots with its MenuItemInfo (0x7100413118); without the block the frame is 288.
    {
      mm::mtl::FixStr<32> name;
      name.format("IMG_slot_select@%02d", m_menuObjBlEquip->unknown28->getIndex(true) + 1);
      ui::UIObjectAcc select(acc.searchChild(name.c_str()));
      select.stopAnimation();
      select.setDisp(false);
    }
    updateEquipItemList(m_menuObjBlEquip->unknown28);
    // The game reads the index after updateEquipItemList and before it loads the item lists (0x7100413170: getIndex, then `ldp x1, x2, [x8, #56]`); written in the argument the loads come first.
    u32 selected = m_menuObjBlEquip->unknown28->getIndex(true);
    refreshItemList(owner, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, selected);
    refreshSlot(acc);
    resetInputSelection(handle);
    setupInputSelection(handle, 0, m_menuObjBlEquip->unknown28->getSize());
    GfMenuObjCharSelect::execCharPosScale(1);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjBlEquip::ItemSelectListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjBlEquip->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    setupItemList(acc, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40);
    ui::UIObjectScrollBarPlugin *plugin = ui::UIObjectScrollBarPlugin::create(acc.searchChild("IMG_scroll_point"), 0, m_menuObjBlEquip->unknown38, "IMG_scroll_line");
    if (plugin != nullptr) {
      plugin->release();
    }
    ui::EventData sendData;
    sendData.unknown00 = 0x102;
    ui::UIManager::get()->requestObjectEvent(handle, sendData, 0.0f);
    u32 selected = m_menuObjBlEquip->unknown28->getIndex(true);
    refreshItemList(owner, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, selected);
    u16 sort = GfMenuObjSort::getSortID(15, 0);
    GfMenuObjSort::setSortLabelText(sort, owner.searchChild("TXT_item_sort_label"));
    m_menuObjBlEquip->unknown60 = 0;
    sortOrb(m_menuObjBlEquip->unknown38, sort);
    break;
  }
  case 6: {
    u32 index = event.unknown08;
    int previous = event.unknown0c;
    u32 old = m_menuObjBlEquip->unknown38->getIndex(true);
    m_menuObjBlEquip->unknown38->setIndex(index);
    u32 selected = m_menuObjBlEquip->unknown38->getIndex(true);
    m_menuObjBlEquip->unknown40->setIndex(selected);
    // Written out as in GfMenuObjBlWeapon2::ItemSelectListener::reciveEvent (ruling 8): a static helper holding these statements gives 828 instructions with 70 differing rows.
    mm::mtl::FixStr<32> name;
    if (previous != -1) {
      name.format("IMG_listcursor@%02d", old + 1);
      acc.setDispChild(false, name.c_str());
    }
    u32 row = selected + 1;
    name.format("IMG_listcursor@%02d", row);
    acc.setDispChild(true, name.c_str());
    u32 slot = m_menuObjBlEquip->unknown28->getIndex(true);
    refreshItemList(acc, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, slot);
    GfMenuItemList *itemList = m_menuObjBlEquip->unknown38;
    GfMenuReference::setBladeVirtualEquipOrb(itemList->getContents(itemList->getIndex(false)).unknown04);
    if (previous != -1) {
      if (index != previous) {
        GfMenuObjUtil::playSECommonCursor();
      }
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      u32 blade = GfMenuReference::getReferenceBladeID(0);
      MenuItemInfo &info = m_menuObjBlEquip->unknown38->getContents(m_menuObjBlEquip->unknown38->getIndex(false));
      if (info.unknown08 != 0) {
        if (info.unknown00 == ItemType::ITEM_TYPE_UNKNOWN_9) {
          m_menuObjBlEquip->unknown50 = 0;
          m_menuObjBlEquip->unknown48->reset();
          GfMenuObjCommonText::openError(m_menuObjBlEquip->unknown48, 0x19, 0);
          GfMenuObjUtil::playSECommon(2);
        } else {
          u32 slot = m_menuObjBlEquip->unknown28->getIndex(true);
          u32 result = GfMenuItemUtil::canEquipOrb(info.unknown04, info.m_itemHandle, blade, slot);
          switch (result) {
          case 0: {
            m_menuObjBlEquip->unknown50 = 3;
            removeItem(acc, m_menuObjBlEquip->unknown28, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, blade, slot, m_menuObjBlEquip->unknown48);
            GfEquipUtil::equipBladeOrb(blade, info.unknown04, m_menuObjBlEquip->unknown28->getIndex(true), info.m_itemHandle);
            MenuItemInfo equipped;
            equipped.unknown00 = info.unknown00;
            equipped.unknown04 = info.unknown04;
            equipped.unknown08 = 1;
            equipped.unknown0a = info.unknown0a;
            equipped.m_itemHandle = info.m_itemHandle;
            GfMenuItemList *equipList = m_menuObjBlEquip->unknown28;
            u32 index = equipList->getIndex(false);
            if (index < equipList->contents.size()) {
              equipList->contents[index] = equipped;
            }
            refreshItemList(acc, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, slot);
            unknown164(handle, 0x102);
            unknown163(owner.searchChild("LAY_eqpac_slot"), 0x101, 0);
            GfMenuObjOperationInfo::setActionEnable(owner.searchChild("LAY_eqpac_slot"), 9, true);
            GfMenuObjUtil::playSE(17);
            break;
          }
          case 2:
            m_menuObjBlEquip->unknown48->reset();
            GfMenuObjCommonText::open(m_menuObjBlEquip->unknown48, 0xab, 0);
            GfMenuObject::setCallContextEventHandler(m_menuObjBlEquip->unknown48, handle);
            m_menuObjBlEquip->unknown50 = 5;
            break;
          default: {
            u32 window = GfMenuItemUtil::getEquipErrorCmnWindowID(result);
            if (window != 0) {
              m_menuObjBlEquip->unknown50 = 0;
              m_menuObjBlEquip->unknown48->reset();
              GfMenuObjCommonText::openError(m_menuObjBlEquip->unknown48, window, 0);
            }
            break;
          }
          }
          GfMenuObject::setCallContextEventHandler(m_menuObjBlEquip->unknown48, acc.unknown10);
        }
      }
      break;
    }
    case 2:
      unknown164(handle, 0x102);
      unknown163(owner.searchChild("LAY_eqpac_slot"), 0x101, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 17:
      GfMenuObjSort::open(acc.unknown10, owner.searchChild("TXT_item_sort_label"), 15, m_menuObjBlEquip->unknown60);
      disableInput(handle);
      GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      break;
    case 18:
      GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::swapBlStatus());
      break;
    }
    break;
  case 0x41: {
    u32 blade = GfMenuReference::getReferenceBladeID(0);
    MenuItemInfo &info = m_menuObjBlEquip->unknown38->getContents(m_menuObjBlEquip->unknown38->getIndex(false));
    // The game loads the event parameter before the owner's value (ldr w9 [x21, #8] then ldr w10 [x10, #12], 0x71004147b8) and compares the owner's value against it.
    u32 param = event.unknown08;
    if (event.unknown10 == 0 && m_menuObjBlEquip->unknown48->unknown0c == param && m_menuObjBlEquip->unknown50 == 5) {
      u32 slot = 0;
      u32 user = GfMenuItemUtil::searchEquipOrb(info.unknown04, info.m_itemHandle, &slot);
      if (user != 0) {
        removeItem(acc, nullptr, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, user, slot, m_menuObjBlEquip->unknown48);
        u32 index = m_menuObjBlEquip->unknown28->getIndex(true);
        removeItem(acc, m_menuObjBlEquip->unknown28, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, blade, index, m_menuObjBlEquip->unknown48);
        GfEquipUtil::equipBladeOrb(blade, info.unknown04, index, info.m_itemHandle);
        MenuItemInfo equipped;
        equipped.unknown00 = info.unknown00;
        equipped.unknown04 = info.unknown04;
        equipped.unknown08 = 1;
        equipped.unknown0a = info.unknown0a;
        equipped.m_itemHandle = info.m_itemHandle;
        GfMenuItemList *equipList = m_menuObjBlEquip->unknown28;
        u32 equipIndex = equipList->getIndex(false);
        if (equipIndex < equipList->contents.size()) {
          equipList->contents[equipIndex] = equipped;
        }
        refreshItemList(acc, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, index);
      }
    }
    break;
  }
  case 0x101: {
    GfMenuObjOperationInfo::setGuideText(19, 0);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObjOperationInfo::changeText(handle, 18, !GfMenuObjCmnStatus::isOpenBlStatus());
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < m_menuObjBlEquip->unknown40->getSize(); i++) {
      name.format("IMG_listcursor@%02d", i + 1);
      acc.setDispChild(i == m_menuObjBlEquip->unknown38->getIndex(true), name.c_str());
    }
    {
      name.format("IMG_slot_hold@%02d", m_menuObjBlEquip->unknown28->getIndex(true) + 1);
      ui::UIObjectAcc hold(owner.searchChild(name.c_str()));
      hold.setDisp(true);
      hold.startAnimation("loop", false);
    }
    setupInputSelectionFromList(handle, *m_menuObjBlEquip->unknown38);
    enableInput(handle);
    break;
  }
  case 0x102: {
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    mm::mtl::FixStr<32> name;
    for (u32 i = 0; i < m_menuObjBlEquip->unknown40->getSize(); i++) {
      name.format("IMG_listcursor@%02d", i + 1);
      acc.setDispChild(false, name.c_str());
    }
    {
      name.format("IMG_slot_hold@%02d", m_menuObjBlEquip->unknown28->getIndex(true) + 1);
      ui::UIObjectAcc hold(owner.searchChild(name.c_str()));
      hold.stopAnimation();
      hold.setDisp(false);
    }
    disableInput(handle);
    break;
  }
  case 0x148:
    enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    if (m_menuObjBlEquip->unknown60 != event.unknown08) {
      u16 sort = GfMenuObjSort::getSortID(15, event.unknown08);
      sortOrb(m_menuObjBlEquip->unknown38, sort);
      m_menuObjBlEquip->unknown60 = event.unknown08;
      u32 slot = m_menuObjBlEquip->unknown28->getIndex(true);
      refreshItemList(acc, m_menuObjBlEquip->unknown38, m_menuObjBlEquip->unknown40, slot);
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf
