#include "gf/data/gf_data_driver.h"

#include "bdat.h"
#include "gf/data/gf_bdat_btl.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_msg.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver_skill.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_event.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_manager.h"
#include "gf/object/gf_init_param.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"

namespace gf {

enum {
  FLAG_UNKNOWN_3980 = 0xf8c, // Inferred role: flag used favorite; original name unknown.
};

constexpr u32 DRIVER_UNKNOWN_16 = 16;         // Inferred role: driver count; original name unknown.
constexpr u32 SET_BLADE_UNKNOWN_3 = 3;        // Inferred role: set blade num normal; original name unknown.
constexpr u32 SET_BLADE_UNKNOWN_5 = 5;        // Inferred role: set blade num rex; original name unknown.
constexpr int SLOT_UNKNOWN_5 = 5;             // Inferred role: death blow per slot; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_48 = 0x30;   // Inferred role: file index weapon anm; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_101 = 0x65;  // Inferred role: file index weapon swt; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_154 = 0x9a;  // Inferred role: file index weapon eab; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_180 = 0xb4;  // Inferred role: file index death blow eab; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_181 = 0xb5;  // Inferred role: file index debug append death blow eab; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_623 = 0x26f; // Inferred role: file index weapon efb; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_649 = 0x289; // Inferred role: file index death blow efb; original name unknown.
constexpr int FILE_INDEX_UNKNOWN_655 = 0x28f; // Inferred role: file index debug append death blow efb; original name unknown.

SDataDriver &GfDataDriver::getSDataDriver(u32 driver) {
  u32 index = driver - 1;
  SDataGame *dataGame = GfDataManager::getDataGame();
  return dataGame->unknown2c[index < DRIVER_UNKNOWN_16 ? index : 1];
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: GfDataDriver::initSaveData (0x710029570c), also inlined in GfDataUtil::initializeSaveDataDriverAndBlade (0x710029527c). With the body written in the loop initSaveData has 96 instructions
// against 88 (int, u32 and size_t counters, a reference to the saved driver), with a reference to the saved driver as parameter 88 with 24 words that differ.
static void setupSaveDataDriver(SDataGame &dataGame, u32 driver) {
  SDataDriver dataDriver;
  GfDataDriver::setupSDataDriver(dataDriver, driver);
  dataGame.unknown2c[driver - 1] = dataDriver;
}

void GfDataDriver::initSaveData(SDataGame &dataGame) {
  for (int driver = 1; driver <= 16; driver++) {
    setupSaveDataDriver(dataGame, driver);
  }
}

SDataIdea *GfDataDriver::getSDataIdea(u32 driver) { return &getSDataDriver(driver).m_idea; }

bool GfDataDriver::getPouchEnhance(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  for (u32 slot = 0; slot < POUCH_UNKNOWN_3; slot++) {
    u32 item = getSDataDriver(driver).m_pouchData[slot].unknown04;
    if (item != 0) {
      u32 enhance = bdatItem->getFavoriteType(item);
      if (enhance != 0) {
        enhances.push_back(enhance);
      }
    }
  }

  return !enhances.empty();
}

// The game fills only the rate, the type and the driver state of each element (stores of 1.0 at 0x0 and of the halfwords at 0x4 and 0x6 at 0x71002aba5c-0x71002aba64): the blade state at 0x8 is
// never set here, so `favorite` is copied into the vector with that member left as it is (the copy carries three stores; `EnhanceFavorite favorite = {}` adds a zero store at each push, 213
// instructions against the game's 209, and the ternary `favorite.unknown06 = isFavoriteItem(...) ? 2 : isFavoriteCategory(...)` gives 212). As in GfDataBlade::getPouchEnhanceFavorite, the pouch
// item is read again for each use (reference to the pouch; with an `item` local it is 198 instructions) and the game inlines isFavoriteItem and isFavoriteCategory of this class (calls of
// GfBdatChrDr::getChrDrFavoriteItem and getChrDrFavoriteCategory).
bool GfDataDriver::getPouchEnhanceFavorite(mm::mtl::FixedVector<EnhanceFavorite, 64> &favorites, u32 driver) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  for (u32 slot = 0; slot < POUCH_UNKNOWN_3; slot++) {
    SDataPouch &pouch = getSDataDriver(driver).m_pouchData[slot];
    if (pouch.unknown04 != 0) {
      u32 enhance = bdatItem->getFavoriteType(pouch.unknown04);
      if (enhance != 0) {
        EnhanceFavorite favorite;
        favorite.unknown00 = 1.0f;
        favorite.unknown04 = enhance;
        favorite.unknown06 = 0;
        if (isFavoriteItem(driver, pouch.unknown04)) {
          favorite.unknown06 = 2;
        } else if (isFavoriteCategory(driver, pouch.unknown04)) {
          favorite.unknown06 = 1;
        }
        favorites.push_back(favorite);
      }
    }
  }

  return !favorites.empty();
}

u8 GfDataDriver::getFavoritePouchNum(u32 driver, FAVORITE favorite) {
  u8 count = 0;
  if (static_cast<u32>(favorite) < 2) {
    u32 category = getFavorite(driver, favorite);
    for (u32 slot = 0; slot < POUCH_UNKNOWN_3; slot++) {
      u32 item = getSDataDriver(driver).m_pouchData[slot].unknown04;
      if (item != 0 && GfDataItem::getCategory(item) == category) {
        count++;
      }
    }
  } else if ((static_cast<u32>(favorite) & 0xfffffffe) == 2) {
    u32 favoriteItem = getFavorite(driver, favorite);
    for (u32 slot = 0; slot < POUCH_UNKNOWN_3; slot++) {
      u32 item = getSDataDriver(driver).m_pouchData[slot].unknown04;
      if (item != 0 && item == favoriteItem) {
        count++;
      }
    }
  }

  return count;
}

void GfDataDriver::calcDriverBaseParamByLevel(SDataDriver &dataDriver) {
  u32 id = dataDriver.unknown22;
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  if (bdatDriver->getChrDrStart() > dataDriver.unknown22) {
    return;
  }

  u16 level = dataDriver.m_level;
  dataDriver.unknown96 = bdatDriver->getChrDrHpMaxLv1(id) + (bdatDriver->getChrDrHpMaxLv99(id) - bdatDriver->getChrDrHpMaxLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
  dataDriver.unknown98 = bdatDriver->getChrDrStrengthLv1(id) + (bdatDriver->getChrDrStrengthLv99(id) - bdatDriver->getChrDrStrengthLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
  dataDriver.unknown9a = bdatDriver->getChrDrPowEtherLv1(id) + (bdatDriver->getChrDrPowEtherLv99(id) - bdatDriver->getChrDrPowEtherLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
  dataDriver.unknown9c = bdatDriver->getChrDrDexLv1(id) + (bdatDriver->getChrDrDexLv99(id) - bdatDriver->getChrDrDexLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
  dataDriver.unknown9e = bdatDriver->getChrDrAgilityLv1(id) + (bdatDriver->getChrDrAgilityLv99(id) - bdatDriver->getChrDrAgilityLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
  dataDriver.unknowna0 = bdatDriver->getChrDrLuckLv1(id) + (bdatDriver->getChrDrLuckLv99(id) - bdatDriver->getChrDrLuckLv1(id)) * (level - 1) / (DRIVER_UNKNOWN_99 - 1);
}

u32 GfDataDriver::getLevel(u32 driver) { return getLevel(getSDataDriver(driver)); }

int GfDataDriver::getMaxSetBladeNum(u32 driver) {
  if (driver == 0) {
    return 0;
  }

  return getMaxSetBladeNum(getSDataDriver(driver));
}

u32 GfDataDriver::getBlade(u32 driver, int slot) {
  if (driver == 0) {
    return 0;
  }

  return getBlade(getSDataDriver(driver), slot);
}

SDataPouch &GfDataDriver::getPouchData(u32 driver, u32 slot) { return getSDataDriver(driver).m_pouchData[slot]; }

int GfDataDriver::getBladeSet(u32 driver) {
  if (driver == 0) {
    return -1;
  }

  return getBladeSet(getSDataDriver(driver));
}

bool GfDataDriver::setupSDataDriver(SDataDriver &dataDriver, u32 driver) {
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  if (driver < bdatDriver->getChrDrStart()) {
    return false;
  }
  dataDriver.unknown22 = driver;
  dataDriver.m_level = bdatDriver->getChrDrDefLv(driver);
  dataDriver.m_exp = 0;
  dataDriver.m_battleExp = 0;
  dataDriver.unknowna6 = 5;
  dataDriver.unknowna7 = 0;
  dataDriver.unknowna8[0] = 0;
  dataDriver.unknowna8[1] = 0;
  for (unknown115 &acce : dataDriver.unknown574) {
    acce.m_equipAcce = 0;
    acce.m_equipAcceHandle = GfItemHandle(0);
  }
  dataDriver.m_idea.setLevel(0, bdatDriver->getChrDrDefIdeaBlue(driver));
  dataDriver.m_idea.setLevel(1, bdatDriver->getChrDrDefIdeaRed(driver));
  dataDriver.m_idea.setLevel(2, bdatDriver->getChrDrDefIdeaWhite(driver));
  dataDriver.m_idea.setLevel(3, bdatDriver->getChrDrDefIdeaBlack(driver));
  if (driver <= DRIVER_UNKNOWN_6) {
    for (int i = 0; i < dataDriver.unknown30.size(); i++) {
      unknown116 &row = dataDriver.unknown30[i];
      row.unknown08 = 0;
      row.unknown06 = i;
      memset(row.unknown00, 0, sizeof(row.unknown00));
    }
    for (int i = 0; i < dataDriver.unknown62.size(); i++) {
      unknown116 &row = dataDriver.unknown62[i];
      row.unknown08 = 0;
      row.unknown06 = i;
      memset(row.unknown00, 0, sizeof(row.unknown00));
    }
  }
  return true;
}

void GfDataDriver::setLevel(SDataDriver &dataDriver, u32 level) {
  dataDriver.m_level = level;
  calcDriverBaseParamByLevel(dataDriver);
}

void GfDataDriver::setLevel(u32 driver, u32 level) { setLevel(getSDataDriver(driver), level); }

void GfDataDriver::setExp(u32 driver, u32 exp) { getSDataDriver(driver).m_exp = exp; }

void GfDataDriver::setBattleExp(u32 driver, u32 battleExp) { getSDataDriver(driver).m_battleExp = battleExp; }

namespace {

// Defined in gf_data_blade.cpp: activates the weapon type of a blade for a driver.
void unknown005(u32 driver, u32 blade);

// Defined in gf_data_enemy.cpp.
void unknown041(mm::mtl::FixedVector<u16, 64> &enhances, u32 blade, bool isCurrent);
void unknown042(mm::mtl::FixedVector<u16, 64> &enhances, u32 blade, bool isCurrent);
void unknown043(mm::mtl::FixedVector<u16, 64> &enhances, u32 blade, bool isCurrent);
void unknown045(mm::mtl::FixedVector<u16, 64> &enhances, const mm::mtl::FixedVector<u16, 64> &list);

// Inferred role: adds a blade to the list unless it is already in it; original name unknown.
void unknown007(mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> &blades, u16 blade) {
  if (mm::mtl::find(blades.begin(), blades.end(), blade) == blades.end()) {
    blades.push_back(blade);
  }
}

// Inferred role: releases the driver arts of a driver for the weapon types it can use with the blades (all the party blades when no blade is given); original name unknown.
void unknown006(u32 driver, u32 blade, bool isNew) {
  mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> blades;
  if (blade == 0) {
    GfDataBlade::getListParty(blades, true, true);
  }
  unknown007(blades, blade);

  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  u32 artsStart = bdatBattle->getArtsDrStart();
  u32 artsEnd = bdatBattle->getArtsDrEnd();
  if (!blades.empty()) {
    u16 *it = blades.begin();
    do {
      if (blade == 0 || *it == blade) {
        DataParamAcc bladeAcc(OBJECT_TYPE_BLADE, *it, GIMMICK_TYPE_UNKNOWN_0);
        for (u32 arts = artsStart; arts < artsEnd; arts++) {
          u32 weaponType = bdatBattle->getArtsDrWpnType(arts);
          if (GfDataDriver::isActivateWeaponType(driver, weaponType)) {
            u32 artsDriver = bdatBattle->getArtsDrDriver(arts);
            int priority = bdatBattle->getArtsDrPriority(arts);
            if (!bdatBattle->isArtsDrFlagNormal(arts) && weaponType == bladeAcc.getWeaponType(-1, false) && artsDriver == driver) {
              if (GfDataDriver::isEnableEquipWeapon(driver, weaponType)) {
                DataParamAcc driverAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
                GfBdatBtl *bdatBattleRelease = GfBdatBtl::get();
                if (driverAcc.isValid()) {
                  u32 level = driverAcc.getLevel(false);
                  if ((level >= bdatBattleRelease->getArtsDrReleaseLv1(arts) || GfManager::isExecModeDebug()) && driverAcc.getDriverArtsLevel(arts) == 0) {
                    int index = priority - 1;
                    driverAcc.setDriverArtsLevel(arts, 1);
                    driverAcc.setDriverArts(weaponType, index, arts);
                    GfEvent::callGetArts(driver, arts, isNew);
                  }
                }
              }
            }
          }
        }
      }
      it++;
    } while (it != blades.end());
  }
}

// Inferred role: removes a driver from its party slot, which also clears the party leader when it is the driver; original name unknown.
bool unknown012(u32 driver, u32 partyId) {
  unknown124 *party = GfDataParty::getSDataParty();
  if (party->m_leaderBdatID == driver) {
    party->m_leaderBdatID = 0;
    party->unknown3c = 0;
  }

  return GfDataParty::setDriver(partyId, 0);
}

constexpr u32 MEMBER_UNKNOWN_3 = 3;   // Inferred role: first reserver party slot; original name unknown.
constexpr u32 WEAPON_UNKNOWN_19 = 19; // Inferred role: weapon types given an initial wp; original name unknown.
constexpr u32 WEAPON_UNKNOWN_28 = 28; // Inferred role: weapon rows of the save data; original name unknown.

// Inferred role: initialises the growth data of a driver when it first joins the party, from the data of driver 1; original name unknown. 0x71002a7934 (277 instructions, no symbol).
// Ruling 8: the total wp loop is written in both cases of the wp type; a helper that returns the sum swaps the operands of every add (57 differing rows).
void unknown050(u32 driver) {
  if (GfDataDriver::isAttachedParty(driver)) {
    return;
  }
  SDataDriver &dataDriver = GfDataDriver::getSDataDriver(driver);
  dataDriver.unknown571 = 1;
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  SDataDriver &base = GfDataDriver::getSDataDriver(DRIVER_UNKNOWN_1);
  switch (bdatDriver->getChrDrDefLvType(driver)) {
  case 0:
    dataDriver.m_level = base.m_level;
    dataDriver.m_exp = base.m_exp;
    dataDriver.m_battleExp = base.m_battleExp;
    break;
  case 2:
    dataDriver.m_level += base.m_level;
    dataDriver.m_battleExp = 0;
    break;
  case 3: {
    u16 level = base.m_level;
    if (level >= dataDriver.m_level) {
      level -= dataDriver.m_level;
    }
    dataDriver.m_level = level;
  }
    // fallthrough
  case 1:
    dataDriver.m_battleExp = 0;
    break;
  }
  if (dataDriver.m_level > DRIVER_UNKNOWN_99) {
    dataDriver.m_level = DRIVER_UNKNOWN_99;
  } else if (dataDriver.m_level == 0) {
    dataDriver.m_level = 1;
  }

  u32 wp = 0;
  switch (bdatDriver->getChrDrDefWPType(driver)) {
  case 0:
    for (u32 weaponType = 0; weaponType < WEAPON_UNKNOWN_28; weaponType++) {
      wp += base.unknownc0[weaponType].unknown10;
    }
    break;
  case 2:
    for (u32 weaponType = 0; weaponType < WEAPON_UNKNOWN_28; weaponType++) {
      wp += base.unknownc0[weaponType].unknown10;
    }
    wp += bdatDriver->getChrDrDefWP(driver);
    break;
  case 1:
    wp = bdatDriver->getChrDrDefWP(driver);
    break;
  }
  f32 total = wp;
  for (u32 weaponType = 1; weaponType <= WEAPON_UNKNOWN_19; weaponType++) {
    u32 slotWp = static_cast<u32>(total * bdatDriver->getChrDrWpRate(driver, weaponType - 1)) / 100;
    unknown114 &weapon = dataDriver.unknownc0[weaponType];
    weapon.m_wp = slotWp;
    weapon.unknown10 = slotWp;
  }

  switch (bdatDriver->getChrDrDefSPType(driver)) {
  case 2: {
    u32 skillPoint = base.unknownbc + bdatDriver->getChrDrDefSP(driver);
    dataDriver.m_skillPoint = skillPoint;
    dataDriver.unknownbc = skillPoint;
    break;
  }
  case 0: {
    u32 skillPoint = base.unknownbc;
    dataDriver.m_skillPoint = skillPoint;
    dataDriver.unknownbc = skillPoint;
    break;
  }
  case 1: {
    u32 skillPoint = bdatDriver->getChrDrDefSP(driver);
    dataDriver.m_skillPoint = skillPoint;
    dataDriver.unknownbc = skillPoint;
    break;
  }
  }
  GfDataDriver::calcDriverBaseParamByLevel(dataDriver);
}

} // namespace

void GfDataDriver::openDriverArtsForLevelup(u32 driver) { unknown006(driver, 0, true); }

void GfDataDriver::openDriverArtsForSetWeapon(u32 driver, u32 blade) { unknown006(driver, blade, false); }

u32 GfDataDriver::getBlade(const SDataDriver &dataDriver, int slot) {
  if (slot < 0) {
    slot = dataDriver.m_bladeSet;
  }

  if (slot < 0) {
    return 0;
  }

  return dataDriver.unknown26[slot];
}

int GfDataDriver::getBladeSet(const SDataDriver &dataDriver) { return dataDriver.m_bladeSet; }

int GfDataDriver::getMaxSetBladeNum(const SDataDriver &dataDriver) {
  if (dataDriver.unknown22 == 0) {
    return 0;
  }

  return dataDriver.unknown22 == DRIVER_UNKNOWN_1 ? SET_BLADE_UNKNOWN_5 : SET_BLADE_UNKNOWN_3;
}

bool GfDataDriver::isEnableEquipWeapon(u32 driver, u32 weaponType) { return isEnableEquipWeapon(getSDataDriver(driver), weaponType); }

bool GfDataDriver::isEnableEquipWeapon(const SDataDriver &dataDriver, u32 weaponType) {
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  if (bdatDriver->getChrDrStart() > dataDriver.unknown22) {
    return false;
  }

  bool isEnable = false;
  switch (bdatDriver->getChrDrWpnType(dataDriver.unknown22, weaponType - 1)) {
  case 0:
    isEnable = false;
    break;
  case 1:
  case 2:
  case 3:
  case 4:
    isEnable = true;
    break;
  }

  return isEnable;
}

bool GfDataDriver::getSetBlade(mm::mtl::FixedVector<u16, 422> &blades, u32 driver) {
  blades.clear();
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  if (!dataParamAcc.isValid()) {
    return false;
  }

  int setBladeNum = getMaxSetBladeNum(driver);
  for (int slot = 0; slot < setBladeNum; slot++) {
    u32 blade = dataParamAcc.getBlade(slot, false);
    if (!GfDataBlade::isDummyBlade(blade) && blade != 0) {
      blades.push_back(blade);
    }
  }

  return !blades.empty();
}

bool GfDataDriver::isExistBlade(u32 driver) {
  mm::mtl::FixedVector<u16, 422> blades;
  return getListBlade(blades, driver);
}

bool GfDataDriver::getListBlade(mm::mtl::FixedVector<u16, 422> &blades, u32 driver) {
  int setBladeNum = getMaxSetBladeNum(driver);
  for (int slot = 0; slot < setBladeNum; slot++) {
    u32 blade = getBlade(driver, slot);
    if (blade != 0) {
      blades.push_back(blade);
    }
  }

  return !blades.empty();
}

u16 GfDataDriver::getDriverWeapon(u32 driver) { return getDriverWeapon(getSDataDriver(driver)); }

u16 GfDataDriver::getDriverWeapon(const SDataDriver &dataDriver) {
  u32 blade = getBlade(dataDriver, -1);
  if (blade == 0) {
    return 0;
  }

  return GfDataBlade::getSDataBlade(blade).m_equipWeapon;
}

u8 GfDataDriver::getDriverWpnType(u32 driver) { return getDriverWpnType(getSDataDriver(driver)); }

u8 GfDataDriver::getDriverWpnType(const SDataDriver &dataDriver) {
  u32 blade = getBlade(dataDriver, -1);
  if (blade == 0) {
    return 0;
  }

  return GfDataBlade::getSDataBlade(blade).m_weaponType;
}

u32 GfDataDriver::getDefaultWpnType(u32 driver) { return getDefaultWpnType(getSDataDriver(driver)); }

u32 GfDataDriver::getDefaultWpnType(const SDataDriver &dataDriver) {
  u8 weaponType = getDriverWpnType(dataDriver);
  if (weaponType != 0) {
    return weaponType;
  }

  mm::mtl::FixedVector<u16, 32> weaponTypes;
  bool isFound = getDriverEquipWpnType(weaponTypes, dataDriver.unknown22);
  return isFound ? *weaponTypes.begin() : 0;
}

// 0x71002a91fc, 103 instructions. The game inlines GfDataBlade::getBladeByWeaponType (the mask test of the weapon types 4, 5, 6, 17 and 18 and the search over getBladeID) and never sets its third
// argument (erased: the callee does not read it).
bool GfDataDriver::getDriverEquipWpnType(mm::mtl::FixedVector<u16, 32> &weaponTypes, u32 driver) {
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  for (u32 weaponType = 1; weaponType <= WEAPON_TYPE_UNKNOWN_26; weaponType++) {
    if (bdatDriver->getChrDrWpnType(driver, weaponType - 1) - 1 < 4 && GfDataBlade::getBladeByWeaponType(weaponType, driver, false) != 0) {
      weaponTypes.push_back(weaponType);
    }
  }
  return !weaponTypes.empty();
}

u32 GfDataDriver::getDriverArtsID(u32 driver, u32 blade, u32 index) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  u32 arts = bdatBattle->getArtsDrStart();
  u32 end = bdatBattle->getArtsDrEnd();
  u32 weaponType = dataParamAcc.getWeaponType(-1, false);
  u32 count = 0;
  for (; arts < end; arts++) {
    if (bdatBattle->getArtsDrDriver(arts) == driver && bdatBattle->getArtsDrWpnType(arts) == weaponType) {
      if (count == index) {
        return arts;
      }

      count++;
    }
  }

  return 0;
}

u32 GfDataDriver::getDriverArtsLevel(u32 driver, u32 blade, u32 index) {
  u32 arts = getDriverArtsID(driver, blade, index);
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  return dataParamAcc.getDriverArtsLevel(arts);
}

u8 GfDataDriver::getDriverArtsLevel(const SDataDriver &dataDriver, u32 arts) { return dataDriver.unknown2f0[arts]; }

u32 GfDataDriver::getDriverArtsIcon(u32 arts) {
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  if (arts < bdatBattle->getArtsDrStart() || arts >= bdatBattle->getArtsDrEnd()) {
    return 0;
  }

  return bdatBattle->getArtsDrUI(arts);
}

const char *GfDataDriver::getModelResourceName(u32 driver) { return GfBdatChrDr::get()->getChrDrModel(driver); }

const char *GfDataDriver::getName(u32 driver) {
  u32 nameId = GfBdatChrDr::get()->getChrDrName(driver);
  u8 *bdat = GfBdatMsg::getFpChrDr();
  if (nameId != 0) {
    return Bdat::getMSText(bdat, nameId);
  }
  return nullptr;
}

bool GfDataDriver::getName(u8 *&bdat, u32 &textId, u32 driver) {
  textId = GfBdatChrDr::get()->getChrDrName(driver);
  bdat = GfBdatMsg::getFpChrDr();
  return textId != 0;
}

const char *GfDataDriver::getMotionResourceName(u32 driver) { return GfBdatChrDr::get()->getChrDrMotion(driver); }

const char *GfDataDriver::getDebugName(u32 driver) { return GfBdatChrDr::get()->getChrDrDebugName(driver); }

bool GfDataDriver::debugGetNameWithClass(mm::mtl::FixStr<128> &, u32) { return false; }

u32 GfDataDriver::getRace(u32 driver) { return GfBdatChrDr::get()->getChrDrRace(driver); }

u32 GfDataDriver::getAiID(u32 driver) { return GfBdatChrDr::get()->getChrDrAiID(driver); }

bool GfDataDriver::getDriverAddAnim(mm::mtl::FixStr<128> &animName, u32 driver, u32 weaponType) {
  GfBdatChrDr *bdatDriver = GfBdatChrDr::get();
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (!dataParamAcc.isValid()) {
    return false;
  }

  if (bdatDriver->getChrDrWpnType(driver, weaponType - 1) == 0) {
    return false;
  }

  const char *modelName = dataParamAcc.getModelResourceName();
  if (weaponType >= 10) {
    animName.format("%s_%d", modelName, weaponType);
  } else {
    animName.format("%s_0%d", modelName, weaponType);
  }

  return true;
}

u32 GfDataDriver::getDriverID(u32 index) { return index < DRIVER_UNKNOWN_16 ? index + 1 : 1; }

u32 GfDataDriver::getDriverRelativeID(u32 driver) {
  u32 relativeID = driver - 1;
  return relativeID < DRIVER_UNKNOWN_16 ? relativeID : 1;
}

u32 GfDataDriver::getLevel(const SDataDriver &dataDriver) { return dataDriver.m_level; }

u32 GfDataDriver::getExp(const SDataDriver &dataDriver) { return dataDriver.m_exp; }

u32 GfDataDriver::getBattleExp(const SDataDriver &dataDriver) { return dataDriver.m_battleExp; }

bool GfDataDriver::isEnableLevelUp(u32 driver) { return isEnableLevelUp(getSDataDriver(driver)); }

bool GfDataDriver::isEnableLevelUp(const SDataDriver &dataDriver) {
  u32 level = dataDriver.m_level;
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  u32 growEnd = bdatBattle->getGrowEnd();
  if (level >= DRIVER_UNKNOWN_99 || level >= growEnd - 1) {
    return false;
  }

  u32 totalExp = dataDriver.m_exp + dataDriver.m_battleExp;
  return totalExp >= bdatBattle->getGrowLevelExp(level + 1);
}

u32 GfDataDriver::getExp(u32 driver) { return getExp(getSDataDriver(driver)); }

u32 GfDataDriver::getBattleExp(u32 driver) { return getBattleExp(getSDataDriver(driver)); }

u32 GfDataDriver::getBattleExpNextLevelAll(u32 driver) { return getBattleExpNextLevelAll(getSDataDriver(driver)); }

u32 GfDataDriver::getBattleExpNextLevelAll(const SDataDriver &dataDriver) {
  u32 level = dataDriver.m_level;
  return GfBdatBtl::get()->getGrowLevelExp(level + 1);
}

u32 GfDataDriver::getExpSetLevel(u32 driver, u32 level) { return getExpSetLevel(getSDataDriver(driver), level); }

u32 GfDataDriver::getExpSetLevel(const SDataDriver &, u32 level) { return GfBdatBtl::get()->getGrowLevelExp(level); }

u32 GfDataDriver::getExpUsed(u32 driver) {
  u32 level = getSDataDriver(driver).m_level;
  u32 expUsed = 0;
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  for (u32 usedLevel = 0; usedLevel < level; usedLevel++) {
    expUsed += bdatBattle->getGrowLevelExp(usedLevel + 1);
  }

  return expUsed;
}

u32 GfDataDriver::getExpUsed(const SDataDriver &dataDriver) {
  u32 level = dataDriver.m_level;
  return GfBdatBtl::get()->getGrowLevelExp(level);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Whether the growth table allows a level above level; user: getEnableLevel (0x71002a97fc). The test written in the loop, with the locals growEnd and next or without any (3 forms), does not match.
static bool canLevelUp(u32 level, const GfBdatBtl *bdatBattle) {
  u32 growEnd = bdatBattle->getGrowEnd();
  u32 next = level + 1;
  return next <= DRIVER_UNKNOWN_99 && growEnd > next;
}

bool GfDataDriver::getEnableLevel(u32 &level, u32 &exp, u32 driver) { return getEnableLevel(level, exp, getSDataDriver(driver)); }

bool GfDataDriver::getEnableLevel(u32 &level, u32 &exp, const SDataDriver &dataDriver) {
  exp = 0;
  u32 driverLevel = dataDriver.m_level;
  level = driverLevel;
  if (driverLevel >= DRIVER_UNKNOWN_99) {
    return false;
  }

  u32 totalExp = dataDriver.m_battleExp + dataDriver.m_exp;
  GfBdatBtl *bdatBattle = GfBdatBtl::get();
  for (u32 current = driverLevel;; current++) {
    if (!canLevelUp(current, bdatBattle)) {
      if (current == driverLevel) {
        return false;
      }
      level = current;
      exp = totalExp;
      return true;
    }
    u32 needExp = bdatBattle->getGrowLevelExp(current + 1);
    if (totalExp < needExp) {
      level = current;
      exp = totalExp;
      return true;
    }
    totalExp -= needExp;
  }
}

bool GfDataDriver::isDummyDriver(u32) { return false; }

bool GfDataDriver::isScenarioMask(u32 driver) {
  if (driver == 0) {
    return false;
  }

  return getSDataDriver(driver).unknown570 == 1;
}

void GfDataDriver::setScenarioMask(u32 driver, bool scenarioMask) {
  SDataDriver &dataDriver = getSDataDriver(driver);
  dataDriver.unknown570 = scenarioMask;
}

u32 GfDataDriver::getHpMaxRev(const SDataDriver &dataDriver) {
  u32 hpMaxRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      hpMaxRev += GfDataBlade::getHpMaxRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    hpMaxRev += GfDataBlade::getHpMaxRev(BLADE_HIKARI);
  }

  return hpMaxRev;
}

u32 GfDataDriver::getStrengthRev(const SDataDriver &dataDriver) {
  u32 strengthRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      strengthRev += GfDataBlade::getStrengthRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    strengthRev += GfDataBlade::getStrengthRev(BLADE_HIKARI);
  }

  return strengthRev;
}

u32 GfDataDriver::getPowEtherRev(const SDataDriver &dataDriver) {
  u32 powEtherRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      powEtherRev += GfDataBlade::getPowerEtherRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    powEtherRev += GfDataBlade::getPowerEtherRev(BLADE_HIKARI);
  }

  return powEtherRev;
}

u32 GfDataDriver::getDexRev(const SDataDriver &dataDriver) {
  u32 dexRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      dexRev += GfDataBlade::getDexRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    dexRev += GfDataBlade::getDexRev(BLADE_HIKARI);
  }

  return dexRev;
}

u32 GfDataDriver::getAgilityRev(const SDataDriver &dataDriver) {
  u32 agilityRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      agilityRev += GfDataBlade::getAgilityRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    agilityRev += GfDataBlade::getAgilityRev(BLADE_HIKARI);
  }

  return agilityRev;
}

u32 GfDataDriver::getLuckRev(const SDataDriver &dataDriver) {
  u32 luckRev = 0;
  bool hasHikari = false;
  for (int slot = 0; slot < getMaxSetBladeNum(dataDriver); slot++) {
    u32 blade = getBlade(dataDriver, slot);
    if (blade != 0) {
      luckRev += GfDataBlade::getLuckRev(blade);
      if (blade == BLADE_HIKARI) {
        hasHikari = true;
      }
    }
  }

  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1 && GfDataBlade::getSDataBlade(BLADE_HIKARI).m_dataType != 0 && !hasHikari) {
    luckRev += GfDataBlade::getLuckRev(BLADE_HIKARI);
  }

