#include "gf/data/gf_data_hana.h"
#include "bdat.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_msg.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_manager.h"

namespace gf {

constexpr u32 HANA_UNKNOWN_3 = 3;                         // Inferred role: hana count; original name unknown.
constexpr u32 HANA_UNKNOWN_1004 = BLADE_UNKNOWN_1005 - 1; // Inferred role: hana base first; original name unknown.
constexpr u32 CIRCUIT_UNKNOWN_3 = 3;                      // Inferred role: extend circuit first; original name unknown.
constexpr u32 RANK_UNKNOWN_20 = 20;                       // Inferred role: power rank max; original name unknown.

void EquipHana::setArtsParts(u32 parts, u32 handle, u32 index) {
  unknown04[index].unknown04 = parts;
  unknown04[index].unknown0a = handle;
  unknown04[index].m_artsEnhance = GfBdatItem::get()->getITM_HanaArtsEnhEnhance(parts);
}

void EquipHana::setNArtsParts(u32 parts, u32 handle, u32 index) {
  unknown28[index].unknown04 = parts;
  unknown28[index].unknown0a = handle;
  unknown28[index].m_artsEnhance = GfBdatItem::get()->getITM_HanaNArtsSetNArts(parts);
  unknown28[index].unknown02 = GfBdatItem::get()->getITM_HanaNArtsSetNArtsRecastRev(parts);
}

u16 EquipHana::getCondenserEnahnce(u32 slot) const {
  if (unknown4c[slot] == 0) {
    return 0;
  }
  return GfBdatItem::get()->getITM_HanaAssistEnhance(unknown4c[slot]);
}

u16 EquipHana::getExtendCondenserEnahnce(u32 slot) const {
  if (unknown52[slot] == 0) {
    return 0;
  }
  return GfBdatItem::get()->getITM_HanaAssistEnhance(unknown52[slot]);
}

bool GfDataHana::getRoleName(u8 *&bdat, u32 &textId, u32 parts) {
  textId = GfBdatItem::get()->getITM_HanaRoleName(parts);
  bdat = GfBdatMsg::getFpBtlHanaRole();
  return textId != 0;
}

bool GfDataHana::getAttributeName(u8 *&bdat, u32 &textId, u32 parts) {
  textId = GfBdatItem::get()->getITM_HanaAtrName(parts);
  bdat = GfBdatMsg::getFpBtlHanaAtr();
  return textId != 0;
}

bool GfDataHana::getArtsName(u8 *&bdat, u32 &textId, u32 parts) {
  textId = GfBdatItem::get()->getITM_HanaArtsEnhName(parts);
  bdat = GfBdatMsg::getFpOrb();
  return textId != 0;
}

bool GfDataHana::getNArtsName(u8 *&bdat, u32 &textId, u32 parts) {
  textId = GfBdatItem::get()->getITM_HanaNArtsSetName(parts);
  bdat = GfBdatMsg::getFpBtlHanaNArts();
  return textId != 0;
}

bool GfDataHana::getAssistName(u8 *&bdat, u32 &textId, u32 parts) {
  textId = GfBdatItem::get()->getITM_HanaAssistName(parts);
  bdat = GfBdatMsg::getFpOrb();
  return textId != 0;
}

bool GfDataHana::isValid(u32 blade) { return blade - BLADE_UNKNOWN_1005 < HANA_UNKNOWN_3; }

u32 GfDataHana::getRole(u32 blade) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleRole(GfDataBlade::getSDataBlade(blade).m_equipParts.unknown00);
}

u32 GfDataHana::getCondenserNum(u32 blade) { return GfBdatBtl::get()->getBTL_HanaBaseNCondNum(blade - HANA_UNKNOWN_1004); }

EquipHana *GfDataHana::getEquipParts(SDataBlade &dataBlade) { return &dataBlade.m_equipParts; }

u32 GfDataHana::getExtendCondenserNum(u32 blade) { return GfBdatBtl::get()->getBTL_HanaBaseECondNum(blade - HANA_UNKNOWN_1004); }

