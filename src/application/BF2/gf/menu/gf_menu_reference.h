#pragma once
#include <stddef.h>

#include "gf/menu/object/gf_menu_obj_util.h"
#include "ml/critical_section.h"
#include "ml/fixed_size_alloc.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"
#include "ui/ui_str.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {

struct GF_OBJ_HANDLE;
struct GF_SEARCH_OBJ;
struct GfSetupParam;
struct GfSearchParam;
class GfMenuEnemyList;
class GfMenuItemList;
struct MenuItemInfo;

// Inferred role: element of the GfMenuReference object pool; the constructor clears 512 of them in 0x4000 bytes.
struct MENUREF_OBJ {
  mm::Vec3 unknown00;             // Inferred role: object position; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: referenced object; original member name unknown.
  u8 _18[0x20 - 0x18];
};

static_assert(offsetof(MENUREF_OBJ, unknown00) == 0x00, "");
static_assert(offsetof(MENUREF_OBJ, m_GF_OBJ_HANDLE) == 0x10, "");
static_assert(offsetof(MENUREF_OBJ, _18) == 0x18, "");
static_assert(sizeof(MENUREF_OBJ) == 0x20, "");

class GfMenuReference : public mm::mtl::PtrSingleton<GfMenuReference> {
public:
  // 64-bit counts: with u32 counts the index is widened separately in each branch and the address computation becomes
  // a umaddl; the game shares one widened index (mul + add), as getArtsPaletteDisable, getArtsPaletteElementType,
  // isArtsPaletteEnable and setArtsPaletteEnable show.
  // Inferred role: number of arts palettes; original name unknown.
  static const u64 ARTS_PALETTE_UNKNOWN_3 = 3;
  // Inferred role: number of arts palettes of the whole party; original name unknown.
  static const u64 ALL_ARTS_PALETTE_UNKNOWN_9 = 9;

  enum HOMURA_MODE { HOMURA_MODE_UNKNOWN_1 = 1 };

  struct REFLIST {
    GF_SEARCH_OBJ *m_GF_SEARCH_OBJ;                   // Inferred role: search object; original member name unknown.
    mm::mtl::FixedList<MENUREF_OBJ *, 512> unknown08; // Inferred role: referenced objects; original member name unknown.
  };

  struct FieldSkillInfo {
    u16 unknown00; // Inferred role: id; original member name unknown.
    u8 unknown02;  // Inferred role: level; original member name unknown.
  };

  struct ElemComboRoot {
    ElemComboRoot() : unknown00(0), unknown04() {}

    u32 unknown00;                     // Inferred role: id; original member name unknown.
    mm::mtl::unknown027<32> unknown04; // Inferred role: flags; original member name unknown.
  };

  // Inferred role: element combo party; original type name unknown.
  struct unknown003 {
    u32 unknown00; // Inferred role: id; original member name unknown.
    f32 unknown04; // Inferred role: time left; original member name unknown.
  };

  // Inferred role: reference number; original type name unknown.
  struct unknown004 {
    int unknown00; // Inferred role: min; original member name unknown.
    int unknown04; // Inferred role: max; original member name unknown.
    int unknown08; // Inferred role: value; original member name unknown.
  };

  struct ArtsPaletteInfo {
    ArtsPaletteInfo() : unknown00(0), unknown02(0), unknown04(0.0f) {}

    u16 unknown00; // Inferred role: arts id; original member name unknown.
    u16 unknown02; // Inferred role: data type of the arts; original member name unknown.
    f32 unknown04; // Inferred role: recast; original member name unknown.
  };

  // Inferred role: arts palette; original type name unknown.
  struct unknown005 {
    // The GfMenuReference constructor (1.0.0: 0x71003cb6c4) zeroes every member of the nine and three palettes and sets the enable flag.
    unknown005() : m_artsPaletteInfo(), m_artsIconInfo(), unknown1c(0), unknown20(true), unknown24(0) {}

