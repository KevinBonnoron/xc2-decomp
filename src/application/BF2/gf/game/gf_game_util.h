#pragma once
#include <stddef.h>

#include "gf/data/gf_data_map.h"
#include "gf/menu/gf_menu_field_skill.h"
#include "gmk/gmk_manager.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace mm {
struct Vec3;
struct Mat44;
namespace mtl {
template <typename T> class Vector;
} // namespace mtl
} // namespace mm

namespace gf {

enum {
  SCENARIO_UNKNOWN_7024 = 0x1b70, // Inferred role: scenario flag saika lens off; original name unknown.
};

struct GF_OBJ_HANDLE;
struct GfFieldLocator;
struct GfItem;
struct OwnerBonus;
struct SDataBlade;
struct SDataGame;

enum GAMELOG_PRIO {};

// Inferred role: driver skill level up result; original type name unknown.
enum unknown064 {
  unknown064_0, // Inferred role: ok; original name unknown.
  unknown064_1, // Inferred role: max level; original name unknown.
  unknown064_2, // Inferred role: invalid level; original name unknown.
  unknown064_3, // Inferred role: not enough point; original name unknown.
  unknown064_4, // Inferred role: locked; original name unknown.
};

class GfGameUtil {
public:
  struct ExecTurnCmdInfo {
    GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
    f32 unknown08;                  // Inferred role: target rotation; original member name unknown.
    f32 unknown0c;                  // Inferred role: turn time; original member name unknown.
    f32 unknown10;                  // Inferred role: turn speed; original member name unknown.
    f32 unknown14;                  // Role and original member name unknown.
  };

  struct UiEnemyStatusIconInfo {
    UiEnemyStatusIconInfo() : unknown00(false), unknown01(false) {}
    void create(GF_OBJ_HANDLE *handle);

    bool unknown00; // Inferred role: enemy detects the party (aggressive icon); original member name unknown.
    bool unknown01; // Inferred role: enemy is linked to others (link icon); original member name unknown.
  };

  struct UiActionWindowInfo {
    UiActionWindowInfo() : unknown00(nullptr), unknown08(-1) {}
    void create(GF_OBJ_HANDLE *handle);

    u8 *unknown00; // Inferred role: action window table (fld_actionwindow); original member name unknown.
    u32 unknown08; // Inferred role: action window message id; original member name unknown.
  };

