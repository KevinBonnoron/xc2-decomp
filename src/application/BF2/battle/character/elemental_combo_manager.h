#pragma once
#include <stddef.h>

#include "battle/utility_battle.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace btl {
class BattleCharacter;

constexpr int ELEMENTAL_COMBO_COUNT = 3;
constexpr int ELEMENTAL_ATTACK_COUNT = 20;
constexpr int ELEMENTAL_STAGE_UNKNOWN_3 = 3; // Inferred role: no stage; original name unknown.

class ElementalComboManager {
public:
  enum ELEMENTAL_STATE {
    ELEMENTAL_STATE_BURST = 2,
    ELEMENTAL_STATE_DIRECTING = 3,
  };

  struct ELEMENTAL_DATA {
    ELEMENTAL_DATA() : unknown00(0.0f), unknown04(0.0f), unknown08(0.0f), unknown0c(0) {
      unknownb4 = 0;
      unknownb8 = 0xff;
      unknownb9 = 0;
      unknownba = ELEMENTAL_STAGE_UNKNOWN_3;
      unknownbb = 0;
      unknown10 = 0;
      unknown014();
    }

    // Inferred role: clears the attack ids and their recorded damage; original name unknown.
    void unknown014() {
      __builtin_memset(unknown14, 0, sizeof(unknown14));
      __builtin_memset(unknown64, 0, sizeof(unknown64));
    }

    f32 unknown00;                         // Inferred role: value; original member name unknown.
    f32 unknown04;                         // Inferred role: ratio; original member name unknown.
    f32 unknown08;                         // Inferred role: timer; original member name unknown.
    int unknown0c;                         // Inferred role: state; original member name unknown.
    u32 unknown10;                         // Inferred role: effect handle; original member name unknown.
    u32 unknown14[ELEMENTAL_ATTACK_COUNT]; // Inferred role: attack ids; original member name unknown.
    u32 unknown64[ELEMENTAL_ATTACK_COUNT]; // Inferred role: damages; original member name unknown.
    u32 unknownb4;                         // Inferred role: total damage; original member name unknown.
    u8 unknownb8;                          // Inferred role: burst character, 0xff for none; original member name unknown.
    u8 unknownb9;                          // Inferred role: combo id; original member name unknown.
    u8 unknownba;                          // Inferred role: stage; original member name unknown.
    u8 unknownbb;                          // Inferred role: attribute; original member name unknown.
  };

  // Inferred role: one hit of the finisher; original type name unknown. UpdateElement (0x710006f4e4) writes DDf, DmgRt and ReAct at offsets 0, 2 and 3 with stride 4.
  struct unknown012 {
    u16 unknown00;  // Inferred role: frame of the finisher effect; original member name unknown.
    u8 unknown02;   // Inferred role: share of the damage; original member name unknown.
    bool unknown03; // Inferred role: the hit causes the reaction; original member name unknown.
  };

  struct ELEMENTAL_COMBO_DATA {
    ELEMENTAL_COMBO_DATA() { unknown002(); }

    // Inferred role: marks a character which took part; original name unknown.
    void unknown013(int id) {
      int index = id >> 3;
      int bit = id & 7;
      unknown7a[index] |= 1 << bit;
    }

    // Inferred role: clears the combo; original name unknown.
    void unknown002() {
      unknown00 = 0;
      unknown04 = 0;
      unknown08 = 0;
      unknown0c = 0.0f;
      unknown10 = 0.0f;
      unknown14 = 0.0f;
      unknown18 = 0.0f;
      unknown1c = 0.0f;
      unknown20 = 0.0f;
      unknown24 = 1.0f;
      unknown28 = 0.0f;
      unknown2c = 0.0f;
      unknown70 = 0;
      unknown72 = 0;
      unknown74 = 2000;
      unknown76 = 0;
      unknown77 = 0;
      unknown78 = 0xff;
      unknown79_0 = 0;
      unknown79_4 = 0;
      unknown86 = 0;
      unknown87 = 0;
      unknown88_0 = false;
      unknown88_1 = false;
      for (int i = 0; i < 12; i++) {
        unknown7a[i] = 0;
      }
    }

