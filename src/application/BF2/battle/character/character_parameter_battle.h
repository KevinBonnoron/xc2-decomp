#pragma once
#include <stddef.h>

#include "battle/arts_data.h"
#include "gf/data/gf_data_weapon.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
class GfObj;
struct GfObjPropertyCharacter;
class GfStatusProperty;
struct SDataEnemy;
} // namespace gf

namespace btl {

class GROUP_DATA;

constexpr int SPECIAL_ENHANCE_COUNT = 14;
constexpr int ADDITIONAL_ENHANCE_COUNT = 6;
constexpr int HATE_COUNT = 3;

struct FIGHT_COMBO_DATA {
  FIGHT_COMBO_DATA() { unknown001(); }

  // Inferred role: moves at most the given time from the bonus time to the rest time; original name unknown.
  void unknown002(f32 time) {
    f32 add = unknown14 > time ? time : unknown14;
    unknown14 -= add;
    unknown08 += add;
  }

  // Inferred role: resets the combo to its empty state; original name unknown.
  void unknown001() {
    unknown00 = 0;
    unknown01 = 0x5a;
    unknown02 = 0;
    unknown04 = 0;
    unknown08 = 0.0f;
    unknown0c = 0.0f;
    unknown10 = 0.0f;
    unknown14 = 0.0f;
  }

  u8 unknown00;  // Inferred role: combo id; original member name unknown.
  u8 unknown01;  // Inferred role: character id; original member name unknown.
  u16 unknown02; // Inferred role: base value; original member name unknown.
  u32 unknown04; // Role and original member name unknown.
  f32 unknown08; // Inferred role: rest time; original member name unknown.
  f32 unknown0c; // Role and original member name unknown.
  f32 unknown10; // Role and original member name unknown.
  f32 unknown14; // Role and original member name unknown.
};

static_assert(sizeof(FIGHT_COMBO_DATA) == 0x18, "");

struct ENHANCE_EFFECT_DATA {
  // SetAdditionalEnhanceSub (0x7100067218) clears eight bytes together, then the float. GetAdditionalEnhanceEffect (0x7100066f7c) uses
  // the entry base for +2, +5 and +6, but the array base for +0, +4 and +8. Both match with a two-word header. Keep the fields active even in a cleared slot.
  union {
    struct {
      u16 unknown00;      // Inferred role: enhance id; original member name unknown.
      u16 unknown02;      // Inferred role: second value; original member name unknown.
      u8 unknown04;       // Inferred role: kind; original member name unknown.
      u8 unknown05;       // Inferred role: name id; original member name unknown.
      u8 unknown06_0 : 1; // Inferred role: not applied directly; original member name unknown.
      u8 unknown06_1 : 1; // Inferred role: shown in the UI; original member name unknown.
      u8 unknown06_2 : 1; // Role and original member name unknown.
      u8 unknown06_3 : 1; // Role and original member name unknown.
    };
    u32 unknown00_u32[2]; // Inferred role: header cleared as a unit; original member name unknown.
  };
  f32 unknown08; // Inferred role: value; original member name unknown.
};

struct BUFF_DATA {
  u16 unknown00; // Inferred role: buff id; original member name unknown.
  u16 unknown02; // Inferred role: interval; original member name unknown.
  f32 unknown04; // Inferred role: rest frame; original member name unknown.
  f32 unknown08; // Inferred role: effect; original member name unknown.
  u8 _0c[0x10 - 0xc];
};

class CharacterParameter {
public:
  enum ADD_ENHANCE_TYPE {
    ADD_ENHANCE_TYPE_HP_RATE,
    ADD_ENHANCE_TYPE_STRENGTH_RATE,
    ADD_ENHANCE_TYPE_ETHER_POWER_RATE,
    ADD_ENHANCE_TYPE_DEX_RATE,
    ADD_ENHANCE_TYPE_AGILITY_RATE,
    ADD_ENHANCE_TYPE_LUCK_RATE,
    ADD_ENHANCE_TYPE_CRITICAL_RATE,
    ADD_ENHANCE_TYPE_PHYSICAL_ARMOR_RATE,
    ADD_ENHANCE_TYPE_ETHER_ARMOR_RATE,
    ADD_ENHANCE_TYPE_GUARD_RATE,
    ADD_ENHANCE_TYPE_HP,
    ADD_ENHANCE_TYPE_STRENGTH,
    ADD_ENHANCE_TYPE_ETHER_POWER,
    ADD_ENHANCE_TYPE_DEX,
    ADD_ENHANCE_TYPE_AGILITY,
    ADD_ENHANCE_TYPE_LUCK,
    ADD_ENHANCE_TYPE_CRITICAL,
    ADD_ENHANCE_TYPE_PHYSICAL_ARMOR,
    ADD_ENHANCE_TYPE_ETHER_ARMOR,
    ADD_ENHANCE_TYPE_GUARD,
  };