  static bool isUiGfObjHandleValid(GF_OBJ_HANDLE *handle);
  static f32 getUiNameDist(GF_OBJ_HANDLE *handle);
  static bool isUiNameDistMatch(GF_OBJ_HANDLE *handle);
  static bool isUiInfoIconDistMatch(GF_OBJ_HANDLE *handle);
  static int getUiInfoIconBdatId(GF_OBJ_HANDLE *handle);
  static void findBladeSkillList(mm::mtl::FixedVector<GfMenuFieldSkill::BladeSkillInfo, 30> &list, u32 skill);
  static int getUiOffsetId(GF_OBJ_HANDLE *handle);
  static bool enterPlayerBattle(bool isStart, GF_OBJ_HANDLE *target, bool isForce);
  static bool evalSumFs(int condition, u32 option);
  static bool getNameMsId(u32 &nameId, GF_OBJ_HANDLE *handle);
  static u32 getFsLevelSum(u32 fieldSkill);
  static void changeStopLayer(GF_OBJ_HANDLE *handle, bool isStop);
  static void addMoney(int money);
  static void addExpBattle(u32 driver, u32 exp);
  static void addExpInn(u32 exp);
  static void addCoin(int coin);
  static void addEther(int ether);
  static void execLevelUp(u32 driver, u32 level);
  static void execLevelUpForDebug(u32 driver, u32 level);
  static void execDriverArtsLevelUp(u32 driver, u32 arts, u32 level);
  static unknown064 execDriverSkillLevelUp(u32 driver, u32 row, u32 level, bool isHidden);
  static unknown064 checkDriverSkillLevelUp(u32 driver, u32 row, u32 level, bool isHidden);
  static void addWp(u32 driver, u32 weaponType, int weaponPoint);
  static void addWpForReserve(int weaponPoint);
  static void addWpForObject(u32 driver, u32 weaponType, int weaponPoint);
  static void addSP(u32 driver, int skillPoint);
  static void addIdeaPoint(u32 driver, u32 idea, int point);
  static void setIdeaPointForDebug(u32 driver, u32 idea, int point);
  static void addDevelopPoint(u32 nation, u32 point);
  static void execDevelopLevelUp();
  static void setDevelopLevelForDebug(u32 nation, u32 level);
  static u32 getTrustRank(u32 blade);
  static void addTrustRankForKizunaRing(u32 blade);
  static void addTrustPoint(u32 blade, u32 trustPoint);
  static void setTrustPointForDebug(u32 blade, u32 trustPoint);
  static void setAchievementReleaseLevel(u32 blade, u32 line, u32 level);
  static void setDispByGmkType(gmk::GmkType type, bool isDisp);
  static void setDispByGmkTypeAndBdatId(gmk::GmkType type, int bdatId, bool isDisp);
  static void setDispByGmkTypeAndGmkIdx(gmk::GmkType type, u32 index, bool isDisp);
  static bool collectGfObjHandleByGmkType(mm::mtl::FixedList<GF_OBJ_HANDLE *, 1024> &handles, gmk::GmkType type);
  static void clearEnemyRepopCounter(int enemy);
  static int getAntiBladeAreaBdatId();
  static bool getGmkTargetPointPos(mm::Vec3 &position, u32 gimmick);
  static bool findNpcMat44(mm::Mat44 &matrix, int bdatId);
  static bool getGmkTargetPointPos(mm::Vec3 &position, GF_OBJ_HANDLE *handle);
  static bool incEnemySuppress(u32 enemy);
  static bool isEnableDeleteObject(GF_OBJ_HANDLE *handle);
  static u32 getFormationPlayerID(GF_OBJ_HANDLE *handle);
  static u32 setFormationParam(GF_OBJ_HANDLE *handle);
  static void resetFormationParam(GF_OBJ_HANDLE *handle);
  static void setHp(GF_OBJ_HANDLE *handle, u32 hp);
  static void debugHpRatio(GF_OBJ_HANDLE *handle, f32 ratio);
  static void debugHpZero(GF_OBJ_HANDLE *handle);
  static void debugFallDead(GF_OBJ_HANDLE *handle);
  static void setEnterbattleEnemyForDebug();
  static bool isDriverRide(GF_OBJ_HANDLE *handle);
  static bool isSceneRide();
  static const char *getBladeModel(u32 blade, bool isDefault);
  static bool isCondBladeModel(u32 blade);
  static const char *getBladeMotion(u32 blade, bool isDefault);
  static const char *getDriverModel(u32 driver);
  static bool isCondDriverModel(u32 driver);
  static const char *getSalvageDriverModel(u32 driver);
  static u32 getNowHp(GF_OBJ_HANDLE *handle, u32 objectType, u32 id);
  static u32 getMaxHp(GF_OBJ_HANDLE *handle, u32 objectType, u32 id);
  static bool getNowHpForUi(GF_OBJ_HANDLE *handle, u32 *hp);
  static bool getMaxHpForUi(GF_OBJ_HANDLE *handle, u32 *maxHp);
  static void incGameClearCount();
  static void refreshEnhanceState(u32 driver);
  static void makeWeaponStateIdle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isBattle);
  static void makeWeaponStateIdle(mm::mtl::FixStr<32> &state, u32 driver, bool isBattle);
  static void makeWeaponStateStartBattle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle);
  static void makeStateIdle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isBattle);
  static void makeStateIdleByBlade(mm::mtl::FixStr<32> &state, u32 blade, bool isBattle);
  static void makeWeaponCommandBattle(mm::mtl::FixStr<32> &command, GF_OBJ_HANDLE *handle, bool isStart, bool isMotion);
  static void makeWeaponCommandBattle(mm::mtl::FixStr<32> &command, u32 driver, bool isStart, bool isMotion);
  static void makeWeaponRecieveStateForUiModel(mm::mtl::FixStr<32> &state, u32 weaponType);
  static u32 getKizunaLink(u32 blade);
  static void flushProperty(GF_OBJ_HANDLE *handle);
  static bool isPointSavable(const mm::Vec3 &position);
  static void makeCommandBattle(mm::mtl::FixStr<32> &command, bool isStart);
  static void makeStateBattle(mm::mtl::FixStr<32> &state, GF_OBJ_HANDLE *handle, bool isStart);
  static void makeStateBattleByBlade(mm::mtl::FixStr<32> &state, u32 blade, bool isStart);
  static void getOwnerBonus(OwnerBonus &ownerBonus);
  static void requestFieldDamage(GF_OBJ_HANDLE *handle);
  static void changeObjAttribute(GF_OBJ_HANDLE *handle, u32 attribute);
  static u32 getObjAttribute(GF_OBJ_HANDLE *handle);
  static void addInGameLog(GAMELOG_PRIO priority, const char *format, ...);
  static void setBladeSelect(GF_OBJ_HANDLE *handle, int slot);
  static GF_OBJ_HANDLE *getDebugPickObj();
  static void startWire(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, f32 time);
  static void startWireWithClose(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, f32 time, f32 closeTime, f32 closeDistance);
  static void startWireWithBone(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target, const char *bone, f32 time);
  static void endWire(GF_OBJ_HANDLE *handle, f32 time);
  static void setGameObjWait(GF_OBJ_HANDLE *handle, bool isWait);
  static bool isGameObjWait(GF_OBJ_HANDLE *handle);
  static bool isPlayVoice(GF_OBJ_HANDLE *handle);
  static void levelupForEnemy(GF_OBJ_HANDLE *handle, u32 addLevel);
  static void setTransformPreEnemy(GF_OBJ_HANDLE *handle, const mm::Vec3 &position, const mm::Vec3 &rotation);
  static bool isDispWorldMap(u32 map);
  static u32 getBladeOnBookedItem(u32 blade);
  static bool execActivateUnuseForBlade(u32 blade, bool isRelease);
  static bool execBoosterAddForReleaseBlade(mm::mtl::FixedVector<GfItem, 1024> &items, u32 blade);
  static bool execActivateMercenaryTeamForBlade(u32 blade);
  static bool execActivateReserverForBlade(u32 blade);
  static void execEquipMercenariesBlade(u32 driver, u32 blade);
  static u32 execAddRareBlade(const SDataBlade &dataBlade);
  static void setWatchedEvent(u32 event);
  static u32 execAddCommonBlade(const SDataBlade &dataBlade);
  static void changeAlphaBelonging(GF_OBJ_HANDLE *handle, u32 belonging, f32 alpha, f32 time);
  static bool hasBelonging(GF_OBJ_HANDLE *handle, u32 belonging);
  static bool execTurnCmd(const ExecTurnCmdInfo &info);
  static bool isTurnEnd(GF_OBJ_HANDLE *handle);
  static void disposeTurnEnd(GF_OBJ_HANDLE *handle);
  static void execAddDevelopPointArcadia2Iyasaki();
  static void addTrusuPointByLastKizunaTalk();
  static void dispRexCrystal(GF_OBJ_HANDLE *handle, bool isDisp);
  static void dispHomuraCrystal(GF_OBJ_HANDLE *handle, bool isDisp);
  static void dispMetsuCrystal(GF_OBJ_HANDLE *handle, bool isDisp);
  static void setSaikaLensOff(GF_OBJ_HANDLE *handle);
  static void setSaikaLensOff();
  static bool isDummyBlade(GF_OBJ_HANDLE *handle);
  static GF_OBJ_HANDLE *getWeaponOwner(GF_OBJ_HANDLE *handle);
  static GF_OBJ_HANDLE *getDriverWeaponRight(GF_OBJ_HANDLE *handle);
  static GF_OBJ_HANDLE *getDriverWeaponLeft(GF_OBJ_HANDLE *handle);
  static void setKosmosArts3EnableBothWeapon(GF_OBJ_HANDLE *handle, bool isEnable);
  static bool isHomuraHoodStyle();
  static bool isTrueRex();
  static bool isDriverEquipBlade(u32 driver, u32 blade);
  static GF_OBJ_HANDLE *getJijiHandle();
  static void changeHikariCurrent(bool hikariCurrent);
  static u32 getObjNumberByEnArrangeId(u32 arrange);
  static void setMaxPartyGauge();
  static GF_OBJ_HANDLE *getBlade(GF_OBJ_HANDLE *handle);
  static void setupNewGameParam(const SDataGame &dataGame);
  static bool getDriverAcceList(mm::mtl::FixedVector<u16, 16> &drivers);
  static void collectOrderableLocators(mm::mtl::Vector<GfFieldLocator> &locators);
  static bool isDispRexCrystal();
  static bool isDispHomuraCrystal();
  static bool isDispMetsuCrystal();
  static void execEquipDriverDefaultAcce(u32 driver);
  static void execDriverDead(u32 driver);
  static void setPartyChange10010();
  static void setPartyChange10020();
  static bool isBladeInVillage(u32 blade);
  static bool setupSaveAchievementPopup(u32 blade, u32 achievement, u32 level);
  static void execSaveAchievementPopup(u32 blade);
};

static_assert(offsetof(GfGameUtil::UiEnemyStatusIconInfo, unknown01) == 0x01, "");
static_assert(sizeof(GfGameUtil::UiEnemyStatusIconInfo) == 0x02, "");
static_assert(offsetof(GfGameUtil::UiActionWindowInfo, unknown08) == 0x08, "");
static_assert(sizeof(GfGameUtil::UiActionWindowInfo) == 0x10, "");

class GfGameUtilCloudSea {
public:
  static bool isEnableChangeInn();
  static void setInnCloudSea(CLOUD_SEA cloudSea);
  static CLOUD_SEA getCloudSea();
};

class GfGameUtilNanakoori {
public:
  static bool checkCompleteMission(u32 mission, u32 flag);
  static bool calcLevelAndFan();
};

} // namespace gf
