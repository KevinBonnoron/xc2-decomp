#include "gf/game/gf_game_cond.h"

#include <stddef.h>

#include "gf/data/gf_bdat_cond.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_item.h"
#include "gf/data/gf_data_mercenaries.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_quest.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_field_time.h"
#include "gf/field/gf_field_weather.h"
#include "gf/game/achiev/gf_achiev_manager.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/quest/gf_achiev_quest.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/gf_allocator.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_scom.h"
#include "gf/util/gf_item_util.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {

enum {
  QUEST_UNKNOWN_2 = 2, // Inferred role: quest flag count; original name unknown.
};

enum {
  CLOUD_HEIGHT_UNKNOWN_0, // Inferred role: cloud height any; original name unknown.
  CLOUD_HEIGHT_UNKNOWN_1, // Inferred role: cloud height low; original name unknown.
  CLOUD_HEIGHT_UNKNOWN_2, // Inferred role: cloud height high; original name unknown.
};

enum {
  WEATHER_UNKNOWN_32 = 32, // Inferred role: weather bit count; original name unknown.
};

enum {
  IDEA_UNKNOWN_4 = 4, // Inferred role: idea count; original name unknown.
  IDEA_UNKNOWN_5 = 5, // Inferred role: idea result count; original name unknown.
};

enum {
  ACHIEVEMENT_UNKNOWN_6 = 6, // Inferred role: achievement line field skill first; original name unknown.
};

enum {
  PARTY_CONDITION_UNKNOWN_0 = 0, // Inferred role: party condition activate; original name unknown.
  PARTY_CONDITION_UNKNOWN_1 = 1, // Inferred role: party condition member; original name unknown.
  PARTY_CONDITION_UNKNOWN_2 = 2, // Inferred role: party condition leader; original name unknown.
  PARTY_CONDITION_UNKNOWN_5 = 5, // Inferred role: party condition activate unuse; original name unknown.
  PARTY_CONDITION_UNKNOWN_3 = 3, // Inferred role: party condition character count; original name unknown.
};

enum {
  FIELD_UNKNOWN_3 = 3, // Inferred role: field skill count; original name unknown.
};

static GfBdatCond *s_bdatCond;

GfGameCond::GfGameCond(const GfSetupParam &param) { initialize(param); }

void GfGameCond::initialize(const GfSetupParam &) { s_bdatCond = GfBdatCond::get(); }

GfGameCond::~GfGameCond() {}

void GfGameCond::build(const GfSetupParam &param) {
  // __LINE__ must be 87 as in the original file: its value changes the instruction order.
#line 87
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameCond(param);
}

void GfGameCond::destroy() {
  GfGameCond *gameCond = get();
  finalize();
  delete gameCond;
}

void GfGameCond::finalize() { s_bdatCond = nullptr; }

