#pragma once
#include <stddef.h>

#include "gf/data/gf_data_bdat.h"
#include "gf/game/quest/gf_quest_id.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

struct CBdatWrapper;

namespace gf {

struct QuestTaskParam;
class QuestListAcc;

enum QTYPE {
  QTYPE_UNKNOWN_0, // Inferred role: qtype none; original name unknown.
  QTYPE_UNKNOWN_1, // Inferred role: qtype main; original name unknown.
  QTYPE_UNKNOWN_2, // Inferred role: qtype blade; original name unknown.
  QTYPE_UNKNOWN_3, // Inferred role: qtype normal; original name unknown.
  QTYPE_UNKNOWN_4, // Inferred role: qtype unused; original name unknown.
  QTYPE_UNKNOWN_5, // Inferred role: qtype mercenaries; original name unknown.
  QTYPE_UNKNOWN_6, // Inferred role: qtype achievement; original name unknown.
};

constexpr u32 QTYPE_COUNT = 6;
constexpr u32 QUEST_UNKNOWN_16000 = 16000; // Inferred role: quest id count; original name unknown.
constexpr u32 QUEST_UNKNOWN_4 = 4;         // Inferred role: quest task count; original name unknown.

struct QIDXINFO {
  QIDXINFO(QuestID quest) : unknown0c(0), m_questID(quest) {}
  QIDXINFO(u32 purpose) : unknown0c(purpose), m_questID() {}

  u32 unknown00;     // Inferred role: index; original member name unknown.
  u32 unknown04;     // Inferred role: category begin; original member name unknown.
  QTYPE unknown08;   // Inferred role: category; original member name unknown.
  u32 unknown0c;     // Inferred role: purpose; original member name unknown.
  QuestID m_questID; // Inferred role: quest; original member name unknown.
};

static_assert(sizeof(QIDXINFO) == 0x14, "");

// Inferred role: quest category; original type name unknown.
template <size_t N> struct unknown099 {
  CBdatWrapper *getFp(u32 index) const { return index >= secondBegin ? secondFp : fp; }

  // Inferred role: extend the category's range across up to two tables; original name unknown.
  void unknown001(CBdatWrapper *table, u32 &count) {
    if (fp == nullptr) {
      fp = table;
      begin = count;
      end = count + 1;
    } else {
      if (fp != table && secondFp == nullptr) {
        secondFp = table;
        secondBegin = count;
      }
      end++;
    }
    count++;
  }

  void clear() {
    begin = 0;
    end = 0;
    secondFp = nullptr;
    fp = nullptr;
    secondBegin = 0xffff;
    ids.clear();
  }

  mm::mtl::FixedVector<u16, N> ids;
  CBdatWrapper *fp;
  CBdatWrapper *secondFp;
  u16 begin;
  u16 end;
  u16 secondBegin;
};

typedef unknown099<0x1fa0> QuestListCategory;
typedef unknown099<0x1000> QuestTaskCategory;

static_assert(sizeof(QuestListCategory) == 0x3f60, "");
static_assert(sizeof(QuestTaskCategory) == 0x2020, "");

class qlist_iterator {
public:
  qlist_iterator(QTYPE type);

  QuestID getQuestID() const;
  qlist_iterator operator++();
  bool operator!=(const qlist_iterator &other) const { return unknown0c != other.unknown0c; }

  QuestListAcc *m_questListAcc;       // Inferred role: quest list acc; original member name unknown.
  QTYPE unknown08;                    // Inferred role: type; original member name unknown.
  s32 unknown0c;                      // Inferred role: index; original member name unknown.
  const QuestListCategory *unknown10; // Inferred role: category; original member name unknown.
};

class tlist_iterator {
public:
  tlist_iterator(QTYPE type);

  tlist_iterator operator++();
  u16 getPurposeID() const;
  bool operator!=(const tlist_iterator &other) const { return unknown0c != other.unknown0c; }

