#pragma once
#include <stddef.h>

#include "types.h"

namespace ml {
class DrResEtcPamObj;
struct MdoWrkMatRes;

class DrResMdoMorpObj {
public:
  // Inferred role: resource header holding the offset of the morph table; original type name unknown.
  struct unknown001 {
    u8 _00[0x80];
    u32 unknown80; // Inferred role: offset of the morph table; original member name unknown.
  };

  // Inferred role: morph table; original type name unknown.
  struct unknown002 {
    u32 unknown00; // Inferred role: offset of the parameter descriptions from the table; original member name unknown.
    s32 unknown04; // Inferred role: morph count; original member name unknown.
    u32 unknown08; // Inferred role: flags, bit 0 is stored in DrResMdoMorpObj::unknown02; original member name unknown.
  };

  // Inferred role: morph parameter description; original type name unknown.
  struct unknown003 {
    u32 unknown00; // Inferred role: offset of the first data block from the table; original member name unknown.
    u32 unknown04; // Inferred role: offset of the second data block from the table; original member name unknown.
    u32 unknown08; // Inferred role: parameter type in the low 16 bits and parameter index in the high 16 bits; original member name unknown.
    u8 _0c[0x1c - 0x0c];
  };

  // Inferred role: morph entry; original type name unknown.
  struct unknown004 {
    f32 unknown00;               // Inferred role: current parameter; original member name unknown.
    f32 unknown04;               // Inferred role: previous parameter; original member name unknown.
    const u8 *unknown08;         // Inferred role: first data block; original member name unknown.
    const u8 *unknown10;         // Inferred role: second data block; original member name unknown.
    const unknown003 *unknown18; // Inferred role: parameter description; original member name unknown.

    // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
    // Role: stores the pointer of the first or second data block of the entry. Its only user is DrResMdoMorpObj::setup (0x7100871fb4, also inlined in create 0x7100872074). Form tried without the
    // helpers, plain `unknown08[i].unknown08 = table + entry->unknown00;` stores (and the same through a reference local): 42 instructions but 4 rows differ, clang loads the entry word before
    // this->unknown08 where the game (0x7100872008 to 0x7100872030) reloads this->unknown08 first; a call on the element evaluates the object before the argument: 42=42.
    void setFirstBlock(const u8 *data) { unknown08 = data; }
    void setSecondBlock(const u8 *data) { unknown10 = data; }
  };

  DrResMdoMorpObj();
  ~DrResMdoMorpObj();
  void update(MdoWrkMatRes *matRes, DrResEtcPamObj *pamObj);
  static u32 calcWorkSize(const u8 *resource);
  int setup(const u8 *resource, u8 *work);
  static int create(u8 *work, const u8 *resource);
  static void release(DrResMdoMorpObj *&morpObj);

  u8 unknown00; // Inferred role: state; original member name unknown.
  u8 unknown01; // Inferred role: state; original member name unknown.
  u8 unknown02; // Inferred role: flag; original member name unknown.
  u8 _03[0x08 - 0x03];
  unknown004 *unknown08; // Inferred role: morph array; original member name unknown.
  u32 unknown10;         // Inferred role: morph count; original member name unknown.
  u8 _14[0x18 - 0x14];
};

static_assert(sizeof(DrResMdoMorpObj::unknown004) == 0x20, "");
static_assert(offsetof(DrResMdoMorpObj::unknown003, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoMorpObj, unknown01) == 0x01, "");
static_assert(offsetof(DrResMdoMorpObj, unknown02) == 0x02, "");
static_assert(offsetof(DrResMdoMorpObj, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoMorpObj, unknown10) == 0x10, "");
static_assert(sizeof(DrResMdoMorpObj) == 0x18, "");

} // namespace ml
