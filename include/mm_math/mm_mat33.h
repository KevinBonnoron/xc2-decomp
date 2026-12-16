#pragma once
#include "types.h"

namespace mm {

// Evidence: the game symbol _ZN2mm5Mat338identityE (0x7100f763c0) is a 0x30 byte read-only object holding the words 1, 0, 0, 0, 1, 0, 0, 0, 1,
// and LayerObjFont::updateShaderParms copies it with 64 bit loads, so nine floats are 16-aligned (sizeof 0x30). Member name unknown.
// Layout evidence of the rows: mm::Aabb::transform(const Mat33 &) (1.0.0: 0x71006fc59c) reads nine floats at a row stride of 0xc;
// ptlib::emitter::EmitterObj::tryInverseMat33 (0x710091ef94) takes two of them.
struct alignas(16) Mat33 {
  static const Mat33 identity; // Name from the game symbol _ZN2mm5Mat338identityE.

  f32 rows[3][3];
};

static_assert(sizeof(Mat33) == 0x30, "");

} // namespace mm
