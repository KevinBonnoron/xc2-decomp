#include "battle/btl_system_balance_access.h"

#include "battle/misc_battle.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "mm_math/mm_math.h"

namespace btl {

// Inferred role: the value of a row of BTL_SystemBalance, in thousandths when its Decimal column is set; original name unknown.
static inline f32 unknown001(u8 *bdat, int row) {
  f32 value = static_cast<s16>(Bdat::getValCheck(bdat, "Param", row, 5));
  bool decimal = static_cast<u8>(Bdat::getValCheck(bdat, "Decimal", row, 1));
  if (decimal) {
    value *= 0.001f;
  }
  return value;
}

BtlSystemBalanceAccess::BtlSystemBalanceAccess() {}

BtlSystemBalanceAccess::~BtlSystemBalanceAccess() {}

void BtlSystemBalanceAccess::Create() {
  // __LINE__ must be 47 as in the original file: its value changes the instruction order.
#line 47
  BtlSystemBalanceAccess *balance = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) BtlSystemBalanceAccess();
  balance->Initialize();
}

void BtlSystemBalanceAccess::Initialize() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_SYSTEM_BALANCE);

  unknown08 = unknown001(bdat, 1) * 0.01f;
  unknown0c = unknown001(bdat, 2) * 0.01f;
  unknown10 = unknown001(bdat, 3) * 0.01f;
  unknown14 = unknown001(bdat, 4) * 0.01f;
  unknown18 = unknown001(bdat, 5) * 0.01f;
  unknown1c = unknown001(bdat, 6) * 0.01f;
  unknown20 = unknown001(bdat, 7) * 0.01f;
  unknown24 = unknown001(bdat, 8) * 0.01f;
  unknown28 = (100.0f - unknown001(bdat, 9)) * 0.01f;
  unknown2c = unknown001(bdat, 10);
  unknown2e = unknown001(bdat, 11) - 100.0f;
  unknown30 = unknown001(bdat, 12) - 100.0f;
  unknown32 = unknown001(bdat, 13);
  unknown34 = unknown001(bdat, 14);
  unknown38 = unknown001(bdat, 15) * 0.01f;
  unknown3c = unknown001(bdat, 16) * mm::DEG_TO_RAD;
  unknown40 = unknown001(bdat, 17);
  unknown41 = unknown001(bdat, 18);
  unknown42 = unknown001(bdat, 19);
  unknown44 = unknown001(bdat, 20);
  unknown46 = unknown001(bdat, 21);
  unknown48 = unknown001(bdat, 22);
  unknown4a = unknown001(bdat, 23);
  unknown4b = unknown001(bdat, 24);
  unknown4c = unknown001(bdat, 25);
  unknown4d = unknown001(bdat, 26);
  unknown4e = unknown001(bdat, 27);
  for (int i = 0; i < 3; i++) {
    unknown4f[i] = unknown001(bdat, 28 + i);
  }
  unknown54 = unknown001(bdat, 31) * 0.01f;
  unknown58 = unknown001(bdat, 32) * 0.01f;
  unknown5c = unknown001(bdat, 33);
  unknown5d = unknown001(bdat, 34);
  unknown5e = unknown001(bdat, 35);
  int value0 = unknown001(bdat, 36);
  unknown5f = value0 / 10000;
  unknown60 = value0 % 10000;
  int value1 = unknown001(bdat, 37);
  unknown61 = value1 / 10000;
  unknown62 = value1 % 10000;
  int value2 = unknown001(bdat, 38);
  unknown63 = value2 / 10000;
  unknown64 = value2 % 10000;
  for (int i = 0; i < 3; i++) {
    unknown65[i] = unknown001(bdat, 39 + i);
  }
  unknown68 = unknown001(bdat, 42);
  for (int i = 0; i < 3; i++) {
    unknown69[i] = unknown001(bdat, 43 + i);
  }
  unknown74 = unknown001(bdat, 46) - 100.0f;
  unknown76 = unknown001(bdat, 47) - 100.0f;
  unknown78 = unknown001(bdat, 66);
  unknown7a = unknown001(bdat, 48);
  unknown7b = unknown001(bdat, 49);
  unknown7c = unknown001(bdat, 50);
  unknown7d = unknown001(bdat, 51);
  unknown7e = unknown001(bdat, 64);
  unknown7f = unknown001(bdat, 65);
  for (int i = 0; i < 3; i++) {
    unknown80[i][0] = unknown001(bdat, 52 + i * 2) * 0.2f;
    unknown80[i][1] = unknown001(bdat, 53 + i * 2) * 0.2f;
  }
  for (int i = 0; i < 2; i++) {
    unknown6c[i].unknown00 = unknown001(bdat, 58 + i * 3);
    unknown6c[i].unknown02 = unknown001(bdat, 59 + i * 3);
    unknown6c[i].unknown03 = unknown001(bdat, 60 + i * 3);
  }
  for (int i = 0; i < 3; i++) {
    unknown86[i] = unknown001(bdat, 67 + i);
  }
  unknown8a = unknown001(bdat, 70);
  unknown94 = unknown001(bdat, 71);
  unknown90 = unknown001(bdat, 72);
  unknown8c = unknown001(bdat, 73);
  unknown8e = unknown001(bdat, 74);
  unknown95 = unknown001(bdat, 75);
  unknown96 = unknown001(bdat, 76);
  unknown92 = -unknown001(bdat, 77);
  unknown97 = unknown001(bdat, 78);
  unknown98 = unknown001(bdat, 79);
  unknown99 = unknown001(bdat, 80);
  unknown9a = unknown001(bdat, 81);
  unknown9b = unknown001(bdat, 82);
  unknown9c = unknown001(bdat, 83);
  unknown9d = unknown001(bdat, 84);
  unknown9e = unknown001(bdat, 85);
  unknown9f = unknown001(bdat, 86);
  unknowna0 = unknown001(bdat, 87);
  unknowna1 = unknown001(bdat, 88);
  unknowna2 = unknown001(bdat, 89);
  unknownad = unknown001(bdat, 90);
  unknownae = unknown001(bdat, 91);
  unknownaf = unknown001(bdat, 92);
  unknownb0 = unknown001(bdat, 93);
  unknownb1 = unknown001(bdat, 94);
  unknowna4 = unknown001(bdat, 95);
  unknownb2 = unknown001(bdat, 96);
  unknownb3 = unknown001(bdat, 97);
  unknownb4 = unknown001(bdat, 98);
  unknowna6 = unknown001(bdat, 99);
  unknowna8 = unknown001(bdat, 100);
  unknownaa = unknown001(bdat, 101);
  unknownac = unknown001(bdat, 102);
  unknownb6[0] = unknown001(bdat, 103);
  unknownb6[1] = unknown001(bdat, 104);
  unknownba[0] = unknown001(bdat, 105);
  unknownbc[0] = unknown001(bdat, 106);
  unknownbc[1] = unknown001(bdat, 107);
  unknownc0[0] = unknown001(bdat, 108);
  unknownc0[1] = unknown001(bdat, 109);
  unknownc4[0] = unknown001(bdat, 110);
  // Ruling 8: written out; as a loop of 8 the function has 2320 instructions against 2435.
  unknownc6[0] = unknown001(bdat, 111);
  unknownc6[1] = unknown001(bdat, 112);
  unknownc6[2] = unknown001(bdat, 113);
  unknownc6[3] = unknown001(bdat, 114);
  unknownc6[4] = unknown001(bdat, 115);
  unknownc6[5] = unknown001(bdat, 116);
  unknownc6[6] = unknown001(bdat, 117);
  unknownc6[7] = unknown001(bdat, 118);
  unknownd8 = unknown001(bdat, 119);
  unknowne4 = unknown001(bdat, 120);
  unknowne5 = unknown001(bdat, 121);
  unknowne6 = unknown001(bdat, 122);
  unknowne7 = unknown001(bdat, 123);
  unknowndc = NextFloat(unknown001(bdat, 124) * 0.01f);
  unknowne8 = unknown001(bdat, 125);
  unknowne9 = unknown001(bdat, 126);
  unknownea = unknown001(bdat, 127);
  unknowneb = unknown001(bdat, 128);
  unknownec = unknown001(bdat, 129);
  unknowne0 = unknown001(bdat, 130);
  unknowned = unknown001(bdat, 131);
  unknownee = unknown001(bdat, 132);
  unknownef = unknown001(bdat, 133);
}

