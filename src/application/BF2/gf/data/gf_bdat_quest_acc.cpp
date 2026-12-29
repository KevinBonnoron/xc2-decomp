#include <string.h>

#include "bdat.h"
#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_quest.h"
#include "gf/data/gf_data_util.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_task_param.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace gf {

constexpr u32 COLLECT_FLAG_UNKNOWN_350 = 350; // Inferred role: collect flag use offset; original name unknown.

namespace _gfbqa {

enum {
  BattleRefer,
  BattleEnemyID,
  BattleEnemyGroupID,
  BattleEnemySpeciesID,
  BattleCount,
  BattleCountFlag,
  BattleDeadAll,
  BattleTimeCount,
  BattleTimeCountFlag,
  BattleReduceEnemyHP,
  BattleReducePCHP,
  RequestItemSetItemID1,
  RequestItemSetItemID2,
  RequestItemSetItemID3,
  RequestItemSetItemID4,
  RequestItemSetItemID5,
  RequestItemSetCount1,
  RequestItemSetCount2,
  RequestItemSetCount3,
  RequestItemSetCount4,
  RequestItemSetCount5,
  RequestItemSetMapID,
  RequestItemSetNpcID,
  CollectItemID,
  CollectCategory,
  CollectCount,
  CollectDeduct,
  CollectTresureID,
  CollectEnemyID,
  CollectMapID,
  CollectNpcID,
  UseItemID,
  UseCategory,
  UseItemNumber,
  UsePartyInPC,
  UsebladeID,
  ReachCategory,
  ReachMapID,
  ReachPlaceID,
  TalkMapID,
  TalkNpcID,
  TalkDummyGroup,
  DummyGroupNpcID1,
  DummyGroupNpcID2,
  DummyGroupNpcID3,
  DummyGroupNpcID4,
  DummyGroupNpcID5,
  DummyGroupNpcID6,
  DummyGroupNpcID7,
  DummyGroupNpcID8,
  GimmickMapID,
  GimmickDoorGimmickID,
  GimmickElevatorGimmickID,
  GimmickJumpGimmickID,
  GimmickMapGimmickID,
  GimmickMapGmkIconOff,
  GimmickWarpGimmickID,
  GimmickSalvagePointID,
  GimmickTboxPopID,
  GimmickEndCheck,
  FieldSkillCountFieldSkillID,
  FieldSkillCountCount,
  RequestBladeRequestCategory,
  RequestBladeRequestAtr,
  RequestBladeRequestPerformance,
  RequestBladeRequestRace,
  RequestBladeRequestGender,
  RequestBladeRequestArts,
  RequestBladeRequestArtsLevel,
  RequestBladeRequestFSkill,
  RequestBladeRequestFSLevel,
  RequestBladeRequestNumber,
  ConditionConditionID,
  ConditionMapID,
  ConditionNpcID,
  AchievementStatsID,
  AchievementCount,
  AchievementDebugName,
  HintsMainChar1,
  HintsMainChar2,
  HintsMainChar3,
  HintsMainChar4,
  HintsFSkillID1,
  HintsFSkillID2,
  HintsFSkillID3,
  HintsClientNpc,
  HintsZoneID,
  EventEventID,
  RewardGold,
  RewardEXP,
  RewardSp,
  RewardCoin,
  RewardDevelopZone,
  RewardDevelopPoint,
  RewardTrustPoint,
  RewardMercenariesPoint,
  RewardIdeaCategory,
  RewardIdeaValue,
  RewardItemID1,
  RewardItemNumber1,
  RewardItemID2,
  RewardItemNumber2,
  RewardItemID3,
  RewardItemNumber3,
  RewardItemID4,
  RewardItemNumber4,
  FLD_AchievementSetCategory,
  FLD_AchievementSetAbilityLevel,
  FLD_AchievementSetAchievementID1,
  FLD_AchievementSetAchievementID2,
  FLD_AchievementSetAchievementID3,
  FLD_AchievementSetAchievementID4,
  FLD_AchievementSetAchievementID5,
  FLD_AchievementListTitle,
  FLD_AchievementListCategory,
  FLD_AchievementListIcon,
  FLD_AchievementListTask,
  FLD_AchievementListVoiceCategory,
  FLD_AchievementListAfterVoice,
  FLD_AchievementListDifficulty,
  FLD_AchievementListIdeaCategory,
  FLD_AchievementListIdeaValue,
  FLD_MercenariesConfigValue,
  FLD_MercenariesMissionQuestID,
  FLD_MercenariesMissionCategory,
  FLD_MercenariesMissionRequestPerformance,
  FLD_MercenariesMissionRepeatable,
  FLD_MercenariesMissionAutoStart,
  FLD_FieldSkillListName,
  FLD_FieldSkillListCaption,
  FLD_FieldSkillListType,
  FLD_FieldSkillListRandomID,
  FLD_FieldSkillListMinLevel,
  FLD_FieldSkillListMaxLevel,
  FLD_FieldSkillListCategory,
  FLD_FieldSkillListRarity,
  FLD_FieldSkillListIcon,
  FLD_FieldSkillListVoiceCategory,
  FLD_FieldSkillListAttirbute,
  FLD_FieldSkillSettingName,
  FLD_FieldSkillSettingFieldSkillID1,
  FLD_FieldSkillSettingFieldSkillLevel1,
  FLD_FieldSkillSettingFieldSkillID2,
  FLD_FieldSkillSettingFieldSkillLevel2,
  FLD_FieldSkillSettingSuccessVoiceCategory,
  FLD_FieldSkillSettingMissVoiceCategory,
  FLD_FieldSkillRandomLevel1Chance,
  FLD_FieldSkillRandomLevel2Chance,
  FLD_FieldSkillRandomLevel3Chance,
  FLD_DevelopmentLevelValue,
  ListQuestTitle,
  ListQuestCategory,
  ListVisible,
  ListTalker,
  ListSummary,
  ListResultA,
  ListResultB,
  ListSortNo,
  ListRewardDisp,
  ListRewardSetA,
  ListRewardSetB,
  ListPRTQuestID,
  ListFlagPRT,
  ListFlagCLD,
  ListPurposeID,
  ListCountCancel,
  ListNextQuestA,
  ListCallEventA,
  ListNextQuestB,
  ListCallEventB,
  ListHintsID,
  ListClearVoice,
  ListAutoStart,
  ListItemLost,
  ListCancelCondition,
  ListQuestIcon,
  ListLinkedQuestID,
  TaskPreCondition,
  TaskTaskType1,
  TaskTaskType2,
  TaskTaskType3,
  TaskTaskType4,
  TaskTaskID1,
  TaskTaskID2,
  TaskTaskID3,
  TaskTaskID4,
  TaskBranch1,
  TaskBranch2,
  TaskBranch3,
  TaskBranch4,
  TaskTaskLog1,
  TaskTaskLog2,
  TaskTaskLog3,
  TaskTaskLog4,
  TaskTaskUI1,
  TaskTaskUI2,
  TaskTaskUI3,
  TaskTaskUI4,
  TaskTaskCondition1,
  TaskTaskCondition2,
  TaskTaskCondition3,
  TaskTaskCondition4,
  MEMBER_COUNT,
};

static u8 *s_members[MEMBER_COUNT];

void initBattleRefer(const CBdatWrapper &wrapper) { s_members[BattleRefer] = Bdat::getMember(wrapper.unknown00, "Refer"); }

u32 getBattleRefer(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleRefer] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleRefer], id, 1).valueU8;
}

void initBattleEnemyID(const CBdatWrapper &wrapper) { s_members[BattleEnemyID] = Bdat::getMember(wrapper.unknown00, "EnemyID"); }

u32 getBattleEnemyID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleEnemyID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleEnemyID], id, 2).valueU16;
}

void initBattleEnemyGroupID(const CBdatWrapper &wrapper) { s_members[BattleEnemyGroupID] = Bdat::getMember(wrapper.unknown00, "EnemyGroupID"); }

u32 getBattleEnemyGroupID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleEnemyGroupID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleEnemyGroupID], id, 2).valueU16;
}

void initBattleEnemySpeciesID(const CBdatWrapper &wrapper) { s_members[BattleEnemySpeciesID] = Bdat::getMember(wrapper.unknown00, "EnemySpeciesID"); }

u32 getBattleEnemySpeciesID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleEnemySpeciesID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleEnemySpeciesID], id, 2).valueU16;
}

void initBattleCount(const CBdatWrapper &wrapper) { s_members[BattleCount] = Bdat::getMember(wrapper.unknown00, "Count"); }

u32 getBattleCount(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleCount] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleCount], id, 1).valueU8;
}

void initBattleCountFlag(const CBdatWrapper &wrapper) { s_members[BattleCountFlag] = Bdat::getMember(wrapper.unknown00, "CountFlag"); }

u32 getBattleCountFlag(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleCountFlag] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleCountFlag], id, 2).valueU16;
}

void initBattleDeadAll(const CBdatWrapper &wrapper) { s_members[BattleDeadAll] = Bdat::getMember(wrapper.unknown00, "DeadAll"); }

u32 getBattleDeadAll(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleDeadAll] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleDeadAll], id, 1).valueU8;
}

void initBattleTimeCount(const CBdatWrapper &wrapper) { s_members[BattleTimeCount] = Bdat::getMember(wrapper.unknown00, "TimeCount"); }

u32 getBattleTimeCount(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleTimeCount] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleTimeCount], id, 2).valueU16;
}

void initBattleTimeCountFlag(const CBdatWrapper &wrapper) { s_members[BattleTimeCountFlag] = Bdat::getMember(wrapper.unknown00, "TimeCountFlag"); }

u32 getBattleTimeCountFlag(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleTimeCountFlag] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleTimeCountFlag], id, 1).valueU8;
}

void initBattleReduceEnemyHP(const CBdatWrapper &wrapper) { s_members[BattleReduceEnemyHP] = Bdat::getMember(wrapper.unknown00, "ReduceEnemyHP"); }

u32 getBattleReduceEnemyHP(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleReduceEnemyHP] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleReduceEnemyHP], id, 2).valueU16;
}

void initBattleReducePCHP(const CBdatWrapper &wrapper) { s_members[BattleReducePCHP] = Bdat::getMember(wrapper.unknown00, "ReducePCHP"); }

u32 getBattleReducePCHP(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[BattleReducePCHP] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[BattleReducePCHP], id, 2).valueU16;
}

void initRequestItemSetItemID1(const CBdatWrapper &wrapper) { s_members[RequestItemSetItemID1] = Bdat::getMember(wrapper.unknown00, "ItemID1"); }

u32 getRequestItemSetItemID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetItemID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetItemID1], id, 2).valueU16;
}

void initRequestItemSetItemID2(const CBdatWrapper &wrapper) { s_members[RequestItemSetItemID2] = Bdat::getMember(wrapper.unknown00, "ItemID2"); }

u32 getRequestItemSetItemID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetItemID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetItemID2], id, 2).valueU16;
}

void initRequestItemSetItemID3(const CBdatWrapper &wrapper) { s_members[RequestItemSetItemID3] = Bdat::getMember(wrapper.unknown00, "ItemID3"); }

u32 getRequestItemSetItemID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetItemID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetItemID3], id, 2).valueU16;
}

void initRequestItemSetItemID4(const CBdatWrapper &wrapper) { s_members[RequestItemSetItemID4] = Bdat::getMember(wrapper.unknown00, "ItemID4"); }

u32 getRequestItemSetItemID4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetItemID4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetItemID4], id, 2).valueU16;
}

void initRequestItemSetItemID5(const CBdatWrapper &wrapper) { s_members[RequestItemSetItemID5] = Bdat::getMember(wrapper.unknown00, "ItemID5"); }

u32 getRequestItemSetItemID5(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetItemID5] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetItemID5], id, 2).valueU16;
}

void initRequestItemSetCount1(const CBdatWrapper &wrapper) { s_members[RequestItemSetCount1] = Bdat::getMember(wrapper.unknown00, "Count1"); }

u32 getRequestItemSetCount1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetCount1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetCount1], id, 1).valueU8;
}

void initRequestItemSetCount2(const CBdatWrapper &wrapper) { s_members[RequestItemSetCount2] = Bdat::getMember(wrapper.unknown00, "Count2"); }

u32 getRequestItemSetCount2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetCount2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetCount2], id, 1).valueU8;
}

void initRequestItemSetCount3(const CBdatWrapper &wrapper) { s_members[RequestItemSetCount3] = Bdat::getMember(wrapper.unknown00, "Count3"); }

u32 getRequestItemSetCount3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetCount3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetCount3], id, 1).valueU8;
}

void initRequestItemSetCount4(const CBdatWrapper &wrapper) { s_members[RequestItemSetCount4] = Bdat::getMember(wrapper.unknown00, "Count4"); }

u32 getRequestItemSetCount4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetCount4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetCount4], id, 1).valueU8;
}

void initRequestItemSetCount5(const CBdatWrapper &wrapper) { s_members[RequestItemSetCount5] = Bdat::getMember(wrapper.unknown00, "Count5"); }

u32 getRequestItemSetCount5(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetCount5] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetCount5], id, 1).valueU8;
}

void initRequestItemSetMapID(const CBdatWrapper &wrapper) { s_members[RequestItemSetMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getRequestItemSetMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetMapID], id, 2).valueU16;
}

void initRequestItemSetNpcID(const CBdatWrapper &wrapper) { s_members[RequestItemSetNpcID] = Bdat::getMember(wrapper.unknown00, "NpcID"); }

u32 getRequestItemSetNpcID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestItemSetNpcID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestItemSetNpcID], id, 2).valueU16;
}

void initCollectItemID(const CBdatWrapper &wrapper) { s_members[CollectItemID] = Bdat::getMember(wrapper.unknown00, "ItemID"); }

u32 getCollectItemID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectItemID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectItemID], id, 2).valueU16;
}

