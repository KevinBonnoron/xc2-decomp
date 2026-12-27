#include "gf/data/gf_data_store.h"

#include <new>

#include "gf/data/gf_bdat_maplist.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_develop.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_util.h"
#include "gf/field/gf_real_time.h"
#include "gf/gf_allocator.h"
#include "gf/sound/gf_master_volume.h"
#include "mm_mtl/fixed_array.h"
#include "types.h"

namespace gf {

GfDataStore::GfDataStore(const GfSetupParam &param) : mInitialized(false) { initialize(param); }

GfDataStore::~GfDataStore() {}

void GfDataStore::initialize(const GfSetupParam &) {
  initSystemData();
  initGameData();
  initOptionData();
  mInitialized = true;
}

void GfDataStore::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfDataStore(param); }

void GfDataStore::destroy() {
  GfDataStore *dataStore = get();
  dataStore->finalize();
  delete dataStore;
}

void GfDataStore::finalize() { mInitialized = false; }

bool GfDataStore::isInitialized() {
  GfDataStore *dataStore = get();
  if (dataStore == nullptr) {
    return false;
  }

  return dataStore->mInitialized;
}

void GfDataStore::clear() {
  initSystemData();
  initGameData();
  initOptionData();
}

void GfDataStore::initSystemData() { get()->mDataSystem.m_realTime = RealTime(); }

void GfDataStore::initGameData() {
  new (&get()->mDataGame) SDataGame();
  for (u32 nation = 1; nation <= NATION_UNKNOWN_8; nation++) {
    GfDataDevelop::setLevel(nation, 0);
  }

  GfDataMercenaries::setLevel(0);
  GfDataUtil::initializeSaveDataDriverAndBlade();

  SDataGame *dataGame = GfDataManager::getDataGame();
  GfBdatMaplist *bdatMaplist = GfBdatMaplist::get();
  for (u32 map = bdatMaplist->getMaplistStart(); map < bdatMaplist->getMaplistEnd(); map++) {
    dataGame->m_weather.unknown00[map].unknown1c = map == MAP_UNKNOWN_10;
  }
}

void GfDataStore::initOptionData() {
  GfDataStore *dataStore = get();
  if (dataStore != nullptr) {
    new (&dataStore->mDataOption) SDataOption();
  }
}

SDataSystem &GfDataStore::getDataSystem() { return get()->mDataSystem; }

SDataGame &GfDataStore::getDataGame() { return get()->mDataGame; }

SDataOption &GfDataStore::getDataOption() { return get()->mDataOption; }

void GfDataStore::setGameData(const SDataSystem *dataSystem, const SDataGame *dataGame, const SDataOption *dataOption) {
  GfDataStore *dataStore = get();
  if (dataStore == nullptr) {
    return;
  }

  if (dataGame != nullptr) {
    dataStore->mDataGame = *dataGame;
    GfDataUtil::refreshBladeSaveData();
    GfDataUtil::refreshBdatParam();

    u32 blade = GfDataDriver::getBlade(DRIVER_UNKNOWN_1, -1);
    if (GfDataBlade::isHikariCurrent()) {
      if (blade == BLADE_HOMURA && GfDataBlade::isActivateParty(BLADE_HIKARI)) {
        GfDataBlade::setHikariCurrent(false);
      }
    } else if (blade == BLADE_HIKARI && GfDataBlade::isActivateParty(BLADE_HOMURA)) {
      GfDataBlade::setHikariCurrent(true);
    }

    GfDataManager::getDataGame()->unknown10ae81 = 0;
  }

  if (dataSystem != nullptr) {
    dataStore->mDataSystem.unknown00 = dataSystem->unknown00;
    dataStore->mDataSystem.m_realTime = dataSystem->m_realTime;
  }

  if (dataOption != nullptr) {
    dataStore->mDataOption = *dataOption;
  }
}

void GfDataStore::setupOptionData(const SDataOption &dataOption) {
  GfDataStore *dataStore = get();
  if (dataStore != nullptr) {
    dataStore->mDataOption = dataOption;
  }
}

void SSoundUiOption::clear() {
  GfMasterVolume masterVolume;
  _1a = 0x80;
  _1c = true;
  unknown00 = masterVolume.getEventVoiceVolume() * unknown005;
  unknown02 = masterVolume.getEventCsVolume() * unknown005;
  unknown04 = masterVolume.getEventBgmVolume() * unknown005;
  unknown06 = masterVolume.getEventSeVolume() * unknown005;
  unknown08 = masterVolume.getGameBgmVolume() * unknown005;
  unknown0a = masterVolume.getGameEnvVolume() * unknown005;
  unknown0c = masterVolume.getGameWeatherVolume() * unknown005;
  unknown0e = masterVolume.getGameSeVolume() * unknown005;
  unknown10 = masterVolume.getPlayerVoiceVolume() * unknown005;
  unknown12 = masterVolume.getEnemyVoiceVolume() * unknown005;
  unknown14 = masterVolume.getNareVoiceVolume() * unknown005;
  unknown16 = masterVolume.getSystemVolume() * unknown005;
  unknown18 = masterVolume.getMenuBgmVolume() * unknown005;
}

bool SSoundUiOption::isDirty(const SSoundUiOption &other) {
  return _1a != other._1a || unknown00 != other.unknown00 || unknown02 != other.unknown02 || unknown04 != other.unknown04 || unknown06 != other.unknown06 || unknown08 != other.unknown08 ||
         unknown0a != other.unknown0a || unknown0c != other.unknown0c || unknown0e != other.unknown0e || unknown10 != other.unknown10 || unknown12 != other.unknown12 || unknown14 != other.unknown14 ||
         unknown16 != other.unknown16 || unknown18 != other.unknown18 || _1c != other._1c || _1d != other._1d;
}

} // namespace gf