  enum SPECIAL_ENHANCE_TYPE {
    SPECIAL_ENHANCE_TYPE_UNKNOWN_0 = 0,   // Inferred role: rate of enhance 131 of an ally nearby; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_1 = 1,   // Inferred role: hate rate read by EnemyParameter::PostUpdate; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_2 = 2,   // Inferred role: hate added by EnemyParameter::PostUpdate; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_3 = 3,   // Inferred role: rate of enhance 288; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_4 = 4,   // Inferred role: rate of enhance 289; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_5 = 5,   // Inferred role: heal target rate read by GetHealTargetEnhanceRate; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_6 = 6,   // Inferred role: lowest rate of enhance 300; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_7 = 7,   // Inferred role: rate of enhance 307; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_8 = 8,   // Inferred role: rate of enhance 308; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_9 = 9,   // Inferred role: rate of enhance 330; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_10 = 10, // Inferred role: rate of enhance 359; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_11 = 11, // Inferred role: rate of enhance 360; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_12 = 12, // Inferred role: damage rate read by GetDamageEnhanceRate; original name unknown.
    SPECIAL_ENHANCE_TYPE_UNKNOWN_13 = 13, // Inferred role: damage rate read by GetDamageEnhanceRate; original name unknown.
  };

  struct ADDITIONAL_ENHANCE_DATA {
    ENHANCE_EFFECT_DATA m_ENHANCE_EFFECT_DATA;
    int unknown0c; // Inferred role: enhance; original member name unknown.
  };

  struct ENHANCE_DATA {
    // Inferred role: resets the enhance; original name unknown.
    void unknown001() {
      unknown00 = 0.0f;
      unknown04 = 0;
      unknown06 = 0;
      unknown07_0 = 0;
      unknown07_1 = 0;
      unknown07_2 = 0;
    }

    f32 unknown00;      // Inferred role: value; original member name unknown.
    u16 unknown04;      // Inferred role: parameter; original member name unknown.
    u8 unknown06;       // Inferred role: display name; original member name unknown.
    u8 unknown07_0 : 1; // Inferred role: the name is shown as a bad effect; original member name unknown.
    u8 unknown07_1 : 1; // Role and original member name unknown.
    u8 unknown07_2 : 1; // Role and original member name unknown.
  };