void initCollectCategory(const CBdatWrapper &wrapper) { s_members[CollectCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getCollectCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectCategory], id, 1).valueU8;
}

void initCollectCount(const CBdatWrapper &wrapper) { s_members[CollectCount] = Bdat::getMember(wrapper.unknown00, "Count"); }

u32 getCollectCount(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectCount] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectCount], id, 1).valueU8;
}

void initCollectDeduct(const CBdatWrapper &wrapper) { s_members[CollectDeduct] = Bdat::getMember(wrapper.unknown00, "Deduct"); }

u32 getCollectDeduct(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectDeduct] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectDeduct], id, 1).valueU8;
}

void initCollectTresureID(const CBdatWrapper &wrapper) { s_members[CollectTresureID] = Bdat::getMember(wrapper.unknown00, "TresureID"); }

u32 getCollectTresureID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectTresureID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectTresureID], id, 2).valueU16;
}

void initCollectEnemyID(const CBdatWrapper &wrapper) { s_members[CollectEnemyID] = Bdat::getMember(wrapper.unknown00, "EnemyID"); }

u32 getCollectEnemyID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectEnemyID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectEnemyID], id, 2).valueU16;
}

void initCollectMapID(const CBdatWrapper &wrapper) { s_members[CollectMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getCollectMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectMapID], id, 2).valueU16;
}

void initCollectNpcID(const CBdatWrapper &wrapper) { s_members[CollectNpcID] = Bdat::getMember(wrapper.unknown00, "NpcID"); }

u32 getCollectNpcID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[CollectNpcID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[CollectNpcID], id, 2).valueU16;
}

void initUseItemID(const CBdatWrapper &wrapper) { s_members[UseItemID] = Bdat::getMember(wrapper.unknown00, "ItemID"); }

u32 getUseItemID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[UseItemID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[UseItemID], id, 2).valueU16;
}

void initUseCategory(const CBdatWrapper &wrapper) { s_members[UseCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getUseCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[UseCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[UseCategory], id, 1).valueU8;
}

void initUseItemNumber(const CBdatWrapper &wrapper) { s_members[UseItemNumber] = Bdat::getMember(wrapper.unknown00, "ItemNumber"); }

u32 getUseItemNumber(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[UseItemNumber] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[UseItemNumber], id, 1).valueU8;
}

void initUsePartyInPC(const CBdatWrapper &wrapper) { s_members[UsePartyInPC] = Bdat::getMember(wrapper.unknown00, "PartyInPC"); }

u32 getUsePartyInPC(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[UsePartyInPC] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[UsePartyInPC], id, 2).valueU16;
}

void initUsebladeID(const CBdatWrapper &wrapper) { s_members[UsebladeID] = Bdat::getMember(wrapper.unknown00, "bladeID"); }

u32 getUsebladeID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[UsebladeID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[UsebladeID], id, 2).valueU16;
}

void initReachCategory(const CBdatWrapper &wrapper) { s_members[ReachCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getReachCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ReachCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ReachCategory], id, 1).valueU8;
}

void initReachMapID(const CBdatWrapper &wrapper) { s_members[ReachMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getReachMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ReachMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ReachMapID], id, 2).valueU16;
}

void initReachPlaceID(const CBdatWrapper &wrapper) { s_members[ReachPlaceID] = Bdat::getMember(wrapper.unknown00, "PlaceID"); }

u32 getReachPlaceID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ReachPlaceID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ReachPlaceID], id, 2).valueU16;
}

void initTalkMapID(const CBdatWrapper &wrapper) { s_members[TalkMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getTalkMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TalkMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TalkMapID], id, 2).valueU16;
}

void initTalkNpcID(const CBdatWrapper &wrapper) { s_members[TalkNpcID] = Bdat::getMember(wrapper.unknown00, "NpcID"); }

u32 getTalkNpcID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TalkNpcID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TalkNpcID], id, 2).valueU16;
}

void initTalkDummyGroup(const CBdatWrapper &wrapper) { s_members[TalkDummyGroup] = Bdat::getMember(wrapper.unknown00, "DummyGroup"); }

u32 getTalkDummyGroup(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TalkDummyGroup] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TalkDummyGroup], id, 2).valueU16;
}

void initDummyGroupNpcID1(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID1] = Bdat::getMember(wrapper.unknown00, "NpcID1"); }

u32 getDummyGroupNpcID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID1], id, 2).valueU16;
}

void initDummyGroupNpcID2(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID2] = Bdat::getMember(wrapper.unknown00, "NpcID2"); }

u32 getDummyGroupNpcID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID2], id, 2).valueU16;
}

void initDummyGroupNpcID3(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID3] = Bdat::getMember(wrapper.unknown00, "NpcID3"); }

u32 getDummyGroupNpcID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID3], id, 2).valueU16;
}

void initDummyGroupNpcID4(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID4] = Bdat::getMember(wrapper.unknown00, "NpcID4"); }

u32 getDummyGroupNpcID4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID4], id, 2).valueU16;
}

void initDummyGroupNpcID5(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID5] = Bdat::getMember(wrapper.unknown00, "NpcID5"); }

u32 getDummyGroupNpcID5(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID5] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID5], id, 2).valueU16;
}

void initDummyGroupNpcID6(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID6] = Bdat::getMember(wrapper.unknown00, "NpcID6"); }

u32 getDummyGroupNpcID6(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID6] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID6], id, 2).valueU16;
}

void initDummyGroupNpcID7(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID7] = Bdat::getMember(wrapper.unknown00, "NpcID7"); }

u32 getDummyGroupNpcID7(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID7] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID7], id, 2).valueU16;
}

void initDummyGroupNpcID8(const CBdatWrapper &wrapper) { s_members[DummyGroupNpcID8] = Bdat::getMember(wrapper.unknown00, "NpcID8"); }

u32 getDummyGroupNpcID8(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[DummyGroupNpcID8] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[DummyGroupNpcID8], id, 2).valueU16;
}

void initGimmickMapID(const CBdatWrapper &wrapper) { s_members[GimmickMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getGimmickMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickMapID], id, 2).valueU16;
}

void initGimmickDoorGimmickID(const CBdatWrapper &wrapper) { s_members[GimmickDoorGimmickID] = Bdat::getMember(wrapper.unknown00, "DoorGimmickID"); }

u32 getGimmickDoorGimmickID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickDoorGimmickID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickDoorGimmickID], id, 2).valueU16;
}

void initGimmickElevatorGimmickID(const CBdatWrapper &wrapper) { s_members[GimmickElevatorGimmickID] = Bdat::getMember(wrapper.unknown00, "ElevatorGimmickID"); }

u32 getGimmickElevatorGimmickID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickElevatorGimmickID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickElevatorGimmickID], id, 2).valueU16;
}

void initGimmickJumpGimmickID(const CBdatWrapper &wrapper) { s_members[GimmickJumpGimmickID] = Bdat::getMember(wrapper.unknown00, "JumpGimmickID"); }

u32 getGimmickJumpGimmickID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickJumpGimmickID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickJumpGimmickID], id, 2).valueU16;
}

void initGimmickMapGimmickID(const CBdatWrapper &wrapper) { s_members[GimmickMapGimmickID] = Bdat::getMember(wrapper.unknown00, "MapGimmickID"); }

u32 getGimmickMapGimmickID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickMapGimmickID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickMapGimmickID], id, 2).valueU16;
}

void initGimmickMapGmkIconOff(const CBdatWrapper &wrapper) { s_members[GimmickMapGmkIconOff] = Bdat::getMember(wrapper.unknown00, "MapGmkIconOff"); }

u32 getGimmickMapGmkIconOff(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickMapGmkIconOff] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickMapGmkIconOff], id, 1).valueU8;
}

void initGimmickWarpGimmickID(const CBdatWrapper &wrapper) { s_members[GimmickWarpGimmickID] = Bdat::getMember(wrapper.unknown00, "WarpGimmickID"); }

u32 getGimmickWarpGimmickID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickWarpGimmickID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickWarpGimmickID], id, 2).valueU16;
}

void initGimmickSalvagePointID(const CBdatWrapper &wrapper) { s_members[GimmickSalvagePointID] = Bdat::getMember(wrapper.unknown00, "SalvagePointID"); }

u32 getGimmickSalvagePointID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickSalvagePointID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickSalvagePointID], id, 2).valueU16;
}

void initGimmickTboxPopID(const CBdatWrapper &wrapper) { s_members[GimmickTboxPopID] = Bdat::getMember(wrapper.unknown00, "TboxPopID"); }

u32 getGimmickTboxPopID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickTboxPopID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickTboxPopID], id, 2).valueU16;
}

void initGimmickEndCheck(const CBdatWrapper &wrapper) { s_members[GimmickEndCheck] = Bdat::getMember(wrapper.unknown00, "EndCheck"); }

u32 getGimmickEndCheck(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[GimmickEndCheck] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[GimmickEndCheck], id, 1).valueU8;
}

void initFieldSkillCountFieldSkillID(const CBdatWrapper &wrapper) { s_members[FieldSkillCountFieldSkillID] = Bdat::getMember(wrapper.unknown00, "FieldSkillID"); }

u32 getFieldSkillCountFieldSkillID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FieldSkillCountFieldSkillID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FieldSkillCountFieldSkillID], id, 1).valueU8;
}

void initFieldSkillCountCount(const CBdatWrapper &wrapper) { s_members[FieldSkillCountCount] = Bdat::getMember(wrapper.unknown00, "Count"); }

u32 getFieldSkillCountCount(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FieldSkillCountCount] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FieldSkillCountCount], id, 2).valueU16;
}

void initRequestBladeRequestCategory(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestCategory] = Bdat::getMember(wrapper.unknown00, "RequestCategory"); }

u32 getRequestBladeRequestCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestCategory], id, 1).valueU8;
}

void initRequestBladeRequestAtr(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestAtr] = Bdat::getMember(wrapper.unknown00, "RequestAtr"); }

u32 getRequestBladeRequestAtr(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestAtr] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestAtr], id, 1).valueU8;
}

void initRequestBladeRequestPerformance(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestPerformance] = Bdat::getMember(wrapper.unknown00, "RequestPerformance"); }

u32 getRequestBladeRequestPerformance(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestPerformance] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestPerformance], id, 2).valueU16;
}

void initRequestBladeRequestRace(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestRace] = Bdat::getMember(wrapper.unknown00, "RequestRace"); }

u32 getRequestBladeRequestRace(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestRace] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestRace], id, 2).valueU16;
}

void initRequestBladeRequestGender(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestGender] = Bdat::getMember(wrapper.unknown00, "RequestGender"); }

u32 getRequestBladeRequestGender(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestGender] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestGender], id, 2).valueU16;
}

void initRequestBladeRequestArts(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestArts] = Bdat::getMember(wrapper.unknown00, "RequestArts"); }

u32 getRequestBladeRequestArts(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestArts] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestArts], id, 2).valueU16;
}

void initRequestBladeRequestArtsLevel(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestArtsLevel] = Bdat::getMember(wrapper.unknown00, "RequestArtsLevel"); }

u32 getRequestBladeRequestArtsLevel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestArtsLevel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestArtsLevel], id, 1).valueU8;
}

void initRequestBladeRequestFSkill(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestFSkill] = Bdat::getMember(wrapper.unknown00, "RequestFSkill"); }

u32 getRequestBladeRequestFSkill(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestFSkill] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestFSkill], id, 2).valueU16;
}

void initRequestBladeRequestFSLevel(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestFSLevel] = Bdat::getMember(wrapper.unknown00, "RequestFSLevel"); }

u32 getRequestBladeRequestFSLevel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestFSLevel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestFSLevel], id, 1).valueU8;
}

void initRequestBladeRequestNumber(const CBdatWrapper &wrapper) { s_members[RequestBladeRequestNumber] = Bdat::getMember(wrapper.unknown00, "RequestNumber"); }

u32 getRequestBladeRequestNumber(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RequestBladeRequestNumber] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RequestBladeRequestNumber], id, 1).valueU8;
}

void initConditionConditionID(const CBdatWrapper &wrapper) { s_members[ConditionConditionID] = Bdat::getMember(wrapper.unknown00, "ConditionID"); }

u32 getConditionConditionID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ConditionConditionID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ConditionConditionID], id, 2).valueU16;
}

void initConditionMapID(const CBdatWrapper &wrapper) { s_members[ConditionMapID] = Bdat::getMember(wrapper.unknown00, "MapID"); }

u32 getConditionMapID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ConditionMapID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ConditionMapID], id, 2).valueU16;
}

void initConditionNpcID(const CBdatWrapper &wrapper) { s_members[ConditionNpcID] = Bdat::getMember(wrapper.unknown00, "NpcID"); }

u32 getConditionNpcID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ConditionNpcID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ConditionNpcID], id, 2).valueU16;
}

void initAchievementStatsID(const CBdatWrapper &wrapper) { s_members[AchievementStatsID] = Bdat::getMember(wrapper.unknown00, "StatsID"); }

u32 getAchievementStatsID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[AchievementStatsID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[AchievementStatsID], id, 2).valueU16;
}

void initAchievementCount(const CBdatWrapper &wrapper) { s_members[AchievementCount] = Bdat::getMember(wrapper.unknown00, "Count"); }

u32 getAchievementCount(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[AchievementCount] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[AchievementCount], id, 3).valueU32;
}

void initAchievementDebugName(const CBdatWrapper &wrapper) { s_members[AchievementDebugName] = Bdat::getMember(wrapper.unknown00, "DebugName"); }

const char *getAchievementDebugName(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[AchievementDebugName] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return nullptr;
  }

  return wrapper.getValCheck(s_members[AchievementDebugName], id, 7).valueString;
}

