#pragma once
#include "mm/mm_std_base.h"
#include "mm_math/mm_quat.h"
#include "types.h"

namespace mm {

// __LINE__ must be 86 as in the original header: it is the line argument of the assert.
#line 85
inline Quat Quat::unknown002(const Quat &qa) {
  MM_ASSERT(!qa.isZero());
  f32 scale = 1.0f / (qa.x * qa.x + qa.y * qa.y + qa.z * qa.z + qa.w * qa.w);
  Quat result;
  result.x = -(qa.x * scale);
  result.y = -(qa.y * scale);
  result.z = -(qa.z * scale);
  result.w = qa.w * scale;
  return result;
}

inline void Quat::inverse(Quat &qa) { qa = unknown002(qa); }

} // namespace mm