bool GfDataHana::isOpenCircuit(SDataBlade &dataBlade, u32 circuit) { return (dataBlade.unknown706 & 1 << circuit) != 0; }

u32 GfDataHana::getAttribute(u32 blade) {
  u32 attribute = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown02;
  if (attribute == 0) {
    return 0;
  }

  return GfBdatItem::get()->getITM_HanaAtrAtr(attribute);
}

u16 GfDataHana::getArtsEnhance(u32 blade, u32 slot) { return GfDataBlade::getSDataBlade(blade).m_equipParts.unknown04[slot].m_artsEnhance; }

EquipHana *GfDataHana::getEquipParts(u32 blade) { return &GfDataBlade::getSDataBlade(blade).m_equipParts; }

u32 GfDataHana::getParmor(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRolePArmor(role);
}

u32 GfDataHana::getEarmor(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleEArmor(role);
}

u32 GfDataHana::getHpMaxRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleHpMaxRev(role);
}

u32 GfDataHana::getStrengthRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleStrengthRev(role);
}

u32 GfDataHana::getPowerEtherRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRolePowEtherRev(role);
}

u32 GfDataHana::getDexRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleDexRev(role);
}

u32 GfDataHana::getAgilityRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleAgilityRev(role);
}

u32 GfDataHana::getLuckRev(u32 blade) {
  u32 role = getEquipParts(blade)->unknown00;
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleLuckRev(role);
}

u32 GfDataHana::getEther() { return GfDataManager::getDataGame()->m_ether; }

void GfDataHana::setEther(u32 ether) { GfDataManager::getDataGame()->m_ether = ether; }

u32 GfDataHana::getNartsNum(u32 blade) { return GfBdatBtl::get()->getBTL_HanaBaseNArtsNum(blade - HANA_UNKNOWN_1004); }

u32 GfDataHana::getNeedArtsEther(u32 blade, u32 circuit) { return GfBdatBtl::get()->getBTL_HanaBaseCircuitNum(blade - HANA_UNKNOWN_1004, circuit); }

u32 GfDataHana::getNeedExtendCircuitEther(u32 blade, u32 circuit) { return GfBdatBtl::get()->getBTL_HanaBaseCircuitNum(blade - HANA_UNKNOWN_1004, circuit + CIRCUIT_UNKNOWN_3); }

u32 GfDataHana::getNeedRolePartsEther(u32 parts) { return GfBdatItem::get()->getITM_HanaRoleNeedEther(parts); }

u32 GfDataHana::getNeedAttributePartsEther(u32 parts) { return GfBdatItem::get()->getITM_HanaAtrNeedEther(parts); }

u32 GfDataHana::getNeedArtsPartsEther(u32 parts) { return GfBdatItem::get()->getITM_HanaArtsEnhNeedEther(parts); }

u32 GfDataHana::getNeedNArtsPartsEther(u32 parts) { return GfBdatItem::get()->getITM_HanaNArtsSetNeedEther(parts); }

u32 GfDataHana::getNeedCondenserPartsEther(u32 parts) { return GfBdatItem::get()->getITM_HanaAssistNeedEther(parts); }

u32 GfDataHana::getDefaultRoleParts(u32 blade) { return GfBdatBtl::get()->getBTL_HanaChipsetRoleParts(blade - HANA_UNKNOWN_1004); }

u32 GfDataHana::getDefaultAttributeParts(u32 blade) { return GfBdatBtl::get()->getBTL_HanaChipsetAtrParts(blade - HANA_UNKNOWN_1004); }

u32 GfDataHana::getDefaultNArtsParts(u32 blade, u32 slot) { return GfBdatBtl::get()->getBTL_HanaChipsetNArtsParts(blade - HANA_UNKNOWN_1004, slot); }

u32 GfDataHana::getDefaultCondenserParts(u32 blade, u32 slot) { return GfBdatBtl::get()->getBTL_HanaChipsetNCondParts(blade - HANA_UNKNOWN_1004, slot); }

