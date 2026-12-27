#include "gf/menu/object/gf_menu_obj_hana_custom.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_hana.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_util_hana.h"
#include "gf/gf_allocator.h"
#include "gf/menu/adapter/gf_menu_hana_adapter.h"
#include "gf/menu/adapter/gf_menu_hana_parts_adapter.h"
#include "gf/menu/adapter/gf_menu_item_adapter.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_item_util.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/gf_menu_reference_item.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/list/gf_menu_id_list.h"
#include "gf/menu/list/gf_menu_item_list.h"
#include "gf/menu/object/gf_menu_obj_char_select.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/menu/object/gf_menu_obj_mainmenu2.h"
#include "gf/menu/object/gf_menu_obj_operation_info.h"
#include "gf/menu/object/gf_menu_obj_sort.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/ctrl/ui_ctrl_cursor_color.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_list_info.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: item type of each equip list category; original name unknown.
static const ItemType::Type unknown001[] = {
    ItemType::ITEM_TYPE_UNKNOWN_16,
    ItemType::ITEM_TYPE_UNKNOWN_17,
    ItemType::ITEM_TYPE_UNKNOWN_19,
    ItemType::ITEM_TYPE_UNKNOWN_19,
    ItemType::ITEM_TYPE_UNKNOWN_19,
    ItemType::ITEM_TYPE_UNKNOWN_20,
    ItemType::ITEM_TYPE_UNKNOWN_20,
    ItemType::ITEM_TYPE_UNKNOWN_20,
    ItemType::ITEM_TYPE_UNKNOWN_18,
    ItemType::ITEM_TYPE_UNKNOWN_18,
    ItemType::ITEM_TYPE_UNKNOWN_18,
    ItemType::ITEM_TYPE_UNKNOWN_20,
    ItemType::ITEM_TYPE_UNKNOWN_20,
    ItemType::ITEM_TYPE_UNKNOWN_20,
};

// Inferred role: column of the parts mode table of each hana blade; original name unknown.
static const char *const unknown002[] = {"JS_SET", "JK_SET", "JD_SET"};

// Inferred role: layout of each parts category frame, indexed by the number of parts of the category minus one; original name unknown.
static const char *const unknown003[] = {"parts_category_one_S18_L1C12", "parts_category_two_S18_L1C12", "parts_category_three_S18_L1C12"};

GfMenuObjHanaCustom::GfMenuObjHanaCustom(u32 handle)
    : GfMenuObject(handle), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown80(0), unknown84(0), m_menuItemList(nullptr), unknown90(nullptr), unknown98(nullptr),
      m_menuCallContext(nullptr), unknown0a8(this), m_menuReferenceItem(nullptr), unknown348(0), unknown34c(0), unknown350(0) {
  for (int i = 0; i < 7; i++) {
    unknown48[i] = nullptr;
  }
}

GfMenuObjHanaCustom::~GfMenuObjHanaCustom() {
  mm::mtl::safeRelease(unknown28);
  mm::mtl::safeRelease(unknown30);
  mm::mtl::safeRelease(unknown38);
  mm::mtl::safeRelease(unknown40);
  mm::mtl::safeRelease(m_menuItemList);
  mm::mtl::safeRelease(unknown90);
  mm::mtl::safeRelease(unknown98);
  mm::mtl::safeRelease(m_menuCallContext);
  m_menuReferenceItem = nullptr;
  unknown358 = nullptr;
  for (int i = 0; i < 7; i++) {
    mm::mtl::safeRelease(unknown48[i]);
  }
}

void GfMenuObjHanaCustom::finalize() { GfMenuObject::finalize(); }

void GfMenuObjHanaCustom::update() {
  unknown0a8.unknown003();
  GfMenuObject::update();
}

u32 GfMenuObjHanaCustom::convPartsId(u32 partsId) {
  if (partsId > 0xf) {
    return partsId - 7;
  }
  return partsId;
}

bool GfMenuObjHanaCustom::isExpand(u32 blade, u32 parts) {
  switch (parts) {
  case 9:
  case 10:
  case 11:
  case 12:
  case 13:
  case 14:
  case 16:
  case 17:
  case 18:
  case 19:
  case 20:
  case 21:
    RESULT_HANA result;
    if (isExpandCircuit(blade, parts, result)) {
      return true;
    }
    switch (result) {
    case RESULT_HANA_UNKNOWN_3:
    case RESULT_HANA_UNKNOWN_6:
    case RESULT_HANA_UNKNOWN_10:
      return true;
    default:
      return false;
    }
  case 15:
    return true;
  default:
    return false;
  }
}

bool GfMenuObjHanaCustom::isExpandParts(u32 partsId) { return partsId - 9 < 6; }

void GfMenuObjHanaCustom::refreshPlanLine(ui::UIObjectAcc &) {}

void GfMenuObjHanaCustom::sendEvent(u32 handle, u32 type, u32 param) { unknown140(handle, type, param, 0.0f); }

