#include "anm/anm_animation_importer.h"

#include <new>
#include <string.h>

#include "anm/anm_animation.h"
#include "anm/anm_binding.h"
#include "anm/anm_cubic_animation.h"
#include "anm/anm_empty_animation.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_uncompress_animation.h"
#include "bin/bin_binary_resolver.h"

namespace anm {

Binding *AnimationImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "ANIM", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 4) {
    return nullptr;
  }
  SerialiseArg arg;
  // The game constructs the object in place in the loaded blob (0x7100950f10, 0x7100950f24, 0x7100950f30), hence
  // the cast away from the binding's const pointer. The switch reads the implementation tag, whose getImplType()
  // values are 0 uncompress, 1 cubic and 2 empty.
  Animation *animation = const_cast<Animation *>(binary->m_binding->m_pAnimation);
  switch (animation->unknown20) {
  case 0:
    new (animation) UncompressAnimation(arg);
    break;
  case 1:
    new (animation) CubicAnimation(arg);
    break;
  case 2:
    new (animation) EmptyAnimation(arg);
    break;
  default:
    return nullptr;
  }
  return new (binary->m_binding) Binding(arg);
}

bool AnimationImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }

} // namespace anm