  return luckRev;
}

u32 GfDataDriver::getHpMaxRev(u32 driver) { return getHpMaxRev(getSDataDriver(driver)); }

u32 GfDataDriver::getStrengthRev(u32 driver) { return getStrengthRev(getSDataDriver(driver)); }

u32 GfDataDriver::getPowEtherRev(u32 driver) { return getPowEtherRev(getSDataDriver(driver)); }

u32 GfDataDriver::getDexRev(u32 driver) { return getDexRev(getSDataDriver(driver)); }

u32 GfDataDriver::getAgilityRev(u32 driver) { return getAgilityRev(getSDataDriver(driver)); }

u32 GfDataDriver::getLuckRev(u32 driver) { return getLuckRev(getSDataDriver(driver)); }

u32 GfDataDriver::getClass(u32 driver) { return getClass(getSDataDriver(driver)); }

u32 GfDataDriver::getClass(const SDataDriver &dataDriver) {
  GfBdatBtl *bdat = GfBdatBtl::get();
  u32 role3Count = 0;
  u32 role1Count = 0;
  u32 role2Count = 0;
  for (u32 slot = 0; slot < 3; slot++) {
    switch (GfDataBlade::getRole(dataDriver.unknown26[slot])) {
    case 3:
      role3Count++;
      break;
    case 2:
      role2Count++;
      break;
    case 1:
      role1Count++;
      break;
    }
  }
  for (u32 i = bdat->getBTL_ClassStart(), end = bdat->getBTL_ClassEnd(); i < end; i++) {
    u32 rowRole2Count = 0;
    u32 rowRole3Count = 0;
    u32 rowRole1Count = 0;
    for (u32 slot = 0; slot < 3; slot++) {
      switch (bdat->getBTL_ClassRole(i, slot)) {
      case 3:
        rowRole3Count++;
        break;
      case 2:
        rowRole2Count++;
        break;
      case 1:
        rowRole1Count++;
        break;
      }
    }
    if (rowRole2Count == role2Count && rowRole3Count == role3Count && rowRole1Count == role1Count) {
      return i;
    }
  }
  return 0;
}

