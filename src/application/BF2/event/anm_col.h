#pragma once
#include "event/anm_base.h"
#include "event/curve.h"
#include "mm_math/mm_col4.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include <stddef.h>

namespace event {

class AnmCol : public AnmBase {
public:
  AnmCol();
  virtual ~AnmCol() {}
  void clear();
  void update(f32 delta);
  mm::Col4 calcEvalute(size_t index, f32 alpha) const;
  void replay();
  void append(f32 frame, const mm::Col4 &value, CV_TYPE cv);
  size_t count() const;
  const mm::Col4 &getValue() const { return unknown1c8; }

private:
  // Inferred role: interpolates a single color channel; original name unknown.
  static f32 unknown010(f32 rate, f32 p0, f32 p1, f32 p2, f32 p3) {
    if (p1 == p2) {
      return p2;
    }
    return unknown003(rate, p0, p1, p2, p3);
  }

  mm::mtl::FixedVector<mm::Col4, KEY_UNKNOWN_16> unknown78; // Inferred role: values; original member name unknown.
  mm::mtl::FixedVector<CV_TYPE, KEY_UNKNOWN_16> unknown180; // Inferred role: cvs; original member name unknown.
  mm::Col4 unknown1c8;                                      // Inferred role: value; original member name unknown.
};

static_assert(sizeof(AnmCol) == 0x1d8, "");

} // namespace event
