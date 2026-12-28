#pragma once
#include <stddef.h>
#include <string.h>

#include "gf/data/gf_data_idea.h"
#include "gf/data/gf_item_handle.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace gf {

class GfInitParamDriver;
struct SDataGame;

constexpr u32 DRIVER_UNKNOWN_99 = 99;    // Inferred role: driver level max; original name unknown.
constexpr u32 DRIVER_ARTS_UNKNOWN_5 = 5; // Inferred role: driver arts level max; original name unknown.
constexpr u32 SET_UNKNOWN_5 = 5;         // Inferred role: set blade num max; original name unknown.
constexpr u32 POUCH_UNKNOWN_3 = 3;       // Inferred role: pouch count; original name unknown.

// Inferred role: save data driver weapon; original type name unknown.
struct unknown114 {
  unknown114() : unknown00(), m_wp(0), unknown10(0) {}

  mm::mtl::FixedArray<u32, 3> unknown00; // Inferred role: slot arts; original member name unknown.
  u32 m_wp;                              // Inferred role: wp; named after the game accessor gf::GfDataDriverArts::getWp.
  u32 unknown10;                         // Inferred role: total wp; original member name unknown.
};

// Inferred role: save data driver accessory; original type name unknown.
struct unknown115 {
  unknown115() : m_equipAcce(0) { m_equipAcceHandle = GfItemHandle(0); }

  GfItemHandle m_equipAcceHandle; // Inferred role: handle; named after the game accessor gf::GfDataDriver::getEquipAcceHandle.
  u16 m_equipAcce;                // Inferred role: item; named after the game accessor gf::GfDataDriver::getEquipAcce.
  u8 _06[0x08 - 0x06];
};

struct SDataPouch {
  SDataPouch() {
    unknown04 = 0;
    unknown00 = 0.0f;
    _06 = 0;
  }

  f32 unknown00; // Inferred role: time; original member name unknown.
  u16 unknown04; // Inferred role: item; original member name unknown.
  u8 _06;
  u8 _07; // Declared so that a copy takes all 8 bytes, as the game does (GfPouchUtil::execOpen).
};

// Evidence: gf::GfDataBlade::getPouchEnhanceFavorite (0x71002a5f64) fills the 12-byte elements of a mm::mtl::FixedVector<gf::EnhanceFavorite, 64> with a float 1.0 at 0x0 and three halfwords at 0x4,
// 0x6 and 0x8; gf::GfDataDriver::getPouchEnhanceFavorite (0x71002ab918) fills the float and the halfwords at 0x4 and 0x6 of the same elements.
struct EnhanceFavorite {
  f32 unknown00; // Inferred role: rate, 1.0 when listed; original member name unknown.
  u16 unknown04; // Inferred role: favorite type of the item; original member name unknown.
  u16 unknown06; // Inferred role: favorite state for the driver (2 item, 1 category); original member name unknown.
  u16 unknown08; // Inferred role: favorite state for the blade (2 item, 1 category); original member name unknown.
  u8 _0a[0x0c - 0x0a];
};

static_assert(offsetof(EnhanceFavorite, unknown04) == 0x04, "");
static_assert(offsetof(EnhanceFavorite, unknown06) == 0x06, "");
static_assert(offsetof(EnhanceFavorite, unknown08) == 0x08, "");
static_assert(sizeof(EnhanceFavorite) == 0x0c, "");

// Inferred role: save data driver skill row; original type name unknown.
struct unknown116 {
  u16 unknown00[3]; // Inferred role: skills; original member name unknown.
  u16 unknown06;    // Inferred role: row index, set by GfDataDriver::setupSDataDriver; original member name unknown.
  u16 unknown08;    // Inferred role: level; original member name unknown.
};

static_assert(offsetof(unknown116, unknown08) == 0x08, "");
static_assert(sizeof(unknown116) == 0x0a, "");