// Inferred role: the blade set slot to load files for, the current one when none is given; original name unknown.
static int unknown091(u32 driver, int slot) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (!dataParamAcc.isValid()) {
    return -1;
  }
  if (slot < 0) {
    return dataParamAcc.getBladeSet(false);
  }
  return slot;
}

int GfDataDriver::getWeaponEabFileIdx(u32 driver, int slot) {
  slot = unknown091(driver, slot);
  return slot < 0 ? -1 : slot + FILE_INDEX_UNKNOWN_154;
}

int GfDataDriver::getWeaponEfbFileIdx(u32 driver, int slot) { return getWeaponEfbFileIdx(unknown091(driver, slot)); }

int GfDataDriver::getWeaponEfbFileIdx(int slot) { return mm::max(slot, 0) + FILE_INDEX_UNKNOWN_623; }

int GfDataDriver::getWeaponSwtFileIdx(u32 driver, int slot) {
  slot = unknown091(driver, slot);
  return slot < 0 ? -1 : slot + FILE_INDEX_UNKNOWN_101;
}

bool GfDataDriver::getEquipAcceEnahnce(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver) { return getEquipAcceEnhance(enhances, getSDataDriver(driver)); }

u32 GfDataDriver::getEquipAcceEnahnce(u32 driver, u32 slot) { return getEquipAcceEnhance(getSDataDriver(driver), slot); }

