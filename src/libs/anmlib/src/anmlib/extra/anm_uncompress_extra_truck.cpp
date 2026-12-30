#include "anm/anm_uncompress_extra_truck.h"

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_uncompress_animation.h"
#include "mm/mm_std_base.h"

namespace anm {

void UncompressExtraTruck::sampleTrucks(f32 time, const Binding &binding, const ExtraBinding &extraBinding, u32 count, f32 *values) const {
#line 27
  MM_ASSERT(binding.m_pAnimation);
  u32 first;
  f32 t = UncompressAnimation::unknown001(binding.m_pAnimation->unknown010(time), first);
  u32 frameCount = binding.m_pAnimation->unknown2c;
  u32 stride = unknown18.size() / frameCount;
  u32 second = UncompressAnimation::unknown002(first, frameCount);
  for (u32 i = 0; i < count; ++i) {
    s16 index = extraBinding.unknown08[i];
    if (index >= 0) {
      values[i] = (1.0f - t) * unknown18[first * stride + index] + t * unknown18[second * stride + index];
    }
  }
}

} // namespace anm
