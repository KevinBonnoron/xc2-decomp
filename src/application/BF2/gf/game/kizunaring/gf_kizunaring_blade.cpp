#include <stddef.h>

#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_data_achievement.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_blade_arts.h"
#include "gf/data/gf_data_blade_skill.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_field_skill.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_quest.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/achiev/gf_achiev_manager.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/kizunaring/gf_kizunaring_manager.h"
#include "gf/game/kizunaring/gf_kizunaring_util.h"
#include "gf/game/quest/gf_achiev_quest.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task.h"
#include "gf/game/quest/gf_quest_task_param.h"
#include "gf/game/quest/gf_quest_util.h"
#include "gf/request/gf_req_scom.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace gf {
void GfKizunaringBlade::orderAchievement(u32 blade, u32 line, u32 level) {
  if (blade == 0) {
    return;
  }

  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  if (achievement->unknown00 == 0) {
    return;
  }

  u32 keyReleaseLevel = GfDataBlade::getKeyReleaseLevel(blade);
  if (line != ACHIEVEMENT_UNKNOWN_9 && level > keyReleaseLevel) {
    return;
  }

  const AchievQuest &achievQuest = achievement->m_achievQuest[level - 1];
  if (achievQuest.m_questID.empty()) {
    return;
  }

  if (line == ACHIEVEMENT_UNKNOWN_9) {
    if (!GfQuestInfo::isQuestFin(achievQuest.m_questID) && !GfQuestInfo::isQuestOrder(achievQuest.m_questID)) {
      GfQuestManager::openOrder(achievQuest.m_questID, false);
    }
  } else if (GfQuestInfo::isQuestNotOrder(achievQuest.m_questID)) {
    GfQuestManager::openOrder(achievQuest.m_questID, false);
  }
}

void GfKizunaringBlade::orderAchievement(u32 blade) {
  auto orderNext = [](const SDataBladeAchievement &achievement) {
    for (u32 level = 2; level <= ACHIEVEMENT_UNKNOWN_5; level++) {
      const QuestID &quest = achievement.m_achievQuest[level - 1].m_questID;
      if (!quest.empty() && !GfQuestInfo::isQuestFin(quest)) {
        if (!GfQuestInfo::isQuestOrder(quest)) {
          GfQuestManager::openOrder(quest, false);
        }
        break;
      }
    }
  };

  auto orderLine = [&](u32 line) {
    if (blade == 0) {
      return;
    }

    SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
    if (achievement->unknown00 == 0) {
      return;
    }

    u32 keyReleaseLevel = GfDataBlade::getKeyReleaseLevel(blade);
    if (line == ACHIEVEMENT_UNKNOWN_9) {
      orderNext(*achievement);
      return;
    }

    const AchievQuest *achievQuest;
    for (size_t level = 1; level <= ACHIEVEMENT_UNKNOWN_5; level++) {
      achievQuest = &achievement->m_achievQuest[level - 1];
      if (level == 1) {
        if (achievQuest->m_questID.unknown00 != 0) {
          if (GfQuestInfo::isQuestNotOrder(achievQuest->m_questID)) {
            GfDataBlade::setSkillLevel(blade, line, 0);
            GfQuestManager::openOrder(achievQuest->m_questID, false);
          }
          continue;
        }
        if (achievQuest->unknown18 == 0 && (achievQuest->unknown0c & 1) == 0) {
          GfDataBlade::setSkillLevel(blade, line, 0);
        }
        level++;
        achievQuest = &achievement->m_achievQuest[level - 1];
      }

      const QuestID &quest = achievQuest->m_questID;
      if (level <= keyReleaseLevel && !quest.empty()) {
        bool isNotOrder = GfQuestInfo::isQuestNotOrder(quest);
        if (isNotOrder) {
          GfQuestManager::openOrder(quest, false);
        }
      }
    }
  };

  for (u32 line = 0; line < ACHIEVEMENT_UNKNOWN_10; line++) {
    orderLine(line);
  }
}

