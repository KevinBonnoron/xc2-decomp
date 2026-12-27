#pragma once

#include "types.h"

namespace ml {

// Inferred role: cubic hermite value at frame between two animation keys (value unknown08, out tangent unknown00, in tangent unknown04, frame unknown0c); original name unknown.
template <typename T> inline f32 unknown201(const T *prev, const T *key, f32 frame) {
  f32 prevFrame = prev->unknown0c;
  f32 length = key->unknown0c - prevFrame;
  f32 t = (frame - prevFrame) / length;
  f32 t2 = t * t;
  f32 t3 = t * t2;
  f32 h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;
  f32 h10 = t3 - 2.0f * t2 + t;
  f32 h01 = 3.0f * t2 - 2.0f * t3;
  f32 h11 = t3 - t2;
  return prev->unknown08 * h00 + prev->unknown00 * h10 + key->unknown08 * h01 + key->unknown04 * h11;
}

} // namespace ml
