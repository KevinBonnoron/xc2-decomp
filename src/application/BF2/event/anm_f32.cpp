#include "event/anm_f32.h"

namespace event {

AnmF32::AnmF32() { clear(); }

void AnmF32::clear() {
  AnmBase::clear();
  unknown78.clear();
  unknownc0.clear();
  m_value = 0.0f;
}

void AnmF32::update(f32 delta) {
  AnmBase::update(delta);
  if (unknown08 & STATE_UNKNOWN_1) {
    m_value = calcEvalute(unknown68, unknown70);
  }
}

void AnmF32::replay() { AnmBase::replay(); }

void AnmF32::append(f32 frame, f32 value, CV_TYPE cv) {
  AnmBase::append(frame);
  unknown78.push_back(value);
  unknownc0.push_back(cv);
}

size_t AnmF32::count() const { return AnmBase::count(); }

CV_TYPE AnmF32::getCv(size_t index) const {
  if (index < unknownc0.size()) {
    return unknownc0[index];
  }
  return CV_TYPE_UNKNOWN_1;
}

f32 AnmF32::getValue(size_t index) const {
  if (index < unknown78.size()) {
    return unknown78[index];
  }
  return 0.0f;
}

void AnmF32::setValue(size_t index, f32 value) {
  if (index < unknown78.size()) {
    unknown78[index] = value;
  }
}

f32 AnmF32::calcEvalute(size_t index, f32 alpha) const {
  int key = index;
  int nextKey = key + 1;
  f32 prev;
  f32 cur;
  f32 next;
  f32 nextNext;
  unknown002(prev, unknown001(key - 1));
  unknown002(cur, index);
  unknown002(next, unknown001(nextKey));
  unknown002(nextNext, unknown001(key + 2));
  f32 rate = Curve::getValue(unknownc0[unknown001(nextKey)], alpha);
  if (rate <= 0.0f) {
    return cur;
  }
  if (!(rate < 1.0f)) {
    return next;
  }
  if (prev == cur) {
    prev = cur + (cur - next);
  }
  if (next == nextNext) {
    nextNext = next + (next - cur);
  }
  if (cur == next) {
    return next;
  }
  f32 t2 = rate * rate;
  f32 t3 = rate * t2;
  f32 d1 = next - prev;
  f32 d2 = nextNext - cur;
  f32 h00 = 2.0f * t3 - 3.0f * t2 + 1.0f;
  f32 h01 = 3.0f * t2 - 2.0f * t3;
  f32 h10 = (rate + (t3 - 2.0f * t2)) * 0.5f;
  f32 h11 = (t3 - t2) * 0.5f;
  return cur * h00 + next * h01 + h10 * d1 + h11 * d2;
}

} // namespace event
