#pragma once
#include "mm_mtl/singleton.h"
#include "types.h"
#include <stddef.h>

namespace btl {

class BtlSystemBalanceAccess : public mm::mtl::PtrSingleton<BtlSystemBalanceAccess> {
public:
  // Inferred role: one of two groups of three rows; original name unknown.
  struct unknown000 {
    u16 unknown00; // Role and original member name unknown.
    u8 unknown02;  // Role and original member name unknown.
    u8 unknown03;  // Role and original member name unknown.
  };

  BtlSystemBalanceAccess();
  ~BtlSystemBalanceAccess();
  static void Create();
  void Initialize();
  static void Destroy();
  void Finalize();
  bool IsOneBoundEnemy(u32 enemy) const;
  int IsSpSizeEnemy(u32 enemy) const;
  bool IsSpKizunaLineEnemy(u32 enemy) const;
  bool IsSpForceLandEnemy(u32 enemy) const;
  bool IsSpBenkeiWeapondEnemy(u32 enemy) const;

  // Inferred role: adds the damage rate of the chain of the last arts success to a rate.
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // User: BattleCharacter::ActionArts (0x71000393f0). Written out there (two operand orders) or as a file-local function, the addition of 0 moves into the branch which reads the table (904
  // instructions against 906).
  f32 addChainRate(f32 rate, int chain) const {
    f32 bonus = 0.0f;
    if (static_cast<u8>(chain) <= 2) {
      bonus = unknown69[chain] * 0.01f;
    }
    return rate + bonus;
  }

