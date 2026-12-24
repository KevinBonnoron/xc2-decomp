#pragma once
#include <stddef.h>

#include "gf/field/gf_field_time.h"
#include "gf/game/quest/gf_quest_id.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace gf {

struct GfRequestBladeData {
  u32 unknown00; // Inferred role: type; original member name unknown.
  u32 unknown04; // Inferred role: target; original member name unknown.
  u32 unknown08; // Inferred role: level; original member name unknown.
  u32 unknown0c; // Inferred role: number; original member name unknown.
};

static_assert(sizeof(GfRequestBladeData) == 0x10, "");

constexpr u32 MERCENARIES_LEVEL_UNKNOWN_5 = 5; // Inferred role: mercenaries level max; original name unknown.

// Inferred role: save data mercenaries team; original type name unknown.
struct unknown120 {
  unknown120() : unknown00(), m_questID(), unknown10(0), unknown14(0), unknown18(0.0f), unknown1c(), unknown20(), _24(false) {}

  u16 unknown00[6];     // Inferred role: members; original member name unknown.
  QuestID m_questID;    // Inferred role: mission quest; original member name unknown.
  u32 unknown10;        // Inferred role: team id; original member name unknown.
  u32 unknown14;        // Inferred role: mission; original member name unknown.
  f32 unknown18;        // Inferred role: mission elapsed time; original member name unknown.
  ElapseTime unknown1c; // Inferred role: mission time; original member name unknown.
  ElapseTime unknown20; // Inferred role: mission time original; original member name unknown.
  bool _24;
};

static_assert(offsetof(unknown120, m_questID) == 0x0c, "");
static_assert(offsetof(unknown120, unknown10) == 0x10, "");
static_assert(offsetof(unknown120, unknown14) == 0x14, "");
static_assert(offsetof(unknown120, unknown1c) == 0x1c, "");
static_assert(offsetof(unknown120, unknown20) == 0x20, "");
static_assert(sizeof(unknown120) == 0x28, "");

// Inferred role: save data mercenaries preset; original type name unknown.
struct unknown121 {
  u16 unknown00[6]; // Inferred role: blades; original member name unknown.
};

static_assert(sizeof(unknown121) == 0x0c, "");

// Inferred role: save data mercenaries; original type name unknown.
struct unknown122 {
  unknown122() : m_preset(), unknowne0() {}

  mm::mtl::FixedVector<unknown120, 3> unknown00; // Inferred role: teams; original member name unknown.
  unknown121 m_preset[8];                        // Inferred role: presets; named after the game accessor gf::GfDataMercenaries::getPreset.
  // Inferred role: reserver slots, zero when free. Evidence: GfDataBlade::getEnableCountForCreateBlade (0x71002a15d8) counts the zero u16 of the
  // 0xe0 to 0x260 range, bounded by getReserverMax (at most 5 * 24 + 24 + 48 = 192 entries, the size of this range); original member name unknown.
  u16 unknowne0[192];
};

static_assert(offsetof(unknown122, m_preset) == 0x080, "");
static_assert(offsetof(unknown122, unknowne0) == 0x0e0, "");
static_assert(sizeof(unknown122) == 0x260, "");