bool GfDataHana::isOpenCircuit(u32 blade, u32 circuit) { return (GfDataBlade::getSDataBlade(blade).unknown706 & 1 << circuit) != 0; }

void GfDataHana::setOpenCircuit(u32 blade, u32 circuit, bool openCircuit) {
  u16 mask = 1 << circuit;
  if (openCircuit) {
    GfDataBlade::getSDataBlade(blade).unknown706 |= mask;
  } else {
    GfDataBlade::getSDataBlade(blade).unknown706 &= ~mask;
  }
}

u32 GfDataHana::getOpenCircuitEther(u32 blade, u32 circuit) { return GfBdatBtl::get()->getBTL_HanaBaseCircuitNum(blade - HANA_UNKNOWN_1004, circuit); }

void GfDataHana::setEquipParts(u32 blade, const EquipHana &equipParts) { __builtin_memcpy(&GfDataBlade::getSDataBlade(blade).m_equipParts, &equipParts, sizeof(EquipHana)); }

void GfDataHana::setEquipRoleParts(u32 blade, u32 parts, GfItemHandle handle) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  GfItemHandle roleHandle = handle;
  dataBlade.m_equipParts.unknown00 = parts;
  dataBlade.m_equipParts.unknown58 = roleHandle.value;
}

u32 GfDataHana::getAutoHate(u32 blade) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleAutoHate(GfDataBlade::getSDataBlade(blade).m_equipParts.unknown00);
}

u32 GfDataHana::getArtsHate(u32 blade) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  return bdatItem->getITM_HanaRoleArtsHate(GfDataBlade::getSDataBlade(blade).m_equipParts.unknown00);
}

void GfDataHana::setEquipAttributeParts(u32 blade, u32 parts, GfItemHandle handle) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  GfItemHandle attributeHandle = handle;
  dataBlade.m_equipParts.unknown02 = parts;
  dataBlade.m_equipParts.unknown5c = attributeHandle.value;
}

void GfDataHana::setEquipArtsParts(u32 blade, u32 slot, u32 parts, GfItemHandle handle) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  GfItemHandle artsHandle = handle;
  unknown066 &arts = dataBlade.m_equipParts.unknown04[slot];
  arts.unknown04 = parts;
  arts.unknown0a = artsHandle.value;
  arts.m_artsEnhance = GfBdatItem::get()->getITM_HanaArtsEnhEnhance(parts);
}

void GfDataHana::getEquipCondenserParts(mm::mtl::FixedArray<u16, 3> &condenser, u32 blade) { condenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown4c; }

void GfDataHana::setEquipCondenserParts(u32 blade, u32 slot, u32 parts, GfItemHandle handle) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  GfItemHandle condenserHandle = handle;
  dataBlade.m_equipParts.unknown4c[slot] = parts;
  dataBlade.m_equipParts.unknown60[slot] = condenserHandle.value;
}

bool GfDataHana::getEquipExtendCondenserParts(mm::mtl::FixedArray<u16, 3> &extendCondenser, u32 blade) {
  extendCondenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown52;
  return true;
}

void GfDataHana::setEquipExtendCondenserParts(u32 blade, u32 slot, u32 parts, GfItemHandle handle) {
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  GfItemHandle extendCondenserHandle = handle;
  dataBlade.m_equipParts.unknown52[slot] = parts;
  dataBlade.m_equipParts.unknown6c[slot] = extendCondenserHandle.value;
}

u32 GfDataHana::getEquipPowerRank(u32 blade) { return GfDataBlade::getSDataBlade(blade).m_equipPowerRank; }

u16 GfDataHana::getEquipPowerRank(const SDataBlade &dataBlade) { return dataBlade.m_equipPowerRank; }

void GfDataHana::setEquipPowerRank(u32 blade, u32 equipPowerRank) { GfDataBlade::getSDataBlade(blade).m_equipPowerRank = equipPowerRank; }