  // Each member holds a row of BTL_SystemBalance, read by Initialize.
  f32 unknown08;           // Row 1; role and original member name unknown.
  f32 unknown0c;           // Row 2; role and original member name unknown.
  f32 unknown10;           // Row 3; inferred role: resistant attribute damage rate; original member name unknown.
  f32 unknown14;           // Row 4; role and original member name unknown.
  f32 unknown18;           // Row 5; role and original member name unknown.
  f32 unknown1c;           // Row 6; role and original member name unknown.
  f32 unknown20;           // Row 7; inferred role: critical damage rate; original member name unknown.
  f32 unknown24;           // Row 8; role and original member name unknown.
  f32 unknown28;           // Row 9; role and original member name unknown.
  u8 unknown2c;            // Row 10; inferred role: enemy guard stability; original member name unknown.
  u16 unknown2e;           // Row 11; role and original member name unknown.
  u16 unknown30;           // Row 12; role and original member name unknown.
  u16 unknown32;           // Row 13; role and original member name unknown.
  u8 unknown34;            // Row 14; inferred role: elemental value max; original member name unknown.
  f32 unknown38;           // Row 15; role and original member name unknown.
  f32 unknown3c;           // Row 16; role and original member name unknown.
  u8 unknown40;            // Row 17; inferred role: resistant attribute max HP; original member name unknown.
  u8 unknown41;            // Row 18; inferred role: ball scale min; original member name unknown.
  u16 unknown42;           // Row 19; inferred role: ball scale max; original member name unknown.
  u16 unknown44;           // Row 20; role and original member name unknown.
  u16 unknown46;           // Row 21; role and original member name unknown.
  u16 unknown48;           // Row 22; role and original member name unknown.
  u8 unknown4a;            // Row 23; role and original member name unknown.
  u8 unknown4b;            // Row 24; role and original member name unknown.
  u8 unknown4c;            // Row 25; role and original member name unknown.
  u8 unknown4d;            // Row 26; role and original member name unknown.
  u8 unknown4e;            // Row 27; role and original member name unknown.
  u8 unknown4f[3];         // Rows 28 to 30; role and original member name unknown.
  f32 unknown54;           // Row 31; role and original member name unknown.
  f32 unknown58;           // Row 32; role and original member name unknown.
  u8 unknown5c;            // Row 33; role and original member name unknown.
  u8 unknown5d;            // Row 34; role and original member name unknown.
  u8 unknown5e;            // Row 35; role and original member name unknown.
  u8 unknown5f;            // Row 36, value / 10000; role and original member name unknown.
  u8 unknown60;            // Row 36, value % 10000; role and original member name unknown.
  u8 unknown61;            // Row 37, value / 10000; role and original member name unknown.
  u8 unknown62;            // Row 37, value % 10000; role and original member name unknown.
  u8 unknown63;            // Row 38, value / 10000; role and original member name unknown.
  u8 unknown64;            // Row 38, value % 10000; role and original member name unknown.
  u8 unknown65[3];         // Rows 39 to 41; role and original member name unknown.
  u8 unknown68;            // Row 42; inferred role: chain attack seconds; original member name unknown.
  u8 unknown69[3];         // Rows 43 to 45; role and original member name unknown.
  unknown000 unknown6c[2]; // Rows 58 to 63; role and original member name unknown.
  u16 unknown74;           // Row 46; role and original member name unknown.
  u16 unknown76;           // Row 47; inferred role: chain attack bonus rate; original member name unknown.
  u16 unknown78;           // Row 66; role and original member name unknown.
  u8 unknown7a;            // Row 48; role and original member name unknown.
  u8 unknown7b;            // Row 49; role and original member name unknown.
  u8 unknown7c;            // Row 50; role and original member name unknown.
  u8 unknown7d;            // Row 51; role and original member name unknown.
  u8 unknown7e;            // Row 64; role and original member name unknown.
  u8 unknown7f;            // Row 65; role and original member name unknown.
  u8 unknown80;            // Row 52; role and original member name unknown.
  u8 unknown81[5];         // Rows 53 to 57; role and original member name unknown.
  u8 unknown86[3];         // Rows 67 to 69; role and original member name unknown.
  u16 unknown8a;           // Row 70; role and original member name unknown.
  u16 unknown8c;           // Row 73; role and original member name unknown.
  u16 unknown8e;           // Row 74; role and original member name unknown.
  u16 unknown90;           // Row 72; role and original member name unknown.
  s16 unknown92;           // Row 77; inferred role: hate of HateFluctuate type 1, in percent; original member name unknown.
  u8 unknown94;            // Row 71; role and original member name unknown.
  u8 unknown95;            // Row 75; inferred role: hate of HateFluctuate type 0, in percent; original member name unknown.
  u8 unknown96;            // Row 76; inferred role: hate of HateFluctuate type 3, in percent; original member name unknown.
  u8 unknown97;            // Row 78; role and original member name unknown.
  u8 unknown98;            // Row 79; role and original member name unknown.
  u8 unknown99;            // Row 80; role and original member name unknown.
  u8 unknown9a;            // Row 81; role and original member name unknown.
  u8 unknown9b;            // Row 82; role and original member name unknown.
  u8 unknown9c;            // Row 83; role and original member name unknown.
  u8 unknown9d;            // Row 84; role and original member name unknown.
  u8 unknown9e;            // Row 85; role and original member name unknown.
  u8 unknown9f;            // Row 86; role and original member name unknown.
  u8 unknowna0;            // Row 87; role and original member name unknown.
  u8 unknowna1;            // Row 88; role and original member name unknown.
  u8 unknowna2;            // Row 89; role and original member name unknown.
  u16 unknowna4;           // Row 95; role and original member name unknown.
  u16 unknowna6;           // Row 99; inferred role: blow land height rate; original member name unknown.
  u16 unknowna8;           // Row 100; inferred role: return home height limit, in hundredths; original member name unknown.
  u16 unknownaa;           // Row 101; role and original member name unknown.
  u8 unknownac;            // Row 102; role and original member name unknown.
  u8 unknownad;            // Row 90; inferred role: chest height rate of the field death in water for land enemies; original member name unknown. Evidence: 0x710051b084.
  u8 unknownae;            // Row 91; inferred role: the same rate for the move type 2; original member name unknown. Evidence: 0x710051b098.
  u8 unknownaf;            // Row 92; inferred role: blade timer 2; original member name unknown.
  u8 unknownb0;            // Row 93; inferred role: blade timer 3; original member name unknown.
  u8 unknownb1;            // Row 94; role and original member name unknown.
  u8 unknownb2;            // Row 96; role and original member name unknown.
  u8 unknownb3;            // Row 97; role and original member name unknown.
  u8 unknownb4;            // Row 98; role and original member name unknown.
  u16 unknownb6[2];        // Inferred role: one bound enemy ids; original member name unknown.
  u16 unknownba[1];        // Inferred role: SP size enemy ids; original member name unknown.
  u16 unknownbc[2];        // Inferred role: SP kizuna line enemy ids; original member name unknown.
  u16 unknownc0[2];        // Inferred role: SP force land enemy ids; original member name unknown.
  u16 unknownc4[1];        // Inferred role: SP benkei weapon enemy ids; original member name unknown.
  u16 unknownc6[8];        // Inferred role: system message text ids; original member name unknown.
  f32 unknownd8;           // Row 119; role and original member name unknown.
  f32 unknowndc;           // Row 124; inferred role: dying HP rate; original member name unknown.
  f32 unknowne0;           // Row 130; role and original member name unknown.
  u8 unknowne4;            // Row 120; role and original member name unknown.
  u8 unknowne5;            // Row 121; role and original member name unknown.
  u8 unknowne6;            // Row 122; role and original member name unknown.
  u8 unknowne7;            // Row 123; inferred role: revive heal rate, in percent; original member name unknown.
  u8 unknowne8;            // Row 125; role and original member name unknown.
  u8 unknowne9;            // Row 126; role and original member name unknown.
  u8 unknownea;            // Row 127; role and original member name unknown.
  u8 unknowneb;            // Row 128; role and original member name unknown.
  u8 unknownec;            // Row 129; role and original member name unknown.
  u8 unknowned;            // Row 131; role and original member name unknown.
  u8 unknownee;            // Row 132; role and original member name unknown.
  u8 unknownef;            // Row 133; role and original member name unknown.
};

static_assert(offsetof(BtlSystemBalanceAccess, unknown08) == 0x08, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown2c) == 0x2c, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown34) == 0x34, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown42) == 0x42, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown5f) == 0x5f, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown74) == 0x74, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown80) == 0x80, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknown92) == 0x92, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknowna6) == 0xa6, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknownb6) == 0xb6, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknownc6) == 0xc6, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknownd8) == 0xd8, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknowne0) == 0xe0, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknowne7) == 0xe7, "");
static_assert(offsetof(BtlSystemBalanceAccess, unknownef) == 0xef, "");
static_assert(sizeof(BtlSystemBalanceAccess) == 0xf0, "");

} // namespace btl
