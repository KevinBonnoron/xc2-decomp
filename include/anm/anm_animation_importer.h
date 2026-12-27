#pragma once
#include <stddef.h>

#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

class Binding;
class XmlInterface;

class AnimationImporter {
public:
  // Inferred role: header of a resolved animation binary; original type name unknown.
  struct unknown001 {
    u32 unknown00;      // Inferred role: version; original member name unknown.
    char unknown04[4];  // Inferred role: magic "ANIM"; original member name unknown.
    Binding *m_binding; // Inferred role: p binding; named after the game type (decision 58).
  };

  static Binding *import(void *data);
  static Binding *importXML(const char *path, XmlInterface &xml, mm::mtl::IAllocator *allocator);
  static bool restore(void *data);
};

static_assert(offsetof(AnimationImporter::unknown001, unknown04) == 0x04, "");
static_assert(offsetof(AnimationImporter::unknown001, m_binding) == 0x08, "");
// The game reads the version word at +0x0, the magic at +0x4 and the whole pointer at +0x8, so the size is fixed by those reads.
static_assert(sizeof(AnimationImporter::unknown001) == 0x10, "");

} // namespace anm
