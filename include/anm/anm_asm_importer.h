#pragma once
#include <stddef.h>

#include "types.h"

namespace anm {

struct ResStateArray;

class AsmImporter {
public:
  // Inferred role: header of a resolved ASM binary; original type name unknown.
  struct unknown001 {
    u32 unknown00;            // Inferred role: version; original member name unknown.
    char unknown04[4];        // Inferred role: magic "ASMB"; original member name unknown.
    ResStateArray *unknown08; // Inferred role: p res state array; original member name unknown.
  };

  // Returns the ResStateArray stored at +0x8 of the resolved binary after the ASMB magic check. It is the first argument of
  // Factory::createASMResource, and ResASM::ResASM stores it at +0x20; the ResASM is the output of createASMResource.
  static ResStateArray *import(void *data);
  static bool restore(void *data);
};

static_assert(offsetof(AsmImporter::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(AsmImporter::unknown001, unknown08) == 0x08, "");
// Reconstructed size: the game reads only +0x0 to +0xb, so the tail padding is inferred.
static_assert(sizeof(AsmImporter::unknown001) == 0x10, "");

} // namespace anm
