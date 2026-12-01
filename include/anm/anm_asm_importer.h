#pragma once
#include <stddef.h>

#include "types.h"

namespace anm {

struct ResStateArray;

class AsmImporter {
public:
  // Inferred role: header of a resolved ASM binary; original type name unknown.
  struct unknown001 {
    u32 unknown00;                  // Inferred role: version; original member name unknown.
    char unknown04[4];              // Inferred role: magic "ASMB"; original member name unknown.
    ResStateArray *m_resStateArray; // Inferred role: p res state array; named after the game type (decision 58).
  };

  // Returns the ResStateArray stored at +0x8 of the resolved binary after the ASMB magic check. It is the first argument of
  // Factory::createASMResource, and ResASM::ResASM stores it at +0x20; the ResASM is the output of createASMResource.
  static ResStateArray *import(void *data);
  static bool restore(void *data);
};

static_assert(offsetof(AsmImporter::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(AsmImporter::unknown001, m_resStateArray) == 0x08, "");
// The game reads the pointer at +0x8 as a 64-bit load (0x71009571cc), so it reads +0x0 to +0xf and nothing is padding.
static_assert(sizeof(AsmImporter::unknown001) == 0x10, "");

} // namespace anm
