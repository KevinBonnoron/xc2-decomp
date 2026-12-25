#include "gf/util/gf_equip_util.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_driver_arts.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_item_id.h"
#include "gf/game/item/gf_item_box.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_scom.h"
#include "gf/util/gf_item_util.h"

namespace gf {

// Inferred role: enhance effect of an accessory, 0 without one; original name unknown.
static u32 unknown002(u32 accessory) {
  u32 enhance = GfBdatItem::get()->getPcEquipEnhance1(accessory);
  return enhance != 0 ? GfBdatBtl::get()->getBTL_EnhanceEnhanceEffect(enhance) : 0;
}

bool GfEquipUtil::isEquipBladeChip(u32 blade, u32 chip) {
  if (GfItemUtil::getItemBoxCount(chip) == 0) {
    return false;
  }
  return GfDataBlade::getBladeWeaponByRank(blade, chip) != 0;
}

void GfEquipUtil::equipBladeChip(u32 blade, u32 chip) {
  GfDataBlade::getBladeWeapon(blade);
  if (GfItemUtil::getItemBoxCount(chip) != 0) {
    GfItemUtil::addItemBox(chip, -1);
  }
  GfDataBlade::setBladeWeapon(blade, GfDataBlade::getBladeWeaponByRank(blade, chip));
  GfReqCommand::reqRebuildPartyWeapon(blade);
}

u32 GfEquipUtil::getEquipDriverAcce(u32 driver, u32 slot) { return GfDataDriver::getEquipAcce(driver, slot); }

bool GfEquipUtil::equipDriverAcce(u32 driver, u32 slot, u32 accessory, GfItemHandle handle) {
  GfDataItem::getItemType(accessory);
  u32 oldAccessory = GfDataDriver::getEquipAcce(driver, slot);
  if (oldAccessory != 0) {
    GfItemHandle oldHandle = GfDataDriver::getEquipAcceHandle(driver, slot);
    GfDataDriver::setEquipAcce(driver, slot, 0);
    GfDataDriver::setEquipAcceHandle(driver, slot, GfItemHandle(0));
    if (oldHandle.value != 0) {
      GfItemUtil::setEquipFlag(oldAccessory, oldHandle, false);
    } else if (GfItemUtil::isEnableAddItemBox(oldAccessory, 1)) {
      GfItemUtil::addItemBox(oldAccessory, 1);
    } else if (GfDataItem::isEnableSell(oldAccessory)) {
      SCOM_ADD_MONEY::create(GfDataItem::getPrice(oldAccessory));
    }
  }

  if (handle.value == 0) {
    handle = GfItemUtil::getNoEquipItemHandle(accessory);
  }
  GfItemUtil::setEquipFlag(accessory, handle, true);
  GfDataDriver::setEquipAcce(driver, slot, accessory);
  GfDataDriver::setEquipAcceHandle(driver, slot, handle);
  return true;
}

u32 GfEquipUtil::getEquipAcceResult(u32 driver, u32 slot, u32 accessory) { return getEquipAcceResult(GfDataDriver::getSDataDriver(driver), slot, accessory); }

u32 GfEquipUtil::getEquipAcceResult(const SDataDriver &dataDriver, u32 slot, u32 accessory) {
  if (GfDataItem::getItemType(accessory) != ItemType::ITEM_TYPE_UNKNOWN_2) {
    return EQUIP_RESULT_UNKNOWN_1;
  }
  if (GfItemBox::get()->countItem(accessory) == 0) {
    return EQUIP_RESULT_UNKNOWN_6;
  }

  u32 effect = unknown002(accessory);
  if (effect != 0) {
    // Declared outside the loop: with `u32 i` in the for statement the game's test of the loop exit is lost.
    u32 i;
    for (i = 0; i < 2; i++) {
      if (slot == i) {
        continue;
      }
      u32 equip = GfDataDriver::getEquipAcce(dataDriver, i);
      if (equip == 0) {
        continue;
      }
      if (unknown002(equip) == effect) {
        return EQUIP_RESULT_UNKNOWN_4;
      }
    }
  }

  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (dataDriver.unknown22) {
  case 1:
    if (!bdatItem->isPcEquipFlagEqPC01(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 2:
    if (!bdatItem->isPcEquipFlagEqPC02(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 3:
    if (!bdatItem->isPcEquipFlagEqPC03(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 4:
    if (!bdatItem->isPcEquipFlagEqPC04(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 5:
    if (!bdatItem->isPcEquipFlagEqPC05(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 6:
    if (!bdatItem->isPcEquipFlagEqPC06(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 7:
    if (!bdatItem->isPcEquipFlagEqPC07(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 8:
    if (!bdatItem->isPcEquipFlagEqPC08(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  case 9:
    if (!bdatItem->isPcEquipFlagEqPC09(accessory)) {
      return EQUIP_RESULT_UNKNOWN_5;
    }
    break;
  default:
    return EQUIP_RESULT_UNKNOWN_5;
  }
  return EQUIP_RESULT_UNKNOWN_0;
}

u32 GfEquipUtil::getEquipOrbMax(u32 blade) { return GfDataBlade::getEquipOrbMax(blade); }

u32 GfEquipUtil::getEquipBladeOrb(u32 blade, u32 slot) { return GfDataBlade::getEquipOrb(blade, slot); }

bool GfEquipUtil::equipBladeOrb(u32 blade, u32 orb, u32 slot, GfItemHandle handle) {
  u32 oldOrb = GfDataBlade::getEquipOrb(blade, slot);
  if (oldOrb != 0) {
    GfItemHandle oldHandle = GfDataBlade::getEquipOrbHandle(blade, slot);
    if (oldHandle.value != 0) {
      GfItemUtil::setEquipFlag(oldOrb, oldHandle, false);
    } else {
      GfDataBlade::setEquipOrb(blade, 0, slot);
      if (GfItemUtil::isEnableAddItemBox(oldOrb, 1)) {
        GfItemUtil::addItemBox(oldOrb, 1);
      } else if (GfDataItem::isEnableSell(oldOrb)) {
        SCOM_ADD_MONEY::create(GfDataItem::getPrice(oldOrb));
      }
    }
  }

  if (handle.value == 0) {
    handle = GfItemUtil::getNoEquipItemHandle(orb);
  }
  GfItemUtil::setEquipFlag(orb, handle, true);
  GfDataBlade::setEquipOrb(blade, orb, slot);
  GfDataBlade::setEquipOrbHandle(blade, handle, slot);
  return true;
}

u32 GfEquipUtil::getEquipOrbResult(u32 blade, u32 orb, u32 slot) {
  if (GfDataItem::getItemType(orb) != ItemType::ITEM_TYPE_UNKNOWN_3) {
    return EQUIP_RESULT_UNKNOWN_1;
  }
  if (GfItemUtil::getItemBoxCount(orb) == 0) {
    return EQUIP_RESULT_UNKNOWN_6;
  }

  GfBdatItem *bdatItem = GfBdatItem::get();
  GfBdatBtl *bdatBtl = GfBdatBtl::get();
  u32 enhanceCategory = bdatItem->getEquipOrbEnhanceCategory(orb);
  u32 equipOrbMax = GfDataBlade::getEquipOrbMax(blade);
  for (u32 i = 0; i < equipOrbMax; i++) {
    u32 equipOrb = GfDataBlade::getEquipOrb(blade, i);
    if (slot != i && equipOrb != 0 && bdatItem->getEquipOrbEnhanceCategory(equipOrb) == enhanceCategory) {
      return EQUIP_RESULT_UNKNOWN_3;
    }
  }

  u32 effect = bdatBtl->getBTL_EnhanceEnhanceEffect(bdatItem->getEquipOrbEnhance(orb));
  equipOrbMax = GfDataBlade::getEquipOrbMax(blade);
  for (u32 i = 0; i < equipOrbMax; i++) {
    u32 equipOrb = GfDataBlade::getEquipOrb(blade, i);
    if (slot != i && equipOrb != 0 && effect == bdatBtl->getBTL_EnhanceEnhanceEffect(bdatItem->getEquipOrbEnhance(equipOrb))) {
      return EQUIP_RESULT_UNKNOWN_4;
    }
  }

  if (slot == static_cast<u32>(-1) && GfDataBlade::isEquipOrbFull(blade)) {
    return EQUIP_RESULT_UNKNOWN_2;
  }
  return EQUIP_RESULT_UNKNOWN_0;
}

u32 GfEquipUtil::execWpUpItem(u32 driver, u32 item, u32 weaponType) {
  if (item >= ITEM_UNKNOWN_25405 && item <= ITEM_UNKNOWN_25407) {
    if (GfItemUtil::getItemBoxCount(item) == 0) {
      return EQUIP_RESULT_UNKNOWN_6;
    }
    GfDataDriverArts::addWp(driver, weaponType, GfBdatItem::get()->getPreciousType(item));
    GfItemUtil::addItemBox(item, -1);
    return EQUIP_RESULT_UNKNOWN_0;
  }
  return EQUIP_RESULT_UNKNOWN_1;
}

} // namespace gf
