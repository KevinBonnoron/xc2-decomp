#include "gf/menu/gf_menu_bdat.h"

#include "bdat.h"
#include "framework/lang_util.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_item.h"
#include "ui/ui_str.h"

namespace gf {

namespace {

struct unknown001 {
  u32 unknown00;         // Inferred role: language type; original member name unknown.
  const char *unknown08; // Inferred role: sort key column name of the language; original member name unknown.
};

// Inferred role: sort key column name of each language; original name unknown.
const unknown001 unknown002[] = {
    {0, "sortJP"},
    {3, "sortGE"},
    {2, "sortFR"},
    {5, "sortSP"},
    {4, "sortIT"},
    {12, "sortGB"},
    {6, "sortCN"},
    {11, "sortTW"},
};

} // namespace

u8 *GfMenuBdat::s_BdatArray[7];

u8 *GfMenuBdat::getFP(u32 bdat) {
  if (bdat < 7) {
    return s_BdatArray[bdat];
  }
  return nullptr;
}

void GfMenuBdat::initialize() {
  // Inferred role: BDAT table names loaded by initialize; original name unknown.
  static const char *const unknown003[] = {"MNU_OffsetList", "MNU_IconList", "MNU_Layer", "FLD_FieldSkillList", "ITM_CollectionList", "itm_collection", "BTL_Arts_Dr"};

  for (u32 i = 0; i < sizeof(unknown003) / sizeof(unknown003[0]); i++) {
    s_BdatArray[i] = Bdat::getFP(unknown003[i]);
  }
}

u32 GfMenuBdat::getValueLevel(u8 *bdat, u32 value) {
  int top = Bdat::getIdTop(bdat);
  if (Bdat::getIdCount(bdat) < 2) {
    return 1;
  }

  u32 first = Bdat::getVal(bdat, "value", top).valueU32;
  u32 second = Bdat::getVal(bdat, "value", top + 1).valueU32;
  if (first > second) {
    for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
      if (Bdat::getVal(bdat, "value", top + i).valueU32 <= value) {
        return i + 1;
      }
    }
  } else {
    for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
      if (Bdat::getVal(bdat, "value", top + i).valueU32 >= value) {
        return i + 1;
      }
    }
  }
  return Bdat::getIdCount(bdat);
}

bool GfMenuBdat::isValidBdatID(u8 *bdat, int id) {
  if (bdat == nullptr || id < Bdat::getIdTop(bdat)) {
    return false;
  }

  return id < Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat);
}

void GfMenuBdat::getMenuOffset(int id, MenuOffset &offset) {
  u8 *bdat = s_BdatArray[0];
  if (isValidBdatID(bdat, id)) {
    offset.unknown00.x = Bdat::getVal(bdat, "offs_x", id).valueF32;
    offset.unknown00.y = Bdat::getVal(bdat, "offs_y", id).valueF32;
    offset.unknown00.z = Bdat::getVal(bdat, "offs_z", id).valueF32;
    offset.unknown10 = Bdat::getVal(bdat, "bone_name", id).valueString;
    if (*offset.unknown10 == '\0') {
      offset.unknown10 = nullptr;
    }
  }
}

u32 GfMenuBdat::getIconImageIndex(int icon) {
  u8 *bdat = s_BdatArray[1];
  if (isValidBdatID(bdat, icon)) {
    return Bdat::getVal(bdat, "icon_index", icon).valueU8;
  }

  return 0;
}

u32 GfMenuBdat::getTopDriverIconID() { return 199; }

u32 GfMenuBdat::getTopBladeIconID() { return 207; }

int GfMenuBdat::getFieldSkillTypeMax() { return Bdat::getIdCount(s_BdatArray[3]); }

// The game returns u16 here (0x71003b8dbc): the caller's zeroext return attribute differs from the callee's int return, so clang does not tail-call
// Bdat::getIdTop (frame and bl, no extension), while getFieldSkillTypeMax above tail-calls getIdCount.
u16 GfMenuBdat::getFieldSkillTypeTop() { return Bdat::getIdTop(s_BdatArray[3]); }