struct SDataDriver {
  SDataDriver()
      : m_idea(), m_dataType(0), unknown22(0), m_bladeSet(-1), unknown30(), unknown62(), m_level(1), unknown96(100), unknown98(0), unknown9a(0), unknown9c(0), unknown9e(0), unknowna0(0), unknowna2(0),
        unknowna4(0), unknowna6(0), unknowna7(0), unknowna8(), m_exp(0), m_battleExp(0), m_skillPoint(0), unknownbc(0), unknown570(0), unknown571(0), unknown572(0), unknown573(0), unknown59c() {
    m_pouchData[0]._06 = 1;
    unknown59c.clear();
    unknownc0.assign(unknown114());
    memset(unknown2f0, 0, sizeof(unknown2f0));
    for (int i = 0; i < unknown26.size(); i++) {
      unknown26[i] = 0;
      unknown30[i] = unknown116();
      unknown62[i] = unknown116();
    }
  }

  SDataIdea m_idea;                               // Inferred role: idea; named after the game accessor gf::DataObjDriver::getIdea.
  u16 m_dataType;                                 // Inferred role: activate; named after the game accessor gf::DataObjDriver::getDataType.
  u16 unknown22;                                  // Inferred role: id; original member name unknown.
  s16 m_bladeSet;                                 // Inferred role: blade set; named after the game accessor gf::GfDataDriver::getBladeSet.
  mm::mtl::FixedArray<u16, 5> unknown26;          // Inferred role: blades; original member name unknown.
  mm::mtl::FixedArray<unknown116, 5> unknown30;   // Inferred role: skill rows; original member name unknown.
  mm::mtl::FixedArray<unknown116, 5> unknown62;   // Inferred role: hidden skill rows; original member name unknown.
  u16 m_level;                                    // Inferred role: level; named after the game accessor gf::GfDataDriver::getLevel.
  u16 unknown96;                                  // Inferred role: hp max; original member name unknown.
  u16 unknown98;                                  // Inferred role: strength; original member name unknown.
  u16 unknown9a;                                  // Inferred role: power ether; original member name unknown.
  u16 unknown9c;                                  // Inferred role: dex; original member name unknown.
  u16 unknown9e;                                  // Inferred role: agility; original member name unknown.
  u16 unknowna0;                                  // Inferred role: luck; original member name unknown.
  u16 unknowna2;                                  // Inferred role: p armor; original member name unknown.
  u16 unknowna4;                                  // Inferred role: e armor; original member name unknown.
  u8 unknowna6;                                   // Inferred role: critical rate; original member name unknown.
  u8 unknowna7;                                   // Inferred role: guard rate; original member name unknown.
  u32 unknowna8[2];                               // Inferred role: zeroed by the constructor; original member name unknown.
  u32 m_exp;                                      // Inferred role: exp; named after the game accessor gf::GfDataDriver::getExp.
  u32 m_battleExp;                                // Inferred role: battle exp; named after the game accessor gf::GfDataDriver::getBattleExp.
  u32 m_skillPoint;                               // Inferred role: skill point; named after the game accessor gf::GfDataDriver::getSkillPoint.
  u32 unknownbc;                                  // Inferred role: total skill point; original member name unknown.
  mm::mtl::FixedArray<unknown114, 28> unknownc0;  // Inferred role: weapons; original member name unknown.
  u8 unknown2f0[0x570 - 0x2f0];                   // Inferred role: arts level; original member name unknown.
  u8 unknown570;                                  // Inferred role: scenario mask; original member name unknown.
  u8 unknown571;                                  // Inferred role: attached party; original member name unknown.
  u8 unknown572;                                  // Inferred role: equip default acce; original member name unknown.
  u8 unknown573;                                  // Inferred role: kizunaring complete flags, set by GfDataDriver::setKizunaringComplete; original member name unknown.
  mm::mtl::FixedArray<unknown115, 2> unknown574;  // Inferred role: accessories; original member name unknown.
  mm::mtl::FixedArray<SDataPouch, 3> m_pouchData; // Inferred role: pouches; named after the game accessor gf::GfDataDriver::getPouchData.
  mm::mtl::unknown027<28> unknown59c;             // Inferred role: activate weapon types; original member name unknown.
};

