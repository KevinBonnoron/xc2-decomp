#pragma once
#include <stddef.h>

#include "battle/arts_data.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/group_data.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
class GfMenuCallContext;
} // namespace gf

namespace btl {

constexpr int PLAYER_PARAMETER_COUNT = 18;

class DataManager : public mm::mtl::PtrSingleton<DataManager> {
public:
  struct ENEMY_GROUP_DATA {
    gf::GF_OBJ_HANDLE *unknown00; // Inferred role: leader handle; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown08; // Inferred role: member handle; original member name unknown.
    bool unknown10;               // Inferred role: leader released; original member name unknown.
    bool unknown11;               // Inferred role: member released; original member name unknown.
    u8 _12[0x18 - 0x12];

    ENEMY_GROUP_DATA() {
      unknown08 = gf::unknown020;
      unknown00 = gf::unknown020;
      unknown11 = false;
      unknown10 = false;
    }
  };

  enum POUCH_BUFF_TYPE {
    POUCH_BUFF_TYPE_DAMAGE_ARMOR,
    POUCH_BUFF_TYPE_UNKNOWN_1 = 1, // Inferred role: heal target bonus in percent; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_2 = 2, // Inferred role: damage cut of the physical attacks in percent; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_3 = 3, // Inferred role: damage cut of the other attacks in percent; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_4 = 4, // Inferred role: first value checked by the timing update; original name unknown.
    POUCH_BUFF_TYPE_KIZUNA = 6,
    POUCH_BUFF_TYPE_UNKNOWN_7 = 7,   // Inferred role: bonus in percent of a gain of the bond gauge; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_8 = 8,   // Inferred role: cut in percent of a loss of the bond gauge; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_9 = 9,   // Inferred role: second value checked by the timing update; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_10 = 10, // Inferred role: rate of the support buffs in percent; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_11 = 11, // Inferred role: damage bonus of the blade arts in percent; original name unknown.
    POUCH_BUFF_TYPE_UNKNOWN_12 = 12, // Inferred role: timing counter; original name unknown.
  };

  // Inferred role: the favorite item which a pouch buff was made from; original type name unknown.
  struct unknown006 {
    u16 unknown00_0 : 12; // Inferred role: favorite id; original member name unknown.
    u16 unknown01_4 : 2;  // Inferred role: favorite type; original member name unknown.
    u16 unknown01_6 : 2;  // Inferred role: favorite rank; original member name unknown.
  };

  struct POUCH_BUFF_DATA {
    f32 unknown00[13];       // Inferred role: pouch buff params; original member name unknown.
    unknown006 unknown34[3]; // Inferred role: favorites which gave the buffs; original member name unknown.
    u8 unknown3a;            // Inferred role: favorite count; original member name unknown.
    bool unknown3b;          // Inferred role: timing flag; original member name unknown.
  };