u32 GfDataDriver::getEquipAcceEnhance(const SDataDriver &dataDriver, u32 slot) {
  if (dataDriver.unknown574[slot].m_equipAcce == 0) {
    return 0;
  }

  return GfBdatItem::get()->getPcEquipEnhance1(dataDriver.unknown574[slot].m_equipAcce);
}

bool GfDataDriver::getEquipAcceEnhance(mm::mtl::FixedVector<u16, 64> &enhances, const SDataDriver &dataDriver) {
  GfBdatItem *bdatItem = GfBdatItem::get();
  for (u32 slot = 0; slot < 2; slot++) {
    u32 item = dataDriver.unknown574[slot].m_equipAcce;
    if (item != 0) {
      u32 enhance = bdatItem->getPcEquipEnhance1(item);
      if (enhance != 0) {
        enhances.push_back(enhance);
      }
    }
  }

  return !enhances.empty();
}

u32 GfDataDriver::getEquipAcce(const SDataDriver &dataDriver, u32 slot) { return dataDriver.unknown574[slot].m_equipAcce; }

u32 GfDataDriver::getEquipAcce(u32 driver, u32 slot) { return getEquipAcce(getSDataDriver(driver), slot); }

GfItemHandle GfDataDriver::getEquipAcceHandle(u32 driver, u32 slot) { return getEquipAcceHandle(getSDataDriver(driver), slot); }

