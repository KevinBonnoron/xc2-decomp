#pragma once
#include <stddef.h>

#include "types.h"

namespace gf {

struct GF_OBJ_HANDLE;

// Layout evidence: GfWeapon::getRscRight (0x7100355058) and getRscLeft (0x71003550e8) pick one of two handle tables by the byte at 0xa8
// and read its first and second handle; the rest of the class is unknown.
class GfWeapon {
public:
  virtual ~GfWeapon();

  // Inferred role: handle of the right (0) or left (1) weapon object; original name unknown.
  GF_OBJ_HANDLE *unknown001(int hand) const { return (unknowna8 ? unknown58 : unknown08)[hand]; }

  GF_OBJ_HANDLE *unknown08[10]; // Inferred role: weapon object handles; original member name unknown.
  GF_OBJ_HANDLE *unknown58[10]; // Inferred role: second weapon object handles; original member name unknown.
  u8 unknowna8;                 // Inferred role: selects the second table; original member name unknown.
};

static_assert(offsetof(GfWeapon, unknown08) == 0x8, "");
static_assert(offsetof(GfWeapon, unknown58) == 0x58, "");
static_assert(offsetof(GfWeapon, unknowna8) == 0xa8, "");

} // namespace gf