  CharacterParameter();
  virtual void Reset();
  virtual void Initialize(gf::GF_OBJ_HANDLE *handle);
  virtual void InitializeArtsPalette(int);
  virtual void CheckChangeArtsPalette() {}
  virtual void BattleStart(int);
  virtual void BattleEnd();
  virtual void BattleEndInitialize();
  virtual void PreUpdate(const fw::UpdateInfo &updateInfo);
  void ResetSpecialEnhanceRate(bool isAll);
  void ResetEnhance(bool isAll);
  virtual void Update(const fw::UpdateInfo &updateInfo, bool);
  virtual void PostUpdate(const fw::UpdateInfo &updateInfo);
  virtual int GetAttribute() const;
  virtual int GetBladeIndex() const { return -1; }
  virtual int GetWeaponID(int slot) const = 0;
  virtual int GetEquipAccessory() const { return 0; }
  virtual int GetIdeaLevel(int) const { return 0; }
  virtual const ARTS_PALETTE_DATA *GetArtsPaletteDataConst(int index) const = 0;
  virtual int GetArtsPaletteNum() const { return 1; }
  virtual void ResetRecast() { const_cast<ARTS_PALETTE_DATA *>(GetArtsPaletteDataConst(-1))->ResetAllRecast(); }
  virtual void WritebackRecast(GROUP_DATA *) {}
  virtual u32 GetWeakAttributeFlag() const;
  virtual bool InitializeEnhance() const;
  virtual bool IsPlayerParameter() const { return false; }
  virtual bool IsEnemyParameter() const { return false; }
  virtual bool IsInvalidTarget() const { return m_invalidTarget; }
  virtual bool IsInvalidWarp() const { return false; }
  virtual bool IsLevelDiffDamageCorrect() const { return false; }
  virtual bool IsFallDeadDrop() const { return true; }
  virtual bool SetAngry(bool, f32) { return false; }
  virtual int GetAngryAuraID() const { return 0; }
  virtual int GetAngryAttr() const { return 0; }
  virtual bool IsAngry() const { return false; }
  virtual int GetBGMID() const { return 0; }
  virtual void SetupBGM() {}
  virtual int GetDeadSEID() const { return 0; }
  virtual void SetOverwriteAttr(int) {}
  virtual void AddUseWeapon(int) {}
  virtual f32 GetUseWeaponRate(int) const { return 0.0f; }
  virtual int GetEatNum() const { return 0; }
  virtual void IncEatNum() {}
  virtual bool UsePerfectAvoid() const { return false; }
  virtual int GetBladeChangeType() const { return 0; }
  virtual bool IsBoss() const { return false; }
  virtual bool IsNamed() const { return false; }
  virtual bool IsBossOrNamed() const { return false; }
  virtual bool IsEatTarget() const { return false; }
  virtual bool IsChild() const { return false; }
  virtual bool IsInvalidHikariSp() const { return false; }
  virtual bool IsAlwaysKakusei() const { return false; }
  virtual void SetBuddy(gf::GF_OBJ_HANDLE *handle, bool isIgnoreBuddy);
  virtual void InitializeAttackParam();
  virtual u32 CalcDamageArmorEx(u32 damage) { return damage; }

