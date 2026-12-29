#pragma once
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "types.h"
#include <stddef.h>

namespace fw {
class CommonResource;
}

namespace gmk {

constexpr int BDAT_TYPE_UNKNOWN_1 = 1; // Inferred role: bdat type u8; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_2 = 2; // Inferred role: bdat type u16; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_3 = 3; // Inferred role: bdat type u32; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_4 = 4; // Inferred role: bdat type s8; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_5 = 5; // Inferred role: bdat type s16; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_6 = 6; // Inferred role: bdat type s32; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_7 = 7; // Inferred role: bdat type string; original name unknown.
constexpr int BDAT_TYPE_UNKNOWN_8 = 8; // Inferred role: bdat type f32; original name unknown.

inline f32 toBdatF32(unsigned long value) {
  union {
    unsigned long value;
    f32 valueF32;
  } bits;
  bits.value = value;
  return bits.valueF32;
}

// Inferred role: the f32 of a row of the first column of BDAT_FLD_WILDCARD_DATA; original name unknown.
inline f32 unknown921(int id) { return Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_WILDCARD_DATA), 0, id, BDAT_TYPE_UNKNOWN_8).valueF32; }

// Inferred role: the u16 of a row of the second column of BDAT_FLD_WILDCARD_DATA; original name unknown.
inline u16 unknown922(int id) { return Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_WILDCARD_DATA), 1, id, BDAT_TYPE_UNKNOWN_2).valueU16; }

class GmkBdat {
public:
  struct CreateInfo {
    CreateInfo() : unknown108(-1) {}

    bool isValid() const { return m_ALLOC_HANDLE.isValid() && unknown04.length() > 0 && unknown108 >= 0; }

    mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: memory; original member name unknown.
    mm::mtl::FixStr<256> unknown04;   // Inferred role: path; original member name unknown.
    int unknown108;                   // Inferred role: bdat id; original member name unknown.
  };

  virtual ~GmkBdat() { dispose(); }

  bool isValid() const;
  bool create(const CreateInfo &info);
  void dispose();
  void update(f32 deltaTime);
  GmkBdat(const CreateInfo *info);
  void seqWaitResourceLoaded(f32 deltaTime);

  CreateInfo m_createInfo;          // Inferred role: create info; original member name unknown.
  fw::CommonResource *unknown118;   // Inferred role: resource; original member name unknown.
  void *unknown120;                 // Inferred role: data; original member name unknown.
  void (GmkBdat::*unknown128)(f32); // Inferred role: seq; original member name unknown.
};

static_assert(sizeof(GmkBdat::CreateInfo) == 0x10c, "");
static_assert(offsetof(GmkBdat, m_createInfo) == 0x8, "");
static_assert(offsetof(GmkBdat, unknown118) == 0x118, "");
static_assert(offsetof(GmkBdat, unknown128) == 0x128, "");
static_assert(sizeof(GmkBdat) == 0x138, "");

} // namespace gmk
