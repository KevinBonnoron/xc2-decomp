#pragma once
#include "gf/object/gf_obj_handle.h"
#include "types.h"
#include <stddef.h>

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace btl {

constexpr int ARTS_LEVEL_COUNT = 6;
constexpr int SP_ATTACK_LEVEL_4_SLOT = 15;

struct ARTS_DATA {
  enum DATA_TYPE {
    DATA_TYPE_DRIVER,
    DATA_TYPE_BLADE,
    DATA_TYPE_ENEMY,
    DATA_TYPE_BLADE_SPECIAL,
    DATA_TYPE_UNKNOWN_4, // Inferred role: support arts of a blade; original name unknown.
  };

  enum ARTS_TYPE {
    ARTS_TYPE_HEAL = 3,
  };

  struct HIT_DATA {
    u8 unknown00; // Inferred role: hit frame; original member name unknown.
    u8 unknown01; // Inferred role: damage rate; original member name unknown.
    u8 unknown02; // Inferred role: reaction; original member name unknown.
    u8 unknown03; // Inferred role: effect; original member name unknown.
    u8 unknown04; // Inferred role: direction id; original member name unknown.
    u8 unknown05; // Inferred role: number of damaging hits before this one; original member name unknown.
  };

  struct LEVEL_DATA {
    u16 unknown00; // Inferred role: damage margin; original member name unknown.
    u16 unknown02; // Inferred role: recast; original member name unknown.
    u16 unknown04; // Inferred role: enhance id; original member name unknown.
  };

  // Inferred role: the gravity settings of the arts, read as one word to test for none; original name unknown.
  struct GRAVITY_DATA {
    u32 unknown00_0 : 3;  // Inferred role: start level; original member name unknown.
    u32 unknown00_3 : 13; // Inferred role: start frame; original member name unknown.
    u32 unknown02_0 : 3;  // Inferred role: end level; original member name unknown.
    u32 unknown02_3 : 13; // Inferred role: end frame; original member name unknown.
  };

  // Inferred role: the columns of the driver arts alone; original name unknown.
  struct DRIVER_DATA {
    f32 unknown00; // Inferred role: action speed; original member name unknown.
    u8 unknown04;  // Inferred role: driver; original member name unknown.
    u8 unknown05;  // Inferred role: move cancel frame; original member name unknown.
  };

  // Inferred role: the columns of the blade arts alone; original name unknown.
  struct BLADE_DATA {
    struct ATTRIBUTE_EFFECT {
      u8 unknown00; // Inferred role: AtrEff*S column; original member name unknown.
      u8 unknown01; // Inferred role: AtrEff*E column; original member name unknown.
    };

    const char *unknown00[2];      // Inferred role: attribute effect camera names; original member name unknown.
    ATTRIBUTE_EFFECT unknown10[2]; // Role and original member name unknown.
    u16 unknown14;                 // Inferred role: row of the BTL_Arts_Direction table from the button type; original member name unknown.
    u16 unknown16;                 // Inferred role: button challenge; original member name unknown.
    u16 unknown18;                 // Inferred role: slow motion rate in percent; original member name unknown.
    u8 unknown1a;                  // Inferred role: AtrEffArtsCa column; original member name unknown.
    bool unknown1b;                // Inferred role: common flag; original member name unknown.
    bool unknown1c;                // Inferred role: return flag; original member name unknown.
  };

  // Inferred role: the columns of the enemy arts alone; original name unknown.
  struct ENEMY_DATA {
    u16 unknown00; // Inferred role: summon; original member name unknown.
    u16 unknown02; // Inferred role: sound slot; original member name unknown.
    u8 unknown04;  // Inferred role: rotation assist; original member name unknown.
  };

  // Inferred role: the columns of the blade special arts alone; original name unknown.
  struct SPECIAL_DATA {
    const char *unknown00[3]; // Inferred role: special camera names (driver, blade, finish); original member name unknown.
    u32 unknown18_0 : 12;     // Inferred role: CameraCT1 column; original member name unknown.
    u32 unknown19_4 : 12;     // Inferred role: CameraCT2 column; original member name unknown.
    u32 unknown1b_0 : 8;      // Inferred role: camera fade frame; original member name unknown.
    u32 unknown1c_0 : 10;     // Inferred role: row of the BTL_Arts_Direction table from the button type; original member name unknown.
    u32 unknown1d_2 : 11;     // Inferred role: button challenge of level 1; original member name unknown.
    u32 unknown1e_5 : 11;     // Inferred role: button challenge of level 2; original member name unknown.
    u32 unknown20_0 : 11;     // Inferred role: button challenge of level 3; original member name unknown.
    u32 unknown21_3 : 11;     // Inferred role: BtnChal6 column; original member name unknown.
    u32 unknown22_6 : 10;     // Inferred role: row of the BTL_Arts_Direction table; original member name unknown.
    u32 unknown24_0 : 2;      // Inferred role: action of the driver, from 0; original member name unknown.
    u32 unknown24_2 : 2;      // Inferred role: action of the blade, from 0; original member name unknown.
    u32 unknown24_4 : 2;      // Inferred role: second action of the blade, from 0; original member name unknown.
    u32 unknown24_6 : 13;     // Inferred role: PC01 column; original member name unknown.
    u32 unknown26_3 : 13;     // Inferred role: PC02 column; original member name unknown.
    u32 unknown28_0 : 13;     // Inferred role: PC03 column; original member name unknown.
    u32 unknown29_5 : 14;     // Inferred role: PC06 column; original member name unknown.
    u32 unknown2b_3 : 1;      // Inferred role: action type other than 1; original member name unknown.
    u32 unknown2b_4 : 1;      // Inferred role: action type 2; original member name unknown.
    u32 unknown2b_5 : 1;      // Inferred role: TransWpn flag; original member name unknown.
    u32 unknown2b_6 : 1;      // Inferred role: return flag; original member name unknown.
    u32 unknown2b_7 : 1;      // Inferred role: NoPraise flag; original member name unknown.

    void SetCameraEndFrame(u8 frame) { unknown1b_0 = frame; }
    void SetPc01(u16 value) { unknown24_6 = value; }
    void SetPc03(u16 value) { unknown28_0 = value; }
    void SetPc06(u16 value) { unknown29_5 = value; }
  };

  ARTS_DATA() : unknown00_0(0) {}
  f32 GetHitWeightRate(int hit) const;

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a
  // sibling build gives a symbol. The setters below and those of SPECIAL_DATA are used by btl::DataManager::CacheArtsData (1.0.0: 0x71000744e0) alone.
  // The game masks the value to the width of the field before it inserts it (`and x8, x0, #0x3ff ; bfi x12, x8, #11, #10` for the hit effect): a
  // parameter of the width of the column gives that, because the setter is simplified before it is inlined. Forms tried in the reader without them,
  // all inserting the returned register directly: a cast to the column type, a local of that type, an int local, an explicit `& mask`, u32 and u16
  // field types (19 forms). SetCaption stores twice and needs a u32 caption field: the game clears the caption and the start recast before the branch
  // and inserts once after the join. An if/else, ternaries, value locals of each integer type and value helpers written in the reader give a select,
  // or an insert in each arm (over 80 forms).
  void SetMulti(u8 multi) { unknown13_7 = multi != 0; }
  void SetVoice(u8 voice) { unknown0e_2 = voice; }
  void SetBulletAngle(u8 angle) { unknown14_0 = angle; }
  void SetIkStartFrame(u8 frame) { unknown15_4 = frame; }
  void SetIkEndFrame(u8 frame) { unknown17_0 = frame; }
  void SetCircleId(u8 id) { unknown19_0 = id; }
  void SetHitEffect(u16 effect) { unknown19_3 = effect; }
  void SetVoiceDelay(u16 delay) { unknown1a_5 = delay; }
  void SetDistance(u16 distance) { unknown1c_0 = distance; }
  void SetSoundNum(u8 num) { unknown1d_4 = num; }
  void SetCaption(u16 caption, bool isSatisfy) {
    unknown04_0 = caption;
    if (isSatisfy) {
      unknown04_0 = caption + 1;
    }
  }

  u64 unknown00_0 : 11; // Inferred role: arts id; original member name unknown.
  u64 unknown01_3 : 11; // Inferred role: name id; original member name unknown.
  u64 unknown02_6 : 2;  // Inferred role: data type; original member name unknown.
  u64 unknown03_0 : 5;  // Inferred role: arts type; original member name unknown.
  u64 unknown03_5 : 3;  // Inferred role: target type; original member name unknown.
  u32 unknown04_0 : 11; // Inferred role: caption id; original member name unknown. u32 for SetCaption.
  u64 unknown05_3 : 14; // Inferred role: total damage rate; original member name unknown.
  u64 unknown07_1 : 7;  // Inferred role: start recast; original member name unknown.
  u64 unknown08_0 : 5;  // Inferred role: action number; original member name unknown.
  u64 unknown08_5 : 6;  // Inferred role: weapon type; original member name unknown.
  u64 unknown09_3 : 5;  // Inferred role: hit count; original member name unknown.
  u64 unknown0a_0 : 3;  // Inferred role: range type; original member name unknown.
  u64 unknown0a_3 : 4;  // Inferred role: attribute; original member name unknown.
  u64 unknown0a_7 : 5;  // Inferred role: attribute count; original member name unknown.
  u64 unknown0b_4 : 4;  // Inferred role: loop count; original member name unknown.
  u64 unknown0c_0 : 3;  // Inferred role: fight combo id; original member name unknown.
  u64 unknown0c_3 : 3;  // Inferred role: kind of the first reaction; original member name unknown.
  u64 unknown0c_6 : 6;  // Inferred role: arts debuff; original member name unknown.
  u64 unknown0d_4 : 6;  // Inferred role: arts buff; original member name unknown.
  u64 unknown0e_2 : 14; // Inferred role: voice; original member name unknown.
  u64 unknown10_0 : 12; // Inferred role: bullet id; original member name unknown.
  u64 unknown11_4 : 11; // Inferred role: bullet effect id; original member name unknown.
  u64 unknown12_7 : 5;  // Inferred role: bullet count; original member name unknown.
  u64 unknown13_4 : 3;  // Inferred role: EfpType column; original member name unknown.
  u64 unknown13_7 : 1;  // Inferred role: Multi column; original member name unknown.
  u64 unknown14_0 : 8;  // Inferred role: bullet angle; original member name unknown.
  u64 unknown15_0 : 4;  // Inferred role: IK start number; original member name unknown.
  u64 unknown15_4 : 8;  // Inferred role: IK start frame; original member name unknown.
  u64 unknown16_4 : 4;  // Inferred role: IK end number; original member name unknown.
  u64 unknown17_0 : 8;  // Inferred role: IK end frame; original member name unknown.
  u64 unknown18_0 : 3;  // Inferred role: super armor; original member name unknown.
  u64 unknown18_3 : 5;  // Inferred role: index of the last damaging hit; original member name unknown.
  u64 unknown19_0 : 3;  // Inferred role: circle id; original member name unknown.
  u64 unknown19_3 : 10; // Inferred role: hit effect; original member name unknown.
  u64 unknown1a_5 : 11; // Inferred role: voice delay; original member name unknown.
  u64 unknown1c_0 : 12; // Inferred role: attack distance; original member name unknown.
  u64 unknown1d_4 : 6;  // Inferred role: sound number; original member name unknown.
  u64 unknown1e_2 : 14; // Inferred role: UI column; original member name unknown.
  union {
    u32 unknown20;            // Inferred role: gravity settings; original member name unknown.
    GRAVITY_DATA unknown20_0; // Inferred role: gravity settings by field; original member name unknown.
  };
  u16 unknown24;      // Inferred role: radius; original member name unknown.
  u16 unknown26;      // Inferred role: length; original member name unknown.
  u8 unknown28;       // Inferred role: age in the arts cache; original member name unknown.
  u8 unknown29;       // Inferred role: MoveRev column; original member name unknown.
  s8 unknown2a;       // Inferred role: hate; original member name unknown.
  s8 unknown2b;       // Inferred role: hit revision; original member name unknown.
  s8 unknown2c;       // Inferred role: critical revision; original member name unknown.
  u8 unknown2d_0 : 1; // Inferred role: flag other than normal; original member name unknown.
  u8 unknown2d_1 : 1; // Inferred role: pierce flag; original member name unknown.
  u8 unknown2d_2 : 1; // Inferred role: fight combo flag; original member name unknown.
  u8 unknown2d_3 : 1; // Inferred role: NoRepelled flag; original member name unknown.
  u8 unknown2d_4 : 1; // Inferred role: shoot flag; original member name unknown.
  u8 unknown2d_5 : 1; // Inferred role: no target flag; original member name unknown.
  u8 unknown2d_6 : 1; // Inferred role: no move flag; original member name unknown.
  u8 unknown2d_7 : 1; // Inferred role: condition flag; original member name unknown.
  u8 unknown2e_0 : 1; // Inferred role: cached condition result; original member name unknown.
  u8 unknown2e_1 : 1; // Inferred role: DoLast flag; original member name unknown.
  u8 unknown2e_2 : 1; // Inferred role: attribute sound flag; original member name unknown.
  u8 unknown2e_3 : 1; // Inferred role: back attack flag; original member name unknown.
  u8 unknown2e_4 : 1; // Inferred role: self bomb flag; original member name unknown.
  u8 unknown2e_5 : 1; // Inferred role: call enemy flag; original member name unknown.
  u8 unknown2e_6 : 1; // Inferred role: no collision flag; original member name unknown.
  u8 unknown2e_7 : 1; // Inferred role: no weapon flag; original member name unknown.
  u8 unknown2f_0 : 1; // Inferred role: IK flag; original member name unknown.
  u8 : 7;
  HIT_DATA unknown30[16];                 // Inferred role: hit data; original member name unknown.
  LEVEL_DATA unknown90[ARTS_LEVEL_COUNT]; // Inferred role: level data; original member name unknown.
  u8 _b4[0xb8 - 0xb4];
  union {
    DRIVER_DATA unknownb8_0;  // Inferred role: driver arts columns; original member name unknown.
    BLADE_DATA unknownb8_1;   // Inferred role: blade arts columns; original member name unknown.
    ENEMY_DATA unknownb8_2;   // Inferred role: enemy arts columns; original member name unknown.
    SPECIAL_DATA unknownb8_3; // Inferred role: blade special arts columns; original member name unknown.
  };
};

struct ARTS_SLOT_DATA {
  ARTS_SLOT_DATA() : unknown00_0(0), unknown01_3(0), unknown01_6(0), unknown02_2(0), unknown02_5(0), unknown03_0(0), unknown03_7(0), unknown04(0.0f), unknown08(1.0f) {}

  f32 AddRecast(f32 recast, bool isRate);
  void ResetRecast(bool isStart, bool);
  void GetArtsData(ARTS_DATA &data) const;

  // Inferred role: empties the slot and keeps the recast frames; original name unknown.
  void unknown002() {
    unknown00_0 = 0;
    unknown01_3 = 0;
    unknown01_6 = 0;
    unknown02_2 = 0;
    unknown02_5 = 0;
    unknown03_0 = 0;
    unknown03_7 = 0;
    unknown04 = 0.0f;
    unknown08 = 1.0f;
  }

  // Inferred role: empties the slot and gives it another arts, false when it holds that one already; original name unknown.
  bool unknown003(u32 id) {
    if (unknown00_0 == id) {
      return false;
    }
    unknown002();
    unknown00_0 = id;
    return true;
  }

  u32 unknown00_0 : 11;            // Inferred role: arts id; original member name unknown.
  u32 unknown01_3 : 3;             // Inferred role: data type; original member name unknown.
  u32 unknown01_6 : 4;             // Inferred role: slot; original member name unknown.
  u32 unknown02_2 : 3;             // Inferred role: base level; original member name unknown.
  u8 unknown02_5 : 3;              // Inferred role: level; original member name unknown.
  u32 unknown03_0 : 7;             // Inferred role: character id; original member name unknown.
  u32 unknown03_7 : 1;             // Inferred role: lock flag; original member name unknown.
  f32 unknown04;                   // Inferred role: recast; original member name unknown.
  f32 unknown08;                   // Inferred role: recast rate; original member name unknown.
  u16 unknown0c[ARTS_LEVEL_COUNT]; // Inferred role: recast frames; original member name unknown.
};

struct ARTS_PALETTE_DATA {
  ARTS_PALETTE_DATA() : unknown00(gf::unknown020), unknown230_0(0), unknown232_3(0), unknown233_0(0) {}

  void AddAllRecast(f32 recast, bool isRate);
  bool AddArtsRecast(f32 recast, bool isRate, int exceptSlot);
  void AddSupportRecast(f32 recast, bool isRate);
  void ResetAllRecast();
  void ResetArtsRecast(bool isStart);
  void ResetSupportRecast();
  const ARTS_SLOT_DATA &GetSlotDataConst(int slot, bool isTalent) const;
  const ARTS_SLOT_DATA *GetSupportSlotDataConst(int slot) const;
  bool IsEnableHealArts(bool isRecastEnd) const;

  // Inferred role: non-const access to a slot; original name unknown.
  ARTS_SLOT_DATA *unknown001(int slot, bool isTalent) const { return const_cast<ARTS_SLOT_DATA *>(&GetSlotDataConst(slot, isTalent)); }

  gf::GF_OBJ_HANDLE *unknown00; // Inferred role: palette user; original member name unknown.
  ARTS_SLOT_DATA unknown08[19]; // Inferred role: arts slots; original member name unknown.
  ARTS_SLOT_DATA unknown1d0;    // Inferred role: level 4 special attack slot; original member name unknown.
  ARTS_SLOT_DATA unknown1e8[3]; // Inferred role: support slots; original member name unknown.
  u32 unknown230_0 : 19;        // Inferred role: blade flag; original member name unknown.
  u32 unknown232_3 : 5;         // Inferred role: last slot with an arts; original member name unknown.
  u32 unknown233_0 : 8;         // Inferred role: fight combo flags; original member name unknown.
};

static_assert(sizeof(ARTS_DATA::HIT_DATA) == 0x6, "");
static_assert(sizeof(ARTS_DATA::SPECIAL_DATA) == 0x30, "");
static_assert(offsetof(ARTS_DATA, unknownb8_0) == 0xb8, "");
static_assert(offsetof(ARTS_DATA, unknown20) == 0x20, "");
static_assert(offsetof(ARTS_DATA, unknown30) == 0x30, "");
static_assert(offsetof(ARTS_DATA, unknown90) == 0x90, "");
static_assert(sizeof(ARTS_DATA) == 0xe8, "");
static_assert(sizeof(ARTS_SLOT_DATA) == 0x18, "");
static_assert(offsetof(ARTS_PALETTE_DATA, unknown1d0) == 0x1d0, "");
static_assert(offsetof(ARTS_PALETTE_DATA, unknown1e8) == 0x1e8, "");
static_assert(sizeof(ARTS_PALETTE_DATA) == 0x238, "");

} // namespace btl