void BtlSystemBalanceAccess::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void BtlSystemBalanceAccess::Finalize() {}

bool BtlSystemBalanceAccess::IsOneBoundEnemy(u32 enemy) const {
  for (int i = 0; i < 2; i++) {
    if (unknownb6[i] == enemy) {
      return true;
    }
  }

  return false;
}

int BtlSystemBalanceAccess::IsSpSizeEnemy(u32 enemy) const {
  for (int i = 0; i < 1; i++) {
    if (unknownba[i] == enemy) {
      return i;
    }
  }

  return -1;
}

bool BtlSystemBalanceAccess::IsSpKizunaLineEnemy(u32 enemy) const {
  for (int i = 0; i < 2; i++) {
    if (unknownbc[i] == enemy) {
      return true;
    }
  }

  return false;
}

bool BtlSystemBalanceAccess::IsSpForceLandEnemy(u32 enemy) const {
  for (int i = 0; i < 2; i++) {
    if (unknownc0[i] == enemy) {
      return true;
    }
  }

  return false;
}

bool BtlSystemBalanceAccess::IsSpBenkeiWeapondEnemy(u32 enemy) const {
  for (int i = 0; i < 1; i++) {
    if (unknownc4[i] == enemy) {
      return true;
    }
  }

  return false;
}

} // namespace btl
