#pragma once
#include "event/curve.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include <stddef.h>

namespace event {

class AnmBase {
public:
  static constexpr size_t KEY_UNKNOWN_16 = 16; // Inferred role: key count; original name unknown.

  enum {
    STATE_UNKNOWN_0 = 1 << 0, // Inferred role: first; original name unknown.
    STATE_UNKNOWN_1 = 1 << 1, // Inferred role: play; original name unknown.
    STATE_UNKNOWN_2 = 1 << 2, // Inferred role: update; original name unknown.
  };

  AnmBase();
  virtual ~AnmBase() {}
  void clear();
  void update(f32 delta);
  void getIndex_Alpha(size_t &index, f32 &alpha, f32 frame, size_t startIndex, f32 startAlpha) const;
  void replay();
  size_t count() const;
  void append(f32 frame);
  void setCv(CV_TYPE cv);
  bool isEnd() const { return unknown60 <= unknown5c; }
  bool isPlay() const { return (unknown08 & STATE_UNKNOWN_1) != 0; }
  f32 getKeyFrame(size_t index) const { return unknown10[index]; }

protected:
  // Inferred role: key index clamped to the frame list (<= 0 gives 0, past the end gives the last); original name unknown. Four calls in AnmF32::calcEvalute.
  size_t unknown001(int key) const {
    if (key <= 0) {
      return 0;
    }
    if (key < static_cast<int>(unknown10.size())) {
      return key;
    }
    return static_cast<int>(unknown10.size()) - 1;
  }

  // Inferred role: Hermite interpolation with tangents from the neighboring keys; original name unknown.
  template <typename T> static T unknown003(f32 rate, const T &p0, const T &p1, const T &p2, const T &p3) {
    f32 t2 = rate * rate;
    f32 t3 = rate * t2;
    T d1 = p2 - p0;
    T d2 = p3 - p1;
    f32 h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;
    f32 h01 = 3.0f * t2 - 2.0f * t3;
    f32 h10 = (rate + (t3 - 2.0f * t2)) * 0.5f;
    f32 h11 = (t3 - t2) * 0.5f;
    return h00 * p1 + h01 * p2 + h10 * d1 + h11 * d2;
  }

  u32 unknown08;                                       // Inferred role: state; original member name unknown.
  mm::mtl::FixedVector<f32, KEY_UNKNOWN_16> unknown10; // Inferred role: frames; original member name unknown.
  CV_TYPE m_cv;
  f32 unknown5c;    // Inferred role: frame; original member name unknown.
  f32 unknown60;    // Inferred role: end frame; original member name unknown.
  size_t unknown68; // Inferred role: index; original member name unknown.
  f32 unknown70;    // Inferred role: alpha; original member name unknown.
};

static_assert(sizeof(AnmBase) == 0x78, "");

} // namespace event