int GfMenuObjHanaCustom::setFadeIn(u32 handle, u32 unknown) {
  int ctrl = GfMenuObjUtil::setCommonFadeIn(handle, 1, unknown);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

int GfMenuObjHanaCustom::setFadeOut(u32 handle, u32 unknown) {
  int ctrl = GfMenuObjUtil::setCommonFadeOut(handle, 2, unknown);
  GfMenuObject::hookCtrlEvent(handle, ctrl);
  return ctrl;
}

void GfMenuObjHanaCustom::setupMain(ui::UIObjectAcc &acc) { GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hplist_etnum"), 0, 0, true); }

u32 GfMenuObjHanaCustom::getPartsId() { return unknown28->getContents(unknown28->getIndex(false)).unknown00 + unknown80; }

bool GfMenuObjHanaCustom::seqLineAnime() {
  ui::UIObjectAcc acc(unknown18);
  ui::UIObjectAcc main(acc.searchChild("LAY_main"));
  // The game evaluates getPartsId (1.0.0: 0x710046dc8c) before the stores of the name's constructor.
  u32 partsId = getPartsId();
  mm::mtl::FixStr<32> name;
  name.format("IMG_hnptline@%02d", convPartsId(partsId));
  ui::UIObjectAcc line(main.searchChild(name.c_str()));
  if (unknown338 == 0) {
    line.startAnimation("act_start", false);
    unknown338 = 1;
    return false;
  }
  if (line.isPlayingAnimation()) {
    return false;
  }
  unknown164(main.searchChild("LAY_parts_window"), 0x101);
  unknown338 = 0;
  return true;
}

void GfMenuObjHanaCustom::getEquipItem(u32 blade, u32 parts, MenuItemInfo &info) {
  EquipHana equip;
  GfGameUtilHana::getEquip(equip, blade);
  switch (parts) {
  case 1:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_16;
    info.unknown04 = equip.unknown00;
    break;
  case 2:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_17;
    info.unknown04 = equip.unknown02;
    break;
  case 3:
  case 4:
  case 5:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_19;
    info.unknown04 = equip.unknown28[parts - 3].unknown04;
    break;
  case 6:
  case 7:
  case 8:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_20;
    info.unknown04 = equip.unknown4c[parts - 6];
    break;
  case 9:
  case 10:
  case 11:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_18;
    info.unknown04 = equip.unknown04[parts - 9].unknown04;
    break;
  case 12:
  case 13:
  case 14:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_20;
    info.unknown04 = equip.unknown52[parts - 12];
    break;
  default:
    info.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_0;
    info.unknown04 = 0;
    break;
  }
}

bool GfMenuObjHanaCustom::refreshEquipListSub(ui::UIObjectAcc &acc, u32 type, u32 item, u32 index) {
  mm::mtl::FixStr<32> name;
  u8 *msBdat = GfDataBdat::getFP(BDAT_MENU_MS);
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_HANA_SET);
  name.format("IMG_equip_list_icon@%02d", index + 1);
  ui::UIObjectAcc icon(acc.searchChild(name.c_str()));
  if (item != 0) {
    icon.setDisp(true);
    icon.setImageIndex(Bdat::getVal(bdat, "icon", type).valueU16);
  }
  name.format("TXT_equip_list_cate_name@%02d", index + 1);
  ui::UIObjectAcc category(acc.searchChild(name.c_str()));
  u16 nameId = Bdat::getVal(bdat, "name", type).valueU16;
  if (item != 0 && nameId != 0) {
    category.setDisp(true);
    category.setText(ui::UIStr(msBdat, nameId));
  }
  name.format("TXT_equip_list_name@%02d", index + 1);
  ui::UIObjectAcc text(acc.searchChild(name.c_str()));
  ui::UIStr itemName;
  GfMenuItemUtil::getItemName(unknown001[type - 1], item, itemName);
  if (item != 0 && itemName.isValid()) {
    text.setDisp(true);
    text.setText(itemName);
  }
  return item != 0;
}

void GfMenuObjHanaCustom::refreshEquipList(ui::UIObjectAcc &acc, u32 blade) {
  for (u32 i = 1; i < 15; i++) {
    mm::mtl::FixStr<32> name;
    name.format("IMG_equip_list_icon@%02d", i);
    ui::UIObjectAcc icon(acc.searchChild(name.c_str()));
    icon.setDisp(false);
    name.format("TXT_equip_list_cate_name@%02d", i);
    ui::UIObjectAcc category(acc.searchChild(name.c_str()));
    category.setDisp(false);
    name.format("TXT_equip_list_name@%02d", i);
    ui::UIObjectAcc text(acc.searchChild(name.c_str()));
    text.setDisp(false);
  }
  EquipHana *equip = GfDataHana::getEquipParts(blade);
  u32 index = 0;
  if (refreshEquipListSub(acc, 1, equip->unknown00, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 2, equip->unknown02, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 3, equip->unknown28[0].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 4, equip->unknown28[1].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 5, equip->unknown28[2].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 6, equip->unknown4c[0], index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 7, equip->unknown4c[1], index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 8, equip->unknown4c[2], index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 9, equip->unknown04[0].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 10, equip->unknown04[1].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 11, equip->unknown04[2].unknown04, index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 12, equip->unknown52[0], index)) {
    index++;
  }
  if (refreshEquipListSub(acc, 13, equip->unknown52[1], index)) {
    index++;
  }
  refreshEquipListSub(acc, 14, equip->unknown52[2], index);
}

void GfMenuObjHanaCustom::setupItemInfo(ui::UIObjectAcc &acc, GfMenuItemList *list) {
  mm::mtl::FixStr<32> name;
  name.format("TXT_parts_ennum@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 15, list, -1, false);
  name.format("TXT_sparts_etxt@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 9, list, -1, false);
  name.format("TXT_ptpdf_num@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 18, list, -1, false);
  name.format("TXT_ptedf_num@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 19, list, -1, false);
  name.format("TXT_ptsp_num@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 20, list, -1, false);
  name.format("TXT_ptrl_name@%02d", 1);
  GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 22, list, -1, false);
  name.format("TXT_ptsp_id_hpmax@%02d", 1);
  GfMenuItemAdapter *adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 0;
  }
  name.format("TXT_ptsp_id_str@%02d", 1);
  adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 1;
  }
  name.format("TXT_ptsp_id_ether@%02d", 1);
  adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 2;
  }
  name.format("TXT_ptsp_id_dex@%02d", 1);
  adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 3;
  }
  name.format("TXT_ptsp_id_agi@%02d", 1);
  adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 4;
  }
  name.format("TXT_ptsp_id_luck@%02d", 1);
  adapter = GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 21, list, -1, false);
  if (adapter != nullptr) {
    adapter->unknown70 = 5;
  }
}