    u32 unknown00;            // Inferred role: effect identifier of the finisher; original member name unknown.
    u32 unknown04;            // Inferred role: damage base against enemies; original member name unknown.
    u32 unknown08;            // Inferred role: damage added by each hit character; original member name unknown.
    f32 unknown0c;            // Inferred role: rest time max; original member name unknown.
    f32 unknown10;            // Inferred role: rest time; original member name unknown.
    f32 unknown14;            // Inferred role: suspend ratio; original member name unknown.
    f32 unknown18;            // Role and original member name unknown.
    f32 unknown1c;            // Inferred role: damage rate of the finisher; original member name unknown.
    f32 unknown20;            // Inferred role: damage over time rate; original member name unknown.
    f32 unknown24;            // Inferred role: damage bonus rate; original member name unknown.
    f32 unknown28;            // Role and original member name unknown.
    f32 unknown2c;            // Role and original member name unknown.
    unknown012 unknown30[16]; // Inferred role: hits of the finisher; original member name unknown.
    u16 unknown70;            // Inferred role: interval of the damage over time; original member name unknown.
    u16 unknown72;            // Inferred role: total of the damage shares; original member name unknown.
    u16 unknown74;            // Inferred role: rest time speed; original member name unknown.
    u8 unknown76;             // Inferred role: combo id; original member name unknown.
    u8 unknown77;             // Inferred role: rim bloom id; original member name unknown.
    u8 unknown78;             // Inferred role: character id, 0xff for none; original member name unknown.
    u8 unknown79_0 : 4;       // Inferred role: reaction of the hits; original member name unknown.
    u8 unknown79_4 : 4;       // Inferred role: reaction level of the hits; original member name unknown.
    u8 unknown7a[12];         // Inferred role: bit of each character which took part; original member name unknown.
    u8 unknown86;             // Inferred role: number of hits; original member name unknown.
    u8 unknown87;             // Inferred role: next hit; original member name unknown.
    u8 unknown88_0 : 1;       // Inferred role: suspend; original member name unknown.
    u8 unknown88_1 : 1;       // Role and original member name unknown.
    u8 : 6;
    u8 _89[0x8c - 0x89];
  };

  // Inferred role: the elemental effect waiting to be played; original type name unknown.
  struct unknown001 {
    u32 unknown00_0 : 28; // Inferred role: time until it, in 1/2^20 seconds; original member name unknown.
    u32 unknown00_28 : 4; // Inferred role: kind, 0 for none; original member name unknown.
  };

  struct BALL_DATA {
    mm::Vec3 unknown00;   // Inferred role: position; original member name unknown.
    mm::Vec3 unknown10;   // Inferred role: axis of the orbit; original member name unknown.
    f32 unknown20;        // Inferred role: latitude of the orbit; original member name unknown.
    f32 unknown24;        // Inferred role: angle; original member name unknown.
    f32 unknown28;        // Inferred role: angle speed; original member name unknown.
    f32 unknown2c;        // Inferred role: radius; original member name unknown.
    f32 unknown30;        // Inferred role: scale; original member name unknown.
    u32 unknown34;        // Inferred role: effect handle; original member name unknown.
    u32 unknown38_0 : 31; // Inferred role: attribute; original member name unknown.
    u32 unknown3b_7 : 1;  // Inferred role: the ball shrinks away; original member name unknown.
  };

  ElementalComboManager();
  virtual ~ElementalComboManager();
  void ResetElementalComboData();
  void Update(f32 time);
  void ElementalEffectProc();
  void Rub(const ElementalComboManager &other, f32 rate);
  void AddElement(int character, int attribute, int value, u32 attack, int count);
  void ApplyElementalComboBonus(int combo, int damageRate, int restTime);
  void ElementalComboDamage(ELEMENTAL_COMBO_DATA &combo, f32 rate, f32 bonus, int type, bool isReaction, bool isSingle);
  void UpdateElement(ELEMENTAL_DATA &element, f32 time);
  void UpdateElementalComboEffect(f32 time);
  void DeleteBallEffect(int attribute);
  void MoveBallEffect(int attribute, f32 time);
  void CreateBallEffect(int attribute);
  void CreateBreakEffect(int attribute);
  void Burst(int character, int attribute, u32 attack, bool isAnyAttribute);
  void Initialize(gf::GF_OBJ_HANDLE *handle);
  void CheckCharacterID();
  void ResetElement(int attribute);
  void Reset(bool);
  int ResistantAttrBreakDamage(int attribute, BattleCharacter *attacker, bool isChain);
  int GetResistantAttrBreakDamage(int attribute) const;
  int GetResistantAttrBreakTotalDamage(int attribute) const;
  bool IsEnableElementalCombo(int attribute, int stage, bool isIncludeBurst, bool isAnyAttribute) const;
  int GetNextElementalComboID(int attribute, bool isIncludeBurst, bool isAnyAttribute) const;
  bool IsFullElementalValue(int attribute) const;
  bool IsDirecting(int attribute) const;
  bool IsEnableStartElementalCombo() const;
  int GetElementalComboID(bool isIncludeBurst) const;
  f32 CalcRestTimeRatio(const ELEMENTAL_COMBO_DATA &combo) const;
  void SetRestTimeSpeed(f32 speed);
  void MulRestTimeSpeed(f32 speed);
  void SetElementalValue(int attribute, f32 value);
  f32 GetElementalValue(int attribute) const;
  f32 GetRestTimeRatio(bool &isSuspend) const;