void GfKizunaringBlade::releaseAchievement(u32 blade, u32 line, u32 level) {
  if (blade == 0) {
    return;
  }

  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  achievement->m_achievQuest[level - 1].unknown0c |= 1;
  if (GfDataBlade::getAchievReleaseLevel(blade, line) < level) {
    GfGameUtil::setAchievementReleaseLevel(blade, line, level);
    if (line == ACHIEVEMENT_UNKNOWN_9 && GfDataBlade::getTrustRank(blade) < static_cast<int>(level)) {
      GfGameUtil::addTrustRankForKizunaRing(blade);
    }

    if (GfDataBlade::isCompleteAchievement(blade)) {
      if (GfDataBlade::getTrustRank(blade) < RANK_UNKNOWN_6) {
        GfGameUtil::addTrustRankForKizunaRing(blade);
      }
      GfQuestReward reward;
      if (GfKizunaringUtil::getCompleteKizunaringReward(reward, blade)) {
        GfQuestUtil::execReward(reward);
      }
    }

    for (u32 next = level + 1; next <= ACHIEVEMENT_UNKNOWN_5; next++) {
      AchievQuest &achievQuest = achievement->m_achievQuest[next - 1];
      if (GfQuestInfo::isQuestOrder(achievQuest.m_questID)) {
        s32 count = GfAchievStats::getAchievementTotalCount(achievQuest);
        if (count > 0) {
          achievQuest.setCount(count);
        } else {
          GfQuestTask::setupOrderTask(achievQuest.m_questID);
        }
        break;
      }
    }

    if (level < ACHIEVEMENT_UNKNOWN_5) {
      const AchievQuest &achievQuest = GfDataBlade::getAchievInfo(blade, line)->m_achievQuest[level];
      if (achievQuest.isCountComplete()) {
        GfQuestTask::updateQuestTask(GfDataQuest::getListNextQuestA(achievQuest.m_questID));
      }
    }
  }

  GfAchievStats::checkBladeActivate(achievement->m_achievQuest[level - 1].unknown16);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Resets the five quests of one achievement line. Written in the line loop of removeAchievement (0x7100363ab0, 30 instructions) the five calls are 37 instructions with 18 differing
// lines (49 instructions with the five calls written out one by one): the by-value QuestID arguments go through the i64 coerce temporary, which lives across the iterations and carries its
// upper half (and x21, #0xffffffff00000000; orr x0, x8, x21) where the game has a plain ldr w0. As an inlined callee the temporary gets lifetime markers and the carried half disappears.
static void resetAchievementQuests(SDataBladeAchievement *achievement) {
  for (u32 level = 0; level < ACHIEVEMENT_UNKNOWN_5; level++) {
    GfQuestManager::resetQuest(achievement->m_achievQuest[level].m_questID);
  }
}

void GfKizunaringBlade::removeAchievement(u32 blade) {
  if (blade == 0) {
    return;
  }

  for (u32 line = 0; line < ACHIEVEMENT_UNKNOWN_10; line++) {
    SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
    if (achievement->unknown00 != 0) {
      resetAchievementQuests(achievement);
    }
  }
}

// Inferred role: release state of an achievement level, indexed by order (bit 0), finished (bit 1), key flag (bit 2) and empty quest (bit 3); original name unknown (rodata 0x7100f6ad34).
static const u32 unknown001[16] = {1, 2, 3, 0, 4, 4, 4, 4, 0, 0, 0, 0, 4, 0, 0, 0};

u32 GfKizunaringBlade::getReleaseAchievement(u32 blade, u32 line, u32 level) {
  u32 release = 1;
  if (blade != 0) {
    SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
    release = 0;
    if (achievement->unknown00 != 0) {
      const AchievQuest &achievQuest = achievement->m_achievQuest[level - 1];
      u64 index = GfQuestInfo::isQuestOrder(achievQuest.m_questID);
      index |= GfQuestInfo::isQuestFin(achievQuest.m_questID) ? 2 : 0;
      // The local places the flag load and its mask before the empty call (0x7100363b88: ldrh, and x23, x8, #1); the flag in the index expression gives no mask (46 instructions).
      u32 flag = (achievQuest.unknown0c & 1) != 0;
      index |= achievQuest.m_questID.empty() ? 8 : 0;
      index |= flag << 2;
      release = unknown001[index];
    }
  }

  if (level == 1 && line == ACHIEVEMENT_UNKNOWN_9) {
    release = 5;
  }
  return release;
}

u32 GfKizunaringBlade::getAchievementCategory(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListCategory(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementIcon(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListIcon(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementVoiceCategory(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListVoiceCategory(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementAfterVoice(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListAfterVoice(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementDifficulty(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListDifficulty(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementQuest(u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        return QuestListAcc::get()->getFLD_AchievementListTask(achievement);
      }
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementSetCategory(u32 blade, u32 line) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      return QuestListAcc::get()->getFLD_AchievementSetCategory(achievementSet);
    }
  }

  return 0;
}

u32 GfKizunaringBlade::getAchievementSetAbilityLevel(u32 blade, u32 line) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      return QuestListAcc::get()->getFLD_AchievementSetAbilityLevel(achievementSet);
    }
  }

  return 0;
}

bool GfKizunaringBlade::isEnableAchievementCount(u32 blade) {
  if (blade == 0 || GfDataBlade::isActivateUnuse(blade)) {
    return false;
  }

  if (GfDataBlade::isUnselect(blade)) {
    return false;
  }

  u32 driver = GfDataBlade::getSetDriver(blade);
  if (driver != 0 && GfDataDriver::isActivateUnuse(driver)) {
    return false;
  }

  return true;
}

u16 GfKizunaringBlade::getAchievementResultEnhance(u32 blade, u32 line, u32 level) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  ACHIEVEMENT_TYPE type;
  u32 index;
  GfDataAchievement::getAchievementType(type, index, line);
  u16 enhance = 0;
  if (type == ACHIEVEMENT_TYPE_UNKNOWN_0) {
    enhance = GfDataBladeArts::getEnhance(dataParamAcc.getBladeArts(index, false), level);
  } else if (type == ACHIEVEMENT_TYPE_UNKNOWN_1) {
    enhance = GfDataBladeSkill::getEnhance(dataParamAcc.getBladeSkill(index, false), level);
  }

  return enhance;
}

bool GfKizunaringBlade::isNetabareOK(u32 blade, u32 line, u32 level) {
  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  AchievQuest *achievQuest = &achievement->m_achievQuest[level - 1];
  if (!achievQuest->m_questID.empty()) {
    QuestID nextQuest = GfDataQuest::getListNextQuestA(achievQuest->m_questID);
    QuestListAcc *questListAcc = QuestListAcc::get();
    QuestTaskParam taskParam(nextQuest, 0, TASK_STATE_UNKNOWN_0);
    u32 condition = questListAcc->getTaskTaskCondition1(taskParam.unknown08);
    if (condition != 0) {
      return GfGameCond::isGameCond(condition);
    }
  }

  return true;
}

bool GfKizunaringBlade::isCompleteLevel(u32 blade, u32 line, u32 level) {
  if (blade == 0 || GfDataBlade::isActivateUnuse(blade)) {
    return false;
  }

  if (GfDataBlade::isUnselect(blade)) {
    return false;
  }

  u32 driver = GfDataBlade::getSetDriver(blade);
  if (driver != 0 && GfDataDriver::isActivateUnuse(driver)) {
    return false;
  }

  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  if (achievement->unknown00 == 0 || !isNetabareOK(blade, line, level)) {
    return false;
  }

  for (u32 index = 1; index < level; index++) {
    const AchievQuest &achievQuest = achievement->m_achievQuest[index - 1];
    if (!achievQuest.m_questID.empty() && (achievQuest.unknown0c & 1) == 0 && (GfQuestInfo::isQuestOrder(achievQuest.m_questID) || GfQuestInfo::isQuestNotOrder(achievQuest.m_questID))) {
      return false;
    }
  }

  return true;
}

bool GfKizunaringBlade::isCompleteLevel(const AchievQuest &achievQuest) { return isCompleteLevel(achievQuest.unknown16, achievQuest.unknown12, achievQuest.unknown14); }

bool GfKizunaringBlade::getAchievementTitleMsg(u8 *&bdat, u32 &textId, u32 blade, u32 line, u32 level) {
  if (blade != 0) {
    u32 achievementSet = GfDataBlade::getAchievInfo(blade, line)->unknown00;
    if (achievementSet != 0) {
      u32 achievement = QuestListAcc::get()->getFLD_AchievementSetAchievementID(achievementSet, level - 1);
      if (achievement != 0) {
        textId = QuestListAcc::get()->getFLD_AchievementListTitle(achievement);
        bdat = GfDataBdat::getFP(BDAT_FLD_ACHIEVEMENTTXT);
        return true;
      }
    }
  }

  return false;
}

bool GfKizunaringBlade::getAchievementResultMsg(u8 *&bdat, u32 &textId, u32 blade, u32 line, u32 level) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, blade, static_cast<GimmickType>(0));
  ACHIEVEMENT_TYPE type;
  u32 index;
  GfDataAchievement::getAchievementType(type, index, line);
  bool hasMsg = false;
  if (type == ACHIEVEMENT_TYPE_UNKNOWN_0) {
    hasMsg = GfDataBladeArts::getEnhanceCaption(bdat, textId, dataParamAcc.getBladeArts(index, false), level);
  } else if (type == ACHIEVEMENT_TYPE_UNKNOWN_1) {
    hasMsg = GfDataBladeSkill::getEnhanceCaption(bdat, textId, dataParamAcc.getBladeSkill(index, false), level);
  } else if (type == ACHIEVEMENT_TYPE_UNKNOWN_2) {
    hasMsg = GfDataFieldSkill::getCaption(bdat, textId, dataParamAcc.getFieldSkill(index, false));
  }

  return hasMsg;
}

int GfKizunaringBlade::getSkillLevel(u32 blade, u32 line, u32 level) {
  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  int skillLevel = 0;
  for (u32 index = 1; index <= level; index++) {
    const AchievQuest &achievQuest = achievement->m_achievQuest[index - 1];
    if (!achievQuest.m_questID.empty() || (achievQuest.unknown14 == 1 && (achievQuest.unknown0c & 1) != 0)) {
      skillLevel++;
    }
  }

  return skillLevel;
}

void GfKizunaringBlade::qevCompleteQuest(const QuestCompleteParam &param) {
  if (param.m_questID.unknown02 != 0) {
    AchievQuest *achievQuest = GfDataQuest::getAchievQuest(param.m_questID);
    if (achievQuest != nullptr) {
      SCOM_POPUP::createAchievement(achievQuest->unknown16, achievQuest->unknown12, achievQuest->unknown14);
    }
  }
}

void GfKizunaringBlade::completeAllAchievementForDebug(u32) {}

void GfKizunaringBlade::completeAchievementForDebug(QuestID) {}

// Inferred role: orders the quests of one achievement line of a blade (0x7100364750); original name unknown.
static void unknown002(u32 blade, u32 line) {
  if (blade == 0) {
    return;
  }

  SDataBladeAchievement *achievement = GfDataBlade::getAchievInfo(blade, line);
  if (achievement->unknown00 == 0) {
    return;
  }

  for (u32 level = 1; level <= ACHIEVEMENT_UNKNOWN_5; level++) {
    AchievQuest &achievQuest = achievement->m_achievQuest[level - 1];
    if (achievQuest.m_questID.empty()) {
      continue;
    }
    if (!GfQuestInfo::isQuestOrder(achievQuest.m_questID)) {
      if (!GfQuestInfo::isQuestFin(achievQuest.m_questID)) {
        if (line == ACHIEVEMENT_UNKNOWN_9) {
          if (level == 2) {
            achievQuest.unknown0c = 0;
            GfQuestManager::openOrder(achievQuest.m_questID, false);
          }
        } else if (level <= GfDataBlade::getKeyReleaseLevel(blade) && GfQuestInfo::isQuestNotOrder(achievQuest.m_questID)) {
          achievQuest.unknown0c = 0;
          GfQuestManager::openOrder(achievQuest.m_questID, false);
          if (level == 1) {
            GfDataBlade::setSkillLineLevel(blade, line, 0);
          }
        }
      }
    } else {
      const QuestID next = GfDataQuest::getListNextQuestA(achievQuest.m_questID);
      GfQuestManager::entryOrderAchievQuest(next);
      GfQuestManager::entryOrderAchievQuest(achievQuest.m_questID);
    }
  }
}

void GfKizunaringBlade::refreshOrderQuestList() {
  mm::mtl::FixedVector<u16, 422> blades;
  GfDataBlade::getListForAchievement(blades);
  for (u16 blade : blades) {
    unknown002(blade, ACHIEVEMENT_UNKNOWN_9);
    unknown002(blade, 8);
    unknown002(blade, 7);
    unknown002(blade, 6);
    unknown002(blade, 5);
    unknown002(blade, 4);
    unknown002(blade, 3);
    unknown002(blade, 2);
    unknown002(blade, 1);
    unknown002(blade, 0);
  }
}

} // namespace gf