enum ActivateType {
  ACTIVATE_TYPE_UNKNOWN_0, // Inferred role: activate type unuse; original name unknown.
  ACTIVATE_TYPE_UNKNOWN_1, // Inferred role: activate type reserver; original name unknown.
  ACTIVATE_TYPE_UNKNOWN_2, // Inferred role: activate type party; original name unknown.
  ACTIVATE_TYPE_UNKNOWN_3, // Inferred role: activate type mercenary team; original name unknown.
};

enum DBSLOT {
  DBSLOT_UNKNOWN_0, // Inferred role: death blow slot 0; original name unknown.
  DBSLOT_UNKNOWN_1, // Inferred role: death blow slot 1; original name unknown.
  DBSLOT_UNKNOWN_2, // Inferred role: death blow slot 2; original name unknown.
};
enum FAVORITE {
  FAVORITE_UNKNOWN_0, // Inferred role: favorite category 0; original name unknown.
  FAVORITE_UNKNOWN_1, // Inferred role: favorite category 1; original name unknown.
  FAVORITE_UNKNOWN_2, // Inferred role: favorite item 0; original name unknown.
  FAVORITE_UNKNOWN_3, // Inferred role: favorite item 1; original name unknown.
};

static_assert(sizeof(unknown114) == 0x14, "");
static_assert(sizeof(unknown115) == 0x08, "");
static_assert(offsetof(SDataDriver, m_idea) == 0x000, "");
static_assert(offsetof(SDataDriver, m_dataType) == 0x020, "");
static_assert(offsetof(SDataDriver, unknown22) == 0x022, "");
static_assert(offsetof(SDataDriver, m_bladeSet) == 0x024, "");
static_assert(offsetof(SDataDriver, unknown26) == 0x026, "");
static_assert(offsetof(SDataDriver, unknown30) == 0x030, "");
static_assert(offsetof(SDataDriver, unknown62) == 0x062, "");
static_assert(offsetof(SDataDriver, m_level) == 0x094, "");
static_assert(offsetof(SDataDriver, unknown96) == 0x096, "");
static_assert(offsetof(SDataDriver, unknowna0) == 0x0a0, "");
static_assert(offsetof(SDataDriver, unknowna2) == 0x0a2, "");
static_assert(offsetof(SDataDriver, unknowna4) == 0x0a4, "");
static_assert(offsetof(SDataDriver, unknowna6) == 0x0a6, "");
static_assert(offsetof(SDataDriver, unknowna7) == 0x0a7, "");
static_assert(offsetof(SDataDriver, m_exp) == 0x0b0, "");
static_assert(offsetof(SDataDriver, m_battleExp) == 0x0b4, "");
static_assert(offsetof(SDataDriver, m_skillPoint) == 0x0b8, "");
static_assert(offsetof(SDataDriver, unknownbc) == 0x0bc, "");
static_assert(offsetof(SDataDriver, unknownc0) == 0x0c0, "");
static_assert(offsetof(SDataDriver, unknown2f0) == 0x2f0, "");
static_assert(offsetof(SDataDriver, unknown570) == 0x570, "");
static_assert(offsetof(SDataDriver, unknown571) == 0x571, "");
static_assert(offsetof(SDataDriver, unknown572) == 0x572, "");
static_assert(offsetof(SDataDriver, unknown573) == 0x573, "");
static_assert(offsetof(SDataDriver, unknown574) == 0x574, "");
static_assert(offsetof(SDataDriver, m_pouchData) == 0x584, "");
static_assert(offsetof(SDataDriver, unknown59c) == 0x59c, "");
static_assert(sizeof(SDataPouch) == 0x08, "");
static_assert(sizeof(SDataDriver) == 0x5a0, "");

