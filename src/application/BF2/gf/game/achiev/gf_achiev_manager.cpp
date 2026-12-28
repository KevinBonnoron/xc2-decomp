#include "gf/game/achiev/gf_achiev_manager.h"

#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_achievement.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_quest.h"
#include "gf/game/quest/gf_achiev_quest.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/quest/gf_quest_manager.h"
#include "gf/game/quest/gf_quest_task.h"
#include "gf/game/quest/gf_quest_task_param.h"
#include "gf/gf_allocator.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"

namespace gf {

constexpr u32 unknown001 = 4;  // Inferred role: mission flag value; original name unknown.
constexpr s32 unknown002 = 60; // Inferred role: maximum increments flushed per update; original name unknown.

GfAchievManager::GfAchievManager(const GfSetupParam &) {}

GfAchievManager::~GfAchievManager() {}

void GfAchievManager::build(const GfSetupParam &param) {
  // __LINE__ must be 77 as in the original file: its value changes the instruction order.
#line 77
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfAchievManager(param);
}

void GfAchievManager::destroy() { delete get(); }

void GfAchievManager::update(const fw::UpdateInfo &) {
  for (s32 count = unknown002; !unknown08.empty() && count > 0; count--) {
    flushEventIncAchiev(unknown08.front());
    unknown08.pop_front();
  }
}

// Inferred role: adds a stats increase to the unfinished quest of each achievement line of a blade; original name unknown (0x71002fc228).
static void unknown005(u32 stats, int count, u32 blade) {
  for (int line = 9; line >= 0; line--) {
    for (int level = 0; level < 5; level++) {
      SDataBladeAchievement *achievInfo = GfDataBlade::getAchievInfo(blade, line);
      if (achievInfo->unknown00 == 0 || achievInfo->m_achievQuest[level].m_questID.empty()) {
        continue;
      }
      AchievQuest &achievQuest = achievInfo->m_achievQuest[level];
      if (!GfQuestInfo::isQuestFin(achievQuest.m_questID)) {
        if (GfQuestInfo::isQuestOrder(achievQuest.m_questID) && achievQuest.unknown0e == stats) {
          u32 addCount;
          u32 totalCount;
          GfAchievStats::getAchievementAddCount(addCount, totalCount, stats, count, achievQuest.getCount(), achievQuest.getTargetCount());
          if (addCount == 0 && totalCount != 0) {
            if (achievQuest.getCount() < totalCount) {
              achievQuest.setCount(totalCount);
            }
          } else {
            achievQuest.incleseCount(addCount);
            GfQuestManager::eventAchievementCount(achievQuest.m_questID);
          }
        }
        break;
      }
      if (!(achievQuest.unknown0c & 1)) {
        break;
      }
    }
  }
}

// Inferred role: counts a stats increase for one achievement task; original name unknown.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Forms tried without it in GfAchievManager::incAchiev (0x71002fbff4, 141 instructions): the body in the task loop (144, the QuestID argument is merged with its previous upper half), only the
// QuestTaskParam or the setCompleteFlag call in a helper (141 with 8 and 6 differing blocks, the two counts below the list on the stack).
static void incTaskAchieve(unknown106 &task, u32 stats, int count) {
  QuestListAcc *questListAcc = QuestListAcc::get();
  u32 taskId = questListAcc->getTaskTaskID(task.unknown02, task.unknown04);
  if (taskId != 0 && questListAcc->getAchievementStatsID(taskId) == stats) {
    u32 goal = questListAcc->getAchievementCount(taskId);
    u32 current = task.unknown08;
    if (current < goal) {
      u32 addCount;
      u32 totalCount;
      GfAchievStats::getAchievementAddCount(addCount, totalCount, stats, count, current, questListAcc->getAchievementCount(taskId));
      if (addCount != 0) {
        task.unknown08 += addCount;
        if (task.unknown08 >= goal) {
          GfQuestTask::setCompleteFlag(QuestTaskParam(QuestID(task.unknown00, 0), task.unknown04, TASK_STATE_UNKNOWN_1), true);
        }
      }
    }
  }
}

void GfAchievManager::incAchiev(u32 stats, int count) {
  mm::mtl::FixedVector<u16, 422> blades;
  GfDataBlade::getListParty(blades, true, false);
  for (u16 *it = blades.begin(); it != blades.end();) {
    u32 driver = GfDataBlade::getSetDriver(*it);
    if (driver != 0 && GfDataDriver::isActivateUnuse(driver)) {
      it = blades.erase(it);
    } else {
      ++it;
    }
  }
  for (const u16 *it = blades.begin(); it != blades.end(); ++it) {
    unknown005(stats, count, *it);
  }
  for (unknown106 *it = GfDataQuest::getTaskAchieve().begin(); it != GfDataQuest::getTaskAchieve().end(); ++it) {
    incTaskAchieve(*it, stats, count);
  }
}

void GfAchievManager::incAchievWithBlade(u32 stats, int count, const mm::mtl::FixedVector<u16, 422> &blades) {
  for (const u16 *it = blades.begin(); it != blades.end(); ++it) {
    unknown005(stats, count, *it);
  }
}

void GfAchievManager::flushEventIncAchiev(const IncQuest &incQuest) {
  AchievQuest *achievQuest = GfDataQuest::getAchievQuest(incQuest.m_questID);
  if (achievQuest == nullptr || achievQuest->unknown16 == 0 || achievQuest->unknown14 == 0) {
    return;
  }
  ACHIEVEMENT_TYPE type;
  u32 index;
  mm::mtl::FixStr<128> name;
  GfDataAchievement::getAchievementType(type, index, achievQuest->unknown12);
  switch (type) {
  case ACHIEVEMENT_TYPE_UNKNOWN_0:
    name.format("アーツアチーブメント[%d]", index + 1);
    break;
  case ACHIEVEMENT_TYPE_UNKNOWN_1:
    name.format("ブレイドスキルアチーブメント[%d]", index + 1);
    break;
  case ACHIEVEMENT_TYPE_UNKNOWN_2:
    name.format("フィールドスキルアチーブメント[%d]", index + 1);
    break;
  case ACHIEVEMENT_TYPE_UNKNOWN_3:
    name.format("キーアチーブメント");
    break;
  }
}

void GfAchievManager::incleaseAchievCount(QuestID quest, u32 count, u32 add) {
  if (add == 0) {
    return;
  }
  IncQuest incQuest;
  incQuest.m_questID = quest;
  incQuest.unknown04 = count;
  incQuest.unknown08 = add;
  if (unknown08.full()) {
    flushEventIncAchiev(incQuest);
  } else {
    unknown08.push(incQuest);
  }
}

void GfAchievManager::gevItemAdd(u32 item, int count) { GfAchievStats::checkItem(item, count); }

void GfAchievManager::gevBladeActivate(u32 blade, ActivateType activateType, ActivateType oldActivateType) {
  if (oldActivateType != ACTIVATE_TYPE_UNKNOWN_0 && activateType != oldActivateType) {
    GfAchievStats::checkBladeActivate(blade);
  }
}

void GfAchievManager::gevMercenariesMissionFlag(u32 mission, u32 flag, u32 value) {
  if (flag == unknown001) {
    GfQuestManager::eventCheckTaskAll();
  }
}

// Inferred helper: tells whether a blade has the achievement set among the achievements of its ten lines; original name unknown (0x71002fc754).
static bool unknown003(u32 blade, u32 achievementSet) {
  if (GfDataBlade::isDummyBlade(blade)) {
    return false;
  }
  for (u32 line = 0; line < 10; line++) {
    if (GfDataBlade::getAchievInfo(blade, line)->unknown00 == achievementSet) {
      return true;
    }
  }
  return false;
}

// Inferred role: the eight blades after the first rare blades that the achievement sets list; original name unknown (0x7100f69e84).
static const u16 unknown004[8] = {BLADE_UNKNOWN_1043, BLADE_UNKNOWN_1044, BLADE_UNKNOWN_1045, BLADE_UNKNOWN_1046, BLADE_UNKNOWN_1047, BLADE_UNKNOWN_1048, BLADE_UNKNOWN_1049, BLADE_UNKNOWN_1050};

bool GfAchievManager::getBladeByAchievementSet(mm::mtl::FixedVector<u16, 422> &blades, u32 achievementSet) const {
  if (achievementSet == 0) {
    return false;
  }
  for (u32 blade = BLADE_HOMURA; blade < BLADE_UNKNOWN_1042; blade++) {
    if (unknown003(blade, achievementSet)) {
      blades.push_back(blade);
    }
  }
  for (u16 blade : unknown004) {
    if (unknown003(blade, achievementSet)) {
      blades.push_back(blade);
    }
  }
  for (u32 blade = GfDataBlade::getStartCommonBlade(); blade < GfDataBlade::getEndCommonBlade(); blade++) {
    if (!GfDataBlade::isActivateUnuse(blade) && unknown003(blade, achievementSet)) {
      blades.push_back(blade);
    }
  }
  return !blades.empty();
}

void GfAchievManager::initialize(const GfSetupParam &) {}

void GfAchievManager::finalize() {}

} // namespace gf
