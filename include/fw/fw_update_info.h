#pragma once
#include "types.h"

namespace fw {

struct UpdateInfo {
  f32 unknown00; // Inferred role: frame time; original member name unknown.
  f32 unknown04; // Inferred role: delta time; original member name unknown.
  f32 unknown08; // Inferred role: speed; original member name unknown.

  // Inferred role: the frame time or the delta time; original name unknown.
  f32 unknown001(bool isFrameTime) const { return isFrameTime ? unknown00 : unknown04; }
};

static_assert(sizeof(UpdateInfo) == 0x0c, "");

} // namespace fw