void GfMenuObjHanaCustom::refreshItemInfo(ui::UIObjectAcc &acc, GfMenuItemList *list, u32 type, u32 index) {
  mm::mtl::FixStr<32> name;
  switch (type) {
  case 0:
    name.format("LAY_ptinfo01@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo02@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo03@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo04@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    break;
  case 1:
    name.format("LAY_ptinfo01@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo02@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo03@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), true);
    name.format("LAY_ptinfo04@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    break;
  case 2:
  case 3:
  case 4:
  case 5:
    name.format("LAY_ptinfo01@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), true);
    name.format("LAY_ptinfo02@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), true);
    name.format("LAY_ptinfo03@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo04@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    break;
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 11:
  case 12:
  case 13:
  case 14:
    name.format("LAY_ptinfo01@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo02@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), true);
    name.format("LAY_ptinfo03@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo04@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    break;
  case 15:
  case 16:
  case 17:
  case 18:
  case 19:
  case 20:
  case 21:
    name.format("LAY_ptinfo01@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo02@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo03@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), false);
    name.format("LAY_ptinfo04@%02d", index);
    GfMenuObjUtil::setChildDisp(acc.unknown10, name.c_str(), true);
    break;
  }
}

void GfMenuObjHanaCustom::refreshItemList(GfMenuItemList *list, ui::UISelectObjList *selectList, u32 type) {
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < selectList->getSize(); i++) {
    MenuItemInfo &info = list->getContents(list->getPageIndex(i));
    ui::UIObjectAcc acc(selectList->getObject(i));
    name.format("TXT_sbpartsname@%02d", i + 1);
    ui::UIObjectAcc partsName(acc.searchChild(name.c_str()));
    RESULT_HANA result;
    if (!GfMenuHanaAdapter::isEquipParts(blade, type, info.unknown04, result)) {
      GfMenuObjUtil::setColMulandAdd(partsName.unknown10, "txt_disable");
    }
    u32 user = GfMenuItemUtil::searchEquipHanaParts(type, info.unknown04, info.m_itemHandle);
    bool isUsed = user != 0;
    mm::mtl::FixStr<32> useName;
    useName.format("TXT_sbpartsuse@%02d", i + 1);
    ui::UIObjectAcc partsUse(acc.searchChild(useName.c_str()));
    partsUse.setDisp(isUsed);
    if (isUsed) {
      DataParamAcc userAcc(OBJECT_TYPE_BLADE, user, GIMMICK_TYPE_UNKNOWN_0);
      partsUse.setText(GfMenuObjUtil::getName(userAcc));
      GfMenuObjUtil::setColMulandAdd(partsUse.unknown10, user == blade ? "txt_normal" : "txt_disable");
    }
  }
}

void GfMenuObjHanaCustom::refreshPartsList(ui::UIObjectAcc &acc, mm::mtl::FixedArray<GfMenuIDList *, 7> &lists) {
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_HANA_MODE);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  mm::mtl::FixStr<32> name;
  for (int i = 0; i != count; i++) {
    u16 set = Bdat::getVal(bdat, "BASE_SET", i + top).valueU16;
    if (set != 0) {
      u32 size = chkSameSlot(lists, set);
      name.format("IMG_parts_base@%02d", i + 1);
      ui::UIObjectAcc base(acc.searchChild(name.c_str()));
      mm::mtl::FixStr<32> animation;
      if (getEquipSlot(lists, set) != 0) {
        animation.format("icon_%d_set", size);
      } else {
        animation.format("icon_%d", size);
      }
      base.startAnimation(animation.c_str(), false);
    }
  }
}

void GfMenuObjHanaCustom::updatePartsList(ui::UIObjectAcc &acc, GfMenuIDList *list, ui::UISelectObjList *selectList, mm::mtl::FixedArray<GfMenuIDList *, 7> &lists) {
  int blade = GfMenuReference::getReferenceBladeID(0);
  list->clear();
  if (blade >= BLADE_UNKNOWN_1005 && blade <= BLADE_UNKNOWN_1007) {
    for (u32 i = 0; i < 7; i++) {
      lists[i]->clear();
    }
    u8 *bdat = GfDataBdat::getFP(BDAT_MNU_HANA_MODE);
    int top = Bdat::getIdTop(bdat);
    int count = Bdat::getIdCount(bdat);
    for (int i = 0; i != count; i++) {
      MenuID id = {};
      id.unknown00 = Bdat::getVal(bdat, unknown002[blade - BLADE_UNKNOWN_1005], i + top).valueU16;
      if (id.unknown00 != 0) {
        int index;
        switch (id.unknown00) {
        case 1:
        case 2:
        case 3:
        case 6:
        case 9:
        case 12:
        case 15:
          lists[list->getSize()]->addContents(id);
          list->addContents(id);
          continue;
        case 4:
        case 5:
          index = searchIdList(list, 3);
          break;
        case 7:
        case 8:
          index = searchIdList(list, 6);
          break;
        case 10:
        case 11:
          index = searchIdList(list, 9);
          break;
        case 13:
        case 14:
          index = searchIdList(list, 12);
          break;
        default:
          continue;
        }
        lists[index]->addContents(id);
      }
    }
  }
}

void GfMenuObjHanaCustom::setupPartsList(ui::UIObjectAcc &acc, GfMenuIDList *list, ui::UISelectObjList *selectList, GfMenuReferenceItem *item, mm::mtl::FixedArray<GfMenuIDList *, 7> &lists) {
  mm::mtl::FixStr<32> name;
  selectList->clear();
  selectList->pickupObject(acc.unknown10, "LAY_hplist_tag@%02d", 1);
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_HANA_MODE);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  for (int i = 0; i != count; i++) {
    u32 set = Bdat::getVal(bdat, "BASE_SET", i + top).valueU16;
    if (set != 0) {
      u32 size = chkSameSlot(lists, set);
      name.format("TXT_partsname@%02d", i + 1);
      GfMenuHanaPartsAdapter::create(acc.searchChild(name.c_str()), 0, set, false);
      ui::UIObjectAcc partsName(acc.searchChild(name.c_str()));
      mm::Rect<s16> rect;
      acc.getLayoutRect(unknown003[size - 1], rect);
      mm::Pnt<s16> center(rect.x + rect.width / 2, rect.y + rect.height / 2);
      partsName.setPosCenter(center);
      for (u32 j = 0; j < 3; j++) {
        u32 parts = j < size ? set + j : 0;
        name.format("IMG_partsicon@%02d%02d", i + 1, j + 1);
        GfMenuHanaAdapter *adapter = GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild(name.c_str()), 7, 0, false);
        if (adapter != nullptr) {
          adapter->unknown58 = parts;
        }
        adapter = GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild(name.c_str()), 11, 0, true);
        if (adapter != nullptr) {
          adapter->unknown58 = parts;
        }
        name.format("IMG_partsbase@%02d%02d", i + 1, j + 1);
        adapter = GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild(name.c_str()), 10, 0, true);
        if (adapter != nullptr) {
          adapter->unknown58 = parts;
        }
      }
    }
  }
  GfMenuHanaPartsAdapter::createFromList(acc.searchChild("IMG_hp_partsinfo_icon"), 1, list, -1, false);
  GfMenuHanaPartsAdapter::createFromList(acc.searchChild("TXT_hp_partsinfo_cate_name"), 0, list, -1, false);
  GfMenuItemAdapter::createFromReference(acc.searchChild("TXT_hp_partsinfo_name"), 0, item, false);
  name.format("TXT_parts_ennum@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 15, item, false);
  name.format("TXT_sparts_etxt@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 9, item, false);
  name.format("TXT_ptrl_name@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 22, item, false);
  name.format("TXT_ptsp_num@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 20, item, false);
  name.format("TXT_ptpdf_num@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 18, item, false);
  name.format("TXT_ptedf_num@%02d", 2);
  GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 19, item, false);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_parts_ennum@03"), 2, 0, true);
  name.format("TXT_ptsp_id_hpmax@%02d", 2);
  GfMenuItemAdapter *itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 0;
  }
  name.format("TXT_ptsp_id_str@%02d", 2);
  itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 1;
  }
  name.format("TXT_ptsp_id_ether@%02d", 2);
  itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 2;
  }
  name.format("TXT_ptsp_id_dex@%02d", 2);
  itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 3;
  }
  name.format("TXT_ptsp_id_agi@%02d", 2);
  itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 4;
  }
  name.format("TXT_ptsp_id_luck@%02d", 2);
  itemAdapter = GfMenuItemAdapter::createFromReference(acc.searchChild(name.c_str()), 21, item, false);
  if (itemAdapter != nullptr) {
    itemAdapter->unknown70 = 5;
  }
}

void GfMenuObjHanaCustom::updateItemList(GfMenuItemList *list, ItemType::Type type) {
  list->clear();
  GfMenuItemList::ItemBoxSetup setup;
  setup.m_setupParam.unknown08 = 9;
  setup.m_setupParam.unknown10 = true;
  setup.unknown14 = type;
  setup.unknown28 = true;
  setup.unknown29 = true;
  list->setupFromBox(setup);
}

bool GfMenuObjHanaCustom::isExpandCircuit(u32 blade, u32 parts, RESULT_HANA &result) {
  switch (parts) {
  case 9:
  case 10:
  case 11:
  case 16:
  case 17:
  case 18: {
    u32 circuit = parts > 15 ? parts - 16 : parts - 9;
    result = GfGameUtilHana::isOpenArtsCircuit(blade, circuit);
    if (result == RESULT_HANA_UNKNOWN_10) {
      if (GfGameUtilHana::getEtherForOpenArtsCircuit(blade, circuit) <= GfDataHana::getEther()) {
        return true;
      }
      result = RESULT_HANA_UNKNOWN_3;
    }
    break;
  }
  case 12:
  case 13:
  case 14:
  case 19:
  case 20:
  case 21: {
    u32 circuit = parts > 18 ? parts - 19 : parts - 12;
    result = GfGameUtilHana::isOpenCondenserCircuit(blade, circuit);
    if (result == RESULT_HANA_UNKNOWN_10) {
      if (GfGameUtilHana::getEtherForOpenCondenserCircuit(blade, circuit) <= GfDataHana::getEther()) {
        return true;
      }
      result = RESULT_HANA_UNKNOWN_3;
    }
    break;
  }
  case 15: {
    u32 rank = GfGameUtilHana::getPowerRank(blade);
    if (rank < 20) {
      result = GfGameUtilHana::isExecPowerRankup(blade, rank + 1);
      if (result == RESULT_HANA_UNKNOWN_0) {
        return true;
      }
      break;
    }
    result = RESULT_HANA_UNKNOWN_6;
    break;
  }
  }
  return false;
}

void GfMenuObjHanaCustom::removeParts(u32 blade, u32 parts) {
  switch (parts) {
  case 3:
  case 4:
  case 5:
    GfGameUtilHana::execEquipNArtsParts(blade, 0, GfItemHandle(0), parts - 3);
    break;
  case 6:
  case 7:
  case 8:
    GfGameUtilHana::execEquipCondenserParts(blade, 0, GfItemHandle(0), parts - 6);
    break;
  case 9:
  case 10:
  case 11:
    GfGameUtilHana::execEquipArtsParts(blade, 0, GfItemHandle(0), parts - 9);
    break;
  case 12:
  case 13:
  case 14:
    GfGameUtilHana::execEquipExtendCondenserParts(blade, 0, GfItemHandle(0), parts - 12);
    break;
  }
}

void GfMenuObjHanaCustom::expandCircuit(u32 blade, u32 parts) {
  switch (parts) {
  case 9:
  case 10:
  case 11:
  case 16:
  case 17:
  case 18:
    GfGameUtilHana::openArtsCircuit(blade, parts > 15 ? parts - 16 : parts - 9);
    break;
  case 12:
  case 13:
  case 14:
  case 19:
  case 20:
  case 21:
    GfGameUtilHana::openCondenserCircuit(blade, parts > 18 ? parts - 19 : parts - 12);
    break;
  case 15:
    GfGameUtilHana::execPowerRankup(blade, GfGameUtilHana::getPowerRank(blade) + 1);
    break;
  }
}

void GfMenuObjHanaCustom::setupItemList(ui::UIObjectAcc &acc, GfMenuItemList *list, ui::UISelectObjList *selectList) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 0; i < selectList->getSize(); i++) {
    name.format("TXT_sbpartsname@%02d", i + 1);
    GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 0, list, i, false);
    name.format("IMG_sbpartsicon@%02d", i + 1);
    GfMenuItemAdapter::createFromList(acc.searchChild(name.c_str()), 2, list, i, false);
  }
}