GfItemHandle GfDataDriver::getEquipAcceHandle(const SDataDriver &dataDriver, u32 slot) { return dataDriver.unknown574[slot].m_equipAcceHandle; }

void GfDataDriver::setEquipAcce(u32 driver, u32 slot, u32 item) {
  if (driver == 0) {
    return;
  }

  setEquipAcce(getSDataDriver(driver), slot, item);
}

void GfDataDriver::setEquipAcce(SDataDriver &dataDriver, u32 slot, u32 item) { dataDriver.unknown574[slot].m_equipAcce = item; }

void GfDataDriver::setEquipAcceHandle(u32 driver, u32 slot, GfItemHandle handle) {
  if (driver == 0) {
    return;
  }

  setEquipAcceHandle(getSDataDriver(driver), slot, handle);
}

void GfDataDriver::setEquipAcceHandle(SDataDriver &dataDriver, u32 slot, GfItemHandle handle) { dataDriver.unknown574[slot].m_equipAcceHandle.value = handle.value; }

void GfDataDriver::getEquipWpnType(mm::mtl::FixedVector<u32, 27> &weaponTypes, u32 driver) { getEquipWpnType(weaponTypes, getSDataDriver(driver)); }

void GfDataDriver::getEquipWpnType(mm::mtl::FixedVector<u32, 27> &weaponTypes, const SDataDriver &dataDriver) {
  weaponTypes.clear();
  for (u32 weaponType = 1; weaponType <= WEAPON_TYPE_UNKNOWN_26; weaponType++) {
    if (isEnableEquipWeapon(dataDriver.unknown22, weaponType)) {
      weaponTypes.push_back(weaponType);
    }
  }
}

const char *GfDataDriver::getVoiceStr(u32 driver) { return getVoiceStr(getSDataDriver(driver)); }

const char *GfDataDriver::getVoiceStr(const SDataDriver &dataDriver) { return GfBdatChrDr::get()->getChrDrVoice(dataDriver.unknown22); }

u32 GfDataDriver::getSkillPoint(u32 driver) { return getSkillPoint(getSDataDriver(driver)); }

u32 GfDataDriver::getSkillPoint(const SDataDriver &dataDriver) { return dataDriver.m_skillPoint; }

void GfDataDriver::addSkillPoint(u32 driver, int skillPoint) { addSkillPoint(getSDataDriver(driver), skillPoint); }

void GfDataDriver::addSkillPoint(SDataDriver &dataDriver, int skillPoint) {
  dataDriver.m_skillPoint += skillPoint;
  if (skillPoint > 0) {
    dataDriver.unknownbc += skillPoint;
  }
}

bool GfDataDriver::getValidEnhance(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver) { return getValidEnhance(enhances, getSDataDriver(driver)); }

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Adds the skill enhances of a driver to a list. User: GfDataDriver::getValidEnhance (0x71002ab124). Forms tried without it, in getValidEnhance: the local list in the function scope, declared
// first or at its use, gives 166 instructions against the game's 157.
void appendSkillEnhances(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver) {
  mm::mtl::FixedVector<u16, 64> list;
  GfDataDriverSkill::getSkillEnhance(list, driver);
  unknown045(enhances, list);
}

// Inferred role: calls a function for each blade of the driver's set with whether its slot is the current one; the count is read once per loop (see getValidEnhance); original name unknown.
// The three loops of getValidEnhance written out match too (157 instructions, measured); they share this helper because it matches as well (decision 31, P4), not because of the repeated block.
template <typename Func> void unknown048(const SDataDriver &dataDriver, Func func) {
  int setBladeNum = GfDataDriver::getMaxSetBladeNum(dataDriver);
  for (int slot = 0; slot < setBladeNum; slot++) {
    u32 blade = dataDriver.unknown26[slot];
    if (blade != 0) {
      func(blade, slot == dataDriver.m_bladeSet);
    }
  }
}

} // namespace

// 0x71002ab124 (157 instructions). The helpers unknown040 (0x71002a6dbc, out of line), unknown041 (0x710029a61c, out of line), unknown042 (0x710029a730, out of line) and unknown043 (inlined) are
// defined in gf_data_enemy.cpp, where their other user GfDataEnemy::getValidEnhance is. The game reads the number of set blades once per loop (`unknown048` reads it into a local; a loop
// with `slot < getMaxSetBladeNum(dataDriver)` in the condition gives 129 instructions, the count being recomputed in each iteration).
bool GfDataDriver::getValidEnhance(mm::mtl::FixedVector<u16, 64> &enhances, const SDataDriver &dataDriver) {
  getEquipAcceEnhance(enhances, dataDriver);
  unknown048(dataDriver, [&enhances](u32 blade, bool isCurrent) { unknown043(enhances, blade, isCurrent); });
  unknown048(dataDriver, [&enhances](u32 blade, bool isCurrent) { unknown041(enhances, blade, isCurrent); });
  unknown048(dataDriver, [&enhances](u32 blade, bool isCurrent) { unknown042(enhances, blade, isCurrent); });
  appendSkillEnhances(enhances, dataDriver.unknown22);
  return !enhances.empty();
}

u32 GfDataDriver::getExtraMountNpcRsc(u32 driver) { return GfBdatRsc::get()->getDriverParamExtMountNpc(driver); }

const char *GfDataDriver::getExtraMountBone(u32 driver) { return GfBdatRsc::get()->getDriverParamExtMountBone(driver); }

u32 GfDataDriver::getExtraMountCondition(u32 driver) { return GfBdatRsc::get()->getDriverParamExtMountCond(driver); }

int GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT slot, int index) { return (index < 0 ? slot + 1 : slot * SLOT_UNKNOWN_5 + index) + FILE_INDEX_UNKNOWN_649; }

int GfDataDriver::getDebugAppendDeathBlowEfbFileIdx(u32 index) { return index + FILE_INDEX_UNKNOWN_655; }

int GfDataDriver::getWeaponEabFileIdx(int slot) { return mm::max(slot, 0) + FILE_INDEX_UNKNOWN_154; }

int GfDataDriver::getDeathBlowEabFileIdx(DBSLOT slot, int index) { return (index < 0 ? slot + 1 : slot * SLOT_UNKNOWN_5 + index) + FILE_INDEX_UNKNOWN_180; }

int GfDataDriver::getDebugAppendDeathBlowEabFileIdx(u32 index) { return index + FILE_INDEX_UNKNOWN_181; }

int GfDataDriver::getWeaponSwtFileIdx(int slot) { return mm::max(slot, 0) + FILE_INDEX_UNKNOWN_101; }

int GfDataDriver::getWeaponAnmFileIdx(int slot) { return mm::max(slot, 0) + FILE_INDEX_UNKNOWN_48; }

bool GfDataDriver::isNeedAttributeResource(u32 driver, u32 blade) {
  u32 weaponType = GfDataBlade::getBladeWpnType(blade);
  bool isNeed = !GfDataBlade::isRegularBlade(blade);
  if (blade != 0) {
    // One ternary: with the two driver checks as separate terms of the chain the game's join block is laid out before the driver 6 test.
    isNeed = driver == DRIVER_UNKNOWN_4 || isNeed ||
             (driver == DRIVER_UNKNOWN_1 ? blade == BLADE_HOMURA || blade == BLADE_HIKARI || blade == BLADE_HOMURI : (driver == DRIVER_UNKNOWN_2 || driver == DRIVER_UNKNOWN_3) && weaponType == 3) ||
             (driver == DRIVER_UNKNOWN_6 && weaponType != 7);
  }
  return isNeed && blade != BLADE_SAIKA;
}