  gf::GfObj *GetUserObject() const;
  gf::GfObj *GetBuddyObject() const;
  int GetClass() const;
  f32 GetHPRate() const;
  gf::GfStatusProperty *GetStatusProperty() const;
  void SetHP(u32 hp);
  u32 GetHP() const;
  u32 GetMaxHP() const;
  int ApplyStatusEnhance(int value, int rateType, int addType) const;
  bool IsBuff(int buff) const;
  void CheckDebuff();
  void UpdateBuff(const fw::UpdateInfo &updateInfo);
  void UpdateFightCombo(const fw::UpdateInfo &updateInfo);
  bool IsSuspendFightComboTimer() const;
  void ClearBuff(int buff, bool isEnd);
  void ClearAllBuff();
  void SetArtsEffect(int effect);
  // Inferred role: value of a buff, which buffs 11, 21 and 22 use as an integer; original name unknown. Evidence: the game moves an integer into the float register of the value in
  // BattleCharacter::InitializeArtsEffect (0x7100044448), and reads it back as an integer at 0x710005225c and 0x7100051430.
  union unknown009 {
    u32 valueU32;
    f32 valueF32;
  };
  bool SetBuff(int buff, f32 rate, f32 time, const mm::Vec3 *position);
  void SetAdditionalEnhance(ADD_ENHANCE_TYPE type, int value);
  void SetAdditionalEnhanceSub(ADD_ENHANCE_TYPE type, int value);
  bool CheckUniteCombo(int id, bool);
  bool SetElementalComboID(int combo, int id);
  void AddEnhance(int enhance) const;
  u32 CalcDamageArmor(u32 damage);
  void AddHP(int value);
  const FIGHT_COMBO_DATA *GetFightComboDataConst() const;
  bool SetFightCombo(int combo, int id, u32 value);
  u32 GetLevel() const;
  f32 GetBuffEffect(int buff) const;
  bool IsBuffInfinite(int buff) const;
  const BUFF_DATA *GetBuffDataConst(int buff, int *index) const;
  f32 GetBuffRestFrame(int buff) const;
  f32 GetBlowRotSpeed() const;
  bool IsBlowRot() const;
  bool GetBlowRotAxis(mm::Vec3 &axis) const;
  bool IsProgressCoolTime() const;
  void SetupLinkDistanceBonus() const;
  void unknown002(ARTS_SLOT_DATA *slot, int type, int index, int id); // Inferred role: puts a normal attack arts into a slot; original name unknown.
  bool GetEnhanceEffect(ENHANCE_DATA &data, int enhance) const;
  const ENHANCE_EFFECT_DATA *GetEnhanceEffectDataConst(int enhance) const;
  bool GetAdditionalEnhanceEffect(ENHANCE_DATA &data, int type, int *) const;
  gf::GfObjPropertyCharacter *GetCharacterProperty() const;
  void SetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value = 0);
  void AddSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value = 0);
  void MinSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value = 0);
  void MaxSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, f32 rate, u16 value = 0);
  f32 GetSpecialEnhanceRate(SPECIAL_ENHANCE_TYPE type, int *value) const;
  int GetGender() const;
  int GetBaseSTR() const;
  int GetBaseDEX() const;
  int GetBaseAGI() const;
  int GetBaseLUK() const;
  int GetBaseEtherPower() const;
  int GetBasePArmor() const;
  int GetBaseEArmor() const;
  int GetBaseCriticalPercent() const;
  int GetBaseGuardPercent() const;
  int GetBaseResistPowerAttack() const;
  int GetBaseResistEtherAttack() const;
  void GetBaseDamage(u32 &minimum, u32 &maximum) const;
  int GetSTR() const;
  int GetDEX() const;
  int GetAGI() const;
  int GetLUK() const;
  int GetEtherPower() const;
  int GetPArmor() const;
  int GetEArmor() const;
  int GetCriticalPercent() const;
  int GetGuardPercent() const;
  int GetResistPowerAttack() const;
  int GetResistEtherAttack() const;

  gf::GF_OBJ_HANDLE *unknown08;         // Inferred role: user handle; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;         // Inferred role: buddy handle; original member name unknown.
  u32 unknown18;                        // Inferred role: game object id; original member name unknown.
  int unknown1c;                        // Inferred role: party id; original member name unknown.
  int unknown20;                        // Inferred role: battle index; original member name unknown.
  u32 unknown24;                        // Inferred role: blade id; original member name unknown.
  f32 unknown28;                        // Inferred role: launch effect scale factor; original member name unknown.
  f32 unknown2c;                        // Inferred role: radius; original member name unknown.
  f32 unknown30;                        // Inferred role: ball height; original member name unknown.
  f32 unknown34;                        // Inferred role: height; original member name unknown.
  f32 unknown38;                        // Role and original member name unknown.
  f32 unknown3c;                        // Inferred role: ball radius; original member name unknown.
  f32 unknown40;                        // Inferred role: battle speed, SDataEnemy unknown4b scaled; original member name unknown.
  f32 unknown44;                        // Inferred role: two thirds of unknown40 times the model scale; original member name unknown.
  f32 unknown48;                        // Inferred role: run speed, SDataEnemy unknown4a scaled; original member name unknown.
  f32 unknown4c;                        // Inferred role: attack angle; original member name unknown.
  u32 unknown50;                        // Inferred role: damage received during a perfect avoid; original member name unknown.
  f32 unknown54;                        // Inferred role: time in battle; original member name unknown.
  f32 unknown58;                        // Inferred role: fight combo wait time, negative when inactive; original member name unknown.
  f32 unknown5c[SPECIAL_ENHANCE_COUNT]; // Inferred role: special enhance rates; original member name unknown.
  u16 unknown94[SPECIAL_ENHANCE_COUNT]; // Inferred role: special enhance values; original member name unknown.
  // Packed: the game clears these nine bytes with one memset (0x7100064b04) and reads a halfword at their start (0x71000692d8).