void GfMenuObjHanaCustom::equipParts(u32 blade, u32 parts, u32 partsId, GfItemHandle handle) {
  switch (parts) {
  case 1:
    GfGameUtilHana::execEquipRoleParts(blade, partsId, handle);
    break;
  case 2:
    GfGameUtilHana::execEquipAttributeParts(blade, partsId, handle);
    break;
  case 3:
  case 4:
  case 5:
    GfGameUtilHana::execEquipNArtsParts(blade, partsId, handle, parts - 3);
    break;
  case 6:
  case 7:
  case 8:
    GfGameUtilHana::execEquipCondenserParts(blade, partsId, handle, parts - 6);
    break;
  case 9:
  case 10:
  case 11:
    GfGameUtilHana::execEquipArtsParts(blade, partsId, handle, parts - 9);
    break;
  case 12:
  case 13:
  case 14:
    GfGameUtilHana::execEquipExtendCondenserParts(blade, partsId, handle, parts - 12);
    break;
  }
}

void GfMenuObjHanaCustom::setupPlan(ui::UIObjectAcc &acc, GfMenuIDList *list) {
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hn_enu_num"), 1, 0, true);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hn_enu_max"), 2, 0, true);
  GfMenuHanaAdapter *adapter = GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("IMG_hn_gauge"), 1, 0, true);
  if (adapter != nullptr) {
    adapter->setNumberInterpolateMode(0.2f);
  }
  ui::UIObjectAcc gauge(acc.searchChild("IMG_hn_gauge"));
  gauge.setExtType(4);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hn_ench_num"), 8, 0, true);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hn_ench_max"), 9, 0, false);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("TXT_hn_rol"), 3, 0, true);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("IMG_hn_elml"), 5, 0, true);
  GfMenuHanaAdapter::createFromReferenceIndex(acc.searchChild("IMG_hana"), 6, 0, false);
}

void GfMenuObjHanaCustom::setupItemInfo2(ui::UIObjectAcc &acc, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number, u32 blade) {
  GfMenuHanaPartsAdapter *adapter = GfMenuHanaPartsAdapter::createFromReference(acc.searchChild("TXT_ndetl_num"), 2, number, true);
  if (adapter != nullptr) {
    adapter->unknown58 = blade;
  }
}

u32 GfMenuObjHanaCustom::chkSameSlot(mm::mtl::FixedArray<GfMenuIDList *, 7> &lists, u32 parts) {
  for (u32 i = 0; i < 7; i++) {
    if (lists[i]->getContents(0).unknown00 == parts) {
      return lists[i]->getSize();
    }
  }
  return 0;
}

