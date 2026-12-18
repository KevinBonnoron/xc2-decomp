#include "anm/anm_skeleton_importer.h"

#include <new>
#include <string.h>

#include "anm/anm_reference_object.h"
#include "anm/anm_skeleton.h"
#include "bin/bin_binary_resolver.h"

namespace anm {

Skeleton *SkeletonImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "SKEL", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 6) {
    return nullptr;
  }
  SerialiseArg arg;
  new (binary->m_skeleton) Skeleton(arg);
  return binary->m_skeleton;
}

bool SkeletonImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }
} // namespace anm