#pragma pack(push, 1)
  struct ATTACK_PARAM_DATA {
    u16 unknownb4; // Inferred role: WPN_PC Damage; original member name unknown.
    u8 unknownb6;  // Inferred role: Stability; original member name unknown.
    u8 unknownb7;  // Inferred role: JustRange; original member name unknown.
    u8 unknownb8;  // Inferred role: JustRange2; original member name unknown.
    struct unknown006 {
      u8 unknown00; // Inferred role: fight combo resistance; original member name unknown.
      u8 unknown01; // Inferred role: fight combo invalidation; original member name unknown.
    };
    unknown006 unknownb9; // Inferred role: RstFiCombo and IvdFiCombo; original member name unknown.
    u8 unknownbb_0 : 5;   // Role and original member name unknown.
    u8 unknownbb_5 : 3;   // Inferred role: EffType; original member name unknown.
    u8 unknownbc_0 : 7;   // Inferred role: attack weapon type; original member name unknown.
    u8 unknownbc_7 : 1;   // Role and original member name unknown.
  };
#pragma pack(pop)

  // Inferred role: weapon of the character; original type name unknown.
  // Layout evidence: IsEnableGuard (0x7100053f10) takes the address of +0xb0 and reads +0xbb through it.
  // IsEnableGuard takes it from a first GetCharacterParameterConst call, before the call whose result it tests.
  struct unknown007 {
    u16 unknownb0;                   // Inferred role: attack weapon id; original member name unknown.
    u16 unknownb2;                   // Inferred role: attack blade id; original member name unknown.
    ATTACK_PARAM_DATA unknownb4Data; // Inferred role: attack parameter block; original member name unknown.

    // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
    // Role: the weapon guards the given attack position. User: BattleCharacter::IsEnableGuard (0x7100053f10). Without it the member is read at +0xbb from the parameter, not through
    // +0xb0: tried 7 forms (references and pointers to the weapon data or the attack block, operand order, derived type), 47 instructions against 50.
    bool isGuardPosition(int position) const { return (unknownb4Data.unknownbb_0 & (1 << position)) != 0; }
  };
  unknown007 unknownb0Data;                                        // Inferred role: weapon data; original member name unknown.
  FIGHT_COMBO_DATA unknownc0;                                      // Inferred role: fight combo; original member name unknown.
  FIGHT_COMBO_DATA unknownd8;                                      // Inferred role: overwrite fight combo; original member name unknown.
  mutable mm::mtl::FixedVector<ENHANCE_EFFECT_DATA, 64> unknownf0; // Inferred role: enhance effects; original member name unknown.
  ADDITIONAL_ENHANCE_DATA unknown3f8[ADDITIONAL_ENHANCE_COUNT];    // Inferred role: additional enhances; original member name unknown.
  BUFF_DATA unknown458[20];                                        // Inferred role: buffs; original member name unknown.
  u8 unknown598;                                                   // Inferred role: buff count; original member name unknown.
  u8 unknown599[3];                                                // Inferred role: buff flags; original member name unknown.
  s16 unknown59c;                                                  // Inferred role: id in the data manager; original member name unknown.
  u16 unknown59e;                                                  // Inferred role: resistant attribute flags; original member name unknown.
  u16 unknown5a0;                                                  // Inferred role: kizuna link; original member name unknown.
  mutable s16 unknown5a2;                                          // Inferred role: link distance bonus; original member name unknown.
  u8 unknown5a4;                                                   // Role and original member name unknown.
  u8 unknown5a5;                                                   // Inferred role: elemental combo id; original member name unknown.
  u8 unknown5a6;                                                   // Role and original member name unknown.
  // Inferred role: kind of the character; original type name unknown.
  // Layout evidence: CalcDamage (0x710004e428) copies these three bytes as one object.
  struct unknown008 {
    u8 unknown5a7_0 : 6; // Inferred role: object type; original member name unknown.
    u8 unknown5a7_6 : 2; // Inferred role: hit SE kind; original member name unknown.
    u8 unknown5a8_0 : 4; // Inferred role: size class; original member name unknown.
    s8 unknown5a8_4 : 4; // Inferred role: type family; original member name unknown.
    u8 m_perfectAvoid : 5;
    u8 unknown5a9_5 : 3; // Inferred role: super armor level; original member name unknown.
  };
  unknown008 unknown5a7Data;   // Inferred role: kind of the character; original member name unknown.
  s8 unknown5aa;               // Inferred role: rotate X; original member name unknown.
  s8 unknown5ab;               // Inferred role: rotate Y; original member name unknown.
  s8 unknown5ac;               // Inferred role: rotate Z; original member name unknown.
  s8 unknown5ad;               // Inferred role: rotate degrees; original member name unknown.
  u8 unknown5ae;               // Inferred role: character id; original member name unknown.
  s8 unknown5af;               // Inferred role: class id; original member name unknown.
  mutable u8 unknown5b0[0x2f]; // Inferred role: enhance flags; original member name unknown.
  u8 unknown5df_0 : 1;         // Inferred role: initialized; original member name unknown.
  u8 unknown5df_1 : 1;         // Inferred role: battle; original member name unknown.
  s16 m_invalidTarget : 1;     // Signed: BattleCharacter::SetUpperCollisionPriority adds it as -1.
  u8 unknown5df_3 : 1;         // Inferred role: cool time enabled; original member name unknown.
  mutable u8 unknown5df_4 : 1; // Inferred role: has a voice for the first kizuna change; original member name unknown.
  mutable u8 unknown5df_5 : 1; // Inferred role: that voice was said; original member name unknown.
  u8 unknown5df_6 : 1;         // Inferred role: ignore buddy; original member name unknown.
  u8 unknown5df_7 : 1;         // Inferred role: debuff flag; original member name unknown.
  u8 unknown5e0_0 : 1;         // Inferred role: set while an effect attacks with the enhance of the arts; original member name unknown.
  u8 unknown5e0_1 : 1;         // Inferred role: overwrite fight combo; original member name unknown.
  mutable u8 unknown5e0_2 : 1; // Inferred role: initialized enhance; original member name unknown.
};