u32 GfMenuObjHanaCustom::getEquipSlot(mm::mtl::FixedArray<GfMenuIDList *, 7> &lists, u32 parts) {
  EquipHana *equip = GfDataHana::getEquipParts(GfMenuReference::getReferenceBladeID(0));
  u32 slot = 0;
  switch (parts) {
  case 1:
  case 2:
  case 15:
    return 1;
  case 3:
    for (u32 i = 0; i < 3; i++) {
      if (equip->unknown28[i].unknown04 != 0) {
        slot++;
      }
    }
    break;
  case 6:
    for (u32 i = 0; i < 3; i++) {
      if (equip->unknown4c[i] != 0) {
        slot++;
      }
    }
    break;
  case 9:
    for (u32 i = 0; i < 3; i++) {
      if (equip->unknown04[i].unknown04 != 0) {
        slot++;
      }
    }
    break;
  case 12:
    for (u32 i = 0; i < 3; i++) {
      if (equip->unknown52[i] != 0) {
        slot++;
      }
    }
    break;
  }
  return slot;
}

void GfMenuObjHanaCustom::clearPLanSelect(ui::UIObjectAcc &acc) {
  mm::mtl::FixStr<32> name;
  for (u32 i = 1; i < 16; i++) {
    name.format("IMG_hnptslot_base@%02d", i);
    ui::UIObjectAcc(acc.searchChild(name.c_str())).setImageIndex(0);
  }
}

u32 GfMenuObjHanaCustom::searchIdList(GfMenuIDList *list, u32 id) {
  for (u32 i = 0; i < list->getSize(); i++) {
    if (list->getContents(i).unknown00 == id) {
      return i;
    }
  }
  return 0xffffffff;
}