    ArtsPaletteInfo m_artsPaletteInfo;          // Inferred role: info; original member name unknown.
    GfMenuObjUtil::ArtsIconInfo m_artsIconInfo; // Inferred role: icon info; original member name unknown.
    u32 unknown1c;                              // Inferred role: element type; original member name unknown.
    bool unknown20;                             // Inferred role: enable; original member name unknown.
    u32 unknown24;                              // Inferred role: disable flags; original member name unknown.
  };

  // Inferred role: blade virtual equip orb and its slot; original type name unknown.
  struct unknown006 {
    u32 unknown00; // Inferred role: orb; original member name unknown.
    u32 unknown04; // Inferred role: orb slot; original member name unknown.
  };

  GfMenuReference(const GfSetupParam &param);
  void initialize(const GfSetupParam &param);
  ~GfMenuReference() override;
  static void build(const GfSetupParam &param);
  static void destroy();
  void finalize();
  static bool isInitialized();
  static void postUpdate(const fw::UpdateInfo &info);
  static void initReferenceNumber(u32 index);
  static void resetDriverVirtual();
  static void resetBladeVirtual();
  static void postReset();
  static u32 getFieldSkillMax();
  static void getFieldSkillInfo(u8 index, FieldSkillInfo &info);
  static void updateFieldSkillList();
  static void setArtsPaletteInfo(u8 index, const ArtsPaletteInfo &info);
  static void setArtsPaletteEnable(u8 index, bool isEnable, u32 disableFlags);
  static const ArtsPaletteInfo &getArtsPaletteInfo(u8 index);
  static const GfMenuObjUtil::ArtsIconInfo &getArtsPaletteIconInfo(u8 index);
  static u32 getArtsPaletteElementType(u8 index);
  static bool isArtsPaletteEnable(u8 index);
  static u32 getArtsPaletteDisable(u8 index);
  static u32 getTargetEnemyBuff(u32 index);
  static u32 getTargetEnemyWeakAttr();
  static void setChainNum(u32 chainNum);
  static u32 getChainNum();
  static void setWeaponJustRange(bool isJustRange);
  static bool isWeaponJustRange();
  static void setAwakeningRestTimeRatio(f32 ratio);
  static f32 getAwakeningRestTimeRatio();
  static void setChainAttackActionRecast(f32 recast);
  static f32 getChainAttackActionRecast();
  static void setChainAttackActionPartyID(int partyId);
  static int getChainAttackActionPartyID();
  static void setChainAttackActionCount(u32 count);
  static u32 getChainAttackActionCount();
  static void setChainAttackDamageRatio(f32 ratio);
  static f32 getChainAttackDamageRatio();
  static void setChainAttackExpRatio(f32 ratio);
  static f32 getChainAttackExpRatio();
  static void setChainAttackTotalDamage(u32 damage);
  static u32 getChainAttackTotalDamage();
  static void setChainAttackBurstCount(u32 count);
  static u32 getChainAttackBurstCount();
  static void setElemComboRootInfo(u32 index, const ElemComboRoot &root);
  static const ElemComboRoot &getElementComboRootInfo(u32 index);
  static u32 getElementComboRootLevel(u32 index);
  static u32 getElementComboRootCurrent();
  static u32 getActiveElementComboID(u32 level);
  static void setElementComboParty(u32 index, u32 id, f32 timeLeft);
  static u32 getElementComboParty(u32 index);
  static f32 getElementComboPartyTimeLeft(u32 index);
  static void setElementComboRequest(u32 request);
  static u32 getElementComboRequest();
  static void setHomuraModeInBattle(HOMURA_MODE mode);
  static HOMURA_MODE getHomuraModeInBattle();
  static bool isPaletteModeReverse();
  static void setReversePaletteBtnState(u32 index, u32 button, bool isReverse);
  static bool isReversePaletteBtnState(u32 index, u32 button);
  static GfMenuEnemyList *getEnemyLinkList();
  static GfMenuItemList *getItemLinkList();
  static void addEnemyLink(u32 enemy);
  static void addItemLink(const MenuItemInfo &info);
  static void clearLinkList();
  static void setReferenceDriverID(u32 index, u32 id);
  static u32 getReferenceDriverID(u32 index);
  static void setReferenceBladeID(u32 index, u32 id);
  static u32 getReferenceBladeID(u32 index);
  static void setReferenceBladeIDFromDriver(u32 driver);
  static void setReferenceNumber(u32 index, int value);
  static void setReferenceNumberMin(u32 index, int min);
  static void setReferenceNumberMax(u32 index, int max);
  static int getReferenceNumber(u32 index);
  static int getReferenceNumberMin(u32 index);
  static int getReferenceNumberMax(u32 index);
  static void setReferenceTeamID(u32 id);
  static u32 getReferenceTeamID();
  static void setReferenceZoneID(u32 id);
  static u32 getReferenceZoneID();
  static void setReferenceMissionID(u32 id);
  static u32 getReferenceMissionID();
  static void setReferenceShopID(u32 id);
  static u32 getReferenceShopID();
  static void setReferenceWorldMapID(u32 id);
  static u32 getReferenceWorldMapID();
  static void setDriverVirtualLevel(u32 level);
  static u32 getDriverVirtualLevel();
  static void setDriverVirtualBladeID(u32 id);
  static u32 getDriverVirtualBladeID();
  static void setDriverVirtualBladeSlot(u32 slot);
  static u32 getDriverVirtualBladeSlot();
  static void setDriverVirtualEquipAcc(u32 id);
  static u32 getDriverVirtualEquipAcc();
  static void setDriverVirtualEquipAccSlot(u32 slot);
  static u32 getDriverVirtualEquipAccSlot();
  static void resetDriverAddIdeaLv();
  static void setDriverAddIdeaLv(u32 index, int level);
  static int getDriverAddIdeaLv(u32 index);
  static void setBladeVirtualEquipWpnChip(u32 id);
  static u32 getBladeVirtualEquipWpnChip();
  static void setBladeVirtualEquipOrb(u32 id);
  static u32 getBladeVirtualEquipOrb();
  static void setBladeVirtualEquipOrbSlot(u32 slot);
  static u32 getBladeVirtualEquipOrbSlot();
  GF_SEARCH_OBJ *createList(GF_SEARCH_OBJ *searchObj);
  static GF_SEARCH_OBJ *createReference(const GfSearchParam &param);
  static void destroyReference(GF_SEARCH_OBJ *searchObj);
  static mm::mtl::FixedList<MENUREF_OBJ *, 512> *getList(GF_SEARCH_OBJ *searchObj);
  static ml::CriticalSection &getCriticalSection();
  static ui::UIStr &getReferenceString(u16 index);
  static void setReferenceString(ui::UIStr &string, u16 index);
  static bool isPartyStatusLock();
  static void setPartyStatusLock(u32 index, bool isLock);
  static void clearPartyStatusLock();
  static void setPaletteModeReverse(bool isReverse);
  static int getBladeSetIDFromParty(u32 partyId, u32 slot);