static_assert(sizeof(BUFF_DATA) == 0x10, "");
static_assert(offsetof(CharacterParameter, unknown08) == 0x8, "");
static_assert(offsetof(CharacterParameter, unknown10) == 0x10, "");
static_assert(offsetof(CharacterParameter, unknown18) == 0x18, "");
static_assert(offsetof(CharacterParameter, unknown1c) == 0x1c, "");
static_assert(offsetof(CharacterParameter, unknown20) == 0x20, "");
static_assert(offsetof(CharacterParameter, unknown24) == 0x24, "");
static_assert(offsetof(CharacterParameter, unknown28) == 0x28, "");
static_assert(offsetof(CharacterParameter, unknown2c) == 0x2c, "");
static_assert(offsetof(CharacterParameter, unknown4c) == 0x4c, "");
static_assert(offsetof(CharacterParameter, unknownb0Data) == 0xb0, "");
static_assert(offsetof(CharacterParameter, unknownb0Data.unknownb4Data) == 0xb4, "");
static_assert(sizeof(CharacterParameter::ATTACK_PARAM_DATA) == 0x9, "");
static_assert(offsetof(CharacterParameter, unknownc0) == 0xc0, "");
static_assert(offsetof(CharacterParameter, unknownf0) == 0xf0, "");
static_assert(offsetof(CharacterParameter, unknown458) == 0x458, "");
static_assert(offsetof(CharacterParameter, unknown598) == 0x598, "");
static_assert(offsetof(CharacterParameter, unknown599) == 0x599, "");
static_assert(offsetof(CharacterParameter, unknown59e) == 0x59e, "");
static_assert(offsetof(CharacterParameter, unknown5a4) == 0x5a4, "");
static_assert(offsetof(CharacterParameter, unknown5a5) == 0x5a5, "");
static_assert(offsetof(CharacterParameter, unknown5aa) == 0x5aa, "");
static_assert(offsetof(CharacterParameter, unknown5ad) == 0x5ad, "");
static_assert(offsetof(CharacterParameter, unknown5ae) == 0x5ae, "");
static_assert(offsetof(CharacterParameter, unknown5b0) == 0x5b0, "");
static_assert(offsetof(ENHANCE_EFFECT_DATA, unknown08) == sizeof(ENHANCE_EFFECT_DATA::unknown00_u32), "");
static_assert(sizeof(ENHANCE_EFFECT_DATA) == 0xc, "");
static_assert(offsetof(CharacterParameter, unknown5af) == 0x5af, "");
static_assert(sizeof(CharacterParameter) == 0x5e8, "");

