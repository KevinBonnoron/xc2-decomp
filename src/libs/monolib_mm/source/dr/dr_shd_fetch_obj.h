#pragma once
#include <stddef.h>

#include "dr/dr_res_fetch.h"
#include "types.h"

namespace ml {

// Inferred type: 64 bits, one per vertex attribute type of a fetch object; the original type name is unknown.
struct unknown203 {
  u32 unknown00[2]; // Inferred role: bit words; original member name unknown.

  unknown203() : unknown00() {}
  unknown203(u32 first, u32 second) {
    unknown00[0] = first;
    unknown00[1] = second;
  }

  bool operator==(const unknown203 &other) const { return unknown00[0] == other.unknown00[0] && unknown00[1] == other.unknown00[1]; }
};

// Inferred type: what DrShdFetchMan::createFetchObj (0x710089ca20) compares to share a fetch object; the original type name is unknown.
// The words are read one by one there (ldr w10, [x22, #0x10], then [x22, #0x14], [x22, #0x18]): as members of DrShdFetchObj itself they have its
// 8-byte alignment and the loads are widened to ldr x.
struct unknown205 {
  unknown203 unknown00; // Inferred role: vertex attribute types; original member name unknown.
  u32 unknown08;        // Inferred role: vertex size; original member name unknown.

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves;
  // rename if a sibling build gives a symbol. User: DrShdFetchMan::createFetchObj (0x710089ca20). Without it the comparison written in the
  // search has 96 of 98 instructions aligned (1 form).
  bool matches(const unknown203 &bits, u32 size) const { return unknown00 == bits && unknown08 == size; }
};

class DrShdFetchObj {
public:
  DrShdFetchObj(u32 first, u32 second, u32 third, int num, const MdsMatVertexInfo *infos);
  ~DrShdFetchObj();

  DrShdFetchObj *unknown00; // Inferred role: previous fetch object of DrShdFetchMan; original member name unknown.
  DrShdFetchObj *unknown08; // Inferred role: next fetch object of DrShdFetchMan; original member name unknown.
  unknown205 unknown10;     // Inferred role: the three first constructor arguments; original member name unknown.
  s32 unknown1c;            // Inferred role: reference count, set to 1 by the constructor; original member name unknown.
  DrResFetch m_fetch;       // Inferred role: fetch; named after the game accessor ml::DrShdMdoDecRes::getFetch.
};

static_assert(offsetof(DrShdFetchObj, unknown10) == 0x10, "");
static_assert(sizeof(unknown205) == 0x0c, "");
static_assert(offsetof(DrShdFetchObj, unknown1c) == 0x1c, "");
static_assert(offsetof(DrShdFetchObj, m_fetch) == 0x20, "");

} // namespace ml