u32 GfDataHana::getPowerCapacity(u32 blade) {
  u32 equipPowerRank = GfDataBlade::getSDataBlade(blade).m_equipPowerRank;
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  return bdatBattle->getBTL_HanaPowerPowerNum(equipPowerRank, blade - BLADE_UNKNOWN_1005);
}

u32 GfDataHana::getPowerCapacity(const SDataBlade &dataBlade) {
  u32 equipPowerRank = dataBlade.m_equipPowerRank;
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  return bdatBattle->getBTL_HanaPowerPowerNum(equipPowerRank, dataBlade.unknown06 - BLADE_UNKNOWN_1005);
}

u32 GfDataHana::getPartsPower(u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  ItemType::Type type;
  u32 index;
  ItemType::Type partsType = GfDataItem::getItemType(type, index, parts) ? type : ItemType::ITEM_TYPE_UNKNOWN_0;
  u32 power = 0;
  switch (partsType) {
  case ItemType::ITEM_TYPE_UNKNOWN_16:
    power = bdatItem->getITM_HanaRoleNeedPow(parts);
    break;
  case ItemType::ITEM_TYPE_UNKNOWN_17:
    power = bdatItem->getITM_HanaAtrNeedPow(parts);
    break;
  case ItemType::ITEM_TYPE_UNKNOWN_18:
    power = bdatItem->getITM_HanaArtsEnhNeedPow(parts);
    break;
  case ItemType::ITEM_TYPE_UNKNOWN_19:
    power = bdatItem->getITM_HanaNArtsSetNeedPow(parts);
    break;
  case ItemType::ITEM_TYPE_UNKNOWN_20:
    power = bdatItem->getITM_HanaAssistNeedPow(parts);
    break;
  default:
    break;
  }

  return power;
}

u32 GfDataHana::getEquipPower(u32 blade) { return getEquipPower(GfDataBlade::getSDataBlade(blade).m_equipParts); }

u32 GfDataHana::getEquipPower(const EquipHana &equipParts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  u32 power = 0;
  if (equipParts.unknown00 != 0) {
    power += bdatItem->getITM_HanaRoleNeedPow(equipParts.unknown00);
  }

  if (equipParts.unknown02 != 0) {
    power += bdatItem->getITM_HanaAtrNeedPow(equipParts.unknown02);
  }

  for (u32 slot = 0; slot < 3; slot++) {
    if (equipParts.unknown04[slot].m_artsEnhance != 0) {
      power += bdatItem->getITM_HanaArtsEnhNeedPow(equipParts.unknown04[slot].unknown04);
    }
  }

  for (u32 slot = 0; slot < 3; slot++) {
    if (equipParts.unknown28[slot].m_artsEnhance != 0) {
      power += bdatItem->getITM_HanaNArtsSetNeedPow(equipParts.unknown28[slot].unknown04);
    }
  }

  for (u32 slot = 0; slot < 3; slot++) {
    if (equipParts.unknown4c[slot] != 0) {
      power += bdatItem->getITM_HanaAssistNeedPow(equipParts.unknown4c[slot]);
    }
  }

  for (u32 slot = 0; slot < 3; slot++) {
    if (equipParts.unknown52[slot] != 0) {
      power += bdatItem->getITM_HanaAssistNeedPow(equipParts.unknown52[slot]);
    }
  }

  return power;
}

u32 GfDataHana::getEquipPower(const SDataBlade &dataBlade) { return getEquipPower(dataBlade.m_equipParts); }

u16 GfDataHana::getPowerRankEther(u32 blade, u32 ether) {
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  u16 rank = GfDataBlade::getSDataBlade(blade).m_equipPowerRank;
  if (rank >= RANK_UNKNOWN_20) {
    return RANK_UNKNOWN_20;
  }

  for (;;) {
    u32 needEther = bdatBattle->getBTL_HanaPowerEtherNum(rank + 1, blade - BLADE_UNKNOWN_1005);
    if (needEther > ether) {
      break;
    }

    ether -= needEther;
  }

  return rank;
}