class GfDataMercenaries {
public:
  static u32 getReserverMax();
  static u32 getReserverNum();
  static bool isReserverFill();
  static bool isTeamEnableDestroy(u32 teamID);
  static unknown122 *getSDataMercenaries();
  static u32 getLevel();
  static u32 getLevelMax();
  static void setLevel(u32 level);
  static u32 getPoint();
  static u32 getPointMax();
  static u32 getPointLimit();
  static void setPoint(u32 point);
  static u32 getTeamMax();
  static u32 getTeamNum();
  static void addTeam();
  static bool decTeamMissionTime(u32 teamID, f32 time);
  static bool getReserver(mm::mtl::FixedVector<u16, 422> &reservers);
  static bool isValidTeamID(u32 teamID);
  static unknown120 *getTeamByTeamID(u32 teamID);
  static u32 getTeamPower(u32 teamID);
  static u32 getTeamID(u32 blade);
  static u32 getMissionIdByBlade(u32 blade);
  static unknown120 *getTeamByIndex(u32 index);
  static unknown120 *getTeamByMissionID(u32 mission);
  static u32 getTeamIDByMissionID(u32 mission);
  static unknown120 *getTeamMember(u32 teamID);
  static int getTeamAnimalNum(u32 teamID);
  static int getTeamMaleNum(u32 teamID);
  static int getTeamFemaleNum(u32 teamID);
  static bool getTeamByZoneMissionWorking(mm::mtl::FixedVector<u16, 3> &teams, u32 zone);
  static u32 getMissionFlag(u32 mission);
  static u32 getMissionMapID(u32 mission);
  static bool getTeamByZoneMissionComplete(mm::mtl::FixedVector<u16, 3> &teams, u32 zone);
  static bool isTeamStateReward(u32 teamID);
  static void setMissionFlag(u32 mission, u32 missionFlag);
  static bool isMissionCompleteFlag(u32 mission);
  static void setMissionCompleteFlag(u32 mission);
  static u32 getRequestPerformance(u32 mission);
  static u32 getTeamMissionTime(u32 teamID, u32 mission);
  static u32 getFieldSkill(u32 mission, u32 index);
  static f32 getMissionPerformanceRatio();
  static u32 getStartMissionID();
  static u32 getEndMissionID();
  static QuestID getMissionQuestID(u32 mission);
  static u32 getMissionPurposeID(u32 mission);
  static u32 getTeamMission(u32 teamID);
  static ElapseTime getTeamMissionTime(u32 teamID);
  static ElapseTime getTeamMissionTimeOriginal(u32 teamID);
  static bool isTeamStateEmpty(u32 teamID);
  static bool isTeamStateExpedition(u32 teamID);
  static u32 getMissionTaskType(u32 mission, u32 index);
  static u32 getMissionTaskType(u32 mission);
  static u32 getMissionCategory(u32 mission);
  static u32 getMissionRewardID(u32 mission);
  static bool isOrderOnlyOne(u32 mission);
  static u32 getMissionZoneID(u32 mission);
  static bool isMissionOrderTeam(u32 mission);
  static bool isMissionOrderParty(u32 mission);
  static u32 getMissionByQuestID(QuestID quest);
  static bool isMissionComplete(u32 mission);
  static bool isEnableMissionBlade(u32 blade, u32 requestBlade);
  static u32 getTeamLeader(u32 teamID);
  static bool isEnableOrder(u32 mission);
  static bool isNewMission(u32 mission);
  static void clearNewMission(u32 mission);
  static u32 getFieldSkill1(u32 mission);
  static u32 getFieldSkill2(u32 mission);
  static u32 getFieldSkill3(u32 mission);
  static u32 getMissionTime(u32 mission);
  static bool getFieldSkill1Info(u8 *&bdat, u32 &textId, u32 mission);
  static bool getFieldSkill2Info(u8 *&bdat, u32 &textId, u32 mission);
  static bool getFieldSkill3Info(u8 *&bdat, u32 &textId, u32 mission);
  static bool getFieldSkillInfo(u8 *&bdat, u32 &textId, u32 mission, u32 index);
  static u32 getRewardAchievmentRatio();
  static bool getMsgTitleName(u8 *&bdat, u32 &textId, u32 mission);
  static bool getMsgZoneName(u8 *&bdat, u32 &textId, u32 mission);
  static bool getMsgSummaryName(u8 *&bdat, u32 &textId, u32 mission);
  static bool getMsgTaskName(u8 *&bdat, u32 &textId, u32 mission, u32 index);
  static bool getRequestBladeTextForDebug(mm::mtl::FixStr<128> &text, const GfRequestBladeData &requestBladeData);
  static bool isTeamMemberFill(u32 teamID);
  static bool isTeamMemberEmpty(u32 teamID);
  static bool getTeamNameByTeamIDForDebug(mm::mtl::FixStr<128> &name, u32 teamID);
  static u8 getTeamMemberNum(u32 teamID);
  static bool getRequestCondition(GfRequestBladeData &requestBladeData, u32 mission, u32 task);
  static void setFullEnableOrderMissionForDebug();
  static u32 getBladeWithLeader(u32 mission);
  static unknown121 *getPreset(u32 index);
};

} // namespace gf