bool GfDataDriver::isNeedAttributeResourceDeathBlow(u32 driver, u32 blade) { return GfDataBlade::isNeedAttributeResourceDeathBlow(blade, driver); }

const char *GfDataDriver::getBelongingMountBone() { return "MT_wire"; }

const char *GfDataDriver::getBelongingMountBoneA() { return "EX_wireA"; }

const char *GfDataDriver::getBelongingMountBoneB() { return "EX_wireB"; }

u32 GfDataDriver::getPouchItemNum(u32 driver, u32 item) {
  if (item == 0) {
    return 0;
  }

  u32 itemNum = 0;
  for (u32 slot = 0; slot < POUCH_UNKNOWN_3; slot++) {
    if (getSDataDriver(driver).m_pouchData[slot].unknown04 == item) {
      itemNum++;
    }
  }

  return itemNum;
}

bool GfDataDriver::isUsedFavorite(u32 driver, FAVORITE favorite) { return (GfGameFlag::getLocal(8, FLAG_UNKNOWN_3980 + driver) & 1 << favorite) != 0; }

// 0x71002abe28 (77 instructions). The flag word has one bit per favorite (see isUsedFavorite): items 2 and 3 are the bits 4 and 8, categories 0 and 1 the bits 1 and 2. getFavorite is inlined
// into the two unrolled loops (a null driver skips the items, the category loop is left for a zero category). Ruling 8 (P4): the item loop repeats the head of the one of isFavoriteItem
// (line below), whose body returns a bool, while the bit to set here is the index of the matching favorite: there is no call form to measure (isFavoriteItem answers only whether some
// favorite matches). The `i < 2` spelling of the loop also matches (77 instructions) and was left out because it only changes how the gate sees the loop.
void GfDataDriver::setUsedFavoriteItemForPouch(u32 driver, u32 item) {
  if (item == 0) {
    return;
  }
  for (u32 favorite = FAVORITE_UNKNOWN_2; favorite <= FAVORITE_UNKNOWN_3; favorite++) {
    if (getFavorite(driver, static_cast<FAVORITE>(favorite)) == item) {
      GfGameFlag::setLocal(8, FLAG_UNKNOWN_3980 + driver, GfGameFlag::getLocal(8, FLAG_UNKNOWN_3980 + driver) | 1 << favorite);
    }
  }
  u32 category = GfDataItem::getCategory(item);
  if (category != 0) {
    for (u32 favorite = FAVORITE_UNKNOWN_0; favorite <= FAVORITE_UNKNOWN_1; favorite++) {
      if (getFavorite(driver, static_cast<FAVORITE>(favorite)) == category) {
        GfGameFlag::setLocal(8, FLAG_UNKNOWN_3980 + driver, GfGameFlag::getLocal(8, FLAG_UNKNOWN_3980 + driver) | 1 << favorite);
      }
    }
  }
}

u32 GfDataDriver::getFootStep(u32 driver) { return GfBdatChrDr::get()->getChrDrFootStep(driver); }

u32 GfDataDriver::getFootStepEffect(u32 driver) { return GfBdatChrDr::get()->getChrDrFootStepEffect(driver); }

bool GfDataDriver::isActivateWeaponType(u32 driver, u32 weaponType) {
  if (driver == 0) {
    return false;
  }

  return getSDataDriver(driver).unknown59c.test(weaponType);
}

void GfDataDriver::setActivateWeaponType(u32 driver, u32 weaponType) {
  if (driver == 0) {
    return;
  }

  getSDataDriver(driver).unknown59c.set(weaponType);
}

bool GfDataDriver::isDriver(u32 driver) { return driver >= DRIVER_UNKNOWN_1 && driver <= DRIVER_UNKNOWN_9; }

u32 GfDataDriver::getEyeRotControl(u32 driver) {
  if (driver == 0) {
    return 0;
  }

  return GfBdatChrDr::get()->getChrDrEyeRot(driver);
}

bool GfDataDriver::isEnableEquipBlade(u32 driver, u32 blade) {
  if (blade == 0) {
    return false;
  }

  u32 setDriver = GfDataBlade::getSDataBlade(blade).m_driverBySetBlade;
  if (setDriver != 0 && setDriver != driver) {
    return false;
  }

  u32 creator = GfDataBlade::getSDataBlade(blade).unknown02;
  if (driver != DRIVER_UNKNOWN_1) {
    return creator != 0 && creator == driver;
  }
  if (creator == 0) {
    return false;
  }
  if (creator == DRIVER_UNKNOWN_1) {
    return true;
  }
  if (GfGameManager::isRexAwakening()) {
    return true;
  }

  return GfDataUtil::isClearGame();
}

bool GfDataDriver::isAttachedParty(u32 driver) {
  if (driver == 0) {
    return false;
  }

  return getSDataDriver(driver).unknown571 != 0;
}

bool GfDataDriver::isEquipDefaultAcce(u32 driver) {
  if (driver == 0) {
    return false;
  }

  return getSDataDriver(driver).unknown572 != 0;
}

u32 GfDataDriver::getExpNextLevel(const SDataDriver &dataDriver) {
  u32 level = dataDriver.m_level;
  u32 exp = dataDriver.m_battleExp;
  u32 growExp = GfBdatBtl::get()->getGrowLevelExp(level + 1);
  if (exp > growExp) {
    return growExp;
  }
  if (level >= DRIVER_UNKNOWN_99) {
    return 0;
  }
  return growExp - exp;
}

u32 GfDataDriver::getExpNextLevel(u32 driver) { return getExpNextLevel(getSDataDriver(driver)); }

u32 GfDataDriver::getBattleExpNextLevel(u32 driver) { return getExpNextLevel(getSDataDriver(driver)); }

u32 GfDataDriver::getBattleExpNextLevel(const SDataDriver &dataDriver) {
  // Ruling 8 (P4): repeats the statements of getExpNextLevel(const SDataDriver &). The game's copy at 0x71002a9ad8 has
  // 17 instructions (subs + b.lo); a call to getExpNextLevel inlines it as 18 instructions with a csel and does not match.
  u32 level = dataDriver.m_level;
  u32 exp = dataDriver.m_battleExp;
  u32 growExp = GfBdatBtl::get()->getGrowLevelExp(level + 1);
  if (exp > growExp) {
    return growExp;
  }
  if (level >= DRIVER_UNKNOWN_99) {
    return 0;
  }
  return growExp - exp;
}

int GfDataDriver::getSetIdByBlade(const SDataDriver &dataDriver, u32 blade) {
  int count = getMaxSetBladeNum(dataDriver);
  for (int slot = 0; slot < count; slot++) {
    if (getBlade(dataDriver, slot) == blade) {
      return slot;
    }
  }

  return -1;
}

int GfDataDriver::getSetIdByBlade(u32 driver, u32 blade) { return getSetIdByBlade(getSDataDriver(driver), blade); }

// Inferred role: keeps the set blade on the form of the Homura/Hikari pair (0x71002a82dc); original name unknown.
static void unknown057(SDataDriver &dataDriver) {
  if (dataDriver.m_bladeSet < 0) {
    return;
  }
  u32 blade = dataDriver.unknown26[dataDriver.m_bladeSet];
  if (blade == BLADE_HOMURA) {
    if (GfDataManager::getDataGame()->unknown10ae7d) {
      int slot = GfDataDriver::getSetIdByBlade(dataDriver, BLADE_HIKARI);
      if (slot >= 0) {
        dataDriver.m_bladeSet = slot;
      } else {
        GfDataManager::getDataGame()->unknown10ae7d = false;
      }
    }
  } else if (blade == BLADE_HIKARI) {
    if (!GfDataManager::getDataGame()->unknown10ae7d) {
      int slot = GfDataDriver::getSetIdByBlade(dataDriver, BLADE_HOMURA);
      if (slot >= 0) {
        dataDriver.m_bladeSet = slot;
      } else {
        GfDataManager::getDataGame()->unknown10ae7d = true;
      }
    }
  }
}

bool GfDataDriver::setEquipBlade(u32 driver, bool isEquip, int slot) {
  if (slot < 0) {
    return false;
  }
  GfDataManager::getDataGame();
  SDataDriver &dataDriver = getSDataDriver(driver);
  u16 &blade = dataDriver.unknown26[slot];
  if (isEquip) {
    if (GfDataBlade::getSDataBlade(blade).m_driverBySetBlade != dataDriver.unknown22) {
      blade = 0;
      return false;
    }
    dataDriver.m_bladeSet = slot;
  } else if (dataDriver.m_bladeSet == slot) {
    dataDriver.m_bladeSet = -1;
  }
  return true;
}