  ml::fixed_size_alloc_inside<MENUREF_OBJ, 512> unknown08; // Inferred role: referenced object pool; original member name unknown.
  ml::fixed_size_alloc_inside<REFLIST, 32> unknown4070;    // Inferred role: reference list pool; original member name unknown.
  mm::mtl::FixedList<REFLIST *, 32> unknown4c598;          // Inferred role: reference lists; original member name unknown.
  mm::mtl::FixedList<GF_SEARCH_OBJ *, 32> unknown4c7d8;    // Inferred role: search objects whose reference list is destroyed at the next update; original member name unknown.
  ml::CriticalSection m_criticalSection;                   // Inferred role: critical section; named after the game accessor gf::GfMenuReference::getCriticalSection.
  bool unknown4ca40;                                       // Inferred role: initialized; original member name unknown.
  mm::mtl::FixedVector<FieldSkillInfo, 27> unknown4ca48;   // Inferred role: field skills; original member name unknown.
  unknown005 unknown4cac0[ARTS_PALETTE_UNKNOWN_3];         // Inferred role: arts palettes; original member name unknown.
  u8 _4cb38[0x4cb3c - 0x4cb38];
  bool unknown4cb3c;   // Inferred role: just range; original member name unknown.
  f32 unknown4cb40;    // Inferred role: awakening rest time ratio; original member name unknown.
  f32 unknown4cb44;    // Inferred role: chain attack action recast; original member name unknown.
  u32 unknown4cb48;    // Inferred role: chain attack action count; original member name unknown.
  int unknown4cb4c;    // Inferred role: chain attack action party id; original member name unknown.
  f32 unknown4cb50;    // Inferred role: chain attack damage ratio; original member name unknown.
  f32 unknown4cb54;    // Inferred role: chain attack exp ratio; original member name unknown.
  u32 unknown4cb58;    // Inferred role: chain attack total damage; original member name unknown.
  u32 unknown4cb5c;    // Inferred role: chain attack burst count; original member name unknown.
  u32 unknown4cb60[2]; // Inferred role: target enemy buffs; original member name unknown.
  u32 unknown4cb68;    // Inferred role: unknown, zeroed by initialize with the chain num; original member name unknown.
  u16 unknown4cb6c;    // Inferred role: chain num; original member name unknown.
  u8 _4cb6e[0x4cb70 - 0x4cb6e];
  u32 unknown4cb70;                       // Inferred role: unknown, zeroed by initialize; original member name unknown.
  u32 unknown4cb74;                       // Inferred role: target enemy debuff; original member name unknown.
  u32 unknown4cb78;                       // Inferred role: target enemy weak attr; original member name unknown.
  HOMURA_MODE unknown4cb7c;               // Inferred role: homura mode; original member name unknown.
  bool unknown4cb80;                      // Inferred role: palette reverse; original member name unknown.
  mm::mtl::unknown027<8> unknown4cb84[4]; // Inferred role: reverse palette btn states; original member name unknown.
  u8 _4cb94[0x4cb98 - 0x4cb94];
  GfMenuEnemyList *m_menuEnemyList; // Inferred role: enemy links; original member name unknown.
  GfMenuItemList *m_menuItemList;   // Inferred role: item links; original member name unknown.
  ElemComboRoot m_elemComboRoot[7]; // Inferred role: element combo roots; original member name unknown.
  unknown003 unknown4cbe0[2];       // Inferred role: element combo parties; original member name unknown.
  u32 unknown4cbf0;                 // Inferred role: element combo request; original member name unknown.
  u8 _4cbf4[0x4cbf8 - 0x4cbf4];
  u32 unknown4cbf8[8];        // Inferred role: reference driver ids; original member name unknown.
  u32 unknown4cc18[8];        // Inferred role: reference blade ids; original member name unknown.
  unknown004 unknown4cc38[8]; // Inferred role: reference numbers; original member name unknown.
  u32 unknown4cc98;           // Inferred role: reference team id; original member name unknown.
  u32 unknown4cc9c;           // Inferred role: reference zone id; original member name unknown.
  u32 unknown4cca0;           // Inferred role: reference mission id; original member name unknown.
  u32 unknown4cca4;           // Inferred role: reference shop id; original member name unknown.
  u32 unknown4cca8;           // Inferred role: reference world map id; original member name unknown.
  u32 unknown4ccac;           // Inferred role: driver virtual level; original member name unknown.
  u32 unknown4ccb0;           // Inferred role: driver virtual blade id; original member name unknown.
  u32 unknown4ccb4;           // Inferred role: driver virtual blade slot; original member name unknown.
  u32 unknown4ccb8;           // Inferred role: driver virtual equip acc; original member name unknown.
  u32 unknown4ccbc;           // Inferred role: driver virtual equip acc slot; original member name unknown.
  int unknown4ccc0[4];        // Inferred role: driver add idea lvs; original member name unknown.
  u32 unknown4ccd0;           // Inferred role: blade virtual equip wpn chip; original member name unknown.
  unknown006 unknown4ccd4;    // Inferred role: blade virtual equip orb and slot; original member name unknown.
  u8 _4ccdc[0x4cce0 - 0x4ccdc];
  ui::UIStr unknown4cce0[8];                           // Inferred role: reference strings; original member name unknown.
  unknown005 unknown4cda0[ALL_ARTS_PALETTE_UNKNOWN_9]; // Inferred role: all arts palettes; original member name unknown.
  mm::mtl::unknown027<32> unknown4cf08;                // Inferred role: party status lock; original member name unknown.
  u32 unknown4cf0c;                                    // Inferred role: unknown, zeroed by initialize with the party status lock; original member name unknown.
};