  DataManager();
  ~DataManager();
  static void Create();
  static void Destroy();
  void Finalize();
  void Initialize();
  int RegisterCharacterParameter(gf::GF_OBJ_HANDLE *handle);
  void UnregisterCharacterParameter(int id);
  void AddPartyGauge(f32 value, int partyId, bool isNotify);
  void FluctuatePartyGauge(int value, int partyId);
  void InitializeComboRequestUI();
  const CharacterParameter *GetCharacterParameterConst(int id) const;
  const CharacterParameter *SearchCharacterParameterConst(gf::GF_OBJ_HANDLE *handle, bool) const;
  void GetArtsData(ARTS_DATA::DATA_TYPE type, int id, ARTS_DATA &data) const;
  ARTS_DATA *GetCacheArtsDataConst(ARTS_DATA::DATA_TYPE type, int id) const;
  ARTS_DATA *CacheArtsData(ARTS_DATA::DATA_TYPE type, int id, ARTS_DATA *cache) const;
  ARTS_DATA *GetCacheWriteData(ARTS_DATA::DATA_TYPE type, int id) const;
  void UpdateCacheID(const ARTS_DATA *cache) const;
  f32 GetPouchBuffParam(int type, int pouch) const;
  int GetPartyGauge() const;
  void SetPartyGauge(int partyGauge, bool isNotify);
  bool IsPouchBuffTiming(int pouch) const;
  int RegisterEnemyGroup(gf::GF_OBJ_HANDLE *leader, gf::GF_OBJ_HANDLE *member);
  void ReleaseEnemyGroup(gf::GF_OBJ_HANDLE *handle);
  int GetEnemyGroupIndex(gf::GF_OBJ_HANDLE *handle);
  void SetElementalEffect(int effect, int character);
  void DeleteElementalEffect();
  void RequestPermit(int party, gf::GF_OBJ_HANDLE *target);
  void UpdatePartyGauge(f32 time);
  void UpdatePouchBuff(f32 time);
  void SetupItemPouchEffect();
  // Inferred role: whether the group of a party waits for a permit; original name unknown.
  bool unknown004(int partyId) const { return unknown10758[partyId].unknown104_1 && (unknown10758[partyId].unknown104_2 & 1); }
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  void UpdateElementalEffect(f32 time);
  static void PostUpdate(const fw::UpdateInfo &updateInfo);
  void PostUpdateProc(const fw::UpdateInfo &updateInfo);
  void SetSpecialEffects(int effect, bool isEnable);
  void ResetRequestPermit();
  bool IsExistRequestPermit() const;
  bool IsSpecialEffects(int effect) const;
  static bool IsValidDeadEnhance(int enhance);
  static bool GetEnhanceData(int id, ENHANCE_EFFECT_DATA &data, bool);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Inferred role: whether the permit of an elemental combo leaves the arts of this party free. User: SpAttackManager::RegisterSpAttack (0x7100088354). Written in place (about 60
  // forms, also with a file helper for the whole test) the flag is spilled.
  bool isFreeOfPermit(int partyId) const { return unknown132a0 < 0 || unknown132a0 == partyId || unknown132a2 != 3; }

  // Inferred role: whether the group of a party has a kizuna gauge; original name unknown.
  bool unknown001(int partyId) const { return partyId >= 0 && unknown10758[partyId].unknown105_5 && !unknown10758[partyId].unknown104_7; }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Inferred role: the group of a party. User: BattleCharacter::FluctuateKizuna (0x7100045228). With the element written in place (about 30 forms of the loop, its counter and its
  // tests) the loop step of the second unswitched loop adds the group offset before the party id.
  GROUP_DATA &getPartyGroup(int partyId) { return unknown10758[partyId]; }

  PlayerParameter unknown08[PLAYER_PARAMETER_COUNT];                     // Inferred role: player parameters; original member name unknown.
  EnemyParameter *unknown7358[CHARACTER_COUNT - CHARACTER_PLAYER_COUNT]; // Inferred role: enemy parameters; original member name unknown.
  mutable mm::mtl::FixedVector<u8, 65> unknown7588;                      // Inferred role: sorted driver arts cache ids; original member name unknown.
  mutable ARTS_DATA unknown75d8[65];                                     // Inferred role: driver arts cache; original member name unknown.
  mutable mm::mtl::FixedVector<u8, 35> unknownb0c0;                      // Inferred role: sorted blade arts cache ids; original member name unknown.
  mutable ARTS_DATA unknownb0f0[35];                                     // Inferred role: blade arts cache; original member name unknown.
  mutable mm::mtl::FixedVector<u8, 30> unknownd0a8;                      // Inferred role: sorted enemy arts cache ids; original member name unknown.
  mutable ARTS_DATA unknownd0d0[30];                                     // Inferred role: enemy arts cache; original member name unknown.
  mutable mm::mtl::FixedVector<u8, 30> unknownec00;                      // Inferred role: sorted special blade arts cache ids; original member name unknown.
  mutable ARTS_DATA unknownec28[30];                                     // Inferred role: special blade arts cache; original member name unknown.
  GROUP_DATA unknown10758[38];                                           // Inferred role: character groups; original member name unknown.
  ENEMY_GROUP_DATA unknown12e88[35];                                     // Inferred role: enemy groups; original member name unknown.
  POUCH_BUFF_DATA unknown131d0[3];                                       // Inferred role: pouch buffs; original member name unknown.
  f32 unknown13284;                                                      // Role and original member name unknown.
  f32 unknown13288;                                                      // Role and original member name unknown.
  f32 unknown1328c;                                                      // Inferred role: party gauge fraction; original member name unknown.
  gf::GfMenuCallContext *unknown13290;                                   // Inferred role: combo request context; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown13298;                                       // Inferred role: permit target; original member name unknown.
  s8 unknown132a0;                                                       // Inferred role: permit party; original member name unknown.
  u8 unknown132a1;                                                       // Inferred role: permit combo id; original member name unknown.
  u8 unknown132a2;                                                       // Inferred role: permit combo stage; original member name unknown.
  u8 unknown132a3;                                                       // Inferred role: elemental effect id; original member name unknown.
  u8 unknown132a4;                                                       // Role and original member name unknown.
  bool unknown132a5[3];                                                  // Inferred role: special effects; original member name unknown.
  bool unknown132a8;                                                     // Inferred role: permit canceled; original member name unknown.
  bool unknown132a9;                                                     // Inferred role: party gauge taken from the chain attack; original member name unknown.
};

static_assert(offsetof(DataManager, unknown08) == 0x8, "");
static_assert(offsetof(DataManager::ENEMY_GROUP_DATA, unknown10) == 0x10, "");
static_assert(offsetof(DataManager::ENEMY_GROUP_DATA, unknown11) == 0x11, "");
static_assert(sizeof(DataManager::ENEMY_GROUP_DATA) == 0x18, "");
static_assert(offsetof(DataManager, unknown7358) == 0x7358, "");
static_assert(offsetof(DataManager, unknown7588) == 0x7588, "");
static_assert(offsetof(DataManager, unknown75d8) == 0x75d8, "");
static_assert(offsetof(DataManager, unknownb0c0) == 0xb0c0, "");
static_assert(offsetof(DataManager, unknownb0f0) == 0xb0f0, "");
static_assert(offsetof(DataManager, unknownd0a8) == 0xd0a8, "");
static_assert(offsetof(DataManager, unknownd0d0) == 0xd0d0, "");
static_assert(offsetof(DataManager, unknownec00) == 0xec00, "");
static_assert(offsetof(DataManager, unknownec28) == 0xec28, "");
static_assert(offsetof(DataManager, unknown10758) == 0x10758, "");
static_assert(offsetof(DataManager, unknown12e88) == 0x12e88, "");
static_assert(offsetof(DataManager, unknown131d0) == 0x131d0, "");
static_assert(offsetof(DataManager, unknown13298) == 0x13298, "");
static_assert(offsetof(DataManager, unknown13288) == 0x13288, "");
static_assert(offsetof(DataManager, unknown132a9) == 0x132a9, "");
static_assert(offsetof(DataManager, unknown132a3) == 0x132a3, "");
static_assert(offsetof(DataManager, unknown132a5) == 0x132a5, "");

} // namespace btl