u8 *GfMenuBdat::getItemDataFP(u8 itemType, u16 item) {
  switch (itemType) {
  case ItemType::ITEM_TYPE_UNKNOWN_1:
    return GfDataBdat::getFP(BDAT_ITM_PC_WPN_CHIP);
  case ItemType::ITEM_TYPE_UNKNOWN_2:
    return GfDataBdat::getFP(BDAT_ITM_PC_EQUIP);
  case ItemType::ITEM_TYPE_UNKNOWN_3:
    return GfDataBdat::getFP(BDAT_ITM_ORB_EQUIP);
  case ItemType::ITEM_TYPE_UNKNOWN_5:
    return GfDataBdat::getFP(BDAT_ITM_SALVAGE_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_6:
    return GfDataBdat::getFP(BDAT_ITM_PRECIOUS_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_7:
    return GfDataBdat::getFP(BDAT_ITM_COLLECTION_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_8:
    return GfDataBdat::getFP(BDAT_ITM_TRESURE_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_9:
    return GfDataBdat::getFP(BDAT_ITM_ORB);
  case ItemType::ITEM_TYPE_UNKNOWN_10:
    return GfDataBdat::getFP(BDAT_ITM_FAVORITE_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_11:
    return GfDataBdat::getFP(BDAT_ITM_CRYSTAL_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_12:
    return GfDataBdat::getFP(BDAT_ITM_BOOSTER_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_14:
    return GfDataBdat::getFP(BDAT_ITM_INFO_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_15:
    return GfDataBdat::getFP(BDAT_ITM_EVENT_LIST);
  case ItemType::ITEM_TYPE_UNKNOWN_16:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ROLE);
  case ItemType::ITEM_TYPE_UNKNOWN_17:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ATR);
  case ItemType::ITEM_TYPE_UNKNOWN_18:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ARTS_ENH);
  case ItemType::ITEM_TYPE_UNKNOWN_19:
    return GfDataBdat::getFP(BDAT_ITM_HANA_NARTS_SET);
  case ItemType::ITEM_TYPE_UNKNOWN_20:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ASSIST);
  default:
    return nullptr;
  }
}

u8 *GfMenuBdat::getItemTextFP(u8 itemType, u16 item) {
  switch (itemType) {
  case ItemType::ITEM_TYPE_UNKNOWN_1:
    return GfDataBdat::getFP(BDAT_ITM_PCWPNCHIP_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_2:
    return GfDataBdat::getFP(BDAT_ITM_PCEQUIP);
  case ItemType::ITEM_TYPE_UNKNOWN_3:
    return GfDataBdat::getFP(BDAT_ITM_ORB_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_5:
    return GfDataBdat::getFP(BDAT_ITM_SALVAGE);
  case ItemType::ITEM_TYPE_UNKNOWN_6:
    return GfDataBdat::getFP(BDAT_ITM_PRECIOUS);
  case ItemType::ITEM_TYPE_UNKNOWN_7:
    return GfDataBdat::getFP(BDAT_ITM_COLLECTION);
  case ItemType::ITEM_TYPE_UNKNOWN_8:
    return GfDataBdat::getFP(BDAT_ITM_TRESURE);
  case ItemType::ITEM_TYPE_UNKNOWN_9:
    return GfDataBdat::getFP(BDAT_ITM_ORB_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_10:
    return GfDataBdat::getFP(BDAT_ITM_FAVORITE);
  case ItemType::ITEM_TYPE_UNKNOWN_11:
    return GfDataBdat::getFP(BDAT_ITM_CRYSTAL);
  case ItemType::ITEM_TYPE_UNKNOWN_12:
    return GfDataBdat::getFP(BDAT_ITM_BOOSTER);
  case ItemType::ITEM_TYPE_UNKNOWN_14:
    return GfDataBdat::getFP(BDAT_ITM_INFO);
  case ItemType::ITEM_TYPE_UNKNOWN_15:
    return GfDataBdat::getFP(BDAT_ITM_EVT);
  case ItemType::ITEM_TYPE_UNKNOWN_16:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ROLE_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_17:
    return GfDataBdat::getFP(BDAT_ITM_HANA_ATR_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_18:
    return GfDataBdat::getFP(BDAT_ITM_ORB_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_19:
    return GfDataBdat::getFP(BDAT_ITM_HANA_NARTS_SET_MS);
  case ItemType::ITEM_TYPE_UNKNOWN_20:
    return GfDataBdat::getFP(BDAT_ITM_ORB_MS);
  default:
    return nullptr;
  }
}

void GfMenuBdat::getFieldSkillName(u16 skill, ui::UIStr &name) {
  u8 *list = GfDataBdat::getFP(BDAT_FLD_FIELD_SKILL_LIST);
  u8 *text = GfDataBdat::getFP(BDAT_FLD_FIELDSKILLTXT);
  if (list != nullptr && text != nullptr) {
    ui::UIStr str(text, Bdat::getVal(list, "Name", skill).valueU16);
    name.copy(str);
  }
}

u32 GfMenuBdat::getIconIDFromArtsID(u16 arts) {
  u8 *bdat = s_BdatArray[6];
  if (isValidBdatID(bdat, arts)) {
    u16 icon = Bdat::getVal(bdat, "UI", arts).valueU16;
    if (icon == 0) {
      icon = 1;
    }
    return icon;
  }
  return 1;
}

// 0x71003b9078. The table id is a narrow `u16` local: the zero test is `and w9, w8, #0xffff; cbz w9` and the
// argument of the "Price" lookup extends the value again (`and w2, w8, #0xffff`); a `table.valueU16 != 0` test
// widens first and gives 53 instructions (one shared `and`) against the game's 56.
u32 GfMenuBdat::getShopInnPrice(u32 shop) {
  u32 price = 0;
  u8 *list = GfDataBdat::getFP(BDAT_MNU_SHOP_LIST);
  u8 *inn = GfDataBdat::getFP(BDAT_MNU_SHOP_INN);
  if (list != nullptr && inn != nullptr && isValidBdatID(list, shop)) {
    Bdat::uVal type = Bdat::getVal(list, "ShopType", shop);
    u16 table = Bdat::getVal(list, "TableID", shop).valueU16;
    if (type.valueU8 == 2 && table) {
      price = Bdat::getVal(inn, "Price", table).valueU16;
    }
  }
  return price;
}

int GfMenuBdat::getIconIDFromWeatherType(u32 weatherType) { return weatherType + 167; }

const char *GfMenuBdat::getSortKeyName() {
  u32 lang = fw::LangUtil::getLangType();
  for (u32 i = 0; i < sizeof(unknown002) / sizeof(unknown002[0]); i++) {
    if (unknown002[i].unknown00 == lang) {
      return unknown002[i].unknown08;
    }
  }
  return nullptr;
}

u8 *GfMenuBdat::getBladeDataFP(u32 blade, u32 &id) {
  u8 *bdat;
  if (GfDataBlade::isCommonBlade(blade)) {
    bdat = GfDataBdat::getFP(BDAT_BLD_NAME_LIST);
    blade = GfDataBlade::getBLD_NameList(blade);
  } else {
    bdat = GfDataBdat::getFP(BDAT_CHR_BL);
  }

  id = blade;
  return bdat;
}

} // namespace gf