void initHintsMainChar1(const CBdatWrapper &wrapper) { s_members[HintsMainChar1] = Bdat::getMember(wrapper.unknown00, "MainChar1"); }

u32 getHintsMainChar1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsMainChar1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsMainChar1], id, 2).valueU16;
}

void initHintsMainChar2(const CBdatWrapper &wrapper) { s_members[HintsMainChar2] = Bdat::getMember(wrapper.unknown00, "MainChar2"); }

u32 getHintsMainChar2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsMainChar2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsMainChar2], id, 2).valueU16;
}

void initHintsMainChar3(const CBdatWrapper &wrapper) { s_members[HintsMainChar3] = Bdat::getMember(wrapper.unknown00, "MainChar3"); }

u32 getHintsMainChar3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsMainChar3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsMainChar3], id, 2).valueU16;
}

void initHintsMainChar4(const CBdatWrapper &wrapper) { s_members[HintsMainChar4] = Bdat::getMember(wrapper.unknown00, "MainChar4"); }

u32 getHintsMainChar4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsMainChar4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsMainChar4], id, 2).valueU16;
}

void initHintsFSkillID1(const CBdatWrapper &wrapper) { s_members[HintsFSkillID1] = Bdat::getMember(wrapper.unknown00, "FSkillID1"); }

u32 getHintsFSkillID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsFSkillID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsFSkillID1], id, 2).valueU16;
}

void initHintsFSkillID2(const CBdatWrapper &wrapper) { s_members[HintsFSkillID2] = Bdat::getMember(wrapper.unknown00, "FSkillID2"); }

u32 getHintsFSkillID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsFSkillID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsFSkillID2], id, 2).valueU16;
}

void initHintsFSkillID3(const CBdatWrapper &wrapper) { s_members[HintsFSkillID3] = Bdat::getMember(wrapper.unknown00, "FSkillID3"); }

u32 getHintsFSkillID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsFSkillID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsFSkillID3], id, 2).valueU16;
}

void initHintsClientNpc(const CBdatWrapper &wrapper) { s_members[HintsClientNpc] = Bdat::getMember(wrapper.unknown00, "ClientNpc"); }

u32 getHintsClientNpc(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsClientNpc] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsClientNpc], id, 2).valueU16;
}

void initHintsZoneID(const CBdatWrapper &wrapper) { s_members[HintsZoneID] = Bdat::getMember(wrapper.unknown00, "ZoneID"); }

u32 getHintsZoneID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[HintsZoneID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[HintsZoneID], id, 2).valueU16;
}

void initEventEventID(const CBdatWrapper &wrapper) { s_members[EventEventID] = Bdat::getMember(wrapper.unknown00, "EventID"); }

u32 getEventEventID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[EventEventID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[EventEventID], id, 2).valueU16;
}

void initRewardGold(const CBdatWrapper &wrapper) { s_members[RewardGold] = Bdat::getMember(wrapper.unknown00, "Gold"); }

u32 getRewardGold(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardGold] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardGold], id, 3).valueU32;
}

void initRewardEXP(const CBdatWrapper &wrapper) { s_members[RewardEXP] = Bdat::getMember(wrapper.unknown00, "EXP"); }

u32 getRewardEXP(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardEXP] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardEXP], id, 3).valueU32;
}

void initRewardSp(const CBdatWrapper &wrapper) { s_members[RewardSp] = Bdat::getMember(wrapper.unknown00, "Sp"); }

u32 getRewardSp(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardSp] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardSp], id, 2).valueU16;
}

void initRewardCoin(const CBdatWrapper &wrapper) { s_members[RewardCoin] = Bdat::getMember(wrapper.unknown00, "Coin"); }

u32 getRewardCoin(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardCoin] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardCoin], id, 2).valueU16;
}

void initRewardDevelopZone(const CBdatWrapper &wrapper) { s_members[RewardDevelopZone] = Bdat::getMember(wrapper.unknown00, "DevelopZone"); }

u32 getRewardDevelopZone(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardDevelopZone] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardDevelopZone], id, 1).valueU8;
}

void initRewardDevelopPoint(const CBdatWrapper &wrapper) { s_members[RewardDevelopPoint] = Bdat::getMember(wrapper.unknown00, "DevelopPoint"); }

u32 getRewardDevelopPoint(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardDevelopPoint] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardDevelopPoint], id, 2).valueU16;
}

void initRewardTrustPoint(const CBdatWrapper &wrapper) { s_members[RewardTrustPoint] = Bdat::getMember(wrapper.unknown00, "TrustPoint"); }

u32 getRewardTrustPoint(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardTrustPoint] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardTrustPoint], id, 2).valueU16;
}

void initRewardMercenariesPoint(const CBdatWrapper &wrapper) { s_members[RewardMercenariesPoint] = Bdat::getMember(wrapper.unknown00, "MercenariesPoint"); }

u32 getRewardMercenariesPoint(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardMercenariesPoint] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardMercenariesPoint], id, 2).valueU16;
}

void initRewardIdeaCategory(const CBdatWrapper &wrapper) { s_members[RewardIdeaCategory] = Bdat::getMember(wrapper.unknown00, "IdeaCategory"); }

u32 getRewardIdeaCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardIdeaCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardIdeaCategory], id, 1).valueU8;
}

void initRewardIdeaValue(const CBdatWrapper &wrapper) { s_members[RewardIdeaValue] = Bdat::getMember(wrapper.unknown00, "IdeaValue"); }

u32 getRewardIdeaValue(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardIdeaValue] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardIdeaValue], id, 2).valueU16;
}

void initRewardItemID1(const CBdatWrapper &wrapper) { s_members[RewardItemID1] = Bdat::getMember(wrapper.unknown00, "ItemID1"); }

u32 getRewardItemID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemID1], id, 2).valueU16;
}

void initRewardItemNumber1(const CBdatWrapper &wrapper) { s_members[RewardItemNumber1] = Bdat::getMember(wrapper.unknown00, "ItemNumber1"); }

u32 getRewardItemNumber1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemNumber1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemNumber1], id, 1).valueU8;
}

void initRewardItemID2(const CBdatWrapper &wrapper) { s_members[RewardItemID2] = Bdat::getMember(wrapper.unknown00, "ItemID2"); }

u32 getRewardItemID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemID2], id, 2).valueU16;
}

void initRewardItemNumber2(const CBdatWrapper &wrapper) { s_members[RewardItemNumber2] = Bdat::getMember(wrapper.unknown00, "ItemNumber2"); }

u32 getRewardItemNumber2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemNumber2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemNumber2], id, 1).valueU8;
}

void initRewardItemID3(const CBdatWrapper &wrapper) { s_members[RewardItemID3] = Bdat::getMember(wrapper.unknown00, "ItemID3"); }

u32 getRewardItemID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemID3], id, 2).valueU16;
}

void initRewardItemNumber3(const CBdatWrapper &wrapper) { s_members[RewardItemNumber3] = Bdat::getMember(wrapper.unknown00, "ItemNumber3"); }

u32 getRewardItemNumber3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemNumber3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemNumber3], id, 1).valueU8;
}

void initRewardItemID4(const CBdatWrapper &wrapper) { s_members[RewardItemID4] = Bdat::getMember(wrapper.unknown00, "ItemID4"); }

u32 getRewardItemID4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemID4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemID4], id, 2).valueU16;
}

void initRewardItemNumber4(const CBdatWrapper &wrapper) { s_members[RewardItemNumber4] = Bdat::getMember(wrapper.unknown00, "ItemNumber4"); }

u32 getRewardItemNumber4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[RewardItemNumber4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[RewardItemNumber4], id, 1).valueU8;
}

void initFLD_AchievementSetCategory(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getFLD_AchievementSetCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetCategory], id, 1).valueU8;
}

void initFLD_AchievementSetAbilityLevel(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAbilityLevel] = Bdat::getMember(wrapper.unknown00, "AbilityLevel"); }

u32 getFLD_AchievementSetAbilityLevel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAbilityLevel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAbilityLevel], id, 1).valueU8;
}

void initFLD_AchievementSetAchievementID1(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAchievementID1] = Bdat::getMember(wrapper.unknown00, "AchievementID1"); }

u32 getFLD_AchievementSetAchievementID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAchievementID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAchievementID1], id, 2).valueU16;
}

void initFLD_AchievementSetAchievementID2(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAchievementID2] = Bdat::getMember(wrapper.unknown00, "AchievementID2"); }

u32 getFLD_AchievementSetAchievementID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAchievementID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAchievementID2], id, 2).valueU16;
}

void initFLD_AchievementSetAchievementID3(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAchievementID3] = Bdat::getMember(wrapper.unknown00, "AchievementID3"); }

u32 getFLD_AchievementSetAchievementID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAchievementID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAchievementID3], id, 2).valueU16;
}

void initFLD_AchievementSetAchievementID4(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAchievementID4] = Bdat::getMember(wrapper.unknown00, "AchievementID4"); }

u32 getFLD_AchievementSetAchievementID4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAchievementID4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAchievementID4], id, 2).valueU16;
}

void initFLD_AchievementSetAchievementID5(const CBdatWrapper &wrapper) { s_members[FLD_AchievementSetAchievementID5] = Bdat::getMember(wrapper.unknown00, "AchievementID5"); }

u32 getFLD_AchievementSetAchievementID5(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementSetAchievementID5] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementSetAchievementID5], id, 2).valueU16;
}

void initFLD_AchievementListTitle(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListTitle] = Bdat::getMember(wrapper.unknown00, "Title"); }

u32 getFLD_AchievementListTitle(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListTitle] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListTitle], id, 2).valueU16;
}

void initFLD_AchievementListCategory(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getFLD_AchievementListCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListCategory], id, 1).valueU8;
}

void initFLD_AchievementListIcon(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListIcon] = Bdat::getMember(wrapper.unknown00, "Icon"); }

u32 getFLD_AchievementListIcon(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListIcon] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListIcon], id, 2).valueU16;
}

void initFLD_AchievementListTask(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListTask] = Bdat::getMember(wrapper.unknown00, "Task"); }

u32 getFLD_AchievementListTask(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListTask] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListTask], id, 2).valueU16;
}

void initFLD_AchievementListVoiceCategory(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListVoiceCategory] = Bdat::getMember(wrapper.unknown00, "VoiceCategory"); }

u32 getFLD_AchievementListVoiceCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListVoiceCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListVoiceCategory], id, 2).valueU16;
}

void initFLD_AchievementListAfterVoice(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListAfterVoice] = Bdat::getMember(wrapper.unknown00, "AfterVoice"); }

u32 getFLD_AchievementListAfterVoice(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListAfterVoice] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListAfterVoice], id, 2).valueU16;
}

void initFLD_AchievementListDifficulty(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListDifficulty] = Bdat::getMember(wrapper.unknown00, "Difficulty"); }

u32 getFLD_AchievementListDifficulty(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListDifficulty] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListDifficulty], id, 1).valueU8;
}

void initFLD_AchievementListIdeaCategory(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListIdeaCategory] = Bdat::getMember(wrapper.unknown00, "IdeaCategory"); }

u32 getFLD_AchievementListIdeaCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListIdeaCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListIdeaCategory], id, 1).valueU8;
}

void initFLD_AchievementListIdeaValue(const CBdatWrapper &wrapper) { s_members[FLD_AchievementListIdeaValue] = Bdat::getMember(wrapper.unknown00, "IdeaValue"); }

u32 getFLD_AchievementListIdeaValue(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_AchievementListIdeaValue] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_AchievementListIdeaValue], id, 2).valueU16;
}

void initFLD_MercenariesConfigValue(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesConfigValue] = Bdat::getMember(wrapper.unknown00, "Value"); }

u32 getFLD_MercenariesConfigValue(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesConfigValue] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesConfigValue], id, 3).valueU32;
}

void initFLD_MercenariesMissionQuestID(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesMissionQuestID] = Bdat::getMember(wrapper.unknown00, "QuestID"); }

u32 getFLD_MercenariesMissionQuestID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesMissionQuestID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesMissionQuestID], id, 2).valueU16;
}

void initFLD_MercenariesMissionCategory(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesMissionCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getFLD_MercenariesMissionCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesMissionCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesMissionCategory], id, 1).valueU8;
}

void initFLD_MercenariesMissionRequestPerformance(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesMissionRequestPerformance] = Bdat::getMember(wrapper.unknown00, "RequestPerformance"); }

u32 getFLD_MercenariesMissionRequestPerformance(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesMissionRequestPerformance] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesMissionRequestPerformance], id, 2).valueU16;
}

void initFLD_MercenariesMissionRepeatable(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesMissionRepeatable] = Bdat::getMember(wrapper.unknown00, "Repeatable"); }

u32 getFLD_MercenariesMissionRepeatable(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesMissionRepeatable] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesMissionRepeatable], id, 1).valueU8;
}

void initFLD_MercenariesMissionAutoStart(const CBdatWrapper &wrapper) { s_members[FLD_MercenariesMissionAutoStart] = Bdat::getMember(wrapper.unknown00, "AutoStart"); }

u32 getFLD_MercenariesMissionAutoStart(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_MercenariesMissionAutoStart] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_MercenariesMissionAutoStart], id, 2).valueU16;
}

void initFLD_FieldSkillListName(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListName] = Bdat::getMember(wrapper.unknown00, "Name"); }

u32 getFLD_FieldSkillListName(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListName] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListName], id, 2).valueU16;
}

void initFLD_FieldSkillListCaption(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListCaption] = Bdat::getMember(wrapper.unknown00, "Caption"); }

u32 getFLD_FieldSkillListCaption(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListCaption] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListCaption], id, 2).valueU16;
}

