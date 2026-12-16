#include "anm/anm_asm_importer.h"

#include <string.h>

#include "bin/bin_binary_resolver.h"

namespace anm {

ResStateArray *AsmImporter::import(void *data) {
  unknown001 *binary = static_cast<unknown001 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "ASMB", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 7) {
    return nullptr;
  }
  return binary->m_resStateArray;
}

bool AsmImporter::restore(void *data) { return bin::BinaryResolver::restore(data); }

} // namespace anm
