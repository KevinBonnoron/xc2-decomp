#include "anm/anm_uncompress_animation.h"

#include <math.h>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_binding.h"
#include "anm/anm_qs_transform.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"

namespace anm {
struct SerialiseArg;

UncompressAnimation::UncompressAnimation(mm::mtl::IAllocator *pAllocator) : Animation(pAllocator) {}

UncompressAnimation::UncompressAnimation(const SerialiseArg &arg) : Animation(arg), unknown48(arg) {}

void UncompressAnimation::sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const {
  u32 first;
  f32 t = unknown001(unknown010(time), first);
  u32 frameCount = unknown2c;
  u32 stride = unknown48.size() / frameCount;
  u32 second = unknown002(first, frameCount);
  u32 count = binding.m_indexTable.size();
  for (u32 i = 0; i < count; ++i) {
    s16 index = binding.m_indexTable[i];
    if (index >= 0) {
      u32 index0 = first * stride + index;
      u32 index1 = second * stride + index;
      const QsTransform &a = unknown48[index0];
      const QsTransform &b = unknown48[index1];
      QsTransform &out = transforms[i];
      out.unknown00 = a.unknown00 * (1.0f - t) + b.unknown00 * t;
      const mm::Quat &qa = a.unknown10;
      const mm::Quat &qb = b.unknown10;
      mm::Quat left(qa.x * (1.0f - t), qa.y * (1.0f - t), qa.z * (1.0f - t), qa.w * (1.0f - t));
      mm::Quat right(qb.x * t, qb.y * t, qb.z * t, qb.w * t);
      out.unknown10 = mm::Quat(left.x + right.x, left.y + right.y, left.z + right.z, left.w + right.w);
      // Ruling 8: Quat::unknown013 gives 202/202 instructions but swaps the final add's operands at 0x7100970cf8.
      mm::Quat &q = out.unknown10;
      f32 scale = 1.0f / sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
      q.x *= scale;
      q.y *= scale;
      q.z *= scale;
      q.w *= scale;
      out.unknown20 = a.unknown20 * (1.0f - t) + b.unknown20 * t;
    }
  }
}

s32 UncompressAnimation::getImplType() const { return 0; }

} // namespace anm