class GfDataDriver {
public:
  static SDataDriver &getSDataDriver(u32 driver);
  static void initSaveData(SDataGame &dataGame);
  static SDataIdea *getSDataIdea(u32 driver);
  static const char *getName(u32 driver);
  static bool getName(u8 *&bdat, u32 &textId, u32 driver);
  static int getRuleSetBlade(u32 driver, u32 blade, int slot);
  static bool isEmptySetBlade(u32 blade, u32 driver, int slot);
  static u32 getFavorite(u32 driver, FAVORITE favorite);
  static bool isFavoriteCategory(u32 driver, u32 item);
  static bool isFavoriteItem(u32 driver, u32 item);
  static bool isKizunaringComplete(u32 driver, bool isSecond);
  static void setKizunaringComplete(u32 driver, bool isSecond);
  static bool setEquipBlade(u32 driver, bool isEquip, int slot);
  static u32 getExpNextLevel(const SDataDriver &dataDriver);
  static u32 getExpNextLevel(u32 driver);
  static u32 getBattleExpNextLevel(const SDataDriver &dataDriver);
  static bool setupSDataDriver(SDataDriver &dataDriver, u32 driver);
  static u32 getBattleExpNextLevel(u32 driver);
  static u32 getDummyBlade(u32 driver);
  static u32 getDummyBlade(const SDataDriver &dataDriver);
  static const char *getBelongingModelName(const GfInitParamDriver &param);
  static bool isActivatePartyAll(u32 driver);
  static void setPouchData(u32 driver, u32 slot, const SDataPouch &pouch);
  static void setUsedFavoriteItemForPouch(u32 driver, u32 item);
  static void calcDriverBaseParamByLevel(SDataDriver &dataDriver);
  static u32 getLevel(u32 driver);
  static bool isActivateParty(u32 driver);
  static ActivateType getDriverActivateType(u32 driver);
  static ActivateType getDriverActivateType(const SDataDriver &dataDriver);
  static bool setBlade(u32 driver, u32 blade, int slot);
  static int getSetIdByBlade(u32 driver, u32 blade);
  static int getSetIdByBlade(const SDataDriver &dataDriver, u32 blade);
  static int getMaxSetBladeNum(u32 driver);
  static int getSetIdByDummyBlade(u32 driver);
  static u32 getBlade(u32 driver, int slot);
  static bool getSetBlade(mm::mtl::FixedVector<u16, 422> &blades, u32 driver);
  static bool isExistBlade(u32 driver);
  static bool getListBlade(mm::mtl::FixedVector<u16, 422> &blades, u32 driver);
  static bool unsetBlade(u32 blade);
  static bool leaveOneCommonBlade(u32 driver);
  static bool leaveOneRareBlade(u32 driver);
  static bool leaveOneScenarioBlade(u32 driver);
  static SDataPouch &getPouchData(u32 driver, u32 slot);
  static int getBladeSet(u32 driver);
  static bool isActivateReserver(u32 driver);
  static bool isActivateUnuse(u32 driver);
  static bool setActivateParty(u32 driver, u32 partyId);
  static bool setActivateUnuse(u32 driver);
  static bool setActivateReserver(u32 driver, u32 partyId);
  static void equipDriverBladeFromReserverBlade(u32 driver);
  static void setLevel(SDataDriver &dataDriver, u32 level);
  static void setLevel(u32 driver, u32 level);
  static void setExp(u32 driver, u32 exp);
  static void setBattleExp(u32 driver, u32 battleExp);
  static void openDriverArtsForLevelup(u32 driver);
  static void openDriverArtsForSetWeapon(u32 driver, u32 blade);
  static u32 getBlade(const SDataDriver &dataDriver, int slot);
  static int getBladeSet(const SDataDriver &dataDriver);
  static int getMaxSetBladeNum(const SDataDriver &dataDriver);
  static u16 getDriverWeapon(u32 driver);
  static u16 getDriverWeapon(const SDataDriver &dataDriver);
  static u8 getDriverWpnType(u32 driver);
  static u8 getDriverWpnType(const SDataDriver &dataDriver);
  static u32 getDefaultWpnType(u32 driver);
  static u32 getDefaultWpnType(const SDataDriver &dataDriver);
  static bool getDriverEquipWpnType(mm::mtl::FixedVector<u16, 32> &weaponTypes, u32 driver);
  static u32 getDriverArtsID(u32 driver, u32 blade, u32 index);
  static u32 getDriverArtsLevel(u32 driver, u32 blade, u32 index);
  static u8 getDriverArtsLevel(const SDataDriver &dataDriver, u32 arts);
  static u32 getDriverArtsIcon(u32 arts);
  static const char *getModelResourceName(u32 driver);
  static const char *getMotionResourceName(u32 driver);
  static const char *getDebugName(u32 driver);
  static bool debugGetNameWithClass(mm::mtl::FixStr<128> &name, u32 driver);
  static u32 getRace(u32 driver);
  static u32 getAiID(u32 driver);
  static bool getDriverAddAnim(mm::mtl::FixStr<128> &animName, u32 driver, u32 weaponType);
  static u32 getDriverID(u32 index);
  static u32 getDriverRelativeID(u32 driver);
  static u32 getLevel(const SDataDriver &dataDriver);
  static u32 getExp(const SDataDriver &dataDriver);
  static u32 getBattleExp(const SDataDriver &dataDriver);
  static bool isEnableLevelUp(u32 driver);
  static bool isEnableLevelUp(const SDataDriver &dataDriver);
  static bool getEnableLevel(u32 &level, u32 &exp, u32 driver);
  static bool getEnableLevel(u32 &level, u32 &exp, const SDataDriver &dataDriver);
  static u32 getExp(u32 driver);
  static u32 getBattleExp(u32 driver);
  static u32 getBattleExpNextLevelAll(u32 driver);
  static u32 getBattleExpNextLevelAll(const SDataDriver &dataDriver);
  static u32 getExpSetLevel(u32 driver, u32 level);
  static u32 getExpSetLevel(const SDataDriver &dataDriver, u32 level);
  static u32 getExpUsed(u32 driver);
  static u32 getExpUsed(const SDataDriver &dataDriver);
  static bool isDummyDriver(u32 driver);
  static bool isScenarioMask(u32 driver);
  static u32 getDriverBySetBlade(u32 blade);
  static void setScenarioMask(u32 driver, bool scenarioMask);
  static bool isEnableEquipWeapon(u32 driver, u32 weaponType);
  static bool isEnableEquipWeapon(const SDataDriver &dataDriver, u32 weaponType);
  static u32 getHpMaxRev(u32 driver);
  static u32 getHpMaxRev(const SDataDriver &dataDriver);
  static u32 getStrengthRev(u32 driver);
  static u32 getStrengthRev(const SDataDriver &dataDriver);
  static u32 getPowEtherRev(u32 driver);
  static u32 getPowEtherRev(const SDataDriver &dataDriver);
  static u32 getDexRev(u32 driver);
  static u32 getDexRev(const SDataDriver &dataDriver);
  static u32 getAgilityRev(u32 driver);
  static u32 getAgilityRev(const SDataDriver &dataDriver);
  static u32 getLuckRev(u32 driver);
  static u32 getLuckRev(const SDataDriver &dataDriver);
  static u32 getClass(u32 driver);
  static u32 getClass(const SDataDriver &dataDriver);
  static int getWeaponEabFileIdx(u32 driver, int slot);
  static int getWeaponEfbFileIdx(u32 driver, int slot);
  static int getWeaponEfbFileIdx(int slot);
  static int getWeaponSwtFileIdx(u32 driver, int slot);
  static bool getEquipAcceEnahnce(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver);
  static bool getEquipAcceEnhance(mm::mtl::FixedVector<u16, 64> &enhances, const SDataDriver &dataDriver);
  static u32 getEquipAcceEnahnce(u32 driver, u32 slot);
  static u32 getEquipAcceEnhance(const SDataDriver &dataDriver, u32 slot);
  static u32 getEquipAcce(const SDataDriver &dataDriver, u32 slot);
  static u32 getEquipAcce(u32 driver, u32 slot);
  static GfItemHandle getEquipAcceHandle(u32 driver, u32 slot);
  static GfItemHandle getEquipAcceHandle(const SDataDriver &dataDriver, u32 slot);
  static void setEquipAcce(u32 driver, u32 slot, u32 item);
  static void setEquipAcce(SDataDriver &dataDriver, u32 slot, u32 item);
  static void setEquipAcceHandle(u32 driver, u32 slot, GfItemHandle handle);
  static void setEquipAcceHandle(SDataDriver &dataDriver, u32 slot, GfItemHandle handle);
  static void getEquipWpnType(mm::mtl::FixedVector<u32, 27> &weaponTypes, u32 driver);
  static void getEquipWpnType(mm::mtl::FixedVector<u32, 27> &weaponTypes, const SDataDriver &dataDriver);
  static const char *getVoiceStr(u32 driver);
  static const char *getVoiceStr(const SDataDriver &dataDriver);
  static u32 getSkillPoint(u32 driver);
  static u32 getSkillPoint(const SDataDriver &dataDriver);
  static void addSkillPoint(u32 driver, int skillPoint);
  static void addSkillPoint(SDataDriver &dataDriver, int skillPoint);
  static bool getValidEnhance(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver);
  static bool getValidEnhance(mm::mtl::FixedVector<u16, 64> &enhances, const SDataDriver &dataDriver);
  static u32 getExtraMountNpcRsc(u32 driver);
  static const char *getExtraMountBone(u32 driver);
  static u32 getExtraMountCondition(u32 driver);
  static int getDeathBlowEfbFileIdx(DBSLOT slot, int index);
  static int getDebugAppendDeathBlowEfbFileIdx(u32 index);
  static int getWeaponEabFileIdx(int slot);
  static int getDeathBlowEabFileIdx(DBSLOT slot, int index);
  static int getDebugAppendDeathBlowEabFileIdx(u32 index);
  static int getWeaponSwtFileIdx(int slot);
  static int getWeaponAnmFileIdx(int slot);
  static bool isNeedAttributeResource(u32 driver, u32 blade);
  static bool isNeedAttributeResourceDeathBlow(u32 driver, u32 blade);
  static const char *getBelongingMountBone();
  static const char *getBelongingMountBoneA();
  static const char *getBelongingMountBoneB();
  static u32 getPouchItemNum(u32 driver, u32 item);
  static bool isUsedFavorite(u32 driver, FAVORITE favorite);
  static bool getPouchEnhance(mm::mtl::FixedVector<u16, 64> &enhances, u32 driver);
  static bool getPouchEnhanceFavorite(mm::mtl::FixedVector<EnhanceFavorite, 64> &favorites, u32 driver);
  static u8 getFavoritePouchNum(u32 driver, FAVORITE favorite);
  static u32 getFootStep(u32 driver);
  static u32 getFootStepEffect(u32 driver);
  static bool isActivateWeaponType(u32 driver, u32 weaponType);
  static void setActivateWeaponType(u32 driver, u32 weaponType);
  static bool isDriver(u32 driver);
  static u32 getEyeRotControl(u32 driver);
  static bool isEnableEquipBlade(u32 driver, u32 blade);
  static bool isAttachedParty(u32 driver);
  static bool isEquipDefaultAcce(u32 driver);
};

} // namespace gf
