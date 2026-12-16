#pragma once
#include "types.h"

namespace mm {

// Name from the game symbol _ZN2mm6Mat44d8identityE (0x7100f76520, 0x80 bytes; also in torna and xc1de).
struct Mat44d {
  f64 rows[4][4];
};

} // namespace mm
