#pragma once

#include "anm/anm_array-inl.h"
#include "types.h"

namespace fw {

// Declared from the parameter type of gf::checkSoundTriggerPlayer; only the leading name is read so far.
struct ResSoundTriggerInfo {
  const char *unknown00; // Inferred role: asm state name; original member name unknown.
  u8 _08[0x40 - 0x8];
};

// Inferred role: sound trigger at an animation frame; original type name unknown.
struct unknown014 : ResSoundTriggerInfo {
  u32 unknown40; // Inferred role: frame; original member name unknown.
  u8 _44[0x50 - 0x44];
};

class SoundResTriggerImporter {
public:
  // Inferred role: sound triggers of one animation set, from the loop of GfExtendPacking::registerSoundTrigger over three arrays; original type name unknown.
  struct unknown001 {
    anm::Array<ResSoundTriggerInfo> unknown00; // Inferred role: state enter triggers; original member name unknown.
    anm::Array<ResSoundTriggerInfo> unknown10; // Inferred role: state leave triggers; original member name unknown.
    anm::Array<unknown014> unknown20;          // Inferred role: frame triggers; original member name unknown.
  };
  // Inferred role: header of the sound trigger binary; original type name unknown.
  struct unknown002;

  static unknown001 *importBinary(void *data);
};

} // namespace fw
