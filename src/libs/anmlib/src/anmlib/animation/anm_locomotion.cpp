#include "anm/anm_locomotion.h"
#include "mm/mm_std_base.h"  // for MM_ASSERT
#include "mm_math/mm_quat.h" // for Quat
#include <math.h>            // for cosf, modff, sinf, sqrtf

#include "anm/anm_qs_transform.h"
#include "anm/anm_transform_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec4.h"

namespace anm {

void Locomotion::getReference(f32 time, QsTransform *pDst) const {
  MM_ASSERT(pDst);
  s32 last = unknown18.size() - 1;
  mm::Vec4 key;
  if (time >= unknown10 * last) {
    key = unknown18[last];
  } else if (time <= 0.0f) {
    key = unknown18[0];
  } else {
    f32 intPart;
    f32 frac = modff(time / unknown10, &intPart);
    u32 index = static_cast<u32>(intPart);
    u32 next = index + 1 < last ? index + 1 : last;
    const mm::Vec4 &from = unknown18[index];
    const mm::Vec4 &to = unknown18[next];
    key = mm::Vec4((1.0f - frac) * from.x + frac * to.x, (1.0f - frac) * from.y + frac * to.y, (1.0f - frac) * from.z + frac * to.z, (1.0f - frac) * from.w + frac * to.w);
  }
  pDst->unknown00 = mm::Vec4(key.x, key.y, key.z, 0.0f);
  f32 angle = key.w;
  mm::Vec3 axis;
  f32 length = sqrtf(unknown00.x * unknown00.x + unknown00.y * unknown00.y + unknown00.z * unknown00.z);
  if (length <= 0.000001f) {
    axis = mm::Vec3::zero;
  } else {
    // Written out: Vec3::unknown001() and unknown002() give 201 instructions here, the game has 199 (ruling 8).
    f32 inverseLength = 1.0f / length;
    axis.x = inverseLength * unknown00.x;
    axis.y = inverseLength * unknown00.y;
    axis.z = inverseLength * unknown00.z;
  }
  f32 half = angle * 0.5f;
  f32 sine = sinf(half);
  f32 cosine = cosf(half);
  pDst->unknown10.w = cosine;
  pDst->unknown10.x = axis.x * sine;
  pDst->unknown10.y = axis.y * sine;
  pDst->unknown10.z = axis.z * sine;
  pDst->unknown20 = mm::Vec4::unit;
}

void Locomotion::getDeltaReference(f32 previousTime, f32 time, f32 start, f32 end, bool looped, QsTransform *transform) const {
  f32 from = mm::clamp(previousTime, start, end);
  f32 to = from + time;
  u32 loopCount;
  if (looped) {
    loopCount = static_cast<u32>(to / (end - start));
    to = to - (end - start) * loopCount;
  } else {
    to = to < end ? to : end;
    loopCount = 0;
  }
  QsTransform inverse;
  QsTransform fromReference;
  QsTransform toReference;
  QsTransform endReference;
  QsTransform accumulated;
  QsTransform tail;
  getReference(from, &fromReference);
  getReference(to, &toReference);
  if (loopCount == 0) {
    TransformUtil::invert(fromReference, &inverse);
    TransformUtil::mul(inverse, toReference, transform);
  } else {
    getReference(end, &endReference);
    TransformUtil::invert(fromReference, &inverse);
    TransformUtil::mul(inverse, endReference, &accumulated);
    for (u32 i = 1; i < loopCount; i++) {
      TransformUtil::mul(accumulated, endReference, &accumulated);
    }
    getReference(start, &fromReference);
    TransformUtil::invert(fromReference, &inverse);
    TransformUtil::mul(inverse, toReference, &tail);
    TransformUtil::mul(accumulated, tail, transform);
  }
  transform->unknown20 = mm::Vec4::unit;
}

} // namespace anm