  QuestListAcc *m_questListAcc;       // Inferred role: quest list acc; original member name unknown.
  QTYPE unknown08;                    // Inferred role: type; original member name unknown.
  s32 unknown0c;                      // Inferred role: index; original member name unknown.
  const QuestTaskCategory *unknown10; // Inferred role: category; original member name unknown.
};

class QuestListAcc {
public:
  u32 getListQuestTitle(QuestID quest) const;
  CBdatWrapper *getFp(QuestID &quest) const;
  u32 getListQuestCategory(QuestID quest) const;
  u32 getListVisible(QuestID quest) const;
  u32 getListTalker(QuestID quest) const;
  u32 getListSummary(QuestID quest) const;
  u32 getListResultA(QuestID quest) const;
  u32 getListResultB(QuestID quest) const;
  u32 getListSortNo(QuestID quest) const;
  u32 getListRewardDisp(QuestID quest) const;
  u32 getListRewardSetA(QuestID quest) const;
  u32 getListRewardSetB(QuestID quest) const;
  u32 getListPRTQuestID(QuestID quest) const;
  u32 getListFlagPRT(QuestID quest) const;
  u32 getListFlagCLD(QuestID quest) const;
  u32 getListPurposeID(QuestID quest) const;
  u32 getListCountCancel(QuestID quest) const;
  u32 getListNextQuestA(QuestID quest) const;
  u32 getListCallEventA(QuestID quest) const;
  u32 getListNextQuestB(QuestID quest) const;
  u32 getListCallEventB(QuestID quest) const;
  u32 getListHintsID(QuestID quest) const;
  u32 getListClearVoice(QuestID quest) const;
  u32 getListAutoStart(QuestID quest) const;
  u32 getListItemLost(QuestID quest) const;
  u32 getListCancelCondition(QuestID quest) const;
  u32 getListQuestIcon(QuestID quest) const;
  u32 getListLinkedQuestID(QuestID quest) const;
  u32 getTaskPreCondition(u32 purpose) const;
  CBdatWrapper *getTaskFp(u32 purpose) const;
  u32 getTaskTaskType1(u32 purpose) const;
  u32 getTaskTaskType2(u32 purpose) const;
  u32 getTaskTaskType3(u32 purpose) const;
  u32 getTaskTaskType4(u32 purpose) const;
  u32 getTaskTaskID1(u32 purpose) const;
  u32 getTaskTaskID2(u32 purpose) const;
  u32 getTaskTaskID3(u32 purpose) const;
  u32 getTaskTaskID4(u32 purpose) const;
  u32 getTaskBranch1(u32 purpose) const;
  u32 getTaskBranch2(u32 purpose) const;
  u32 getTaskBranch3(u32 purpose) const;
  u32 getTaskBranch4(u32 purpose) const;
  u32 getTaskTaskLog1(u32 purpose) const;
  u32 getTaskTaskLog2(u32 purpose) const;
  u32 getTaskTaskLog3(u32 purpose) const;
  u32 getTaskTaskLog4(u32 purpose) const;
  u32 getTaskTaskUI1(u32 purpose) const;
  u32 getTaskTaskUI2(u32 purpose) const;
  u32 getTaskTaskUI3(u32 purpose) const;
  u32 getTaskTaskUI4(u32 purpose) const;
  u32 getTaskTaskCondition1(u32 purpose) const;
  u32 getTaskTaskCondition2(u32 purpose) const;
  u32 getTaskTaskCondition3(u32 purpose) const;
  u32 getTaskTaskCondition4(u32 purpose) const;
  u32 getTaskTaskID(u32 purpose, u32 index) const;
  u32 getTaskTaskUI(u32 purpose, u32 index) const;
  u32 getTaskTaskType(u32 purpose, u32 index) const;
  u32 getTaskTaskBranch(u32 purpose, u32 index) const;
  u32 getTaskTaskLog(u32 purpose, u32 index) const;
  u32 getTaskTaskCondition(u32 purpose, u32 index) const;
  u32 getBattleStart() const;
  u32 getBattleEnd() const;
  u32 getBattleRefer(u32 id) const;
  u32 getBattleEnemyID(u32 id) const;
  u32 getBattleEnemyGroupID(u32 id) const;
  u32 getBattleEnemySpeciesID(u32 id) const;
  u32 getBattleCount(u32 id) const;
  u32 getBattleCountFlag(u32 id) const;
  u32 getBattleDeadAll(u32 id) const;
  u32 getBattleTimeCount(u32 id) const;
  u32 getBattleTimeCountFlag(u32 id) const;
  u32 getBattleReduceEnemyHP(u32 id) const;
  u32 getBattleReducePCHP(u32 id) const;
  u32 getRequestItemSetStart() const;
  u32 getRequestItemSetEnd() const;
  u32 getRequestItemSetItemID1(u32 id) const;
  u32 getRequestItemSetItemID2(u32 id) const;
  u32 getRequestItemSetItemID3(u32 id) const;
  u32 getRequestItemSetItemID4(u32 id) const;
  u32 getRequestItemSetItemID5(u32 id) const;
  u32 getRequestItemSetCount1(u32 id) const;
  u32 getRequestItemSetCount2(u32 id) const;
  u32 getRequestItemSetCount3(u32 id) const;
  u32 getRequestItemSetCount4(u32 id) const;
  u32 getRequestItemSetCount5(u32 id) const;
  u32 getRequestItemSetMapID(u32 id) const;
  u32 getRequestItemSetNpcID(u32 id) const;
  u32 getRequestItemSetItemID(u32 id, u32 index) const;
  u32 getRequestItemSetCount(u32 id, u32 index) const;
  u32 getCollectStart() const;
  u32 getCollectEnd() const;
  u32 getCollectItemID(u32 id) const;
  u32 getCollectCategory(u32 id) const;
  u32 getCollectCount(u32 id) const;
  u32 getCollectDeduct(u32 id) const;
  u32 getCollectTresureID(u32 id) const;
  u32 getCollectEnemyID(u32 id) const;
  u32 getCollectMapID(u32 id) const;
  u32 getCollectNpcID(u32 id) const;
  u32 getUseStart() const;
  u32 getUseEnd() const;
  u32 getUseItemID(u32 id) const;
  u32 getUseCategory(u32 id) const;
  u32 getUseItemNumber(u32 id) const;
  u32 getUsePartyInPC(u32 id) const;
  u32 getUsebladeID(u32 id) const;
  u32 getReachStart() const;
  u32 getReachEnd() const;
  u32 getReachCategory(u32 id) const;
  u32 getReachMapID(u32 id) const;
  u32 getReachPlaceID(u32 id) const;
  u32 getTalkStart() const;
  u32 getTalkEnd() const;
  u32 getTalkMapID(u32 id) const;
  u32 getTalkNpcID(u32 id) const;
  u32 getTalkDummyGroup(u32 id) const;
  u32 getDummyGroupStart() const;
  u32 getDummyGroupEnd() const;
  u32 getDummyGroupNpcID1(u32 id) const;
  u32 getDummyGroupNpcID2(u32 id) const;
  u32 getDummyGroupNpcID3(u32 id) const;
  u32 getDummyGroupNpcID4(u32 id) const;
  u32 getDummyGroupNpcID5(u32 id) const;
  u32 getDummyGroupNpcID6(u32 id) const;
  u32 getDummyGroupNpcID7(u32 id) const;
  u32 getDummyGroupNpcID8(u32 id) const;
  u32 getDummyGroupNpcID(u32 id, u32 index) const;
  u32 getGimmickStart() const;
  u32 getGimmickEnd() const;
  u32 getGimmickMapID(u32 id) const;
  u32 getGimmickDoorGimmickID(u32 id) const;
  u32 getGimmickElevatorGimmickID(u32 id) const;
  u32 getGimmickJumpGimmickID(u32 id) const;
  u32 getGimmickMapGimmickID(u32 id) const;
  u32 getGimmickMapGmkIconOff(u32 id) const;
  u32 getGimmickWarpGimmickID(u32 id) const;
  u32 getGimmickSalvagePointID(u32 id) const;
  u32 getGimmickTboxPopID(u32 id) const;
  u32 getGimmickEndCheck(u32 id) const;
  u32 getFieldSkillCountStart() const;
  u32 getFieldSkillCountEnd() const;
  u32 getFieldSkillCountFieldSkillID(u32 id) const;
  u32 getFieldSkillCountCount(u32 id) const;
  u32 getRequestBladeStart() const;
  u32 getRequestBladeEnd() const;
  u32 getRequestBladeRequestCategory(u32 id) const;
  u32 getRequestBladeRequestAtr(u32 id) const;
  u32 getRequestBladeRequestPerformance(u32 id) const;
  u32 getRequestBladeRequestRace(u32 id) const;
  u32 getRequestBladeRequestGender(u32 id) const;
  u32 getRequestBladeRequestArts(u32 id) const;
  u32 getRequestBladeRequestArtsLevel(u32 id) const;
  u32 getRequestBladeRequestFSkill(u32 id) const;
  u32 getRequestBladeRequestFSLevel(u32 id) const;
  u32 getRequestBladeRequestNumber(u32 id) const;
  u32 getConditionStart() const;
  u32 getConditionEnd() const;
  u32 getConditionConditionID(u32 id) const;
  u32 getConditionMapID(u32 id) const;
  u32 getConditionNpcID(u32 id) const;
  u32 getAchievementStart() const;
  u32 getAchievementEnd() const;
  u32 getAchievementStatsID(u32 id) const;
  u32 getAchievementCount(u32 id) const;
  const char *getAchievementDebugName(u32 id) const;
  u32 getHintsStart() const;
  u32 getHintsEnd() const;
  u32 getHintsMainChar1(u32 id) const;
  u32 getHintsMainChar2(u32 id) const;
  u32 getHintsMainChar3(u32 id) const;
  u32 getHintsMainChar4(u32 id) const;
  u32 getHintsFSkillID1(u32 id) const;
  u32 getHintsFSkillID2(u32 id) const;
  u32 getHintsFSkillID3(u32 id) const;
  u32 getHintsClientNpc(u32 id) const;
  u32 getHintsZoneID(u32 id) const;
  u32 getHintsMainChar(u32 id, u32 index) const;
  u32 getHintsFSkillID(u32 id, u32 index) const;
  u32 getEventStart() const;
  u32 getEventEnd() const;
  u32 getEventEventID(u32 id) const;
  u32 getRewardStart() const;
  u32 getRewardEnd() const;
  u32 getRewardGold(u32 id) const;
  u32 getRewardEXP(u32 id) const;
  u32 getRewardSp(u32 id) const;
  u32 getRewardCoin(u32 id) const;
  u32 getRewardDevelopZone(u32 id) const;
  u32 getRewardDevelopPoint(u32 id) const;
  u32 getRewardTrustPoint(u32 id) const;
  u32 getRewardMercenariesPoint(u32 id) const;
  u32 getRewardIdeaCategory(u32 id) const;
  u32 getRewardIdeaValue(u32 id) const;
  u32 getRewardItemID1(u32 id) const;
  u32 getRewardItemNumber1(u32 id) const;
  u32 getRewardItemID2(u32 id) const;
  u32 getRewardItemNumber2(u32 id) const;
  u32 getRewardItemID3(u32 id) const;
  u32 getRewardItemNumber3(u32 id) const;
  u32 getRewardItemID4(u32 id) const;
  u32 getRewardItemNumber4(u32 id) const;
  u32 getRewardItemID(u32 id, u32 index) const;
  u32 getRewardItemNumber(u32 id, u32 index) const;
  u32 getFLD_AchievementSetStart() const;
  u32 getFLD_AchievementSetEnd() const;
  u32 getFLD_AchievementSetCategory(u32 id) const;
  u32 getFLD_AchievementSetAbilityLevel(u32 id) const;
  u32 getFLD_AchievementSetAchievementID1(u32 id) const;
  u32 getFLD_AchievementSetAchievementID2(u32 id) const;
  u32 getFLD_AchievementSetAchievementID3(u32 id) const;
  u32 getFLD_AchievementSetAchievementID4(u32 id) const;
  u32 getFLD_AchievementSetAchievementID5(u32 id) const;
  u32 getFLD_AchievementSetAchievementID(u32 id, u32 index) const;
  u32 getFLD_AchievementListStart() const;
  u32 getFLD_AchievementListEnd() const;
  u32 getFLD_AchievementListTitle(u32 id) const;
  u32 getFLD_AchievementListCategory(u32 id) const;
  u32 getFLD_AchievementListIcon(u32 id) const;
  u32 getFLD_AchievementListTask(u32 id) const;
  u32 getFLD_AchievementListVoiceCategory(u32 id) const;
  u32 getFLD_AchievementListAfterVoice(u32 id) const;
  u32 getFLD_AchievementListDifficulty(u32 id) const;
  u32 getFLD_AchievementListIdeaCategory(u32 id) const;
  u32 getFLD_AchievementListIdeaValue(u32 id) const;
  u32 getFLD_MercenariesConfigStart() const;
  u32 getFLD_MercenariesConfigEnd() const;
  u32 getFLD_MercenariesConfigValue(u32 id) const;
  u32 getFLD_MercenariesMissionStart() const;
  u32 getFLD_MercenariesMissionEnd() const;
  u32 getFLD_MercenariesMissionQuestID(u32 id) const;
  u32 getFLD_MercenariesMissionCategory(u32 id) const;
  u32 getFLD_MercenariesMissionRequestPerformance(u32 id) const;
  u32 getFLD_MercenariesMissionRepeatable(u32 id) const;
  u32 getFLD_MercenariesMissionAutoStart(u32 id) const;
  u32 getFLD_FieldSkillListStart() const;
  u32 getFLD_FieldSkillListEnd() const;
  u32 getFLD_FieldSkillListName(u32 id) const;
  u32 getFLD_FieldSkillListCaption(u32 id) const;
  u32 getFLD_FieldSkillListType(u32 id) const;
  u32 getFLD_FieldSkillListRandomID(u32 id) const;
  u32 getFLD_FieldSkillListMinLevel(u32 id) const;
  u32 getFLD_FieldSkillListMaxLevel(u32 id) const;
  u32 getFLD_FieldSkillListCategory(u32 id) const;
  u32 getFLD_FieldSkillListRarity(u32 id) const;
  u32 getFLD_FieldSkillListIcon(u32 id) const;
  u32 getFLD_FieldSkillListVoiceCategory(u32 id) const;
  u32 getFLD_FieldSkillListAttirbute(u32 id) const;
  u32 getFLD_FieldSkillSettingStart() const;
  u32 getFLD_FieldSkillSettingEnd() const;
  u32 getFLD_FieldSkillSettingName(u32 id) const;
  u32 getFLD_FieldSkillSettingFieldSkillID1(u32 id) const;
  u32 getFLD_FieldSkillSettingFieldSkillLevel1(u32 id) const;
  u32 getFLD_FieldSkillSettingFieldSkillID2(u32 id) const;
  u32 getFLD_FieldSkillSettingFieldSkillLevel2(u32 id) const;
  u32 getFLD_FieldSkillSettingSuccessVoiceCategory(u32 id) const;
  u32 getFLD_FieldSkillSettingMissVoiceCategory(u32 id) const;
  u32 getFLD_FieldSkillSettingFieldSkillID(u32 id, u32 index) const;
  u32 getFLD_FieldSkillSettingFieldSkillLevel(u32 id, u32 index) const;
  u32 getFLD_FieldSkillRandomStart() const;
  u32 getFLD_FieldSkillRandomEnd() const;
  u32 getFLD_FieldSkillRandomLevel1Chance(u32 id) const;
  u32 getFLD_FieldSkillRandomLevel2Chance(u32 id) const;
  u32 getFLD_FieldSkillRandomLevel3Chance(u32 id) const;
  u32 getFLD_FieldSkillRandomLevelChance(u32 id, u32 index) const;
  u32 getFLD_DevelopmentLevelStart() const;
  u32 getFLD_DevelopmentLevelEnd() const;
  u32 getFLD_DevelopmentLevelValue(u32 level) const;