bool GfDataHana::isEquipRoleParts(u32 blade, u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (blade) {
  case BLADE_UNKNOWN_1005:
    return bdatItem->isITM_HanaRoleFlagJS(parts);
  case BLADE_UNKNOWN_1006:
    return bdatItem->isITM_HanaRoleFlagJK(parts);
  case BLADE_UNKNOWN_1007:
    return bdatItem->isITM_HanaRoleFlagJD(parts);
  default:
    return false;
  }
}

bool GfDataHana::isEquipAttributeParts(u32 blade, u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (blade) {
  case BLADE_UNKNOWN_1005:
    return bdatItem->isITM_HanaAtrFlagJS(parts);
  case BLADE_UNKNOWN_1006:
    return bdatItem->isITM_HanaAtrFlagJK(parts);
  case BLADE_UNKNOWN_1007:
    return bdatItem->isITM_HanaAtrFlagJD(parts);
  default:
    return false;
  }
}

bool GfDataHana::isEquipArtsParts(u32 blade, u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (blade) {
  case BLADE_UNKNOWN_1005:
    return bdatItem->isITM_HanaArtsEnhFlagJS(parts);
  case BLADE_UNKNOWN_1006:
    return bdatItem->isITM_HanaArtsEnhFlagJK(parts);
  case BLADE_UNKNOWN_1007:
    return bdatItem->isITM_HanaArtsEnhFlagJD(parts);
  default:
    return false;
  }
}

bool GfDataHana::isEquipNArtsParts(u32 blade, u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (blade) {
  case BLADE_UNKNOWN_1005:
    return bdatItem->isITM_HanaNArtsSetFlagJS(parts);
  case BLADE_UNKNOWN_1006:
    return bdatItem->isITM_HanaNArtsSetFlagJK(parts);
  case BLADE_UNKNOWN_1007:
    return bdatItem->isITM_HanaNArtsSetFlagJD(parts);
  default:
    return false;
  }
}

bool GfDataHana::isExistSameEffectNArtsParts(u32 blade, u32 parts, u32 slot) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  u32 effect = bdatItem->getITM_HanaNArtsSetNArts(parts);
  if (effect == 0) {
    return false;
  }
  // The game keeps the compare result in the value it returns from the loop (cset eq per slot, 2 when no slot matches, then `!= 2`, 0x71002b6704..0x71002b679c):
  // a returned `true` would not keep the three compares as phi operands.
  u32 result = 2;
  for (u32 i = 0; i < 3; i++) {
    u32 other = dataBlade.m_equipParts.unknown28[i].unknown04;
    if (i == slot || other == 0) {
      continue;
    }
    u32 same = bdatItem->getITM_HanaNArtsSetNArts(other) == effect;
    if (!same) {
      continue;
    }
    result = same;
    break;
  }
  return result != 2;
}

bool GfDataHana::isEquipCondenserParts(u32 blade, u32 parts) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  switch (blade) {
  case BLADE_UNKNOWN_1005:
    return bdatItem->isITM_HanaAssistFlagJS(parts);
  case BLADE_UNKNOWN_1006:
    return bdatItem->isITM_HanaAssistFlagJK(parts);
  case BLADE_UNKNOWN_1007:
    return bdatItem->isITM_HanaAssistFlagJD(parts);
  default:
    return false;
  }
}

// Inferred role: whether a condenser slot other than `skip` holds parts with the same enhance effect as `parts`; no symbol (0x71002b6914); original name unknown.
static bool unknown001(const mm::mtl::FixedArray<u16, 3> &condenser, u32 parts, u32 skip) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  u32 effect = bdatBattle->getBTL_EnhanceEnhanceEffect(bdatItem->getITM_HanaAssistEnhance(parts));
  // The same tri-state result as isExistSameEffectNArtsParts (cset eq per slot, 2 when no slot matches).
  u32 result = 2;
  for (u32 i = 0; i < 3; i++) {
    u32 other = condenser[i];
    if (i == skip || other == 0) {
      continue;
    }
    u32 same = effect == bdatBattle->getBTL_EnhanceEnhanceEffect(bdatItem->getITM_HanaAssistEnhance(other));
    if (!same) {
      continue;
    }
    result = same;
    break;
  }
  return result != 2;
}

