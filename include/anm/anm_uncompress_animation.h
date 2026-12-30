#pragma once
#include <math.h>
#include <stddef.h>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {
struct SerialiseArg;
struct QsTransform;

class UncompressAnimation : public Animation {
public:
  explicit UncompressAnimation(mm::mtl::IAllocator *pAllocator);
  explicit UncompressAnimation(const SerialiseArg &arg);
  void sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const override;
  s32 getImplType() const override;

  // Inferred role: split a frame into an index and an interpolation weight; original name unknown.
  static f32 unknown001(f32 frame, u32 &first) {
    f32 integral;
    f32 weight = modff(frame, &integral);
    first = integral;
    return weight;
  }

  // Inferred role: next sample frame, wrapping to the first; original name unknown.
  static u32 unknown002(u32 first, u32 frameCount) {
    u32 second = first + 1;
    return second >= frameCount ? 0 : second;
  }

  Array<QsTransform> unknown48; // Inferred role: transform of each bone; original member name unknown.
};

static_assert(offsetof(UncompressAnimation, unknown48) == 0x48, "");

} // namespace anm
