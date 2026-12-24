#pragma once
#include "types.h"

namespace mm {

// Evidence: the game symbol _ZN2mm5Mat348identityE (0x7100f76440) is a 0x30 byte read-only object holding three rows of four floats: (1, 0, 0, 0),
// (0, 1, 0, 0) and (0, 0, 1, 0); effect::SystemManager::updateCam copies it with one 0x30 byte memcpy. Member name unknown.
struct alignas(16) Mat34 {
  static const Mat34 identity; // Name from the game symbol _ZN2mm5Mat348identityE.

  f32 rows[3][4];
};

static_assert(sizeof(Mat34) == 0x30, "");

} // namespace mm