  QuestListAcc();
  void clear();
  ~QuestListAcc();
  static QuestListAcc *get();
  QuestID getQuestID(u32 index) const;
  bool getQuestListByIndex(CBdatWrapper *&fp, u16 &id, u32 index) const;
  u16 getPurposeID(u32 index) const;
  bool getTaskInfoByIndex(CBdatWrapper *&fp, u16 &purpose, u32 index) const;
  void getQuestInfo(QIDXINFO &info) const;
  u32 getQuestListCount(QTYPE type) const;
  const QuestListCategory *getCategory(QTYPE type) const;
  const QuestTaskCategory *getTaskCategory(QTYPE type) const;
  qlist_iterator begin(QTYPE type) const;
  qlist_iterator end(QTYPE type) const;
  tlist_iterator beginTask(QTYPE type) const;
  tlist_iterator endTask(QTYPE type) const;
  void addListCategory(u16 id, u32 type, CBdatWrapper *fp);
  void addTaskCategory(u16 purpose, u32 type, CBdatWrapper *fp);
  void makeQuestTaskInfo();
  u32 getCollectUseFlagIndex(const QuestTaskParam &param) const;
  u32 getCollectUseFlagIndexNewVersion(const QuestTaskParam &param) const;
  u32 getCollectUseFlagIndexOldVersion(const QuestTaskParam &param) const;
  void dispCapacityQuestList();
  void dispCapacityQuestTask();
  void rebuild();
  u32 getQuestIdx(QuestID quest) const;
  u32 getTaskFlag(u32 purpose, u32 taskIndex) const;

private:
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // In clear (0x71002cc980), direct resets or one shared array/count helper give 212 instructions but move category stores before memset.
  // Grouping each array with its count instead changes the address calculations in addListCategory (0x71002cd458) and addTaskCategory (0x71002cd5b4).
  void clearListIndices();
  void clearTaskIndices();