bool GfGameCond::isQuest(u32 condition) {
  u32 emptyCount = 0;
  {
    u32 notQuestFlag;
    QuestID notQuest;
    notQuestFlag = s_bdatCond->getConditionQuestNotQuestFlag(condition, 0);
    notQuest.unknown00 = notQuestFlag;
    notQuest.unknown02 = notQuestFlag >> 16;
    if (notQuest.empty()) {
      emptyCount++;
    } else {
      u32 state = GfQuestInfo::getState(notQuest);
      u32 min = s_bdatCond->getConditionQuestNotQuestFlagMin(condition, 0);
      u32 max = s_bdatCond->getConditionQuestNotQuestFlagMax(condition, 0);
      if (min <= state && state <= max) {
        return false;
      }
    }
    notQuestFlag = s_bdatCond->getConditionQuestNotQuestFlag(condition, 1);
    notQuest.unknown00 = notQuestFlag;
    notQuest.unknown02 = notQuestFlag >> 16;
    if (notQuest.empty()) {
      emptyCount++;
    } else {
      u32 state = GfQuestInfo::getState(notQuest);
      u32 min = s_bdatCond->getConditionQuestNotQuestFlagMin(condition, 1);
      u32 max = s_bdatCond->getConditionQuestNotQuestFlagMax(condition, 1);
      if (min <= state && state <= max) {
        return false;
      }
    }
  }
  {
    u32 questFlag;
    QuestID quest;
    questFlag = s_bdatCond->getConditionQuestQuestFlag(condition, 0);
    quest.unknown00 = questFlag;
    quest.unknown02 = questFlag >> 16;
    if (quest.empty()) {
      emptyCount++;
    } else {
      u32 state = GfQuestInfo::getState(quest);
      u32 min = s_bdatCond->getConditionQuestQuestFlagMin(condition, 0);
      u32 max = s_bdatCond->getConditionQuestQuestFlagMax(condition, 0);
      if (min > state || state > max) {
        return false;
      }
    }
    questFlag = s_bdatCond->getConditionQuestQuestFlag(condition, 1);
    quest.unknown00 = questFlag;
    quest.unknown02 = questFlag >> 16;
    if (quest.empty()) {
      emptyCount++;
    } else {
      u32 state = GfQuestInfo::getState(quest);
      u32 min = s_bdatCond->getConditionQuestQuestFlagMin(condition, 1);
      u32 max = s_bdatCond->getConditionQuestQuestFlagMax(condition, 1);
      if (min > state || state > max) {
        return false;
      }
    }
  }

  return emptyCount != QUEST_UNKNOWN_2 * 2;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: moves a quest out of the states the condition excludes, to the first state outside of [min, max]. User: GfGameCond::applyQuest (0x7100311c6c, 158 instructions). The two passes of the
// unrolled state loop compare differently in the game (cmp #3; b.hs at 0x7100311ec4, cmp #2; b.hi at 0x7100311ed4), which a chain of tests on max does not give. Written in applyQuest: 159.
static void leaveQuestStates(u32 condition, u32 index, QuestID quest) {
  u32 state = GfQuestInfo::getState(quest);
  u32 min = s_bdatCond->getConditionQuestNotQuestFlagMin(condition, index);
  u32 max = s_bdatCond->getConditionQuestNotQuestFlagMax(condition, index);
  if (min <= state && state <= max) {
    for (u32 next = QSTATE_UNKNOWN_0; next <= QSTATE_UNKNOWN_3; next++) {
      if (next < min || max < next) {
        GfQuestInfo::setState(quest, static_cast<QSTATE>(next));
        break;
      }
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: moves a quest to the last state the condition asks for. User: GfGameCond::applyQuest (0x7100311c6c, 158 instructions). Written in applyQuest: 159; both helpers written in it: 160.
static void enterQuestStates(u32 condition, u32 index, QuestID quest) {
  u32 state = GfQuestInfo::getState(quest);
  u32 min = s_bdatCond->getConditionQuestQuestFlagMin(condition, index);
  u32 max = s_bdatCond->getConditionQuestQuestFlagMax(condition, index);
  if (min > state || state > max) {
    GfQuestInfo::setState(quest, static_cast<QSTATE>(max));
  }
}

void GfGameCond::applyQuest(u32 condition) {
  for (u32 i = 0; i < 2; i++) {
    u32 questFlag = s_bdatCond->getConditionQuestNotQuestFlag(condition, i);
    QuestID quest;
    quest.unknown00 = questFlag;
    quest.unknown02 = questFlag >> 16;
    if (!quest.empty()) {
      leaveQuestStates(condition, i, quest);
    }
  }
  for (u32 i = 0; i < 2; i++) {
    u32 questFlag = s_bdatCond->getConditionQuestQuestFlag(condition, i);
    QuestID quest;
    quest.unknown00 = questFlag;
    quest.unknown02 = questFlag >> 16;
    if (!quest.empty()) {
      enterQuestStates(condition, i, quest);
    }
  }
}

bool GfGameCond::isScenario(u32 condition) {
  u16 scenario = GfDataUtil::getScenarioFlag();
  u16 scenarioMin = s_bdatCond->getConditionScenarioScenarioMin(condition);
  u16 scenarioMax = s_bdatCond->getConditionScenarioScenarioMax(condition);
  if (scenarioMax != 0 && (scenarioMin > scenario || scenario > scenarioMax)) {
    return false;
  }

  u16 notScenarioMin = s_bdatCond->getConditionScenarioNotScenarioMin(condition);
  u16 notScenarioMax = s_bdatCond->getConditionScenarioNotScenarioMax(condition);
  if (notScenarioMax != 0 && notScenarioMin <= scenario && scenario <= notScenarioMax) {
    return false;
  }

  return scenarioMin != 0 || scenarioMax != 0 || notScenarioMin != 0 || notScenarioMax != 0;
}

void GfGameCond::applyScenario(u32 condition) {
  if (!isScenario(condition)) {
    GfDataUtil::setScenarioFlag(s_bdatCond->getConditionScenarioScenarioMin(condition));
  }
}

bool GfGameCond::isGameEnv(u32 condition, u32 weatherBits, u32 timeRangeBits, CLOUD_SEA cloudSea) {
  u32 timeRange = s_bdatCond->getConditionEnvTimeRange(condition);
  if (timeRange != 0 && (timeRange & timeRangeBits) == 0) {
    return false;
  }

  u32 weather = s_bdatCond->getConditionEnvWeather(condition);
  if (weather != 0 && (weather & weatherBits) == 0) {
    return false;
  }

  u32 cloudHeight = s_bdatCond->getConditionEnvCloudHeight(condition);
  if (cloudHeight != CLOUD_HEIGHT_UNKNOWN_0) {
    if (cloudSea != 0 && cloudHeight == CLOUD_HEIGHT_UNKNOWN_1) {
      return false;
    }
    if (cloudSea != 1 && cloudHeight == CLOUD_HEIGHT_UNKNOWN_2) {
      return false;
    }
  }

  return true;
}

bool GfGameCond::isGameEnv(u32 condition, u32 map) {
  u32 timeRangeBits = 0;
  if (GfFieldTime::get() != nullptr) {
    timeRangeBits = GfFieldTime::get()->getTimeRangeBits();
  }
  u32 weatherBits = GfFieldWeather::getCurrentMapWeatherBit(false);
  CLOUD_SEA cloudSea = GfFieldWeather::getCloudSea(map);
  return isGameEnv(condition, weatherBits, timeRangeBits, cloudSea);
}

void GfGameCond::applyGameEnv(u32 condition) {
  u32 timeRange = s_bdatCond->getConditionEnvTimeRange(condition);
  if (timeRange != 0 && GfFieldTime::get() != nullptr) {
    GfFieldTime::get()->setTimeRangeBit(timeRange);
  }

  u32 weatherBits = s_bdatCond->getConditionEnvWeather(condition);
  if (weatherBits != 0) {
    u32 weather = WEATHER_A;
    for (u32 bit = 0; bit < WEATHER_UNKNOWN_32; bit++, weather++) {
      if ((weatherBits & (1 << bit)) != 0) {
        break;
      }
    }
    if (weather >= WEATHER_A && weather <= WEATHER_F) {
      GfFieldWeather::setMapWeatherID(static_cast<WEATHERID>(weather));
    }
  }
}

static bool isInRange(u32 value, u32 min, u32 max) { return min <= value && max >= value; }

bool GfGameCond::isFlag(u32 condition, bool *isAboveMin, bool *isBelowMax) {
  u32 flagType = s_bdatCond->getConditionFlagFlagType(condition);
  u32 flagId = s_bdatCond->getConditionFlagFlagID(condition);
  u32 flagMin = s_bdatCond->getConditionFlagFlagMin(condition);
  u32 flagMax = s_bdatCond->getConditionFlagFlagMax(condition);
  u32 value;
  switch (flagType) {
  case 1:
    value = GfGameFlag::getLocal(1, flagId);
    break;
  case 2:
    value = GfGameFlag::getLocal(2, flagId);
    break;
  case 4:
    value = GfGameFlag::getLocal(4, flagId);
    break;
  case 8:
    value = GfGameFlag::getLocal(8, flagId);
    break;
  case 16:
    value = GfGameFlag::getLocal(16, flagId);
    break;
  case 32:
    value = GfGameFlag::getLocal(32, flagId);
    break;
  default:
    return false;
  }

  if (isAboveMin != nullptr) {
    *isAboveMin = flagMin <= value;
  }
  if (isBelowMax != nullptr) {
    *isBelowMax = flagMax >= value;
  }
  return isInRange(value, flagMin, flagMax);
}

void GfGameCond::applyFlag(u32 condition) {
  if (isFlag(condition, nullptr, nullptr)) {
    return;
  }

  u32 flagType = s_bdatCond->getConditionFlagFlagType(condition);
  u32 flagId = s_bdatCond->getConditionFlagFlagID(condition);
  u32 flagMin = s_bdatCond->getConditionFlagFlagMin(condition);
  switch (flagType) {
  case 1:
    GfGameFlag::setLocal(1, flagId, flagMin);
    break;
  case 2:
    GfGameFlag::setLocal(2, flagId, flagMin);
    break;
  case 4:
    GfGameFlag::setLocal(4, flagId, flagMin);
    break;
  case 8:
    GfGameFlag::setLocal(8, flagId, flagMin);
    break;
  case 16:
    GfGameFlag::setLocal(16, flagId, flagMin);
    break;
  case 32:
    GfGameFlag::setLocal(32, flagId, flagMin);
    break;
  }
}

bool GfGameCond::isGameCondParam(u32 condition, u32 index, u32 &conditionType, u32 &conditionParam) {
  conditionType = 0;
  conditionParam = 0;
  if (condition == 0) {
    return false;
  }

  conditionType = s_bdatCond->getConditionListConditionType(condition, index);
  if (conditionType == 0) {
    return false;
  }

  conditionParam = s_bdatCond->getConditionListCondition(condition, index);
  return conditionParam != 0;
}

// Inferred role: the other form of a character (Homura and Hikari, and so on); original name unknown.
static u32 unknown004(u32 chara) {
  switch (chara) {
  case BLADE_UNKNOWN_1050:
    return BLADE_UNKNOWN_1022;
  case BLADE_HIKARI:
    return BLADE_HOMURA;
  case BLADE_HOMURA:
    return BLADE_HIKARI;
  case BLADE_UNKNOWN_1011:
    return 2;
  case 2:
    return BLADE_UNKNOWN_1011;
  default:
    return chara == BLADE_UNKNOWN_1022 ? BLADE_UNKNOWN_1050 : chara;
  }
}

// Inferred role: whether the character leads a mercenary team; original name unknown.
static bool unknown005(u32 chara) {
  u32 team = GfDataMercenaries::getTeamID(chara);
  if (team != 0 && GfDataMercenaries::getTeamLeader(team) == chara) {
    return true;
  }
  return false;
}

// Inferred role: whether the driver or the blade is marked unused; original name unknown.
static bool unknown006(u32 chara) {
  if (chara < BLADE_ID_UNKNOWN_1001) {
    if (GfDataDriver::isActivateUnuse(chara)) {
      return true;
    }
  } else if (GfDataBlade::isActivateUnuse(chara)) {
    return true;
  }
  return false;
}

// Inferred role: whether the blade counts for its creator; original name unknown.
static bool unknown007(u32 chara) {
  if (!GfDataBlade::isBladeID(chara)) {
    return false;
  }
  u32 creator = GfDataBlade::getCreator(chara);
  if (creator == 0) {
    return false;
  }
  return !(GfDataDriver::isActivateUnuse(creator) && !(chara - BLADE_UNKNOWN_1043 < 7));
}

// Inferred role: whether an attached regular or rare blade is unused; original name unknown.
static bool unknown008(u32 chara) { return (GfDataBlade::isRegularBlade(chara) || GfDataBlade::isRareBlade(chara)) && GfDataBlade::isAttachedParty(chara) && GfDataBlade::isActivateUnuse(chara); }

// Inferred role: whether the blade is still free to join; original name unknown.
static bool unknown009(u32 chara) {
  return GfDataBlade::isBladeID(chara) && !GfDataBlade::isActivateUnuse(chara) && !GfDataBlade::isActivateParty(chara) && !GfDataBlade::isActivateMercenaryTeam(chara);
}

// Inferred role: either form of the character is an active member; original name unknown.
static bool unknown010(u32 chara, u32 other) { return GfDataParty::isActivateMember(chara) || GfDataParty::isActivateMember(other); }

// Inferred role: either form of the character is the leader; original name unknown.
static bool unknown011(u32 chara, u32 other) { return GfDataParty::isLeader(chara) || GfDataParty::isLeader(other); }

bool GfGameCond::isParty(u32 condition, mm::mtl::FixedArray<bool, 3> *results) {
  if (results != nullptr) {
    results->assign(false);
  }

  u32 category = s_bdatCond->getConditionPTCategory(condition);
  bool isFailed = false;
  for (u32 i = 0; i < 3; i++) {
    u32 chara = s_bdatCond->getConditionPTPCID(condition, i);
    u32 other = unknown004(chara);
    if (chara == 0) {
      break;
    }
    switch (category) {
    case 0:
      if (!unknown010(chara, other)) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 1:
      if (GfDataParty::isPartyMember(chara)) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 2:
      if (!unknown011(chara, other)) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 3:
      if (!(GfDataParty::isPartyBattleMember(chara) || GfDataParty::isPartyBattleMember(other))) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 4:
      if (!(unknown005(chara) || unknown005(other))) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 5:
      if (unknown006(chara) && unknown006(other)) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 6:
      if (!(unknown007(chara) || unknown007(other))) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 7:
      if (!(unknown008(chara) || unknown008(other))) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    case 8:
      // The game evaluates the condition of chara once more and drops the result (0x7100312830 to 0x7100312888).
      unknown009(chara);
      if (!(unknown009(chara) || unknown009(other))) {
        isFailed = true;
      } else if (results != nullptr) {
        (*results)[i] = true;
      }
      break;
    default:
      isFailed = true;
      break;
    }
  }
  return !isFailed;
}

bool GfGameCond::isLevel(u32 condition) {
  u32 driver = s_bdatCond->getConditionLevelPCID(condition);
  u32 level = s_bdatCond->getConditionLevelLevel(condition);
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (!dataParamAcc.isValid()) {
    return false;
  }

  return dataParamAcc.getLevel(false) >= level;
}

void GfGameCond::applyLevel(u32 condition) {
  if (!isLevel(condition)) {
    GfDataDriver::setLevel(s_bdatCond->getConditionLevelPCID(condition), s_bdatCond->getConditionLevelLevel(condition));
  }
}

void GfGameCond::applyParty(u32 condition) {
  mm::mtl::FixedList<u32, PARTY_CONDITION_UNKNOWN_3> activateDrivers;
  mm::mtl::FixedList<u32, PARTY_CONDITION_UNKNOWN_3> activateBlades;
  mm::mtl::FixedList<u32, PARTY_CONDITION_UNKNOWN_3> removeDrivers;
  mm::mtl::FixedList<u32, PARTY_CONDITION_UNKNOWN_3> removeBlades;

  u32 category = s_bdatCond->getConditionPTCategory(condition);
  u32 index = 0;
  u32 leader = 0;
  for (; index < PARTY_CONDITION_UNKNOWN_3; index++) {
    u32 character = s_bdatCond->getConditionPTPCID(condition, index);
    if (character == 0) {
      break;
    }

    switch (category) {
    case PARTY_CONDITION_UNKNOWN_2:
      leader = character;
    case PARTY_CONDITION_UNKNOWN_0:
      if (character < BLADE_ID_UNKNOWN_1001) {
        activateDrivers.push_back(character);
      } else {
        activateBlades.push_back(character);
      }
      break;
    case PARTY_CONDITION_UNKNOWN_1:
      if (character < BLADE_ID_UNKNOWN_1001) {
        removeDrivers.push_back(character);
      } else {
        removeBlades.push_back(character);
      }
      break;
    case PARTY_CONDITION_UNKNOWN_5:
      if (GfDataBlade::isBladeID(character)) {
        activateBlades.push_back(character);
      }
      break;
    }
  }

  for (u32 driver : removeDrivers) {
    SCOM_PARTY_ADD::removeDriver(driver, false);
  }
  for (u32 blade : removeBlades) {
    SCOM_PARTY_ADD::removeDriver(blade, false);
  }
  for (const u32 &blade : activateBlades) {
    if (GfDataBlade::getSetDriver(blade) != 0) {
      continue;
    }

    u32 driver = GfDataBlade::getCreator(blade);
    if (driver == 0 || GfDataDriver::isActivateUnuse(driver)) {
      driver = DRIVER_UNKNOWN_1;
    }
    GfReqCommand::reqPartyBlade(blade, driver);
  }

  if (leader != 0) {
    SCOM_PARTY_LEADER::create(leader < BLADE_ID_UNKNOWN_1001 ? OBJECT_TYPE_PC : OBJECT_TYPE_BLADE, leader);
  }
}

bool GfGameCond::isItem(u32 condition) {
  u32 item = s_bdatCond->getConditionItemItemID(condition);
  u32 category = s_bdatCond->getConditionItemItemCategory(condition);
  u32 number = s_bdatCond->getConditionItemNumber(condition);
  u32 count;
  if (item != 0) {
    count = GfItemUtil::getItemBoxCount(item);
  } else {
    count = GfItemUtil::getCountByItemCategory(category);
  }

  if (number == 0) {
    return count == 0;
  }
  return number <= count;
}

void GfGameCond::applyItem(u32 condition) {
  u32 item = s_bdatCond->getConditionItemItemID(condition);
  u32 category = s_bdatCond->getConditionItemItemCategory(condition);
  u32 number = s_bdatCond->getConditionItemNumber(condition);
  if (item != 0) {
    u32 count = GfItemUtil::getItemBoxCount(item);
    if (number > count) {
      GfItemUtil::addItemBox(item, number - count);
    }
    return;
  }

  GfBdatItem *bdatItem = GfBdatItem::get();
  u32 count = GfItemUtil::getCountByItemCategory(category);
  if (number <= count) {
    return;
  }

  u32 rest = number - count;
  ItemType::Type type = GfDataItem::getTypeByItemCategory(category);
  u32 start;
  u32 end;
  if (!GfDataItem::getItemBdatCount(start, end, type)) {
    return;
  }

  for (u32 id = start; id < end; id++) {
    u32 itemCategory;
    if (type == ItemType::ITEM_TYPE_UNKNOWN_7) {
      itemCategory = bdatItem->getCollectionListCategory(id);
    } else {
      itemCategory = bdatItem->getFavoriteCategory(id);
    }
    if (itemCategory != category) {
      continue;
    }

    u32 boxCount = GfItemUtil::getItemBoxCount(id);
    u32 space = GfItemUtil::getEnableStock(id) - boxCount;
    if (rest < space) {
      GfItemUtil::addItemBox(id, rest);
      return;
    }

    GfItemUtil::addItemBox(id, space);
    rest -= space;
    if (rest == 0) {
      return;
    }
  }
}

bool GfGameCond::isIdea(u32 condition, u32 blade, mm::mtl::FixedArray<bool, IDEA_UNKNOWN_5> *results) {
  if (results != nullptr) {
    for (u32 i = 0; i < IDEA_UNKNOWN_5; i++) {
      (*results)[i] = false;
    }
  }

  u32 chara = s_bdatCond->getConditionIdeaPCID(condition);
  if (chara == 0) {
    chara = blade;
  }
  if (chara == 0) {
    return false;
  }

  bool isFailed = false;
  if (chara < BLADE_ID_UNKNOWN_1001) {
    bool isValid = false;
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, chara, static_cast<GimmickType>(0));
    if (dataParamAcc.isValid()) {
      DataIdeaAcc dataIdeaAcc(dataParamAcc);
      for (u32 idea = 0; idea < IDEA_UNKNOWN_4; idea++) {
        int level = dataIdeaAcc.getLevel(idea);
        if (level < static_cast<int>(s_bdatCond->getConditionIdeaIdeaLevel(condition, idea))) {
          isFailed = true;
        } else if (results != nullptr) {
          (*results)[idea] = true;
        }
      }
      isValid = true;
    }
    if (!isValid) {
      return false;
    }
  }

  if (!isFailed && chara >= BLADE_ID_UNKNOWN_1001) {
    u32 compatibility = s_bdatCond->getConditionIdeaCompatibility(condition);
    if (compatibility != 0) {
      isFailed |= compatibility > GfGameUtil::getTrustRank(chara);
    }
  }

  if (!isFailed && chara >= BLADE_ID_UNKNOWN_1001) {
    u32 trustPoint = s_bdatCond->getConditionIdeaTrustPoint(condition);
    if (trustPoint != 0) {
      isFailed = trustPoint > GfDataBlade::getTrustPoint(blade);
      if (results != nullptr) {
        (*results)[IDEA_UNKNOWN_4] = true;
      }
    }
  }

  return !isFailed;
}

bool GfGameCond::isAchievement(u32 condition, u32 blade) {
  QuestListAcc *questListAcc = QuestListAcc::get();
  u32 achievementSet = s_bdatCond->getConditionAchievementAchievementSetID(condition);
  if (achievementSet == 0) {
    return false;
  }

  mm::mtl::FixedVector<u16, 422> blades;
  if (blade == 0) {
    GfAchievManager *achievManager = GfAchievManager::get();
    if (achievManager != nullptr && !achievManager->getBladeByAchievementSet(blades, achievementSet)) {
      return true;
    }
  } else {
    blades.push_back(blade);
  }

  u32 value = s_bdatCond->getConditionAchievementValue(condition);
  if (value == 0) {
    return false;
  }

  u32 index = value - 1;
  u32 achievement = questListAcc->getFLD_AchievementSetAchievementID(achievementSet, index);
  if (achievement == 0) {
    return false;
  }

  u32 task = questListAcc->getFLD_AchievementListTask(achievement);
  if (task == 0) {
    return false;
  }

  for (u16 *candidate = blades.begin(), *end = blades.end(); candidate != end; candidate++) {
    for (u32 line = 0; line < ACHIEVEMENT_UNKNOWN_10; line++) {
      SDataBladeAchievement *achievInfo = GfDataBlade::getAchievInfo(*candidate, line);
      if (achievInfo->unknown00 == achievementSet && achievInfo->m_achievQuest[index].m_questID.unknown00 == task && (achievInfo->m_achievQuest[index].unknown0c & 1) != 0) {
        return true;
      }
    }
  }

  return false;
}

static bool isBladeFieldSkillLevel(u32 blade, u32 fieldSkill, u32 level) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  for (u32 index = 0; index < FIELD_UNKNOWN_3; index++) {
    if (dataParamAcc.getFieldSkill(index, false) == fieldSkill) {
      return dataParamAcc.getFieldSkillLevel(index, false) >= level;
    }
  }
  return false;
}

bool GfGameCond::isFieldSkillLevel(u32 condition, u32 blade) {
  mm::mtl::FixedVector<u16, 422> blades;
  if (blade != 0) {
    blades.push_back(blade);
  } else {
    GfDataBlade::getListForFieldSkill(blades);
  }

  u32 fieldSkill = s_bdatCond->getConditionFieldSkiiLevelFieldSkillID(condition);
  if (fieldSkill == 0) {
    return false;
  }

  u32 level = s_bdatCond->getConditionFieldSkiiLevelLevel(condition);
  if (level == 0) {
    return false;
  }

  if (blades.size() != 0) {
    u16 *candidate = blades.begin();
    u16 *end = blades.end();
    do {
      if (isBladeFieldSkillLevel(*candidate, fieldSkill, level)) {
        return true;
      }
    } while (++candidate != end);
  }

  return false;
}

void GfGameCond::applyIdea(u32 condition, u32 blade) {
  u32 driver = s_bdatCond->getConditionIdeaPCID(condition);
  if (driver == 0) {
    return;
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, driver, static_cast<GimmickType>(0));
  if (!dataParamAcc.isValid()) {
    return;
  }

  DataIdeaAcc dataIdeaAcc(dataParamAcc);
  for (u32 idea = 0; idea < IDEA_UNKNOWN_4; idea++) {
    u32 level = s_bdatCond->getConditionIdeaIdeaLevel(condition, idea);
    if (dataIdeaAcc.getLevel(idea) < static_cast<int>(level)) {
      dataIdeaAcc.setLevel(idea, level);
    }
  }

  if (blade == 0) {
    return;
  }

  u32 compatibility = s_bdatCond->getConditionIdeaCompatibility(condition);
  if (compatibility != 0) {
    u32 trustRank = GfGameUtil::getTrustRank(blade);
    if (compatibility == RANK_UNKNOWN_6) {
      if (static_cast<int>(trustRank) < RANK_UNKNOWN_6) {
        GfDataBlade::setTrustRank(blade, static_cast<GfIdea>(RANK_UNKNOWN_6));
      }
    } else if (trustRank < compatibility) {
      GfDataBlade::setTrustRank(blade, static_cast<GfIdea>(compatibility));
    }
  }

  u32 trustPoint = s_bdatCond->getConditionIdeaTrustPoint(condition);
  if (trustPoint != 0 && trustPoint > GfDataBlade::getTrustPoint(blade)) {
    GfGameUtil::addTrustPoint(blade, trustPoint - GfDataBlade::getTrustPoint(blade));
  }
}

void GfGameCond::applyAchievement(u32 condition, u32 blade) {
  if (blade == 0) {
    return;
  }

  QuestListAcc *questListAcc = QuestListAcc::get();
  u32 achievementSet = s_bdatCond->getConditionAchievementAchievementSetID(condition);
  if (achievementSet == 0) {
    return;
  }

  u32 value = s_bdatCond->getConditionAchievementValue(condition);
  if (value == 0) {
    return;
  }

  u32 achievement = questListAcc->getFLD_AchievementSetAchievementID(achievementSet, value - 1);
  if (achievement == 0) {
    return;
  }

  u32 task = questListAcc->getFLD_AchievementListTask(achievement);
  for (u32 line = 0; line < ACHIEVEMENT_UNKNOWN_10; line++) {
    SDataBladeAchievement *achievInfo = GfDataBlade::getAchievInfo(blade, line);
    if (achievInfo->unknown00 != achievementSet) {
      continue;
    }

    for (u32 level = 0; level < ACHIEVEMENT_UNKNOWN_5; level++) {
      AchievQuest &achievQuest = achievInfo->m_achievQuest[level];
      if (achievQuest.m_questID.unknown00 == task && (achievQuest.unknown0c & 1) == 0) {
        achievQuest.setCountComplete();
        achievQuest.setTaskComplete(false, true);
        achievQuest.setTaskComplete(true, true);
        achievQuest.unknown0c |= 1;
        GfDataBlade::setAchievReleaseLevel(blade, line, level + 1);
        GfQuestInfo::setState(achievQuest.m_questID, QSTATE_UNKNOWN_2);
        return;
      }
    }
  }
}

void GfGameCond::applyFieldSkillLevel(u32 condition, u32 blade) {
  if (blade == 0) {
    return;
  }

  u32 fieldSkill = s_bdatCond->getConditionFieldSkiiLevelFieldSkillID(condition);
  if (fieldSkill == 0) {
    return;
  }

  u32 level = s_bdatCond->getConditionFieldSkiiLevelLevel(condition);
  if (level == 0) {
    return;
  }

  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  u32 index = 0;
  for (; index < FIELD_UNKNOWN_3; index++) {
    if (dataParamAcc.getFieldSkill(index, false) == fieldSkill) {
      break;
    }
  }
  if (index == FIELD_UNKNOWN_3) {
    return;
  }

  if (dataParamAcc.getFieldSkillLevel(index, false) < level) {
    GfGameUtil::setAchievementReleaseLevel(blade, ACHIEVEMENT_UNKNOWN_6 + index, level);
  }
}

namespace {

// Inferred role: arguments of the condition list evaluation shared by the isGameCond functions; original type name unknown.
struct unknown001 {
  explicit unknown001(u32 condition) : unknown00(condition), unknown02(0), unknown04(0xffff), unknown06(0), unknown08(false) {}

  u16 unknown00;  // Inferred role: condition; original member name unknown.
  u16 unknown02;  // Inferred role: blade; original member name unknown.
  u16 unknown04;  // Inferred role: index of the only condition checked, 0xffff for all; original member name unknown.
  u16 unknown06;  // Inferred role: map; original member name unknown.
  bool unknown08; // Inferred role: skip the environment condition; original member name unknown.
};

static_assert(offsetof(unknown001, unknown02) == 0x02, "");
static_assert(offsetof(unknown001, unknown04) == 0x04, "");
static_assert(offsetof(unknown001, unknown06) == 0x06, "");
static_assert(offsetof(unknown001, unknown08) == 0x08, "");
static_assert(sizeof(unknown001) == 0x0a, "");

// Inferred role: tells whether a condition that is not met fails the list; original name unknown.
bool unknown003(u32 premise, const unknown001 *param) { return premise == 0 || static_cast<s16>(param->unknown04) != -1; }

// 0x7100313ce0, called by the five isGameCond functions. Each case repeats the not met test of unknown003 (10 copies in the game); a test written once after the switch gives 179
// instructions against the game's 187. An empty condition ends the list through `break` (a `return` of the same value gives the right instructions with the two result registers swapped).
// Inferred role: evaluates the condition list of a condition; original name unknown.
bool unknown002(const unknown001 *param) {
  if (param->unknown00 == 0) {
    return false;
  }
  if (s_bdatCond->getConditionListCondition(param->unknown00, 0) == 0) {
    return true;
  }
  u32 premise = s_bdatCond->getConditionListPremise(param->unknown00);
  for (u32 i = 0; i < CONDITION_UNKNOWN_8; i++) {
    if (param->unknown04 != 0xffff && i != param->unknown04) {
      continue;
    }
    u32 type = s_bdatCond->getConditionListConditionType(param->unknown00, i);
    u32 condition = s_bdatCond->getConditionListCondition(param->unknown00, i);
    if (condition == 0) {
      if (premise == 0 && type != CONDITION_TYPE_UNKNOWN_11) {
        break;
      }
      return false;
    }
    switch (type) {
    case CONDITION_TYPE_UNKNOWN_0:
      continue;
    case CONDITION_TYPE_UNKNOWN_1:
      if (!GfGameCond::isScenario(condition)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_2:
      if (!GfGameCond::isQuest(condition)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_3:
      if (!(param->unknown08 || GfGameCond::isGameEnv(condition, param->unknown06))) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_4:
      if (!GfGameCond::isFlag(condition, nullptr, nullptr)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_5:
      if (!GfGameCond::isItem(condition)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_6:
      if (!GfGameCond::isParty(condition, nullptr)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_7:
      if (!GfGameCond::isIdea(condition, param->unknown02, nullptr)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_8:
      if (!GfGameCond::isLevel(condition)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_9:
      if (!GfGameCond::isAchievement(condition, param->unknown02)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    case CONDITION_TYPE_UNKNOWN_10:
      if (!GfGameCond::isFieldSkillLevel(condition, param->unknown02)) {
        if (unknown003(premise, param)) {
          return false;
        }
        continue;
      }
      break;
    }
    if (premise == 0) {
      continue;
    }
    return true;
  }
  return true;
}

} // namespace

bool GfGameCond::isGameCondWithoutEnv(u32 condition) {
  unknown001 param(condition);
  param.unknown08 = true;
  return unknown002(&param);
}

bool GfGameCond::isGameCond(u32 condition) {
  unknown001 param(condition);
  return unknown002(&param);
}

bool GfGameCond::isGameCondWithMap(u32 condition, u32 map) {
  unknown001 param(condition);
  param.unknown06 = map;
  return unknown002(&param);
}

bool GfGameCond::isGameCondWithBlade(u32 condition, u32 blade) {
  unknown001 param(condition);
  param.unknown02 = blade;
  return unknown002(&param);
}

bool GfGameCond::isGameCondWithIndex(u32 condition, u32 index, u32 blade) {
  unknown001 param(condition);
  param.unknown02 = blade;
  param.unknown04 = index;
  return unknown002(&param);
}

void GfGameCond::applyCond(u32 condition, u32 blade) {
  if (condition == 0) {
    return;
  }

  for (u32 index = 0; index < CONDITION_UNKNOWN_8; index++) {
    u32 conditionType = s_bdatCond->getConditionListConditionType(condition, index);
    u32 conditionParam = s_bdatCond->getConditionListCondition(condition, index);
    if (conditionParam == 0) {
      return;
    }

    switch (conditionType) {
    case CONDITION_TYPE_UNKNOWN_1:
      applyScenario(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_2:
      applyQuest(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_3:
      applyGameEnv(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_4:
      applyFlag(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_5:
      applyItem(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_6:
      applyParty(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_7:
      applyIdea(conditionParam, blade);
      break;
    case CONDITION_TYPE_UNKNOWN_8:
      applyLevel(conditionParam);
      break;
    case CONDITION_TYPE_UNKNOWN_9:
      applyAchievement(conditionParam, blade);
      break;
    case CONDITION_TYPE_UNKNOWN_10:
      applyFieldSkillLevel(conditionParam, blade);
      break;
    }
  }
}

} // namespace gf
