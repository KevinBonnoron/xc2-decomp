#pragma once
#include <stddef.h>

#include "types.h"

namespace anm {

class Skeleton;

class SkeletonImporter {
public:
  // Inferred role: header of a resolved Skeleton binary; original type name unknown.
  struct unknown001 {
    u32 unknown00;        // Inferred role: version; original member name unknown.
    char unknown04[4];    // Inferred role: magic "SKEL"; original member name unknown.
    Skeleton *m_skeleton; // Inferred role: p skeleton rebuilt in place; named after the game type (decision 58).
  };
  // Returns the Skeleton stored at +0x8 of the resolved binary; the game checks the SKEL magic first.
  static Skeleton *import(void *data);
  static bool restore(void *data);
};

static_assert(offsetof(SkeletonImporter::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(SkeletonImporter::unknown001, m_skeleton) == 0x08, "");
// The game reads the version word at +0x0, the magic at +0x4 and the whole pointer at +0x8, so nothing is padding.
static_assert(sizeof(SkeletonImporter::unknown001) == 0x10, "");

} // namespace anm
