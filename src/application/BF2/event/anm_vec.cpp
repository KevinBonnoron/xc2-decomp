#include "event/anm_vec.h"

namespace event {

AnmVec::AnmVec() { clear(); }

void AnmVec::clear() {
  AnmBase::clear();
  unknown80.clear();
  unknown190.clear();
  m_value.x = 0.0f;
  m_value.y = 0.0f;
  m_value.z = 0.0f;
}

void AnmVec::update(f32 delta) {
  AnmBase::update(delta);
  if (unknown08 & STATE_UNKNOWN_1) {
    m_value = calcEvalute(unknown68, unknown70);
  }
}

void AnmVec::replay() { AnmBase::replay(); }

void AnmVec::append(f32 frame, const mm::Vec3 &value, CV_TYPE cv) {
  AnmBase::append(frame);
  unknown80.push_back(value);
  unknown190.push_back(cv);
}

void AnmVec::insert(size_t index, const mm::Vec3 &value) {
  if (index < unknown80.size()) {
    unknown80[index] = value;
  }
}

mm::Vec3 AnmVec::calcEvalute(size_t index, f32 alpha) const {
  int key = index;
  int nextKey = key + 1;
  mm::Vec3 prev = unknown80[unknown001(key - 1)];
  // The two segment endpoints are assigned as a pair: separate locals or an array initializer give 295 instructions instead of 283 at 0x7100092804.
  mm::Vec3 endpoints[2];
  endpoints[0] = unknown80[index];
  endpoints[1] = unknown80[unknown001(nextKey)];
  mm::Vec3 nextNext = unknown80[unknown001(key + 2)];
  f32 rate = Curve::getValue(unknown190[unknown001(nextKey)], alpha);
  if (rate <= 0.0f) {
    return endpoints[0];
  }
  if (!(rate < 1.0f)) {
    return endpoints[1];
  }
  if (endpoints[0].unknown009(prev)) {
    prev = endpoints[0] + (endpoints[0] - endpoints[1]);
  }
  if (nextNext.unknown009(endpoints[1])) {
    nextNext = endpoints[1] + (endpoints[1] - endpoints[0]);
  }
  if ((endpoints[1] - endpoints[0]).unknown003()) {
    return endpoints[1];
  }
  return unknown003(rate, prev, endpoints[0], endpoints[1], nextNext);
}

size_t AnmVec::count() const { return AnmBase::count(); }

CV_TYPE AnmVec::getCv(size_t index) const {
  if (index < unknown190.size()) {
    return unknown190[index];
  }
  return CV_TYPE_UNKNOWN_1;
}

const mm::Vec3 &AnmVec::getValue(size_t index) const {
  if (index < unknown80.size()) {
    return unknown80[index];
  }
  return mm::Vec3::zero;
}

void AnmVec::setValue(size_t index, const mm::Vec3 &value) {
  if (index < unknown80.size()) {
    unknown80[index] = value;
  }
}

} // namespace event