bool GfDataDriver::setBlade(u32 driver, u32 blade, int slot) {
  getSDataDriver(driver);
  getSDataDriver(driver);
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  SDataDriver &dataDriver = getSDataDriver(driver);
  ActivateType before = GfDataBlade::getBladeActivateType(dataBlade);
  if (driver != 0) {
    int count = getMaxSetBladeNum(driver);
    slot = getRuleSetBlade(driver, blade, slot);
    for (int i = 0; i < count; ++i) {
      if (dataDriver.unknown26[i] == blade) {
        slot = i;
        break;
      }
    }
  }
  if (slot < 0) {
    if (dataDriver.unknown26[0] == 0) {
      slot = 0;
    } else if (dataDriver.unknown26[1] == 0) {
      slot = 1;
    } else if (dataDriver.unknown26[2] == 0) {
      slot = 2;
    }
  }
  // With the first three slots full the slot stays -1 (csel at 0x71002a01fc) and the element before the array is read and written, as in the game: no test before the ldrh at 0x71002a0220.
  if (dataDriver.unknown26[slot] == blade) {
    unknown005(driver, blade);
    return false;
  }
  dataDriver.unknown26[slot] = dataBlade.unknown06;
  dataBlade.m_driverBySetBlade = driver;
  if (dataDriver.m_bladeSet < 0) {
    setEquipBlade(driver, true, slot);
    unknown057(dataDriver);
  }
  unknown005(driver, blade);
  GfEvent::callBladeActivate(blade, before, ACTIVATE_TYPE_UNKNOWN_2);
  return true;
}

bool GfDataDriver::unsetBlade(u32 blade) {
  if (blade == 0) {
    return true;
  }
  GfDataManager::getDataGame();
  SDataBlade &dataBlade = GfDataBlade::getSDataBlade(blade);
  u32 driver = dataBlade.m_driverBySetBlade;
  if (driver == 0) {
    return false;
  }
  ActivateType before = dataBlade.m_dataType == 2 ? ACTIVATE_TYPE_UNKNOWN_3 : dataBlade.m_dataType == 1 ? ACTIVATE_TYPE_UNKNOWN_2 : ACTIVATE_TYPE_UNKNOWN_0;
  SDataDriver &dataDriver = getSDataDriver(driver);
  int slot = -1;
  for (int i = 0; i < getMaxSetBladeNum(driver); ++i) {
    if (dataDriver.unknown26[i] == blade) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    return true;
  }
  dataDriver.unknown26[slot] = 0;
  dataBlade.m_driverBySetBlade = 0;
  if (driver == 1 && GfDataBlade::getSDataBlade(blade).unknown89e) {
    GfDataBlade::getSDataBlade(blade).unknown89e = 0;
  }
  if (dataDriver.m_bladeSet == slot) {
    if (blade == BLADE_HOMURA && getSetIdByBlade(dataDriver, BLADE_HIKARI) >= 0) {
      dataDriver.m_bladeSet = 3;
      unknown057(dataDriver);
    } else if (blade == BLADE_HIKARI && getSetIdByBlade(dataDriver, BLADE_HOMURA) >= 0) {
      dataDriver.m_bladeSet = getSetIdByBlade(dataDriver, BLADE_HOMURA);
      unknown057(dataDriver);
    } else {
      bool isDone = false;
      for (int i = 0; i < getMaxSetBladeNum(driver); ++i) {
        if (dataDriver.unknown26[i] != 0) {
          getSDataDriver(driver);
          SDataDriver &current = getSDataDriver(driver);
          u32 selected = current.unknown26[i];
          if (GfDataBlade::getSDataBlade(selected).m_driverBySetBlade == current.unknown22) {
            current.m_bladeSet = i;
            unknown057(dataDriver);
            isDone = true;
            break;
          }
          isDone = true;
          current.unknown26[i] = 0;
        }
      }
      // Nothing was in the other slots: no set blade is left.
      if (!isDone) {
        dataDriver.m_bladeSet = -1;
      }
    }
  }
  GfEvent::callBladeActivate(blade, before, GfDataBlade::getBladeActivateType(dataBlade));
  return true;
}

u32 GfDataDriver::getDriverBySetBlade(u32 blade) { return GfDataBlade::getSDataBlade(blade).m_driverBySetBlade; }

u32 GfDataDriver::getDummyBlade(const SDataDriver &dataDriver) {
  if (dataDriver.unknown22 == DRIVER_UNKNOWN_1) {
    return BLADE_UNKNOWN_1012;
  }

  if (dataDriver.unknown22 != DRIVER_UNKNOWN_9) {
    if (dataDriver.unknown22 == DRIVER_UNKNOWN_7) {
      return BLADE_UNKNOWN_1013;
    }
    return 0;
  }

  return BLADE_UNKNOWN_1073;
}

u32 GfDataDriver::getDummyBlade(u32 driver) {
  if (driver == DRIVER_UNKNOWN_1) {
    return 0x3f4;
  }

  if (driver != 9) {
    if (driver == 7) {
      return 0x3f5;
    }
    return 0;
  }

  return 0x431;
}

const char *GfDataDriver::getBelongingModelName(const GfInitParamDriver &param) {
  if (param.m_bladeID == 1) {
    return (param.unknown08 | 4) == 0xd ? "oj/oj300002" : "oj/oj300001";
  }

  return nullptr;
}

ActivateType GfDataDriver::getDriverActivateType(const SDataDriver &dataDriver) {
  if (dataDriver.m_dataType != 1) {
    return ACTIVATE_TYPE_UNKNOWN_0;
  }

  if (GfDataParty::isExistDriver(dataDriver.unknown22)) {
    return ACTIVATE_TYPE_UNKNOWN_2;
  }

  return ACTIVATE_TYPE_UNKNOWN_1;
}

ActivateType GfDataDriver::getDriverActivateType(u32 driver) {
  if (driver == 0) {
    return ACTIVATE_TYPE_UNKNOWN_0;
  }

  return getDriverActivateType(getSDataDriver(driver));
}

bool GfDataDriver::isActivateParty(u32 driver) {
  if (driver == 0) {
    return false;
  }

  if (getSDataDriver(driver).m_dataType != 1) {
    return false;
  }

  return static_cast<u32>(GfDataParty::getDriverPartyID(driver)) < 3;
}

bool GfDataDriver::isActivateReserver(u32 driver) {
  if (getSDataDriver(driver).m_dataType != 1) {
    return false;
  }

  return static_cast<u32>(GfDataParty::getDriverPartyID(driver) - 3) < 7;
}

bool GfDataDriver::isActivateUnuse(u32 driver) { return getSDataDriver(driver).m_dataType == 0; }

bool GfDataDriver::setActivateUnuse(u32 driver) {
  if (driver == 0) {
    return false;
  }

  ActivateType activateType = getDriverActivateType(getSDataDriver(driver));
  SDataDriver &dataDriver = getSDataDriver(driver);
  if (dataDriver.m_dataType != 0) {
    dataDriver.m_dataType = 0;
  }

  bool isChanged = false;
  int partyId = GfDataParty::getDriverPartyID(driver);
  if (partyId != -1) {
    isChanged = unknown012(driver, partyId);
  }

  GfEvent::callDriverActivate(driver, activateType, getDriverActivateType(getSDataDriver(driver)));
  return isChanged;
}

bool GfDataDriver::setActivateParty(u32 driver, u32 partyId) {
  ActivateType activateType = getDriverActivateType(driver);
  int currentId = GfDataParty::getDriverPartyID(driver);
  if (partyId != -1 && currentId == partyId) {
    return false;
  }
  if (currentId != -1) {
    setActivateUnuse(driver);
  }
  if (driver != 0) {
    SDataDriver &dataDriver = getSDataDriver(driver);
    if (dataDriver.m_dataType != 1) {
      dataDriver.m_dataType = 1;
    }
  }

  if (partyId == -1) {
    for (u32 member = 0; member < PARTY_UNKNOWN_10; member++) {
      if (GfDataParty::getDriver(member) == 0) {
        partyId = member;
        break;
      }
    }
    if (partyId == -1) {
      unknown050(driver);
      return false;
    }
  }

  unknown050(driver);
  if (getBladeSet(driver) < 0) {
    u32 blade = getDummyBlade(driver);
    if (blade != 0) {
      GfDataBlade::setActivateDriver(blade, 0, driver, 0);
    }
  }
  bool isChanged = GfDataParty::setDriver(partyId, driver);
  GfEvent::callDriverActivate(driver, activateType, getDriverActivateType(driver));
  if (getBladeSet(driver) < 0) {
    equipDriverBladeFromReserverBlade(driver);
  } else if (getBlade(driver, -1) == 0) {
    for (int slot = 0; slot < static_cast<int>(SET_BLADE_UNKNOWN_3); slot++) {
      if (getBlade(driver, slot) != 0) {
        setEquipBlade(driver, true, slot);
        break;
      }
    }
  }
  return isChanged;
}