static_assert(sizeof(GfMenuReference::REFLIST) == 0x2428, "");
static_assert(offsetof(GfMenuReference, unknown08) == 0x08, "");
static_assert(offsetof(GfMenuReference, unknown4070) == 0x4070, "");
static_assert(offsetof(GfMenuReference, unknown4c598) == 0x4c598, "");
static_assert(offsetof(GfMenuReference, unknown4c7d8) == 0x4c7d8, "");
static_assert(offsetof(GfMenuReference, m_criticalSection) == 0x4ca18, "");
static_assert(offsetof(GfMenuReference, unknown4ca40) == 0x4ca40, "");
static_assert(offsetof(GfMenuReference, unknown4ca48) == 0x4ca48, "");
static_assert(offsetof(GfMenuReference, unknown4cac0) == 0x4cac0, "");
static_assert(offsetof(GfMenuReference, unknown4cb3c) == 0x4cb3c, "");
static_assert(offsetof(GfMenuReference, unknown4cb40) == 0x4cb40, "");
static_assert(offsetof(GfMenuReference, unknown4cb44) == 0x4cb44, "");
static_assert(offsetof(GfMenuReference, unknown4cb48) == 0x4cb48, "");
static_assert(offsetof(GfMenuReference, unknown4cb4c) == 0x4cb4c, "");
static_assert(offsetof(GfMenuReference, unknown4cb50) == 0x4cb50, "");
static_assert(offsetof(GfMenuReference, unknown4cb54) == 0x4cb54, "");
static_assert(offsetof(GfMenuReference, unknown4cb58) == 0x4cb58, "");
static_assert(offsetof(GfMenuReference, unknown4cb5c) == 0x4cb5c, "");
static_assert(offsetof(GfMenuReference, unknown4cb60) == 0x4cb60, "");
static_assert(offsetof(GfMenuReference, unknown4cb6c) == 0x4cb6c, "");
static_assert(offsetof(GfMenuReference, unknown4cb74) == 0x4cb74, "");
static_assert(offsetof(GfMenuReference, unknown4cb78) == 0x4cb78, "");
static_assert(offsetof(GfMenuReference, unknown4cb7c) == 0x4cb7c, "");
static_assert(offsetof(GfMenuReference, unknown4cb80) == 0x4cb80, "");
static_assert(offsetof(GfMenuReference, unknown4cb84) == 0x4cb84, "");
static_assert(offsetof(GfMenuReference, m_menuEnemyList) == 0x4cb98, "");
static_assert(offsetof(GfMenuReference, m_menuItemList) == 0x4cba0, "");
static_assert(offsetof(GfMenuReference, m_elemComboRoot) == 0x4cba8, "");
static_assert(offsetof(GfMenuReference, unknown4cbe0) == 0x4cbe0, "");
static_assert(offsetof(GfMenuReference, unknown4cbf0) == 0x4cbf0, "");
static_assert(offsetof(GfMenuReference, unknown4cbf8) == 0x4cbf8, "");
static_assert(offsetof(GfMenuReference, unknown4cc18) == 0x4cc18, "");
static_assert(offsetof(GfMenuReference, unknown4cc38) == 0x4cc38, "");
static_assert(offsetof(GfMenuReference, unknown4cc98) == 0x4cc98, "");
static_assert(offsetof(GfMenuReference, unknown4cca8) == 0x4cca8, "");
static_assert(offsetof(GfMenuReference, unknown4ccac) == 0x4ccac, "");
static_assert(offsetof(GfMenuReference, unknown4ccc0) == 0x4ccc0, "");
static_assert(offsetof(GfMenuReference, unknown4ccd0) == 0x4ccd0, "");
static_assert(offsetof(GfMenuReference, unknown4ccd4) == 0x4ccd4, "");
static_assert(offsetof(GfMenuReference, unknown4cce0) == 0x4cce0, "");
static_assert(offsetof(GfMenuReference, unknown4cf08) == 0x4cf08, "");
static_assert(sizeof(GfMenuReference) == 0x4cf10, "");

} // namespace gf
