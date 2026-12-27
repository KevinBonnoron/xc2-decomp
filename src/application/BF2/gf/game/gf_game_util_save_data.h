#pragma once

#include <stddef.h>

#include "gf/field/gf_field_time.h"
#include "gf/field/gf_real_time.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace gf {

struct SDataGame;
struct SDataOption;
struct SDataSave;
struct SDataSystem;

// Original type name from the mangled symbol _ZN2gf18GfGameUtilSaveData19getSaveDataMenuInfoERNS_12SaveMenuInfoE (0x7100355d30); original member names unknown.
struct SaveMenuInfo {
  // Inferred role: party member row; original type name unknown.
  struct unknown001 {
    u16 unknown00;    // Inferred role: driver; original member name unknown.
    s16 unknown02;    // Inferred role: blade set; original member name unknown.
    u16 unknown04;    // Inferred role: level; original member name unknown.
    u16 unknown06[5]; // Inferred role: blades; original member name unknown.
  };

  SaveMenuInfo() : unknowna0(), unknowna8() {}

  unknown001 unknown00[10];                 // Inferred role: party members; original member name unknown.
  RealTime unknowna0;                       // Inferred role: save real time; original member name unknown.
  ElapseTime unknowna8;                     // Inferred role: elapse time; original member name unknown.
  u32 unknownac;                            // Inferred role: chapter flag; original member name unknown.
  u16 unknownb0;                            // Inferred role: chapter; original member name unknown.
  u16 unknownb2;                            // Inferred role: skip travel id; original member name unknown.
  bool unknownb4;                           // Inferred role: no save data exists; original member name unknown.
  mm::mtl::FixedVector<u16, 512> unknownb8; // Inferred role: watched theater events; original member name unknown.
  bool unknown4c0;                          // Inferred role: clear save data; original member name unknown.
};

static_assert(sizeof(SaveMenuInfo::unknown001) == 0x10, "");
static_assert(offsetof(SaveMenuInfo, unknowna0) == 0x0a0, "");
static_assert(offsetof(SaveMenuInfo, unknowna8) == 0x0a8, "");
static_assert(offsetof(SaveMenuInfo, unknownac) == 0x0ac, "");
static_assert(offsetof(SaveMenuInfo, unknownb0) == 0x0b0, "");
static_assert(offsetof(SaveMenuInfo, unknownb2) == 0x0b2, "");
static_assert(offsetof(SaveMenuInfo, unknownb4) == 0x0b4, "");
static_assert(offsetof(SaveMenuInfo, unknownb8) == 0x0b8, "");
static_assert(offsetof(SaveMenuInfo, unknown4c0) == 0x4c0, "");

class GfGameUtilSaveData {
public:
  static void setupGameSaveData(SDataSave &saveData);
  static void setupOptionSaveData(SDataOption &optionData);
  static void getSaveData(SDataGame &dataGame);
  static void getSaveData(SDataSystem &dataSystem);
  static SDataOption &getValidOptionData();
  static void flushOptionSaveData();
  static void setTitleSaveData(const SDataSave &saveData);
  static void getSaveDataMenuInfo(SaveMenuInfo &info);
};

} // namespace gf