class PlayerParameter : public CharacterParameter {
public:
  PlayerParameter();
  virtual ~PlayerParameter();
  void Initialize(gf::GF_OBJ_HANDLE *handle) override;
  void ResetUseWeapon();
  void InitializeArtsPalette(int) override;
  void CheckChangeArtsPalette() override;
  void InitializeAttackParam() override;
  bool InitializeEnhance() const override;
  void BattleStart(int) override;
  void SetupPouchDamageArmor();
  void BattleEnd() override;
  void BattleEndInitialize() override;
  void Update(const fw::UpdateInfo &updateInfo, bool) override;
  void WritebackRecast(GROUP_DATA *groupData) override;
  void AddUseWeapon(int weapon) override;
  f32 GetUseWeaponRate(int weapon) const override;
  const ARTS_PALETTE_DATA *GetArtsPaletteDataConst(int index) const override;
  u32 CalcDamageArmorEx(u32 damage) override;
  void ResetRecast() override;
  int GetBladeIndex() const override;
  int GetWeaponID(int slot) const override;
  int GetEquipAccessory() const override;
  int GetIdeaLevel(int idea) const override;
  int GetArtsPaletteNum() const override { return m_artsPaletteNum; }
  bool IsPlayerParameter() const override { return true; }
  int GetBladeChangeType() const override { return m_bladeChangeType; }

  ARTS_PALETTE_DATA *unknown5e8;                  // Inferred role: arts palettes; original member name unknown.
  u32 unknown5f0[gf::WEAPON_TYPE_UNKNOWN_26 + 1]; // Inferred role: use weapon counts; original member name unknown.
  u32 unknown65c;                                 // Inferred role: total weapon use; original member name unknown.
  int unknown660;                                 // Inferred role: pouch damage armor; original member name unknown.
  u8 m_artsPaletteNum;
  u8 m_bladeChangeType;
};

static_assert(offsetof(PlayerParameter, unknown5e8) == 0x5e8, "");
static_assert(offsetof(PlayerParameter, unknown5f0) == 0x5f0, "");
static_assert(offsetof(PlayerParameter, unknown65c) == 0x65c, "");
static_assert(offsetof(PlayerParameter, unknown660) == 0x660, "");
static_assert(offsetof(PlayerParameter, m_artsPaletteNum) == 0x664, "");
static_assert(sizeof(PlayerParameter) == 0x668, "");

class EnemyParameter : public CharacterParameter {
public:
  struct HATE_DATA {
    void Set(int type, f32 hate);
    // Inferred role: empties a hate entry which is in use; original name unknown.
    void unknown001() {
      if (!unknown0c) {
        *this = HATE_DATA();
      }
    }

    HATE_DATA() : unknown00{0.0f, 0.0f}, unknown08(1.0f), unknown0c(true), unknown0d(false) {}

    f32 unknown00[2]; // Inferred role: hates; original member name unknown.
    f32 unknown08;    // Inferred role: rate; original member name unknown.
    bool unknown0c;   // Inferred role: empty flag; original member name unknown.
    bool unknown0d;   // Role and original member name unknown.
  };