bool GfDataDriver::setActivateReserver(u32 driver, u32 partyId) {
  if (driver == 0) {
    return false;
  }

  ActivateType activateType = getDriverActivateType(getSDataDriver(driver));
  SDataDriver &dataDriver = getSDataDriver(driver);
  if (dataDriver.m_dataType != 1) {
    dataDriver.m_dataType = 1;
  }
  unknown050(driver);

  int currentId = GfDataParty::getDriverPartyID(driver);
  if (partyId != -1 && currentId == partyId) {
    return false;
  }
  if (partyId == -1) {
    for (u32 member = MEMBER_UNKNOWN_3; member < PARTY_UNKNOWN_10; member++) {
      if (GfDataParty::getDriver(member) == 0) {
        partyId = member;
        break;
      }
    }
    if (partyId == -1) {
      return false;
    }
  }
  if (currentId != -1) {
    unknown012(driver, currentId);
  }

  bool isChanged = GfDataParty::setDriver(partyId, driver);
  GfEvent::callDriverActivate(driver, activateType, getDriverActivateType(getSDataDriver(driver)));
  return isChanged;
}

bool GfDataDriver::isActivatePartyAll(u32 driver) {
  if (driver == 0) {
    return false;
  }

  return getSDataDriver(driver).m_dataType == 1;
}

int GfDataDriver::getRuleSetBlade(u32 driver, u32 blade, int slot) {
  if (driver == DRIVER_UNKNOWN_1) {
    switch (blade) {
    case BLADE_HIKARI: {
      // The game inlines GfDataBlade::getDriverSetID(BLADE_HOMURA) here (0x71002a0974). The miss test is the game's
      // separate "return slot" path (0x71002a0a10 jumps straight to the return when the search ends without a hit);
      // without `else if (id < 0) return slot;` the call gives 51 instructions against the game's 47.
      int id = GfDataBlade::getDriverSetID(BLADE_HOMURA);
      if (id == 0) {
        slot = 3;
      } else if (id < 0) {
        return slot;
      }
      break;
    }
    case BLADE_HOMURI:
      slot = 4;
      break;
    }
  }

  return slot;
}

bool GfDataDriver::isEmptySetBlade(u32 blade, u32 driver, int slot) {
  if (driver == 0) {
    return false;
  }

  SDataDriver &dataDriver = getSDataDriver(driver);
  slot = getRuleSetBlade(driver, blade, slot);
  if (slot < 0) {
    return dataDriver.unknown26[0] == 0 || dataDriver.unknown26[1] == 0 || dataDriver.unknown26[2] == 0;
  }

  return dataDriver.unknown26[slot] == 0;
}

bool GfDataDriver::leaveOneRareBlade(u32 driver) {
  for (int slot = 2; slot >= 0; slot--) {
    u32 blade = getBlade(driver, slot);
    if (blade == 0) {
      return true;
    }
    if (GfDataBlade::isRareBlade(blade)) {
      unsetBlade(blade);
      return true;
    }
  }
  return false;
}

bool GfDataDriver::leaveOneCommonBlade(u32 driver) {
  for (int slot = 2; slot >= 0; slot--) {
    u32 blade = getBlade(driver, slot);
    if (blade == 0) {
      return true;
    }
    if (GfDataBlade::isCommonBlade(blade)) {
      unsetBlade(blade);
      return true;
    }
  }
  return false;
}

bool GfDataDriver::leaveOneScenarioBlade(u32 driver) {
  for (int slot = 2; slot >= 0; slot--) {
    u32 blade = getBlade(driver, slot);
    if (blade == 0) {
      return true;
    }
    if (blade != BLADE_HOMURA && GfDataBlade::isRegularBlade(blade)) {
      unsetBlade(blade);
      return true;
    }
  }
  return false;
}

bool GfDataDriver::isKizunaringComplete(u32 driver, bool isSecond) { return (getSDataDriver(driver).unknown573 & (isSecond ? 2 : 1)) != 0; }

void GfDataDriver::setKizunaringComplete(u32 driver, bool isSecond) {
  SDataDriver &dataDriver = getSDataDriver(driver);
  dataDriver.unknown573 = dataDriver.unknown573 | (isSecond ? 2 : 1);
}

bool GfDataDriver::isFavoriteCategory(u32 driver, u32 item) {
  if (item == 0) {
    return false;
  }

  u32 category = GfDataItem::getCategory(item);
  if (driver == 0) {
    return category == 0;
  }

  if (GfBdatChrDr::get()->getChrDrFavoriteCategory(driver, 0) == category) {
    return true;
  }

  return GfBdatChrDr::get()->getChrDrFavoriteCategory(driver, 1) == category;
}

u32 GfDataDriver::getFavorite(u32 driver, FAVORITE favorite) {
  if (driver != 0) {
    if (static_cast<u32>(favorite) < 2) {
      return GfBdatChrDr::get()->getChrDrFavoriteCategory(driver, favorite);
    }
    if ((static_cast<u32>(favorite) & 0xfffffffe) == 2) {
      return GfBdatChrDr::get()->getChrDrFavoriteItem(driver, static_cast<u32>(favorite) - 2);
    }
  }

  return 0;
}

bool GfDataDriver::isFavoriteItem(u32 driver, u32 item) {
  if (item == 0) {
    return false;
  }

  for (u32 favorite = FAVORITE_UNKNOWN_2; favorite <= FAVORITE_UNKNOWN_3; favorite++) {
    if (getFavorite(driver, static_cast<FAVORITE>(favorite)) == item) {
      return true;
    }
  }

  return false;
}

void GfDataDriver::setPouchData(u32 driver, u32 slot, const SDataPouch &pouch) {
  SDataPouch *dataPouch = &getSDataDriver(driver).m_pouchData[slot];
  dataPouch->_06 = pouch._06;
  dataPouch->unknown04 = pouch.unknown04;
  dataPouch->unknown00 = pouch.unknown00;
}

int GfDataDriver::getSetIdByDummyBlade(u32 driver) {
  SDataDriver &dataDriver = getSDataDriver(driver);
  if (driver != 0) {
    for (int slot = 0; slot < getMaxSetBladeNum(driver); slot++) {
      if (GfDataBlade::isDummyBlade(dataDriver.unknown26[slot])) {
        return slot;
      }
    }
  }

  return -1;
}

namespace {

// Inferred role: equips an activated blade on a driver, appends it to the list, and when the driver the blade came from has no blade set left hands that driver to unknown046 (a tail call;
// driver 0 included: getBladeSet(0) is -1); original name unknown. 0x71002b8364 (85 instructions, no symbol; in the game after the tutorial functions, called from 0x71002a7070 in unknown046).
// Written `previousDriver != 0 && getBladeSet(...) < 0` it has 85 instructions and one row (the null driver returns instead of recursing).
void unknown047(u32 driver, u32 blade, mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> &equipped);

// Inferred role: equips the first free reserver blade on a driver and records it, or the driver's own default blade (2: 1004, 6: 1009, 3: 1010); original name unknown.
// 0x71002a6f8c (89 instructions). The reserver loop is a range-for over references that reads `reserver` again at each use (a `u32 blade` local, or a copy, keeps the value in a callee-saved
// register: 88 or 89 instructions with other registers), the range test is unsigned through BLADE_ID_UNKNOWN_1001 (`BLADE_UNKNOWN_1001` is an int: `b.lt`), and the default blades are a switch
// with its cases written 3, 2, 6: with the cases in the order 2, 6, 3 or an if chain the game's compares 2, 6, 3 come out in another block order (8 to 14 rows).
void unknown046(u32 driver, mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> &equipped) {
  mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> reservers;
  GfDataBlade::getListReserver(reservers);
  for (u16 &reserver : reservers) {
    if (mm::mtl::find(equipped.begin(), equipped.end(), reserver) == equipped.end()) {
      if (reserver - BLADE_ID_UNKNOWN_1001 >= 3 && GfDataDriver::isEnableEquipBlade(driver, reserver)) {
        GfDataBlade::setActivateReserver(reserver);
        GfDataDriver::setBlade(driver, reserver, -1);
        equipped.push_back(reserver);
        return;
      }
    }
  }
  switch (driver) {
  case 3:
    unknown047(3, 1010, equipped);
    break;
  case 2:
    unknown047(2, 1004, equipped);
    break;
  case 6:
    unknown047(6, 1009, equipped);
    break;
  }
}

void unknown047(u32 driver, u32 blade, mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> &equipped) {
  if (blade == 0 || GfDataBlade::getSDataBlade(blade).m_dataType == 0) {
    return;
  }
  u32 previousDriver = GfDataBlade::getSDataBlade(blade).m_driverBySetBlade;
  GfDataDriver::unsetBlade(blade);
  GfDataDriver::setBlade(driver, blade, -1);
  equipped.push_back(blade);
  if (GfDataDriver::getBladeSet(previousDriver) < 0) {
    unknown046(previousDriver, equipped);
  }
}

} // namespace

// 0x71002a12b8 (14 instructions): the list of equipped blades lives in this frame (864 bytes).
void GfDataDriver::equipDriverBladeFromReserverBlade(u32 driver) {
  mm::mtl::FixedVector<u16, BLADE_UNKNOWN_422> equipped;
  unknown046(driver, equipped);
}

} // namespace gf