  gf::GF_OBJ_HANDLE *unknown08;                           // Inferred role: handle; original member name unknown.
  int unknown10;                                          // Inferred role: character id; original member name unknown.
  f32 unknown14;                                          // Inferred role: ball scale; original member name unknown.
  f32 unknown18;                                          // Inferred role: start wait time; original member name unknown.
  ELEMENTAL_DATA unknown1c[ATTRIBUTE_COUNT + 1];          // Inferred role: elements; original member name unknown.
  ELEMENTAL_COMBO_DATA unknown6b8[ELEMENTAL_COMBO_COUNT]; // Inferred role: combos; original member name unknown.
  u8 _85c[0x860 - 0x85c];
  BALL_DATA unknown860[ATTRIBUTE_COUNT + 1]; // Inferred role: balls; original member name unknown.
  unknown001 unknownaa0;                     // Inferred role: pending elemental effect; original member name unknown.
  u8 unknownaa4_0 : 4;                       // Inferred role: combo index; original member name unknown.
  u8 unknownaa4_4 : 4;                       // Inferred role: displayed combo index; original member name unknown.
  u8 unknownaa5;                             // Inferred role: elemental value max; original member name unknown.
  u8 unknownaa6;                             // Inferred role: burst combo id; original member name unknown.
  u8 unknownaa7[ATTRIBUTE_COUNT];            // Inferred role: resistant attribute break total damages; original member name unknown.
  u8 unknownaaf_0 : 1;                       // Inferred role: player flag; original member name unknown.
  u8 unknownaaf_1 : 1;                       // Inferred role: already reset; original member name unknown.
  u8 : 6;
};

static_assert(sizeof(ElementalComboManager::ELEMENTAL_DATA) == 0xbc, "");
static_assert(sizeof(ElementalComboManager::unknown012) == 4, "");
static_assert(offsetof(ElementalComboManager::unknown012, unknown02) == 2, "");
static_assert(offsetof(ElementalComboManager::unknown012, unknown03) == 3, "");
static_assert(sizeof(ElementalComboManager::ELEMENTAL_COMBO_DATA) == 0x8c, "");
static_assert(offsetof(ElementalComboManager::ELEMENTAL_COMBO_DATA, unknown30) == 0x30, "");
static_assert(offsetof(ElementalComboManager::ELEMENTAL_COMBO_DATA, unknown72) == 0x72, "");
static_assert(offsetof(ElementalComboManager::ELEMENTAL_COMBO_DATA, unknown86) == 0x86, "");
static_assert(sizeof(ElementalComboManager::BALL_DATA) == 0x40, "");
static_assert(offsetof(ElementalComboManager, unknown08) == 0x8, "");
static_assert(offsetof(ElementalComboManager, unknown1c) == 0x1c, "");
static_assert(offsetof(ElementalComboManager, unknown6b8) == 0x6b8, "");
static_assert(offsetof(ElementalComboManager, unknown860) == 0x860, "");
static_assert(offsetof(ElementalComboManager, unknownaa5) == 0xaa5, "");
static_assert(offsetof(ElementalComboManager, unknownaa7) == 0xaa7, "");
static_assert(sizeof(ElementalComboManager) == 0xab0, "");

} // namespace btl