void initFLD_FieldSkillListType(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListType] = Bdat::getMember(wrapper.unknown00, "Type"); }

u32 getFLD_FieldSkillListType(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListType] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListType], id, 1).valueU8;
}

void initFLD_FieldSkillListRandomID(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListRandomID] = Bdat::getMember(wrapper.unknown00, "RandomID"); }

u32 getFLD_FieldSkillListRandomID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListRandomID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListRandomID], id, 2).valueU16;
}

void initFLD_FieldSkillListMinLevel(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListMinLevel] = Bdat::getMember(wrapper.unknown00, "MinLevel"); }

u32 getFLD_FieldSkillListMinLevel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListMinLevel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListMinLevel], id, 1).valueU8;
}

void initFLD_FieldSkillListMaxLevel(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListMaxLevel] = Bdat::getMember(wrapper.unknown00, "MaxLevel"); }

u32 getFLD_FieldSkillListMaxLevel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListMaxLevel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListMaxLevel], id, 1).valueU8;
}

void initFLD_FieldSkillListCategory(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListCategory] = Bdat::getMember(wrapper.unknown00, "Category"); }

u32 getFLD_FieldSkillListCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListCategory], id, 1).valueU8;
}

void initFLD_FieldSkillListRarity(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListRarity] = Bdat::getMember(wrapper.unknown00, "Rarity"); }

u32 getFLD_FieldSkillListRarity(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListRarity] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListRarity], id, 1).valueU8;
}

void initFLD_FieldSkillListIcon(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListIcon] = Bdat::getMember(wrapper.unknown00, "Icon"); }

u32 getFLD_FieldSkillListIcon(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListIcon] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListIcon], id, 2).valueU16;
}

void initFLD_FieldSkillListVoiceCategory(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListVoiceCategory] = Bdat::getMember(wrapper.unknown00, "VoiceCategory"); }

u32 getFLD_FieldSkillListVoiceCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListVoiceCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListVoiceCategory], id, 2).valueU16;
}

void initFLD_FieldSkillListAttirbute(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillListAttirbute] = Bdat::getMember(wrapper.unknown00, "Attirbute"); }

u32 getFLD_FieldSkillListAttirbute(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillListAttirbute] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillListAttirbute], id, 1).valueU8;
}

void initFLD_FieldSkillSettingName(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingName] = Bdat::getMember(wrapper.unknown00, "Name"); }

u32 getFLD_FieldSkillSettingName(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingName] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingName], id, 2).valueU16;
}

void initFLD_FieldSkillSettingFieldSkillID1(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingFieldSkillID1] = Bdat::getMember(wrapper.unknown00, "FieldSkillID1"); }

u32 getFLD_FieldSkillSettingFieldSkillID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingFieldSkillID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingFieldSkillID1], id, 2).valueU16;
}

void initFLD_FieldSkillSettingFieldSkillLevel1(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingFieldSkillLevel1] = Bdat::getMember(wrapper.unknown00, "FieldSkillLevel1"); }

u32 getFLD_FieldSkillSettingFieldSkillLevel1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingFieldSkillLevel1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingFieldSkillLevel1], id, 1).valueU8;
}

void initFLD_FieldSkillSettingFieldSkillID2(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingFieldSkillID2] = Bdat::getMember(wrapper.unknown00, "FieldSkillID2"); }

u32 getFLD_FieldSkillSettingFieldSkillID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingFieldSkillID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingFieldSkillID2], id, 2).valueU16;
}

void initFLD_FieldSkillSettingFieldSkillLevel2(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingFieldSkillLevel2] = Bdat::getMember(wrapper.unknown00, "FieldSkillLevel2"); }

u32 getFLD_FieldSkillSettingFieldSkillLevel2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingFieldSkillLevel2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingFieldSkillLevel2], id, 1).valueU8;
}

void initFLD_FieldSkillSettingSuccessVoiceCategory(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingSuccessVoiceCategory] = Bdat::getMember(wrapper.unknown00, "SuccessVoiceCategory"); }

u32 getFLD_FieldSkillSettingSuccessVoiceCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingSuccessVoiceCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingSuccessVoiceCategory], id, 2).valueU16;
}

void initFLD_FieldSkillSettingMissVoiceCategory(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillSettingMissVoiceCategory] = Bdat::getMember(wrapper.unknown00, "MissVoiceCategory"); }

u32 getFLD_FieldSkillSettingMissVoiceCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillSettingMissVoiceCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillSettingMissVoiceCategory], id, 2).valueU16;
}

void initFLD_FieldSkillRandomLevel1Chance(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillRandomLevel1Chance] = Bdat::getMember(wrapper.unknown00, "Level1Chance"); }

u32 getFLD_FieldSkillRandomLevel1Chance(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillRandomLevel1Chance] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillRandomLevel1Chance], id, 1).valueU8;
}

void initFLD_FieldSkillRandomLevel2Chance(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillRandomLevel2Chance] = Bdat::getMember(wrapper.unknown00, "Level2Chance"); }

u32 getFLD_FieldSkillRandomLevel2Chance(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillRandomLevel2Chance] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillRandomLevel2Chance], id, 1).valueU8;
}

void initFLD_FieldSkillRandomLevel3Chance(const CBdatWrapper &wrapper) { s_members[FLD_FieldSkillRandomLevel3Chance] = Bdat::getMember(wrapper.unknown00, "Level3Chance"); }

u32 getFLD_FieldSkillRandomLevel3Chance(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_FieldSkillRandomLevel3Chance] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_FieldSkillRandomLevel3Chance], id, 1).valueU8;
}

void initFLD_DevelopmentLevelValue(const CBdatWrapper &wrapper) { s_members[FLD_DevelopmentLevelValue] = Bdat::getMember(wrapper.unknown00, "Value"); }

u32 getFLD_DevelopmentLevelValue(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[FLD_DevelopmentLevelValue] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[FLD_DevelopmentLevelValue], id, 3).valueU32;
}

void initListQuestTitle(const CBdatWrapper &wrapper) { s_members[ListQuestTitle] = Bdat::getMember(wrapper.unknown00, "QuestTitle"); }

u32 getListQuestTitle(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListQuestTitle] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListQuestTitle], id, 2).valueU16;
}

void initListQuestCategory(const CBdatWrapper &wrapper) { s_members[ListQuestCategory] = Bdat::getMember(wrapper.unknown00, "QuestCategory"); }

u32 getListQuestCategory(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListQuestCategory] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListQuestCategory], id, 1).valueU8;
}

void initListVisible(const CBdatWrapper &wrapper) { s_members[ListVisible] = Bdat::getMember(wrapper.unknown00, "Visible"); }

u32 getListVisible(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListVisible] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListVisible], id, 1).valueU8;
}

void initListTalker(const CBdatWrapper &wrapper) { s_members[ListTalker] = Bdat::getMember(wrapper.unknown00, "Talker"); }

u32 getListTalker(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListTalker] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListTalker], id, 2).valueU16;
}

void initListSummary(const CBdatWrapper &wrapper) { s_members[ListSummary] = Bdat::getMember(wrapper.unknown00, "Summary"); }

u32 getListSummary(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListSummary] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListSummary], id, 2).valueU16;
}

void initListResultA(const CBdatWrapper &wrapper) { s_members[ListResultA] = Bdat::getMember(wrapper.unknown00, "ResultA"); }

u32 getListResultA(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListResultA] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListResultA], id, 2).valueU16;
}

void initListResultB(const CBdatWrapper &wrapper) { s_members[ListResultB] = Bdat::getMember(wrapper.unknown00, "ResultB"); }

u32 getListResultB(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListResultB] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListResultB], id, 2).valueU16;
}

void initListSortNo(const CBdatWrapper &wrapper) { s_members[ListSortNo] = Bdat::getMember(wrapper.unknown00, "SortNo"); }

u32 getListSortNo(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListSortNo] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListSortNo], id, 2).valueU16;
}

void initListRewardDisp(const CBdatWrapper &wrapper) { s_members[ListRewardDisp] = Bdat::getMember(wrapper.unknown00, "RewardDisp"); }

u32 getListRewardDisp(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListRewardDisp] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListRewardDisp], id, 1).valueU8;
}

void initListRewardSetA(const CBdatWrapper &wrapper) { s_members[ListRewardSetA] = Bdat::getMember(wrapper.unknown00, "RewardSetA"); }

u32 getListRewardSetA(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListRewardSetA] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListRewardSetA], id, 2).valueU16;
}

void initListRewardSetB(const CBdatWrapper &wrapper) { s_members[ListRewardSetB] = Bdat::getMember(wrapper.unknown00, "RewardSetB"); }

u32 getListRewardSetB(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListRewardSetB] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListRewardSetB], id, 2).valueU16;
}

void initListPRTQuestID(const CBdatWrapper &wrapper) { s_members[ListPRTQuestID] = Bdat::getMember(wrapper.unknown00, "PRTQuestID"); }

u32 getListPRTQuestID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListPRTQuestID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListPRTQuestID], id, 2).valueU16;
}

void initListFlagPRT(const CBdatWrapper &wrapper) { s_members[ListFlagPRT] = Bdat::getMember(wrapper.unknown00, "FlagPRT"); }

u32 getListFlagPRT(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListFlagPRT] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListFlagPRT], id, 2).valueU16;
}

void initListFlagCLD(const CBdatWrapper &wrapper) { s_members[ListFlagCLD] = Bdat::getMember(wrapper.unknown00, "FlagCLD"); }

u32 getListFlagCLD(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListFlagCLD] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListFlagCLD], id, 2).valueU16;
}

void initListPurposeID(const CBdatWrapper &wrapper) { s_members[ListPurposeID] = Bdat::getMember(wrapper.unknown00, "PurposeID"); }

u32 getListPurposeID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListPurposeID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListPurposeID], id, 2).valueU16;
}

void initListCountCancel(const CBdatWrapper &wrapper) { s_members[ListCountCancel] = Bdat::getMember(wrapper.unknown00, "CountCancel"); }

u32 getListCountCancel(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListCountCancel] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListCountCancel], id, 1).valueU8;
}

void initListNextQuestA(const CBdatWrapper &wrapper) { s_members[ListNextQuestA] = Bdat::getMember(wrapper.unknown00, "NextQuestA"); }

u32 getListNextQuestA(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListNextQuestA] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListNextQuestA], id, 2).valueU16;
}

void initListCallEventA(const CBdatWrapper &wrapper) { s_members[ListCallEventA] = Bdat::getMember(wrapper.unknown00, "CallEventA"); }

u32 getListCallEventA(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListCallEventA] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListCallEventA], id, 2).valueU16;
}

void initListNextQuestB(const CBdatWrapper &wrapper) { s_members[ListNextQuestB] = Bdat::getMember(wrapper.unknown00, "NextQuestB"); }

u32 getListNextQuestB(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListNextQuestB] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListNextQuestB], id, 2).valueU16;
}

void initListCallEventB(const CBdatWrapper &wrapper) { s_members[ListCallEventB] = Bdat::getMember(wrapper.unknown00, "CallEventB"); }

u32 getListCallEventB(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListCallEventB] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListCallEventB], id, 2).valueU16;
}

void initListHintsID(const CBdatWrapper &wrapper) { s_members[ListHintsID] = Bdat::getMember(wrapper.unknown00, "HintsID"); }

u32 getListHintsID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListHintsID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListHintsID], id, 2).valueU16;
}

void initListClearVoice(const CBdatWrapper &wrapper) { s_members[ListClearVoice] = Bdat::getMember(wrapper.unknown00, "ClearVoice"); }

u32 getListClearVoice(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListClearVoice] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListClearVoice], id, 2).valueU16;
}

void initListAutoStart(const CBdatWrapper &wrapper) { s_members[ListAutoStart] = Bdat::getMember(wrapper.unknown00, "AutoStart"); }

u32 getListAutoStart(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListAutoStart] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListAutoStart], id, 1).valueU8;
}

void initListItemLost(const CBdatWrapper &wrapper) { s_members[ListItemLost] = Bdat::getMember(wrapper.unknown00, "ItemLost"); }

u32 getListItemLost(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListItemLost] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListItemLost], id, 2).valueU16;
}

void initListCancelCondition(const CBdatWrapper &wrapper) { s_members[ListCancelCondition] = Bdat::getMember(wrapper.unknown00, "CancelCondition"); }

u32 getListCancelCondition(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListCancelCondition] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListCancelCondition], id, 2).valueU16;
}

void initListQuestIcon(const CBdatWrapper &wrapper) { s_members[ListQuestIcon] = Bdat::getMember(wrapper.unknown00, "QuestIcon"); }

u32 getListQuestIcon(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListQuestIcon] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListQuestIcon], id, 2).valueU16;
}

void initListLinkedQuestID(const CBdatWrapper &wrapper) { s_members[ListLinkedQuestID] = Bdat::getMember(wrapper.unknown00, "LinkedQuestID"); }

u32 getListLinkedQuestID(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[ListLinkedQuestID] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[ListLinkedQuestID], id, 2).valueU16;
}

void initTaskPreCondition(const CBdatWrapper &wrapper) { s_members[TaskPreCondition] = Bdat::getMember(wrapper.unknown00, "PreCondition"); }

u32 getTaskPreCondition(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskPreCondition] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskPreCondition], id, 1).valueU8;
}

void initTaskTaskType1(const CBdatWrapper &wrapper) { s_members[TaskTaskType1] = Bdat::getMember(wrapper.unknown00, "TaskType1"); }

u32 getTaskTaskType1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskType1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskType1], id, 1).valueU8;
}

void initTaskTaskType2(const CBdatWrapper &wrapper) { s_members[TaskTaskType2] = Bdat::getMember(wrapper.unknown00, "TaskType2"); }