  void AddHate(int index, int type, f32 hate);
  EnemyParameter();
  virtual ~EnemyParameter();
  void Initialize(gf::GF_OBJ_HANDLE *handle) override;
  const gf::SDataEnemy *GetEnemyData() const;
  void SetBuddy(gf::GF_OBJ_HANDLE *handle, bool isIgnoreBuddy) override;
  void InitializeArtsPalette(int) override;
  void InitializeAttackParam() override;
  bool InitializeEnhance() const override;
  void BattleStart(int) override;
  void BattleEnd() override;
  void BattleEndInitialize() override;
  void HateProc(const fw::UpdateInfo &updateInfo, bool);
  void CheckChangeAttr();
  void AngryInfection(f32 range);
  void Update(const fw::UpdateInfo &updateInfo, bool) override;
  void MulHate(int index, int type, f32 rate);
  void ResetHate(int index, bool isResetTarget);
  void PostUpdate(const fw::UpdateInfo &updateInfo) override;
  int GetBGMID() const override;
  void SetupBGM() override;
  int GetAttribute() const override;
  bool SetAngry(bool isAngry, f32 time) override;
  int GetWeaponID(int slot) const override;
  bool IsBoss() const override;
  bool IsNamed() const override;
  bool IsBossOrNamed() const override;
  bool IsEatTarget() const override;
  bool IsChild() const override;
  bool IsInvalidHikariSp() const override;
  bool IsAlwaysKakusei() const override;
  bool UsePerfectAvoid() const override;
  const HATE_DATA *GetHateDataConst(int index) const;
  int GetHateTarget() const;
  const ARTS_PALETTE_DATA *GetArtsPaletteDataConst(int) const override { return &m_artsPaletteData; }
  bool IsEnemyParameter() const override { return true; }
  bool IsInvalidTarget() const override { return m_invalidTarget; }
  bool IsInvalidWarp() const override { return m_invalidWarp; }
  bool IsLevelDiffDamageCorrect() const override { return m_levelDiffDamageCorrect; }
  bool IsFallDeadDrop() const override { return m_fallDeadDrop; }
  int GetAngryAuraID() const override { return m_angryAuraID; }
  int GetAngryAttr() const override { return m_angryAttr; }
  bool IsAngry() const override { return m_angry; }
  int GetDeadSEID() const override { return m_deadSEID; }
  void SetOverwriteAttr(int attribute) override { m_overwriteAttr = attribute; }
  int GetEatNum() const override { return m_eatNum; }
  void IncEatNum() override {
    if (m_eatNum != 0xff) {
      m_eatNum++;
    }
  }

  ARTS_PALETTE_DATA m_artsPaletteData;
  HATE_DATA unknown820[HATE_COUNT]; // Inferred role: hates; original member name unknown.
  int unknown850;                   // Inferred role: hate target; original member name unknown.
  f32 unknown854;                   // Inferred role: rest time of the hate target; original member name unknown.
  u8 _858[0x85c - 0x858];
  f32 unknown85c; // Inferred role: angry rest time; original member name unknown.
  f32 unknown860; // Inferred role: angry time out of battle; original member name unknown.
  u16 m_angryAuraID;
  u8 m_angryAttr;
  u8 m_deadSEID;
  u8 m_overwriteAttr;
  u8 unknown869; // Inferred role: attribute cache; original member name unknown.
  u8 m_eatNum;
  mutable u8 unknown86b; // Inferred role: perfect avoid count; original member name unknown.
  u8 m_angry : 1;
  u8 unknown86c_1 : 1; // Role and original member name unknown.
  u8 unknown86c_2 : 1; // Role and original member name unknown.
  u8 m_eatTarget : 1;
  u8 m_child : 1;
  u8 m_invalidHikariSp : 1;
  u8 m_alwaysKakusei : 1;
  u8 m_invalidTarget : 1;
  u8 m_invalidWarp : 1;
  bool m_levelDiffDamageCorrect : 1;
  bool m_fallDeadDrop : 1;
};

static_assert(offsetof(EnemyParameter, m_artsPaletteData) == 0x5e8, "");
static_assert(offsetof(EnemyParameter, unknown820) == 0x820, "");
static_assert(offsetof(EnemyParameter, unknown850) == 0x850, "");
static_assert(offsetof(EnemyParameter, m_angryAuraID) == 0x864, "");
static_assert(offsetof(EnemyParameter, m_overwriteAttr) == 0x868, "");
static_assert(offsetof(EnemyParameter, m_eatNum) == 0x86a, "");
static_assert(offsetof(EnemyParameter, unknown86b) == 0x86b, "");
static_assert(sizeof(EnemyParameter) == 0x870, "");

} // namespace btl
