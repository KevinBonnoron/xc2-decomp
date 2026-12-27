#include "framework/sound/sound_res_trigger.h"

#include <string.h>

#include "bin/bin_binary_resolver.h"
#include "types.h"

namespace fw {

struct SoundResTriggerImporter::unknown002 {
  u32 unknown00;         // Inferred role: version, 1; original member name unknown.
  char unknown04[4];     // Inferred role: magic "SDTB"; original member name unknown.
  unknown001 *unknown08; // Inferred role: triggers; original member name unknown.
};

SoundResTriggerImporter::unknown001 *SoundResTriggerImporter::importBinary(void *data) {
  const unknown002 *binary = static_cast<const unknown002 *>(bin::BinaryResolver::resolve(data));
  if (binary == nullptr) {
    return nullptr;
  }
  if (memcmp(binary->unknown04, "SDTB", 4) != 0) {
    return nullptr;
  }
  if (binary->unknown00 != 1) {
    return nullptr;
  }
  return binary->unknown08;
}

} // namespace fw
