#include "event/anm_col.h"
#include "mm_math/mm_vec3.h"
#include <math.h>

namespace event {

AnmCol::AnmCol() { clear(); }

void AnmCol::clear() {
  AnmBase::clear();
  unknown78.clear();
  unknown180.clear();
  unknown1c8.r = 0.0f;
  unknown1c8.g = 0.0f;
  unknown1c8.b = 0.0f;
  unknown1c8.a = 1.0f;
}

void AnmCol::update(f32 delta) {
  AnmBase::update(delta);
  if (unknown08 & STATE_UNKNOWN_1) {
    unknown1c8 = calcEvalute(unknown68, unknown70);
  }
}

void AnmCol::replay() { AnmBase::replay(); }

void AnmCol::append(f32 frame, const mm::Col4 &value, CV_TYPE cv) {
  AnmBase::append(frame);
  unknown78.push_back(value);
  unknown180.push_back(cv);
}

// Inferred role: one channel of the Hermite blend of AnmF32::calcEvalute; original name unknown. Users: the four channels of AnmCol::calcEvalute.
static f32 unknown010(f32 rate, f32 p0, f32 p1, f32 p2, f32 p3) {
  if (p1 == p2) {
    return p2;
  }
  f32 t2 = rate * rate;
  f32 t3 = rate * t2;
  f32 d1 = p2 - p0;
  f32 d2 = p3 - p1;
  f32 h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;
  f32 h01 = 3.0f * t2 - 2.0f * t3;
  f32 h10 = (rate + (t3 - 2.0f * t2)) * 0.5f;
  f32 h11 = (t3 - t2) * 0.5f;
  return p1 * h00 + p2 * h01 + h10 * d1 + h11 * d2;
}

mm::Col4 AnmCol::calcEvalute(size_t index, f32 alpha) const {
  int key = index;
  int nextKey = key + 1;
  mm::Col4 p0 = unknown78[unknown001(key - 1)];
  mm::Col4 p1 = unknown78[index];
  mm::Col4 p2 = unknown78[unknown001(nextKey)];
  mm::Col4 p3 = unknown78[unknown001(key + 2)];
  f32 rate = Curve::getValue(unknown180[unknown001(nextKey)], alpha);
  if (rate <= 0.0f) {
    return p1;
  }
  if (!(rate < 1.0f)) {
    return p2;
  }
  // The end keys are extrapolated in r, g and b; the alpha stays.
  if (fabsf(p0.r - p1.r) <= 0.000001f && fabsf(p0.g - p1.g) <= 0.000001f && fabsf(p0.b - p1.b) <= 0.000001f && fabsf(p0.a - p1.a) <= 0.000001f) {
    mm::Vec3 delta(p1.r - p2.r, p1.g - p2.g, p1.b - p2.b);
    p0 = mm::Col4(p1.r + delta.x, p1.g + delta.y, p1.b + delta.z, p1.a);
  }
  if (fabsf(p2.r - p3.r) <= 0.000001f && fabsf(p2.g - p3.g) <= 0.000001f && fabsf(p2.b - p3.b) <= 0.000001f && fabsf(p2.a - p3.a) <= 0.000001f) {
    mm::Vec3 delta(p2.r - p1.r, p2.g - p1.g, p2.b - p1.b);
    p3 = mm::Col4(p2.r + delta.x, p2.g + delta.y, p2.b + delta.z, p2.a);
  }
  mm::Col4 result;
  result.r = unknown010(rate, p0.r, p1.r, p2.r, p3.r);
  result.g = unknown010(rate, p0.g, p1.g, p2.g, p3.g);
  result.b = unknown010(rate, p0.b, p1.b, p2.b, p3.b);
  result.a = unknown010(rate, p0.a, p1.a, p2.a, p3.a);
  return result;
}

size_t AnmCol::count() const { return AnmBase::count(); }

} // namespace event