u32 getTaskTaskType2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskType2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskType2], id, 1).valueU8;
}

void initTaskTaskType3(const CBdatWrapper &wrapper) { s_members[TaskTaskType3] = Bdat::getMember(wrapper.unknown00, "TaskType3"); }

u32 getTaskTaskType3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskType3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskType3], id, 1).valueU8;
}

void initTaskTaskType4(const CBdatWrapper &wrapper) { s_members[TaskTaskType4] = Bdat::getMember(wrapper.unknown00, "TaskType4"); }

u32 getTaskTaskType4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskType4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskType4], id, 1).valueU8;
}

void initTaskTaskID1(const CBdatWrapper &wrapper) { s_members[TaskTaskID1] = Bdat::getMember(wrapper.unknown00, "TaskID1"); }

u32 getTaskTaskID1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskID1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskID1], id, 2).valueU16;
}

void initTaskTaskID2(const CBdatWrapper &wrapper) { s_members[TaskTaskID2] = Bdat::getMember(wrapper.unknown00, "TaskID2"); }

u32 getTaskTaskID2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskID2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskID2], id, 2).valueU16;
}

void initTaskTaskID3(const CBdatWrapper &wrapper) { s_members[TaskTaskID3] = Bdat::getMember(wrapper.unknown00, "TaskID3"); }

u32 getTaskTaskID3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskID3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskID3], id, 2).valueU16;
}

void initTaskTaskID4(const CBdatWrapper &wrapper) { s_members[TaskTaskID4] = Bdat::getMember(wrapper.unknown00, "TaskID4"); }

u32 getTaskTaskID4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskID4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskID4], id, 2).valueU16;
}

void initTaskBranch1(const CBdatWrapper &wrapper) { s_members[TaskBranch1] = Bdat::getMember(wrapper.unknown00, "Branch1"); }

u32 getTaskBranch1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskBranch1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskBranch1], id, 1).valueU8;
}

void initTaskBranch2(const CBdatWrapper &wrapper) { s_members[TaskBranch2] = Bdat::getMember(wrapper.unknown00, "Branch2"); }

u32 getTaskBranch2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskBranch2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskBranch2], id, 1).valueU8;
}

void initTaskBranch3(const CBdatWrapper &wrapper) { s_members[TaskBranch3] = Bdat::getMember(wrapper.unknown00, "Branch3"); }

u32 getTaskBranch3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskBranch3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskBranch3], id, 1).valueU8;
}

void initTaskBranch4(const CBdatWrapper &wrapper) { s_members[TaskBranch4] = Bdat::getMember(wrapper.unknown00, "Branch4"); }

u32 getTaskBranch4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskBranch4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskBranch4], id, 1).valueU8;
}

void initTaskTaskLog1(const CBdatWrapper &wrapper) { s_members[TaskTaskLog1] = Bdat::getMember(wrapper.unknown00, "TaskLog1"); }

u32 getTaskTaskLog1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskLog1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskLog1], id, 2).valueU16;
}

void initTaskTaskLog2(const CBdatWrapper &wrapper) { s_members[TaskTaskLog2] = Bdat::getMember(wrapper.unknown00, "TaskLog2"); }

u32 getTaskTaskLog2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskLog2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskLog2], id, 2).valueU16;
}

void initTaskTaskLog3(const CBdatWrapper &wrapper) { s_members[TaskTaskLog3] = Bdat::getMember(wrapper.unknown00, "TaskLog3"); }

u32 getTaskTaskLog3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskLog3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskLog3], id, 2).valueU16;
}

void initTaskTaskLog4(const CBdatWrapper &wrapper) { s_members[TaskTaskLog4] = Bdat::getMember(wrapper.unknown00, "TaskLog4"); }

u32 getTaskTaskLog4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskLog4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskLog4], id, 2).valueU16;
}

void initTaskTaskUI1(const CBdatWrapper &wrapper) { s_members[TaskTaskUI1] = Bdat::getMember(wrapper.unknown00, "TaskUI1"); }

u32 getTaskTaskUI1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskUI1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskUI1], id, 1).valueU8;
}

void initTaskTaskUI2(const CBdatWrapper &wrapper) { s_members[TaskTaskUI2] = Bdat::getMember(wrapper.unknown00, "TaskUI2"); }

u32 getTaskTaskUI2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskUI2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskUI2], id, 1).valueU8;
}

void initTaskTaskUI3(const CBdatWrapper &wrapper) { s_members[TaskTaskUI3] = Bdat::getMember(wrapper.unknown00, "TaskUI3"); }

u32 getTaskTaskUI3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskUI3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskUI3], id, 1).valueU8;
}

void initTaskTaskUI4(const CBdatWrapper &wrapper) { s_members[TaskTaskUI4] = Bdat::getMember(wrapper.unknown00, "TaskUI4"); }

u32 getTaskTaskUI4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskUI4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskUI4], id, 1).valueU8;
}

void initTaskTaskCondition1(const CBdatWrapper &wrapper) { s_members[TaskTaskCondition1] = Bdat::getMember(wrapper.unknown00, "TaskCondition1"); }

u32 getTaskTaskCondition1(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskCondition1] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskCondition1], id, 2).valueU16;
}

void initTaskTaskCondition2(const CBdatWrapper &wrapper) { s_members[TaskTaskCondition2] = Bdat::getMember(wrapper.unknown00, "TaskCondition2"); }

u32 getTaskTaskCondition2(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskCondition2] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskCondition2], id, 2).valueU16;
}

void initTaskTaskCondition3(const CBdatWrapper &wrapper) { s_members[TaskTaskCondition3] = Bdat::getMember(wrapper.unknown00, "TaskCondition3"); }

u32 getTaskTaskCondition3(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskCondition3] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskCondition3], id, 2).valueU16;
}

void initTaskTaskCondition4(const CBdatWrapper &wrapper) { s_members[TaskTaskCondition4] = Bdat::getMember(wrapper.unknown00, "TaskCondition4"); }

u32 getTaskTaskCondition4(const CBdatWrapper &wrapper, u32 id) {
  if (s_members[TaskTaskCondition4] == nullptr || id < Bdat::getIdTop(wrapper.unknown00) || id >= Bdat::getIdTop(wrapper.unknown00) + Bdat::getIdCount(wrapper.unknown00)) {
    return 0;
  }

  return wrapper.getValCheck(s_members[TaskTaskCondition4], id, 2).valueU16;
}

} // namespace _gfbqa

u32 QuestListAcc::getListQuestTitle(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListQuestTitle(*fp, quest.unknown00);
}

CBdatWrapper *QuestListAcc::getFp(QuestID &quest) const {
  if (quest.empty()) {
    return nullptr;
  }

  QIDXINFO info(quest);
  getQuestInfo(info);
  if (info.unknown08 == QTYPE_UNKNOWN_0) {
    return unknown00[QTYPE_UNKNOWN_2 - 1].fp;
  }

  quest.unknown00 = info.m_questID.unknown00;
  return unknown00[info.unknown08 - 1].getFp(info.unknown00);
}

u32 QuestListAcc::getListQuestCategory(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListQuestCategory(*fp, quest.unknown00);
}

u32 QuestListAcc::getListVisible(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListVisible(*fp, quest.unknown00);
}

u32 QuestListAcc::getListTalker(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListTalker(*fp, quest.unknown00);
}

u32 QuestListAcc::getListSummary(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListSummary(*fp, quest.unknown00);
}

u32 QuestListAcc::getListResultA(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListResultA(*fp, quest.unknown00);
}

u32 QuestListAcc::getListResultB(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListResultB(*fp, quest.unknown00);
}

u32 QuestListAcc::getListSortNo(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListSortNo(*fp, quest.unknown00);
}

u32 QuestListAcc::getListRewardDisp(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListRewardDisp(*fp, quest.unknown00);
}

u32 QuestListAcc::getListRewardSetA(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListRewardSetA(*fp, quest.unknown00);
}

u32 QuestListAcc::getListRewardSetB(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListRewardSetB(*fp, quest.unknown00);
}

u32 QuestListAcc::getListPRTQuestID(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListPRTQuestID(*fp, quest.unknown00);
}

u32 QuestListAcc::getListFlagPRT(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListFlagPRT(*fp, quest.unknown00);
}

u32 QuestListAcc::getListFlagCLD(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListFlagCLD(*fp, quest.unknown00);
}

u32 QuestListAcc::getListPurposeID(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListPurposeID(*fp, quest.unknown00);
}

u32 QuestListAcc::getListCountCancel(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListCountCancel(*fp, quest.unknown00);
}

u32 QuestListAcc::getListNextQuestA(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListNextQuestA(*fp, quest.unknown00);
}

u32 QuestListAcc::getListCallEventA(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListCallEventA(*fp, quest.unknown00);
}

u32 QuestListAcc::getListNextQuestB(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListNextQuestB(*fp, quest.unknown00);
}

u32 QuestListAcc::getListCallEventB(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListCallEventB(*fp, quest.unknown00);
}

u32 QuestListAcc::getListHintsID(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListHintsID(*fp, quest.unknown00);
}

u32 QuestListAcc::getListClearVoice(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListClearVoice(*fp, quest.unknown00);
}

u32 QuestListAcc::getListAutoStart(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListAutoStart(*fp, quest.unknown00);
}

u32 QuestListAcc::getListItemLost(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListItemLost(*fp, quest.unknown00);
}

u32 QuestListAcc::getListCancelCondition(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListCancelCondition(*fp, quest.unknown00);
}

u32 QuestListAcc::getListQuestIcon(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListQuestIcon(*fp, quest.unknown00);
}

u32 QuestListAcc::getListLinkedQuestID(QuestID quest) const {
  CBdatWrapper *fp = getFp(quest);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getListLinkedQuestID(*fp, quest.unknown00);
}

u32 QuestListAcc::getTaskPreCondition(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskPreCondition(*fp, purpose);
}

CBdatWrapper *QuestListAcc::getTaskFp(u32 purpose) const {
  QIDXINFO info(purpose);
  getQuestInfo(info);
  if (info.unknown08 == QTYPE_UNKNOWN_0) {
    return unknown27648[QTYPE_UNKNOWN_2 - 1].fp;
  }

  return unknown27648[info.unknown08 - 1].getFp(info.unknown00);
}