  QuestListCategory unknown00[QTYPE_COUNT];                // Inferred role: list categories; original member name unknown.
  u32 unknown17c40[QUEST_UNKNOWN_16000];                   // Inferred role: list indices; original member name unknown.
  u32 unknown27640;                                        // Inferred role: list count; original member name unknown.
  QuestTaskCategory unknown27648[QTYPE_COUNT];             // Inferred role: task categories; original member name unknown.
  u32 unknown33708[QUEST_UNKNOWN_16000];                   // Inferred role: task indices; original member name unknown.
  u32 unknown43108;                                        // Inferred role: task count; original member name unknown.
  u16 unknown4310c[QUEST_UNKNOWN_16000 * QUEST_UNKNOWN_4]; // Inferred role: collect flag indices; original member name unknown.
  mm::mtl::FixedVector<u16, 0x400> unknown62510;           // Inferred role: collect flags; original member name unknown.

  friend struct QuestListAccLayout;
};

struct QuestListAccLayout {
  static_assert(offsetof(QuestListAcc, unknown17c40) == 0x17c40, "");
  static_assert(offsetof(QuestListAcc, unknown27640) == 0x27640, "");
  static_assert(offsetof(QuestListAcc, unknown27648) == 0x27648, "");
  static_assert(offsetof(QuestListAcc, unknown33708) == 0x33708, "");
  static_assert(offsetof(QuestListAcc, unknown43108) == 0x43108, "");
  static_assert(offsetof(QuestListAcc, unknown4310c) == 0x4310c, "");
  static_assert(offsetof(QuestListAcc, unknown62510) == 0x62510, "");
  static_assert(sizeof(QuestListAcc) == 0x62d18, "");
};

class GfBdatQuest : public mm::mtl::PtrSingleton<GfBdatQuest>, public IDataBdat {
public:
  GfBdatQuest();
  virtual ~GfBdatQuest();
  void destroyFP();
  void createFP();
  void bdatRefresh() override;

private:
  CBdatWrapper *unknown10;      // Inferred role: fld quest list; original member name unknown.
  CBdatWrapper *unknown18;      // Inferred role: fld quest list normal; original member name unknown.
  CBdatWrapper *unknown20;      // Inferred role: fld quest list mini; original member name unknown.
  CBdatWrapper *unknown28;      // Inferred role: fld quest list mercenaries; original member name unknown.
  CBdatWrapper *unknown30;      // Inferred role: fld quest list achievement; original member name unknown.
  CBdatWrapper *unknown38;      // Inferred role: fld quest list blade; original member name unknown.
  CBdatWrapper *unknown40;      // Inferred role: fld quest collect; original member name unknown.
  CBdatWrapper *unknown48;      // Inferred role: fld quest task; original member name unknown.
  CBdatWrapper *unknown50;      // Inferred role: fld quest task normal; original member name unknown.
  CBdatWrapper *unknown58;      // Inferred role: fld quest task mini; original member name unknown.
  CBdatWrapper *unknown60;      // Inferred role: fld quest task mercenaries; original member name unknown.
  CBdatWrapper *unknown68;      // Inferred role: fld quest task achievement; original member name unknown.
  CBdatWrapper *unknown70;      // Inferred role: fld quest task blade; original member name unknown.
  CBdatWrapper *unknown78;      // Inferred role: fld quest battle; original member name unknown.
  CBdatWrapper *unknown80;      // Inferred role: fld request item set; original member name unknown.
  CBdatWrapper *unknown88;      // Inferred role: fld quest use; original member name unknown.
  CBdatWrapper *unknown90;      // Inferred role: fld quest reach; original member name unknown.
  CBdatWrapper *unknown98;      // Inferred role: fld quest talk; original member name unknown.
  CBdatWrapper *unknowna0;      // Inferred role: fld quest talk dummy group; original member name unknown.
  CBdatWrapper *unknowna8;      // Inferred role: fld quest gimmick; original member name unknown.
  CBdatWrapper *unknownb0;      // Inferred role: fld quest field skill count; original member name unknown.
  CBdatWrapper *unknownb8;      // Inferred role: fld request blade; original member name unknown.
  CBdatWrapper *unknownc0;      // Inferred role: fld quest condition; original member name unknown.
  CBdatWrapper *unknownc8;      // Inferred role: fld quest hints; original member name unknown.
  CBdatWrapper *unknownd0;      // Inferred role: fld quest event; original member name unknown.
  CBdatWrapper *unknownd8;      // Inferred role: fld quest reward; original member name unknown.
  CBdatWrapper *unknowne0;      // Inferred role: fld quest reward random; original member name unknown.
  CBdatWrapper *unknowne8;      // Inferred role: fld achievement; original member name unknown.
  CBdatWrapper *unknownf0;      // Inferred role: fld achievement set; original member name unknown.
  CBdatWrapper *unknownf8;      // Inferred role: fld achievement list; original member name unknown.
  CBdatWrapper *unknown100;     // Inferred role: fld mercenaries config; original member name unknown.
  CBdatWrapper *unknown108;     // Inferred role: fld mercenaries mission; original member name unknown.
  CBdatWrapper *unknown110;     // Inferred role: fld field skill list; original member name unknown.
  CBdatWrapper *unknown118;     // Inferred role: fld field skill setting; original member name unknown.
  CBdatWrapper *unknown120;     // Inferred role: fld field skill random; original member name unknown.
  CBdatWrapper *unknown128;     // Inferred role: fld development level; original member name unknown.
  QuestListAcc *m_questListAcc; // Inferred role: quest list acc; original member name unknown.

  friend class GfQuestManager;
  friend class QuestListAcc;
  friend struct GfBdatQuestLayout;
};

struct GfBdatQuestLayout {
  static_assert(offsetof(GfBdatQuest, unknown10) == 0x10, "");
  static_assert(offsetof(GfBdatQuest, unknown78) == 0x78, "");
  static_assert(offsetof(GfBdatQuest, unknownd0) == 0xd0, "");
  static_assert(offsetof(GfBdatQuest, m_questListAcc) == 0x130, "");
};

} // namespace gf