bool GfDataHana::isExistSameEffectCondenserParts(u32 blade, u32 parts, u32 slot, bool isExtend) {
  // The game copies each condenser row into one stack slot shared by both calls, so the copy is one local assigned twice (two named locals or two by-value
  // arguments take two slots, a frame of 96 bytes instead of 80).
  mm::mtl::FixedArray<u16, 3> condenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown4c;
  if (unknown001(condenser, parts, isExtend ? 3 : slot)) {
    return true;
  }
  condenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown52;
  return unknown001(condenser, parts, isExtend ? slot : 3);
}

const char *GfDataHana::getRoleName(u32 parts) {
  u8 *bdat;
  u32 textId;
  const char *name = getRoleName(bdat, textId, parts) ? Bdat::getMSText(bdat, textId) : nullptr;
  return name != nullptr ? name : "";
}

const char *GfDataHana::getAttributeName(u32 parts) {
  u8 *bdat;
  u32 textId;
  const char *name = getAttributeName(bdat, textId, parts) ? Bdat::getMSText(bdat, textId) : nullptr;
  return name != nullptr ? name : "";
}

const char *GfDataHana::getNArtsName(u32 parts) {
  u8 *bdat;
  u32 textId;
  const char *name = getNArtsName(bdat, textId, parts) ? Bdat::getMSText(bdat, textId) : nullptr;
  return name != nullptr ? name : "";
}

const char *GfDataHana::getArtsName(u32 parts) {
  u8 *bdat;
  u32 textId;
  const char *name = getArtsName(bdat, textId, parts) ? Bdat::getMSText(bdat, textId) : nullptr;
  return name != nullptr ? name : "";
}

const char *GfDataHana::getAssistName(u32 parts) {
  u8 *bdat;
  u32 textId;
  const char *name = getAssistName(bdat, textId, parts) ? Bdat::getMSText(bdat, textId) : nullptr;
  return name != nullptr ? name : "";
}

u32 GfDataHana::getEquipArtsItemNum(u32 blade, u32 parts) {
  u32 count = 0;
  for (u32 slot = 0; slot < 3; slot++) {
    u32 equipParts = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown04[slot].unknown04;
    if (equipParts != 0) {
      count += equipParts == parts;
    }
  }

  return count;
}

u32 GfDataHana::getEquipNArtsItemNum(u32 blade, u32 parts) {
  u32 count = 0;
  for (u32 slot = 0; slot < 3; slot++) {
    u32 equipParts = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown28[slot].unknown04;
    if (equipParts != 0) {
      count += equipParts == parts;
    }
  }

  return count;
}

u32 GfDataHana::getEquipCondenserItemNum(u32 blade, u32 parts) {
  u32 count = 0;
  for (u32 slot = 0; slot < 3; slot++) {
    u32 condenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown4c[slot];
    if (condenser != 0) {
      count += condenser == parts;
      u32 extendCondenser = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown52[slot];
      if (extendCondenser != 0) {
        count += extendCondenser == parts;
      }
    }
  }

  return count;
}

u32 GfDataHana::getEquipRoleItemNum(u32 blade, u32 parts) {
  u32 role = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown00;
  if (role == 0) {
    return 0;
  }

  return role == parts;
}

u32 GfDataHana::getEquipAttributeItemNum(u32 blade, u32 parts) {
  u32 attribute = GfDataBlade::getSDataBlade(blade).m_equipParts.unknown02;
  if (attribute == 0) {
    return 0;
  }

  return attribute == parts;
}

} // namespace gf