u32 QuestListAcc::getTaskTaskType1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskType1(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskType2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskType2(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskType3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskType3(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskType4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskType4(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskID1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskID1(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskID2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskID2(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskID3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskID3(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskID4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskID4(*fp, purpose);
}

u32 QuestListAcc::getTaskBranch1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskBranch1(*fp, purpose);
}

u32 QuestListAcc::getTaskBranch2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskBranch2(*fp, purpose);
}

u32 QuestListAcc::getTaskBranch3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskBranch3(*fp, purpose);
}

u32 QuestListAcc::getTaskBranch4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskBranch4(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskLog1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskLog1(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskLog2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskLog2(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskLog3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskLog3(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskLog4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskLog4(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskUI1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskUI1(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskUI2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskUI2(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskUI3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskUI3(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskUI4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskUI4(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskCondition1(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskCondition1(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskCondition2(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskCondition2(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskCondition3(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskCondition3(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskCondition4(u32 purpose) const {
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return _gfbqa::getTaskTaskCondition4(*fp, purpose);
}

u32 QuestListAcc::getTaskTaskID(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskTaskID1, _gfbqa::getTaskTaskID2, _gfbqa::getTaskTaskID3, _gfbqa::getTaskTaskID4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getTaskTaskUI(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskTaskUI1, _gfbqa::getTaskTaskUI2, _gfbqa::getTaskTaskUI3, _gfbqa::getTaskTaskUI4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getTaskTaskType(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskTaskType1, _gfbqa::getTaskTaskType2, _gfbqa::getTaskTaskType3, _gfbqa::getTaskTaskType4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getTaskTaskBranch(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskBranch1, _gfbqa::getTaskBranch2, _gfbqa::getTaskBranch3, _gfbqa::getTaskBranch4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getTaskTaskLog(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskTaskLog1, _gfbqa::getTaskTaskLog2, _gfbqa::getTaskTaskLog3, _gfbqa::getTaskTaskLog4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getTaskTaskCondition(u32 purpose, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getTaskTaskCondition1, _gfbqa::getTaskTaskCondition2, _gfbqa::getTaskTaskCondition3, _gfbqa::getTaskTaskCondition4};
  CBdatWrapper *fp = getTaskFp(purpose);
  if (fp == nullptr) {
    return 0;
  }

  return getters[index](*fp, purpose);
}

u32 QuestListAcc::getBattleStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown78->unknown00); }

u32 QuestListAcc::getBattleEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown78->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown78->unknown00); }

u32 QuestListAcc::getBattleRefer(u32 id) const { return _gfbqa::getBattleRefer(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleEnemyID(u32 id) const { return _gfbqa::getBattleEnemyID(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleEnemyGroupID(u32 id) const { return _gfbqa::getBattleEnemyGroupID(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleEnemySpeciesID(u32 id) const { return _gfbqa::getBattleEnemySpeciesID(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleCount(u32 id) const { return _gfbqa::getBattleCount(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleCountFlag(u32 id) const { return _gfbqa::getBattleCountFlag(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleDeadAll(u32 id) const { return _gfbqa::getBattleDeadAll(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleTimeCount(u32 id) const { return _gfbqa::getBattleTimeCount(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleTimeCountFlag(u32 id) const { return _gfbqa::getBattleTimeCountFlag(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleReduceEnemyHP(u32 id) const { return _gfbqa::getBattleReduceEnemyHP(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getBattleReducePCHP(u32 id) const { return _gfbqa::getBattleReducePCHP(*GfBdatQuest::get()->unknown78, id); }

u32 QuestListAcc::getRequestItemSetStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown80->unknown00); }

u32 QuestListAcc::getRequestItemSetEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown80->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown80->unknown00); }

u32 QuestListAcc::getRequestItemSetItemID1(u32 id) const { return _gfbqa::getRequestItemSetItemID1(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetItemID2(u32 id) const { return _gfbqa::getRequestItemSetItemID2(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetItemID3(u32 id) const { return _gfbqa::getRequestItemSetItemID3(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetItemID4(u32 id) const { return _gfbqa::getRequestItemSetItemID4(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetItemID5(u32 id) const { return _gfbqa::getRequestItemSetItemID5(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetCount1(u32 id) const { return _gfbqa::getRequestItemSetCount1(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetCount2(u32 id) const { return _gfbqa::getRequestItemSetCount2(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetCount3(u32 id) const { return _gfbqa::getRequestItemSetCount3(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetCount4(u32 id) const { return _gfbqa::getRequestItemSetCount4(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetCount5(u32 id) const { return _gfbqa::getRequestItemSetCount5(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetMapID(u32 id) const { return _gfbqa::getRequestItemSetMapID(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetNpcID(u32 id) const { return _gfbqa::getRequestItemSetNpcID(*GfBdatQuest::get()->unknown80, id); }

u32 QuestListAcc::getRequestItemSetItemID(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {
      _gfbqa::getRequestItemSetItemID1, _gfbqa::getRequestItemSetItemID2, _gfbqa::getRequestItemSetItemID3, _gfbqa::getRequestItemSetItemID4, _gfbqa::getRequestItemSetItemID5};
  CBdatWrapper *fp = GfBdatQuest::get()->unknown80;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getRequestItemSetCount(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {
      _gfbqa::getRequestItemSetCount1, _gfbqa::getRequestItemSetCount2, _gfbqa::getRequestItemSetCount3, _gfbqa::getRequestItemSetCount4, _gfbqa::getRequestItemSetCount5};
  CBdatWrapper *fp = GfBdatQuest::get()->unknown80;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getCollectStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown40->unknown00); }

u32 QuestListAcc::getCollectEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown40->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown40->unknown00); }

u32 QuestListAcc::getCollectItemID(u32 id) const { return _gfbqa::getCollectItemID(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectCategory(u32 id) const { return _gfbqa::getCollectCategory(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectCount(u32 id) const { return _gfbqa::getCollectCount(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectDeduct(u32 id) const { return _gfbqa::getCollectDeduct(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectTresureID(u32 id) const { return _gfbqa::getCollectTresureID(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectEnemyID(u32 id) const { return _gfbqa::getCollectEnemyID(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectMapID(u32 id) const { return _gfbqa::getCollectMapID(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getCollectNpcID(u32 id) const { return _gfbqa::getCollectNpcID(*GfBdatQuest::get()->unknown40, id); }

u32 QuestListAcc::getUseStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown88->unknown00); }

u32 QuestListAcc::getUseEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown88->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown88->unknown00); }

u32 QuestListAcc::getUseItemID(u32 id) const { return _gfbqa::getUseItemID(*GfBdatQuest::get()->unknown88, id); }

u32 QuestListAcc::getUseCategory(u32 id) const { return _gfbqa::getUseCategory(*GfBdatQuest::get()->unknown88, id); }

u32 QuestListAcc::getUseItemNumber(u32 id) const { return _gfbqa::getUseItemNumber(*GfBdatQuest::get()->unknown88, id); }

u32 QuestListAcc::getUsePartyInPC(u32 id) const { return _gfbqa::getUsePartyInPC(*GfBdatQuest::get()->unknown88, id); }

u32 QuestListAcc::getUsebladeID(u32 id) const { return _gfbqa::getUsebladeID(*GfBdatQuest::get()->unknown88, id); }

u32 QuestListAcc::getReachStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown90->unknown00); }

u32 QuestListAcc::getReachEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown90->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown90->unknown00); }

u32 QuestListAcc::getReachCategory(u32 id) const { return _gfbqa::getReachCategory(*GfBdatQuest::get()->unknown90, id); }

u32 QuestListAcc::getReachMapID(u32 id) const { return _gfbqa::getReachMapID(*GfBdatQuest::get()->unknown90, id); }

u32 QuestListAcc::getReachPlaceID(u32 id) const { return _gfbqa::getReachPlaceID(*GfBdatQuest::get()->unknown90, id); }

u32 QuestListAcc::getTalkStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown98->unknown00); }

u32 QuestListAcc::getTalkEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown98->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown98->unknown00); }

u32 QuestListAcc::getTalkMapID(u32 id) const { return _gfbqa::getTalkMapID(*GfBdatQuest::get()->unknown98, id); }

u32 QuestListAcc::getTalkNpcID(u32 id) const { return _gfbqa::getTalkNpcID(*GfBdatQuest::get()->unknown98, id); }

u32 QuestListAcc::getTalkDummyGroup(u32 id) const { return _gfbqa::getTalkDummyGroup(*GfBdatQuest::get()->unknown98, id); }

u32 QuestListAcc::getDummyGroupStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowna0->unknown00); }

u32 QuestListAcc::getDummyGroupEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowna0->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknowna0->unknown00); }

u32 QuestListAcc::getDummyGroupNpcID1(u32 id) const { return _gfbqa::getDummyGroupNpcID1(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID2(u32 id) const { return _gfbqa::getDummyGroupNpcID2(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID3(u32 id) const { return _gfbqa::getDummyGroupNpcID3(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID4(u32 id) const { return _gfbqa::getDummyGroupNpcID4(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID5(u32 id) const { return _gfbqa::getDummyGroupNpcID5(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID6(u32 id) const { return _gfbqa::getDummyGroupNpcID6(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID7(u32 id) const { return _gfbqa::getDummyGroupNpcID7(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID8(u32 id) const { return _gfbqa::getDummyGroupNpcID8(*GfBdatQuest::get()->unknowna0, id); }

u32 QuestListAcc::getDummyGroupNpcID(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getDummyGroupNpcID1,
                                                              _gfbqa::getDummyGroupNpcID2,
                                                              _gfbqa::getDummyGroupNpcID3,
                                                              _gfbqa::getDummyGroupNpcID4,
                                                              _gfbqa::getDummyGroupNpcID5,
                                                              _gfbqa::getDummyGroupNpcID6,
                                                              _gfbqa::getDummyGroupNpcID7,
                                                              _gfbqa::getDummyGroupNpcID8};
  CBdatWrapper *fp = GfBdatQuest::get()->unknowna0;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getGimmickStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowna8->unknown00); }

u32 QuestListAcc::getGimmickEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowna8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknowna8->unknown00); }

u32 QuestListAcc::getGimmickMapID(u32 id) const { return _gfbqa::getGimmickMapID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickDoorGimmickID(u32 id) const { return _gfbqa::getGimmickDoorGimmickID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickElevatorGimmickID(u32 id) const { return _gfbqa::getGimmickElevatorGimmickID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickJumpGimmickID(u32 id) const { return _gfbqa::getGimmickJumpGimmickID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickMapGimmickID(u32 id) const { return _gfbqa::getGimmickMapGimmickID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickMapGmkIconOff(u32 id) const { return _gfbqa::getGimmickMapGmkIconOff(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickWarpGimmickID(u32 id) const { return _gfbqa::getGimmickWarpGimmickID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickSalvagePointID(u32 id) const { return _gfbqa::getGimmickSalvagePointID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickTboxPopID(u32 id) const { return _gfbqa::getGimmickTboxPopID(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getGimmickEndCheck(u32 id) const { return _gfbqa::getGimmickEndCheck(*GfBdatQuest::get()->unknowna8, id); }

u32 QuestListAcc::getFieldSkillCountStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownb0->unknown00); }

u32 QuestListAcc::getFieldSkillCountEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownb0->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownb0->unknown00); }

u32 QuestListAcc::getFieldSkillCountFieldSkillID(u32 id) const { return _gfbqa::getFieldSkillCountFieldSkillID(*GfBdatQuest::get()->unknownb0, id); }

u32 QuestListAcc::getFieldSkillCountCount(u32 id) const { return _gfbqa::getFieldSkillCountCount(*GfBdatQuest::get()->unknownb0, id); }

u32 QuestListAcc::getRequestBladeStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownb8->unknown00); }

u32 QuestListAcc::getRequestBladeEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownb8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownb8->unknown00); }

u32 QuestListAcc::getRequestBladeRequestCategory(u32 id) const { return _gfbqa::getRequestBladeRequestCategory(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestAtr(u32 id) const { return _gfbqa::getRequestBladeRequestAtr(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestPerformance(u32 id) const { return _gfbqa::getRequestBladeRequestPerformance(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestRace(u32 id) const { return _gfbqa::getRequestBladeRequestRace(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestGender(u32 id) const { return _gfbqa::getRequestBladeRequestGender(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestArts(u32 id) const { return _gfbqa::getRequestBladeRequestArts(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestArtsLevel(u32 id) const { return _gfbqa::getRequestBladeRequestArtsLevel(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestFSkill(u32 id) const { return _gfbqa::getRequestBladeRequestFSkill(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestFSLevel(u32 id) const { return _gfbqa::getRequestBladeRequestFSLevel(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getRequestBladeRequestNumber(u32 id) const { return _gfbqa::getRequestBladeRequestNumber(*GfBdatQuest::get()->unknownb8, id); }

u32 QuestListAcc::getConditionStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownc0->unknown00); }

u32 QuestListAcc::getConditionEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownc0->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownc0->unknown00); }

u32 QuestListAcc::getConditionConditionID(u32 id) const { return _gfbqa::getConditionConditionID(*GfBdatQuest::get()->unknownc0, id); }

u32 QuestListAcc::getConditionMapID(u32 id) const { return _gfbqa::getConditionMapID(*GfBdatQuest::get()->unknownc0, id); }

u32 QuestListAcc::getConditionNpcID(u32 id) const { return _gfbqa::getConditionNpcID(*GfBdatQuest::get()->unknownc0, id); }

u32 QuestListAcc::getAchievementStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowne8->unknown00); }

u32 QuestListAcc::getAchievementEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknowne8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknowne8->unknown00); }

u32 QuestListAcc::getAchievementStatsID(u32 id) const { return _gfbqa::getAchievementStatsID(*GfBdatQuest::get()->unknowne8, id); }

u32 QuestListAcc::getAchievementCount(u32 id) const { return _gfbqa::getAchievementCount(*GfBdatQuest::get()->unknowne8, id); }

const char *QuestListAcc::getAchievementDebugName(u32 id) const { return _gfbqa::getAchievementDebugName(*GfBdatQuest::get()->unknowne8, id); }

u32 QuestListAcc::getHintsStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownc8->unknown00); }

u32 QuestListAcc::getHintsEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownc8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownc8->unknown00); }

u32 QuestListAcc::getHintsMainChar1(u32 id) const { return _gfbqa::getHintsMainChar1(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsMainChar2(u32 id) const { return _gfbqa::getHintsMainChar2(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsMainChar3(u32 id) const { return _gfbqa::getHintsMainChar3(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsMainChar4(u32 id) const { return _gfbqa::getHintsMainChar4(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsFSkillID1(u32 id) const { return _gfbqa::getHintsFSkillID1(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsFSkillID2(u32 id) const { return _gfbqa::getHintsFSkillID2(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsFSkillID3(u32 id) const { return _gfbqa::getHintsFSkillID3(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsClientNpc(u32 id) const { return _gfbqa::getHintsClientNpc(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsZoneID(u32 id) const { return _gfbqa::getHintsZoneID(*GfBdatQuest::get()->unknownc8, id); }

u32 QuestListAcc::getHintsMainChar(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getHintsMainChar1, _gfbqa::getHintsMainChar2, _gfbqa::getHintsMainChar3, _gfbqa::getHintsMainChar4};
  CBdatWrapper *fp = GfBdatQuest::get()->unknownc8;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getHintsFSkillID(u32 id, u32 index) const {
  // The game's table (0x71011879b8) holds the first two getters only: the table of getRewardItemID starts at 0x71011879c8,
  // right behind it (getHintsFSkillID3 is reached through QuestListAcc::getHintsFSkillID3).
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getHintsFSkillID1, _gfbqa::getHintsFSkillID2};
  CBdatWrapper *fp = GfBdatQuest::get()->unknownc8;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getEventStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownd0->unknown00); }

u32 QuestListAcc::getEventEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownd0->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownd0->unknown00); }

u32 QuestListAcc::getEventEventID(u32 id) const { return _gfbqa::getEventEventID(*GfBdatQuest::get()->unknownd0, id); }

u32 QuestListAcc::getRewardStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownd8->unknown00); }

u32 QuestListAcc::getRewardEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownd8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownd8->unknown00); }

u32 QuestListAcc::getRewardGold(u32 id) const { return _gfbqa::getRewardGold(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardEXP(u32 id) const { return _gfbqa::getRewardEXP(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardSp(u32 id) const { return _gfbqa::getRewardSp(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardCoin(u32 id) const { return _gfbqa::getRewardCoin(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardDevelopZone(u32 id) const { return _gfbqa::getRewardDevelopZone(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardDevelopPoint(u32 id) const { return _gfbqa::getRewardDevelopPoint(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardTrustPoint(u32 id) const { return _gfbqa::getRewardTrustPoint(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardMercenariesPoint(u32 id) const { return _gfbqa::getRewardMercenariesPoint(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardIdeaCategory(u32 id) const { return _gfbqa::getRewardIdeaCategory(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardIdeaValue(u32 id) const { return _gfbqa::getRewardIdeaValue(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemID1(u32 id) const { return _gfbqa::getRewardItemID1(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemNumber1(u32 id) const { return _gfbqa::getRewardItemNumber1(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemID2(u32 id) const { return _gfbqa::getRewardItemID2(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemNumber2(u32 id) const { return _gfbqa::getRewardItemNumber2(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemID3(u32 id) const { return _gfbqa::getRewardItemID3(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemNumber3(u32 id) const { return _gfbqa::getRewardItemNumber3(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemID4(u32 id) const { return _gfbqa::getRewardItemID4(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemNumber4(u32 id) const { return _gfbqa::getRewardItemNumber4(*GfBdatQuest::get()->unknownd8, id); }

u32 QuestListAcc::getRewardItemID(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getRewardItemID1, _gfbqa::getRewardItemID2, _gfbqa::getRewardItemID3, _gfbqa::getRewardItemID4};
  CBdatWrapper *fp = GfBdatQuest::get()->unknownd8;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getRewardItemNumber(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getRewardItemNumber1, _gfbqa::getRewardItemNumber2, _gfbqa::getRewardItemNumber3, _gfbqa::getRewardItemNumber4};
  CBdatWrapper *fp = GfBdatQuest::get()->unknownd8;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getFLD_AchievementSetStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownf0->unknown00); }

u32 QuestListAcc::getFLD_AchievementSetEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownf0->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownf0->unknown00); }

u32 QuestListAcc::getFLD_AchievementSetCategory(u32 id) const { return _gfbqa::getFLD_AchievementSetCategory(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAbilityLevel(u32 id) const { return _gfbqa::getFLD_AchievementSetAbilityLevel(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID1(u32 id) const { return _gfbqa::getFLD_AchievementSetAchievementID1(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID2(u32 id) const { return _gfbqa::getFLD_AchievementSetAchievementID2(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID3(u32 id) const { return _gfbqa::getFLD_AchievementSetAchievementID3(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID4(u32 id) const { return _gfbqa::getFLD_AchievementSetAchievementID4(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID5(u32 id) const { return _gfbqa::getFLD_AchievementSetAchievementID5(*GfBdatQuest::get()->unknownf0, id); }

u32 QuestListAcc::getFLD_AchievementSetAchievementID(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getFLD_AchievementSetAchievementID1,
                                                              _gfbqa::getFLD_AchievementSetAchievementID2,
                                                              _gfbqa::getFLD_AchievementSetAchievementID3,
                                                              _gfbqa::getFLD_AchievementSetAchievementID4,
                                                              _gfbqa::getFLD_AchievementSetAchievementID5};
  CBdatWrapper *fp = GfBdatQuest::get()->unknownf0;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getFLD_AchievementListStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownf8->unknown00); }

u32 QuestListAcc::getFLD_AchievementListEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknownf8->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknownf8->unknown00); }

u32 QuestListAcc::getFLD_AchievementListTitle(u32 id) const { return _gfbqa::getFLD_AchievementListTitle(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListCategory(u32 id) const { return _gfbqa::getFLD_AchievementListCategory(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListIcon(u32 id) const { return _gfbqa::getFLD_AchievementListIcon(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListTask(u32 id) const { return _gfbqa::getFLD_AchievementListTask(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListVoiceCategory(u32 id) const { return _gfbqa::getFLD_AchievementListVoiceCategory(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListAfterVoice(u32 id) const { return _gfbqa::getFLD_AchievementListAfterVoice(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListDifficulty(u32 id) const { return _gfbqa::getFLD_AchievementListDifficulty(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListIdeaCategory(u32 id) const { return _gfbqa::getFLD_AchievementListIdeaCategory(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_AchievementListIdeaValue(u32 id) const { return _gfbqa::getFLD_AchievementListIdeaValue(*GfBdatQuest::get()->unknownf8, id); }

u32 QuestListAcc::getFLD_MercenariesConfigStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown100->unknown00); }

u32 QuestListAcc::getFLD_MercenariesConfigEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown100->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown100->unknown00); }

u32 QuestListAcc::getFLD_MercenariesConfigValue(u32 id) const { return _gfbqa::getFLD_MercenariesConfigValue(*GfBdatQuest::get()->unknown100, id); }

u32 QuestListAcc::getFLD_MercenariesMissionStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown108->unknown00); }

u32 QuestListAcc::getFLD_MercenariesMissionEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown108->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown108->unknown00); }

u32 QuestListAcc::getFLD_MercenariesMissionQuestID(u32 id) const { return _gfbqa::getFLD_MercenariesMissionQuestID(*GfBdatQuest::get()->unknown108, id); }

u32 QuestListAcc::getFLD_MercenariesMissionCategory(u32 id) const { return _gfbqa::getFLD_MercenariesMissionCategory(*GfBdatQuest::get()->unknown108, id); }

u32 QuestListAcc::getFLD_MercenariesMissionRequestPerformance(u32 id) const { return _gfbqa::getFLD_MercenariesMissionRequestPerformance(*GfBdatQuest::get()->unknown108, id); }

u32 QuestListAcc::getFLD_MercenariesMissionRepeatable(u32 id) const { return _gfbqa::getFLD_MercenariesMissionRepeatable(*GfBdatQuest::get()->unknown108, id); }

u32 QuestListAcc::getFLD_MercenariesMissionAutoStart(u32 id) const { return _gfbqa::getFLD_MercenariesMissionAutoStart(*GfBdatQuest::get()->unknown108, id); }

u32 QuestListAcc::getFLD_FieldSkillListStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown110->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillListEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown110->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown110->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillListName(u32 id) const { return _gfbqa::getFLD_FieldSkillListName(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListCaption(u32 id) const { return _gfbqa::getFLD_FieldSkillListCaption(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListType(u32 id) const { return _gfbqa::getFLD_FieldSkillListType(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListRandomID(u32 id) const { return _gfbqa::getFLD_FieldSkillListRandomID(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListMinLevel(u32 id) const { return _gfbqa::getFLD_FieldSkillListMinLevel(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListMaxLevel(u32 id) const { return _gfbqa::getFLD_FieldSkillListMaxLevel(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListCategory(u32 id) const { return _gfbqa::getFLD_FieldSkillListCategory(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListRarity(u32 id) const { return _gfbqa::getFLD_FieldSkillListRarity(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListIcon(u32 id) const { return _gfbqa::getFLD_FieldSkillListIcon(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListVoiceCategory(u32 id) const { return _gfbqa::getFLD_FieldSkillListVoiceCategory(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillListAttirbute(u32 id) const { return _gfbqa::getFLD_FieldSkillListAttirbute(*GfBdatQuest::get()->unknown110, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown118->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillSettingEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown118->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown118->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillSettingName(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingName(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillID1(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingFieldSkillID1(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillLevel1(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingFieldSkillLevel1(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillID2(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingFieldSkillID2(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillLevel2(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingFieldSkillLevel2(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingSuccessVoiceCategory(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingSuccessVoiceCategory(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingMissVoiceCategory(u32 id) const { return _gfbqa::getFLD_FieldSkillSettingMissVoiceCategory(*GfBdatQuest::get()->unknown118, id); }

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillID(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getFLD_FieldSkillSettingFieldSkillID1, _gfbqa::getFLD_FieldSkillSettingFieldSkillID2};
  CBdatWrapper *fp = GfBdatQuest::get()->unknown118;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getFLD_FieldSkillSettingFieldSkillLevel(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getFLD_FieldSkillSettingFieldSkillLevel1, _gfbqa::getFLD_FieldSkillSettingFieldSkillLevel2};
  CBdatWrapper *fp = GfBdatQuest::get()->unknown118;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getFLD_FieldSkillRandomStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown120->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillRandomEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown120->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown120->unknown00); }

u32 QuestListAcc::getFLD_FieldSkillRandomLevel1Chance(u32 id) const { return _gfbqa::getFLD_FieldSkillRandomLevel1Chance(*GfBdatQuest::get()->unknown120, id); }

u32 QuestListAcc::getFLD_FieldSkillRandomLevel2Chance(u32 id) const { return _gfbqa::getFLD_FieldSkillRandomLevel2Chance(*GfBdatQuest::get()->unknown120, id); }

u32 QuestListAcc::getFLD_FieldSkillRandomLevel3Chance(u32 id) const { return _gfbqa::getFLD_FieldSkillRandomLevel3Chance(*GfBdatQuest::get()->unknown120, id); }

u32 QuestListAcc::getFLD_FieldSkillRandomLevelChance(u32 id, u32 index) const {
  static u32 (*const getters[])(const CBdatWrapper &, u32) = {_gfbqa::getFLD_FieldSkillRandomLevel1Chance, _gfbqa::getFLD_FieldSkillRandomLevel2Chance, _gfbqa::getFLD_FieldSkillRandomLevel3Chance};
  CBdatWrapper *fp = GfBdatQuest::get()->unknown120;
  return getters[index](*fp, id);
}

u32 QuestListAcc::getFLD_DevelopmentLevelStart() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown128->unknown00); }

u32 QuestListAcc::getFLD_DevelopmentLevelEnd() const { return Bdat::getIdTop(GfBdatQuest::get()->unknown128->unknown00) + Bdat::getIdCount(GfBdatQuest::get()->unknown128->unknown00); }

u32 QuestListAcc::getFLD_DevelopmentLevelValue(u32 level) const { return _gfbqa::getFLD_DevelopmentLevelValue(*GfBdatQuest::get()->unknown128, level); }

QuestListAcc::QuestListAcc() { clear(); }

inline void QuestListAcc::clearListIndices() {
  memset(unknown17c40, 0, sizeof(unknown17c40));
  unknown27640 = 0;
}

inline void QuestListAcc::clearTaskIndices() {
  memset(unknown33708, 0, sizeof(unknown33708));
  unknown43108 = 0;
}

void QuestListAcc::clear() {
  clearListIndices();
  for (u32 type = 0; type < QTYPE_COUNT; type++) {
    unknown00[type].clear();
  }

  clearTaskIndices();
  for (u32 type = 0; type < QTYPE_COUNT; type++) {
    unknown27648[type].clear();
  }
}

QuestListAcc::~QuestListAcc() {}

QuestListAcc *QuestListAcc::get() { return GfBdatQuest::get()->m_questListAcc; }

void QuestListAcc::addListCategory(u16 id, u32 type, CBdatWrapper *fp) {
  QuestListCategory &category = unknown00[type - 1];
  category.ids.push_back(id);
  unknown17c40[id] = unknown27640 | (type << 24);
  category.unknown001(fp, unknown27640);
}

QuestID QuestListAcc::getQuestID(u32 index) const {
  CBdatWrapper *fp;
  QuestID quest = {};
  getQuestListByIndex(fp, quest.unknown00, index);
  return quest;
}

bool QuestListAcc::getQuestListByIndex(CBdatWrapper *&fp, u16 &id, u32 index) const {
  for (const QuestListCategory &category : unknown00) {
    if (category.begin <= index && index < category.end) {
      fp = category.getFp(index);
      id = category.ids[index - category.begin];
      return true;
    }
  }

  return false;
}

u16 QuestListAcc::getPurposeID(u32 index) const {
  CBdatWrapper *fp;
  u16 purpose;
  getTaskInfoByIndex(fp, purpose, index);
  return purpose;
}

bool QuestListAcc::getTaskInfoByIndex(CBdatWrapper *&fp, u16 &purpose, u32 index) const {
  for (const QuestTaskCategory &category : unknown27648) {
    if (category.begin <= index && index < category.end) {
      fp = category.getFp(index);
      purpose = category.ids[index - category.begin];
      return true;
    }
  }

  return false;
}

void QuestListAcc::getQuestInfo(QIDXINFO &info) const {
  if (info.unknown0c == 0) {
    if (info.m_questID.empty()) {
      info.unknown08 = QTYPE_UNKNOWN_0;
      info.unknown00 = 0;
      info.unknown04 = 0;
      return;
    }

    u32 entry = unknown17c40[info.m_questID.unknown00];
    info.unknown08 = static_cast<QTYPE>(entry >> 24);
    info.unknown00 = entry & 0xffffff;
    info.unknown04 = unknown00[info.unknown08 - 1].begin;
  } else {
    u32 entry = unknown33708[info.unknown0c];
    info.unknown08 = static_cast<QTYPE>(entry >> 24);
    info.unknown00 = entry & 0xffffff;
    info.unknown04 = unknown27648[info.unknown08 - 1].begin;
  }
}

u32 QuestListAcc::getQuestListCount(QTYPE type) const {
  switch (type) {
  case QTYPE_UNKNOWN_0:
    return unknown27640;
  case QTYPE_UNKNOWN_1:
  case QTYPE_UNKNOWN_2:
  case QTYPE_UNKNOWN_3:
  case QTYPE_UNKNOWN_4:
  case QTYPE_UNKNOWN_5:
  case QTYPE_UNKNOWN_6:
    return unknown00[type - 1].ids.size();
  }

  return 0;
}

const QuestListCategory *QuestListAcc::getCategory(QTYPE type) const { return type != QTYPE_UNKNOWN_0 ? &unknown00[type - 1] : nullptr; }

const QuestTaskCategory *QuestListAcc::getTaskCategory(QTYPE type) const { return type != QTYPE_UNKNOWN_0 ? &unknown27648[type - 1] : nullptr; }

qlist_iterator QuestListAcc::begin(QTYPE type) const {
  qlist_iterator it(type);
  if (type == QTYPE_UNKNOWN_0 || (type >= QTYPE_UNKNOWN_1 && type <= QTYPE_UNKNOWN_6 && unknown00[type - 1].ids.size() != 0)) {
    it.unknown0c = 0;
  }

  return it;
}

qlist_iterator QuestListAcc::end(QTYPE type) const {
  qlist_iterator it(type);
  it.unknown0c = -1;
  return it;
}

tlist_iterator QuestListAcc::beginTask(QTYPE type) const {
  tlist_iterator it(type);
  if (type == QTYPE_UNKNOWN_0 || (type >= QTYPE_UNKNOWN_1 && type <= QTYPE_UNKNOWN_6 && unknown27648[type - 1].ids.size() != 0)) {
    it.unknown0c = 0;
  }

  return it;
}

tlist_iterator QuestListAcc::endTask(QTYPE type) const {
  tlist_iterator it(type);
  it.unknown0c = -1;
  return it;
}

qlist_iterator qlist_iterator::operator++() {
  if (unknown0c >= 0) {
    bool isValid;
    if (unknown08 != QTYPE_UNKNOWN_0) {
      isValid = static_cast<s32>(unknown10->ids.size()) > unknown0c + 1;
    } else {
      CBdatWrapper *fp;
      u16 id;
      isValid = m_questListAcc->getQuestListByIndex(fp, id, unknown0c + 1);
    }

    if (isValid) {
      unknown0c++;
    } else {
      unknown0c = -1;
    }
  }

  return *this;
}

void QuestListAcc::addTaskCategory(u16 purpose, u32 type, CBdatWrapper *fp) {
  QuestTaskCategory &category = unknown27648[type - 1];
  category.ids.push_back(purpose);
  unknown33708[purpose] = unknown43108 | (type << 24);
  category.unknown001(fp, unknown43108);
}

void QuestListAcc::makeQuestTaskInfo() {
  memset(unknown4310c, 0, sizeof(unknown4310c));
  unknown62510.clear();
  u16 count = 0;
  for (qlist_iterator it = begin(QTYPE_UNKNOWN_0); it != end(QTYPE_UNKNOWN_0); ++it) {
    u32 purpose = GfDataQuest::getListPurposeID(it.getQuestID());
    if (purpose == 0) {
      continue;
    }
    for (u32 task = 0; task < QUEST_UNKNOWN_4; task++) {
      u32 type = getTaskTaskType(purpose, task);
      if (type == TASK_TYPE_UNKNOWN_3 || type == TASK_TYPE_UNKNOWN_4) {
        count++;
        unknown62510.push_back(count);
        unknown4310c[it.getQuestID().unknown00 * QUEST_UNKNOWN_4 + task] = unknown62510.size();
      }
    }
  }
}

u32 QuestListAcc::getCollectUseFlagIndex(const QuestTaskParam &param) const {
  if (GfDataUtil::isCollectFlagNewVersion()) {
    return getCollectUseFlagIndexNewVersion(param);
  }

  return getCollectUseFlagIndexOldVersion(param);
}

u32 QuestListAcc::getCollectUseFlagIndexNewVersion(const QuestTaskParam &param) const {
  switch (param.unknown10) {
  case TASK_TYPE_UNKNOWN_3:
    return param.unknown14;
  case TASK_TYPE_UNKNOWN_4:
    return param.unknown14 + COLLECT_FLAG_UNKNOWN_350;
  }

  return 0;
}

u32 QuestListAcc::getCollectUseFlagIndexOldVersion(const QuestTaskParam &param) const {
  u16 index = unknown4310c[param.m_questID.unknown00 * QUEST_UNKNOWN_4 + param.unknown0c];
  if (index == 0) {
    return 0;
  }

  return unknown62510[index - 1];
}

void QuestListAcc::dispCapacityQuestList() {}

void QuestListAcc::dispCapacityQuestTask() {}

void QuestListAcc::rebuild() {
  clear();
  _gfbqa::initBattleRefer(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleEnemyID(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleEnemyGroupID(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleEnemySpeciesID(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleCount(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleCountFlag(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleDeadAll(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleTimeCount(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleTimeCountFlag(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleReduceEnemyHP(*GfBdatQuest::get()->unknown78);
  _gfbqa::initBattleReducePCHP(*GfBdatQuest::get()->unknown78);
  _gfbqa::initRequestItemSetItemID1(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetItemID2(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetItemID3(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetItemID4(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetItemID5(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetCount1(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetCount2(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetCount3(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetCount4(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetCount5(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetMapID(*GfBdatQuest::get()->unknown80);
  _gfbqa::initRequestItemSetNpcID(*GfBdatQuest::get()->unknown80);
  _gfbqa::initCollectItemID(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectCategory(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectCount(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectDeduct(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectTresureID(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectEnemyID(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectMapID(*GfBdatQuest::get()->unknown40);
  _gfbqa::initCollectNpcID(*GfBdatQuest::get()->unknown40);
  _gfbqa::initUseItemID(*GfBdatQuest::get()->unknown88);
  _gfbqa::initUseCategory(*GfBdatQuest::get()->unknown88);
  _gfbqa::initUseItemNumber(*GfBdatQuest::get()->unknown88);
  _gfbqa::initUsePartyInPC(*GfBdatQuest::get()->unknown88);
  _gfbqa::initUsebladeID(*GfBdatQuest::get()->unknown88);
  _gfbqa::initReachCategory(*GfBdatQuest::get()->unknown90);
  _gfbqa::initReachMapID(*GfBdatQuest::get()->unknown90);
  _gfbqa::initReachPlaceID(*GfBdatQuest::get()->unknown90);
  _gfbqa::initTalkMapID(*GfBdatQuest::get()->unknown98);
  _gfbqa::initTalkNpcID(*GfBdatQuest::get()->unknown98);
  _gfbqa::initTalkDummyGroup(*GfBdatQuest::get()->unknown98);
  _gfbqa::initDummyGroupNpcID1(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID2(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID3(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID4(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID5(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID6(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID7(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initDummyGroupNpcID8(*GfBdatQuest::get()->unknowna0);
  _gfbqa::initGimmickMapID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickDoorGimmickID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickElevatorGimmickID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickJumpGimmickID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickMapGimmickID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickMapGmkIconOff(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickWarpGimmickID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickSalvagePointID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickTboxPopID(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initGimmickEndCheck(*GfBdatQuest::get()->unknowna8);
  _gfbqa::initFieldSkillCountFieldSkillID(*GfBdatQuest::get()->unknownb0);
  _gfbqa::initFieldSkillCountCount(*GfBdatQuest::get()->unknownb0);
  _gfbqa::initRequestBladeRequestCategory(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestAtr(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestPerformance(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestRace(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestGender(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestArts(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestArtsLevel(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestFSkill(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestFSLevel(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initRequestBladeRequestNumber(*GfBdatQuest::get()->unknownb8);
  _gfbqa::initConditionConditionID(*GfBdatQuest::get()->unknownc0);
  _gfbqa::initConditionMapID(*GfBdatQuest::get()->unknownc0);
  _gfbqa::initConditionNpcID(*GfBdatQuest::get()->unknownc0);
  _gfbqa::initAchievementStatsID(*GfBdatQuest::get()->unknowne8);
  _gfbqa::initAchievementCount(*GfBdatQuest::get()->unknowne8);
  _gfbqa::initAchievementDebugName(*GfBdatQuest::get()->unknowne8);
  _gfbqa::initHintsMainChar1(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsMainChar2(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsMainChar3(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsMainChar4(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsFSkillID1(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsFSkillID2(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsFSkillID3(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsClientNpc(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initHintsZoneID(*GfBdatQuest::get()->unknownc8);
  _gfbqa::initEventEventID(*GfBdatQuest::get()->unknownd0);
  _gfbqa::initRewardGold(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardEXP(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardSp(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardCoin(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardDevelopZone(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardDevelopPoint(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardTrustPoint(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardMercenariesPoint(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardIdeaCategory(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardIdeaValue(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemID1(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemNumber1(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemID2(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemNumber2(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemID3(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemNumber3(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemID4(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initRewardItemNumber4(*GfBdatQuest::get()->unknownd8);
  _gfbqa::initFLD_AchievementSetCategory(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAbilityLevel(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAchievementID1(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAchievementID2(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAchievementID3(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAchievementID4(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementSetAchievementID5(*GfBdatQuest::get()->unknownf0);
  _gfbqa::initFLD_AchievementListTitle(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListCategory(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListIcon(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListTask(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListVoiceCategory(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListAfterVoice(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListDifficulty(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListIdeaCategory(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_AchievementListIdeaValue(*GfBdatQuest::get()->unknownf8);
  _gfbqa::initFLD_MercenariesConfigValue(*GfBdatQuest::get()->unknown100);
  _gfbqa::initFLD_MercenariesMissionQuestID(*GfBdatQuest::get()->unknown108);
  _gfbqa::initFLD_MercenariesMissionCategory(*GfBdatQuest::get()->unknown108);
  _gfbqa::initFLD_MercenariesMissionRequestPerformance(*GfBdatQuest::get()->unknown108);
  _gfbqa::initFLD_MercenariesMissionRepeatable(*GfBdatQuest::get()->unknown108);
  _gfbqa::initFLD_MercenariesMissionAutoStart(*GfBdatQuest::get()->unknown108);
  _gfbqa::initFLD_FieldSkillListName(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListCaption(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListType(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListRandomID(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListMinLevel(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListMaxLevel(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListCategory(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListRarity(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListIcon(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListVoiceCategory(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillListAttirbute(*GfBdatQuest::get()->unknown110);
  _gfbqa::initFLD_FieldSkillSettingName(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingFieldSkillID1(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingFieldSkillLevel1(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingFieldSkillID2(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingFieldSkillLevel2(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingSuccessVoiceCategory(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillSettingMissVoiceCategory(*GfBdatQuest::get()->unknown118);
  _gfbqa::initFLD_FieldSkillRandomLevel1Chance(*GfBdatQuest::get()->unknown120);
  _gfbqa::initFLD_FieldSkillRandomLevel2Chance(*GfBdatQuest::get()->unknown120);
  _gfbqa::initFLD_FieldSkillRandomLevel3Chance(*GfBdatQuest::get()->unknown120);
  _gfbqa::initFLD_DevelopmentLevelValue(*GfBdatQuest::get()->unknown128);
  _gfbqa::initListQuestTitle(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListQuestCategory(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListVisible(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListTalker(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListSummary(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListResultA(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListResultB(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListSortNo(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListRewardDisp(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListRewardSetA(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListRewardSetB(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListPRTQuestID(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListFlagPRT(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListFlagCLD(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListPurposeID(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListCountCancel(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListNextQuestA(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListCallEventA(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListNextQuestB(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListCallEventB(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListHintsID(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListClearVoice(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListAutoStart(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListItemLost(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListCancelCondition(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListQuestIcon(*GfBdatQuest::get()->unknown10);
  _gfbqa::initListLinkedQuestID(*GfBdatQuest::get()->unknown10);
  _gfbqa::initTaskPreCondition(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskType1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskType2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskType3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskType4(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskID1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskID2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskID3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskID4(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskBranch1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskBranch2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskBranch3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskBranch4(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskLog1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskLog2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskLog3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskLog4(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskUI1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskUI2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskUI3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskUI4(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskCondition1(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskCondition2(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskCondition3(*GfBdatQuest::get()->unknown48);
  _gfbqa::initTaskTaskCondition4(*GfBdatQuest::get()->unknown48);
}

u32 QuestListAcc::getQuestIdx(QuestID quest) const {
  QIDXINFO info(quest);
  getQuestInfo(info);
  return info.unknown00;
}

u32 QuestListAcc::getTaskFlag(u32 purpose, u32 taskIndex) const {
  QIDXINFO info(purpose);
  getQuestInfo(info);
  u32 base;
  switch (info.unknown08) {
  case QTYPE_UNKNOWN_1:
    base = 0xfa2;
    break;
  case QTYPE_UNKNOWN_2:
    base = 0x9bc4;
    break;
  case QTYPE_UNKNOWN_3:
    base = 0x16ac;
    break;
  case QTYPE_UNKNOWN_5:
    base = 0x9fad;
    break;
  case QTYPE_UNKNOWN_6:
    base = 0x11fb;
    break;
  default:
    base = 0;
    break;
  }

  u32 offset = (info.unknown00 - info.unknown04) * QUEST_UNKNOWN_4;
  return base + taskIndex + offset;
}

qlist_iterator::qlist_iterator(QTYPE type) : unknown08(type), unknown0c(-1) {
  m_questListAcc = QuestListAcc::get();
  unknown10 = m_questListAcc->getCategory(type);
}

tlist_iterator::tlist_iterator(QTYPE type) : unknown08(type), unknown0c(-1) {
  m_questListAcc = QuestListAcc::get();
  unknown10 = m_questListAcc->getTaskCategory(type);
}

QuestID qlist_iterator::getQuestID() const {
  if (unknown08 == QTYPE_UNKNOWN_0) {
    return m_questListAcc->getQuestID(unknown0c);
  }

  return QuestID(unknown10->ids[unknown0c], 0);
}

u16 tlist_iterator::getPurposeID() const {
  if (unknown08 == QTYPE_UNKNOWN_0) {
    CBdatWrapper *fp;
    u16 purpose;
    m_questListAcc->getTaskInfoByIndex(fp, purpose, unknown0c);
    return purpose;
  }

  return unknown10->ids[unknown0c];
}

tlist_iterator tlist_iterator::operator++() {
  if (unknown0c >= 0) {
    bool isValid;
    if (unknown08 != QTYPE_UNKNOWN_0) {
      isValid = static_cast<s32>(unknown10->ids.size()) > unknown0c + 1;
    } else {
      CBdatWrapper *fp;
      u16 purpose;
      isValid = m_questListAcc->getTaskInfoByIndex(fp, purpose, unknown0c + 1);
    }

    if (isValid) {
      unknown0c++;
    } else {
      unknown0c = -1;
    }
  }

  return *this;
}

} // namespace gf