void GfMenuObjHanaCustom::ItemListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjHanaCustom->unknown18);
  ui::UIObjectAcc acc(handle);
  // The game reads the reference blade before the switch (0x710046de44) and uses it in case 8 (equip parts); read inside that case 15 lines differ (measured).
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  switch (event.unknown00) {
  case 1: {
    m_menuObjHanaCustom->unknown90->clear();
    m_menuObjHanaCustom->unknown90->pickupObject(acc.unknown10, "LAY_hpsub_tag@%02d", 1);
    setupItemList(acc, m_menuObjHanaCustom->m_menuItemList, m_menuObjHanaCustom->unknown90);
    ui::UICtrlCursorColor::CursorSetting setting;
    setting.unknown00 = "IMG_hpsub_sltag@%02d";
    setting.unknown08 = "TXT_sbpartsname@%02d";
    m_menuObjHanaCustom->unknown98 = ui::UICtrlCursorColor::create(handle, setting, m_menuObjHanaCustom->unknown90);
    m_menuObjHanaCustom->unknown98->open(0);
    GfMenuObjUtil::createVScrollBarPlugin(acc.searchChild("IMG_hpsub_scr_point"), m_menuObjHanaCustom->m_menuItemList, "IMG_hpsub_scr_line", true);
    ui::UIObjectAcc info(owner.searchChild("LAY_sub_window"));
    refreshItemInfo(info, m_menuObjHanaCustom->m_menuItemList, 0, 1);
    GfMenuObject::disableInput(handle);
    acc.setDisp(false);
    GfMenuObjSort::setSortLabelText(GfMenuObjSort::getSortID(0x12, 0), owner.searchChild("TXT_item_sort_label"));
    m_menuObjHanaCustom->unknown350 = 0;
    break;
  }
  case 6: {
    // The event words are read before the first call (ruling 2): at their uses the function has 696 instructions and 153 differing lines (measured).
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    m_menuObjHanaCustom->m_menuItemList->setIndex(index);
    // The game reloads the owner after getIndex before it reads the cursor (0x710046e18c to 0x710046e1a4); a call written inside the condition loads the cursor first (2 lines differ, measured).
    u32 cursor = m_menuObjHanaCustom->m_menuItemList->getIndex(true);
    if (m_menuObjHanaCustom->unknown98->inputChange(cursor)) {
      u32 type = m_menuObjHanaCustom->getPartsId();
      refreshItemList(m_menuObjHanaCustom->m_menuItemList, m_menuObjHanaCustom->unknown90, type);
      ui::UIObjectAcc info(owner.searchChild("LAY_sub_window"));
      // The game never sets x1 for the list of refreshItemInfo (0x710046e4ec onward), which never reads it (ruling 6); the owner's item list is the plausible one.
      refreshItemInfo(info, m_menuObjHanaCustom->m_menuItemList, type, 1);
      // The cursor sound test as a file-local helper (previous, index) gives the same function: 695 instructions, 0 differing lines (measured); it stays written out because this is its only user in
      // this file.
      unknown186(previous, index);
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      u32 item = m_menuObjHanaCustom->m_menuItemList->getContents(m_menuObjHanaCustom->m_menuItemList->getIndex(false)).unknown04;
      u32 type = m_menuObjHanaCustom->getPartsId();
      GfItemHandle itemHandle = m_menuObjHanaCustom->m_menuItemList->getContents(m_menuObjHanaCustom->m_menuItemList->getIndex(false)).m_itemHandle;
      // The game does not initialise the result: an initialiser adds a store (1 line differs, measured); isEquipParts sets it for every type of the list.
      RESULT_HANA result;
      if (GfMenuItemUtil::searchEquipHanaParts(type, item, itemHandle) != 0) {
        // The game stores 8 to the result slot (0x710046e6ac) and goes on to the shared error 0x12 (0x710046e6b4).
        result = RESULT_HANA_UNKNOWN_8;
      } else if (GfMenuHanaAdapter::isEquipParts(blade, type, item, result)) {
        equipParts(blade, type, item, itemHandle);
        refreshPartsList(owner, m_menuObjHanaCustom->unknown48);
        ui::UIObjectAcc info(owner.searchChild("LAY_sub_window"));
        refreshItemInfo(info, m_menuObjHanaCustom->m_menuItemList, 0, 1);
        MenuItemInfo equip;
        getEquipItem(blade, type, equip);
        m_menuObjHanaCustom->m_menuReferenceItem->m_menuItemInfo = equip;
        refreshEquipList(owner, blade);
        unknown164(handle, GfMenuTypes::unknown003_258);
        unknown163(owner.searchChild("LAY_parts_window"), GfMenuTypes::unknown003_257, 0);
        GfMenuObjUtil::playSE(0x13);
        break;
      }
      // The error code is held in a local: written inside the call it costs 697 instructions and 6 lines differ (measured).
      u32 error;
      if (result == RESULT_HANA_UNKNOWN_8) {
        error = 0x12;
      } else if (result == RESULT_HANA_UNKNOWN_12) {
        error = 0x17;
      } else {
        error = result == RESULT_HANA_UNKNOWN_13 ? 10 : 0xd;
      }
      GfMenuObjCommonText::openError(m_menuObjHanaCustom->m_menuCallContext, error, 0);
      GfMenuObjUtil::playSECommon(2);
      break;
    }
    case 2: {
      ui::UIObjectAcc info(owner.searchChild("LAY_sub_window"));
      refreshItemInfo(info, m_menuObjHanaCustom->m_menuItemList, 0, 1);
      unknown164(handle, GfMenuTypes::unknown003_258);
      unknown163(owner.searchChild("LAY_parts_window"), GfMenuTypes::unknown003_257, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    }
    case 0x11: {
      u32 table = GfMenuHanaAdapter::getSortTableId(m_menuObjHanaCustom->getPartsId());
      if (table != 0) {
        GfMenuObjSort::open(acc.unknown10, owner.searchChild("TXT_item_sort_label"), table, m_menuObjHanaCustom->unknown350);
        GfMenuObject::disableInput(handle);
        GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
      }
      break;
    }
    }
    break;
  case GfMenuTypes::unknown003_257:
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    setFadeIn(handle, 0);
    GfMenuObject::setupInputSelectionFromList(handle, *m_menuObjHanaCustom->m_menuItemList);
    GfMenuObject::enableInput(handle);
    break;
  case GfMenuTypes::unknown003_258:
    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
    setFadeOut(handle, 0);
    GfMenuObject::disableInput(handle);
    break;
  case 0x148:
    GfMenuObject::enableInput(handle);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    if (m_menuObjHanaCustom->unknown350 != event.unknown08) {
      u32 type = m_menuObjHanaCustom->getPartsId();
      u32 table = GfMenuHanaAdapter::getSortTableId(type);
      if (table != 0) {
        // The id is held in a 16 bit local: written inside the call 3 lines differ (measured).
        u16 sortId = GfMenuObjSort::getSortID(table, event.unknown08);
        m_menuObjHanaCustom->m_menuItemList->sort(sortId, false);
        m_menuObjHanaCustom->unknown350 = event.unknown08;
        refreshItemList(m_menuObjHanaCustom->m_menuItemList, m_menuObjHanaCustom->unknown90, type);
      }
    }
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjHanaCustom::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    setupMain(acc);
    GfMenuObjOperationInfo::setGuideText(0x18, 0);
    GfMenuObjMainMenu2::setSubIndexText(0x19);
    GfMenuObjMainMenu2::closeCharChange();
    setFadeIn(handle, 0);
    break;
  case 3:
    if (event.unknown08 == 2) {
      acc.setDisp(false);
      acc.setTerm();
      GfMenuObjCharSelect::returnSubMenu();
      GfMenuObject::returnFSSubLayer(m_menuObjHanaCustom);
    }
    break;
  case GfMenuTypes::unknown003_33:
    acc.setDisp(true);
    break;
  case GfMenuTypes::unknown003_34:
    setFadeOut(handle, 0);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjHanaCustom::EquipListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  // Ruling 5 (P3): the game (function start 0x710046f360) builds an accessor on the object of the owner (+0x18) first
  // (constructor call 0x710046f38c) and only destroys it at the end (destructor 0x710046f418); it is never used. The
  // original expression cannot be checked.
  ui::UIObjectAcc ownerAcc(m_menuObjHanaCustom->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    break;
  case GfMenuTypes::unknown003_33:
    refreshEquipList(acc, GfMenuReference::getReferenceBladeID(0));
    setFadeIn(handle, 2);
    break;
  case GfMenuTypes::unknown003_34:
    setFadeOut(handle, 2);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjHanaCustom::PlanListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc ownerAcc(m_menuObjHanaCustom->unknown18);
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1: {
    u32 blade = GfMenuReference::getReferenceBladeID(0);
    // The game (0x710046ed24) never sets x1 for the unused list argument of setupPlan, which is defined in this file and
    // never reads it (ruling 6); the original expression cannot be checked. unknown30 is the one of the two identifier lists of the owner that
    // getPartsId does not read.
    setupPlan(acc, m_menuObjHanaCustom->unknown30);
    setupItemInfo(ownerAcc, m_menuObjHanaCustom->m_menuItemList);
    setupItemInfo2(ownerAcc, m_menuObjHanaCustom->unknown358, blade);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

void GfMenuObjHanaCustom::initialize() {
  ui::UIObjectAcc acc(unknown18);
  u32 main = acc.searchChild("LAY_main");
// __LINE__ must be 175 as in the original file: it is the line argument of operator new.
#line 175
  unknown173(main, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this));
  attachExternalCall(0x72, main);
  u32 partsWindow = acc.searchChild("LAY_parts_window");
// __LINE__ must be 181 as in the original file: it is the line argument of operator new.
#line 181
  unknown173(partsWindow, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PartsListListener(this));
  u32 subWindow = acc.searchChild("LAY_sub_window");
// __LINE__ must be 185 as in the original file: it is the line argument of operator new.
#line 185
  unknown173(subWindow, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ItemListListener(this));
  u32 hanaMain = acc.searchChild("LAY_hana_main");
// __LINE__ must be 189 as in the original file: it is the line argument of operator new.
#line 189
  unknown173(hanaMain, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PlanListener(this));
  u32 equipList = acc.searchChild("LAY_equip_list");
// __LINE__ must be 193 as in the original file: it is the line argument of operator new.
#line 193
  unknown173(equipList, new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) EquipListListener(this));
  m_menuItemList = GfMenuItemList::create();
  ui::UISelectObjList::CreateParam createParam = {};
  createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown90 = ui::UISelectObjList::create(createParam);
  unknown28 = GfMenuIDList::create();
  ui::UIListInfoBase::SetupParam partsParam;
  partsParam.unknown08 = 12;
  partsParam.unknown10 = true;
  unknown28->setup(getAllocator(ALLOCATOR_UNKNOWN_0), partsParam);
  unknown30 = GfMenuIDList::create();
  unknown30->setup(getAllocator(ALLOCATOR_UNKNOWN_0), partsParam);
  createParam.allocator = getAllocator(ALLOCATOR_UNKNOWN_0);
  unknown38 = ui::UISelectObjList::create(createParam);
  m_menuCallContext = GfMenuCallContext::create();
  m_menuReferenceItem = GfMenuReferenceItem::unknown001();
  m_menuReferenceItem->m_menuItemInfo = MenuItemInfo();
  for (int i = 0; i < 7; i++) {
    unknown48[i] = GfMenuIDList::create();
    ui::UIListInfoBase::SetupParam slotParam;
    slotParam.unknown08 = 3;
    slotParam.unknown10 = true;
    unknown48[i]->setup(getAllocator(ALLOCATOR_UNKNOWN_0), slotParam);
  }
  unknown358 = unknown160();
  unknown358->unknown162(0);
  GfMenuObject::initialize();
}

// Inferred role: item type of each parts category of the parts list; original name unknown.
struct unknown004 {
  u32 unknown00;            // Inferred role: parts category; original member name unknown.
  ItemType::Type unknown04; // Inferred role: item type; original member name unknown.
};

static const unknown004 unknown005[] = {
    {1, ItemType::ITEM_TYPE_UNKNOWN_16},
    {2, ItemType::ITEM_TYPE_UNKNOWN_17},
    {3, ItemType::ITEM_TYPE_UNKNOWN_19},
    {4, ItemType::ITEM_TYPE_UNKNOWN_19},
    {5, ItemType::ITEM_TYPE_UNKNOWN_19},
    {6, ItemType::ITEM_TYPE_UNKNOWN_20},
    {7, ItemType::ITEM_TYPE_UNKNOWN_20},
    {8, ItemType::ITEM_TYPE_UNKNOWN_20},
    {9, ItemType::ITEM_TYPE_UNKNOWN_18},
    {10, ItemType::ITEM_TYPE_UNKNOWN_18},
    {11, ItemType::ITEM_TYPE_UNKNOWN_18},
    {12, ItemType::ITEM_TYPE_UNKNOWN_20},
    {13, ItemType::ITEM_TYPE_UNKNOWN_20},
    {14, ItemType::ITEM_TYPE_UNKNOWN_20},
};

// Same argument order as in GfMenuObjBlKizunaRing, where the forms tried are listed.
static bool isSameCall(u32 param, u32 call) { return call == param; }

// Inferred role: reads the item equipped on a part and shows it through the reference item; original name unknown.
static void unknown006(GfMenuObjHanaCustom *const &menu, u32 blade, u32 part, MenuItemInfo &equip) {
  GfMenuObjHanaCustom::getEquipItem(blade, part, equip);
  menu->m_menuReferenceItem->m_menuItemInfo = equip;
}

// Inferred helper: removes the operation guide and takes away the input; original name unknown.
static void unknown007(u32 handle) {
  GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
  GfMenuObject::disableInput(handle);
}

void GfMenuObjHanaCustom::PartsListListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc owner(m_menuObjHanaCustom->unknown18);
  ui::UIObjectAcc acc(handle);
  u32 blade = GfMenuReference::getReferenceBladeID(0);
  switch (event.unknown00) {
  case 1:
    updatePartsList(acc, m_menuObjHanaCustom->unknown28, m_menuObjHanaCustom->unknown38, m_menuObjHanaCustom->unknown48);
    setupPartsList(acc, m_menuObjHanaCustom->unknown28, m_menuObjHanaCustom->unknown38, m_menuObjHanaCustom->m_menuReferenceItem, m_menuObjHanaCustom->unknown48);
    refreshPartsList(acc, m_menuObjHanaCustom->unknown48);
    GfMenuObject::setupInputSelection(handle, 0, 7);
    unknown164(handle, GfMenuTypes::unknown003_257);
    break;
  case 6: {
    u32 index = event.unknown08;
    u32 previous = event.unknown0c;
    {
      m_menuObjHanaCustom->unknown28->getIndex(true);
      m_menuObjHanaCustom->unknown28->setIndex(index);
      u32 column = m_menuObjHanaCustom->unknown28->getIndex(true);
      mm::mtl::FixStr<32> name;
      u32 last = m_menuObjHanaCustom->unknown48[column]->getSize() - 1;
      if (m_menuObjHanaCustom->unknown80 > last) {
        m_menuObjHanaCustom->unknown80 = last;
      }
      ui::UIObjectAcc cursor(acc.searchChild("IMG_parts_cursor"));
      name.format("LAY_parts@%02d%02d", column + 1, m_menuObjHanaCustom->unknown80 + 1);
      ui::UIObjectAcc slot(acc.searchChild(name.c_str()));
      ui::UIUtil::setDockPos(cursor.unknown10, slot.unknown10, 0, true);
      GfMenuObjHanaCustom *custom = m_menuObjHanaCustom;
      u32 part = custom->unknown28->getContents(custom->unknown28->getIndex(false)).unknown00 + custom->unknown80;
      MenuItemInfo equip;
      unknown006(m_menuObjHanaCustom, blade, part, equip);
      ui::UIObjectAcc window(owner.searchChild("LAY_parts_window"));
      refreshItemInfo(window, m_menuObjHanaCustom->m_menuItemList, part, 2);
      ui::UIObjectAcc index1(acc.searchChild("TXT_hp_partsinfo_index"));
      ui::UIObjectAcc index2(acc.searchChild("TXT_hp_partsinfo_index2"));
      ui::UIObjectAcc headEnergy(acc.searchChild("LAY_head_en"));
      ui::UIObjectAcc headPower(acc.searchChild("LAY_head_pow"));
      ui::UIObjectAcc headName(acc.searchChild("TXT_head_name@01"));
      index1.setDisp(part != 15);
      headEnergy.setDisp(part != 15);
      index2.setDisp(part == 15);
      headPower.setDisp(part == 15);
      headName.setDisp(part != 15);
      m_menuObjHanaCustom->unknown358->unknown0c = part;
    }
    if (previous != 0xffffffff && index != previous) {
      GfMenuObjUtil::playSECommonCursor();
    }
    break;
  }
  case 8:
    switch (event.unknown0c) {
    case 1: {
      GfMenuObjHanaCustom *custom = m_menuObjHanaCustom;
      u32 part = custom->unknown28->getContents(custom->unknown28->getIndex(false)).unknown00 + custom->unknown80;
      if (isExpand(blade, part)) {
        ui::UIObjectAcc ether(owner.searchChild("LAY_need_ether"));
        ether.setDisp(true);
        RESULT_HANA result;
        if (!isExpandCircuit(blade, part, result)) {
          u32 error = result == RESULT_HANA_UNKNOWN_3 ? 0xc : 0xb;
          GfMenuObjCommonText::openError(m_menuObjHanaCustom->m_menuCallContext, error, 0);
          GfMenuObject::setCallContextEventHandler(m_menuObjHanaCustom->m_menuCallContext, acc.unknown10);
          m_menuObjHanaCustom->unknown348 = 1;
          GfMenuObjUtil::playSECommon(2);
        } else {
          m_menuObjHanaCustom->m_menuCallContext->reset();
          u32 text = part == 15 ? 0xd3 : 0x45;
          GfMenuObjCommonText::open(m_menuObjHanaCustom->m_menuCallContext, text, 0);
          GfMenuObject::setCallContextEventHandler(m_menuObjHanaCustom->m_menuCallContext, acc.unknown10);
          m_menuObjHanaCustom->unknown348 = 0;
        }
        break;
      }
      RESULT_HANA openResult;
      if (isExpandParts(part) && !GfMenuHanaAdapter::isOpenCircuit(blade, part, openResult)) {
        GfMenuObjCommonText::openError(m_menuObjHanaCustom->m_menuCallContext, 0x10, 0);
        GfMenuObjUtil::playSECommon(2);
        break;
      }
      for (u32 i = 0; i < sizeof(unknown005) / sizeof(unknown005[0]); i++) {
        if (unknown005[i].unknown00 == part) {
          updateItemList(m_menuObjHanaCustom->m_menuItemList, unknown005[i].unknown04);
          u16 sortId = GfMenuObjSort::getSortID(GfMenuHanaAdapter::getSortTableId(part), 0);
          m_menuObjHanaCustom->m_menuItemList->sort(sortId, false);
          break;
        }
      }
      if (m_menuObjHanaCustom->m_menuItemList->getSize() != 0) {
        GfMenuObjSort::setSortLabelText(GfMenuObjSort::getSortID(GfMenuHanaAdapter::getSortTableId(part), 0), owner.searchChild("TXT_item_sort_label"));
        m_menuObjHanaCustom->unknown350 = 0;
        unknown164(handle, GfMenuTypes::unknown003_258);
        unknown163(owner.searchChild("LAY_sub_window"), GfMenuTypes::unknown003_257, 0);
        GfMenuObjUtil::playSECommonDecide();
      } else {
        GfMenuObjUtil::playSECommon(2);
      }
      break;
    }
    case 2:
      unknown164(handle, GfMenuTypes::unknown003_258);
      unknown163(owner.searchChild("LAY_main"), GfMenuTypes::unknown003_34, 0);
      GfMenuObjUtil::playSECommonCancel();
      break;
    case 10: {
      GfMenuObjHanaCustom *custom = m_menuObjHanaCustom;
      u32 part = custom->unknown28->getContents(custom->unknown28->getIndex(false)).unknown00 + custom->unknown80;
      if (part == 1 || part == 2 || part == 15) {
        GfMenuObjCommonText::openError(m_menuObjHanaCustom->m_menuCallContext, 0x11, 0);
        GfMenuObjUtil::playSECommon(2);
        break;
      }
      if (GfMenuHanaAdapter::getEquipParts(blade, part) != 0) {
        removeParts(blade, part);
        refreshPartsList(acc, m_menuObjHanaCustom->unknown48);
        refreshEquipList(owner, blade);
        MenuItemInfo &item = m_menuObjHanaCustom->m_menuReferenceItem->m_menuItemInfo;
        item.unknown00 = ItemType::ITEM_TYPE_UNKNOWN_0;
        item.unknown04 = 0;
        item.unknown08 = 0;
        item.m_itemHandle = GfItemHandle(0);
        GfMenuObjUtil::playSECommonCancel();
      }
      break;
    }
    case 11: {
      u32 column = m_menuObjHanaCustom->unknown28->getIndex(true);
      int row = m_menuObjHanaCustom->unknown80 + 1;
      int size = m_menuObjHanaCustom->unknown48[column]->getSize();
      int next = row < size ? row : 0;
      m_menuObjHanaCustom->unknown80 = next;
      mm::mtl::FixStr<32> name;
      name.format("LAY_parts@%02d%02d", column + 1, next + 1);
      ui::UIObjectAcc slot(acc.searchChild(name.c_str()));
      ui::UIObjectAcc cursor(acc.searchChild("IMG_parts_cursor"));
      ui::UIUtil::setDockPos(cursor.unknown10, slot.unknown10, 0, true);
      cursor.setDisp(true);
      u32 current = m_menuObjHanaCustom->unknown80;
      GfMenuIDList *list = m_menuObjHanaCustom->unknown48[column];
      u32 part = list->getContents(current).unknown00;
      MenuItemInfo equip;
      unknown006(m_menuObjHanaCustom, blade, part, equip);
      m_menuObjHanaCustom->unknown358->unknown0c = part;
      GfMenuObjUtil::playSECommonCursor();
      break;
    }
    case 12: {
      u32 column = m_menuObjHanaCustom->unknown28->getIndex(true);
      int row = m_menuObjHanaCustom->unknown80 - 1;
      if (row < 0) {
        row = m_menuObjHanaCustom->unknown48[column]->getSize() - 1;
      }
      m_menuObjHanaCustom->unknown80 = row;
      mm::mtl::FixStr<32> name;
      name.format("LAY_parts@%02d%02d", column + 1, row + 1);
      ui::UIObjectAcc slot(acc.searchChild(name.c_str()));
      ui::UIObjectAcc cursor(acc.searchChild("IMG_parts_cursor"));
      ui::UIUtil::setDockPos(cursor.unknown10, slot.unknown10, 0, true);
      cursor.setDisp(true);
      GfMenuIDList *list = m_menuObjHanaCustom->unknown48[column];
      u32 current = m_menuObjHanaCustom->unknown80;
      u32 part = list->getContents(current).unknown00;
      MenuItemInfo equip;
      unknown006(m_menuObjHanaCustom, blade, part, equip);
      m_menuObjHanaCustom->unknown358->unknown0c = part;
      GfMenuObjUtil::playSECommonCursor();
      break;
    }
    case 13: {
      int shown = m_menuObjHanaCustom->unknown34c;
      u32 equipList = owner.searchChild("LAY_equip_list");
      if (shown == 0) {
        unknown164(equipList, GfMenuTypes::unknown003_33);
        ui::UIObjectAcc info(owner.searchChild("LAY_parts_info"));
        GfMenuObject::hookCtrlEvent(info.unknown10, GfMenuObjUtil::setCommonFadeOut(info.unknown10, 2, 2));
        m_menuObjHanaCustom->unknown34c = 1;
      } else {
        unknown164(equipList, GfMenuTypes::unknown003_34);
        ui::UIObjectAcc info(owner.searchChild("LAY_parts_info"));
        GfMenuObject::hookCtrlEvent(info.unknown10, GfMenuObjUtil::setCommonFadeIn(info.unknown10, 1, 2));
        m_menuObjHanaCustom->unknown34c = 0;
      }
      GfMenuObjUtil::playSECommonDecide();
      break;
    }
    }
    break;
  case 0x41: {
    m_menuObjHanaCustom->m_menuItemList->getContents(m_menuObjHanaCustom->m_menuItemList->getIndex(false));
    if (isSameCall(event.unknown08, m_menuObjHanaCustom->m_menuCallContext->unknown0c)) {
      if ((event.unknown10 | m_menuObjHanaCustom->unknown348) == 0) {
        u32 part = m_menuObjHanaCustom->getPartsId();
        expandCircuit(blade, part);
        m_menuObjHanaCustom->unknown338 = 0;
        m_menuObjHanaCustom->unknown0a8.unknown005();
        m_menuObjHanaCustom->unknown0a8.unknown002(&GfMenuObjHanaCustom::seqLineAnime);
        unknown164(handle, GfMenuTypes::unknown003_258);
      }
      ui::UIObjectAcc ether(owner.searchChild("LAY_need_ether"));
      ether.setDisp(false);
    }
    break;
  }
  case GfMenuTypes::unknown003_257: {
    ui::UIObjectAcc cursor(acc.searchChild("IMG_parts_cursor"));
    cursor.setDisp(true);
    GfMenuObjOperationInfo::add(handle, 0, 0, 0);
    GfMenuObject::enableInput(handle);
    break;
  }
  case GfMenuTypes::unknown003_258:
    unknown007(handle);
    break;
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

} // namespace gf

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjHanaCustom>(const mm::mtl::Delegate<bool()> *);
